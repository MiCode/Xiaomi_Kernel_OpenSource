// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2025 XiaoMi, Inc.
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

#include <linux/scatterlist.h>
#include <drm/drm_property.h>
#include <linux/dma-buf.h>
#include <drm/drm.h>
#if IS_ENABLED(CONFIG_XRING_SLC)
#include <soc/xring/xring_slc_helper.h>
#endif

#include "dpu_hw_post_pipe_top.h"
#include "dpu_hw_dsc_wdma_ops.h"
#include "dpu_hw_dmmu_tbu_ops.h"
#include "dpu_hw_scene_ctl.h"
#include "dpu_hw_dsc_wdma.h"
#include "dpu_buf_sync.h"
#include "dksm_iommu.h"
#include "dpu_crtc.h"
#include "dpu_dscw.h"
#include "dpu_drv.h"
#include "dpu_kms.h"

static struct dpu_dscw_ctx g_dscw_ctx;

static struct dpu_dscw_ctx *dpu_get_dscw_ctx(void)
{
	return &g_dscw_ctx;
}

int dpu_dscw_create_blob_properties(struct drm_crtc *crtc, struct dpu_crtc *dpu_crtc)
{
	struct drm_property *prop;

	prop = drm_property_create(crtc->dev, DRM_MODE_PROP_BLOB,
			"dscw_blob_prop", 0);
	if (!prop) {
		DPU_ERROR("drm_property_create fail: dscw_blob_prop\n");
		return -ENOMEM;
	}
	drm_object_attach_property(&crtc->base, prop, 0);
	dpu_crtc->dscw_blob_prop = prop;
	dpu_crtc->dscw_blob_size = sizeof(struct dpu_dscw_prop_cfg);
	return 0;
}

int dpu_dscwr_get_buf_addr_info(struct drm_crtc *crtc, struct dma_buf *dmabuf,
		struct dpu_dscwr_buf_addr_info *buf_addr_info)
{
	struct iommu_format_info format_info = {0};
	struct dma_buf_attachment *attach;
	struct iova_domain *iova_dom;
	struct sg_table *sgt;

	if (IS_ERR_OR_NULL(dmabuf)) {
		DPU_ERROR("dmabuf:0x%llx, error=%ld\n", (u64)(uintptr_t)dmabuf, PTR_ERR(dmabuf));
		return -EINVAL;
	}

	attach = dma_buf_attach(dmabuf, crtc->dev->dev);
	if (IS_ERR_OR_NULL(attach)) {
		DPU_ERROR("failed to attach the dmabuf\n");
		return -EINVAL;
	}

	sgt = dma_buf_map_attachment(attach, DMA_TO_DEVICE);
	if (IS_ERR_OR_NULL(sgt)) {
		DPU_ERROR("failed to map dma buf to get sgt\n");
		dma_buf_detach(dmabuf, attach);
		return -EINVAL;
	}

	iova_dom = dksm_iommu_map_dmabuf(dmabuf, sgt, &format_info);
	if (IS_ERR_OR_NULL(iova_dom)) {
		DPU_ERROR("dksm_iommu_map_dmabuf fail\n");
		dma_buf_unmap_attachment(attach, sgt, DMA_FROM_DEVICE);
		dma_buf_detach(dmabuf, attach);
		return -EINVAL;
	}

	buf_addr_info->paddr = sg_phys(sgt->sgl);
	buf_addr_info->iova = iova_dom->iova;
	buf_addr_info->tlb_pa = iova_dom->tlb_pa;

	dma_buf_unmap_attachment(attach, sgt, DMA_FROM_DEVICE);
	dma_buf_detach(dmabuf, attach);
	return 0;
}

