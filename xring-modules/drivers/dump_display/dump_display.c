// SPDX-License-Identifier: GPL-2.0-only
#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt
#include "dfx_memory_layout.h"
#include <linux/io.h>
#include <linux/init.h>
#include <linux/printk.h>
#include <linux/slab.h>
#include <linux/stacktrace.h>
#include <linux/sizes.h>
#include <linux/panic_notifier.h>
#include <linux/module.h>
#include <asm/stacktrace.h>
#include <linux/string.h>
#include "dump_display.h"

#define DUMP_DISPALY_MEM_START DFX_MEM_RSV_ADDR
#define DUMP_DISPALY_MEM_SIZE 0x800
#define DUMP_DISPALY_MEM_SIZE_SUB 0x400
#define DUMP_DISPALY_MEM_SIZE_AP 0x400

#define CRASH_RECORD_MAGIC 0x12345678
#define TRACE_INFO_SIZE_SUB 1020
#define TRACE_INFO_SIZE_AP 1024

DEFINE_SPINLOCK(subcall_lock);

struct crash_info {
	unsigned int magic;
	char back_trace_sub[TRACE_INFO_SIZE_SUB];
	char back_trace_ap[TRACE_INFO_SIZE_AP];
};

char dump_fingerprint[128];
EXPORT_SYMBOL(dump_fingerprint);

struct crash_info __iomem *crash_info_region_base;

static int trace_snprint(char *buf, size_t size, const unsigned long *entries, unsigned int nr_entries);
//int get_subsystem_calltrace(char *subsystem_calltrace);

static int trace_snprint(char *buf, size_t size, const unsigned long *entries,
			unsigned int nr_entries)
{
	unsigned int generated, i, total = 0;

	if (!entries)
		return 0;

	for (i = 0; i < nr_entries && size; i++) {
		generated = snprintf(buf, size, "%pS\n",
					 (void *)entries[i]);

		/* guard against snprintf overflow semantics */
		if (generated >= size) {
			/* we've filled or overflown the buffer: consume all remaining */
			total += size;
			buf += size;
			size = 0;
		} else {
			total += generated;
			buf += generated;
			size -= generated;
		}
	}

	/* append comm and version safely, updating buf/size after each write */
	if (size > 0) {
		generated = snprintf(buf, size, "comm:%s", current->comm);
		if (generated >= size) {
			/* buffer full or truncated */
			buf += size;
			size = 0;
		} else {
			buf += generated;
			size -= generated;
		}
	}

	if (size > 0) {
		/* append version string */
		generated = snprintf(buf, size, "\nVersion:[%s]", dump_fingerprint);
		if (generated >= size) {
			/* truncated, but nothing else to do */
			buf += size;
			size = 0;
		} else {
			buf += generated;
			size -= generated;
		}
	}

	return total;
}

int get_subsystem_calltrace(char *subsystem_calltrace)
{
	char *sub_trace_record;
	int trace_info_len = 0;
	int copy_len = 0;
	int version_len;
	int max_trace_len;

	if (!subsystem_calltrace) {
		pr_err("%s: subsystem_calltrace is null\n", __func__);
		return 0;
	}

	sub_trace_record = kzalloc(TRACE_INFO_SIZE_SUB, GFP_KERNEL);
	if (!sub_trace_record)
		return 0;

	/* 计算 version 字符串需要的空间 */
	version_len = snprintf(NULL, 0, "\nVersion:[%s]", dump_fingerprint);

	/* 确保预留 version 的空间，最大 trace 长度 */
	max_trace_len = TRACE_INFO_SIZE_SUB - version_len - 1;
	if (max_trace_len < 0)
		max_trace_len = 0;

	/* copy safely and ensure NULL termination */
	trace_info_len = strnlen(subsystem_calltrace, max_trace_len);
	memcpy(sub_trace_record, subsystem_calltrace, trace_info_len);
	sub_trace_record[trace_info_len] = '\0';

	/* append Version at the end */
	snprintf(sub_trace_record + trace_info_len, TRACE_INFO_SIZE_SUB - trace_info_len,
		 "\nVersion:[%s]", dump_fingerprint);

	spin_lock(&subcall_lock);
	if (!crash_info_region_base) {
		pr_err("%s: crash_info_region_base or back_trace_sub is NULL\n", __func__);
	} else {
		memcpy_toio(crash_info_region_base->back_trace_sub, sub_trace_record, TRACE_INFO_SIZE_SUB);
		copy_len = strnlen(sub_trace_record, TRACE_INFO_SIZE_SUB) + 1;
	}
	spin_unlock(&subcall_lock);
	kfree(sub_trace_record);

	return copy_len;
}
EXPORT_SYMBOL(get_subsystem_calltrace);

static int set_backtrace_msg(struct notifier_block *self, unsigned long v, void *p)
{
	unsigned int nr_entries;
	unsigned long entries[30] = {0};
	char *trace_record;

	nr_entries = stack_trace_save(entries,  ARRAY_SIZE(entries), 2);
	if (!nr_entries)
		return 0;

	trace_record = kzalloc(TRACE_INFO_SIZE_AP, GFP_KERNEL);
	if (!trace_record)
		return 0;

	trace_snprint(trace_record, TRACE_INFO_SIZE_AP, entries, nr_entries);
	memcpy_toio(crash_info_region_base->back_trace_ap, trace_record, TRACE_INFO_SIZE_AP);

	kfree(trace_record);

	return 0;
}

static struct notifier_block  panic_block_to_dump = {
	.notifier_call = set_backtrace_msg
};

static int dump_display_init(void)
{
	char unknow_info[128] = {0};
	char unknow_info_sub[128] = {0};

	crash_info_region_base = ioremap(DUMP_DISPALY_MEM_START, DUMP_DISPALY_MEM_SIZE);
	if (!crash_info_region_base) {
		pr_err("%s: ioremap crash_record base failed\n", __func__);
		return -EIO;
	}

	memset_io(crash_info_region_base, 0, DUMP_DISPALY_MEM_SIZE);
	crash_info_region_base->magic = CRASH_RECORD_MAGIC;

	/* SUB_UNKNOWN */
	snprintf(unknow_info_sub, sizeof(unknow_info_sub), "SUB_UNKNOWN\nVersion:[%s]",
			dump_fingerprint);
	memcpy_toio(crash_info_region_base->back_trace_sub, unknow_info_sub,
				strnlen(unknow_info_sub, sizeof(unknow_info_sub)));

	/* UNKNOWN */
	snprintf(unknow_info, sizeof(unknow_info), "UNKNOWN\nVersion:[%s]",
			dump_fingerprint);
	memcpy_toio(crash_info_region_base->back_trace_ap, unknow_info,
				strnlen(unknow_info, sizeof(unknow_info)));

	atomic_notifier_chain_register(&panic_notifier_list,
				&panic_block_to_dump);

	return 0;
}

static void dump_display_exit(void)
{
	iounmap(crash_info_region_base);
}
module_param_string(fingerprint, dump_fingerprint, 128, 0);
module_init(dump_display_init);
module_exit(dump_display_exit);
MODULE_LICENSE("GPL v2");
