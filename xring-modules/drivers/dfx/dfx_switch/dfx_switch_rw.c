// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: dfx_switch_rw driver
 */

#define pr_fmt(fmt)	"[xr_dfx][dfx_switch_rw]:%s:%d " fmt, __func__, __LINE__

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/uaccess.h>
#include <linux/of.h>
#include <linux/string.h>
#include <linux/mm.h>
#include <linux/io.h>
#include <soc/xring/dfx_switch_rw.h>
#include <soc/xring/securelib/securec.h>
#include "dt-bindings/xring/platform-specific/dfx_memory_layout.h"
#include "soc/xring/xr_nv_interface.h"

#define DFX_SWITCH_LEN		DFX_SWITCH_VALUE_SIZE
#define CMD_LEN				4
#define DFX_SWITCH_NODE		"dfx_switch"
#define NV_APCTRL_CHANNEL	40
#define NV_APCTRL_INDEX		0
#define NV_APCTRL_KERNEL_MASK	0x1
#define NV_APCTRL_KERNEL_SHIFT	1
#define NV_APCTRL_KERNEL_CLEAR	0xFD
#define NV_APCTRL_KERNEL_EN		0x2
#define NV_APCTRL_KERNEL_NUM	99

struct proc_dir_entry *dfxswitch_entry;
static void *s_dfx_switch_addr;
static u8 s_apctrl_value;
static char dfxswitch[DFX_SWITCH_LEN + 1] = {'\0'};

static struct dfx_switch_list dfxswitchlist[] = {
	{ 0, "nv_enabled" },
	{ 1, "exception_loop" },
	{ 2, "kdump" },
	{ 3, "wdt_all_disable" },
	{ 4, "lpctrl_wdt" },
	{ 5, "xrse_wdt" },
	{ 6, "ap_boot_wdt" },
	{ 7, "xctrl_cpu_wdt" },
	{ 8, "xctrl_ddr_wdt" },
	{ 9, "shub_wdt" },
	{ 10, "ap_wdt" },
	{ 11, "spiden" },
	{ 12, "hmdr" },
	{ 13, "sys_reset" },
	{ 14, "exception_fastboot" },
	{ 15, "async_uart_console" },
	{ 16, "npu_wdt" },
	{ 17, "npu_dsp_wdt" },
	{ 18, "isp_wdt" },
	{ 19, "audio_wdt" },
	{ 20, "peri_wdt1" },
	{ 21, "peri_wdt2" },
	{ 22, "peri_wdt3" },
	{ 23, "lms_wdt" },
	{ 24, "hook_default" },
	{ 25, "hook_other" },
	{ 26, "fastbootlog_print" },
	{ 27, "soc_subsys_reset" },
	{ 28, "modem_reset" },
	{ 29, "wcn_reset" },
	{ 30, "kaslr" },
	{ 31, "pmic_ocp_sys_reset" },
	{ 32, "uefi_exception_loop" },
	{ 33, "slc" },
	{ 34, "shub_reset" },
	{ 35, "fulldump" },
};

struct dfx_switch_list dfxswitchrwlist[] = {
	{ 1, "exception_loop" },
	{ 2, "kdump" },
	{ 14, "exception_fastboot" },
	{ 15, "async_uart_console" },
	{ 27, "soc_subsys_reset" },
	{ 28, "modem_reset" },
	{ 29, "wcn_reset" },
	{ 32, "uefi_exception_loop" },
	{ 99, "uart_kernel_apctrl" },
};

static int dfxswitch_state_get(void)
{
	int ret = 0;
	u32 index;
	struct nv_info_struct nv_info;

	nv_info.operation = NV_READ;
	nv_info.buf.nv_header.item_index = nv_info.item_id = NV_DFX_SWITCH_CHANNEL;

	ret = nv_read_write_item(&nv_info);
	if (ret) {
		pr_err("failed to read nv item %d\n", nv_info.item_id);
		return ret;
	}

	for (index = 0; index < ARRAY_SIZE(dfxswitchlist); ++index)
		dfxswitch[index] = nv_info.buf.nv_data[index];

	pr_info("dfx_switch all state:%s\n", dfxswitch);

	nv_info.buf.nv_header.item_index = nv_info.item_id = NV_APCTRL_CHANNEL;

	ret = nv_read_write_item(&nv_info);
	if (ret) {
		pr_err("failed to read nv item %d\n", nv_info.item_id);
		return ret;
	}

	s_apctrl_value = nv_info.buf.nv_data[NV_APCTRL_INDEX];
	pr_info("uart_kernel_apctrl: %d\n", (s_apctrl_value >> NV_APCTRL_KERNEL_SHIFT) & NV_APCTRL_KERNEL_MASK);

	return ret;
}