void dpu_dscw_buf_lock(struct dpu_crtc_state *dpu_crtc_state, struct list_head *lock_list)
{
	struct dpu_dscw_prop_cfg *dscw_prop_cfg;
	struct dpu_buf_sync *node = NULL;
	struct dma_buf *dma_buf = NULL;

	if (!dpu_crtc_state->dscw_blob_ptr)
		return;
	dscw_prop_cfg = (struct dpu_dscw_prop_cfg *)dpu_crtc_state->dscw_blob_ptr->data;

	if (!dscw_prop_cfg->sel)
		return;

	dma_buf = dma_buf_get(dscw_prop_cfg->sharefd);
	if (IS_ERR_OR_NULL(dma_buf)) {
		DPU_INFO("dma_buf_get failed for fd=%lld, error=%ld\n", dscw_prop_cfg->sharefd,
				PTR_ERR(dma_buf));
		dscw_prop_cfg->sel = DPU_DSCW_TYPE_NONE;
		return;
	}

	node = kzalloc(sizeof(*node), GFP_KERNEL);
	if (!node) {
		DPU_WARN("no mem, alloc failed\n");
		dma_buf_put(dma_buf);
		return;
	}

	node->frame_no = dpu_crtc_state->frame_no;
	node->sharefd = dscw_prop_cfg->sharefd;
	node->dmabuf = dma_buf;
	list_add_tail(&node->list_node, lock_list);
	IOMMU_DEBUG("lock fd:%lld, dmabuf:0x%llx, frame_no:%llu\n",
			node->sharefd, (u64)(uintptr_t)node->dmabuf, node->frame_no);

	dpu_dscwr_get_buf_addr_info(dpu_crtc_state->base.crtc, dma_buf, &dpu_crtc_state->dscw_buf_addr_info);
}

void dpu_dscw_get_prop_cfg(struct dpu_dscw_cfg *dscw_cfg, struct dpu_crtc_state *dpu_crtc_state)
{
	struct dpu_dscw_prop_cfg *dscw_prpo_cfg;

	if (!dpu_crtc_state->dscw_blob_ptr) {
		dscw_cfg->sel = DPU_DSCW_TYPE_NONE;
		return;
	}

	dscw_prpo_cfg = (struct dpu_dscw_prop_cfg *)dpu_crtc_state->dscw_blob_ptr->data;

	dscw_cfg->sel = dscw_prpo_cfg->sel;
	dscw_cfg->stride = dscw_prpo_cfg->stride;
	dscw_cfg->hsize = dscw_prpo_cfg->hsize;
	dscw_cfg->vsize = dscw_prpo_cfg->vsize;
	dscw_cfg->base_addr_offset = dscw_prpo_cfg->base_addr_offset;
	dscw_cfg->sharefd = dscw_prpo_cfg->sharefd;
	dscw_cfg->dd_format = dscw_prpo_cfg->dd_format;
	dscw_cfg->dd_slice_id = dscw_prpo_cfg->dd_slice_id;
	dscw_cfg->dd_crop_left = dscw_prpo_cfg->dd_crop_left;
	dscw_cfg->dd_crop_right = dscw_prpo_cfg->dd_crop_right;
	dscw_cfg->dd_crop_top = dscw_prpo_cfg->dd_crop_top;
	dscw_cfg->dd_crop_bottom = dscw_prpo_cfg->dd_crop_bottom;
	dscw_cfg->buf_addr_info = dpu_crtc_state->dscw_buf_addr_info;
}

static enum dd_crossbar_output dpu_dscw_get_dd_crossbar_type(enum dpu_dscw_type sel)
{
	switch (sel) {
	case DPU_DSCW_TYPE_DSC:
		return DD_CROSSBAR_DSC;
	case DPU_DSCW_TYPE_DEBURNIN:
		return DD_CROSSBAR_DEBURNIN;
	default:
		return DD_CROSSBAR_NONE;
	}
	return DD_CROSSBAR_NONE;
}

static int dpu_dscw_dd_crossbar_cfg(struct drm_crtc *crtc, struct dpu_dscw_cfg *dscw_cfg)
{
	struct dpu_hw_outctrl_pre_cmps_special *pre0_cmps0_special;
	struct dpu_drm_device *dpu_drm_dev;
	struct post_pipe_cfg cfg = {0};
	struct dpu_kms *dpu_kms;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	pre0_cmps0_special = &dpu_kms->virt_ctrl.virt_hw_pre0_cmps0[drm_crtc_index(crtc)];
	if (!pre0_cmps0_special || !pre0_cmps0_special->ops.dd_crossbar_config) {
		DPU_ERROR("pre0_cmps0_special or ops is null\n");
		return -EINVAL;
	}

	cfg.use_cmdlist = dscw_cfg->use_cmdlist;
	cfg.dd_crossbar = dpu_dscw_get_dd_crossbar_type(dscw_cfg->sel);
	cfg.sbs_mode = dscw_cfg->sbs_mode;
	pre0_cmps0_special->ops.dd_crossbar_config(&pre0_cmps0_special->hw, &cfg);
	return 0;
}

