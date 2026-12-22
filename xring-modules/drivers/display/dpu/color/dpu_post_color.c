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
#include "dpu_post_color.h"
#include <display/xring_dpu_color.h>
#include "dpu_crtc.h"
#include "dpu_kms.h"
#include "dpu_log.h"
#include "dpu_hw_intr_ops.h"
#include "dpu_power_mgr.h"
postpq_feature_commit_func_t
	postpq_feature_commit_func[DPU_CRTC_POSTPQ_FEATURE_MAX];
postpq_prop_create_func_t postpq_prop_create_func[POSTPQ_MODULE_MAX];
postpq_module_flush_func_t
	postpq_module_flush_func[POSTPQ_MODULE_MAX];
postpq_module_init_func_t postpq_module_init_func[POSTPQ_MODULE_MAX];
static int color_postpq_create_properties(struct drm_crtc *crtc)
{
	struct color_postpq *postpq = color_postpq_get(crtc);
	int i;

	if (!postpq) {
		DPU_ERROR("invalid postpq %pK\n", postpq);
		return -EINVAL;
	}

	for (i = 0; i < POSTPQ_MODULE_MAX; i++)
		if (postpq_prop_create_func[i])
			postpq_prop_create_func[i](crtc, postpq);

	return 0;
}

static int color_postpq_set_prop(struct drm_crtc *crtc,
		struct color_postpq_prop *prop,
		struct postpq_property_node *prop_node,
		uint64_t value)
{
	struct drm_property_blob *blob;

	if (!prop)
		return -EINVAL;

	if (prop->flags & DRM_MODE_PROP_BLOB) {
		blob = drm_property_lookup_blob(crtc->dev, value);
		if (!blob) {
			DPU_ERROR("feature %d: cannot find blob %lld\n",
					prop_node->feature, value);
			return -EINVAL;
		}

		if (blob->length != prop_node->blob_size) {
			DPU_ERROR("feature %d: blob %lld length %zu different from expected %u\n",
					prop_node->feature, value, blob->length, prop_node->blob_size);
			drm_property_blob_put(blob);
			return -EINVAL;
		}

		prop->blob_ptr = blob;
		prop->value = value;
	} else {
		prop->value = value;
	}

	return 0;
}

static int color_postpq_set_property(struct drm_crtc *crtc,
		struct drm_crtc_state *state,
		struct drm_property *property, uint64_t val)
{
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct dpu_crtc_state *cstate;
	struct color_postpq_prop *prop;
	struct color_postpq_state *pstate;
	struct postpq_property_node *prop_node;
	bool found = false;
	int ret;

	if (!postpq || !state || !property) {
		DPU_ERROR("invalid postpq %pK state %pK property %pK\n",
				postpq, state, property);
		return -EINVAL;
	}

	list_for_each_entry(prop_node, &postpq->feature_list, feature_head) {
		if (property->base.id == prop_node->prop_id) {
			found = true;
			break;
		}
	}

	if (!found || prop_node->feature >= DPU_CRTC_POSTPQ_FEATURE_MAX) {
		DPU_WARN("not find feature %d, prop_id %d", prop_node->feature, prop_node->prop_id);
		return -ENOENT;
	}

	cstate = to_dpu_crtc_state(state);
	pstate = &cstate->postpq_state;
	prop = &pstate->prop[prop_node->feature];

	DPU_COLOR_DEBUG("set feature%d's property value %llu\n",
			prop_node->feature, val);

	prop->flags = property->flags;
	ret = color_postpq_set_prop(crtc, prop, prop_node, val);

	if (!ret)
		pstate->dirty[prop_node->feature] = 1;

	return 0;
}

static int color_postpq_get_property(struct drm_crtc *crtc,
		struct drm_property *property, uint64_t *val)
{
	DPU_PROPERTY_DEBUG("color_postpq_hist_event_cb");
	struct postpq_property_node *prop_node;
	struct color_postpq *postpq = color_postpq_get(crtc);
	bool found = false;

