// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#include <linux/slab.h>
#include <linux/fs.h>
#include <linux/module.h>
#include <linux/miscdevice.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>
#include <linux/of_device.h>
#include <linux/types.h>
#include <linux/ioctl.h>
#include <linux/mutex.h>
#include <linux/version.h>

#include "xr-audio-log.h"
#include "xr-audio-tool-core.h"
#include "xr-audio-calibration.h"
#include "xr-audio-memory.h"
#include "xr-acore-define.h"
#include "xr-audio-nne.h"

struct tool_drvdata tool_data_p;

/************************************************************************
 * function: tool_set_dsp_log_param
 * description: set dsp log param.
 * parameter:
 *		int32_t tool_type : tool type.
 *		size_t tool_type_size : tool param size.
 *		void *data : tool param.
 * return:
 *		0: get success
 *		<0: get fail
 ************************************************************************/
static int tool_set_dsp_log_param(int32_t tool_type,
				size_t tool_type_size, void *data)
{
	int ret = 0;

	ret = xr_audio_tool_set_log_param(tool_type, tool_type_size, data);
	if (ret < 0) {
		ret = -1;
		AUD_LOG_ERR(AUD_COMM, "log param set  failed.");
		return ret;
	}

	return ret;
}

/************************************************************************
 * function: tool_set_dsp_pcm_param
 * description: set dsp pcm param.
 * parameter:
 *		int32_t tool_type : tool type.
 *		size_t tool_type_size : tool param size.
 *		void *data : tool param.
 * return:
 *		0: get success
 *		<0: get fail
 ************************************************************************/
static int tool_set_dsp_pcm_param(int32_t tool_type,
				size_t tool_type_size, void *data)
{
	int ret = 0;

	ret = xr_audio_tool_set_pcm_param(tool_type, tool_type_size, data);
	if (ret < 0) {
		ret = -1;
		AUD_LOG_ERR(AUD_COMM, "pcm param set failed.");
		return ret;
	}

	return ret;
}

/************************************************************************
 * function: tool_dsp_reg_value_read
 * description: dsp reg value read.
 * parameter:
 *		int32_t tool_type : tool type.
 *		size_t tool_type_size : tool param size.
 *		void *data : tool param.
 * return:
 *		0: get success
 *		<0: get fail
 ************************************************************************/
static int tool_dsp_reg_value_read(int32_t tool_type,
				size_t tool_type_size, void *data)
{
	int ret = 0;

	ret = xr_audio_tool_reg_value_read(tool_type, tool_type_size, data);
	if (ret < 0) {
		ret = -1;
		AUD_LOG_ERR(AUD_COMM, "reg param set failed.");
		return ret;
	}

	return ret;
}

/************************************************************************
 * function: tool_dsp_reg_value_write
 * description: dsp reg value write.
 * parameter:
 *		int32_t tool_type : tool type.
 *		size_t tool_type_size : tool param size.
 *		void *data : tool param.
 * return:
 *		0: get success
 *		<0: get fail
 ************************************************************************/
static int tool_dsp_reg_value_write(int32_t tool_type,
				size_t tool_type_size, void *data)
{
	int ret = 0;

	ret = xr_audio_tool_reg_value_write(tool_type, tool_type_size, data);
	if (ret < 0) {
		ret = -1;
		AUD_LOG_ERR(AUD_COMM, "reg param set failed.");
		return ret;
	}

	return ret;
}

/************************************************************************
 * function: tool_dsp_uncache_log
 * description: dsp uncache log en.
 * parameter:
 *		int32_t tool_type : tool type.
 *		size_t tool_type_size : tool param size.
 *		void *data : tool param.
 * return:
 *		0: get success
 *		<0: get fail
 ************************************************************************/
static int tool_dsp_uncache_log(int32_t tool_type,
				size_t tool_type_size, void *data)
{
	int ret = 0;

	ret = xr_audio_tool_dsp_uncache_log(tool_type, tool_type_size, data);
	if (ret < 0) {
		ret = -1;
		AUD_LOG_ERR(AUD_COMM, "uncached log set failed.");
		return ret;
	}

	return ret;
}

static int audio_tool_fasync(int fd, struct file *file, int on)
{
	struct tool_drvdata *drvdata = xr_audio_tool_drvdata_get();

	AUD_LOG_INFO(AUD_COMM, "enter.");
	return fasync_helper(fd, file, on, &drvdata->async_queue);
}

