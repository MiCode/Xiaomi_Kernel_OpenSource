// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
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

#include <linux/device.h>
#include <linux/list.h>
#include <linux/component.h>
#include <linux/version.h>

#include "display/xring_dpu_cmdlist.h"
#include "dpu_cmdlist_frame_mgr.h"
#include "dpu_cmdlist_node.h"
#include "dpu_acquire_fence.h"
#include "dksm_mem_pool.h"
#include "dpu_cmdlist_priv.h"
#include "dpu_wfd.h"
#include "dpu_log.h"
#include "dksm_chrdev.h"
#include "dpu_dts_desc.h"
#include "dpu_module_drv.h"
#include "veu_hw_def.h"

#ifndef CMDLIST_DRV_NAME
#define CMDLIST_DRV_NAME "cmdlist"
#endif

struct dpu_cmdlist_private {
	struct dksm_chrdev chrdev;
};

static struct dpu_cmdlist_private g_cmdlist_priv;

static int cmdlist_open(struct inode *inode, struct file *filp)
{
	filp->private_data = &g_cmdlist_priv;

	return 0;
}

static int cmdlist_release(struct inode *inode, struct file *filp)
{
	return 0;
}

static int cmdlist_mmap(struct file *filp, struct vm_area_struct *vma)
{
	struct dksm_mem_pool *pool;
	unsigned long size;
	int ret;

	if (!vma) {
		DPU_CMDLIST_ERROR("vma is null!");
		return -EINVAL;
	}

	if (unlikely(vma->vm_end <= vma->vm_start)) {
		DPU_CMDLIST_ERROR("vma area is invalid!");
		return -1;
	}

	size = vma->vm_end - vma->vm_start;
	pool = get_dksm_mem_pool();
	if (size > pool->pool_size) {
		DPU_CMDLIST_ERROR("size is invalid!, %lu, %u\n", size, pool->pool_size);
		return -EINVAL;
	}

	vma->vm_page_prot = pgprot_writecombine(vma->vm_page_prot);
	ret = remap_pfn_range(vma, vma->vm_start, pool->pool_phy_addr >> PAGE_SHIFT,
			size, vma->vm_page_prot);
	if (ret) {
		DPU_CMDLIST_ERROR("failed to remap_pfn_range! ret=%d\n", ret);
		return -EINVAL;
	}

	return ret;
}

static int handle_cmdlist_frame_create(struct file *filp, void __user *arg)
{
	struct cmdlist_frame_create_param param;
	long ret;

	ret = copy_from_user(&param, arg, sizeof(param));
	if (ret) {
		DPU_CMDLIST_ERROR("copy_from_user fail");
		return -EINVAL;
	}

	param.frame_id = cmdlist_frame_create(param.cmdlist_top_type);
	if (!is_cmdlist_node(param.frame_id)) {
		DPU_CMDLIST_ERROR("cmdlist_frame_create fail");
		return -EINVAL;
	}

	ret = copy_to_user(arg, &param, sizeof(param));
	if (ret) {
		DPU_CMDLIST_ERROR("copy_to_user fail");
		return -EINVAL;
	}

	return 0;
}

static int handle_cmdlist_node_create(struct file *filp, void __user *arg)
{
	struct cmdlist_node_create_param param;
	struct cmdlist_node *node;
	s64 n_id;
	long ret;

	ret = copy_from_user(&param, arg, sizeof(param));
	if (ret) {
		DPU_CMDLIST_ERROR("copy_from_user fail");
		return -EINVAL;
	}

	n_id = cmdlist_node_create(param.ch_id, param.type,
			param.wait_event, param.cmdlist_top_type);
	if (!is_cmdlist_node(n_id)) {
		DPU_CMDLIST_ERROR("cmdlist_node_create fail, %llx", n_id);
		return -EINVAL;
	}

	node = get_cmdlist_node(n_id);
	if (unlikely(!node)) {
		DPU_CMDLIST_ERROR("get_cmdlist_node fail, %llx", n_id);
		return -EINVAL;
	}

	if (param.async_enable) {
		node->fence = (void *)dpu_alloc_acquire_fence(&node->lock, (u32)n_id);
		DPU_CMDLIST_DEBUG("Create fence %pK for async node\n", node->fence);
	}

	param.mem_offset = dksm_mem_pool_offset(node->header_addr);
	param.limit_idx = MINI_NODE_CONFIG_LIMIT_IDX;
	param.node_id = node->id;
	ret = copy_to_user(arg, &param, sizeof(param));
	if (ret) {
		DPU_CMDLIST_ERROR("copy_to_user fail");
		return -EINVAL;
	}

	DPU_CMDLIST_DEBUG("create cmdlist node success, id: %llx\n", n_id);

	return 0;
}

