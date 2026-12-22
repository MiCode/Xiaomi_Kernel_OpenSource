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
#include <linux/string.h>
#include <drm/drm.h>

#include "dpu_hw_dsc_rdma_top_ops.h"
#include "dpu_hw_post_pipe_top.h"
#include "dpu_hw_dsc_wdma_ops.h"
#include "dpu_hw_dmmu_tbu_ops.h"
#include "dpu_hw_scene_ctl.h"
#include "dpu_hw_dsc_wdma.h"
#include "dpu_hw_format.h"
#include "dpu_buf_sync.h"
#include "dksm_iommu.h"
#include "dpu_dscr.h"
#include "dpu_dscw.h"
#include "dpu_drv.h"
#include "dpu_kms.h"

#define DPU_DSCR_INVALID_CROP_W (16)
#define DPU_DSCR_INVALID_CROP_H (2)

int dpu_dscr_create_blob_properties(struct drm_crtc *crtc, struct dpu_crtc *dpu_crtc)
{
	struct drm_property *prop;

	prop = drm_property_create(crtc->dev, DRM_MODE_PROP_BLOB, "dscr_blob_prop", 0);
	if (!prop) {
		DPU_ERROR("drm_property_create fail: dscr_blob_prop\n");
		return -ENOMEM;
	}
	drm_object_attach_property(&crtc->base, prop, 0);
	dpu_crtc->dscr_blob_prop = prop;
	dpu_crtc->dscr_blob_size = sizeof(struct dpu_dscr_prop_cfg) * DPU_DSCR_HW_TYPE_MAX;
	return 0;
}

void dpu_dscr_buf_unlock_and_lock(struct dpu_crtc_state *dpu_crtc_state,
		struct list_head *lock_list)
{
	static struct dma_buf *old_dscr_bufs[DPU_DSCR_HW_TYPE_MAX];
	struct dma_buf *dma_buf;
	struct dpu_buf_sync *node = NULL;
	struct dpu_dscr_prop_cfg *dscr_prop_cfgs;

	if (!dpu_crtc_state->dscr_blob_ptr)
		return;
	dscr_prop_cfgs = (struct dpu_dscr_prop_cfg *)dpu_crtc_state->dscr_blob_ptr->data;

	for (int i = 0; i < DPU_DSCR_HW_TYPE_MAX; i++) {
		// unlock old buffer
		DPU_DEBUG("old dma_buf[%d]: 0x%llx\n", i, (u64)(uintptr_t)old_dscr_bufs[i]);
		if (!IS_ERR_OR_NULL(old_dscr_bufs[i])) {
			node = kzalloc(sizeof(*node), GFP_KERNEL);
			if (!node) {
				DPU_WARN("no mem, alloc failed, put old buffer directly\n");
				dma_buf_put(old_dscr_bufs[i]);
			} else {
				node->frame_no = dpu_crtc_state->frame_no;
				node->sharefd = 0;
				node->dmabuf = old_dscr_bufs[i];
				list_add_tail(&node->list_node, lock_list);
				DPU_DEBUG("add unlock fd:%lld, dmabuf:0x%llx, frame_no:%llu\n",
						node->sharefd, (u64)(uintptr_t)node->dmabuf, node->frame_no);
			}
			old_dscr_bufs[i] = NULL;
		}

		// lock new buffer
		if (dscr_prop_cfgs[i].sel) {
			dma_buf = dma_buf_get(dscr_prop_cfgs[i].sharefd);
			if (IS_ERR_OR_NULL(dma_buf))
				DPU_ERROR("dma_buf_get failed for fd=%lld, error=%ld\n", dscr_prop_cfgs[i].sharefd,
						PTR_ERR(dma_buf));
			else
				DPU_DEBUG("lock fd:%lld, dmabuf:0x%llx, frame_no:%llu\n", dscr_prop_cfgs[i].sharefd,
						(u64)(uintptr_t)dma_buf, dpu_crtc_state->frame_no);
			old_dscr_bufs[i] = dma_buf;
			dpu_dscwr_get_buf_addr_info(dpu_crtc_state->base.crtc, dma_buf, &dpu_crtc_state->dscr_buf_addr_info[i]);
		}
	}
}

