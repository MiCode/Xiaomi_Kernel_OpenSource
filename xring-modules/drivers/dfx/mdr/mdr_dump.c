// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#include "mdr_print.h"
#include <linux/slab.h>
#include <linux/fs.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/uaccess.h>

/* platform include */
#include "dt-bindings/xring/common/mntn/mdr_pub.h"
#include "dt-bindings/xring/platform-specific/dfx_memory_layout.h"

/* public include */
#include "soc/xring/logbuf.h"

/* internel include */
#include "mdr.h"
#include "mdr_common.h"

#define CMD_LEN_MAX	12
#define MSG_LEN_MAX	16
#define HOOK_DUMP_MSG	"hookdump"
#define MDR_DUMP_MSG	"mdrdump"

struct dump_cmd_info {
	enum dump_cmd cmd;
	char msg[MSG_LEN_MAX];
};

static const struct dump_cmd_info g_cmd_info[] = {
	{ MDR_DUMP_HOOK, HOOK_DUMP_MSG },
	{ MDR_DUMP_MDR, MDR_DUMP_MSG },
};

int mdr_log_dump(u32 cmd)
{
	int ret = 0;
	int i;

	for (i = 0; i < ARRAY_SIZE(g_cmd_info); i++) {
		if (cmd & g_cmd_info[i].cmd) {
			ret = mdr_send_nl((void *)g_cmd_info[i].msg, strlen(g_cmd_info[i].msg));
			if (ret < 0) {
				pr_err("send dump msg[%s] failed\n", g_cmd_info[i].msg);
				break;
			}
		}
	}

	return ret;
}
EXPORT_SYMBOL(mdr_log_dump);

static int proc_show(struct seq_file *m, void *v)
{
	return 0;
}

static int mdr_open(struct inode *inode, struct file *file)
{
	return single_open(file, proc_show, NULL);
}

static ssize_t mdr_read(struct file *file, char __user *buf, size_t size, loff_t *ppos)
{
	u64 log_addr = get_logbuf_addr();
	u64 dfx_reservedmem_addr = get_dfx_reservedmem_addr();

	if (ppos == NULL) {
		pr_err("ppos is null\n");
		return -EINVAL;
	}

	if (buf == NULL) {
		pr_err("buf is null\n");
		return -EINVAL;
	}

	if (log_addr == 0) {
		pr_err("log_addr is null\n");
		return -EINVAL;
	}

	if (dfx_reservedmem_addr == 0) {
		pr_err("dfx_reservedmem_addr is null\n");
		return -EINVAL;
	}

	if (size < DFX_RESERVED_MEM_SIZE + KERNELLOGSIZE) {
		pr_err("size is too small\n");
		return -EINVAL;
	}

	if (!access_ok(buf, size)) {
		pr_err("access_ok failed\n");
		return -EFAULT;
	}

	if (copy_to_user(buf, (void *)dfx_reservedmem_addr, DFX_RESERVED_MEM_SIZE)) {
		pr_err("copy to user failed\n");
		return -EFAULT;
	}

	buf += DFX_RESERVED_MEM_SIZE;
	if (copy_to_user(buf, (void *)log_addr, KERNELLOGSIZE)) {
		pr_err("copy to user failed\n");
		return -EFAULT;
	}

	return size;
}

#if IS_ENABLED(CONFIG_XRING_MDRDUMP_NODE)
static ssize_t mdr_write(struct file *file, const char __user *buf, size_t size, loff_t *ppos)
{
	u32 cmd = 0;

	if (!access_ok(buf, size)) {
		pr_err("access_ok failed\n");
		return -EFAULT;
	}

	if (file == NULL) {
		pr_err("invalid file\n");
		return -EINVAL;
	}

	if (buf == NULL) {
		pr_err("invalid buf\n");
		return -EINVAL;
	}

	if (ppos == NULL) {
		pr_err("invalid ppos\n");
		return -EINVAL;
	}

	if (size > CMD_LEN_MAX) {
		pr_err("oversize: %zu\n", size);
		return -ENOMEM;
	}

	if (kstrtouint_from_user(buf, size, 0, &cmd)) {
		pr_err("copy from user to kernel and transfer str failed\n");
		return -EFAULT;
	}
	pr_info("cmd: 0x%x", cmd);

	if (mdr_log_dump(cmd) < 0) {
		pr_err("mdr log dump failed\n");
		return -EAGAIN;
	}

	return size;
}
#endif

static const struct proc_ops mdr_proc_fops = {
	.proc_open      = mdr_open,
	.proc_read      = mdr_read,
#if IS_ENABLED(CONFIG_XRING_MDRDUMP_NODE)
	.proc_write	= mdr_write,
#endif
	.proc_release   = single_release,
};

int mdr_dump_node_init(void)
{
	struct proc_dir_entry *de;

#if IS_ENABLED(CONFIG_XRING_MDRDUMP_NODE)
	de = proc_create(MDR_DUMP_NODE, 0640, NULL, &mdr_proc_fops);
#else
	de = proc_create(MDR_DUMP_NODE, 0440, NULL, &mdr_proc_fops);
#endif
	if (!de) {
		pr_err("mdr proc created failed\n");
		return -ENOENT;
	}

	return 0;
}
