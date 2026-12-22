// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#include <asm/io.h>
#include <linux/uaccess.h>
#include <linux/errno.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/ioport.h>
#include <linux/kernel.h>
#include <linux/mm.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/sched.h>
#include <linux/semaphore.h>
#include <linux/spinlock.h>
#include <linux/slab.h>
#include <linux/version.h>
#include <linux/wait.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/of_irq.h>
#include <linux/types.h>
#include <linux/bitops.h>
#include <linux/mod_devicetable.h>
#include <linux/delay.h>
#include <linux/dma-map-ops.h>
#include <linux/platform_device.h>
#include <linux/dma-buf.h>
#include <linux/of_device.h>
#include <linux/vmalloc.h>
#include <linux/time.h>
#include <dt-bindings/xring/platform-specific/vpu/vdec/hantrodec_defs.h>
#include "common/vcmdswhwregisters.h"
#include "common/subsys.h"
#ifdef SUPPORT_AXIFE
#include "common/hantroaxife.h"
#endif
#ifdef SUPPORT_AFBC
#include "common/hantroafbc.h"
#endif
#include "common/subsys_cfg.h"
#include "common/klog.h"
#include "common/hantrodec_priv.h"
#include <dt-bindings/xring/platform-specific/vpu/vdec/hantrodec.h>
#include "xring/xring_vdec_dev.h"

#define IS_G1(hw_id)                    (((hw_id) == 0x6731) ? 1 : 0)
#define IS_G2(hw_id)                    (((hw_id) == 0x6732) ? 1 : 0)
#define IS_VCD(hw_id)                   (((hw_id) == 0x9001) ? 1 : 0)
#define IS_BIGOCEAN(hw_id)              (((hw_id) == 0xB16D) ? 1 : 0)
#define HW_BUILD_ID_1_F_5_8            0x1F58
#define HW_BUILD_ID_1_F_5_9            0x1F59
#define HW_BUILD_ID_1_F_6_6            0x1F66
#define HW_BUILD_ID_1_F_7_0            0x1F70

/* Some IPs HW configuration parameters for APB Filter */
/* Because now such information can't be
 * read from APB filter configuration registers
 */
/* The fixed value have to be used */
#define VCD_NUM_MASK_REG                336
#define VCD_NUM_MODE                    4
#define VCD_MASK_REG_OFFSET             4096
#define VCD_MASK_BITS_PER_REG           1

#define VCDJ_NUM_MASK_REG               332
#define VCDJ_NUM_MODE                   1
#define VCDJ_MASK_REG_OFFSET            4096
#define VCDJ_MASK_BITS_PER_REG          1

#define AV1_NUM_MASK_REG                303
#define AV1_NUM_MODE                    1
#define AV1_MASK_REG_OFFSET             4096
#define AV1_MASK_BITS_PER_REG           1

#define AXIFE_NUM_MASK_REG              144
#define AXIFE_NUM_MODE                  1
#define AXIFE_MASK_REG_OFFSET           4096
#define AXIFE_MASK_BITS_PER_REG         1

#define CORE_MASK_CLIENTTYPE_BITMAP     16

#define DWL_CLIENT_TYPE_H264_DEC        1U
#define DWL_CLIENT_TYPE_MPEG4_DEC       2U
#define DWL_CLIENT_TYPE_JPEG_DEC        3U
#define DWL_CLIENT_TYPE_PP              4U
#define DWL_CLIENT_TYPE_VC1_DEC         5U
#define DWL_CLIENT_TYPE_MPEG2_DEC       6U
#define DWL_CLIENT_TYPE_VP6_DEC         7U
#define DWL_CLIENT_TYPE_AVS_DEC         8U
#define DWL_CLIENT_TYPE_RV_DEC          9U
#define DWL_CLIENT_TYPE_VP8_DEC         10U
#define DWL_CLIENT_TYPE_VP9_DEC         11U
#define DWL_CLIENT_TYPE_HEVC_DEC        12U
#define DWL_CLIENT_TYPE_ST_PP           14U
#define DWL_CLIENT_TYPE_H264_MAIN10     15U
#define DWL_CLIENT_TYPE_AVS2_DEC        16U
#define DWL_CLIENT_TYPE_AV1_DEC         17U
#define DWL_CLIENT_TYPE_VVC_DEC         18U

/***********global variable declaration********/
static const int DecHwId[] = {
	0x6731, /* G1 */
	0x6732, /* G2 */
	0xB16D, /* BigOcean */
	0x9001 /* VCD */
};

/* here's all the must remember stuff */
static int ReserveIO(struct SubsysMgr *subsys_mgr);
static void ReleaseIO(struct SubsysMgr *subsys_mgr);
static int CheckHwId(struct SubsysMgr *subsys_mgr);

/**
 * @brief stop vcd normall
 */
int abort_vcd(u8 *reg_base)
{
	u32 status;

	status = (u32)ioread32((void __iomem *)(reg_base + HANTRODEC_IRQ_STAT_DEC_OFF));
	if (status & 0x1) {
		//abort vcd
		status |= HANTRODEC_DEC_ABORT;
		iowrite32(status, (void __iomem *)(reg_base + HANTRODEC_IRQ_STAT_DEC_OFF));

		vdec_klog(LOGLVL_FLOW, "abort vcd");
		return 1;
	}

	return 0;
}

/**
 * @brief stop vcd when watchdog triggered
 */
int watchdog_stop_vcd(u8 *reg_base)
{
	u32 status;

	if (abort_vcd(reg_base)) {
		mdelay(10); //delay 10ms
		status = (u32)ioread32((void __iomem *)(reg_base + HANTRODEC_IRQ_STAT_DEC_OFF));
		//Stop VCD by setting reg1 bit0 to 0.
		if ((status & 0x1) == 0)
			iowrite32(0, (void __iomem *)(reg_base + HANTRODEC_IRQ_STAT_DEC_OFF));
	}

	return 0;
}

static char *CoreTypeStr(enum CoreType ct)
{
	switch (ct) {
	case HW_VCD:
		return "HW_VCD";
	case HW_VCDJ:
		return "HW_VCDJ";
	case HW_VCMD:
		return "HW_VCMD";
	case HW_MMU:
		return "HW_MMU";
	case HW_MMU_WR:
		return "HW_MMU_WR";
	case HW_DEC400:
		return "HW_DEC400";
	case HW_AXIFE:
		return "HW_AXIFE";
	case HW_AFBC:
		return "HW_AFBC";
	case HW_ARB:
		return "HW_ARB";
	default:
		return "Invalid core type";
	}
}