static int audio_tool_open(struct inode *inode, struct file *f)
{
	int ret = 0;

	xr_audio_init_tool_dump_data();
	AUD_LOG_DBG(AUD_COMM, "enter.");

	return ret;
}

static int audio_tool_release(struct inode *inode, struct file *f)
{
	struct tool_drvdata *drvdata = xr_audio_tool_drvdata_get();
	struct audio_tool_pdata *pdata = xr_audio_tool_pdata_get();
	int ret = 0;
	struct device *dev = xr_audio_get_hugemem_dev();

	AUD_LOG_DBG(AUD_COMM, "release enter");

	xr_audio_tool_close_msg_send();
	xr_audio_init_tool_dump_data();

	if (drvdata->async_queue)
		ret = fasync_helper(-1, f, 0, &drvdata->async_queue);

	mutex_lock(&pdata->dump_list_lock);
	xr_audio_tool_del_dump_by_type(DSP_DUMP_PCM);
	pdata->pcm_blk_info[0].phy_addr += SMEM_HEAD_SIZE;
	pdata->pcm_blk_info[0].vir_addr += SMEM_HEAD_SIZE;

	if (dev == NULL) {
		AUD_LOG_ERR(AUD_COMM, "dev == NULL");
		mutex_unlock(&pdata->dump_list_lock);
		return -EINVAL;
	}

	xr_audio_memory_free(PCM_DUMP_MEM, dev, pdata->pcm_blk_info[0].size * ADSP_CORE_CNT,
						pdata->pcm_blk_info[0].vir_addr, pdata->pcm_blk_info[0].phy_addr);

	pdata->pcm_blk_info[0].phy_addr = 0;
	pdata->pcm_blk_info[0].vir_addr = NULL;
	pdata->pcm_blk_info[0].size = 0;

	for (int i = 1; i < ADSP_CORE_CNT; i++) {
		pdata->pcm_blk_info[i].phy_addr = 0;
		pdata->pcm_blk_info[i].vir_addr = NULL;
		pdata->pcm_blk_info[i].size = 0;
	}
	mutex_unlock(&pdata->dump_list_lock);

	AUD_LOG_INFO(AUD_COMM, "release closed; pcm dump mmap free");
	return ret;
}

static ssize_t audio_tool_read(struct file *file, char __user *buf,
			size_t len, loff_t *ppos)
{
	int ret = 0;

	ret = xr_audio_tool_dump_read(buf, len);

	return ret;
}

static long audio_tool_shared_ioctl(struct file *file, unsigned int cmd,
							void __user *arg)
{
	int ret = 0;
	int32_t size;
	struct aud_tool_context *data = NULL;

	AUD_LOG_DBG(AUD_COMM, "audio tool ioctl enter.");

	switch (cmd) {
	case AUDIO_GET_CALIBRATION:
	case AUDIO_SET_DSP_LOG_PARAM:
	case AUDIO_DUMP_DSP_LOG:
	case AUDIO_SET_DSP_PCM_PARAM:
	case AUDIO_DUMP_DSP_PCM:
	case AUDIO_DEBUG_REG_READ_VALUE:
	case AUDIO_DEBUG_REG_WRITE_VALUE:
	case AUDIO_DSP_UNCACHE_LOG:
		break;
	default:
		AUD_LOG_ERR(AUD_COMM, "ioctl cmd:%d not found.", _IOC_NR(cmd));
		ret = -EINVAL;
		goto failed_cmd;
	}

	if (!arg) {
		AUD_LOG_ERR(AUD_COMM, "Invalid data pointer.");
		return -EINVAL;
	}

	if (copy_from_user(&size, arg, sizeof(size))) {
		AUD_LOG_ERR(AUD_COMM, "Could not copy size value from user.");
		return -EINVAL;
	}

	if (size != sizeof(struct aud_tool_context)) {
		AUD_LOG_ERR(AUD_COMM, "Invalid size sent to driver: %d, min size is %lu.",
			size, sizeof(struct aud_tool_context));
		return -EINVAL;
	}

	data = kmalloc(size, GFP_KERNEL);
	if (data == NULL)
		return -ENOMEM;

	if (copy_from_user(data, arg, size)) {
		AUD_LOG_ERR(AUD_COMM, "Could not copy data from user.");
		ret = -EFAULT;
		goto done;
	}

	if ((data->tool_hdr.tool_type < 0) ||
		(data->tool_hdr.tool_type >= TOOL_TYPE_MAX)) {
		AUD_LOG_ERR(AUD_COMM, "cal type %d is Invalid!",
			data->tool_hdr.tool_type);
		ret = -EINVAL;
		goto done;
	}

	AUD_LOG_DBG(AUD_COMM, "size:%d,cmd:%d,type:%d,tool data size:%d",
		size, cmd, data->tool_hdr.tool_type, data->tool_data.tool_size);

	switch (cmd) {
	case AUDIO_SET_DSP_LOG_PARAM:
		ret = tool_set_dsp_log_param(data->tool_hdr.tool_type,
			data->tool_data.tool_size, data->tool_data.tool_data);
		break;
	case AUDIO_SET_DSP_PCM_PARAM:
		ret = tool_set_dsp_pcm_param(data->tool_hdr.tool_type,
			data->tool_data.tool_size, data->tool_data.tool_data);
		break;
	case AUDIO_DEBUG_REG_READ_VALUE:
		ret = tool_dsp_reg_value_read(data->tool_hdr.tool_type,
				data->tool_data.tool_size, data->tool_data.tool_data);
		break;
	case AUDIO_DEBUG_REG_WRITE_VALUE:
		ret = tool_dsp_reg_value_write(data->tool_hdr.tool_type,
				data->tool_data.tool_size, data->tool_data.tool_data);
		break;
	case AUDIO_DSP_UNCACHE_LOG:
		ret = tool_dsp_uncache_log(data->tool_hdr.tool_type,
			data->tool_data.tool_size, data->tool_data.tool_data);
		break;
	default:
		AUD_LOG_DBG(AUD_COMM, "cmd:%d", cmd);
		break;
	}

done:
	kfree(data);
failed_cmd:
	return ret;
}

