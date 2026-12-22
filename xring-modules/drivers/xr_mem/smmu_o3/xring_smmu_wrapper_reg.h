/* SPDX-License-Identifier: GPL-2.0 */

#ifndef __XRING_SMMU_WRAPPER_REG_H__
#define __XRING_SMMU_WRAPPER_REG_H__

#include <linux/mutex.h>
#include <linux/kconfig.h>

#define SMMU_QCH_MAX_RETRIES	5
#define SMMU_QCH_RETRY_DELAY_US	100

struct smmu_qch_reg {
	void __iomem	*ctrl_addr;
	u32		ctrl_val;
	u32		revert_val;
	void __iomem	*state_addr;
	u32		state_mask;
	u32		state_flag;
};

/*
 * TCU register
 */
#define DPU_IRPT_BASE				0xD000C000
#define DPU_IRPT_REG_SIZE			0x1000
#define DPU_SMMU_IRPT_OFFSET			0x300

#define ARM_SMMU_TCU_QCH_CG_CTRL		0x00
#define SC_SMMU_TCU_QCH_CG_CTRL_EN		(1 << 17)
#define SC_SMMU_TCU_QREQN_CG_SET		0x10100
#define SC_SMMU_TCU_QACTIVE_CG_THRESH(n)	((n) << 0)
#define SC_SMMU_TCU_QACTIVE_CG_THRESH_MASK	(0xFFFF << 0)

#define ARM_SMMU_TCU_QCH_CG_STATE		0x04
#define SC_SMMU_TCU_QREQN_CG_ST		(1 << 8)
#define SC_SMMU_TCU_QACCEPTN_CG_ST		(1 << 7)
#define SC_SMMU_TCU_QDENY_CG_ST		(1 << 6)
#define SC_SMMU_TCU_QACTIVE_CG_ST		(1 << 5)
#define SC_SMMU_TCU_QCTRL_CLKEN_ST		(1 << 4)
#define SC_SMMU_TCU_QCH_CG_STATE(n)		((n) << 2)
#define SC_SMMU_TCU_QCH_CG_STATE_MASK		(0x3 << 2)
#define SC_SMMU_TCU_QCH_CG_STATE_NXT(n)		((n) << 0)
#define SC_SMMU_TCU_QCH_CG_STATE_NXT_MASK	(0x3 << 0)

#define ARM_SMMU_TCU_QCH_PD_CTRL		0x08
#define SC_SMMU_TCU_QREQN_PD		(1 << 0)

#define ARM_SMMU_TCU_QCH_PD_STATE		0x0C
#define SC_SMMU_TCU_QACCEPTN_PD		(1 << 2)
#define SC_SMMU_TCU_QDENY_PD		(1 << 1)
#define SC_SMMU_TCU_QACATIVE_PD		(1 << 0)

#define ARM_SMMU_TCU_PMU_SNAP_REQ		0x10

#define ARM_SMMU_TCU_PMU_SNAP_ACK		0x14

#define ARM_SMMU_TCU_PARTID		0x18

/* only peri smmu */
#define ARM_SMMU_TCU_ARQOS		0x1C

#define ARM_SMMU_TCU_IRPT_PMU				0x20
#define ARM_SMMU_TCU_IRPT_PMU_INT_MASK		0x28
#define ARM_SMMU_TCU_IRPT_PMU_INT_MASK_ENABLE		0x0

#define ARM_SMMU_TCU_IRPT_RAS				0x30
#define ARM_SMMU_TCU_IRPT_RAS_INT_MASK		0x38
#define ARM_SMMU_TCU_IRPT_RAS_INT_MASK_ENABLE		0x0

#define ARM_SMMU_TCU_IRPT_GLOBAL			0x40
#define ARM_SMMU_TCU_IRPT_GLOBAL_INT_MASK		0x48
#define ARM_SMMU_TCU_IRPT_GLOBAL_INT_MASK_ENABLE	0x0

#define ARM_SMMU_TCU_IRPT_CMD_SYNC			0x50
#define ARM_SMMU_TCU_IRPT_CMD_SYNC_INT_MASK		0x58
#define ARM_SMMU_TCU_IRPT_CMD_SYNC_INT_MASK_ENABLE	0x0

