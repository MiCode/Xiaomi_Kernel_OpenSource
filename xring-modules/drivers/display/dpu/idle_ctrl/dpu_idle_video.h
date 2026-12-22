/* SPDX-License-Identifier: GPL-2.0 */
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
/* Copyright (c) 2015-2018, The Linux Foundation. All rights reserved. */

#ifndef _DPU_IDLE_VIDEO_H_
#define _DPU_IDLE_VIDEO_H_

#include <linux/wait.h>

#include "dpu_hw_format.h"
#include "dpu_res_mgr.h"
#include "dksm_iommu.h"

struct dpu_idle_ctx;
struct dpu_irq_handler;

/*
 * Avoid buffer size cannot meet 4K alignment for dual mipi,
 * applying to ddr buffer.
 */
#define DSC_BUFFER_ALIGN (2 * PAGE_SIZE)

/**
 * dpu_video_idle_ctrl - private info for video idle
 * @is_dual_port: is dual mipi
 * @dsi_port: bit mask of dsi
 * @width: panel xres
 * @height: panel yres
 * @format: format of data flow after dsc
 * @buf_stride: reserved ddr buffer stride(byte num)
 * @buf_size: reserved ddr buffer size(byte num)
 * @buf_paddr: reserved ddr buffer physical addr
 * @buf_vaddr: reserved ddr buffer virtual addr
 * @iova_dom: reserved ddr buffer iommu iova domain
 * @idle_ctx: parent point
 * @dd_done_intr_id: dd done hw intr id (for wait_irq_signal)
 * @dd_overflow_intr_id: dd overflow hw intr id (for raw_get)
 * @dd_done_irq: interrupt handle for dd_done
 * @dd_overflow_irq: interrupt handle for dd_overflow
 */
struct dpu_video_idle_ctrl {
	bool is_dual_port;
	u8 dsi_port;
	u32 width;
	u32 height;
	enum pack_data_format format;

	/* reserved ddr buffer */
	u32 buf_stride;
	u32 buf_size;
	dma_addr_t buf_paddr;
	void *buf_vaddr;
	struct iova_domain iova_dom;

	struct dpu_idle_ctx *idle_ctx;
	int dd_done_intr_id;
	int dd_overflow_intr_id;
	struct dpu_irq_handle *dd_done_irq;
	struct dpu_irq_handle *dd_overflow_irq;
};

/**
 * dpu_video_idle_get_basic_policy - get basic policy of video idle
 *
 * Return basic policy
 */
u32 dpu_video_idle_get_basic_policy(void);

/**
 * dpu_video_idle_check_idle_policy - check idle policy valid for video idle
 *
 * @idle_policy: entry idle policy
 * Return: true for success, false for failure
 */
bool dpu_video_idle_check_idle_policy(u32 idle_policy);

/**
 * dpu_video_idle_prepare - prepare for video idle
 * Need to call it every time before enter idle, and it may fail
 *
 * @idle_ctx: point of idle ctx
 * Return: Return 0 for succ, else for fail
 */
int dpu_video_idle_prepare(struct dpu_idle_ctx *idle_ctx);

/**
 * dpu_video_idle_enter - enter video idle, switch to self flush mode
 *
 * @idle_ctx: point of idle ctx
 * Return: Return 0 for succ, else for fail
 */
int dpu_video_idle_enter(struct dpu_idle_ctx *idle_ctx);

/**
 * dpu_video_idle_exit - exit video idle, stop self flush mode
 *
 * @idle_ctx: point of idle ctx
 */
void dpu_video_idle_exit(struct dpu_idle_ctx *idle_ctx);

/**
 * dpu_video_idle_status_dump - dump video idle exception info
 * @idle_ctx: point of idle ctx
 */
void dpu_video_idle_status_dump(struct dpu_idle_ctx *idle_ctx);

/**
 * dpu_video_idle_init - init video idle
 *
 * Initialized once at kms init and may fail.
 * If it fails, you need to turn off the idle func.
 *
 * @idle_ctx: point of idle ctx
 * @display_type: display type id
 * Return 0 for succ, else for fail
 */
int dpu_video_idle_init(struct dpu_idle_ctx *idle_ctx, u32 display_type);

/**
 * dpu_video_idle_deinit - deinit video idle module
 *
 * @idle_ctx: point of idle ctx
 * @display_type: display type id
 */
void dpu_video_idle_deinit(struct dpu_idle_ctx *idle_ctx, u32 display_type);

/**
 * dpu_video_idle_get_avail_policy - get available idle policy array for video panel
 *
 * @policy: output pointer to policy array
 * @count: output pointer to array size
 */
void dpu_video_idle_get_avail_policy(const u32 **policy, u32 *count);

#endif
