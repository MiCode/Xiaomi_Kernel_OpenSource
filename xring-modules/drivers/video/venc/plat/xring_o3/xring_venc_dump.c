// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#include <asm/io.h>
#include "xring/xring_venc_log.h"
#include "plat/include/xring_venc_platform_wrapper.h"
#include "xring/xring_venc_dev.h"

void _dump_brief_regs(void *_dev, u32 dump)
{
	u32 i = 0;
	u32 reg_val = 0;
	u64 base_lsb = 0;
	u64 base_msb = 0;
	u64 base = 0;
	u8 *vcmd_regs;
	u8 *vc9000e_regs;
	u8 *axife_regs;
	struct hantrovcmd_dev *dev = NULL;
	struct xring_venc_dev *enc_dev = NULL;
	vcmd_mgr_t *vcmd_mgr = NULL;

	if (!_dev)
		return;

	dev = (struct hantrovcmd_dev *)_dev;
	vcmd_mgr = (vcmd_mgr_t *)dev->handler;
	if (!vcmd_mgr) {
		vcmd_klog(LOGLVL_ERROR, "vcmd_mgr is NULL!\n");
		return;
	}

	vcmd_regs = (u8 *)dev->subsys_info->hwregs[SUB_MOD_VCMD];
	vc9000e_regs = (u8 *)dev->subsys_info->hwregs[SUB_MOD_MAIN];
	if (!vcmd_regs || !vc9000e_regs)
		return;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return;
	}

	if (!XRING_POWER_IS_DESIRED(enc_dev) || XRING_POWER_IS_SUSPENDING(enc_dev))
		return;

	if (dump & DUMP_VCMD_REG) {
		for (i = 0; i < ASIC_VCMD_SWREG_AMOUNT; i++) {
			reg_val = (u32)ioread32((void __iomem *)(vcmd_regs + i * 4));
			vcmd_klog(LOGLVL_WARNING, "vcmd swreg%d: 0x%x\n", i, reg_val);
		}
	}

	if (dump & DUMP_CORE_REG) {
		for (i = 0; i < ASIC_SWREG_AMOUNT; i++) {
			reg_val = (u32)ioread32((void __iomem *)(vc9000e_regs + i * 4));
			vcmd_klog(LOGLVL_WARNING, "vc9000e swreg%d: 0x%x\n", i, reg_val);
		}
	}

	if (dump & DUMP_AXIFE_REG) {
		if (dev->subsys_info->hwregs[SUB_MOD_AXIFE0]) {
			axife_regs = (u8 *)dev->subsys_info->hwregs[SUB_MOD_AXIFE0];
			for (i = 0; i < 80; i++) { //AXIFE_REGISTER_SIZE too large, only 80 registers exist in our register.xml
				reg_val = (u32)ioread32((void __iomem *)(axife_regs + i * 4));
				vcmd_klog(LOGLVL_WARNING, "axife0 swreg%d: 0x%x\n", i, reg_val);
			}
		}
		if (dev->subsys_info->hwregs[SUB_MOD_AXIFE1]) {
			axife_regs = (u8 *)dev->subsys_info->hwregs[SUB_MOD_AXIFE1];
			for (i = 0; i < 80; i++) { //AXIFE_REGISTER_SIZE too large, only 80 registers exist in our register.xml
				reg_val = (u32)ioread32((void __iomem *)(axife_regs + i * 4));
				vcmd_klog(LOGLVL_WARNING, "axife1 swreg%d: 0x%x\n", i, reg_val);
			}
		}
	}

	if (dump & DUMP_STATE_REG) {
		reg_val = (u32)ioread32((void __iomem *)(vcmd_regs + VCMD_WORK_STATE));
		switch (reg_val & 0x7) {
		case 0:
			vcmd_klog(LOGLVL_WARNING, "vcmd state: 0x%x (idle)\n", reg_val);
			break;
		case 1:
			vcmd_klog(LOGLVL_WARNING, "vcmd state: 0x%x (work)\n", reg_val);
			break;
		case 2:
			vcmd_klog(LOGLVL_WARNING, "vcmd state: 0x%x (stall)\n", reg_val);
			break;
		case 3:
			vcmd_klog(LOGLVL_WARNING, "vcmd state: 0x%x (pend)\n", reg_val);
			break;
		case 4:
			vcmd_klog(LOGLVL_WARNING, "vcmd state: 0x%x (abort)\n", reg_val);
			break;
		default:
			vcmd_klog(LOGLVL_WARNING, "vcmd state: 0x%x\n", reg_val);
			break;
		}
		reg_val = (u32)ioread32((void __iomem *)(vcmd_regs + VCMD_ABORT_STATE));
		vcmd_klog(LOGLVL_WARNING, "vcmd abort state: %u, start trigger: %u\n",
			(reg_val & 0x8), (reg_val & 0x1));
	}

	if (dump & DUMP_INTERRUPT_REG) {
		reg_val = (u32)ioread32((void __iomem *)(vcmd_regs + VCMD_INTERRUPT_SRC));
		vcmd_klog(LOGLVL_WARNING, "vcmd interrupt source: 0x%x", reg_val);
		reg_val = (u32)ioread32((void __iomem *)(vcmd_regs + VCMD_INTERRUPT_ENABLE));
		vcmd_klog(LOGLVL_WARNING, "vcmd interrupt enbale: 0x%x", reg_val);
		reg_val = (u32)ioread32((void __iomem *)(vcmd_regs + VCMD_INTERRUPT_TRIGGER));
		vcmd_klog(LOGLVL_WARNING, "vcmd interrupt trigger: 0x%x", reg_val);
		reg_val = (u32)ioread32((void __iomem *)(vcmd_regs + VCMD_INTERRUPT_GATE));
		vcmd_klog(LOGLVL_WARNING, "vcmd interrupt gate: 0x%x", reg_val);
		reg_val = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_INTERRUPT));
		vcmd_klog(LOGLVL_WARNING, "vc9000e interrupt: 0x%x", reg_val);
		reg_val = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_POLLING_SLICEINFO));
		vcmd_klog(LOGLVL_WARNING, "vc9000e sliceinfo interrupt: 0x%x", reg_val);
	}

	/*for bus error of vc9000e*/
	if (dump & DUMP_BASE_INFO) {
		base_lsb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_OUTPUT_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_OUTPUT_BUFFER_MSB));
		base = base_lsb + (base_msb << 32);
		vcmd_klog(LOGLVL_WARNING, "output buffer iova: 0x%llx", base);
		base_lsb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_INPUT_Y_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_INPUT_Y_BUFFER_MSB));
		base = base_lsb + (base_msb << 32);
		vcmd_klog(LOGLVL_WARNING, "input y buffer iova: 0x%llx", base);
		base_lsb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_INPUT_CB_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_INPUT_CB_BUFFER_MSB));
		base = base_lsb + (base_msb << 32);
		vcmd_klog(LOGLVL_WARNING, "input cb buffer iova: 0x%llx", base);
		base_lsb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_INPUT_CR_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_INPUT_CR_BUFFER_MSB));
		base = base_lsb + (base_msb << 32);
		vcmd_klog(LOGLVL_WARNING, "input cr buffer iova: 0x%llx", base);
		base_lsb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_SIZETBL_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_SIZETBL_BUFFER_MSB));
		base = base_lsb + (base_msb << 32);
		vcmd_klog(LOGLVL_WARNING, "sizeTbl buffer iova: 0x%llx", base);
		base_lsb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_SLICEINFO_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_SLICEINFO_BUFFER_MSB));
		base = base_lsb + (base_msb << 32);
		vcmd_klog(LOGLVL_WARNING, "sliceinfo buffer iova: 0x%llx", base);
	}
}