void dpu_dscr_get_prop_cfg(struct dpu_dscr_cfg *dscr_cfgs, struct dpu_crtc_state *dpu_crtc_state)
{
	struct dpu_dscr_prop_cfg *dscr_prpo_cfg;

	if (!dpu_crtc_state->dscr_blob_ptr) {
		dscr_cfgs[DPU_DSCR_HW_TYPE_DEMURA].is_dirty = false;
		dscr_cfgs[DPU_DSCR_HW_TYPE_DD].is_dirty = false;
		return;
	}

	dscr_prpo_cfg = (struct dpu_dscr_prop_cfg *)dpu_crtc_state->dscr_blob_ptr->data;
	for (int i = 0; i < DPU_DSCR_HW_TYPE_MAX; i++) {
		dscr_cfgs[i].is_dirty = true;
		dscr_cfgs[i].sel = dscr_prpo_cfg[i].sel;
		dscr_cfgs[i].stride = dscr_prpo_cfg[i].stride;
		dscr_cfgs[i].width = dscr_prpo_cfg[i].width;
		dscr_cfgs[i].height = dscr_prpo_cfg[i].height;
		dscr_cfgs[i].base_addr_offset = dscr_prpo_cfg[i].base_addr_offset;
		dscr_cfgs[i].sharefd = dscr_prpo_cfg[i].sharefd;
		dscr_cfgs[i].buf_addr_info = dpu_crtc_state->dscr_buf_addr_info[i];
	}
}

static enum dsc_rd_pos dpu_dscr_get_rd_pos(enum dpu_dscr_type sel)
{
	switch (sel) {
	case DPU_DSCR_TYPE_DSC:
		return RD_POS_DSC;
	case DPU_DSCR_TYPE_DEBURNIN:
		return RD_POS_DEBURNIN;
	case DPU_DSCR_TYPE_DEMURA:
		return RD_POS_DRMURA;
	default:
		DPU_ERROR("invalid dscr type:%d\n", sel);
		return -EINVAL;
	}
	return -EINVAL;
}

static enum module_type dpu_dscr_get_mmu_module_type(enum dpu_dscr_type sel)
{
	switch (sel) {
	case DPU_DSCR_TYPE_DSC:
		return MODULE_DSC_RDMA;
	case DPU_DSCR_TYPE_DEBURNIN:
		return MODULE_DEBURNIN_RDMA;
	case DPU_DSCR_TYPE_DEMURA:
		return MODULE_DEMURA_RDMA;
	default:
		return -EINVAL;
	}
	return -EINVAL;
}

static int dpu_dscr_rdma_top_enable_cfg(struct drm_crtc *crtc, struct dpu_dscr_cfg *dscr_cfg)
{
	struct dpu_hw_dsc_rdma_top *hw_dsc_rdma_top;
	struct dsc_rd_depack_cfg depack_cfg = {0};
	struct dpu_crtc *dpu_crtc;

	dpu_crtc = to_dpu_crtc(crtc);
	hw_dsc_rdma_top = dpu_crtc->hw_dsc_rdma_top;
	if (!hw_dsc_rdma_top || !hw_dsc_rdma_top->ops.depack_cfg) {
		DPU_ERROR("hw_dsc_rdma_top or ops is null\n");
		return -EINVAL;
	}

	depack_cfg.rd_pos = dpu_dscr_get_rd_pos(dscr_cfg->sel);
	depack_cfg.sbs_mode = dscr_cfg->sbs_mode;
	if (!depack_cfg.sbs_mode)
		depack_cfg.dsi_port = dscr_cfg->dsi_port;
	DPU_DEBUG("rd_pos:%d sbs_mode:%d dsi_port:%d\n", depack_cfg.rd_pos, depack_cfg.sbs_mode,
			depack_cfg.dsi_port);
	hw_dsc_rdma_top->ops.depack_cfg(&hw_dsc_rdma_top->hw, &depack_cfg);

	return 0;
}