#define ARM_SMMU_TCU_IRPT_EVENT				0x60
#define ARM_SMMU_TCU_IRPT_EVENT_INT_MASK		0x68
#define ARM_SMMU_TCU_IRPT_EVENT_INT_MASK_ENABLE		0x0

#define ARM_SMMU_TCU_IRPT_STATUS_OFFSET			0xc

/*
 * TBU register
 */
#define ARM_SMMU_TBU_TIEOFF_CFG		0x00

#define ARM_SMMU_TBU_QCH_CG_CTRL		0x04
#define SC_SMMU_TBU_QCH_CG_CTRL_EN		(1 << 17)
#define SC_SMMU_TBU_QREQN_CG_SET		0x10100
#define SC_SMMU_TBU_QACTIVE_CG_THRESH(n)	((n) << 0)
#define SC_SMMU_TBU_QACTIVE_CG_THRESH_MASK	(0xFFFF << 0)

#define ARM_SMMU_TBU_QCH_CG_STATE		0x8
#define SC_SMMU_TBU_QREQN_CG_ST		(1 << 8)
#define SC_SMMU_TBU_QACCEPTN_CG_ST		(1 << 7)
#define SC_SMMU_TBU_QDENY_CG_ST		(1 << 6)
#define SC_SMMU_TBU_QACTIVE_CG_ST		(1 << 5)
#define SC_SMMU_TBU_QCTRL_CLKEN_ST		(1 << 4)
#define SC_SMMU_TBU_QCH_CG_STATE(n)		((n) << 2)
#define SC_SMMU_TBU_QCH_CG_STATE_MASK		(0x3 << 2)
#define SC_SMMU_TBU_QCH_CG_STATE_NXT(n)		((n) << 0)
#define SC_SMMU_TBU_QCH_CG_STATE_NXT_MASK	(0x3 << 0)

#define ARM_SMMU_TBU_QCH_PD_CTRL		0xC
#define SC_SMMU_TBU_QREQN_PD		(1 << 0)

#define ARM_SMMU_TBU_QCH_PD_STATE		0x10
#define SC_SMMU_TBU_QACCEPTN_PD		(1 << 2)
#define SC_SMMU_TBU_QDENY_PD		(1 << 1)
#define SC_SMMU_TBU_QACATIVE_PD		(1 << 0)

#define ARM_SMMU_TBU_PMU_SNAP_REQ		0x14
#define ARM_SMMU_TBU_PMU_SNAP_ACK		0x18

/* TBU BYPASS */
#define ARM_SMMU_TBU_BYPASS		0x0
#define ARM_SMMU_TBU_PUSH_BYPASS		0x4

/* TBU ADB400 */
#define ARM_SMMU_TBU_ABD400_BAS_PD_CTRL		0x0
#define SC_SMMU_TBU_ADB400_PD_CTRL		(1 << 0)
#define ARM_SMMU_TBU_ABD400_BAS_PD_STATE	0x4
#define SC_SMMU_TBU_ADB400_PD_STATE_RWRDENYS	(1 << 2)
#define SC_SMMU_TBU_ADB400_PD_STATE_PWRACCEPT	(1 << 3)

#define ARM_SMMU_TBU_ABD400_BAS_CG_CTRL		0x8
#define SC_SMMU_TBU_ADB400_CG_CTRL_CLKQS_BYPASS		(1 << 3)
#define SC_SMMU_TBU_ADB400_CG_CTRL_CLKQM_BYPASS		(1 << 2)
#define SC_SMMU_TBU_ADB400_CG_CTRL_CLKQREQNS_SOFT	(1 << 1)
#define SC_SMMU_TBU_ADB400_CG_CTRL_CLKQREQNM_SOFT	(1 << 0)

#define ARM_SMMU_TBU_ABD400_BAS_CG_STATE	0xC
#define SC_SMMU_TBU_ADB400_CG_STATE_CLKQACCEPTN_SLV	(1 << 2)
#define SC_SMMU_TBU_ADB400_CG_STATE_CLKQACCEPTN_MST	(1 << 5)
#define ARM_SMMU_TBU_ABD400_QSM_DELAY_SET	0x10

/*
 * NS SID SSID register
 */