static long audio_tool_ioctl(struct file *f,
		unsigned int cmd, unsigned long arg)
{
	return audio_tool_shared_ioctl(f, cmd, (void __user *)arg);
}

static int xr_audio_tool_mmap(struct file *filp, struct vm_area_struct *vma)
{
	unsigned long start = (unsigned long)vma->vm_start;
	unsigned long size = (unsigned long)(vma->vm_end - vma->vm_start);
	int dev_type = get_device_snd_type();
	unsigned long max_size = PCMDUMP_LEN(dev_type);
	struct device *dev = xr_audio_get_hugemem_dev();

	AUD_LOG_INFO(AUD_COMM, "enter size=%luk dev_type=%d", size/1024, dev_type);

	struct audio_tool_pdata *pdata = xr_audio_tool_pdata_get();

	if (size > max_size) {
		AUD_LOG_ERR(AUD_COMM, "max size=%lu k", max_size/1024);
		return -EINVAL;
	}

	if (dev == NULL) {
		AUD_LOG_ERR(AUD_COMM, "dev == NULL");
		return -EINVAL;
	}

	pdata->pcm_blk_info[0].vir_addr = xr_audio_memory_alloc(PCM_DUMP_MEM, dev,
			&pdata->pcm_blk_info[0].phy_addr, size);

	pdata->pcm_blk_info[0].phy_addr -= SMEM_HEAD_SIZE;
	pdata->pcm_blk_info[0].vir_addr -= SMEM_HEAD_SIZE;

	vma->vm_page_prot = pgprot_noncached(vma->vm_page_prot);

	if (remap_pfn_range(vma, start, pdata->pcm_blk_info[0].phy_addr >> PAGE_SHIFT, size, vma->vm_page_prot)) {
		pdata->pcm_blk_info[0].phy_addr += SMEM_HEAD_SIZE;
		pdata->pcm_blk_info[0].vir_addr += SMEM_HEAD_SIZE;
		xr_audio_memory_free(PCM_DUMP_MEM, dev, size,
				pdata->pcm_blk_info[0].vir_addr, pdata->pcm_blk_info[0].phy_addr);
		AUD_LOG_ERR(AUD_COMM, "remap_pfn_range failed");
		return -EAGAIN;
	}

	pdata->pcm_blk_info[0].size = size / ADSP_CORE_CNT;
	for (int i = 1; i < ADSP_CORE_CNT; i++) {
		pdata->pcm_blk_info[i].vir_addr = pdata->pcm_blk_info[0].vir_addr + i * pdata->pcm_blk_info[0].size;
		pdata->pcm_blk_info[i].phy_addr = pdata->pcm_blk_info[0].phy_addr + i * pdata->pcm_blk_info[0].size;
		pdata->pcm_blk_info[i].size = pdata->pcm_blk_info[0].size;
	}

	for (int i = 0; i < ADSP_CORE_CNT; i++) {
		AUD_LOG_DBG(AUD_COMM, "exit success. p=0x%llx vma=0x%lx v=%llx size:0x%x",
				(uint64_t)pdata->pcm_blk_info[i].phy_addr, start,
				(uint64_t)pdata->pcm_blk_info[i].vir_addr, pdata->pcm_blk_info[i].size);
	}
	return 0;
}

