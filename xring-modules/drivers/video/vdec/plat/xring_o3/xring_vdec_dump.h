/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#ifndef _XRING_VDEC_DUMP_H_
#define _XRING_VDEC_DUMP_H_

#include "xring_vpu_log.h"
/*brief dump register tag*/
enum {
	DUMP_VCMD_REG = 1,
	DUMP_CORE_REG = 1 << 1,
	DUMP_AXIFE_REG = 1 << 2,
	DUMP_STATE_REG = 1 << 3,
	DUMP_INTERRUPT_REG = 1 << 4,
	DUMP_BASE_INFO = 1 << 5,
};
/*offset of vcmd register*/
enum {
	VCMD_INTERRUPT_SRC = 2 * 4,          //whether vcmd has received an interrupt
	VCMD_WORK_STATE = 15 * 4,            //bit 0-2: vcmd work state
	VCMD_ABORT_STATE = 16 * 4,           //bit 0: start trigger, bit 3: abort mode
	VCMD_INTERRUPT_TRIGGER = 17 * 4,     //whether vcmd has triggered an interrupt
	VCMD_INTERRUPT_ENABLE = 18 * 4,      //whether vcmd interrupt can be sent to cpu
	VCMD_INTERRUPT_GATE = 2 * 4,         //whether IPs interrupt can be sent to cpu
};
/*offset of vc9000d register*/
enum {
	VC9000D_INTERRUPT = 1 * 4,
	VC9000D_PP0_LUMA_BUFFER_MSB = 385 * 4,
	VC9000D_PP0_LUMA_BUFFER_LSB = 386 * 4,
	VC9000D_PP0_CHROMA_BUFFER_MSB = 387 * 4,
	VC9000D_PP0_CHROMA_BUFFER_LSB = 388 * 4,
	VC9000D_PP1_LUMA_BUFFER_MSB = 513 * 4,
	VC9000D_PP1_LUMA_BUFFER_LSB = 514 * 4,
	VC9000D_PP1_CHROMA_BUFFER_MSB = 515 * 4,
	VC9000D_PP1_CHROMA_BUFFER_LSB = 516 * 4,
	VC9000D_PP1_RED_BUFFER_MSB = 513 * 4,
	VC9000D_PP1_RED_BUFFER_LSB = 514 * 4,
	VC9000D_PP1_GREEN_BUFFER_MSB = 515 * 4,
	VC9000D_PP1_GREEN_BUFFER_LSB = 516 * 4,
	VC9000D_PP1_BLUE_BUFFER_MSB = 517 * 4,
	VC9000D_PP1_BLUE_BUFFER_LSB = 518 * 4,
	VC9000D_STREAM_BUFFER_MSB = 168 * 4,
	VC9000D_STREAM_BUFFER_LSB = 169 * 4,
	VC9000D_SLICE_TEXT_1_BUFFER_MSB = 470 * 4, //bits 16:23
	VC9000D_SLICE_TEXT_1_BUFFER_LSB = 471 * 4,
	VC9000D_SLICE_TEXT_2_BUFFER_MSB = 477 * 4, //bits 16:23
	VC9000D_SLICE_TEXT_2_BUFFER_LSB = 478 * 4,
	VC9000D_SLICE_TEXT_3_BUFFER_MSB = 484 * 4, //bits 16:23
	VC9000D_SLICE_TEXT_3_BUFFER_LSB = 485 * 4,
	VC9000D_SLICE_TEXT_4_BUFFER_MSB = 491 * 4, //bits 16:23
	VC9000D_SLICE_TEXT_4_BUFFER_LSB = 492 * 4,
};

extern int vsi_dumplvl;
//set dump registers
void _dump_brief_regs(void *dev, u32 dump);
#define dump_brief_regs(dev) do { \
if (vsi_dumplvl >= DUMP_REGISTER_LEVEL_BRIEF_ONERROR) \
	_dump_brief_regs(dev, DUMP_VCMD_REG | DUMP_AXIFE_REG | DUMP_STATE_REG | DUMP_INTERRUPT_REG); \
else \
	_dump_brief_regs(dev, DUMP_VCMD_REG | DUMP_CORE_REG | DUMP_AXIFE_REG | DUMP_STATE_REG | DUMP_INTERRUPT_REG); \
} while (0)

#endif