static char *IoctlCmdStr(unsigned int cmd)
{
	switch (cmd) {
	case HANTRODEC_IOC_MC_CORES:
		return "HANTRODEC_IOC_MC_CORES";
	case HANTRODEC_IOCGHWOFFSET:
		return "HANTRODEC_IOCGHWOFFSET";
	case HANTRODEC_IOCGHWIOSIZE:
		return "HANTRODEC_IOCGHWIOSIZE";
	case HANTRODEC_IOC_MC_OFFSETS:
		return "HANTRODEC_IOC_MC_OFFSETS";
	case HANTRODEC_IOC_CLI:
		return "HANTRODEC_IOC_CLI";
	case HANTRODEC_IOC_STI:
		return "HANTRODEC_IOC_STI";
	case HANTRODEC_IOCS_DEC_PUSH_REG:
		return "HANTRODEC_IOCS_DEC_PUSH_REG";
	case HANTRODEC_IOCS_DEC_PULL_REG:
		return "HANTRODEC_IOCS_DEC_PULL_REG";
	case HANTRODEC_IOCH_DEC_RESERVE:
		return "HANTRODEC_IOCH_DEC_RESERVE";
	case HANTRODEC_IOCT_DEC_RELEASE:
		return "HANTRODEC_IOCT_DEC_RELEASE";
	case HANTRODEC_IOCX_DEC_WAIT:
		return "HANTRODEC_IOCX_DEC_WAIT";
	case HANTRODEC_IOCG_CORE_WAIT:
		return "HANTRODEC_IOCG_CORE_WAIT";
	case HANTRODEC_IOX_ASIC_ID:
		return "HANTRODEC_IOX_ASIC_ID";
	case HANTRODEC_IOCG_CORE_ID:
		return "HANTRODEC_IOCG_CORE_ID";
	case HANTRODEC_IOCS_DEC_WRITE_REG:
		return "HANTRODEC_IOCS_DEC_WRITE_REG";
	case HANTRODEC_IOCS_DEC_READ_REG:
		return "HANTRODEC_IOCS_DEC_READ_REG";
	case HANTRODEC_IOX_ASIC_BUILD_ID:
		return "HANTRODEC_IOX_ASIC_BUILD_ID";
	case HANTRODEC_IOX_SUBSYS:
		return "HANTRODEC_IOX_SUBSYS";
	case HANTRODEC_IOCS_DEC_WRITE_APBFILTER_REG:
		return "HANTRODEC_IOCS_DEC_WRITE_APBFILTER_REG";
	case HANTRODEC_DEBUG_STATUS:
		return "HANTRODEC_DEBUG_STATUS";
	/* VCMD */
	case HANTRO_VCMD_IOCH_GET_CMDBUF_PARAMETER:
		return "HANTRO_VCMD_IOCH_GET_CMDBUF_PARAMETER";
	case HANTRO_VCMD_IOCH_GET_CMDBUF_POOL_SIZE:
		return "HANTRO_VCMD_IOCH_GET_CMDBUF_POOL_SIZE";
	case HANTRO_VCMD_IOCH_SET_CMDBUF_POOL_BASE:
		return "HANTRO_VCMD_IOCH_SET_CMDBUF_POOL_BASE";
	case HANTRO_VCMD_IOCH_GET_VCMD_PARAMETER:
		return "HANTRO_VCMD_IOCH_GET_VCMD_PARAMETER";
	case HANTRO_VCMD_IOCH_RESERVE_CMDBUF:
		return "HANTRO_VCMD_IOCH_RESERVE_CMDBUF";
	case HANTRO_VCMD_IOCH_LINK_RUN_CMDBUF:
		return "HANTRO_VCMD_IOCH_LINK_RUN_CMDBUF";
	case HANTRO_VCMD_IOCH_WAIT_CMDBUF:
		return "HANTRO_VCMD_IOCH_WAIT_CMDBUF";
	case HANTRO_VCMD_IOCH_RELEASE_CMDBUF:
		return "HANTRO_VCMD_IOCH_RELEASE_CMDBUF";
	case HANTRO_VCMD_IOCH_DROP_OWNER:
		return "HANTRO_VCMD_IOCH_DROP_OWNER";
	case HANTRO_VCMD_IOCH_PUSH_SLICE_REG:
		return "HANTRO_VCMD_IOCH_PUSH_SLICE_REG";
	case HANTRO_VCMD_IOCH_ABORT_CMDBUF:
		return "HANTRO_VCMD_IOCH_ABORT_CMDBUF";
	case HANTRO_VCMD_IOCH_WAIT_OWNER_DONE:
		return "HANTRO_VCMD_IOCH_WAIT_OWNER_DONE";
	case HANTRO_VCMD_TOCH_GET_CMDBUF_STATUS:
		return "HANTRO_VCMD_TOCH_GET_CMDBUF_STATUS";
	/* AXI FE / APB filter */
	case HANTRODEC_IOC_APBFILTER_CONFIG:
		return "HANTRODEC_IOC_APBFILTER_CONFIG";
	case HANTRODEC_IOC_AXIFE_CONFIG:
		return "HANTRODEC_IOC_AXIFE_CONFIG";
	default:
		return "Invalid ioctl cmd";
	}
}

