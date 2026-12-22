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

#include <linux/kfifo.h>
#include <soc/xring/xr_dmabuf_helper.h>
#include "dpu_gem.h"
#include "dpu_cmdlist_frame_mgr.h"
#include "dpu_cmdlist_node.h"
#include "dpu_cmdlist_priv.h"
#include "dpu_wfd.h"
#include "dksm_iommu.h"

#define GET_CONTIG_REG_ADDR(base, index) ((base) + (index) * 0x04)
#define RDMA_LAYER_OFFSET_REG_NUM 2
#define ADDR_LOW_BIT_SIZE 32
#define NEXT_ONE_REG 1
#define SLICE_HEIGHT_ALIGN 64
#define MAX_VIDEO_BYPASS_CNT 3

#define HAS_TRANSFORM(f) ((f & (DRM_MODE_ROTATE_90 | DRM_MODE_ROTATE_180 | \
		DRM_MODE_ROTATE_270 | DRM_MODE_REFLECT_MASK)) || \
		!g_wfd_sink_slice_enabled)

static s64 g_wfd_sink_slice_node_id[MAX_VIDEO_SLICE_CNT];
static s64 g_wfd_sink_bypass_node_id[MAX_VIDEO_BYPASS_CNT];
static s64 g_cfg_rdy_node_id;
static u8 g_wfd_sink_present_index;
static u8 g_wfd_sink_last_present_index;
static u8 g_wfd_sink_slice_enabled = 1;

static struct iova_domain g_iova_dom[MAX_VIDEO_TLB_COUNT];
static int g_last_iova_dom_index;

static bool g_wfd_sink_initialized;

#define WFD_SOURCE 0
#define WFD_SINK 1
static xplayer_notify_event_func xplayer_notify_event[2];

static u8 dpu_wfd_sink_get_present_index(u8 slice_cnt, bool has_transform)
{
	u8 present_index = g_wfd_sink_present_index;

	present_index = (present_index >= slice_cnt || has_transform) ?
			(slice_cnt - 1) : present_index;
	if (present_index != g_wfd_sink_last_present_index) {
		DPU_INFO("change %d to %d\n", g_wfd_sink_last_present_index, present_index);
		cmdlist_wait_event_update(g_wfd_sink_slice_node_id[g_wfd_sink_last_present_index],
				RDMA_SLICE_DONE);
		cmdlist_wait_event_update(g_wfd_sink_slice_node_id[present_index], 0);
		cmdlist_node_type_update(g_wfd_sink_slice_node_id[present_index], NORMAL_TYPE);
		cmdlist_node_type_update(g_cfg_rdy_node_id, NORMAL_TYPE);
		g_wfd_sink_last_present_index = present_index;
	}
	return present_index;
}

bool dpu_wfd_sink_cmdlist_append(struct drm_plane *plane, s64 frame_id)
{
	struct dpu_plane_state *dpu_pstate;
	struct dpu_plane *dpu_plane;
	u8 valid_slice_cnt;
	u8 present_index;
	int i;

	dpu_plane = to_dpu_plane(plane);
	dpu_pstate = to_dpu_plane_state(plane->state);
	if (dpu_pstate->slice_cnt == 0)
		return false;

	valid_slice_cnt = dpu_pstate->slice_cnt;

	DPU_DEBUG("valid_slice_cnt is %d\n", valid_slice_cnt);
	bool has_transform = plane->state->crtc_h < (plane->state->src_h >> 16) ||
			HAS_TRANSFORM(plane->state->rotation);
	present_index = dpu_wfd_sink_get_present_index(valid_slice_cnt, has_transform);
	cmdlist_frame_node_append(frame_id, &g_wfd_sink_slice_node_id[present_index],
			USED_BY_FRAME);
	cmdlist_frame_node_append(frame_id, &g_cfg_rdy_node_id, USED_BY_FRAME);
	if (has_transform)
		return true;

	for (i = 0; i < present_index; i++)
		cmdlist_frame_node_append(frame_id, &g_wfd_sink_bypass_node_id[i], USED_BY_FRAME);
	for (i = present_index + 1; i < valid_slice_cnt; i++)
		cmdlist_frame_node_append(frame_id, &g_wfd_sink_slice_node_id[i], USED_BY_FRAME);

	return true;
}

