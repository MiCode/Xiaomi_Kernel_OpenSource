// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#include <asm/io.h>
#include "xring/xring_vdec_log.h"
#include "plat/include/xring_vdec_platform_wrapper.h"
#include "xring/xring_vdec_dev.h"
#include "common/hantrovcmd_priv.h"

void _dump_brief_regs(void *_dev, u32 dump)
{
	u32 i = 0;
	u32 reg_val = 0;
	u64 base_lsb = 0;
	u64 base_msb = 0;
	u64 base = 0;
	u8 *vcmd_regs;
	u8 *vc9000d_regs;
	u8 *axife_regs;
	struct hantrovcmd_dev *dev = NULL;
	vcmd_mgr_t *vcmd_mgr = NULL;
	struct xring_vdec_dev *dec_dev = NULL;

	if (!_dev)
		return;

	dev = (struct hantrovcmd_dev *)_dev;
	vcmd_mgr = (vcmd_mgr_t *)dev->handler;
	if (!vcmd_mgr) {
		vcmd_klog(LOGLVL_ERROR, "vcmd_mgr is NULL!\n");
		return;
	}

	vcmd_regs = (u8 *)dev->subsys_info->hwregs[SUB_MOD_VCMD];
	vc9000d_regs = (u8 *)dev->subsys_info->hwregs[SUB_MOD_MAIN];
	if (!vcmd_regs || !vc9000d_regs)
		return;

	dec_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!dec_dev) {
		vcmd_klog(LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return;
	}
	if (!XRING_POWER_IS_DESIRED(dec_dev) || XRING_POWER_IS_SUSPENDING(dec_dev))
		return;

	if (dump & DUMP_VCMD_REG) {
		for (i = 0; i < ASIC_VCMD_SWREG_AMOUNT; i++) {
			reg_val = (u32)ioread32((void __iomem *)(vcmd_regs + i * 4));
			vcmd_klog(LOGLVL_WARNING, "vcmd swreg%d: 0x%x\n", i, reg_val);
		}
	}

	if (dump & DUMP_CORE_REG) {
		for (i = 0; i < MAX_REG_COUNT; i++) {
			reg_val = (u32)ioread32((void __iomem *)(vc9000d_regs + i * 4));
			vcmd_klog(LOGLVL_WARNING, "vc9000d swreg%d: 0x%x\n", i, reg_val);
		}
	}

	if (dump & DUMP_AXIFE_REG) {
		if (dev->subsys_info->hwregs[SUB_MOD_AXIFE]) {
			axife_regs = (u8 *)dev->subsys_info->hwregs[SUB_MOD_AXIFE];
			for (i = 0; i < 80; i++) { //AXIFE_REGISTER_SIZE too large, only 80 registers exist in our register.xml
				reg_val = (u32)ioread32((void __iomem *)(axife_regs + i * 4));
				vcmd_klog(LOGLVL_WARNING, "axife swreg%d: 0x%x\n", i, reg_val);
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
		reg_val = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_INTERRUPT));
		vcmd_klog(LOGLVL_WARNING, "vc9000d interrupt: 0x%x", reg_val);
	}

	/*for bus error of vc9000d*/
	if (dump & DUMP_BASE_INFO) {
		base_lsb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_PP0_LUMA_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_PP0_LUMA_BUFFER_MSB));
		base = base_lsb + (base_msb << 32);
		vcmd_klog(LOGLVL_WARNING, "PP0 luma iova: 0x%llx", base);
		base_lsb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_PP0_CHROMA_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_PP0_CHROMA_BUFFER_MSB));
		base = base_lsb + (base_msb << 32);
		vcmd_klog(LOGLVL_WARNING, "PP0 chroma iova: 0x%llx", base);

		base_lsb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_PP1_LUMA_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_PP1_LUMA_BUFFER_MSB));
		base = base_lsb + (base_msb << 32);
		vcmd_klog(LOGLVL_WARNING, "PP1 luma iova: 0x%llx", base);
		base_lsb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_PP1_CHROMA_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_PP1_CHROMA_BUFFER_MSB));
		base = base_lsb + (base_msb << 32);
		vcmd_klog(LOGLVL_WARNING, "PP1 chroma iova: 0x%llx", base);

		base_lsb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_PP1_RED_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_PP1_RED_BUFFER_MSB));
		base = base_lsb + (base_msb << 32);
		vcmd_klog(LOGLVL_WARNING, "PP1 Red channel: 0x%llx", base);
		base_lsb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_PP1_GREEN_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_PP1_GREEN_BUFFER_MSB));
		base = base_lsb + (base_msb << 32);
		vcmd_klog(LOGLVL_WARNING, "PP1 Green channel: 0x%llx", base);
		base_lsb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_PP1_BLUE_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_PP1_BLUE_BUFFER_MSB));
		base = base_lsb + (base_msb << 32);
		vcmd_klog(LOGLVL_WARNING, "PP1 Blue channel: 0x%llx", base);

		base_lsb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_STREAM_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_STREAM_BUFFER_MSB));
		base = base_lsb + (base_msb << 32);
		vcmd_klog(LOGLVL_WARNING, "stream iova: 0x%llx", base);
		base_lsb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_SLICE_TEXT_1_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_SLICE_TEXT_1_BUFFER_MSB));
		base = base_lsb + (((base_msb >> 16) & 0xFF) << 32); //bit 16:23 of base_msb is msb of iova
		vcmd_klog(LOGLVL_WARNING, "slice text 1 iova: 0x%llx", base);
		base_lsb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_SLICE_TEXT_2_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_SLICE_TEXT_2_BUFFER_MSB));
		base = base_lsb + (((base_msb >> 16) & 0xFF) << 32); //bit 16:23 of base_msb is msb of iova
		vcmd_klog(LOGLVL_WARNING, "slice text 2 iova: 0x%llx", base);
		base_lsb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_SLICE_TEXT_3_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_SLICE_TEXT_3_BUFFER_MSB));
		base = base_lsb + (((base_msb >> 16) & 0xFF) << 32); //bit 16:23 of base_msb is msb of iova
		vcmd_klog(LOGLVL_WARNING, "slice text 3 iova: 0x%llx", base);
		base_lsb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_SLICE_TEXT_4_BUFFER_LSB));
		base_msb = (u32)ioread32((void __iomem *)(vc9000d_regs + VC9000D_SLICE_TEXT_4_BUFFER_MSB));
		base = base_lsb + (((base_msb >> 16) & 0xFF) << 32); //bit 16:23 of base_msb is msb of iova
		vcmd_klog(LOGLVL_WARNING, "slice text 4 iova: 0x%llx", base);
	}
}