static void ReadCoreConfig(struct SubsysMgr *subsys_mgr)
{
	hantrodec_t *dev;
	int c, j;
	u32 reg, tmp, mask;
	u32 *regs_va;
	u32 hw_build_id;

	for (c = 0; c < subsys_mgr->cores; c++) {
		dev = &subsys_mgr->hantrodec_data[c];
		for (j = 0; j < HW_CORE_MAX; j++) {
			if (j != HW_VCD && j != HW_VCDJ)
				continue;
			if (use_vcmd)
				regs_va = get_submodule_regs_va(subsys_mgr->vcmd_mgr, c, SUB_MOD_MAIN);
			/* NOT defined core type */
			if (!dev->hwregs[j])
				continue;
			/* Decoder configuration */
			if (IS_VCD(dev->hw_id[j])) {
				if (!use_vcmd)
					reg = ioread32((void __iomem *)(dev->hwregs[j] +
						HANTRODEC_SYNTH_CFG * 4));
				else
					reg = *(regs_va + HANTRODEC_SYNTH_CFG);

				vdec_klog(LOGLVL_CONFIG, "subsys[%d] swreg[%d] = 0x%08x\n",
					c, HANTRODEC_SYNTH_CFG, reg);

				tmp = (reg >> DWL_H264_E) & 0x3U;
				if (tmp)
					vdec_klog(LOGLVL_CONFIG, "subsys[%d] has H264\n",
						c);
				dev->core_cfg |= tmp ? 1 << DWL_CLIENT_TYPE_H264_DEC : 0;

				tmp = (reg >> DWL_H264HIGH10_E) & 0x01U;
				if (tmp)
					vdec_klog(LOGLVL_CONFIG, "subsys[%d] has H264HIGH10\n",
						c);
				dev->core_cfg |= tmp ? 1 << DWL_CLIENT_TYPE_H264_DEC : 0;

				tmp = (reg >> DWL_AVS2_E) & 0x03U;
				if (tmp)
					vdec_klog(LOGLVL_CONFIG, "subsys[%d] has AVS2\n",
						c);
				dev->core_cfg |= tmp ? 1 << DWL_CLIENT_TYPE_AVS2_DEC : 0;

				tmp = (reg >> DWL_AV1_E) & 0x01U;
				if (tmp)
					vdec_klog(LOGLVL_CONFIG, "subsys[%d] has AV1\n",
						c);
				dev->core_cfg |= tmp ? 1 << DWL_CLIENT_TYPE_AV1_DEC : 0;

				tmp = (reg >> DWL_JPEG_E) & 0x01U;
				if (tmp)
					vdec_klog(LOGLVL_CONFIG, "subsys[%d] has JPEG\n",
						c);
				dev->core_cfg |= tmp ? 1 << DWL_CLIENT_TYPE_JPEG_DEC : 0;

				tmp = (reg >> DWL_HJPEG_E) & 0x01U;
				if (tmp)
					vdec_klog(LOGLVL_CONFIG, "subsys[%d] has HJPEG\n",
						c);
				dev->core_cfg |= tmp ? 1 << DWL_CLIENT_TYPE_JPEG_DEC : 0;

				tmp = (reg >> DWL_VVC_E) & 0x01U;
				if (tmp)
					vdec_klog(LOGLVL_CONFIG, "subsys[%d] has VVC\n",
						c);
				dev->core_cfg |= tmp ? 1 << DWL_CLIENT_TYPE_VVC_DEC : 0;

				tmp = (reg >> DWL_MPEG4_E) & 0x3U;
				if (tmp)
					vdec_klog(LOGLVL_CONFIG, "subsys[%d] has MPEG4\n",
						c);
				dev->core_cfg |= tmp ? 1 << DWL_CLIENT_TYPE_MPEG4_DEC : 0;

				tmp = (reg >> DWL_VC1_E) & 0x3U;
				if (tmp)
					vdec_klog(LOGLVL_CONFIG, "subsys[%d] has VC1\n",
						c);
				dev->core_cfg |= tmp ? 1 << DWL_CLIENT_TYPE_VC1_DEC : 0;

				tmp = (reg >> DWL_MPEG2_E) & 0x01U;
				if (tmp)
					vdec_klog(LOGLVL_CONFIG, "subsys[%d] has MPEG2\n",
						c);
				dev->core_cfg |= tmp ? 1 << DWL_CLIENT_TYPE_MPEG2_DEC : 0;

				tmp = (reg >> DWL_VP6_E) & 0x01U;
				if (tmp)
					vdec_klog(LOGLVL_CONFIG, "subsys[%d] has VP6\n",
						c);
				dev->core_cfg |= tmp ? 1 << DWL_CLIENT_TYPE_VP6_DEC : 0;

				if (!use_vcmd)
					reg = ioread32((void __iomem *)(dev->hwregs[j] +
						HANTRODEC_SYNTH_CFG_2 * 4));
				else
					reg = *(regs_va + HANTRODEC_SYNTH_CFG_2);

				vdec_klog(LOGLVL_CONFIG, "subsys[%d] swreg[%d] = 0x%08x\n",
					c, HANTRODEC_SYNTH_CFG_2, reg);

				if (!use_vcmd)
					hw_build_id = ioread32((void __iomem *)(dev->hwregs[j] +
							HANTRODEC_HWBUILD_ID_OFF));
				else
					hw_build_id = *(regs_va + HANTRODEC_HWBUILD_ID_OFF);
				if (hw_build_id != HW_BUILD_ID_1_F_7_0) {
					/* VP7 and WEBP is part of VP8 */
					mask = (1 << DWL_VP8_E) |
						(1 << DWL_VP7_E) |
						(1 << DWL_WEBP_E);
					tmp = (reg & mask);
					if (tmp & (1 << DWL_VP8_E))
						vdec_klog(LOGLVL_CONFIG, "subsys[%d] has VP8\n",
							c);
					if (tmp & (1 << DWL_VP7_E))
						vdec_klog(LOGLVL_CONFIG, "subsys[%d] has VP7\n",
							c);
					if (tmp & (1 << DWL_WEBP_E))
						vdec_klog(LOGLVL_CONFIG, "subsys[%d] has WebP\n",
							c);
					dev->core_cfg |= tmp ? 1 << DWL_CLIENT_TYPE_VP8_DEC :
					  0;
				}

				tmp = (reg >> DWL_AVS_E) & 0x01U;
				if (tmp)
					vdec_klog(LOGLVL_CONFIG, "subsys[%d] has AVS\n",
						c);
				dev->core_cfg |= tmp ? 1 << DWL_CLIENT_TYPE_AVS_DEC : 0;

				tmp = (reg >> DWL_RV_E) & 0x03U;
				if (tmp)
					vdec_klog(LOGLVL_CONFIG, "subsys[%d] has RV\n",
						c);
				dev->core_cfg |= tmp ? 1 << DWL_CLIENT_TYPE_RV_DEC : 0;

				if (!use_vcmd)
					reg = ioread32((void __iomem *)(dev->hwregs[j] +
							HANTRODEC_SYNTH_CFG_3 * 4));
				else
					reg = *(regs_va + HANTRODEC_SYNTH_CFG_3);
				vdec_klog(LOGLVL_CONFIG, "subsys[%d] swreg[%d] = 0x%08x\n",
					c, HANTRODEC_SYNTH_CFG_3, reg);

				tmp = (reg >> DWL_HEVC_E) & 0x07U;
				if (tmp)
					vdec_klog(LOGLVL_CONFIG, "subsys[%d] has HEVC\n",
						c);
				dev->core_cfg |= tmp ? 1 << DWL_CLIENT_TYPE_HEVC_DEC : 0;

				tmp = (reg >> DWL_VP9_E) & 0x07U;
				if (tmp)
					vdec_klog(LOGLVL_CONFIG, "subsys[%d] has VP9\n",
						c);
				dev->core_cfg |= tmp ? 1 << DWL_CLIENT_TYPE_VP9_DEC : 0;

				/* Post-processor configuration */
				if (!use_vcmd)
					reg = ioread32((void __iomem *)(dev->hwregs[j] +
							HANTRODECPP_CFG_STAT * 4));
				else
					reg = *(regs_va + HANTRODECPP_CFG_STAT);

				tmp = (reg >> DWL_PP_E) & 0x01U;
				if (tmp)
					vdec_klog(LOGLVL_CONFIG, "subsys[%d] has PP\n",
						c);
				dev->core_cfg |= tmp ? 1 << DWL_CLIENT_TYPE_PP : 0;

				dev->core_cfg |= 1 << DWL_CLIENT_TYPE_ST_PP;
			}
		}
	}
}

static int IsValideCore(long core, unsigned long format)
{
	u32 core_mask = format & (0xffffffff >>
							CORE_MASK_CLIENTTYPE_BITMAP);

	if ((core_mask >> core) & 0x01)
		return 1;
	return 0;
}

static int GetDecCore(long core, hantrodec_t *dev, struct file *filp,
					  unsigned long format)
{
	int success = 0;
	unsigned long flags;
	struct SubsysMgr *subsys_mgr = (struct SubsysMgr *)dev->handler;

	if (!subsys_mgr) {
		vdec_klog(LOGLVL_ERROR, "subsys_mgr is NULL\n");
		return 0;
	}

	spin_lock_irqsave(&subsys_mgr->owner_lock, flags);
	if (IsValideCore(core, format) && !dev[core].dec_owner) {
		dev[core].dec_owner = filp;
		success = 1;
	}
	spin_unlock_irqrestore(&subsys_mgr->owner_lock, flags);

	return success;
}