static int dpu_dscr_rdma_top_disable_cfg(struct drm_crtc *crtc, enum dpu_dscr_type sel)
{
	struct dpu_hw_dsc_rdma_top *hw_dsc_rdma_top;
	struct dpu_crtc *dpu_crtc;
	enum dsc_rd_pos rd_pos;

	dpu_crtc = to_dpu_crtc(crtc);

	hw_dsc_rdma_top = dpu_crtc->hw_dsc_rdma_top;
	if (!hw_dsc_rdma_top || !hw_dsc_rdma_top->ops.disable) {
		DPU_ERROR("hw_dsc_rdma_top or disable ops is null\n");
		return -EINVAL;
	}

	rd_pos = dpu_dscr_get_rd_pos(sel);
	hw_dsc_rdma_top->ops.disable(&hw_dsc_rdma_top->hw, rd_pos);
	return 0;
}

static int dpu_dscr_rdma_cfg(struct drm_crtc *crtc, struct dpu_dscr_cfg *dscr_cfg)
{
	struct dpu_dscwr_buf_addr_info *buf_addr_info;
	struct dsc_rd_layer_cfg layer_cfg = {0};
	struct framebuffer_info fb_info = {0};
	struct dpu_hw_dsc_rdma *hw_dsc_rdma;
	struct dpu_crtc *dpu_crtc;

	dpu_crtc = to_dpu_crtc(crtc);

	if (dscr_cfg->sel == DPU_DSCR_TYPE_DEMURA)
		hw_dsc_rdma = dpu_crtc->hw_dsc_rdma_demura;
	else
		hw_dsc_rdma = dpu_crtc->hw_dsc_rdma;

	if (!hw_dsc_rdma || !hw_dsc_rdma->ops.layer_config || !hw_dsc_rdma->ops.mmu_tbu_config) {
		DPU_ERROR("hw_dsc_rdma or ops is null\n");
		return -EINVAL;
	}

	if (!dscr_cfg->buf_addr_info.paddr) {
		DPU_ERROR("[sel:%d] buf_addr_info is invalid\n", dscr_cfg->sel);
		return -EINVAL;
	}
	buf_addr_info = &dscr_cfg->buf_addr_info;

	layer_cfg.width = dscr_cfg->width;
	layer_cfg.height = dscr_cfg->height;
	layer_cfg.stride = dscr_cfg->stride;
	layer_cfg.rdma_base_addr = (g_dpu_dmmu_enable ? buf_addr_info->iova : buf_addr_info->paddr) + dscr_cfg->base_addr_offset;
	layer_cfg.use_cmdlist = dscr_cfg->use_cmdlist;
	DPU_DEBUG("[sel:%d] width:%d height:%d stride:%d addr:0x%llx(iova 0x%llx, pa 0x%llx, offset 0x%llx)\n",
		dscr_cfg->sel, layer_cfg.width, layer_cfg.height, layer_cfg.stride, layer_cfg.rdma_base_addr,
		buf_addr_info->iova, buf_addr_info->paddr, dscr_cfg->base_addr_offset);
	hw_dsc_rdma->ops.layer_config(&hw_dsc_rdma->hw, &layer_cfg);

	fb_info.dmmu_en = g_dpu_dmmu_enable;
	fb_info.smmu_en_mode = g_dpu_smmu_enable_mode;
	fb_info.slc_en = dscr_cfg->slc_en;
	fb_info.plane_num = 1;
	fb_info.iova = buf_addr_info->iova;
	fb_info.tlb_pa = buf_addr_info->tlb_pa;
	fb_info.is_afbc = false;
	fb_info.master_type = dpu_dscr_get_mmu_module_type(dscr_cfg->sel);
	fb_info.use_cmdlist = dscr_cfg->use_cmdlist;
	fb_info.pitches[0] = dscr_cfg->stride;
	DPU_DEBUG("dmmu:%d smmu_en_mode:%d slc:%d module:%d iova:0x%llx tlb pa:0x%llx\n",
		fb_info.dmmu_en, fb_info.smmu_en_mode, fb_info.slc_en, fb_info.master_type, fb_info.iova, fb_info.tlb_pa);
	hw_dsc_rdma->ops.mmu_tbu_config(&hw_dsc_rdma->hw, &fb_info);

	return 0;
}