static int handle_cmdlist_node_destroy(void __user *arg)
{
	s64 n_id;
	long ret;

	ret = copy_from_user(&n_id, arg, sizeof(n_id));
	if (ret) {
		DPU_CMDLIST_ERROR("copy_from_user fail");
		return -EINVAL;
	}

	cmdlist_node_delete(n_id);

	return 0;
}

static int handle_cmdlist_node_dump(void __user *arg)
{
	struct cmdlist_node *node;
	s64 n_id;
	long ret;

	ret = copy_from_user(&n_id, arg, sizeof(n_id));
	if (ret) {
		DPU_CMDLIST_ERROR("copy_from_user fail");
		return -EINVAL;
	}

	node = get_cmdlist_node(n_id);
	cmdlist_node_dump(node);

	return 0;
}

static int handle_cmdlist_node_sync(void __user *arg)
{
	struct cmdlist_node_sync_param param;
	struct cmdlist_node *node;
	struct mini_node *mnode;
	long ret;

	ret = copy_from_user(&param, arg, sizeof(param));
	if (ret) {
		DPU_CMDLIST_ERROR("copy_from_user fail");
		return -EINVAL;
	}

	node = get_cmdlist_node(param.node_id);
	if (!node) {
		DPU_CMDLIST_ERROR("get_cmdlist_node fail");
		return -EINVAL;
	}

	mnode = list_last_entry(&node->mini_node_list, struct mini_node, head);
	mnode->current_index = param.curr_index;
	node->last_info.cfg_info = param.last_cfg_info;
	if (!param.config_done) {
		/* to alloc new mini node */
		if (cmdlist_alloc_mini_node(node)) {
			DPU_CMDLIST_ERROR("cmdlist_alloc_mini_node fail");
			return -EINVAL;
		}

		mnode = list_last_entry(&node->mini_node_list, struct mini_node, head);
		param.mem_offset = dksm_mem_pool_offset(mnode->header_addr);
		param.limit_idx = MINI_NODE_CONFIG_LIMIT_IDX;
		ret = copy_to_user(arg, &param, sizeof(param));
		if (ret) {
			DPU_CMDLIST_ERROR("copy_to_user fail");
			return -EINVAL;
		}
	} else {
		/* signal the async fence */
		if (node->fence != NULL) {
			dpu_acquire_fence_signal_release((struct dma_fence *)node->fence);
			node->fence = NULL;
		}
	}

	return 0;
}

static int handle_cmdlist_info_get(void __user *arg)
{
	struct dksm_mem_pool *pool;
	struct cmdlist_base *base;
	struct cmdlist_info info;
	long ret;

	ret = copy_from_user(&info, arg, sizeof(info));
	if (ret) {
		DPU_CMDLIST_ERROR("copy_from_user fail");
		return -EINVAL;
	}

	base = get_cmdlist_instance(info.cmdlist_top_type);
	if (!base)
		return -EINVAL;

	pool = get_dksm_mem_pool();
	info.rch_count = (info.cmdlist_top_type == CMDLIST_TOP_VEU_TYPE) ? VEU_RCH_MAX : RCH_MAX;
	info.channel_count = base->channel_count;
	info.buffer_size = pool->pool_size;

	ret = copy_to_user(arg, &info, sizeof(info));
	if (ret) {
		DPU_CMDLIST_ERROR("copy_to_user fail");
		return -EINVAL;
	}

	return 0;
}

