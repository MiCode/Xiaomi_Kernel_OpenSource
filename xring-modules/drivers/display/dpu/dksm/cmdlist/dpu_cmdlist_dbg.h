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

#ifndef _DPU_CMDLIST_DBG_H_
#define _DPU_CMDLIST_DBG_H_

#include <linux/types.h>
#include <linux/fs.h>
#include "dpu_exception_dump.h"

/**
 * dpu_cmdlist_dbg_enable - enable or disable cmdlist dbg irq
 * @enable: mask or unmask the cmdlist dbg irq
 */
void dpu_cmdlist_dbg_enable(bool enable);

/**
 * dpu_cmdlist_dbg_clear - clear cmdlist dbg irq raw status
 */
void dpu_cmdlist_dbg_clear(void);

/**
 * dpu_cmdlist_dbg_save - return cmdlist dbg irq raw status
 */
uint32_t dpu_cmdlist_dbg_save(void);

/**
 * dpu_cmdlist_frame_dump_to_file - dump cfg to file
 * @frame_id: cmdlist id of this frame
 * @frame_no: number of this frame
 * @type: cfg dump type
 */
int dpu_cmdlist_frame_dump_to_file(s64 id, u64 frame_no,
		unsigned int pipe_id, enum dpu_hw_cfg_dump_type type);

/**
 * dpu_cmdlist_frame_set_dump_cnt - set cmdlist dump frame cnt
 * @cnt: dump frame cnt
 */
void dpu_cmdlist_frame_set_dump_cnt(u8 cnt);

/**
 * parse_cmdlist_dbg_irq_status - parse cmdlist dbg irq status
 * @value: reg value to parse
 */
void parse_cmdlist_dbg_irq_status(u32 value);

#endif