void get_brief_regs(void *_dev, u32 dump, struct xring_venc_dump_regs *regs)
{
	u32 i = 0;
	u32 reg_val = 0;
	u64 base_lsb = 0;
	u64 base_msb = 0;
	u8 *vcmd_regs;
	u8 *vc9000e_regs;
	u8 *axife_regs;
	struct hantrovcmd_dev *dev = NULL;
	struct xring_venc_dev *enc_dev = NULL;
	vcmd_mgr_t *vcmd_mgr = NULL;

	if (!_dev || !regs)
		return;

	dev = (struct hantrovcmd_dev *)_dev;
	vcmd_mgr = (vcmd_mgr_t *)dev->handler;
	if (!vcmd_mgr) {
		vcmd_klog(LOGLVL_ERROR, "vcmd_mgr is NULL!\n");
		return;
	}

	vcmd_regs = (u8 *)dev->subsys_info->hwregs[SUB_MOD_VCMD];
	vc9000e_regs = (u8 *)dev->subsys_info->hwregs[SUB_MOD_MAIN];
	if (!vcmd_regs || !vc9000e_regs)
		return;

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return;
	}

	if (!XRING_POWER_IS_DESIRED(enc_dev))
		return;

	regs->dump_mask = dump;
	if (dump & DUMP_VCMD_REG) {
		for (i = 0; i < ASIC_VCMD_SWREG_AMOUNT; i++)
			regs->reg_vcmd[i] = (u32)ioread32((void __iomem *)(vcmd_regs + i * 4));
	}

	if (dump & DUMP_CORE_REG) {
		for (i = 0; i < ASIC_SWREG_AMOUNT; i++)
			regs->reg_core[i] = (u32)ioread32((void __iomem *)(vc9000e_regs + i * 4));
	}

	if (dump & DUMP_AXIFE_REG) {
		if (dev->subsys_info->hwregs[SUB_MOD_AXIFE0]) {
			axife_regs = (u8 *)dev->subsys_info->hwregs[SUB_MOD_AXIFE0];
			// AXIFE_REGISTER_SIZE too large, only 80 registers exist in our register.xml
			for (i = 0; i < AXIFE_REG_DUMP_SIZE; i++)
				regs->reg_axife[REG_AXIFE0][i] = (u32)ioread32((void __iomem *)(axife_regs + i * 4));
		}
		if (dev->subsys_info->hwregs[SUB_MOD_AXIFE1]) {
			axife_regs = (u8 *)dev->subsys_info->hwregs[SUB_MOD_AXIFE1];
			// AXIFE_REGISTER_SIZE too large, only 80 registers exist in our register.xml
			for (i = 0; i < AXIFE_REG_DUMP_SIZE; i++)
				regs->reg_axife[REG_AXIFE1][i] = (u32)ioread32((void __iomem *)(axife_regs + i * 4));
		}
	}

	if (dump & DUMP_STATE_REG) {
		reg_val = (u32)ioread32((void __iomem *)(vcmd_regs + VCMD_WORK_STATE));
		switch (reg_val & 0x7) {
		case 0:
			regs->vcmd_info.vcmd_state = "idle";
			break;
		case 1:
			regs->vcmd_info.vcmd_state = "work";
			break;
		case 2:
			regs->vcmd_info.vcmd_state = "stall";
			break;
		case 3:
			regs->vcmd_info.vcmd_state = "pend";
			break;
		case 4:
			regs->vcmd_info.vcmd_state = "abort";
			break;
		default:
			regs->vcmd_info.vcmd_state = "unknown";
			vcmd_klog(LOGLVL_WARNING, "vcmd state: 0x%x\n", reg_val);
			break;
		}
		reg_val = (u32)ioread32((void __iomem *)(vcmd_regs + VCMD_ABORT_STATE));
		regs->vcmd_info.vcmd_abort_state = (reg_val & 0x8);
		regs->vcmd_info.vcmd_start_trigger = (reg_val & 0x1);
	}

	if (dump & DUMP_INTERRUPT_REG) {
		regs->interrupt_info.interrupt_src = (u32)ioread32((void __iomem *)(vcmd_regs + VCMD_INTERRUPT_SRC));
		regs->interrupt_info.interrupt_enable = (u32)ioread32((void __iomem *)(vcmd_regs + VCMD_INTERRUPT_ENABLE));
		regs->interrupt_info.interrupt_trigger = (u32)ioread32((void __iomem *)(vcmd_regs + VCMD_INTERRUPT_TRIGGER));
		regs->interrupt_info.interrupt_gate = (u32)ioread32((void __iomem *)(vcmd_regs + VCMD_INTERRUPT_GATE));
		regs->interrupt_info.vc9000e_interrupt = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_INTERRUPT));
		regs->interrupt_info.vc9000e_sliceinfo_interrupt =
				(u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_POLLING_SLICEINFO));
	}

	/*for bus error of vc9000e*/
	if (dump & DUMP_BASE_INFO) {
		base_lsb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_OUTPUT_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_OUTPUT_BUFFER_MSB));
		regs->buffer_info.output_iova = base_lsb + (base_msb << 32);

		base_lsb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_INPUT_Y_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_INPUT_Y_BUFFER_MSB));
		regs->buffer_info.input_y_iova = base_lsb + (base_msb << 32);

		base_lsb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_INPUT_CB_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_INPUT_CB_BUFFER_MSB));
		regs->buffer_info.input_cb_iova = base_lsb + (base_msb << 32);

		base_lsb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_INPUT_CR_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_INPUT_CR_BUFFER_MSB));
		regs->buffer_info.input_cr_iova = base_lsb + (base_msb << 32);

		base_lsb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_SIZETBL_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_SIZETBL_BUFFER_MSB));
		regs->buffer_info.sizeTbl_iova = base_lsb + (base_msb << 32);

		base_lsb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_SLICEINFO_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000e_regs + VC9000E_SLICEINFO_BUFFER_MSB));
		regs->buffer_info.sliceinfo_iova = base_lsb + (base_msb << 32);
	}
}

