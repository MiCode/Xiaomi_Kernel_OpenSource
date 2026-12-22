/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#ifndef _XRING_VENC_DUMP_H_
#define _XRING_VENC_DUMP_H_

#include "common/vcx_vcmd_priv.h"

// AXIFE_REGISTER_SIZE too large, only 80 registers exist in our register.xml
#define AXIFE_REG_DUMP_SIZE 80

/* offset of cmdbuf */
enum {
	OUTPUT_BUFFER_BASE_LSB  = 20,    //corresponds to swreg 8 in vc9000e
	SIZETBL_BUFFER_BASE_LSB = 22,    //corresponds to swreg 10 in vc9000e
	SIZETBL_BUFFER_BASE_MSB = 70,    //corresponds to swreg 58 in vc9000e
	OUTPUT_BUFFER_BASE_MSB  = 71,    //corresponds to swreg 59 in vc9000e
	AFBC_CONFIG_CMD         = 12,    //WREG VCMD for afbc
	AFBC_OFFSET             = 10,    //len of afbc cmd
};

/* offset of vcmd register */
enum {
	VCMD_INTERRUPT_SRC      = 2 * 4,    //whether vcmd has received an interrupt
	VCMD_WORK_STATE         = 15 * 4,   //bit 0-2: vcmd work state
	VCMD_ABORT_STATE        = 16 * 4,   //bit 0: start trigger, bit 3: abort mode
	VCMD_INTERRUPT_TRIGGER  = 17 * 4,   //whether vcmd has triggered an interrupt
	VCMD_INTERRUPT_ENABLE   = 18 * 4,   //whether vcmd interrupt can be sent to cpu
	VCMD_INTERRUPT_GATE     = 2 * 4,    //whether IPs interrupt can be sent to cpu
};

/* offset of vc9000e register */
enum {
	/* bit 0: */
	VC9000E_INTERRUPT            = 1 * 4,
	VC9000E_OUTPUT_BUFFER_LSB    = 8 * 4,
	VC9000E_SIZETBL_BUFFER_LSB   = 10 * 4,
	VC9000E_INPUT_Y_BUFFER_LSB   = 12 * 4,
	VC9000E_INPUT_CB_BUFFER_LSB  = 13 * 4,
	VC9000E_INPUT_CR_BUFFER_LSB  = 14 * 4,
	VC9000E_INPUT_Y_BUFFER_MSB   = 53 * 4,
	VC9000E_INPUT_CB_BUFFER_MSB  = 54 * 4,
	VC9000E_INPUT_CR_BUFFER_MSB  = 55 * 4,
	VC9000E_SIZETBL_BUFFER_MSB   = 58 * 4,
	VC9000E_OUTPUT_BUFFER_MSB    = 59 * 4,
	/*
	 * bit 0: interrupt, bit 1: interrupt enable, bit 2: normal/abnormal,
	 * VC9000E_bit 3: polling enable, bit22: polling interval
	 */
	VC9000E_POLLING_SLICEINFO    = 118 * 4,
	VC9000E_SLICEINFO_BUFFER_LSB = 507 * 4,
	VC9000E_SLICEINFO_BUFFER_MSB = 508 * 4,
};

/*brief dump register tag*/
enum {
	DUMP_VCMD_REG      = 1,
	DUMP_CORE_REG      = 1 << 1,
	DUMP_AXIFE_REG     = 1 << 2,
	DUMP_STATE_REG     = 1 << 3,
	DUMP_INTERRUPT_REG = 1 << 4,
	DUMP_BASE_INFO     = 1 << 5,
};

enum {
	REG_AXIFE0 = 0,
	REG_AXIFE1 = 1,
	REG_AXIFE_MAX
};

struct xring_venc_vcmd_state {
	char *vcmd_state;
	u32 vcmd_abort_state;
	u32 vcmd_start_trigger;
};

struct xring_venc_interrupt_info {
	u32 interrupt_src;
	u32 interrupt_enable;
	u32 interrupt_trigger;
	u32 interrupt_gate;
	u32 vc9000e_interrupt;
	u32 vc9000e_sliceinfo_interrupt;
};

struct xring_venc_buffer_info {
	u64 output_iova;
	u64 input_y_iova;
	u64 input_cb_iova;
	u64 input_cr_iova;
	u64 sizeTbl_iova;
	u64 sliceinfo_iova;
};

struct xring_venc_dump_regs {
	u32 dump_mask;
	u32 reg_vcmd[ASIC_SWREG_AMOUNT];
	u32 reg_core[ASIC_SWREG_AMOUNT];
	u32 reg_axife[REG_AXIFE_MAX][AXIFE_REG_DUMP_SIZE];
	struct xring_venc_vcmd_state vcmd_info;
	struct xring_venc_interrupt_info interrupt_info;
	struct xring_venc_buffer_info buffer_info;
};

//set dump registers
extern int vsi_dumplvl;
void _dump_brief_regs(void *dev, u32 dump);
#define dump_brief_regs(dev) do { \
if (vsi_dumplvl >= DUMP_REGISTER_LEVEL_BRIEF_ONERROR) \
	_dump_brief_regs(dev, DUMP_VCMD_REG | DUMP_AXIFE_REG | DUMP_STATE_REG | DUMP_INTERRUPT_REG); \
else \
	_dump_brief_regs(dev, DUMP_VCMD_REG | DUMP_CORE_REG | DUMP_AXIFE_REG | DUMP_STATE_REG | DUMP_INTERRUPT_REG); \
} while (0)

void get_brief_regs(void *_dev, u32 dump, struct xring_venc_dump_regs *regs);
void print_brief_regs(void *_dev, struct xring_venc_dump_regs *regs);
#endif
