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
/* Copyright (c) 2015-2018, The Linux Foundation. All rights reserved. */

#include <linux/slab.h>
#include <linux/kernel.h>
#include <drm/drm_crtc.h>
#include "dpu_hw_base_ops.h"
#include "dpu_post_color.h"

int dpu_hw_pq_base_cap_init(struct dpu_hw_blk *hw, struct dpu_hw_base *cap,
	struct dpu_iomem *base_mem)
{
	u32 base_end, blk_end;

	base_end = base_mem->addr + base_mem->len;
	blk_end = base_mem->addr + cap->addr + cap->len;

	if (blk_end > base_end) {
		DPU_ERROR("wrong pq hw info 0x%x, %d, 0x%x, %d\n",
				cap->addr, cap->len,
				base_mem->addr, base_mem->len);
		return -EINVAL;
	}
	hw->iomem_base = base_mem->base;
	hw->base_addr = base_mem->addr;
	hw->blk_id = cap->id;
	hw->blk_offset = cap->addr;
	hw->blk_len = cap->len;
	hw->features = cap->features;

	return 0;
}

static void color_postpq_prop_node_attach(struct color_postpq *postpq,
		struct postpq_property_node *pnode, u32 feature, u32 blob_sz,
		struct drm_property *property)
{
	pnode->feature = feature;
	pnode->prop_id = property->base.id;
	pnode->prop_flags = property->flags;
	pnode->blob_size = blob_sz;
	INIT_LIST_HEAD(&pnode->dirty_head);
	INIT_LIST_HEAD(&pnode->history_head);

	list_add_tail(&pnode->feature_head, &postpq->feature_list);
}

void color_crtc_create_blob_property(struct drm_crtc *crtc,
		struct color_postpq *postpq, char *name, u32 feature, u32 blob_sz)
{
	struct postpq_property_node *pnode;
	struct drm_property *property;

	pnode = kzalloc(sizeof(*pnode), GFP_KERNEL);
	if (!pnode)
		return;

	property = drm_property_create(crtc->dev, DRM_MODE_PROP_BLOB, name, 0);
	if (!property) {
		DPU_ERROR("drm_property_create fail: %s\n", name);
		kfree(pnode);
		return;
	}

	drm_object_attach_property(&crtc->base, property, 0);

	color_postpq_prop_node_attach(postpq, pnode, feature, blob_sz, property);
}

void color_crtc_create_range_property(struct drm_crtc *crtc,
		struct color_postpq *postpq, char *name, u32 feature,
		uint64_t min, uint64_t max)
{
	struct postpq_property_node *pnode;
	struct drm_property *property;

	pnode = kzalloc(sizeof(*pnode), GFP_KERNEL);
	if (!pnode)
		return;

	property = drm_property_create_range(crtc->dev, 0,
			name, min, max);
	if (!property) {
		DPU_ERROR("drm_property_create_range fail: %s\n", name);
		kfree(pnode);
		return;
	}

	drm_object_attach_property(&crtc->base, property, 0);

	color_postpq_prop_node_attach(postpq, pnode, feature, 0, property);
}

void color_create_blob_property(struct drm_plane *plane,
		struct plane_color *color, char *name, u32 prop_index)
{
	struct drm_property *property;

	property = drm_property_create(plane->dev, DRM_MODE_PROP_BLOB, name, 0);
	if (!property) {
		DPU_ERROR("drm_property_create fail: %s\n", name);
		return;
	}

	drm_object_attach_property(&plane->base, property, 0);

	color->property[prop_index] = property;
}

void color_create_range_property(struct drm_plane *plane,
		struct plane_color *color, char *name, u32 prop_index,
		uint64_t min, uint64_t max)
{
	struct drm_property *property;

	property = drm_property_create_range(plane->dev, 0,
			name, min, max);
	if (!property) {
		DPU_ERROR("drm_property_create_range fail: %s\n", name);
		return;
	}

	drm_object_attach_property(&plane->base, property, 0);

	color->property[prop_index] = property;
}

int color_property_index_get(struct plane_color *color,
		struct drm_property *property)
{
	int i;
	int idx = -1;

	for (i = 0; i < PLANE_COLOR_PROP_MAX; i++) {
		if (color->property[i] == property) {
			idx = i;
			break;
		}
	}

	return idx;
}