static int GetDecCoreAny(struct SubsysMgr *subsys_mgr, long *core, struct file *filp,
						unsigned long format)
{
	hantrodec_t *dev;
	int success = 0;
	long c;

	*core = -1;
	for (c = 0; c < subsys_mgr->cores; c++) {
		dev = &subsys_mgr->hantrodec_data[c];
		/* a free core that has format */
		if (GetDecCore(c, dev, filp, format)) {
			success = 1;
			*core = c;
			break;
		}
	}

	return success;
}

/*---------------------------------------------------------
 * Xring override Interface function
 * Function name : hantrodec_ioctl
 * Description   : communication method to/from the user space
 * Return type   : long
 *----------------------------------------------------------
 */
static long hantrodec_ioctl(struct file *filp, unsigned int cmd,
			    unsigned long arg)
{
	int err = 0;
	long tmp;
	struct SubsysMgr *subsys_mgr;
	struct xring_vdec_dev *dec_dev;

	vdec_klog(LOGLVL_FLOW, "ioctl cmd 0x%08x [ %s ]\n", cmd, IoctlCmdStr(cmd));
	/*
	 * extract the type and number bitfields, and don't decode
	 * wrong cmds: return ENOTTY (inappropriate ioctl)
	 * before access_ok()
	 */
	if (_IOC_TYPE(cmd) != HANTRODEC_IOC_MAGIC &&
		_IOC_TYPE(cmd) != HANTRO_VCMD_IOC_MAGIC)
		return -ENOTTY;
	if ((_IOC_TYPE(cmd) == HANTRODEC_IOC_MAGIC &&
		_IOC_NR(cmd) > HANTRODEC_IOC_MAXNR) ||
		 (_IOC_TYPE(cmd) == HANTRO_VCMD_IOC_MAGIC &&
		 _IOC_NR(cmd) > HANTRO_VCMD_IOC_MAXNR))
		return -ENOTTY;

	/*
	 * the direction is a bitmask, and VERIFY_WRITE catches R/W
	 * transfers. `Type' is user-oriented, while
	 * access_ok is kernel-oriented, so the concept of "read" and
	 * "write" is reversed
	 */
	if (_IOC_DIR(cmd) & (_IOC_READ | _IOC_WRITE))
		err = !access_ok((void *)arg, _IOC_SIZE(cmd));
	if (err)
		return -EFAULT;

	if (use_vcmd) {
		dec_dev = container_of(filp->f_inode->i_cdev, struct xring_vdec_dev, cdev);
		subsys_mgr = (struct SubsysMgr *)dec_dev->priv_data;
	} else {
		subsys_mgr = (struct SubsysMgr *)filp->private_data;
	}

	if (!subsys_mgr) {
		vdec_klog(LOGLVL_ERROR, "subsys_mgr is NULL\n");
		return -EINVAL;
	}

	switch (cmd) {
	case HANTRODEC_IOC_CLI: {
		vdec_klog(LOGLVL_ERROR, "vcmd mode not use HANTRODEC_IOC_CLI.\n");
		return -EFAULT;
	}
	case HANTRODEC_IOC_STI: {
		vdec_klog(LOGLVL_ERROR, "vcmd mode not use HANTRODEC_IOC_STI.\n");
		return -EFAULT;
	}
	case HANTRODEC_IOCGHWOFFSET: {
		vdec_klog(LOGLVL_ERROR, "vcmd mode not use HANTRODEC_IOCGHWOFFSET.\n");
		return -EFAULT;
	}
	case HANTRODEC_IOCGHWIOSIZE: {
		vdec_klog(LOGLVL_ERROR, "vcmd mode not use HANTRODEC_IOCGHWIOSIZE.\n");
		return -EFAULT;
	}
	case HANTRODEC_IOC_MC_OFFSETS: {
		unsigned long multicorebase[HXDEC_MAX_CORES] = {0};
		int i;

		for (i = 0; i < subsys_mgr->cores; i++)
			multicorebase[i] = subsys_mgr->hantrodec_data[i].multicorebase;

		tmp = copy_to_user((unsigned long __user *)arg, multicorebase,
				sizeof(multicorebase));
		if (tmp) {
			vdec_klog(LOGLVL_ERROR, "copy_to_user failed, returned %li\n", tmp);
			return -EFAULT;
		}
		break;
	}
	case HANTRODEC_IOC_MC_CORES:
		__put_user(subsys_mgr->cores, (unsigned int __user *)arg);
		vdec_klog(LOGLVL_CONFIG, "subsys_mgr->cores=%d\n", subsys_mgr->cores);
		break;
	case HANTRODEC_IOCS_DEC_PUSH_REG: {
		vdec_klog(LOGLVL_ERROR, "vcmd mode not use HANTRODEC_IOCS_DEC_PUSH_REG.\n");
		return -EINVAL;
	}
	case HANTRODEC_IOCS_DEC_WRITE_REG: {
		vdec_klog(LOGLVL_ERROR, "vcmd mode not use HANTRODEC_IOCS_DEC_WRITE_REG.\n");
		return -EFAULT;
	}
	case HANTRODEC_IOCS_DEC_WRITE_APBFILTER_REG: {
		vdec_klog(LOGLVL_ERROR, "vcmd mode not use HANTRODEC_IOCS_DEC_WRITE_APBFILTER_REG.\n");
		return -EFAULT;
	}
	case HANTRODEC_IOCS_DEC_PULL_REG: {
		vdec_klog(LOGLVL_ERROR, "vcmd mode not use HANTRODEC_IOCS_DEC_PULL_REG.\n");
		return -EFAULT;
	}
	case HANTRODEC_IOCS_DEC_READ_REG: {
		vdec_klog(LOGLVL_ERROR, "vcmd mode not use HANTRODEC_IOCS_DEC_READ_REG.\n");
		return -EFAULT;
	}
	case HANTRODEC_IOCH_DEC_RESERVE: {
		vdec_klog(LOGLVL_ERROR, "vcmd mode not use HANTRODEC_IOCH_DEC_RESERVE.\n");
		return -EFAULT;
	}
	case HANTRODEC_IOCT_DEC_RELEASE: {
		vdec_klog(LOGLVL_ERROR, "vcmd mode not use HANTRODEC_IOCT_DEC_RELEASE.\n");
		return -EFAULT;
	}
	case HANTRODEC_IOCT_DEC_RELEASE_OWNERS: {
		vdec_klog(LOGLVL_ERROR, "vcmd mode not use HANTRODEC_IOCT_DEC_RELEASE_OWNERS.\n");
		return -EFAULT;
	}
	case HANTRODEC_IOCX_DEC_WAIT: {
		vdec_klog(LOGLVL_ERROR, "vcmd mode not use HANTRODEC_IOCX_DEC_WAIT.\n");
		return -EFAULT;
	}
	case HANTRODEC_IOCG_CORE_WAIT: {
		vdec_klog(LOGLVL_ERROR, "vcmd mode not use HANTRODEC_IOCG_CORE_WAIT.\n");
		return -EFAULT;
	}
	case HANTRODEC_IOX_ASIC_ID: {
		vdec_klog(LOGLVL_ERROR, "vcmd mode not use HANTRODEC_IOX_ASIC_ID.\n");
		return -EFAULT;
	}
	case HANTRODEC_IOCG_CORE_ID: {
		vdec_klog(LOGLVL_ERROR, "vcmd mode not use HANTRODEC_IOCG_CORE_ID.\n");
		return -EFAULT;
	}
	case HANTRODEC_IOX_ASIC_BUILD_ID: {
		vdec_klog(LOGLVL_ERROR, "vcmd mode not use HANTRODEC_IOX_ASIC_BUILD_ID.\n");
		return -EFAULT;
	}
	case HANTRODEC_DEBUG_STATUS: {
		vdec_klog(LOGLVL_ERROR, "vcmd mode not use HANTRODEC_DEBUG_STATUS.\n");
		return -EFAULT;
	}
	case HANTRODEC_IOX_SUBSYS: {
		struct subsys_desc subsys = { 0 };
		/* TODO(min): check all the subsys */
		if (use_vcmd) {
			subsys.subsys_vcmd_num = 1;
			subsys.subsys_num = subsys.subsys_vcmd_num;
		} else {
			subsys.subsys_num = subsys_mgr->cores;
			subsys.subsys_vcmd_num = 0;
		}
		tmp = copy_to_user((u32 __user *)arg, &subsys,
			     sizeof(struct subsys_desc));
		if (tmp) {
			vdec_klog(LOGLVL_ERROR, "copy_to_user failed, returned %li\n", tmp);
			return -EFAULT;
		}

		return 0;
	}
	case HANTRODEC_IOC_APBFILTER_CONFIG: {
		vdec_klog(LOGLVL_ERROR, "vcmd mode not use HANTRODEC_IOC_APBFILTER_CONFIG.\n");
		return -EFAULT;
	}
	case HANTRODEC_IOC_AXIFE_CONFIG: {
		vdec_klog(LOGLVL_ERROR, "vcmd mode not use HANTRODEC_IOC_AXIFE_CONFIG.\n");
		return -EFAULT;
	}
	default: {
		if (_IOC_TYPE(cmd) == HANTRO_VCMD_IOC_MAGIC)
			return hantrovcmd_ioctl(filp, cmd, arg);
		return -ENOTTY;
	}
	}

	return 0;
}