static int dpu_dscr_mount_cfg(struct drm_crtc *crtc, int enable)
{
	struct dpu_virt_pipeline *virt_pipeline;
	struct dpu_hw_scene_ctl *hw_scene_ctl;
	struct dpu_drm_device *dpu_drm_dev;
	struct dpu_kms *dpu_kms;
	u32 pipe_id;

	dpu_drm_dev = to_dpu_drm_dev(crtc->dev);
	dpu_kms = dpu_drm_dev->dpu_kms;
	pipe_id = drm_crtc_index(crtc);
	virt_pipeline = &dpu_kms->virt_pipeline[pipe_id];
	hw_scene_ctl = virt_pipeline->hw_scene_ctl;
	if (!hw_scene_ctl || !hw_scene_ctl->ops.dsc_rdma_mount) {
		DPU_ERROR("hw_scene_ctl or dsc_rdma_mount ops is null\n");
		return -EINVAL;
	}

	DPU_DEBUG("%s dscr to scene ctl[%d]\n", enable ? "mount" : "unmount",
			hw_scene_ctl->hw.blk_id);
	hw_scene_ctl->ops.dsc_rdma_mount(&hw_scene_ctl->hw, enable);
	return 0;
}


static int dpu_dscr_enable(struct drm_crtc *crtc, struct dpu_dscr_cfg *dscr_cfg)
{
	int ret;

	ret = dpu_dscr_rdma_top_enable_cfg(crtc, dscr_cfg);
	if (ret) {
		DPU_ERROR("[sel:%d] dpu_dscr_rdma_top_cfg fail\n", dscr_cfg->sel);
		return -EINVAL;
	}

	ret = dpu_dscr_rdma_cfg(crtc, dscr_cfg);
	if (ret) {
		DPU_ERROR("[sel:%d] dpu_dscr_rdma_cfg fail\n", dscr_cfg->sel);
		return -EINVAL;
	}
	DPU_DEBUG("[sel:%d] dsc rdma enabled\n", dscr_cfg->sel);
	return 0;
}

static void dpu_dscr_disable_all(struct drm_crtc *crtc)
{
	dpu_dscr_rdma_top_disable_cfg(crtc, DPU_DSCR_TYPE_DSC);
	dpu_dscr_rdma_top_disable_cfg(crtc, DPU_DSCR_TYPE_DEBURNIN);
	dpu_dscr_rdma_top_disable_cfg(crtc, DPU_DSCR_TYPE_DEMURA);
	dpu_dscr_mount_cfg(crtc, 0);
	DPU_DEBUG("dsc rdma disabled\n");
}