//ISP
#define ARM_SMMU_SC_ISP_NS_SID0		0x00
#define ARM_SMMU_SC_ISP_NS_SSID0		0x04
#define ARM_SMMU_SC_ISP_NS_SSIDV0		0x08

#define ARM_SMMU_SC_ISP_NS_SID1		0x0C
#define ARM_SMMU_SC_ISP_NS_SSID1		0x10
#define ARM_SMMU_SC_ISP_NS_SSIDV1		0x14

#define ARM_SMMU_SC_ISP_NS_SID2		0x18
#define ARM_SMMU_SC_ISP_NS_SSID2		0x1C
#define ARM_SMMU_SC_ISP_NS_SSIDV2		0x20

//VENC
#define ARM_SMMU_SC_VENC_NS_SID0		0x80
#define ARM_SMMU_SC_VENC_NS_SSID0		0x84
#define ARM_SMMU_SC_VENC_NS_SSIDV0		0x88

#define ARM_SMMU_SC_VENC_NS_SID1		0x8C
#define ARM_SMMU_SC_VENC_NS_SSID1		0x90
#define ARM_SMMU_SC_VENC_NS_SSIDV1		0x94

#define ARM_SMMU_SC_VENC_NS_SID2		0x98
#define ARM_SMMU_SC_VENC_NS_SSID2		0x9C
#define ARM_SMMU_SC_VENC_NS_SSIDV2		0xA0

//VDEC
#define ARM_SMMU_SC_VDEC_NS_SID0		0x00
#define ARM_SMMU_SC_VDEC_NS_SSID0		0x04
#define ARM_SMMU_SC_VDEC_NS_SSIDV0		0x08

#define ARM_SMMU_SC_VDEC_NS_SID1		0x0C
#define ARM_SMMU_SC_VDEC_NS_SSID1		0x10
#define ARM_SMMU_SC_VDEC_NS_SSIDV1		0x14

//PCIE
#define ARM_SMMU_SC_PCIE_NS_SID0		0x58
#define ARM_SMMU_SC_PCIE_NS_SID1		0x5C


struct xring_smmu_tcu {
	char name[32];
	u64 start;
	u64 len;
	void __iomem *base;
	int ras_irq;
};

struct xring_smmu_tbu {
	char name[32];
	u64 start;
	u64 len;
	void __iomem *base;
	int ras_irq;
	bool use;
	bool adb400_flag;
	atomic_t tbu_link_cnt;
};

struct xring_smmu_tbu_bypass {
	char name[32];
	atomic_t tbu_bypass_enable_cnt;
	atomic_t tbu_bypass_push_enable_cnt;
	u64 start;
	u64 len;
	void __iomem *base;
	bool use;
};

struct xring_smmu_tbu_adb400 {
	char name[32];
	u64 start;
	u64 len;
	void __iomem *base;
	bool use;
};

struct xring_smmu_peri_crg {
	char name[32];
	u64 start;
	u64 len;
	void __iomem *base;
	bool use;
};

#define XRING_SMMU_TBU_MAX_NUMBER 10
struct xring_smmu_wrapper {
	char name[32];
	u64 tbu_linkup_num;
	struct mutex mutex;
	struct xring_smmu_tcu tcu;
	struct xring_smmu_tbu tbu[XRING_SMMU_TBU_MAX_NUMBER];
	struct xring_smmu_tbu_bypass tbu_bypass[XRING_SMMU_TBU_MAX_NUMBER];
	struct xring_smmu_tbu_adb400 tbu_adb400[XRING_SMMU_TBU_MAX_NUMBER];
	struct xring_smmu_peri_crg peri_crg;
	struct list_head list;
	struct arm_smmu_device *smmu;
	bool enable_dmabuf_ref;
};

// peri_crg mainbus_autogt: only for GPU software constraints
#define PERI_CRG_MAINBUS_AUTOGT_OFFSET			0x614
#define PERI_CRG_MAINBUS_AUTOGT_SMMU_BIT		BIT_MASK(10)
#define PERI_CRG_MAINBUS_AUTOGT_SMMU_MASK		BIT_MASK(26)

#define PERI_CRG_MAINBUS_CLK_OFFSET			0x302c
#define PERI_CRG_MAINBUS_CLK_BIT			BIT_MASK(0)
#define PERI_CRG_MAINBUS_CLK_ENABLE			0x1
#endif
