/* SPDX-License-Identifier: GPL-2.0 */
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

#ifndef _DPU_IDLE_HELPER_H_
#define _DPU_IDLE_HELPER_H_

#include "dpu_idle_core.h"
#include "dpu_kms.h"

/**
 * dpu_idle_enable_ctrl - control idle enable status
 *
 * @type: idle vote type
 * @enable: true for enable idle, false for disable idle
 */
void dpu_idle_enable_ctrl(enum idle_vote_type type, bool enable);

/**
 * need_restore_after_idle - Need restore after exit idle
 *
 * @crtc: pointer of struct drm_crtc, used to match the target display
 * @mask: the mask of need restore condition, can use OR of enum idle_restore_policy
 * Return true or false.
 */
bool need_restore_after_idle(struct drm_crtc *crtc, u32 mask);

/**
 * dpu_idle_vote_count_string_get - get idle vote count string
 *
 * @buf: pointer of buffer to store vote count string
 * @len: length of buffer
 */
int dpu_idle_vote_count_string_get(char *buf, size_t len);

/**
 * dpu_idle_vote_count_dump - dump idle vote count
 */
void dpu_idle_vote_count_dump(void);

/**
 * dpu_idle_status_dump - dump idle status for cmd or video idle
 */
void dpu_idle_status_dump(void);

/**
 * dpu_idle_policy_switch - switch idle policy between BASIC and NORMAL
 * @display_type: display type id
 * @new_policy: target policy level
 */
void dpu_idle_policy_switch(uint32_t display_type, enum idle_policy_level new_policy);

void dpu_idle_event_notify(struct drm_crtc *crtc);

int dpu_idle_event_cb(struct drm_crtc *crtc);

void dpu_idle_register_irqs(struct dpu_kms *dpu_kms);

#endif