static enum module_type dpu_dscw_get_mmu_module_type(enum dpu_dscw_type sel)
{
	switch (sel) {
	case DPU_DSCW_TYPE_DSC:
		return MODULE_DSC_WDMA;
	case DPU_DSCW_TYPE_DEBURNIN:
		return MODULE_DEBURNIN_WDMA;
	default:
		return -EINVAL;
	}
	return -EINVAL;
}

static int dpu_dscw_postpipe_cfg(struct drm_crtc *crtc, struct dpu_dscw_cfg *dscw_cfg)
{
	struct post_pipe_dd_wdma_cfg dd_wdma_cfg = {0};
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct dpu_crtc *dpu_crtc;

	dpu_crtc = to_dpu_crtc(crtc);
	if (!dpu_crtc) {
		DPU_ERROR("dpu_crtc is null\n");
		return -EINVAL;
	}

	hw_post_pipe_top = dpu_crtc->hw_post_pipe_top;
	if (!hw_post_pipe_top || !hw_post_pipe_top->ops.dd_wdma_config) {
		DPU_ERROR("hw_post_pipe_top or ops is null\n");
		return -EINVAL;
	}

	dd_wdma_cfg.dd_crop_en = (dscw_cfg->sel == DPU_DSCW_TYPE_DEBURNIN);
	dd_wdma_cfg.dd_crop_left = dscw_cfg->dd_crop_left;
	dd_wdma_cfg.dd_crop_right = dscw_cfg->dd_crop_right;
	dd_wdma_cfg.dd_crop_top = dscw_cfg->dd_crop_top;
	dd_wdma_cfg.dd_crop_bottom = dscw_cfg->dd_crop_bottom;
	dd_wdma_cfg.dd_wb_format = dscw_cfg->dd_format;
	dd_wdma_cfg.use_cmdlist = dscw_cfg->use_cmdlist;
	DPU_DEBUG("dd crop : %d %d %d %d fmt:%u\n",
		dd_wdma_cfg.dd_crop_left, dd_wdma_cfg.dd_crop_right, dd_wdma_cfg.dd_crop_top,
		dd_wdma_cfg.dd_crop_bottom, dd_wdma_cfg.dd_wb_format);
	hw_post_pipe_top->ops.dd_wdma_config(&hw_post_pipe_top->hw, &dd_wdma_cfg);
	return 0;
}