void dpu_wfd_sink_set_sg_table(struct dma_buf *dmabuf, struct sg_table *sgt,
		int tlb_index, struct xplayer_iommu_format_info *iommu_info)
{
	struct iova_domain *iova_dom;

	if (!sgt || !dmabuf || !iommu_info || tlb_index >= MAX_VIDEO_TLB_COUNT) {
		DPU_ERROR("nullptr, %pK, %pK, %pK, %d\n", dmabuf, sgt, iommu_info, tlb_index);
		return;
	}
	iova_dom = &g_iova_dom[tlb_index];
	iova_dom->dmabuf = dmabuf;
	iova_dom->size = dmabuf->size;
	iova_dom->is_afbc = iommu_info->is_afbc;
	iova_dom->plane_num = 1;
	for (int i = 1; i < DISPLAY_IOMMU_PLANE_MAX && iommu_info->offsets[i]; i++) {
		iova_dom->iova_offsets[i] = iommu_info->offsets[i];
		iova_dom->plane_num++;
	}
#ifdef SCRAMBLE_ENABLE
	iova_dom->afbc_header_page_count = xr_dmabuf_get_headersize(dmabuf);
#endif
	iova_dom->is_scramble_en = (iova_dom->afbc_header_page_count > 0) ? true : false;

	dksm_iommu_fill_pt_entry(iova_dom, sgt);
}
EXPORT_SYMBOL(dpu_wfd_sink_set_sg_table);

void dpu_wfd_event_register(xplayer_notify_event_func func, bool is_source)
{
	xplayer_notify_event[is_source ? WFD_SOURCE : WFD_SINK] = func;
}
EXPORT_SYMBOL(dpu_wfd_event_register);

void dpu_wfd_event_unregister(bool is_source)
{
	xplayer_notify_event[is_source ? WFD_SOURCE : WFD_SINK] = NULL;
}
EXPORT_SYMBOL(dpu_wfd_event_unregister);

void dpu_wfd_notify_event(enum xplayer_event ev)
{
	if (xplayer_notify_event[WFD_SOURCE] && ev != XPLAYER_EVENT_VSYNC)
		xplayer_notify_event[WFD_SOURCE](ev);

	if (xplayer_notify_event[WFD_SINK] && ev == XPLAYER_EVENT_VSYNC)
		xplayer_notify_event[WFD_SINK](ev);
}

void dpu_wfd_sink_cmdlist_init(void)
{
	s64 id;
	int i;
	int ret;

	if (g_wfd_sink_initialized)
		return;

	for (i = 0; i < MAX_VIDEO_SLICE_CNT; i++) {
		id = cmdlist_node_create(WFD_RESERVE_RCH_ID, NORMAL_TYPE,
				i == 0 ? 0 : RDMA_SLICE_DONE, CMDLIST_TOP_DPU);
		DPU_DEBUG("wfd_sink_slice_node_id[%d]: 0x%llx\n", i, id);

		cmdlist_node_config(id, CMDLIST_WFD_PA_OFFSET, 0);
		cmdlist_node_config(id, CMDLIST_WFD_IOVA_OFFSET, WFD_SINK_IOVA_RESERVED);
		get_cmdlist_node(id)->persistent = true;
		g_wfd_sink_slice_node_id[i] = id;
	}

	for (i = 0; i < MAX_VIDEO_BYPASS_CNT; i++) {
		id = cmdlist_node_create(WFD_RESERVE_RCH_ID, NORMAL_TYPE,
				RDMA_SLICE_DONE, CMDLIST_TOP_DPU);
		DPU_DEBUG("wfd_sink_bypass_node_id[%d]: 0x%llx\n", i, id);

		cmdlist_node_config(id, CMDLIST_WFD_IOVA_OFFSET, WFD_SINK_IOVA_RESERVED);
		get_cmdlist_node(id)->persistent = true;
		g_wfd_sink_bypass_node_id[i] = id;
	}
	g_cfg_rdy_node_id = cmdlist_node_create(WFD_RESERVE_RCH_ID, NORMAL_TYPE,
			RDMA_SLICE_DONE, CMDLIST_TOP_DPU);
	DPU_DEBUG("cfg_rdy_node_id: 0x%llx\n", g_cfg_rdy_node_id);
	get_cmdlist_node(g_cfg_rdy_node_id)->persistent = true;
	cmdlist_node_config(g_cfg_rdy_node_id, CMDLIST_WFD_CFG_RDY_OFFSET,
			CMDLIST_RDMA_CFG_RDY(WFD_RESERVE_RCH_ID) |
			CMDLIST_PREPQ_CFG_RDY(WFD_RESERVE_RCH_ID));

	for (i = 0; i < MAX_VIDEO_TLB_COUNT; i++) {
		g_iova_dom[i].size = MAX_VIDEO_SIZE;
		ret = dksm_iommu_create_iova_domain(&g_iova_dom[i]);
		if (ret) {
			DPU_ERROR("create iova domain failed, ret=%d\n", ret);
			return;
		}
	}
}

void dpu_wfd_sink_cmdlist_deinit(void)
{
	int i;

	for (i = 0; i < MAX_VIDEO_SLICE_CNT; i++)
		cmdlist_node_delete(g_wfd_sink_slice_node_id[i]);
	for (i = 0; i < MAX_VIDEO_BYPASS_CNT; i++)
		cmdlist_node_delete(g_wfd_sink_bypass_node_id[i]);
	cmdlist_node_delete(g_cfg_rdy_node_id);

	for (i = 0; i < MAX_VIDEO_TLB_COUNT; i++)
		dksm_iommu_destroy_iova_domain(&g_iova_dom[i]);
}

