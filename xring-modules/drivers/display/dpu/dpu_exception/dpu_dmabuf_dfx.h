/* SPDX-License-Identifier: GPL-2.0 */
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

#ifndef _DPU_DMABUF_DFX_H_
#define _DPU_DMABUF_DFX_H_

#include "dpu_exception.h"

/**
 * dpu_dmabuf_dump_and_check - dump dma_buf and perform AFBC header check
 * @ctx: the dpu debug context
 * @old_state: the drm atomic state
 * @frame_no: current frame number
 * @pipe_id: pipeline id
 *
 * Iterates old/new planes, for each plane that needs dump:
 *   1. dump dma_buf content to file
 *   2. if AFBC format, validate AFBC header (C1~C5 checks)
 */
void dpu_dmabuf_dump_and_check(struct dpu_dbg_ctx *ctx, struct drm_atomic_state *old_state,
		u64 frame_no, u32 pipe_id);

#endif /* _DPU_DMABUF_DFX_H_ */