static long cmdlist_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
	int ret = -EINVAL;

	switch (cmd) {
	case DPU_CMDLIST_FRAME_CREATE:
		ret = handle_cmdlist_frame_create(filp, (void __user *)(uintptr_t)arg);
		break;
	case DPU_CMDLIST_NODE_CREATE:
		ret = handle_cmdlist_node_create(filp, (void __user *)(uintptr_t)arg);
		break;
	case DPU_CMDLIST_NODE_DESTROY:
		ret = handle_cmdlist_node_destroy((void __user *)(uintptr_t)arg);
		break;
	case DPU_CMDLIST_NODE_DUMP:
		ret = handle_cmdlist_node_dump((void __user *)(uintptr_t)arg);
		break;
	case DPU_CMDLIST_NODE_SYNC:
		ret = handle_cmdlist_node_sync((void __user *)(uintptr_t)arg);
		break;
	case DPU_CMDLIST_INFO_GET:
		ret = handle_cmdlist_info_get((void __user *)(uintptr_t)arg);
		break;
	default:
		DPU_CMDLIST_ERROR("Unknown ioctl (%u)!", cmd);
		break;
	}

	return ret;
}

static const struct file_operations cmdlist_ops = {
	.owner = THIS_MODULE,
	.open = cmdlist_open,
	.release = cmdlist_release,
	.mmap = cmdlist_mmap,
	.compat_ioctl = cmdlist_ioctl,
	.unlocked_ioctl = cmdlist_ioctl,
};

static int cmdlist_parse_dts(char *name, struct device *dev, void **reg_base,
		u32 *cmdlist_offset, u32 *ctl_top_offset, u32 *channel_count)
{
	char dt_key[32];
	u64 reg_phy_base;
	u32 reg_len;
	int ret;

	snprintf(dt_key, sizeof(dt_key), "%s-reg-base", name);
	ret = of_property_read_u64(dev->of_node, dt_key, &reg_phy_base);
	if (ret) {
		DPU_CMDLIST_ERROR("failed to parse %s", dt_key);
		return ret;
	}

	snprintf(dt_key, sizeof(dt_key), "%s-reg-len", name);
	ret = of_property_read_u32(dev->of_node, dt_key, &reg_len);
	if (ret) {
		DPU_CMDLIST_ERROR("failed to parse %s", dt_key);
		return ret;
	}

	*reg_base = ioremap(reg_phy_base, reg_len);
	if (!(*reg_base)) {
		DPU_CMDLIST_ERROR("failed to ioremap %s", name);
		return -EINVAL;
	}

	snprintf(dt_key, sizeof(dt_key), "%s-cmdlist-offset", name);
	ret = of_property_read_u32(dev->of_node, dt_key, cmdlist_offset);
	if (ret) {
		DPU_CMDLIST_ERROR("failed to parse %s", dt_key);
		return ret;
	}

	snprintf(dt_key, sizeof(dt_key), "%s-cmdlist-channel-count", name);
	ret = of_property_read_u32(dev->of_node, dt_key, channel_count);
	if (ret) {
		DPU_CMDLIST_ERROR("failed to parse %s", dt_key);
		return ret;
	}

	snprintf(dt_key, sizeof(dt_key), "%s-ctl-top-offset", name);
	ret = of_property_read_u32(dev->of_node, dt_key, ctl_top_offset);
	if (ret) {
		DPU_CMDLIST_ERROR("failed to parse %s", dt_key);
		return ret;
	}

	DPU_CMDLIST_DEBUG("reg_base = 0x%pK\n", *reg_base);
	DPU_CMDLIST_DEBUG("cmdlist_offset = 0x%x\n", *cmdlist_offset);
	DPU_CMDLIST_DEBUG("cmdlist-channel = %d\n", *channel_count);
	DPU_CMDLIST_DEBUG("ctl_top_offset = 0x%x\n", *ctl_top_offset);

	return 0;
}

