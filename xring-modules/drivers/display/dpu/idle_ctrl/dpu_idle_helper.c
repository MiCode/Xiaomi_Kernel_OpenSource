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

#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <drm/drm_atomic.h>
#include <display/xring_dpu_drm.h>

#include "dpu_idle_helper.h"
#include "dpu_idle_cmd.h"
#include "dpu_idle_utils.h"
#include "dpu_kms.h"
#include "dpu_crtc.h"
#include "dpu_log.h"

void dpu_idle_enable_ctrl(enum idle_vote_type type, bool enable)
{
	if (enable)
		dpu_idle_vote_restart(type);
	else
		dpu_idle_vote_stop(type);
}

bool need_restore_after_idle(struct drm_crtc *crtc, u32 mask)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	struct dpu_idle_display_info *disp_info;
	int i;

	for (i = 0; i < DSI_DISPLAY_MAX; i++) {
		disp_info = &idle_ctx->dsi_display_infos[i];
		if (disp_info->crtc == crtc)
			return READ_ONCE(disp_info->restore_mode) & mask;

	}

	return false;
}

void dpu_idle_event_notify(struct drm_crtc *crtc)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	struct dpu_drm_event_notify event;

	event.length = sizeof(u32);
	event.type = DRM_PRIVATE_EVENT_IDLE;
	event.object_id = crtc->base.id;
	event.object_type = DRM_MODE_OBJECT_CRTC;
	dpu_drm_event_notify(crtc->dev, &event, (u8 *)(&idle_ctx->res_info));
}

int dpu_idle_event_cb(struct drm_crtc *crtc)
{
	dpu_crtc_intr_event_queue(crtc, dpu_idle_event_notify);
	return 0;
}

static int __maybe_unused dpu_idle_event_init(struct drm_crtc *crtc, void *event)
{
	struct dpu_crtc_event *idle_event;

	if (!crtc || !event)
		return -EINVAL;

	idle_event = (struct dpu_crtc_event *)event;
	switch (idle_event->event_type) {
	case DRM_PRIVATE_EVENT_IDLE:
		idle_event->cb = dpu_idle_event_cb;
		idle_event->enable = NULL;
		break;
	default:
		DPU_WARN("unknown idle event type %d", idle_event->event_type);
		return -ENOENT;
	}

	return 0;
}

int dpu_idle_vote_count_string_get(char *buf, size_t len)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	bool has_vote = false;
	int pos = 0;

	if (!buf) {
		DPU_ERROR("invalid input param\n");
		return 0;
	}

	pos += snprintf(buf + pos, len - pos, "vote_count: ");

	for (int i = 0; i < IDLE_VOTE_TYPE_NUM; i++) {
		if (idle_ctx->vote_count[i]) {
			pos += snprintf(buf + pos, len - pos, " %s[%u]",
				idle_vote_type_str[i], idle_ctx->vote_count[i]);
			has_vote = true;
		}
	}

	if (!has_vote)
		pos += snprintf(buf + pos, len - pos, "none");

	return pos;
}

void dpu_idle_vote_count_dump(void)
{
	char buf[256] = {0};

	dpu_idle_vote_count_string_get(buf, sizeof(buf));
	IDLE_DEBUG("%s\n", buf);
}

void dpu_idle_status_dump(void)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	struct dpu_idle_display_info *disp_info;
	char buf[256] = {0};

	IDLE_INFO("global: active=%d\n", idle_ctx->active);

	dpu_idle_vote_count_string_get(buf, sizeof(buf));
	IDLE_INFO("vote: %s\n", buf);

	for (int i = 0; i < DSI_DISPLAY_MAX; i++) {
		disp_info = &idle_ctx->dsi_display_infos[i];
		IDLE_INFO("display_%d: enable=%d power=%d policy=%#x mode=%s fps=%u expire=%d restore=%#lx\n",
				i, disp_info->feature_enable, disp_info->is_power_on,
				disp_info->idle_policy,
				disp_info->is_cmd_mode ? "cmd" : "video",
				disp_info->cur_fps,
				atomic_read(&disp_info->expire_count),
				READ_ONCE(disp_info->restore_mode));
		IDLE_INFO("display_%d trace: present=%u@%lluus enter=%u@%lluus enter_cnt=%u exit=%lluus\n",
				i,
				disp_info->trace.present_frame_no,
				ktime_to_us(disp_info->trace.present_time),
				disp_info->trace.enter_frame_no,
				ktime_to_us(disp_info->trace.enter_time),
				disp_info->trace.enter_cnt,
				ktime_to_us(disp_info->trace.exit_time));
		if (disp_info->ops.status_dump)
			disp_info->ops.status_dump(idle_ctx);
	}
}

void dpu_idle_policy_switch(uint32_t display_type, enum idle_policy_level new_policy)
{
	struct dpu_idle_ctx *idle_ctx = dpu_get_idle_ctx();
	struct dpu_idle_display_info *disp_info;
	u32 basic_policy;

	if (display_type >= DSI_DISPLAY_MAX) {
		IDLE_DEBUG("invalid display_type: %u\n", display_type);
		return;
	}
	disp_info = &idle_ctx->dsi_display_infos[display_type];

	if (!disp_info->ops.get_basic_policy)
		return;

	if (new_policy == BASIC) {
		basic_policy = disp_info->ops.get_basic_policy();
		dpu_idle_set_idle_policy(display_type, basic_policy, false);
	} else {
		dpu_idle_set_idle_policy(display_type, disp_info->idle_policy_normal, false);
	}

	IDLE_DEBUG("switch to %s level, policy:%#x\n",
		(new_policy == BASIC) ? "basic" : "normal", disp_info->idle_policy);
}
