// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>

#include "xrisp_edr_common.h"
#include "xrisp_mdr_common.h"

static void mdr_isp_dump(u32 modid, u32 etype, u64 coreid, char *log_path,
			pfn_cb_dump_done pfn_cb, void *data)
{
	char path[256] = {0};
	char *mdr_dir = NULL;
	struct edr_msg *event;

	if (log_path == NULL)
		return;

	strscpy(path, log_path, sizeof(path) - 1);
	int len = strlen(path);

	if (path[len - 1] == '/')
		path[len - 1] = '\0';

	char *last_slash = strrchr(path, '/');

	mdr_dir = (last_slash != NULL) ? (last_slash + 1) : path;

	/* update the queued event's mdr_path so reader gets the actual path */
	mutex_lock(&edr_data->lock);
	list_for_each_entry_reverse(event, &edr_data->head, list) {
		if (event->mdr_needed &&
		    event->exception_event.mdr_path[0] == '\0') {
			strscpy(event->exception_event.mdr_path, mdr_dir,
				sizeof(event->exception_event.mdr_path) - 1);
			event->exception_event.mdr_path[
				sizeof(event->exception_event.mdr_path) - 1] = '\0';
			break;
		}
	}
	mutex_unlock(&edr_data->lock);

	edr_info("log_path [%s] path[%s]", log_path, mdr_dir);

	wake_up_interruptible(&edr_data->wq);
}

static void mdr_isp_reset(u32 modid, u32 etype, u64 coreid, void *data)
{
	edr_info("mdr_isp_reset");
}

struct mdr_module_ops isp_ops = {
	.ops_dump = mdr_isp_dump,
	.ops_reset = mdr_isp_reset,
};

int xrisp_mdr_exception_register(void)
{
	int ret = 0;
	int i = 0;
	struct mdr_register_module_result info;

	for (i = 0; i < sizeof(g_isp_exception)/sizeof(struct mdr_exception_info_s); i++) {
		/* this function is implemented by mdr and return 0 when error */
		ret = mdr_register_exception(&g_isp_exception[i]);
		if (ret == 0) {
			edr_err("ISP exception register fail");
			return -EINVAL;
		}
	}

	/* this function is implemented by mdr and return negative value when error */
	ret = mdr_register_module_ops(MDR_ISP, &isp_ops, &info);
	if (ret < 0) {
		edr_err("ISP module register fail");
		return ret;
	}
	return 0;
}
EXPORT_SYMBOL_GPL(xrisp_mdr_exception_register);

