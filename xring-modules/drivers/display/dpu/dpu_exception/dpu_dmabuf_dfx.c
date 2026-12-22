// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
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

#include <linux/dma-buf.h>
#include <drm/drm_fourcc.h>

#include "dpu_dmabuf_dfx.h"
#include "dpu_exception_dump.h"
#include "dpu_gem.h"
#include "dpu_plane.h"
#include "dpu_format.h"
#include "dpu_log.h"
#include "dksm_iommu.h"

#define AFBC_LAYOUT_MAX  6

static u8 afbc_get_layout(u32 drm_format, u64 modifier)
{
	const struct drm_format_info *dinfo;
	bool is_32x8 = DPU_FMT_IS_AFBC_32x8(modifier) != 0;

	dinfo = drm_format_info(drm_format);
	if (dinfo && dinfo->hsub == 2 && dinfo->vsub == 2)
		return is_32x8 ? 5 : 1;  /* 420 */
	if (dinfo && dinfo->hsub == 2 && dinfo->vsub == 1)
		return is_32x8 ? 6 : 2;  /* 422 */
	return is_32x8 ? 3 : 0;      /* NONE */
}

static void afbc_check_body_ptr(const void *vaddr, size_t buf_size,
		u32 width, u32 height, u8 layout, bool tiled)
{
	static const u8 bbp_bits_tab[7] = { 32, 28, 32, 32, 32, 28, 32 };
	const u8 *buf = vaddr;
	u32 mbw, mbh, total, i;
	u32 mask, body_ptr;

	DPU_INFO("afbc_check: vaddr=%pK buf_size=0x%zx %ux%u layout=%u tiled=%d\n",
		 vaddr, buf_size, width, height, layout, tiled);

	if (layout > AFBC_LAYOUT_MAX) {
		DPU_ERROR("invalid layout=%u\n", layout);
		return;
	}

	if (layout <= 2) {
		mbw = (width + 15) / 16;
		mbh = (height + 15) / 16;
	} else {
		mbw = (width + 31) / 32;
		mbh = (height + 7) / 8;
	}

	if (tiled) {
		/*
		 * AFBC tiled: align to 8x8 superblock grid.
		 * Note: if bpp > 32 (e.g. 64bit float), tile_align should
		 * be 4 instead of 8. All current formats are <=32bpp.
		 */
		mbw = ((mbw + 7) / 8) * 8;
		mbh = ((mbh + 7) / 8) * 8;
	}

	total = mbw * mbh;

	if ((u64)total * 16 > buf_size) {
		DPU_ERROR("header region 0x%x > buffer 0x%zx\n",
			  total * 16, buf_size);
		return;
	}

	mask = (u32)((1ULL << bbp_bits_tab[layout]) - 1);

	for (i = 0; i < total; i++) {
		body_ptr = *(const u32 *)(buf + i * 16) & mask;
		if (body_ptr != 0 && body_ptr >= buf_size) {
			DPU_ERROR("AFBC: SB#%u body_ptr=0x%x >= buf_size=0x%zx\n"
				  "  header: %*ph\n",
				  i, body_ptr, buf_size, 16, buf + i * 16);
		}
	}
}

static void afbc_check_dmabuf(struct drm_plane_state *pstate)
{
	struct dpu_gem_object *gem_obj;
	struct dma_buf *dmabuf;
	struct iosys_map map;
	u32 drm_format = pstate->fb->format->format;
	u64 modifier = pstate->fb->modifier;
	ktime_t ts_start, ts_end;
	u8 layout;
	int ret;

	if (!DPU_FMT_IS_AFBC(modifier)) {
		DPU_INFO("non-AFBC format, skip\n");
		return;
	}

	gem_obj = to_dpu_gem_obj(pstate->fb->obj[0]);
	if (!gem_obj || !gem_obj->dmabuf) {
		DPU_WARN("gem_obj or dmabuf is NULL, skip\n");
		return;
	}
	dmabuf = gem_obj->dmabuf;

	DPU_INFO("afbc check buffer: %s\n", dmabuf->name);
	dksm_iommu_dump_iova_domain_by_dmabuf(dmabuf);

	ret = dma_buf_begin_cpu_access(dmabuf, DMA_FROM_DEVICE);
	if (ret) {
		DPU_WARN("begin_cpu_access failed: %d\n", ret);
		return;
	}

	ret = dma_buf_vmap(dmabuf, &map);
	if (ret) {
		DPU_WARN("vmap failed: %d\n", ret);
		goto end_access;
	}

	ts_start = ktime_get();
	layout = afbc_get_layout(drm_format, modifier);
	afbc_check_body_ptr(map.vaddr, dmabuf->size,
			    pstate->fb->width, pstate->fb->height,
			    layout, DPU_FMT_HAS_AFBC_TILED(modifier));
	ts_end = ktime_get();
	DPU_INFO("afbc check done: %lld us\n", ktime_us_delta(ts_end, ts_start));

	dma_buf_vunmap(dmabuf, &map);
end_access:
	dma_buf_end_cpu_access(dmabuf, DMA_FROM_DEVICE);
}