	if (!postpq || !property || !val) {
		DPU_ERROR("invalid postpq %pK, property %pK, val %pK\n",
			  postpq, property, val);
		return -EINVAL;
	}

	*val = 0;

	list_for_each_entry(prop_node, &postpq->feature_list, feature_head) {
		if (property->base.id == prop_node->prop_id) {
			*val = prop_node->prop_val;
			found = true;
			break;
		}
	}

	return found ? 0 : -ENOENT;
}

static int color_postpq_check_properties(struct drm_crtc *crtc,
		struct drm_crtc_state *state)
{
	return 0;
}

static int color_postpq_destroy_state(struct drm_crtc *crtc,
		struct drm_crtc_state *state)
{
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct dpu_crtc_state *cstate;
	struct color_postpq_prop *prop;
	struct color_postpq_state *pstate;
	int i;

	if (!postpq || !state) {
		DPU_ERROR("invalid postpq %pK state %pK\n",
				postpq, state);
		return -EINVAL;
	}

	cstate = to_dpu_crtc_state(state);
	pstate = &cstate->postpq_state;
	for (i = 0; i < DPU_CRTC_POSTPQ_FEATURE_MAX; i++) {
		prop = &pstate->prop[i];
		if (prop->blob_ptr)
			drm_property_blob_put(prop->blob_ptr);
	}
	memset(pstate->prop, 0, sizeof(pstate->prop));

	return 0;
}

static void color_postpq_hw_cfg_populate(
		struct postpq_property_node *prop_node,
		struct drm_crtc_state *state,
		struct postpq_hw_cfg *cfg)
{
	struct drm_property_blob *blob = prop_node->blob_ptr;

	memset(cfg, 0, sizeof(*cfg));

	if (prop_node->prop_flags & DRM_MODE_PROP_BLOB) {
		if (!blob)
			return;

		cfg->len = blob->length;
		cfg->data = blob->data;
	} else {
		cfg->value = prop_node->prop_val;
	}
}

static void color_postpq_commit_feature(struct drm_crtc *crtc,
		struct color_postpq *postpq)
{
	struct postpq_property_node *prop_node;
	struct postpq_hw_cfg hw_cfg;

	if (dpu_color_postpq_need_restore_partition(crtc)) {
		postpq_3dlut_get_pingpong(postpq);
		list_for_each_entry(prop_node, &postpq->history_list, history_head) {
			if (dpu_color_postpq_need_skip_commit_feature(crtc, prop_node->feature))
				continue;

			color_postpq_hw_cfg_populate(prop_node, crtc->state, &hw_cfg);
			DPU_COLOR_DEBUG("post pq %d need restore commit\n", prop_node->feature);

			if (postpq_feature_commit_func[prop_node->feature])
				postpq_feature_commit_func[prop_node->feature](crtc,
						postpq, &hw_cfg);
		}
	} else {
		list_for_each_entry(prop_node, &postpq->dirty_list, dirty_head) {
			color_postpq_hw_cfg_populate(prop_node, crtc->state, &hw_cfg);

			if (postpq_feature_commit_func[prop_node->feature])
				postpq_feature_commit_func[prop_node->feature](crtc,
						postpq, &hw_cfg);
		}
	}

	dpu_color_postpq_hw_cfg_size_set(crtc->state);
	postpq_feature_enable(crtc, postpq);
}

static void color_postpq_update_property(struct drm_crtc *dpu_crtc,
		struct postpq_property_node *prop_node,
		struct color_postpq_prop *prop)
{
	if (prop->flags & DRM_MODE_PROP_BLOB) {
		if (prop_node->blob_ptr)
			drm_property_blob_put(prop_node->blob_ptr);

		prop_node->blob_ptr = prop->blob_ptr;
		drm_property_blob_get(prop_node->blob_ptr);
	}
	prop_node->prop_val = prop->value;
}