void dpu_wfd_sink_init(void)
{
	int i;

	if (g_wfd_sink_initialized)
		return;

	for (i = 0; i < MAX_VIDEO_SLICE_CNT; i++) {
		cmdlist_node_type_update(g_wfd_sink_slice_node_id[i], NORMAL_TYPE);
		cmdlist_wait_event_update(g_wfd_sink_slice_node_id[i], i == 0 ? 0 : RDMA_SLICE_DONE);
	}
	for (i = 0; i < MAX_VIDEO_BYPASS_CNT; i++)
		cmdlist_node_type_update(g_wfd_sink_bypass_node_id[i], NORMAL_TYPE);
	cmdlist_node_type_update(g_cfg_rdy_node_id, NORMAL_TYPE);

	g_wfd_sink_present_index = MAX_VIDEO_SLICE_CNT - 1;
	g_wfd_sink_last_present_index = 0;
	g_wfd_sink_initialized = true;
}
EXPORT_SYMBOL(dpu_wfd_sink_init);

void dpu_wfd_sink_deinit(void)
{
	if (!g_wfd_sink_initialized)
		return;

	g_wfd_sink_initialized = false;
}
EXPORT_SYMBOL(dpu_wfd_sink_deinit);

void dpu_wfd_sink_get_cmdlist_addr(dma_addr_t phy_addr[])
{
	struct cmdlist_node *node;
	int i;

	if (phy_addr == NULL) {
		DPU_ERROR("phy_addr is null pointer\n");
		return;
	}

	for (i = 0; i < MAX_VIDEO_SLICE_CNT; i++) {
		node = get_cmdlist_node(g_wfd_sink_slice_node_id[i]);
		if (node == NULL) {
			DPU_ERROR("node is null pointer\n");
			return;
		}
		phy_addr[i] = node->header_addr + 0x10;
	}
}
EXPORT_SYMBOL(dpu_wfd_sink_get_cmdlist_addr);

void dpu_wfd_sink_get_cmdlist_config(uint32_t value[], int *tlb_index)
{
	/**
	 * Use WFD_RESERVE_RCH_ID for WFD layer
	 * the left_base_addr0_low addr is CMDLIST_WFD_IOVA_OFFSET
	 * the reserved iova for WFD layer is 0x8000000ULL
	 * the cmdlist item structures are as follows:
	 * -------------+-------------+-------------+---+--------------+-------------
	 *  Module_cfg_ | Module_cfg_ | Module_cfg_ | 0 | Module_cfg_  | Module_cfg
	 *  data2[31:0] | data1[31:0] | data0[31:0] |   | strobe[11:0] | _addr[18:0]
	 * -------------+-------------+-------------+---+--------------+-------------
	 */

	*tlb_index = g_last_iova_dom_index;
	g_last_iova_dom_index = (g_last_iova_dom_index + 1) % MAX_VIDEO_TLB_COUNT;

	value[0] = (CMDLIST_WFD_PA_OFFSET >> 2) | CMDLIST_ITEM_WFD_MASK;
	value[1] = g_iova_dom[*tlb_index].tlb_pa;
	value[2] = g_iova_dom[*tlb_index].tlb_pa >> ADDR_LOW_BIT_SIZE;
	value[3] = g_iova_dom[*tlb_index].tlb_pa;

	DPU_DEBUG("write_value: 0x%x, 0x%x, 0x%x, 0x%x", value[0], value[1], value[2], value[3]);
}
EXPORT_SYMBOL(dpu_wfd_sink_get_cmdlist_config);

void dpu_wfd_sink_get_tlb_index(int *tlb_index)
{
	struct cmdlist_node *node;
	uint32_t value[4];
	int i;

	if (tlb_index == NULL) {
		DPU_ERROR("tlb_index is null pointer\n");
		return;
	}

	dpu_wfd_sink_get_cmdlist_config(value, tlb_index);

	for (i = 0; i < MAX_VIDEO_SLICE_CNT; i++) {
		node = get_cmdlist_node(g_wfd_sink_slice_node_id[i]);
		if (node == NULL) {
			DPU_ERROR("node is null pointer\n");
			return;
		}

		memcpy(node->header + 1, value, sizeof(uint32_t) * 4);
	}
}
EXPORT_SYMBOL(dpu_wfd_sink_get_tlb_index);

void dpu_wfd_sink_set_present_index(u8 slice_index)
{
	g_wfd_sink_present_index = slice_index;
}
EXPORT_SYMBOL(dpu_wfd_sink_set_present_index);