static void dbg_dump_input_buf_to_file(struct dpu_dbg_ctx *ctx, struct drm_plane_state *pstate,
		const char *prefix, u64 frame_no)
{
	struct dpu_plane_state *dpu_pstate = to_dpu_plane_state(pstate);
	const struct dpu_format_map *format_map;
	struct dpu_gem_object *gem_obj;
	static int dump_file_num;
	char f_name[256];

	gem_obj = to_dpu_gem_obj(pstate->fb->obj[0]);
	if (!gem_obj->dmabuf)
		return;

	format_map = dpu_format_get(FMT_MODULE_RCH,
				    pstate->fb->format->format,
				    pstate->fb->modifier);

	snprintf(f_name, sizeof(f_name),
		 "%s_frame_no_%lld(%dth)_rch_id_%d_%dx%d_%s%s%s%s%s.fbc",
		 prefix,
		 frame_no,
		 dump_file_num,
		 dpu_pstate->rch_id,
		 pstate->fb->width, pstate->fb->height,
		 format_map->dpu_format_name,
		 DPU_FMT_HAS_AFBC_Y2R(pstate->fb->modifier) ? "_YUVT" : "",
		 DPU_FMT_HAS_AFBC_SPLIT(pstate->fb->modifier) ? "_SPLIT" : "",
		 DPU_FMT_IS_AFBC_32x8(pstate->fb->modifier) ? "_32x8" : "_16x16",
		 DPU_FMT_HAS_AFBC_TILED(pstate->fb->modifier) ? "_TILE" : "");
	DPU_WARN("dump buffer %s > %s\n", gem_obj->dmabuf->name, f_name);
	dpu_dump_dma_buf_to_file(ctx, gem_obj->dmabuf, f_name);
	dump_file_num++;
}

void dpu_dmabuf_dump_and_check(struct dpu_dbg_ctx *ctx,
		    struct drm_atomic_state *old_state,
		    u64 frame_no, u32 pipe_id)
{
	struct drm_plane_state *old_plane_state, *new_plane_state;
	struct dpu_plane_state *dpu_pstate;
	struct drm_plane *plane;
	int i;

	for_each_oldnew_plane_in_state(old_state, plane, old_plane_state, new_plane_state, i) {
		if (old_plane_state->fb && old_plane_state->fb->obj[0]) {
			dpu_pstate = to_dpu_plane_state(old_plane_state);
			if (ctx->need_dump_rch_id[pipe_id][dpu_pstate->rch_id]) {
				if (dpu_pstate->is_protected_buffer) {
					DPU_WARN("skip dump and check: protected buffer on rch_id %d\n",
						 dpu_pstate->rch_id);
				} else {
					dbg_dump_input_buf_to_file(ctx, old_plane_state,
						"/data/xdm/rch_dump/old", frame_no);
					afbc_check_dmabuf(old_plane_state);
				}
			}
		}

		if (new_plane_state->fb && new_plane_state->fb->obj[0]) {
			dpu_pstate = to_dpu_plane_state(new_plane_state);
			if (ctx->need_dump_rch_id[pipe_id][dpu_pstate->rch_id]) {
				if (dpu_pstate->is_protected_buffer) {
					DPU_WARN("skip dump and check: protected buffer on rch_id %d\n",
						 dpu_pstate->rch_id);
				} else {
					dbg_dump_input_buf_to_file(ctx, new_plane_state,
						"/data/xdm/rch_dump/new", frame_no);
					afbc_check_dmabuf(new_plane_state);
				}
			}
		}
	}
}