/*
 * Function name   : hantrodec_open
 * Description     : open method

 * Return type     : int
 */
static int hantrodec_open(struct inode *inode, struct file *filp)
{
	struct vcmd_priv_ctx *vcmd_priv_ctx = NULL;
	struct xring_vdec_dev *dec_dev = NULL;
	struct SubsysMgr *subsys_mgr = NULL;
	int ret = 0;

	vdec_klog(LOGLVL_FLOW, "dev opened\n");

	if (!use_vcmd) {
		vdec_klog(LOGLVL_ERROR, "in non-vcmd mode, please check.\n");
		return -EINVAL;
	}

	dec_dev = container_of(inode->i_cdev, struct xring_vdec_dev, cdev);
	if (!dec_dev) {
		vdec_klog(LOGLVL_ERROR, "invalid dec_dev:%p\n", dec_dev);
		return -EINVAL;
	}

	subsys_mgr = (struct SubsysMgr *)dec_dev->priv_data;
	if (!subsys_mgr) {
		vdec_klog(LOGLVL_ERROR, "subsys_mgr is NULL\n");
		return -EINVAL;
	}

	/* xring instance voting power on */
	if (dec_dev->pm_ops) {
		ret = dec_dev->pm_ops->pm_inst_get(dec_dev->pm);
		if (ret) {
			vdec_klog(LOGLVL_ERROR, "instance power get failed, ret %d!\n", ret);
			return ret;
		}
	}

	vcmd_priv_ctx = vmalloc(sizeof(struct vcmd_priv_ctx));
	if (!vcmd_priv_ctx) {
		vdec_klog(LOGLVL_ERROR, "Create vcmd private context failed!\n");
		return -EINVAL;
	}
	memset(vcmd_priv_ctx, 0, sizeof(struct vcmd_priv_ctx));

	filp->private_data = (void *)vcmd_priv_ctx;
	vcmd_priv_ctx->vcmd_mgr = (void *)subsys_mgr->vcmd_mgr;

	ret = hantrovcmd_open(inode, filp);
	if (ret)
		vdec_klog(LOGLVL_ERROR, "Fail to open hantrovcmd! ret %d\n", ret);

	return ret;
}

/*
 * Function name   : hantrodec_release
 * Description     : Release driver

 * Return type     : int
 */

static int hantrodec_release(struct inode *inode, struct file *filp)
{
	struct xring_vdec_dev *dec_dev;
	struct SubsysMgr *subsys_mgr = NULL;
	int ret = 0;

	vdec_klog(LOGLVL_FLOW, "closing ...\n");

	if (!use_vcmd) {
		vdec_klog(LOGLVL_ERROR, "in non-vcmd mode, please check.\n");
		return -EINVAL;
	}

	dec_dev = container_of(filp->f_inode->i_cdev, struct xring_vdec_dev, cdev);
	if (!dec_dev) {
		vdec_klog(LOGLVL_ERROR, "invalid dec_dev:%p\n", dec_dev);
		return -EINVAL;
	}
	subsys_mgr = (struct SubsysMgr *)dec_dev->priv_data;
	if (!subsys_mgr) {
		vdec_klog(LOGLVL_ERROR, "subsys_mgr is NULL\n");
		return -EINVAL;
	}

	ret = hantrovcmd_release(inode, filp);

	if (dec_dev->pm_ops) {
		if (dec_dev->pm->runtime.enable) {
			/*
			 * if daemon exit by signal abnormally, state of core maybe power_on,
			 * in this situation, we must power off vdec core to avoid leakage after
			 * release last one decoder instance.
			 */
			dec_dev->pm_ops->pm_runtime_put((vcmd_mgr_t *)(subsys_mgr->vcmd_mgr));
		}
		/* xring instance voting power off */
		dec_dev->pm_ops->pm_inst_put(dec_dev->pm);
	}
	vdec_klog(LOGLVL_FLOW, "closed\n");
	return ret;
}

/*
 * Xring self-developed interface
 * Function name   : xring_vdec_mmap
 * Description     : map dma virtual address
 * Return type     : int
 */