static void color_postpq_flush(struct drm_crtc *crtc, struct color_postpq *postpq)
{
	struct postpq_property_node *prop_node;
	bool dirty[POSTPQ_MODULE_MAX];
	int i = 0;
	int idx;

	memset(dirty, 0, sizeof(dirty));

	if (dpu_color_postpq_need_restore_partition(crtc)) {
		postpq_3dlut_get_pingpong(postpq);
		list_for_each_entry(prop_node, &postpq->history_list, history_head) {
			idx = to_postpq_module_idx(prop_node->feature);
			if (idx >= 0) {
				if (dpu_color_postpq_need_skip_flush_feature(crtc, idx))
					continue;
				DPU_COLOR_DEBUG("post pq %d need restore flush\n", prop_node->feature);
				dirty[idx] = true;
			}
		}
	} else {
		list_for_each_entry(prop_node, &postpq->dirty_list, dirty_head) {
			idx = to_postpq_module_idx(prop_node->feature);
			if (idx >= 0)
				dirty[idx] = true;
		}
	}

	for (i = 0; i < POSTPQ_MODULE_MAX; i++) {
		if (postpq_module_flush_func[i] && dirty[i]) {
			DPU_COLOR_DEBUG("pq module:%d flush\n", i);
			postpq_module_flush_func[i](postpq);
		}
	}
}

static int color_postpq_commit(struct drm_crtc *crtc)
{
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct postpq_property_node *prop_node, *next;
	struct color_postpq_state *pstate;
	struct color_postpq_prop *prop;
	struct dpu_crtc_state *cstate;
	struct dpu_crtc *dpu_crtc;

	if (!postpq) {
		DPU_ERROR("invalid postpq %pK\n", postpq);
		return -EINVAL;
	}

	dpu_crtc = to_dpu_crtc(crtc);
	cstate = to_dpu_crtc_state(crtc->state);
	pstate = &cstate->postpq_state;

	list_for_each_entry(prop_node, &postpq->feature_list, feature_head) {
		if (cstate->postpq_state.dirty[prop_node->feature]) {
			prop = &pstate->prop[prop_node->feature];
			color_postpq_update_property(crtc, prop_node, prop);
			list_add_tail(&prop_node->dirty_head, &postpq->dirty_list);
			if (!prop_node->is_stored) {
				list_add_tail(&prop_node->history_head, &postpq->history_list);
				prop_node->is_stored = true;
			}
		}
	}

	color_postpq_commit_feature(crtc, postpq);

	color_postpq_flush(crtc, postpq);

	list_for_each_entry_safe(prop_node, next, &postpq->dirty_list, dirty_head) {
		list_del(&prop_node->dirty_head);
	}

	return 0;
}

static void color_postpq_module_init(struct color_postpq *postpq,
		struct postpq_hw_init_cfg *cfg)
{
	int i = 0;

	for (i = 0; i < POSTPQ_MODULE_MAX; i++) {
		if (postpq_module_init_func[i]) {
			postpq_module_init_func[i](postpq, cfg);
			postpq_module_flush_func[i](postpq);
		}
	}
}
static int color_postpq_pipe_init(struct drm_crtc *crtc)
{
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct postpq_hw_init_cfg cfg;
	struct dpu_crtc_state *cstate;
	struct dpu_crtc *dpu_crtc;

	if (!postpq) {
		DPU_ERROR("invalid postpq %pK\n", postpq);
		return -EINVAL;
	}

	dpu_crtc = to_dpu_crtc(crtc);
	cstate = to_dpu_crtc_state(crtc->state);

	if (cstate->lm_width && cstate->lm_height) {
		cfg.hdisplay = dpu_get_pipe_width(dpu_crtc, cstate);
		cfg.vdisplay = cstate->lm_height;
	} else {
		cfg.hdisplay = dpu_get_pipe_width(dpu_crtc, cstate);
		cfg.vdisplay = crtc->state->mode.vdisplay;
	}

	color_postpq_module_init(postpq, &cfg);

	DPU_DEBUG("postpq pipe init, display wxh = %d x %d\n",
			cfg.hdisplay, cfg.vdisplay);
	return 0;
}