static int dpu_dscw_wdma_cfg(struct drm_crtc *crtc, struct dpu_dscw_cfg *dscw_cfg)
{
	struct dpu_dscwr_buf_addr_info *buf_addr_info;
	struct dsc_wr_layer_cfg layer_cfg = {0};
	struct framebuffer_info fb_info = {0};
	struct dsc_wr_axi_cfg axi_cfg = {0};
	struct dpu_hw_dsc_wdma *hw_dsc_wdma;
	struct dpu_crtc *dpu_crtc;

	dpu_crtc = to_dpu_crtc(crtc);
	hw_dsc_wdma = dpu_crtc->hw_dsc_wdma;
	if (!hw_dsc_wdma || !hw_dsc_wdma->ops.layer_config || !hw_dsc_wdma->ops.axi_cfg ||
			!hw_dsc_wdma->ops.mmu_tbu_config) {
		DPU_ERROR("hw_dsc_wdma or ops is null\n");
		return -EINVAL;
	}

	if (!dscw_cfg->buf_addr_info.paddr) {
		DPU_ERROR("buf_addr_info is invalid\n");
		return -EINVAL;
	}
	buf_addr_info = &dscw_cfg->buf_addr_info;

	layer_cfg.hsize = dscw_cfg->hsize;
	layer_cfg.vsize = dscw_cfg->vsize;
	layer_cfg.stride = dscw_cfg->stride;
	layer_cfg.wdma_base_addr = (g_dpu_dmmu_enable ? buf_addr_info->iova : buf_addr_info->paddr) + dscw_cfg->base_addr_offset;
	layer_cfg.use_cmdlist = dscw_cfg->use_cmdlist;
	DPU_DEBUG("hsize:%d vsize:%d stride:%d addr:0x%llx(iova 0x%llx, pa 0x%llx, offset 0x%llx)\n",
		layer_cfg.hsize, layer_cfg.vsize, layer_cfg.stride, layer_cfg.wdma_base_addr,
		buf_addr_info->iova, buf_addr_info->paddr, dscw_cfg->base_addr_offset);
	hw_dsc_wdma->ops.layer_config(&hw_dsc_wdma->hw, &layer_cfg);

	axi_cfg.dd_in_data_32byte_align_en = 1;
	axi_cfg.use_cmdlist = dscw_cfg->use_cmdlist;
	DPU_DEBUG("dd_in_data_32byte_align_en:%d\n", axi_cfg.dd_in_data_32byte_align_en);
	hw_dsc_wdma->ops.axi_cfg(&hw_dsc_wdma->hw, &axi_cfg);

	fb_info.plane_num = 1;
	fb_info.iova = buf_addr_info->iova;
	fb_info.tlb_pa = buf_addr_info->tlb_pa;
	fb_info.is_afbc = false;
	fb_info.pitches[0] = dscw_cfg->stride;
	fb_info.dmmu_en = g_dpu_dmmu_enable;
	fb_info.slc_en = dscw_cfg->slc_en;
	fb_info.use_cmdlist = dscw_cfg->use_cmdlist;
	fb_info.smmu_en_mode = g_dpu_smmu_enable_mode;
	fb_info.master_type = dpu_dscw_get_mmu_module_type(dscw_cfg->sel);
	DPU_DEBUG("iova 0x%llx, tlb_pa 0x%llx, dmmu_en:%d, smmu_en_mode:%d, slc_en:%d, module:%d\n",
			fb_info.iova, fb_info.tlb_pa, fb_info.dmmu_en,
			fb_info.smmu_en_mode, fb_info.slc_en, fb_info.master_type);
	hw_dsc_wdma->ops.mmu_tbu_config(&hw_dsc_wdma->hw, &fb_info);

	return 0;
}

static int dpu_dscw_mount_cfg(struct drm_crtc *crtc)
{
	struct dpu_hw_scene_ctl *hw_scene_ctl;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_kms *dpu_kms;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	hw_scene_ctl = dpu_kms->virt_pipeline[drm_crtc_index(crtc)].hw_scene_ctl;

	if (!hw_scene_ctl || !hw_scene_ctl->ops.dsc_wdma_mount) {
		DPU_ERROR("hw_scene_ctl or dsc_wdma_mount ops is null\n");
		return -EINVAL;
	}

	DPU_DEBUG("mount dscw to scene ctl[%d]\n", hw_scene_ctl->hw.blk_id);
	hw_scene_ctl->ops.dsc_wdma_mount(&hw_scene_ctl->hw, 0x1);
	return 0;
}