static int xring_vdec_mmap(struct file *filp, struct vm_area_struct *vma)
{
	int ret = 0;
	dma_addr_t vaddr_start;
	size_t size = vma->vm_end - vma->vm_start;
	unsigned long offset = vma->vm_pgoff << PAGE_SHIFT;
	struct xring_vdec_dev *dec_dev = NULL;
	struct SubsysMgr *subsys_mgr = NULL;

	dec_dev = container_of(filp->f_inode->i_cdev, struct xring_vdec_dev, cdev);
	if (!dec_dev) {
		vdec_klog(LOGLVL_ERROR, "invalid dec_dev:%p\n", dec_dev);
		return -EINVAL;
	}

	subsys_mgr = (struct SubsysMgr *)dec_dev->priv_data;
	if (!subsys_mgr) {
		vdec_klog(LOGLVL_ERROR, "subsys_mgr is NULL\n");
		return -EINVAL;
	}

	vdec_klog(LOGLVL_FLOW, "size = 0x%lx, offset = 0x%lX\n", size, offset);
	/* check if offset validity */
#ifdef CONFIG_XRING_VPU
	if (offset + size < offset ||
		offset + size < size ||
		offset + size > VCMDBUF_TOTAL_SIZE) {
#else
	if (offset + size > VCMDBUF_TOTAL_SIZE) {
#endif
		vdec_klog(LOGLVL_ERROR, "invalid offset or size parameters.\n");
		return -EINVAL;
	}

	vma->vm_page_prot = pgprot_writecombine(vma->vm_page_prot);
	ret = remap_pfn_range(vma, vma->vm_start,
		(((vcmd_mgr_t *)(subsys_mgr->vcmd_mgr))->mem_vcmd.mmap_pa >> PAGE_SHIFT) +
			vma->vm_pgoff, size, vma->vm_page_prot);
	if (ret != 0) {
		vdec_klog(LOGLVL_ERROR, "remap_pfn_range() failed.\n");
		return ret;
	}

	vdec_klog(LOGLVL_FLOW, "remap_pfn_range() success.\n");
	return ret;
}

/* VFS methods */
static const struct file_operations hantrodec_fops = {
	.owner = THIS_MODULE,
	.open = hantrodec_open,
#ifdef CONFIG_XRING_SUPPORT_SMMU
	.mmap = xring_vdec_mmap,
#endif
	.release = hantrodec_release,
	.unlocked_ioctl = hantrodec_ioctl,
	.fasync = NULL
};

/**
 * @brief init apbfilter ctx
 * @param u32 hwid: hardware build id
 */
static void apbfilter_ctx_init(hantrodec_t *dev, u32 core_id, u32 hwid)
{
	u32 j = core_id;

	if (!dev)
		return;

	if (dev->vpu_subsys.has_apbfilter[j]) {
		dev->apbfilter_cfg[j].has_apbfilter = 1;

		if (hwid == HW_BUILD_ID_1_F_5_8 && j == HW_VCD) {
			dev->apbfilter_cfg[j].nbr_mask_regs = VCD_NUM_MASK_REG;
			dev->apbfilter_cfg[j].num_mode = VCD_NUM_MODE;
			dev->apbfilter_cfg[j].mask_reg_offset = VCD_MASK_REG_OFFSET;
			dev->apbfilter_cfg[j].mask_bits_per_reg = VCD_MASK_BITS_PER_REG;
			dev->apbfilter_cfg[j].page_sel_addr =
			dev->apbfilter_cfg[j].mask_reg_offset +
			dev->apbfilter_cfg[j].nbr_mask_regs * 4;
		}
		if (hwid == HW_BUILD_ID_1_F_5_9 && j == HW_VCDJ) {
			dev->apbfilter_cfg[j].nbr_mask_regs = VCDJ_NUM_MASK_REG;
			dev->apbfilter_cfg[j].num_mode = VCDJ_NUM_MODE;
			dev->apbfilter_cfg[j].mask_reg_offset = VCDJ_MASK_REG_OFFSET;
			dev->apbfilter_cfg[j].mask_bits_per_reg = VCDJ_MASK_BITS_PER_REG;
			dev->apbfilter_cfg[j].page_sel_addr =
			dev->apbfilter_cfg[j].mask_reg_offset +
			dev->apbfilter_cfg[j].nbr_mask_regs * 4;
		}

		if ((hwid == HW_BUILD_ID_1_F_5_8 || hwid == HW_BUILD_ID_1_F_5_9) && j == HW_AXIFE) {
			dev->apbfilter_cfg[j].nbr_mask_regs = AXIFE_NUM_MASK_REG;
			dev->apbfilter_cfg[j].num_mode = AXIFE_NUM_MODE;
			dev->apbfilter_cfg[j].mask_reg_offset = AXIFE_MASK_REG_OFFSET;
			dev->apbfilter_cfg[j].mask_bits_per_reg = AXIFE_MASK_BITS_PER_REG;
			dev->apbfilter_cfg[j].page_sel_addr =
			dev->apbfilter_cfg[j].mask_reg_offset +
			dev->apbfilter_cfg[j].nbr_mask_regs * 4;
		}

			if (hwid != HW_BUILD_ID_1_F_5_8 && hwid != HW_BUILD_ID_1_F_5_9)
				vdec_klog(LOGLVL_FLOW, "furture APBFILTER can read those configure parameters from REG\n");

			dev->apbfilter_hwregs[j] =
				dev->hwregs[j] + dev->apbfilter_cfg[j].mask_reg_offset;
		} else {
			dev->apbfilter_cfg[j].has_apbfilter = 0;
		}
}

/**
 * @brief init axife ctx
 * @param u32 hwid: hardware build id
 */
static void axife_ctx_init(hantrodec_t *dev, u32 hwid)
{
	u32 axife_config;
	u32 *regs_va;
	struct SubsysMgr *subsys_mgr;

	if (!dev)
		return;

	subsys_mgr = (struct SubsysMgr *)dev->handler;
	if (!subsys_mgr) {
		vdec_klog(LOGLVL_ERROR, "subsys_mgr is NULL\n");
		return;
	}

	if (!use_vcmd) {
		axife_config = ioread32((void __iomem *)dev->hwregs[HW_AXIFE]);
	} else {
		regs_va = get_submodule_regs_va(subsys_mgr->vcmd_mgr, dev->core_id, SUB_MOD_AXIFE);
		axife_config = *(regs_va + 0);
	}

	dev->axife_cfg.axi_rd_chn_num = axife_config & 0x7F;
	dev->axife_cfg.axi_wr_chn_num = (axife_config >> 7) & 0x7F;
	dev->axife_cfg.axi_rd_burst_length = (axife_config >> 14) & 0x1F;
	dev->axife_cfg.axi_wr_burst_length = (axife_config >> 22) & 0x1F;
	dev->axife_cfg.fe_mode = 0; /*need to read from reg in furture*/
	if (hwid == HW_BUILD_ID_1_F_6_6)
		dev->axife_cfg.fe_mode = 1;

}

/**
 * @brief init auxiliary core ctx
 */
static void auxcore_ctx_init(struct SubsysMgr *subsys_mgr)
{
	hantrodec_t *dev;
	int i, j;
	u32 hwid = 0;
	u32 core_type = HW_VCD; /* vcd */
	u8 *hwregs;
	u32 *regs_va;

	for (i = 0; i < subsys_mgr->cores; i++) {
		dev = &subsys_mgr->hantrodec_data[i];
		for (j = 0; j < HW_CORE_MAX; j++) {
			hwregs = dev->hwregs[j];
			if (!hwregs && !use_vcmd)
				continue;

			if (!use_vcmd)
				hwid = ioread32((void __iomem *)(dev->hwregs[core_type] +
						HANTRODEC_HW_BUILD_ID_OFF));
			else {
				regs_va = get_submodule_regs_va(subsys_mgr->vcmd_mgr, i, SUB_MOD_MAIN);
				hwid = *(regs_va + HANTRODEC_HW_BUILD_ID_OFF / 4);
			}

			// init apbfilter config
			apbfilter_ctx_init(dev, j, hwid);
			// inti axife config
			if (j == HW_AXIFE)
				axife_ctx_init(dev, hwid);
		}
	}
}

/*
 * Function name   : hantrodec_init
 * Description     : Initialize the driver
 * Return type     : int
 */
static int __init hantrodec_init(void **handler, struct device *dev)
{
	int result = 0, i, j;
	int subsys_num;
	struct subsys_config subsys[MAX_SUBSYS_NUM];
	struct SubsysMgr *subsys_mgr = NULL;
	u32 core_type = HW_VCD; /* vcd */

	vdec_klog(LOGLVL_FLOW, "module init\n");

	subsys_mgr = vmalloc(sizeof(struct SubsysMgr));
	if (!subsys_mgr)
		return -1;
	memset(subsys_mgr, 0, sizeof(struct SubsysMgr));

#ifdef CONFIG_XRING_VPU
	result = ParseVpuDtsiInfo(subsys, &subsys_num, &subsys_mgr->vcmd, dev);
	if (result) {
		vdec_klog(LOGLVL_ERROR, "parse dec dts info fail!\n");
		return -EINVAL;
	}
	vdec_klog(LOGLVL_FLOW, "parse dec dts info success, vcmd = %d.", subsys_mgr->vcmd);
#else
	CheckSubsysCoreArray(subsys, &subsys_num, &subsys_mgr->vcmd);
#endif

	if (subsys_mgr->vcmd == 0)
		use_vcmd = 0;

	if (use_vcmd == 1) {
		/* has VCMD and use vcmd */
		vdec_klog(LOGLVL_CONFIG, "use vcmd mode!");
	} else {
		vdec_klog(LOGLVL_ERROR, "vdec not support vcmd!");
		return -EINVAL;
	}

	if (base_port != -1 && subsys_num != 1) {
		vdec_klog(LOGLVL_WARNING, "%s: single core legacy mode but checked %d subsystem\n",
			__func__, subsys_num);
		subsys_num = 1;
	}

	subsys_mgr->hantrodec_data = vmalloc(sizeof(hantrodec_t) * subsys_num);
	if (!subsys_mgr->hantrodec_data)
		goto err;
	memset(subsys_mgr->hantrodec_data, 0, sizeof(hantrodec_t) * subsys_num);

	vdec_klog(LOGLVL_FLOW, "dec/pp kernel module. base_port 0x%lx, subsys_num %d\n",
			base_port, subsys_num);

	/* If base_port is set when insmod,
	 * use that for single core legacy mode.
	 */
	if (base_port != -1) {
		memcpy(&subsys_mgr->hantrodec_data[0].vpu_subsys, &subsys[0],
			sizeof(struct subsys_config));
		subsys_mgr->hantrodec_data[0].multicorebase = base_port;
		subsys_mgr->hantrodec_data[0].vpu_subsys.base_addr = base_port;
		vdec_klog(LOGLVL_CONFIG, "Init single core at 0x%08lx IRQ=%i\n",
			subsys_mgr->hantrodec_data[0].multicorebase,
			subsys_mgr->hantrodec_data[0].irq);
	} else {
		for (i = 0; i < subsys_num; i++) {
			subsys[i].pa_trans_offset = subsys_mgr->pa_trans_offset;
			memcpy(&subsys_mgr->hantrodec_data[i].vpu_subsys, &subsys[i],
				sizeof(struct subsys_config));
			subsys_mgr->hantrodec_data[i].core_id = i;
			subsys_mgr->hantrodec_data[i].multicorebase =
				subsys_mgr->hantrodec_data[i].vpu_subsys.base_addr +
				subsys_mgr->hantrodec_data[i].vpu_subsys.submodule_offset[core_type];
			subsys_mgr->hantrodec_data[i].irq = subsys_mgr->hantrodec_data[i].vpu_subsys.irq;
			subsys_mgr->hantrodec_data[i].iosize =
				subsys_mgr->hantrodec_data[i].vpu_subsys.submodule_iosize[core_type];
			subsys_mgr->hantrodec_data[i].handler = (void *)subsys_mgr;
			vdec_klog(LOGLVL_CONFIG, "Init multi core[%d] at multicorebase 0x%08lx, iosize %d, IRQ=%i\n",
					i, subsys_mgr->hantrodec_data[i].multicorebase,
					subsys_mgr->hantrodec_data[i].iosize, subsys_mgr->hantrodec_data[i].irq);
		}
	}

	subsys_mgr->cores = subsys_num;

	result = ReserveIO(subsys_mgr);
	if (result < 0)
		goto err;

	for (i = 0; i < subsys_mgr->cores; i++) {
#ifdef SUPPORT_AXIFE
		AXIFEEnable(subsys_mgr->hantrodec_data[i].hwregs[HW_AXIFE]);
#endif
	}

	for (i = 0; i < subsys_mgr->cores; i++)
		memcpy(&subsys[i], &subsys_mgr->hantrodec_data[i].vpu_subsys,
				sizeof(struct subsys_config));

	subsys_mgr->vcmd_mgr = hantrovcmd_init(subsys, subsys_num, dev);
	if (!subsys_mgr->vcmd_mgr)
		goto err;

#ifndef CONFIG_XRING_VCMD_BUFFER_OPTIMIZE
	/* check for correct HW */
	if (!CheckHwId(subsys_mgr)) {
		result = -EBUSY;
		goto err;
	}

	/* read configuration for all cores */
	ReadCoreConfig(subsys_mgr);

	auxcore_ctx_init(subsys_mgr);
#endif

	subsys_mgr->dev = dev;
	*handler = (void *)subsys_mgr;
	vdec_klog(LOGLVL_FLOW, "hantrodec driver init sucessful!\n");
	return 0;
err:
	ReleaseIO(subsys_mgr);
	if (subsys_mgr->hantrodec_data)
		vfree(subsys_mgr->hantrodec_data);
	vdec_klog(LOGLVL_ERROR, "module not inserted\n");
	vfree(subsys_mgr);
	return result;
}

/*
 * Function name   : hantrodec_cleanup
 * Description     : clean up
 * Return type     : int
 */
static void __exit hantrodec_cleanup(void *handler)
{
	struct SubsysMgr *subsys_mgr = NULL;
	int i, n = 0;

	subsys_mgr = (struct SubsysMgr *)handler;
	if (!subsys_mgr) {
		vdec_klog(LOGLVL_ERROR, "subsys_mgr is NULL\n");
		return;
	}

	if (!use_vcmd) {
		vdec_klog(LOGLVL_ERROR, "in non-vcmd mode, please check.\n");
		return;
	}

	hantrovcmd_cleanup(subsys_mgr->vcmd_mgr);
	ReleaseIO(subsys_mgr);
	if (subsys_mgr->hantrodec_data)
		vfree(subsys_mgr->hantrodec_data);

	vfree(subsys_mgr);
	vdec_klog(LOGLVL_FLOW, "hantrodec: module removed\n");
}

/*
 * Function name   : CheckHwId
 * Return type     : int
 */
static int CheckHwId(struct SubsysMgr *subsys_mgr)
{
	hantrodec_t *dev;
	int hwid;
	int i, j;
	size_t num_hw = sizeof(DecHwId) / sizeof(*DecHwId);
	u32 *regs_va;

	int found = 0;

	for (i = 0; i < subsys_mgr->cores; i++) {
		dev = &subsys_mgr->hantrodec_data[i];
		for (j = 0; j < HW_CORE_MAX; j++) {
			if ((j == HW_VCD || j == HW_VCDJ) && dev->hwregs[j]) {
				if (!use_vcmd) {
					hwid = ioread32((void __iomem *)dev->hwregs[j]);
				} else {
					regs_va = get_submodule_regs_va(subsys_mgr->vcmd_mgr,
						i, SUB_MOD_MAIN);
					hwid = *regs_va;
				}
				vdec_klog(LOGLVL_FLOW, "core %d:%d HW ID=0x%08x [ %s ]\n",
					i, j, hwid, CoreTypeStr(j));
				/* product version only */
				hwid = (hwid >> 16) & 0xFFFF;
				while (num_hw--) {
					if (hwid == DecHwId[num_hw]) {
						vdec_klog(LOGLVL_FLOW, "Supported HW found at 0x%16lx\n",
							dev->vpu_subsys.base_addr +
							dev->vpu_subsys.submodule_offset[j]);
						found++;
						dev->hw_id[j] = hwid;
						break;
					}
				}

				if (!found) {
					vdec_klog(LOGLVL_ERROR, "Unknown HW found at 0x%16lx\n",
						dev->multicorebase);
					return 0;
				}

				found = 0;
				num_hw = sizeof(DecHwId) / sizeof(*DecHwId);
			}
		}
	}

	return 1;
}

/*
 * Function name   : ReserveIO
 * Description     : IO reserve
 * Return type     : int
 */
static int ReserveIO(struct SubsysMgr *subsys_mgr)
{
	int i, j;
	u8 *vcmd_hwregs;
	struct subsys_config *subsys;


	for (i = 0; i < subsys_mgr->cores; i++) {
		subsys = &subsys_mgr->hantrodec_data[i].vpu_subsys;
		if (!subsys->base_addr)
			continue;

		for (j = 0; j < HW_CORE_MAX; j++) {
			if (subsys->submodule_iosize[j]) {
				vdec_klog(LOGLVL_FLOW, "subsys %d: core %d [ %s ]\n", i, j, CoreTypeStr(j));
				vdec_klog(LOGLVL_FLOW, "base=0x%08llx, iosize=%d\n",
					(unsigned long long)subsys->base_addr +
					subsys->submodule_offset[j],
					subsys->submodule_iosize[j]);

				if (j == HW_VCMD || j == HW_ARB)
					continue;

				if (!request_mem_region(subsys->base_addr +
					subsys->submodule_offset[j],
					subsys->submodule_iosize[j], "hantrodec0")) {
					vdec_klog(LOGLVL_ERROR, "failed to reserve HW %d regs\n",
						j);
					return -EBUSY;
				}
				subsys->submodule_hwregs[j] =
				subsys_mgr->hantrodec_data[i].hwregs[j] =
					(u8 *)ioremap(subsys->base_addr +
						subsys->submodule_offset[j],
						subsys->submodule_iosize[j]);

				if (!subsys_mgr->hantrodec_data[i].hwregs[j]) {
					vdec_klog(LOGLVL_ERROR, "failed to ioremap HW %d regs\n",
						j);
					release_mem_region(subsys->base_addr +
						subsys->submodule_offset[j],
						subsys->submodule_iosize[j]);

					return -EBUSY;
				}
			} else {
				subsys_mgr->hantrodec_data[i].hwregs[j] = NULL;
			}
		}
		/* non-vcmd need map vcmd io reource for reset interrupt gate */
		if ((subsys_mgr->vcmd && !use_vcmd) &&
			!subsys_mgr->hantrodec_data[i].hwregs[HW_VCMD]) {
			u32 vcmd_offset = 0;
			u32 vcmd_iosize = 30 * 4;

			if (!request_mem_region(subsys->base_addr + vcmd_offset,
									vcmd_iosize, "vcmd_driver")) {
				vdec_klog(LOGLVL_ERROR, "failed to reserve VCMD regs\n");
				return -EBUSY;
			}

			vcmd_hwregs = (u8 __force *)ioremap(subsys->base_addr +
							vcmd_offset, vcmd_iosize);
			if (!vcmd_hwregs) {
				release_mem_region(subsys->base_addr + vcmd_offset, vcmd_iosize);

				return -EBUSY;
			}

			subsys_mgr->hantrodec_data[i].hwregs[HW_VCMD] = vcmd_hwregs;
		}
	}
	return 0;
}

/*
 * Function name   : releaseIO
 * Description     : release
 * Return type     : void
 */

static void ReleaseIO(struct SubsysMgr *subsys_mgr)
{
	int i, j;
	struct subsys_config *vpu_subsys;

	for (i = 0; i < subsys_mgr->cores; i++) {
		vpu_subsys = &subsys_mgr->hantrodec_data[i].vpu_subsys;
		for (j = 0; j < HW_CORE_MAX; j++) {
			if (subsys_mgr->hantrodec_data[i].hwregs[j]) {
				iounmap((void __iomem *)
				subsys_mgr->hantrodec_data[i].hwregs[j]);
				release_mem_region(vpu_subsys->base_addr +
				  vpu_subsys->submodule_offset[j],
				  vpu_subsys->submodule_iosize[j]);
				subsys_mgr->hantrodec_data[i].hwregs[j] = NULL;
			}
		}
	}
}

/*
 * Xring self-developed interface
 * Function name   : xring_hook_subsys_reset
 * Description     : vdec subsystem hardware reset
 * Return type     : void
 */
void xring_hook_subsys_reset(struct xring_vdec_dev *dec_dev, u32 modid, u8 report_mdr)
{
	int ret;

	vcmd_klog(LOGLVL_WARNING, "[dec] subsys reset: wdt_trigger_count %d, report_mdr %d!\n",
		dec_dev->wdt_trigger_count, report_mdr);


#ifdef CONFIG_XRING_PM_RESET_AXIFE
#ifdef CONFIG_XRING_DEC_MDR_ENABLE
	/*
	 * xring_o3 chip cannot automatically reset after an Axife flush;
	 * a power cycle is required to trigger a VPU subsystem reset.
	 */
	if (report_mdr)
		mdr_system_error(modid, 0, 0);
#endif /* CONFIG_XRING_DEC_MDR_ENABLE */

	if (dec_dev->pm_ops && dec_dev->pm_ops->pm_hw_reset) {
		ret = dec_dev->pm_ops->pm_hw_reset(dec_dev->dev);
		if (ret) {
			vcmd_klog(LOGLVL_ERROR, "Fail to reset vdec, ret %d!\n", ret);
			return;
		}
	}
#else
	if (!report_mdr)
		return;

#ifdef CONFIG_XRING_DEC_MDR_ENABLE
	mdr_system_error(modid, 0, 0);
#endif

	if (dec_dev->pm_ops && dec_dev->pm_ops->pm_hw_reset) {
		ret = dec_dev->pm_ops->pm_hw_reset(dec_dev->dev);
		if (ret) {
			vcmd_klog(LOGLVL_ERROR, "Fail to reset vdec, ret %d!\n", ret);
			return;
		}
	}
#endif
}

/**
 * @brief set dec device ops
 */
struct dec_dev_ops xring_hantrodec_ops = {
	.fops = &hantrodec_fops,
	.init = hantrodec_init,
	.cleanup = hantrodec_cleanup,
};