int xrisp_mdr_exception_unregister(void)
{
	int ret = 0;
	int i = 0;

	for (i = 0; i < sizeof(g_isp_exception)/sizeof(struct mdr_exception_info_s); i++) {
		ret = mdr_unregister_exception(g_isp_exception[i].e_modid);
		if (ret) {
			edr_err("ISP exception unregister fail");
			return -EINVAL;
		}
	}

	ret = mdr_unregister_module_ops(MDR_ISP);
	if (ret) {
		edr_err("ISP module unregister fail");
		return ret;
	}
	return 0;
}
EXPORT_SYMBOL_GPL(xrisp_mdr_exception_unregister);
int xrisp_exception_to_mdr(uint16_t type, uint16_t subtype)
{
	uint32_t ret = MODID_ISP_CVE_LA_DATA_OF_ERROR + 1;

	switch (type) {
	case 0:
		if (subtype == EDR_PANIC_ERROR)
			ret = MODID_ISP_FW_PANIC;
		else if (subtype == EDR_WDT_ERROR)
			ret = MODID_ISP_FW_WDT_HANG;
		else if (subtype == EDR_ASSERT_ERROR)
			ret = MODID_ISP_FW_OS_ASSERT;
		break;
	case 1:
		if (subtype == EDR_SDI_VBUS_ERROR)
			ret = MODID_ISP_FE_ROUTER_SDI_VBUS_ERROR;
		else if (subtype == EDR_SDI_BUF_FULL_ERROR)
			ret = MODID_ISP_FE_ROUTER_SDI_BUF_FULL;
		else if (subtype == EDR_DATA_DMA_WRITE_ERROR)
			ret = MODID_ISP_FE_ROUTER_DATA_DMA_WRITE;
		break;
	case 2:
		if (subtype == EDR_DATA_DMA_WRITE_ERROR)
			ret = MODID_ISP_FE0_DATA_DMA_WRITE_ERROR;
		else if (subtype == EDR_IP_ERROR)
			ret = MODID_ISP_FE0_IP_ERROR;
		else if (subtype == EDR_CMD_DMA_TIMEOUT_ERROR)
			ret = MODID_ISP_FE0_CMD_DMA_TIMEOUT_ERROR;
		break;
	case 3:
		if (subtype == EDR_DATA_DMA_WRITE_ERROR)
			ret = MODID_ISP_FE1_DATA_DMA_WRITE_ERROR;
		else if (subtype == EDR_IP_ERROR)
			ret = MODID_ISP_FE1_IP_ERROR;
		else if (subtype == EDR_CMD_DMA_TIMEOUT_ERROR)
			ret = MODID_ISP_FE1_CMD_DMA_TIMEOUT_ERROR;

		break;
	case 4:
		if (subtype == EDR_DATA_DMA_WRITE_ERROR)
			ret = MODID_ISP_FE2_DATA_DMA_WRITE_ERROR;
		else if (subtype == EDR_IP_ERROR)
			ret = MODID_ISP_FE2_IP_ERROR;
		else if (subtype == EDR_CMD_DMA_TIMEOUT_ERROR)
			ret = MODID_ISP_FE2_CMD_DMA_TIMEOUT_ERROR;
		break;
	case 5:
		if (subtype == EDR_DATA_DMA_WRITE_ERROR)
			ret = MODID_ISP_BE_DATA_DMA_WRITE_ERROR;
		else if (subtype == EDR_DATA_DMA_READ_ERROR)
			ret = MODID_ISP_BE_DATA_DMA_READ_ERROR;
		else if (subtype == EDR_CMD_DMA_ERROR)
			ret = MODID_ISP_BE_CMD_DMA_ERROR;
		else if (subtype == EDR_INT0_CFG_ERROR)
			ret = MODID_ISP_BE_INT0_CFG_ERROR;
		break;
	case 6:
		if (subtype == EDR_DATA_DMA_WRITE_ERROR)
			ret = MODID_ISP_PE_DATA_DMA_WRITE_ERROR;
		else if (subtype == EDR_DATA_DMA_READ_ERROR)
			ret = MODID_ISP_PE_DATA_DMA_READ_ERROR;
		else if (subtype == EDR_CMD_DMA_ERROR)
			ret = MODID_ISP_PE_CMD_DMA_ERROR;
		else if (subtype == EDR_INT0_CFG_ERROR)
			ret = MODID_ISP_PE_INT0_CFG_ERROR;
		break;
	case 7:
		if (subtype == EDR_DATA_DMA_WRITE_ERROR)
			ret = MODID_ISP_CVE_GA_DMA_WRITE_ERROR;
		else if (subtype == EDR_DATA_DMA_READ_ERROR)
			ret = MODID_ISP_CVE_GA_DMA_READ_ERROR;
		else if (subtype == EDR_FTPTDET_ERROR)
			ret = MODID_ISP_CVE_GA_FTPTDET_ERROR;
		else if (subtype == EDR_FTPTMTCH_ERROR)
			ret = MODID_ISP_CVE_GA_FTPTMTCH_ERROR;
		else if (subtype == EDR_PTSMAPPING_ERROR)
			ret = MODID_ISP_CVE_GA_PTSMAPPING_ERROR;
		else if (subtype == EDR_HESTIMATION_ERROR)
			ret = MODID_ISP_CVE_GA_HESTIMATION_ERROR;
		else if (subtype == EDR_MFNR_ERROR)
			ret = MODID_ISP_CVE_GA_MFNR_ERROR;
		break;
	case 8:
		if (subtype == EDR_DATA_DMA_WRITE_ERROR)
			ret = MODID_ISP_CVE_LA_DMA_WRITE_ERROR;
		else if (subtype == EDR_DATA_DMA_READ_ERROR)
			ret = MODID_ISP_CVE_LA_DMA_READ_ERROR;
		else if (subtype == EDR_WARPCVE_ERROR)
			ret = MODID_ISP_CVE_LA_WARPCVE_ERROR;
		else if (subtype == EDR_SLIC_ERROR)
			ret = MODID_ISP_CVE_LA_SLIC_ERROR;
		else if (subtype == EDR_OF_ERROR)
			ret = MODID_ISP_CVE_LA_OF_ERROR;
		break;
	case 9:
		if (subtype == EDR_RX_ERROR)
			ret = MODID_ISP_MIPI_RX_ERROR;
		else if (subtype == EDR_HSRX_TO_ERROR)
			ret = MODID_ISP_MIPI_HSRX_TO_ERROR;
		else if (subtype == EDR_DESKEW_ERROR)
			ret = MODID_ISP_MIPI_DESKEW_ERROR;
		else if (subtype == EDR_PHY01_ERROR)
			ret = MODID_ISP_MIPI_PHY01_ERROR;
		else if (subtype == EDR_PHY02_ERROR)
			ret = MODID_ISP_MIPI_PHY02_ERROR;
		else if (subtype == EDR_CSI2_ERROR)
			ret = MODID_ISP_MIPI_CSI2_ERROR;
		else if (subtype == EDR_SDI_HD_FIFO_ERROR)
			ret = MODID_ISP_MIPI_SDI_HD_FIFO_ERROR;
		else if (subtype == EDR_SDI_PLD_FIFO_ERROR)
			ret = MODID_ISP_MIPI_SDI_PLD_FIFO_ERROR;
		else if (subtype == EDR_SDI_WC_ERROR)
			ret = MODID_ISP_MIPI_SDI_WC_ERROR;
		else if (subtype == EDR_SDI_BUF_ERROR)
			ret = MODID_ISP_MIPI_SDI_BUF_ERROR;
		break;
	case 10:
		ret = MODID_ISP_I2C_ERROR;
		break;
	case 11:
		ret = MODID_ISP_I3C_ERROR;
		break;
	default:
		break;
	}
	//edr_info("mdr id: %x", ret);
	return ret;
}
EXPORT_SYMBOL_GPL(xrisp_exception_to_mdr);