#define SKIP_RESTOER_POSTPQ_FEATURES(prop_feature) \
	((prop_feature == DPU_CRTC_POSTPQ_USR_GAMMA) || \
		(prop_feature == DPU_CRTC_POSTPQ_3DLUT) || \
		(prop_feature == DPU_CRTC_POSTPQ_ACAD) || \
		(prop_feature == DPU_CRTC_POSTPQ_ACAD_EN))

static void postpq_rc_conifg_commit(struct drm_crtc *crtc,
		struct color_postpq *postpq, struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_hw_post_pipe_top *hw_post_pipe_top;
	struct dpu_crtc *dpu_crtc;

	dpu_crtc = to_dpu_crtc(crtc);
	hw_post_pipe_top = dpu_crtc->hw_post_pipe_top;

	if (!hw_post_pipe_top)
		return;

	hw_post_pipe_top->ops.rc_config(&hw_post_pipe_top->hw,
			hw_cfg->data);
}

static int color_postpq_restore(struct drm_crtc *crtc)
{
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct postpq_property_node *prop_node;
	bool dirty[POSTPQ_MODULE_MAX];
	struct postpq_hw_cfg hw_cfg;
	int i = 0;
	int idx;

	if (!postpq) {
		DPU_ERROR("invalid postpq %pK\n", postpq);
		return -EINVAL;
	}

	memset(dirty, 0, sizeof(dirty));

	DPU_COLOR_DEBUG("restore postpq effect\n");

	list_for_each_entry(prop_node, &postpq->history_list, history_head) {
		if (SKIP_RESTOER_POSTPQ_FEATURES(prop_node->feature))
			continue;

		if (postpq_feature_commit_func[prop_node->feature]) {
			color_postpq_hw_cfg_populate(prop_node, crtc->state, &hw_cfg);

			idx = to_postpq_module_idx(prop_node->feature);
			if (idx >= 0)
				dirty[idx] = true;

			if (prop_node->feature == DPU_CRTC_POSTPQ_RC) {
				postpq_rc_conifg_commit(crtc, postpq, &hw_cfg);
				continue;
			}

			postpq_feature_commit_func[prop_node->feature](crtc,
					postpq, &hw_cfg);
		}
	}

	dpu_color_postpq_hw_cfg_size_set(crtc->state);
	postpq_feature_enable(crtc, postpq);

	for (i = 0; i < POSTPQ_MODULE_MAX; i++) {
		if (postpq_module_flush_func[i] && dirty[i]) {
			if (i == POSTPQ_DPP_3DLUT) {
				if (!postpq->lut3d_tag.pong)
					continue;
				else
					postpq->lut3d_tag.switched = true;
			}
			if (i == POSTPQ_DPP_GAMMA) {
				if (!postpq->usrgma_tag.pong)
					continue;
				else
					postpq->usrgma_tag.switched = true;
			}

			postpq_module_flush_func[i](postpq);
		}
	}

	return 0;
}

static int color_postpq_clear(struct drm_crtc *crtc,
		struct drm_crtc_state *state)
{
	struct color_postpq *postpq = color_postpq_get(crtc);
	struct dpu_crtc_state *cstate;
	struct color_postpq_prop *prop;
	struct color_postpq_state *pstate;
	struct postpq_property_node *prop_node, *next;

	if (!postpq || !state) {
		DPU_ERROR("invalid postpq %pK state %pK\n",
				postpq, state);
		return -EINVAL;
	}

	cstate = to_dpu_crtc_state(state);
	pstate = &cstate->postpq_state;
	list_for_each_entry(prop_node, &postpq->feature_list, feature_head) {
		if (prop_node->blob_ptr) {
			drm_property_blob_put(prop_node->blob_ptr);
			prop_node->blob_ptr = NULL;
		}
		prop_node->prop_val = 0;
		prop_node->is_stored = 0;

		prop = &pstate->prop[prop_node->feature];
		if (prop->blob_ptr)
			drm_property_blob_put(prop->blob_ptr);
	}
	postpq->enabled_features = 0;
	memset(pstate->prop, 0, sizeof(pstate->prop));