void dpu_dscr_commit(struct drm_crtc *crtc, struct dpu_dscr_cfg *dscr_cfgs)
{
	static struct dpu_dscr_cfg old_dscr_cfgs[DPU_DSCR_HW_TYPE_MAX] = {0};
	struct dpu_virt_pipeline *virt_pipe;
	struct dpu_dscr_cfg dmr_dscr_cfg = {0};
	struct dpu_dscr_cfg dd_dscr_cfg = {0};
	struct dsi_display_info *pinfo;
	bool is_dirty;
	u32 pipe_id;
	u8 ret = 0;

	is_dirty = dscr_cfgs[DPU_DSCR_HW_TYPE_DEMURA].is_dirty || dscr_cfgs[DPU_DSCR_HW_TYPE_DD].is_dirty;

	if (!is_dirty) {
		if (need_restore_after_idle(crtc, IDLE_RESTART_ALL_PARTIONS) &&
				(old_dscr_cfgs[0].sel || old_dscr_cfgs[1].sel)) {
			dscr_cfgs = old_dscr_cfgs;
			DPU_DEBUG("restore register after idle\n");
		} else {
			return;
		}
	}

	dmr_dscr_cfg = dscr_cfgs[DPU_DSCR_HW_TYPE_DEMURA];
	dd_dscr_cfg = dscr_cfgs[DPU_DSCR_HW_TYPE_DD];

	if (!dmr_dscr_cfg.sel && !dd_dscr_cfg.sel) {
		dpu_dscr_disable_all(crtc);
		goto exit;
	}

	pipe_id = drm_crtc_index(crtc);
	virt_pipe = &to_dpu_kms(crtc->dev)->virt_pipeline[pipe_id];
	pinfo = dsi_display_info_get(virt_pipe->dsi_connector);
	if (IS_ERR_OR_NULL(pinfo)) {
		DPU_ERROR("get primary panel info failed\n");
		return;
	}

	/*
	 * Hardware constraint:
	 * In video mode, if one dscr is enabled, the other dscr also need to be enabled.
	 * The size configuration should be 16*2.
	 */
	if (pinfo->ctrl_mode == DSI_VIDEO_MODE) {
		DPU_DEBUG("video mode, enable both dmr and dd dscr\n");
		if (!dmr_dscr_cfg.sel && dd_dscr_cfg.sel) {
			dmr_dscr_cfg = dd_dscr_cfg;
			dmr_dscr_cfg.sel = DPU_DSCR_TYPE_DEMURA;
			dmr_dscr_cfg.base_addr_offset = 0;
			dmr_dscr_cfg.width = DPU_DSCR_INVALID_CROP_W;
			dmr_dscr_cfg.height = DPU_DSCR_INVALID_CROP_H;
		}
		if (!dd_dscr_cfg.sel && dmr_dscr_cfg.sel) {
			dd_dscr_cfg = dmr_dscr_cfg;
			dd_dscr_cfg.sel = DPU_DSCR_TYPE_DEBURNIN;
			dd_dscr_cfg.base_addr_offset = 0;
			dd_dscr_cfg.width = DPU_DSCR_INVALID_CROP_W;
			dd_dscr_cfg.height = DPU_DSCR_INVALID_CROP_H;
		}
	}

	DPU_DEBUG("[dmr] sel:%d stride:%d width:%d height:%d base_addr_offset:0x%llx sharefd:%lld",
		dmr_dscr_cfg.sel, dmr_dscr_cfg.stride, dmr_dscr_cfg.width, dmr_dscr_cfg.height,
		dmr_dscr_cfg.base_addr_offset, dmr_dscr_cfg.sharefd);
	DPU_DEBUG("[dmr] paddr:0x%llx iova:0x%llx tlb_pa:0x%llx sbs:%d dsi_port:%d\n",
		dmr_dscr_cfg.buf_addr_info.paddr, dmr_dscr_cfg.buf_addr_info.iova,
		dmr_dscr_cfg.buf_addr_info.tlb_pa, dmr_dscr_cfg.sbs_mode, dmr_dscr_cfg.dsi_port);
	if (dmr_dscr_cfg.sel)
		ret = dpu_dscr_enable(crtc, &dmr_dscr_cfg);
	if (!dmr_dscr_cfg.sel || ret)
		dpu_dscr_rdma_top_disable_cfg(crtc, DPU_DSCR_TYPE_DEMURA);

	DPU_DEBUG("[dbr] sel:%d stride:%d width:%d height:%d base_addr_offset:0x%llx sharefd:%lld",
		dd_dscr_cfg.sel, dd_dscr_cfg.stride, dd_dscr_cfg.width, dd_dscr_cfg.height,
		dd_dscr_cfg.base_addr_offset, dd_dscr_cfg.sharefd);
	DPU_DEBUG("[dbr] paddr:0x%llx iova:0x%llx tlb_pa:0x%llx sbs:%d dsi_port:%d\n",
		dd_dscr_cfg.buf_addr_info.paddr, dd_dscr_cfg.buf_addr_info.iova,
		dd_dscr_cfg.buf_addr_info.tlb_pa, dd_dscr_cfg.sbs_mode, dd_dscr_cfg.dsi_port);
	if (dd_dscr_cfg.sel)
		ret = dpu_dscr_enable(crtc, &dd_dscr_cfg);
	if (!dd_dscr_cfg.sel || ret) {
		dpu_dscr_rdma_top_disable_cfg(crtc, DPU_DSCR_TYPE_DEBURNIN);
		dpu_dscr_rdma_top_disable_cfg(crtc, DPU_DSCR_TYPE_DSC);
	}

	if (!ret && (dd_dscr_cfg.sel || dmr_dscr_cfg.sel))
		dpu_dscr_mount_cfg(crtc, 1);

exit:
	if (dd_dscr_cfg.sel != DPU_DSCR_TYPE_DSC)
		memcpy(old_dscr_cfgs, dscr_cfgs, sizeof(old_dscr_cfgs));
}
