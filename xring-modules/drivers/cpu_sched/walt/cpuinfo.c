// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#include <linux/cred.h>
#include <linux/kernel.h>
#include <linux/miscdevice.h>
#include <linux/seq_file.h>
#include <linux/string.h>
#include <trace/hooks/cpuinfo.h>
#include "trace.h"

static const char * const features[] = {
	" evtstrm",
	" dgh bti ecv afp",
	" wfxt",
	" sme smei8i32 smef16f32 smeb16f32 smef32f32",
	" rprfm",
	" sme2 smei16i32 smebi32i32",
	" mops",
	" hbc",
	" lrcpc3"
};
static size_t feature_lengths[ARRAY_SIZE(features)];
static size_t num_features = ARRAY_SIZE(features);

#define MAX_UIDS 20
#define UID_LOW(n)	((n) % 100000)
#define CPUINFO_PER_CPU_SIZE	409


static unsigned int stored_uids[MAX_UIDS];
static unsigned int store_idx;
static unsigned int store_num;
static bool uid_enable;
static struct mutex cpuinfo_add_lock;

static void cpuinfo_add_uid(unsigned int uid)
{
	unsigned int uid_low = UID_LOW(uid);

	if (uid == 0) {
		uid_enable = true;
		return;
	}

	for (size_t i = 0; i < store_num; ++i) {
		if (stored_uids[i] == uid_low)
			return;
	}

	stored_uids[store_idx] = uid_low;
	store_idx = (store_idx + 1) % MAX_UIDS;
	if (store_num < MAX_UIDS)
		store_num++;
}

static bool cpuinfo_match_uid(unsigned int uid)
{
	unsigned int uid_low = UID_LOW(uid);

	if (!uid_enable)
		return true;

	for (size_t i = 0; i < store_num; ++i) {
		if (stored_uids[i] == uid_low)
			return true;
	}

	return false;
}

static void cpuinfo_remove_features(struct seq_file *m)
{
	char *end = m->buf + m->count;
	char *current_pos = m->buf;
	size_t offset = 0;

	if (m->index > 0) {
		offset = max(0LL, (m->count / CPUINFO_PER_CPU_SIZE - 1) * CPUINFO_PER_CPU_SIZE);
		current_pos += offset;
	}

	while (current_pos < end) {
		for (size_t i = 0; i < num_features; ++i) {
			if (strncmp(current_pos, features[i], feature_lengths[i]) == 0) {
				char *feature_end = current_pos + feature_lengths[i];

				memmove(current_pos, feature_end, end - feature_end);
				end -= feature_lengths[i];
				current_pos--;
				break;
			}
		}

		current_pos++;
	}

	*end = '\0';
	m->count = end - m->buf;
}

static void cpuinfo_show_hook(void *unused, struct seq_file *m)
{
	unsigned int uid;
	u64 ts = 0;

	if (seq_has_overflowed(m))
		return;

	if (trace_xr_trim_cpuinfo_enabled())
		ts = walt_sched_clock();
	uid = from_kuid_munged(current_user_ns(), current_uid());
	if (!cpuinfo_match_uid(uid))
		return;

	cpuinfo_remove_features(m);
	trace_xr_trim_cpuinfo(uid, m->count, m->index, walt_sched_clock() - ts);
}

static ssize_t cpuinfo_read(struct file *file, char __user *buf, size_t sz, loff_t *ppos)
{
	unsigned char *tmp_buf;
	size_t count = 0;

	if (*ppos > 0)
		return 0;

	tmp_buf = kmalloc(sz, GFP_KERNEL);
	if (!tmp_buf)
		return -ENOMEM;

	for (size_t i = 0; i < store_num; ++i)
		count += scnprintf(tmp_buf + count, sz - count, "%u\n", stored_uids[i]);

	if (copy_to_user(buf, tmp_buf, count)) {
		kfree(tmp_buf);
		return -EFAULT;
	}

	kfree(tmp_buf);
	*ppos += count;
	return count;
}

static ssize_t cpuinfo_write(struct file *file, const char __user *buf, size_t count, loff_t *ppos)
{
	unsigned int uid;

	if (kstrtouint_from_user(buf, count, 10, &uid))
		return -EINVAL;

	mutex_lock(&cpuinfo_add_lock);
	cpuinfo_add_uid(uid);
	mutex_unlock(&cpuinfo_add_lock);

	return count;
}

static const struct file_operations cpuinfo_fops = {
	.owner = THIS_MODULE,
	.read = cpuinfo_read,
	.write = cpuinfo_write,
};

static struct miscdevice cpuinfo_miscdev = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "xr_compitable_enhance",
	.fops = &cpuinfo_fops,
};

void cpuinfo_trim_init(void)
{
	mutex_init(&cpuinfo_add_lock);

	for (size_t i = 0; i < num_features; ++i)
		feature_lengths[i] = strlen(features[i]);

	register_trace_android_rvh_cpuinfo_c_show(cpuinfo_show_hook, NULL);
	(void)misc_register(&cpuinfo_miscdev);
}