static int dfxswitch_read(struct seq_file *m, void *v)
{
	int ret = 0;
	u32 index;

	ret = dfxswitch_state_get();
	if (ret) {
		pr_err("failed to dfxswitch_state_get\n");
		return ret;
	}

	for (index = 0; index < ARRAY_SIZE(dfxswitchlist); ++index)
		seq_printf(m, "dfxswitch_name:%s: %c\n", dfxswitchlist[index].switch_name, dfxswitch[index]);

	seq_printf(m, "uart_kernel_apctrl: %d\n", (s_apctrl_value >> NV_APCTRL_KERNEL_SHIFT) & NV_APCTRL_KERNEL_MASK);

	return 0;
}

static int dfxswitch_open(struct inode *inode, struct file *file)
{
	return single_open(file, dfxswitch_read, NULL);
}

static int dfxswitch_state_set(void)
{
	int ret = 0;
	u32 index;
	struct nv_info_struct nv_info;

	nv_info.operation = NV_WRITE;
	nv_info.buf.nv_header.valid_size = NV_DATA_SIZE;
	nv_info.buf.nv_header.nv_update = 1;
	nv_info.buf.nv_header.key = 0;
	nv_info.buf.nv_header.item_index = nv_info.item_id = NV_DFX_SWITCH_CHANNEL;

	for (index = 0; index < ARRAY_SIZE(dfxswitchlist); ++index)
		nv_info.buf.nv_data[index] = dfxswitch[index];

	ret = nv_read_write_item(&nv_info);
	if (ret) {
		pr_err("failed to write nv item %d\n", nv_info.item_id);
		goto end;
	}

	ret = memcpy_s(s_dfx_switch_addr, DFX_SWITCH_VALUE_SIZE, dfxswitch, DFX_SWITCH_LEN);
	if (ret) {
		pr_err("failed to memcpy_s dfxswitch to s_dfx_switch_addr\n");
		goto end;
	}

	pr_info("dfxswitch state set success!\n");

end:
	return ret;
}

static int apctrl_kernel_set(void)
{
	int ret = 0;
	struct nv_info_struct nv_info;

	nv_info.operation = NV_WRITE;
	nv_info.buf.nv_header.valid_size = NV_DATA_SIZE;
	nv_info.buf.nv_header.nv_update = 0;
	nv_info.buf.nv_header.key = 0;
	nv_info.buf.nv_header.item_index = nv_info.item_id = NV_APCTRL_CHANNEL;

	nv_info.buf.nv_data[NV_APCTRL_INDEX] = s_apctrl_value;

	ret = nv_read_write_item(&nv_info);
	if (ret) {
		pr_err("failed to write nv item %d\n", nv_info.item_id);
		goto end;
	}

	pr_info("apctrl kernel set success!\n");

end:
	return ret;
}

static int dfxswitch_set_nv(u32 switch_index, int switch_value)
{
	int ret = 0;
	u32 index;
	u32 switch_flag = 0;

	if (switch_value >= DFX_SWITCH_MAX || switch_value < DFX_SWITCH_OFF) {
		pr_err("switch_value is cross the boundary!\n");
		return -EFAULT;
	}

	for (index = 0; index < ARRAY_SIZE(dfxswitchrwlist); ++index) {
		if (dfxswitchrwlist[index].switch_idx == switch_index) {
			switch_flag = 1;
			break;
		}
	}

	if (switch_flag) {
		if (switch_index == NV_APCTRL_KERNEL_NUM) {
			if (switch_value == DFX_SWITCH_OFF)
				s_apctrl_value &= NV_APCTRL_KERNEL_CLEAR;
			else
				s_apctrl_value |= NV_APCTRL_KERNEL_EN;

			ret = apctrl_kernel_set();
			if (ret) {
				pr_err("failed to dfxswitch_state_set\n");
				return ret;
			}
		} else {
			if (switch_value == DFX_SWITCH_OFF)
				dfxswitch[switch_index] = '0';
			else
				dfxswitch[switch_index] = '1';

			ret = dfxswitch_state_set();
			if (ret) {
				pr_err("failed to dfxswitch_state_set\n");
				return ret;
			}
		}
	} else {
		pr_err("dfxswitch number not in the default array!\n");
		ret = -EINVAL;
	}

	return ret;
}

