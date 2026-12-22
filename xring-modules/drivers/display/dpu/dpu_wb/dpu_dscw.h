/* SPDX-License-Identifier: GPL-2.0 */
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

#ifndef _DPU_DSCW_H_
#define _DPU_DSCW_H_

#include <linux/kfifo.h>
#include <linux/kthread.h>
#include <linux/spinlock.h>
#include <linux/types.h>
#include <linux/workqueue.h>

#include <display/xring_dpu_drm.h>
#include "dpu_hw_post_pipe_top_ops.h"

#define DSCW_EVENT_FIFO_SIZE (20)
#define DSCW_TIMEOUT_MS (1000)

struct dpu_crtc_state;

/* dpu dscw event type */
enum dscw_event_type {
	DSCW_EVENT_TYPE_DD_FRAME_DONE,
	DSCW_EVENT_TYPE_DD_OVERFLOW,
	DSCW_EVENT_TYPE_WAIT_CFG_DONE_FAIL,
	DSCW_EVENT_TYPE_WAIT_DD_FRAME_DONE_TIMEOUT,
};

/**
 * dpu_dscw_ctx - dpu dscw manager object
 *
 * @event_lock: spin lock for @crtc and
 * @crtc: crtcs of events
 * @event_info: event info fifo
 * @dscw_event_work: kthread_work for dscw event (queued on pipe_worker)
 * @watchdog_lock: spin lock for @pending_count
 * @pending_count: pending dscw event count
 * @dscw_timeout_work: kthread_delayed_work for dscw timeout (queued on pipe_worker)
 */
struct dpu_dscw_ctx {
	spinlock_t event_lock;
	struct drm_crtc *crtc;
	struct kfifo event_fifo;
	struct kthread_work dscw_event_work;

	spinlock_t watchdog_lock;
	int pending_count;
	struct kthread_delayed_work dscw_timeout_work;
};

/**
 * dpu_dscwr_buf_addr_info - dpu dscwr buffer address info
 *
 * @paddr: dma_buf physical address
 * @iova: dma_buf iova address
 * @tlb_pa: dma_buf tlb physical address
 */
struct dpu_dscwr_buf_addr_info {
	__u64 paddr;
	__u64 iova;
	__u64 tlb_pa;
};

/**
 * struct dpu_dscw_cfg - the dpu dscw configure message
 * @sel: dscw type select
 * @stride: actual size in bytes of one line in the buffer
 * @hsize: write-back width in bytes
 * @vszie: write-back height in lines
 * @base_addr_offset: write-back buffer base address offset
 * @sharefd: write-back buffer sharefd
 * @dd_format: deburnin format
 * @dd_slice_id: deburnin slice id, begin from 0
 * @dd_crop_left: deburnin crop left
 * @dd_crop_right: deburnin crop right
 * @dd_crop_top: deburnin crop top
 * @dd_crop_bottom: deburnin crop bottom
 * @buf_addr_info: buffer iommu addr info
 * @sbs_mode: panel is sbs mode or not
 * @use_cmdlist: use cmdlist to config dscr or not
 * @slc_en: enable slc or not
 */
struct dpu_dscw_cfg {
	enum dpu_dscw_type sel;
	__u16 stride;
	__u16 hsize;
	__u16 vsize;
	__u64 base_addr_offset;
	__s64 sharefd;

	enum dpu_dscw_dd_format  dd_format;
	__u8  dd_slice_id;
	__u16 dd_crop_left;
	__u16 dd_crop_right;
	__u16 dd_crop_top;
	__u16 dd_crop_bottom;

	struct dpu_dscwr_buf_addr_info buf_addr_info;
	__u8 sbs_mode;

	__u8 use_cmdlist;
	__u8 slc_en;
};

/**
 * dpu_dscw_create_blob_properties - create blob properties for dpu dscw
 * @crtc: the pointer of drm crtc
 * @dpu_crtc: the pointer of dpu crtc
 *
 * Return: 0 on success, error number on failure
 */
int dpu_dscw_create_blob_properties(struct drm_crtc *crtc, struct dpu_crtc *dpu_crtc);

/**
 * dpu_dscw_buf_lock - lock dscw sharefd, manage by buf sync,
 *                     and save dma_buffer in dpu_crtc_state
 * @dpu_crtc_state: the pointer for drm_crtc_state
 * @lock_list: the pointer for list_head
 */
void dpu_dscw_buf_lock(struct dpu_crtc_state *dpu_crtc_state, struct list_head *lock_list);

/**
 * dpu_dscwr_get_buf_addr_info - get dma_buf address info, it will do iommu map
 * @crtc: the pointer of drm crtc
 * @dma_buf: the pointer of dma_buf
 * @buf_addr_info: return dma_buf address info
 *
 * Return: 0 on success, error number on failure
 */
int dpu_dscwr_get_buf_addr_info(struct drm_crtc *crtc, struct dma_buf *dma_buf,
		struct dpu_dscwr_buf_addr_info *buf_addr_info);

/**
 * dpu_dscw_get_prop_cfg - get dpu dscw blob property configure message
 * @dscw_cfgs: dpu dscw configure message
 * @dpu_crtc_state: the pointer for dpu_crtc_state, contain dpu dscw blob property
 */
void dpu_dscw_get_prop_cfg(struct dpu_dscw_cfg *dscw_cfg, struct dpu_crtc_state *dpu_crtc_state);

/**
 * dpu_dscw_commit - commit dpu dscw, configure dpu dscw hardware
 * @crtc: the pointer of drm crtc
 * @dscw_cfg: the pointer of dpu dscw config
 */
void dpu_dscw_commit(struct drm_crtc *crtc, struct dpu_dscw_cfg *dscw_cfg);

/**
 * dpu_dscw_event_notify - notify dpu dscw event
 * @crtc: the pointer of drm crtc
 * @enum dscw_event_type: dscw event type
 */
void dpu_dscw_event_notify(struct drm_crtc *crtc, enum dscw_event_type type);

/**
 * dpu_dscw_ctx_init - init dpu dscw context
 *
 * Return: 0 on success, error number on failure
 */
int dpu_dscw_ctx_init(void);

/**
 * dpu_dscw_ctx_deinit - deinit dpu dscw context
 */
void dpu_dscw_ctx_deinit(void);

/**
 * dpu_dscw_prepare - prepare for used crtc
 */
void dpu_dscw_prepare(struct dpu_kms_module_param *param);

#endif