#define PROC_NAME "xrisp_mdr_test"

static int value;

static int proc_show(struct seq_file *m, void *v)
{
	seq_printf(m, "%d\n", value);
	return 0;
}

static int proc_open(struct inode *inode, struct file *file)
{
	return single_open(file, proc_show, NULL);
}

static ssize_t mdr_test_proc_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	char str[10];
	int len;

	len = snprintf(str, sizeof(str), "%d\n", value);
	if (*ppos >= len)
		return 0;

	if (copy_to_user(buf, str + *ppos, len - *ppos))
		return -EFAULT;

	*ppos = len;
	return len;
}

static ssize_t mdr_test_proc_write(struct file *file, const char __user *buf, size_t count, loff_t *ppos)
{
	char str[10];
	int err;
	uint32_t mod_start;

	if (count >= sizeof(str))
		return -EINVAL;
	if (copy_from_user(str, buf, count))
		return -EFAULT;

	str[count] = '\0';
	err = kstrtoint(str, 10, &value);
	if (err)
		return err;
	switch (value) {
	case 0:
		//auto mode
		for (mod_start = MODID_ISP_FW_PANIC; mod_start < (MODID_ISP_CVE_LA_DATA_OF_ERROR + 1); mod_start++)
			mdr_system_error(mod_start, 0, 0);
		break;
	case 1:
		mdr_system_error(MODID_ISP_FW_PANIC, 0, 0);
		break;
	case 2:
		mdr_system_error(MODID_ISP_FW_WDT_HANG, 0, 0);
		break;
	case 3:
		mdr_system_error(MODID_ISP_FW_OS_ASSERT, 0, 0);
		break;
	case 4:
		mdr_system_error(MODID_ISP_MIPI_RX_ERROR, 0, 0);
		break;
	case 5:
		mdr_system_error(MODID_ISP_MIPI_HSRX_TO_ERROR, 0, 0);
		break;
	case 6:
		mdr_system_error(MODID_ISP_MIPI_DESKEW_ERROR, 0, 0);
		break;
	case 7:
		mdr_system_error(MODID_ISP_MIPI_PHY01_ERROR, 0, 0);
		break;
	case 8:
		mdr_system_error(MODID_ISP_MIPI_PHY02_ERROR, 0, 0);
		break;
	case 9:
		mdr_system_error(MODID_ISP_MIPI_CSI2_ERROR, 0, 0);
		break;
	case 10:
		mdr_system_error(MODID_ISP_MIPI_SDI_HD_FIFO_ERROR, 0, 0);
		break;
	case 11:
		mdr_system_error(MODID_ISP_MIPI_SDI_PLD_FIFO_ERROR, 0, 0);
		break;
	case 12:
		mdr_system_error(MODID_ISP_MIPI_SDI_WC_ERROR, 0, 0);
		break;
	case 13:
		mdr_system_error(MODID_ISP_MIPI_SDI_BUF_ERROR, 0, 0);
		break;
	case 14:
		mdr_system_error(MODID_ISP_I2C_ERROR, 0, 0);
		break;
	case 15:
		mdr_system_error(MODID_ISP_I3C_ERROR, 0, 0);
		break;
	case 16:
		mdr_system_error(MODID_ISP_FE_ROUTER_SDI_VBUS_ERROR, 0, 0);
		break;
	case 17:
		mdr_system_error(MODID_ISP_FE_ROUTER_SDI_BUF_FULL, 0, 0);
		break;
	case 18:
		mdr_system_error(MODID_ISP_FE_ROUTER_DATA_DMA_WRITE, 0, 0);
		break;
	case 19:
		mdr_system_error(MODID_ISP_FE0_DATA_DMA_WRITE_ERROR, 0, 0);
		break;
	case 20:
		mdr_system_error(MODID_ISP_FE1_DATA_DMA_WRITE_ERROR, 0, 0);
		break;
	case 21:
		mdr_system_error(MODID_ISP_FE2_DATA_DMA_WRITE_ERROR, 0, 0);
		break;
	case 22:
		mdr_system_error(MODID_ISP_FE0_IP_ERROR, 0, 0);
		break;
	case 23:
		mdr_system_error(MODID_ISP_FE1_IP_ERROR, 0, 0);
		break;
	case 24:
		mdr_system_error(MODID_ISP_FE2_IP_ERROR, 0, 0);
		break;
	case 25:
		mdr_system_error(MODID_ISP_FE0_CMD_DMA_TIMEOUT_ERROR, 0, 0);
		break;
	case 26:
		mdr_system_error(MODID_ISP_FE1_CMD_DMA_TIMEOUT_ERROR, 0, 0);
		break;
	case 27:
		mdr_system_error(MODID_ISP_FE2_CMD_DMA_TIMEOUT_ERROR, 0, 0);
		break;
	case 28:
		mdr_system_error(MODID_ISP_BE_DATA_DMA_WRITE_ERROR, 0, 0);
		break;
	case 29:
		mdr_system_error(MODID_ISP_BE_DATA_DMA_READ_ERROR, 0, 0);
		break;
	case 30:
		mdr_system_error(MODID_ISP_BE_CMD_DMA_ERROR, 0, 0);
		break;
	case 31:
		mdr_system_error(MODID_ISP_BE_INT0_CFG_ERROR, 0, 0);
		break;
	case 32:
		mdr_system_error(MODID_ISP_PE_DATA_DMA_WRITE_ERROR, 0, 0);
		break;
	case 33:
		mdr_system_error(MODID_ISP_PE_DATA_DMA_READ_ERROR, 0, 0);
		break;
	case 34:
		mdr_system_error(MODID_ISP_PE_CMD_DMA_ERROR, 0, 0);
		break;
	case 35:
		mdr_system_error(MODID_ISP_PE_INT0_CFG_ERROR, 0, 0);
		break;
	case 36:
		mdr_system_error(MODID_ISP_CVE_GA_DATA_DMA_WRITE_ERROR, 0, 0);
		break;
	case 37:
		mdr_system_error(MODID_ISP_CVE_GA_DATA_DMA_READ_ERROR, 0, 0);
		break;
	case 38:
		mdr_system_error(MODID_ISP_CVE_GA_DATA_FTPTDET_ERROR, 0, 0);
		break;
	case 39:
		mdr_system_error(MODID_ISP_CVE_GA_DATA_FTPTMTCH_ERROR, 0, 0);
		break;
	case 40:
		mdr_system_error(MODID_ISP_CVE_GA_DATA_PTSMAPPING_ERROR, 0, 0);
		break;
	case 41:
		mdr_system_error(MODID_ISP_CVE_GA_DATA_HESTIMATION_ERROR, 0, 0);
		break;
	case 42:
		mdr_system_error(MODID_ISP_CVE_GA_DATA_MFNR_ERROR, 0, 0);
		break;
	case 43:
		mdr_system_error(MODID_ISP_CVE_LA_DATA_DMA_WRITE_ERROR, 0, 0);
		break;
	case 44:
		mdr_system_error(MODID_ISP_CVE_LA_DATA_DMA_READ_ERROR, 0, 0);
		break;
	case 45:
		mdr_system_error(MODID_ISP_CVE_LA_DATA_WARPCVE_ERROR, 0, 0);
		break;
	case 46:
		mdr_system_error(MODID_ISP_CVE_LA_DATA_SLIC_ERROR, 0, 0);
		break;
	case 47:
		mdr_system_error(MODID_ISP_CVE_LA_DATA_OF_ERROR, 0, 0);
		break;
	default:
		break;
	}
	return count;
}
static const struct proc_ops xrisp_mdr_proc_ops = {
	.proc_flags	= PROC_ENTRY_PERMANENT,
	.proc_open	= proc_open,
	.proc_read	= mdr_test_proc_read,
	.proc_write	= mdr_test_proc_write,
	.proc_release	= single_release,
	.proc_lseek	= seq_lseek,
};

__maybe_unused
int __init xring_mdr_init(void)
{
	edr_info("xring isp mdr init");
	proc_create(PROC_NAME, 0644, NULL, &xrisp_mdr_proc_ops);
	return 0;
}

__maybe_unused
void __exit xring_mdr_exit(void)
{
	edr_info("xring isp mdr exit");
	remove_proc_entry(PROC_NAME, NULL);
}


MODULE_AUTHOR("fang jun<fangjun3@xiaomi.com>");
MODULE_DESCRIPTION("x-ring edr mdr");
MODULE_LICENSE("GPL v2");