static int cmdlist_bind(struct device *dev, struct device *master, void *data)
{
	u32 cmdlist_offset;
	u32 ctl_top_offset;
	int channel_count;
	void *reg_base;
	int ret;

	DPU_CMDLIST_DEBUG("+");

	ret = cmdlist_parse_dts("dpu", dev, &reg_base, &cmdlist_offset,
			&ctl_top_offset, &channel_count);
	if (ret)
		return ret;
	ret = dpu_cmdlist_init(reg_base, channel_count, cmdlist_offset,
			ctl_top_offset, CMDLIST_TOP_DPU);
	if (ret)
		return ret;

	ret = cmdlist_parse_dts("veu", dev, &reg_base, &cmdlist_offset,
			&ctl_top_offset, &channel_count);
	if (ret)
		goto dpu_cmdlist_deinit;
	ret = dpu_cmdlist_init(reg_base, channel_count, cmdlist_offset,
			ctl_top_offset,	CMDLIST_TOP_VEU);
	if (ret)
		goto dpu_cmdlist_deinit;

	ret = dksm_mem_pool_init(master);
	if (ret)
		goto veu_cmdlist_deinit;

	dpu_wfd_sink_cmdlist_init();

	return 0;

veu_cmdlist_deinit:
	dpu_cmdlist_deinit(CMDLIST_TOP_VEU);
dpu_cmdlist_deinit:
	dpu_cmdlist_deinit(CMDLIST_TOP_DPU);
	return ret;
}

static void cmdlist_unbind(struct device *dev,
		struct device *master, void *data)
{
	dpu_wfd_sink_cmdlist_deinit();
	dpu_cmdlist_deinit(CMDLIST_TOP_VEU);
	dpu_cmdlist_deinit(CMDLIST_TOP_DPU);
}

static const struct component_ops cmdlist_component_ops = {
	.bind = cmdlist_bind,
	.unbind = cmdlist_unbind,
};

static int cmdlist_pdev_probe(struct platform_device *pdev)
{
	struct dpu_cmdlist_private *cmd_priv = &g_cmdlist_priv;
	int ret;

	ret = dma_coerce_mask_and_coherent(&pdev->dev, DMA_BIT_MASK(64));
	if (ret)
		DPU_CMDLIST_ERROR("dma_set_mask_and_coherent failed (%d)\n", ret);

	cmd_priv->chrdev.name = CMDLIST_DRV_NAME;
	cmd_priv->chrdev.fops = &cmdlist_ops;
	cmd_priv->chrdev.drv_data = cmd_priv;
	ret = dksm_create_chrdev(&cmd_priv->chrdev);
	if (ret) {
		DPU_ERROR("create %s chrdev failed\n", cmd_priv->chrdev.name);
		return ret;
	}

	return component_add(&pdev->dev, &cmdlist_component_ops);
}

static void cmdlist_chr_destroy(void)
{
	struct dpu_cmdlist_private *cmd_priv = &g_cmdlist_priv;

	dksm_destroy_chrdev(&cmd_priv->chrdev);
}

static void cmdlist_pdev_remove(struct platform_device *pdev)
{
	cmdlist_chr_destroy();
	release_cmdlist_instance();
}

static struct platform_driver cmdlist_platform_driver = {
	.probe = cmdlist_pdev_probe,
	.remove = cmdlist_pdev_remove,
	.driver = {
		.name = CMDLIST_DRV_NAME,
		.owner = THIS_MODULE,
		.of_match_table = cmdlist_dt_match,
	},
};

int dpu_cmdlist_drv_register(void)
{
	return platform_driver_register(&cmdlist_platform_driver);
}

void dpu_cmdlist_drv_unregister(void)
{
	platform_driver_unregister(&cmdlist_platform_driver);
}