static const struct file_operations audio_tool_fops = {
	.owner = THIS_MODULE,
	.open = audio_tool_open,
	.release = audio_tool_release,
	.read = audio_tool_read,
	.mmap = xr_audio_tool_mmap,
	.fasync = audio_tool_fasync,
	.unlocked_ioctl = audio_tool_ioctl,
};

struct miscdevice audio_tool_misc = {
	.minor	= MISC_DYNAMIC_MINOR,
	.name	= "xring_audio_tool",
	.fops	= &audio_tool_fops,
};

struct tool_drvdata *xr_audio_tool_drvdata_get(void)
{
	return &tool_data_p;
}

static int xr_audio_tool_probe(struct platform_device *pdev)
{
	int ret = 0;

	if (!pdev->dev.of_node) {
		AUD_LOG_ERR(AUD_SOC, "No platform supplied from device tree");
		return -EINVAL;
	}

	ret = of_property_read_u32(pdev->dev.of_node, "smartpai2s",
				  &(tool_data_p.smartpai2s));
	if (ret) {
		AUD_LOG_ERR(AUD_SOC, "No DT match smartpai2s");
		tool_data_p.smartpai2s = -1;
	} else
		AUD_LOG_INFO(AUD_SOC, "smartps i2s:%d", tool_data_p.smartpai2s);

	ret = xr_audio_calibration_init(&pdev->dev);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_COMM, "xr_audio_calibration_init fail, ret=%d.", ret);
		return -1;
	}

	tool_data_p.dev = &pdev->dev;
	dev_set_drvdata(tool_data_p.dev, &tool_data_p);
	tool_data_p.miscdev = audio_tool_misc;
	mutex_init(&tool_data_p.power_lock);
	tool_data_p.poweron_cnt = 0;

	ret = misc_register(&audio_tool_misc);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_COMM, "audio_cal: misc_register fail, ret=%d.", ret);
		return -1;
	}

	audio_tool_misc.parent = &pdev->dev;

	/* get audio tool ipc driver */
	tool_data_p.tool_ipc = xr_audio_ipc_drv_get(AP_AUDIO_TOOL);
	if (!tool_data_p.tool_ipc) {
		AUD_LOG_ERR(AUD_COMM, "invalid ipc driver!");
		return -1;
	}

	ret = tool_data_p.tool_ipc->ops->register_cb(tool_data_p.tool_ipc,
		xr_audio_tool_msg_handle, NULL);
	if (ret) {
		AUD_LOG_ERR(AUD_COMM, "register tool ipc cb failed");
		return -1;
	}

	//xr_audio_ipc_recv_register(AP_AUDIO_TOOL, xr_audio_tool_msg_handle, NULL);

	return ret;
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
static void xr_audio_tool_remove(struct platform_device *pdev)
{
	misc_deregister(&audio_tool_misc);
	xr_audio_calibration_exit();
}
#else
static int xr_audio_tool_remove(struct platform_device *pdev)
{
	misc_deregister(&audio_tool_misc);
	xr_audio_calibration_exit();
	return 0;
}
#endif

static const struct of_device_id xr_audio_tool_dt_match[] = {
	{.compatible = "xring,xr-audio-tool"},
	{}
};

static struct platform_driver xr_audio_tool_driver = {
	.probe  = xr_audio_tool_probe,
	.remove = xr_audio_tool_remove,
	.driver = {
		.name = "xr-audio-tool",
		.owner = THIS_MODULE,
		.of_match_table = xr_audio_tool_dt_match,
		.suppress_bind_attrs = true,
	},
};

int __init xr_audio_tool_init(void)
{
	xr_audio_init_tool_pdata();
	return platform_driver_register(&xr_audio_tool_driver);
}

void xr_audio_tool_exit(void)
{
	platform_driver_unregister(&xr_audio_tool_driver);
}

/* Module information */
MODULE_DESCRIPTION("XRING AUDIO TOOL DRIVER");
MODULE_LICENSE("Dual BSD/GPL");