void dpu_dscw_commit(struct drm_crtc *crtc, struct dpu_dscw_cfg *dscw_cfg)
{
	struct dpu_dscw_ctx *dscw_ctx = dpu_get_dscw_ctx();
	unsigned long flags;
	int ret;

	/* dscw disable */
	if (dscw_cfg->sel == DPU_DSCW_TYPE_NONE)
		return;

	DPU_DEBUG("[dscw blob message] sel:%d stride:%d hsize:%d vsize:%d based_adr_offset:0x%llx sharefd:%lld\n",
			dscw_cfg->sel, dscw_cfg->stride, dscw_cfg->hsize, dscw_cfg->vsize,
			dscw_cfg->base_addr_offset, dscw_cfg->sharefd);
	DPU_DEBUG("[dscw blob message] paddr:0x%llx iova:0x%llx tlb_pa:0x%llx sbs:%d\n", dscw_cfg->buf_addr_info.paddr,
			dscw_cfg->buf_addr_info.iova, dscw_cfg->buf_addr_info.tlb_pa, dscw_cfg->sbs_mode);
	DPU_DEBUG("[dscw blob message] slice_id:%d format:%d crop:(%d, %d, %d, %d)\n",
			dscw_cfg->dd_slice_id, dscw_cfg->dd_format,
			dscw_cfg->dd_crop_left, dscw_cfg->dd_crop_top,
			dscw_cfg->dd_crop_right, dscw_cfg->dd_crop_bottom);

	ret = dpu_dscw_dd_crossbar_cfg(crtc, dscw_cfg);
	if (ret)
		goto exit;

	ret = dpu_dscw_postpipe_cfg(crtc, dscw_cfg);
	if (ret)
		goto exit;

	ret = dpu_dscw_wdma_cfg(crtc, dscw_cfg);
	if (ret)
		goto exit;

	ret = dpu_dscw_mount_cfg(crtc);
	if (ret)
		goto exit;

exit:
	if (dscw_cfg->sel == DPU_DSCW_TYPE_DEBURNIN) {
		spin_lock_irqsave(&dscw_ctx->watchdog_lock, flags);
		dscw_ctx->pending_count++;
		if (dscw_ctx->pending_count == 1)
			kthread_mod_delayed_work(
				&to_dpu_kms(crtc->dev)->virt_pipeline[drm_crtc_index(crtc)].commit_ctx.pipe_worker,
				&dscw_ctx->dscw_timeout_work,
				msecs_to_jiffies(DSCW_TIMEOUT_MS));
		spin_unlock_irqrestore(&dscw_ctx->watchdog_lock, flags);
	}

	if (ret)
		DPU_ERROR("dscw commit failed\n");
	else
		DPU_DEBUG("dscw commit success\n");
}

static void dpu_dscw_event_work_handler(struct kthread_work *work)
{
	struct dpu_dscw_ctx *dscw_ctx;
	struct dpu_drm_event_notify event;
	unsigned long flags = 0;
	struct drm_crtc *crtc;
	int dscw_success;
	int ret;

	dscw_ctx = container_of(work, struct dpu_dscw_ctx, dscw_event_work);
	if (!dscw_ctx) {
		DPU_ERROR("dscw_ctx is null\n");
		return;
	}

	DPU_DEBUG("+\n");

	spin_lock_irqsave(&dscw_ctx->event_lock, flags);
	while (!kfifo_is_empty(&dscw_ctx->event_fifo)) {
		crtc = dscw_ctx->crtc;
		ret = kfifo_out(&dscw_ctx->event_fifo, &dscw_success, sizeof(int));
		if (ret != sizeof(int))
			break;
		spin_unlock_irqrestore(&dscw_ctx->event_lock, flags);

		if (dscw_success)
			DPU_DEBUG("dscw_success:%d\n", dscw_success);
		else
			DPU_WARN("dscw_success:%d\n", dscw_success);
		event.length = sizeof(int);
		event.type = DRM_PRIVATE_EVENT_DSCW;
		event.object_id = crtc->base.id;
		event.object_type = DRM_MODE_OBJECT_CRTC;
		dpu_drm_event_notify(crtc->dev, &event, (u8 *)(&dscw_success));
		spin_lock_irqsave(&dscw_ctx->event_lock, flags);
	}
	spin_unlock_irqrestore(&dscw_ctx->event_lock, flags);
}

static void dpu_dscw_timeout_handler(struct kthread_work *work)
{
	struct kthread_delayed_work *delayed_work;
	struct dpu_dscw_ctx *dscw_ctx;

	DPU_WARN("dscw wait intr timeout, need notice!\n");

	delayed_work = container_of(work, struct kthread_delayed_work, work);
	dscw_ctx = container_of(delayed_work, struct dpu_dscw_ctx, dscw_timeout_work);
	if (!dscw_ctx) {
		DPU_ERROR("dscw_ctx is null\n");
		return;
	}

	dpu_dscw_event_notify(dscw_ctx->crtc, DSCW_EVENT_TYPE_WAIT_DD_FRAME_DONE_TIMEOUT);
}