static ssize_t dfxswitch_write(struct file *file, const char __user *buf, size_t size, loff_t *ppos)
{
	int ret;
	char dfxswitchcmd[CMD_LEN + 1] = {'\0'};
	char *dfxswitch_ptr = NULL;
	u32 dfxswitch_index;
	int dfxswitch_value;
	size_t data_len;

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

	data_len = min_t(size_t, size, CMD_LEN);

	if (copy_from_user(dfxswitchcmd, buf, data_len)) {
		pr_err("copy from user to kernel failed\n");
		return -EFAULT;
	}
	pr_info("dfxswitchcmd:%s\n", dfxswitchcmd);

	dfxswitch_ptr = strchr(dfxswitchcmd, ' ');
	if (!dfxswitch_ptr) {
		pr_err("dfxswitch_ptr get failed\n");
		return -EFAULT;
	}

	*dfxswitch_ptr = '\0';
	ret = kstrtoint(dfxswitchcmd, 10, &dfxswitch_index);
	if (ret) {
		pr_err("kstrtoint dfxswitch_index failed\n");
		return ret;
	}

	ret = kstrtoint(dfxswitch_ptr + 1, 10, &dfxswitch_value);
	if (ret) {
		pr_err("kstrtoint dfxswitch_value failed\n");
		return ret;
	}

	pr_info("dfxswitch_index:%d, dfxswitch_value:%d\n", dfxswitch_index, dfxswitch_value);

	ret = dfxswitch_set_nv(dfxswitch_index, dfxswitch_value);
	if (ret) {
		pr_err("failed to dfxswitch_set_nv\n");
		return ret;
	}

	return size;
}

static const struct proc_ops dfxswitch_proc_fops = {
	.proc_open		= dfxswitch_open,
	.proc_read		= seq_read,
	.proc_write		= dfxswitch_write,
	.proc_release	= single_release,
};

static int __init dfx_switch_init(void)
{
	int ret;

	s_dfx_switch_addr = memremap(DFX_SWITCH_VALUE_ADDR, DFX_SWITCH_VALUE_SIZE, MEMREMAP_WB);
	if (!s_dfx_switch_addr) {
		pr_err("s_dfx_switch_addr memremap failed\n");
		ret = -EINVAL;
		goto memremap_error;
	}

	dfxswitch_entry = proc_create(DFX_SWITCH_NODE, 0640, NULL, &dfxswitch_proc_fops);
	if (!dfxswitch_entry) {
		pr_err("dfxswitch proc created failed\n");
		ret = -ENOENT;
		goto proc_create_error;
	}

	ret = dfxswitch_state_get();
	if (ret) {
		pr_err("failed to dfxswitch_state_get\n");
		goto state_get_error;
	}

	pr_info("dfxswitch node init success!\n");

	return 0;

state_get_error:
	proc_remove(dfxswitch_entry);
	dfxswitch_entry = NULL;

proc_create_error:
	memunmap(s_dfx_switch_addr);

memremap_error:
	s_dfx_switch_addr = NULL;
	return ret;
}

static void __exit dfx_switch_exit(void)
{
	proc_remove(dfxswitch_entry);
	memunmap(s_dfx_switch_addr);
	s_dfx_switch_addr = NULL;
	dfxswitch_entry = NULL;

	pr_info("dfxswitch node unloaded success!\n");
}

module_init(dfx_switch_init);
module_exit(dfx_switch_exit);

MODULE_SOFTDEP("pre: xr_nv");
MODULE_AUTHOR("Wang Junming");
MODULE_DESCRIPTION("dfx_switch_rw driver");
MODULE_LICENSE("GPL");