void print_brief_regs(void *_dev, struct xring_venc_dump_regs *regs)
{
	struct hantrovcmd_dev *dev = NULL;
	u32 dump;
	u32 i = 0;

	if (!_dev || !regs)
		return;

	dev = (struct hantrovcmd_dev *)_dev;
	dump = regs->dump_mask;
	if (dump & DUMP_VCMD_REG) {
		for (i = 0; i < ASIC_VCMD_SWREG_AMOUNT; i++)
			vcmd_klog(LOGLVL_WARNING, "vcmd swreg%d: 0x%x\n", i, regs->reg_vcmd[i]);
	}

	if (dump & DUMP_CORE_REG) {
		for (i = 0; i < ASIC_SWREG_AMOUNT; i++)
			vcmd_klog(LOGLVL_WARNING, "vc9000e swreg%d: 0x%x\n", i, regs->reg_core[i]);
	}

	if (dump & DUMP_AXIFE_REG) {
		if (dev->subsys_info->hwregs[SUB_MOD_AXIFE0]) {
			 // AXIFE_REGISTER_SIZE too large, only 80 registers exist in our register.xml
			for (i = 0; i < AXIFE_REG_DUMP_SIZE; i++)
				vcmd_klog(LOGLVL_WARNING, "axife0 swreg%d: 0x%x\n", i, regs->reg_axife[REG_AXIFE0][i]);
		}
		if (dev->subsys_info->hwregs[SUB_MOD_AXIFE1]) {
			 // AXIFE_REGISTER_SIZE too large, only 80 registers exist in our register.xml
			for (i = 0; i < AXIFE_REG_DUMP_SIZE; i++)
				vcmd_klog(LOGLVL_WARNING, "axife1 swreg%d: 0x%x\n", i, regs->reg_axife[REG_AXIFE1][i]);
		}
	}

	if (dump & DUMP_STATE_REG) {
		vcmd_klog(LOGLVL_WARNING, "vcmd state: %s\n", regs->vcmd_info.vcmd_state);
		vcmd_klog(LOGLVL_WARNING, "vcmd abort state: %u, start trigger: %u\n",
			regs->vcmd_info.vcmd_abort_state, regs->vcmd_info.vcmd_start_trigger);
	}

	if (dump & DUMP_INTERRUPT_REG) {
		vcmd_klog(LOGLVL_WARNING, "vcmd interrupt source: 0x%x", regs->interrupt_info.interrupt_src);
		vcmd_klog(LOGLVL_WARNING, "vcmd interrupt enbale: 0x%x", regs->interrupt_info.interrupt_enable);
		vcmd_klog(LOGLVL_WARNING, "vcmd interrupt trigger: 0x%x", regs->interrupt_info.interrupt_trigger);
		vcmd_klog(LOGLVL_WARNING, "vcmd interrupt gate: 0x%x", regs->interrupt_info.interrupt_gate);
		vcmd_klog(LOGLVL_WARNING, "vc9000e interrupt: 0x%x", regs->interrupt_info.vc9000e_interrupt);
		vcmd_klog(LOGLVL_WARNING, "vc9000e sliceinfo interrupt: 0x%x", regs->interrupt_info.vc9000e_sliceinfo_interrupt);
	}

	/*for bus error of vc9000e*/
	if (dump & DUMP_BASE_INFO) {
		vcmd_klog(LOGLVL_WARNING, "output buffer iova: 0x%llx", regs->buffer_info.output_iova);
		vcmd_klog(LOGLVL_WARNING, "input y buffer iova: 0x%llx", regs->buffer_info.input_y_iova);
		vcmd_klog(LOGLVL_WARNING, "input cb buffer iova: 0x%llx", regs->buffer_info.input_cb_iova);
		vcmd_klog(LOGLVL_WARNING, "input cr buffer iova: 0x%llx", regs->buffer_info.input_cr_iova);
		vcmd_klog(LOGLVL_WARNING, "sizeTbl buffer iova: 0x%llx", regs->buffer_info.sizeTbl_iova);
		vcmd_klog(LOGLVL_WARNING, "sliceinfo buffer iova: 0x%llx", regs->buffer_info.sliceinfo_iova);
	}
}