void dpu_dscw_event_notify(struct drm_crtc *crtc, enum dscw_event_type type)
{
	struct dpu_dscw_ctx *dscw_ctx = dpu_get_dscw_ctx();
	bool need_mod_delayed_work = false;
	bool need_cancel_delayed_work = false;
	unsigned long flags = 0;
	int dscw_success;
	int ret;

	if (crtc != dscw_ctx->crtc)
		return;

	DPU_DEBUG("dscw notify: %d\n", type);

	spin_lock_irqsave(&dscw_ctx->watchdog_lock, flags);
	if (dscw_ctx->pending_count <= 0) {
		spin_unlock_irqrestore(&dscw_ctx->watchdog_lock, flags);
		return;
	}

	if (type == DSCW_EVENT_TYPE_DD_FRAME_DONE) {
		dscw_ctx->pending_count--;
		if (dscw_ctx->pending_count > 0)
			need_mod_delayed_work = true;
		else
			need_cancel_delayed_work = true;
	} else if (type == DSCW_EVENT_TYPE_WAIT_DD_FRAME_DONE_TIMEOUT) {
		dscw_ctx->pending_count = 0;
	} else {
		spin_unlock_irqrestore(&dscw_ctx->watchdog_lock, flags);
		return;
	}
	spin_unlock_irqrestore(&dscw_ctx->watchdog_lock, flags);

	if (need_mod_delayed_work)
		kthread_mod_delayed_work(
			&to_dpu_kms(crtc->dev)->virt_pipeline[drm_crtc_index(crtc)].commit_ctx.pipe_worker,
			&dscw_ctx->dscw_timeout_work,
			msecs_to_jiffies(DSCW_TIMEOUT_MS));
	else if (need_cancel_delayed_work)
		kthread_cancel_delayed_work_sync(&dscw_ctx->dscw_timeout_work);

	spin_lock_irqsave(&dscw_ctx->event_lock, flags);
	dscw_success = type == DSCW_EVENT_TYPE_DD_FRAME_DONE;
	ret = kfifo_in(&dscw_ctx->event_fifo, &dscw_success, sizeof(int));
	spin_unlock_irqrestore(&dscw_ctx->event_lock, flags);
	if (ret != sizeof(int)) {
		DPU_ERROR("kfifo_in failed\n");
		return;
	}

	DPU_DEBUG("dscw_success:%d\n", dscw_success);
	kthread_queue_work(&to_dpu_kms(crtc->dev)->virt_pipeline[drm_crtc_index(crtc)].commit_ctx.pipe_worker,
		&dscw_ctx->dscw_event_work);
}

int dpu_dscw_ctx_init(void)
{
	struct dpu_dscw_ctx *dscw_ctx = dpu_get_dscw_ctx();
	int ret;

	spin_lock_init(&dscw_ctx->event_lock);
	spin_lock_init(&dscw_ctx->watchdog_lock);

	ret = kfifo_alloc(&dscw_ctx->event_fifo, DSCW_EVENT_FIFO_SIZE * sizeof(int), GFP_KERNEL);
	if (ret) {
		DPU_ERROR("alloc dscw event fifo failed\n");
		return -ENOMEM;
	}

	kthread_init_work(&dscw_ctx->dscw_event_work, dpu_dscw_event_work_handler);
	kthread_init_delayed_work(&dscw_ctx->dscw_timeout_work, dpu_dscw_timeout_handler);

	DPU_DEBUG("dscw ctx init success\n");
	return 0;
}

void dpu_dscw_ctx_deinit(void)
{
	struct dpu_dscw_ctx *dscw_ctx = dpu_get_dscw_ctx();

	kthread_cancel_delayed_work_sync(&dscw_ctx->dscw_timeout_work);
	kthread_cancel_work_sync(&dscw_ctx->dscw_event_work);
	kfifo_free(&dscw_ctx->event_fifo);
	WRITE_ONCE(dscw_ctx->crtc, NULL);
	DPU_DEBUG("dscw ctx deinit.\n");
}

void dpu_dscw_prepare(struct dpu_kms_module_param *param)
{
	struct dpu_dscw_ctx *dscw_ctx = dpu_get_dscw_ctx();
	struct drm_crtc *crtc;
	struct dpu_crtc *dpu_crtc;

	crtc = param->crtc;
	dpu_crtc = to_dpu_crtc(crtc);

	if (!dpu_crtc || !dpu_crtc->hw_mixer)
		return;

	if (dpu_crtc->hw_mixer->hw.blk_id == MIXER_0)
		WRITE_ONCE(dscw_ctx->crtc, crtc);
}