	list_for_each_entry_safe(prop_node, next, &postpq->history_list, history_head) {
		list_del(&prop_node->history_head);
	}

	return 0;
}

struct color_postpq_funcs postpq_funcs = {
	.create_properties = color_postpq_create_properties,
	.set_property = color_postpq_set_property,
	.get_property = color_postpq_get_property,
	.check_properties = color_postpq_check_properties,
	.destroy_state = color_postpq_destroy_state,
	.commit = color_postpq_commit,
	.pipe_init = color_postpq_pipe_init,
	.hw_restore = color_postpq_restore,
	.status_dump = dpu_color_postpq_status_dump,
	.clear = color_postpq_clear,
};

int dpu_crtc_color_postpq_init(struct drm_crtc *crtc)
{
	struct dpu_crtc *dpu_crtc;
	struct color_postpq *postpq;

	DPU_COLOR_DEBUG("crtc postpq init\n");

	if (!crtc) {
		DPU_ERROR("invalid drm_crtc, %pK\n", crtc);
		return -EINVAL;
	}

	dpu_crtc = to_dpu_crtc(crtc);
	if (!dpu_crtc) {
		DPU_ERROR("invalid dpu_crtc, %pK\n", dpu_crtc);
		return -EINVAL;
	}

	if (dpu_crtc->postpq)
		goto exit;

	postpq = kzalloc(sizeof(*postpq), GFP_KERNEL);
	if (!postpq) {
		DPU_ERROR("alloc postpq fail\n");
		return -ENOMEM;
	}

	dpu_color_postpq_blob_init(crtc, postpq);
	INIT_LIST_HEAD(&postpq->feature_list);
	INIT_LIST_HEAD(&postpq->dirty_list);
	INIT_LIST_HEAD(&postpq->history_list);
	postpq->funcs = &postpq_funcs;

	postpq_prop_create_funcs_init(postpq_prop_create_func);
	postpq_feature_commit_funcs_init(postpq_feature_commit_func);
	postpq_module_flush_funcs_init(postpq_module_flush_func);
	postpq_module_init_funcs_init(postpq_module_init_func);
	dpu_crtc->postpq = postpq;
exit:
	return 0;
}

void dpu_crtc_color_postpq_deinit(struct drm_crtc *crtc)
{
	struct dpu_crtc *dpu_crtc;
	struct color_postpq *postpq;
	struct postpq_property_node *prop_node, *next;

	DPU_COLOR_DEBUG("crtc postpq deinit\n");

	if (!crtc) {
		DPU_ERROR("invalid drm_crtc, %pK\n", crtc);
		return;
	}

	dpu_crtc = to_dpu_crtc(crtc);
	if (!dpu_crtc) {
		DPU_ERROR("invalid dpu_crtc, %pK\n", dpu_crtc);
		return;
	}

	postpq = dpu_crtc->postpq;
	if (!postpq) {
		DPU_ERROR("invalid postpq, %pK\n", postpq);
		return;
	}

	if (postpq->hist_event.hist_blob)
		drm_property_blob_put(postpq->hist_event.hist_blob);

	list_for_each_entry_safe(prop_node, next, &postpq->feature_list,
				feature_head) {
		if (prop_node->prop_flags & DRM_MODE_PROP_BLOB
			&& prop_node->blob_ptr)
			drm_property_blob_put(prop_node->blob_ptr);

		list_del(&prop_node->feature_head);
		kfree(prop_node);
	}

	kfree(postpq);
	dpu_crtc->postpq = NULL;
}

struct color_postpq *color_postpq_get(struct drm_crtc *crtc)
{
	struct dpu_crtc *dpu_crtc = NULL;

	if (!crtc) {
		DPU_ERROR("invalid crtc %pK\n", crtc);
		return NULL;
	}

	dpu_crtc = to_dpu_crtc(crtc);

	return dpu_crtc->postpq;
}
