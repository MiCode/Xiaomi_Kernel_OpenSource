// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#define pr_fmt(fmt)	"[xr_dfx][noc]:%s %d: " fmt, __func__, __LINE__

#include <linux/device.h>
#include <linux/of.h>
#include <linux/arm-smccc.h>

/* platform include */
#include "dt-bindings/xring/common/smc_id/bl31_smc_id.h"

/* public include */

/* internel include */
#include "noc.h"
#include "noc_plat.h"

#define XRSE_BUS_IDX		0
#define CPU_BUS_IDX		16
#define INTR_MASK_SIZE		0x8
#define INTR_MASK_L_OFFSET	0x0
#define INTR_MASK_H_OFFSET	0x4
#define INTR_MASK_L		0xFFFFFFFF
#define INTR_MASK_H		0x007F007F
#define SRCATTR_MASK		0x1F00000
#define SRCATTR_SHIFT		20

enum mid_list {
	NA = 0,
	LPIS_MCU,
	SENSOR_M85,
	DSP_CORE0,
	LPIS_DMA,
	LPIS_SPI0_DMA,
	LPIS_SPI1_DMA,
	MINI_ISP,
	MIPI_WDMA,
	PCIE0,
	UFS_CTRL,
	USB,
	DP_ESM,
	N900_CORE1,
	AXI_BIST_BIST,
	GIC700,
	XCTRL_CPU_MCU,
	SDIO,
	PERI_TCU,
	XRSE_E100,
	XRSE_DMA,
	XRSE_SCE,
	SCE_SEC_CFG,
	SCE_SEC,
	DMA0,
	USB1,
	PCIE4,
	DCC,
	XCTRL_DDR,
	XRCP,
	DEBUG_SUBSYS,
	SPI1_DMA,
	XCTRL_CPU_DEOC,
	UHA,
	UFS_ESI,
	KM,
	PCIE1 = 41,
	N900_CORE0 = 45,
	AXI_BIST_PERF,
	SEC_COMM = 55,
	DMA1,
	PCIE2 = 73,
	CPU_PP = 77,
	CPU_L,
	CPU_CME,
	CPU_M,
	CPU_B,
	CPU_WB,
	DSP_CORE1 = 99,
	PCIE3 = 105,
	SATELITE_DMA = 109,
	PERF_CTRL,
	SEC_COMM_CFG = 118,
	SENSOR_DMA = 130,
	ADSP_NNE,
	XGMAC = 137,
	VDSP_ID,
	VDSP_IDMA,
	NPU_CP,
	NPU_PID0,
	NPU_PID1,
	NPU_PID2,
	NPU_PID3,
	NPU_PID4,
	NPU_PID5,
	NPU_PID6,
	NPU_PID7,
	NPU_MCU_CFG,
	NPU_MCU_DATA,
	NPU_TCU,
	NPU_SBI_SYNC,
	NPU_BELL_TCU,
	ADSP_DMA = 163,
	HS2_TCU = 169,
	DRM_NPU_PID0 = 173,
	DRM_NPU_PID1,
	DRM_NPU_PID2,
	DRM_NPU_PID3,
	DRM_NPU_PID4,
	DRM_NPU_PID5,
	DRM_NPU_PID6,
	DRM_NPU_PID7,
	ISP_MCU = 185,
	ISP_DMA,
	M2_TCU,
	M2_BIST,
	DPU_BIST = 192,
	LAYER_RDMA0,
	LAYER_RDMA1,
	LAYER_RDMA2,
	LAYER_RDMA3,
	LAYER_RDMA4,
	LAYER_RDMA5,
	LAYER_RDMA6,
	LAYER_RDMA7,
	LAYER_RDMA8,
	LAYER_RDMA9,
	WB_WDMA0,
	WB_WDMA1,
	DSC_RDMA0,
	DSC_WDMA,
	CMDLIST,
	DPU_MMU_TLB,
	DPU_SMMU_TCU,
	DEBURNIN,
	DEBURNOUT,
	VEU_RDMA,
	VEU_WDMA,
	VEU_MMU_TLB,
	CMDLIST_RDMA,
	VDEC_VPU,
	M1_BIST,
	M1_TCU,
	VENC_VPU,
	KRAKE,
	GPU_TCU,
	DEMURA_RDMA,
	DRM_LAYER_RDMA0 = 225,
	DRM_LAYER_RDMA1,
	DRM_LAYER_RDMA2,
	DRM_LAYER_RDMA3,
	DRM_LAYER_RDMA4,
	DRM_LAYER_RDMA5,
	DRM_LAYER_RDMA6,
	DRM_LAYER_RDMA7,
	DRM_LAYER_RDMA8,
	DRM_LAYER_RDMA9,
	DRM_WB_WDMA0,
	DRM_WB_WDMA1,
	DRM_DEBURNIN = 242,
	DRM_DEBURNOUT,
	DRM_VEU_RDMA,
	DRM_VEU_WDMA,
	DRM_VDEC_VPU = 248,
	DRM_VENC_VPU = 251,
	DRM_KRAKE,
	MID_NUMMAX
};

static struct noc_mid_corid_info g_noc_mid_corid_map[] = {
	{ CPU_PP, MDR_AP },
	{ CPU_L, MDR_AP },
	{ CPU_CME, MDR_AP },
	{ CPU_M, MDR_AP },
	{ CPU_B, MDR_AP },
	{ CPU_WB, MDR_AP },
	{ DSP_CORE0, MDR_AUDIO },
	{ DSP_CORE1, MDR_AUDIO },
	{ ADSP_NNE, MDR_AUDIO },
	{ ADSP_DMA, MDR_AUDIO },
	{ LPIS_MCU, MDR_LPM3 },
	{ SENSOR_DMA, MDR_SHUB },
	{ ISP_MCU, MDR_ISP },
	{ ISP_DMA, MDR_ISP },
	{ NPU_CP, MDR_NPU },
	{ NPU_PID0, MDR_NPU },
	{ NPU_PID1, MDR_NPU },
	{ NPU_PID2, MDR_NPU },
	{ NPU_PID3, MDR_NPU },
	{ NPU_PID4, MDR_NPU },
	{ NPU_PID5, MDR_NPU },
	{ NPU_PID6, MDR_NPU },
	{ NPU_PID7, MDR_NPU },
	{ DRM_NPU_PID0, MDR_NPU },
	{ DRM_NPU_PID1, MDR_NPU },
	{ DRM_NPU_PID2, MDR_NPU },
	{ DRM_NPU_PID3, MDR_NPU },
	{ DRM_NPU_PID4, MDR_NPU },
	{ DRM_NPU_PID5, MDR_NPU },
	{ DRM_NPU_PID6, MDR_NPU },
	{ DRM_NPU_PID7, MDR_NPU },
	{ KRAKE, MDR_GPU },
	{ GPU_TCU, MDR_GPU },
	{ DRM_KRAKE, MDR_GPU },
	{ VDSP_ID, MDR_VDSP },
	{ VDSP_IDMA, MDR_VDSP },
	{ XRSE_E100, MDR_XRSE },
	{ XRSE_DMA, MDR_XRSE },
	{ XRSE_SCE, MDR_XRSE },
	{ KM, MDR_XRSE },
	{ DPU_BIST, MDR_DPU },
	{ LAYER_RDMA0, MDR_DPU },
	{ LAYER_RDMA1, MDR_DPU },
	{ LAYER_RDMA2, MDR_DPU },
	{ LAYER_RDMA3, MDR_DPU },
	{ LAYER_RDMA4, MDR_DPU },
	{ LAYER_RDMA5, MDR_DPU },
	{ LAYER_RDMA6, MDR_DPU },
	{ LAYER_RDMA7, MDR_DPU },
	{ LAYER_RDMA8, MDR_DPU },
	{ LAYER_RDMA9, MDR_DPU },
	{ WB_WDMA0, MDR_DPU },
	{ WB_WDMA1, MDR_DPU },
	{ DSC_RDMA0, MDR_DPU },
	{ DSC_WDMA, MDR_DPU },
	{ CMDLIST, MDR_DPU },
	{ DPU_MMU_TLB, MDR_DPU },
	{ DPU_SMMU_TCU, MDR_DPU },
	{ DEBURNIN, MDR_DPU },
	{ DEBURNOUT, MDR_DPU },
	{ DRM_LAYER_RDMA0, MDR_DPU },
	{ DRM_LAYER_RDMA1, MDR_DPU },
	{ DRM_LAYER_RDMA2, MDR_DPU },
	{ DRM_LAYER_RDMA3, MDR_DPU },
	{ DRM_LAYER_RDMA4, MDR_DPU },
	{ DRM_LAYER_RDMA5, MDR_DPU },
	{ DRM_LAYER_RDMA6, MDR_DPU },
	{ DRM_LAYER_RDMA7, MDR_DPU },
	{ DRM_LAYER_RDMA8, MDR_DPU },
	{ DRM_LAYER_RDMA9, MDR_DPU },
	{ DRM_WB_WDMA0, MDR_DPU },
	{ DRM_WB_WDMA1, MDR_DPU },
	{ DRM_DEBURNIN, MDR_DPU },
	{ DRM_DEBURNOUT, MDR_DPU },
	{ VDEC_VPU, MDR_VDEC },
	{ DRM_VDEC_VPU, MDR_VDEC },
	{ VENC_VPU, MDR_VENC },
	{ DRM_VENC_VPU, MDR_VENC },
};

#if IS_ENABLED(CONFIG_XRING_NOC_EXCEPTION_COMMON)
static u32 exception_whitelist[] = {
	VDEC_VPU,
	DRM_VDEC_VPU,
	VENC_VPU,
	DRM_VENC_VPU,
};

bool is_bypass_exception(u32 mid)
{
	for (int i = 0; i < ARRAY_SIZE(exception_whitelist); i++) {
		if (mid == exception_whitelist[i])
			return true;
	}

	return false;
}
#endif

u64 get_exception_coreid(u32 mid)
{
	u64 ret = 0;
	int i;

	for (i = 0; i < ARRAY_SIZE(g_noc_mid_corid_map); i++) {
		if (g_noc_mid_corid_map[i].mid == mid) {
			ret = g_noc_mid_corid_map[i].coreid;
			break;
		}
	}
	pr_info("get coreid[0x%llx]\n", ret);

	return ret;
}

static int noc_dt_parse_o3(struct noc_dev *noc_dev)
{
	struct device_node *np = NULL;
	int ret = 0;

	if (!noc_dev || !noc_dev->dev) {
		pr_err("invalid noc device\n");
		return -ENODEV;
	}

	np = noc_dev->dev->of_node;
	if (!np) {
		pr_err("invalid device node\n");
		return -EINVAL;
	}

	ret = of_property_read_u32(np, "intr-mask-reg", &noc_dev->intr_mask_reg);
	if (ret) {
		dev_err(noc_dev->dev, "Failed to get intr-mask-reg.\n");
		return ret;
	}

	return 0;
}

static bool is_bus_idle_o3(struct noc_dev *noc_dev, u32 bus_num)
{
	u32 bus_idle;

	if (!noc_dev) {
		pr_err("invalid noc device\n");
		return false;
	}

	if (!noc_dev->idle_regs[bus_num]) {
		pr_err("invalid bus idle regs\n");
		return false;
	}

	bus_idle = readl(noc_dev->idle_regs[bus_num]) & noc_dev->bus_idle_mask[bus_num];
	if (bus_idle != BUS_NOIDLE)
		return true;

	return false;
}

static u32 parse_mid_o3(struct noc_dev *noc_dev, u32 bus_num, u32 errlog5)
{
	return (errlog5 & MID_MASK);
}


static int read_xrse_noc_reg(u32 offset, u32 *value)
{
	struct arm_smccc_res res = { 0 };

	arm_smccc_smc(FID_BL31_MNTN_XRSE_NOC_REG_GET, offset, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != SMC_OK) {
		pr_err("read secure reg failed\n");
		return -EFAULT;
	}

	*value = (u32)res.a1;

	return 0;
}

static int clr_xrse_noc_err(void)
{
	struct arm_smccc_res res = { 0 };

	arm_smccc_smc(FID_BL31_MNTN_XRSE_NOC_ERRCLR, 0, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != SMC_OK) {
		pr_err("read secure reg failed\n");
		return -EFAULT;
	}

	return 0;
}

static void get_errlog_regs_o3(struct noc_dev *noc_dev, struct noc_errlog *errlog, u32 bus_num)
{
	if (bus_num == XRSE_BUS_IDX) {
		read_xrse_noc_reg(SERVICE_ERR_0_ERRVLD, &errlog->errvld);
		read_xrse_noc_reg(SERVICE_ERR_0_ERRLOG0, &errlog->errlog0);
		read_xrse_noc_reg(SERVICE_ERR_0_ERRLOG1, &errlog->errlog1);
		read_xrse_noc_reg(SERVICE_ERR_0_ERRLOG3, &errlog->errlog3);
		read_xrse_noc_reg(SERVICE_ERR_0_ERRLOG4, &errlog->errlog4);
		read_xrse_noc_reg(SERVICE_ERR_0_ERRLOG5, &errlog->errlog5);
		read_xrse_noc_reg(SERVICE_ERR_0_ERRLOG7, &errlog->errlog7);
	} else {
		errlog->errvld = readl(noc_dev->regs[bus_num] + SERVICE_ERR_0_ERRVLD);
		errlog->errlog0 = readl(noc_dev->regs[bus_num] + SERVICE_ERR_0_ERRLOG0);
		errlog->errlog1 = readl(noc_dev->regs[bus_num] + SERVICE_ERR_0_ERRLOG1);
		errlog->errlog3 = readl(noc_dev->regs[bus_num] + SERVICE_ERR_0_ERRLOG3);
		errlog->errlog4 = readl(noc_dev->regs[bus_num] + SERVICE_ERR_0_ERRLOG4);
		errlog->errlog5 = readl(noc_dev->regs[bus_num] + SERVICE_ERR_0_ERRLOG5);
		errlog->errlog7 = readl(noc_dev->regs[bus_num] + SERVICE_ERR_0_ERRLOG7);
	}
}

static u32 parse_cpuid_o3(u32 bus_num, u32 errlog5)
{
	u32 cpuid = 0;

	if (bus_num == CPU_BUS_IDX)
		cpuid = (errlog5 & SRCATTR_MASK) >> SRCATTR_SHIFT;

	return cpuid;
}

static int set_irq_mask_o3(struct noc_dev *noc_dev)
{
	void __iomem *intr_mask_reg_va = NULL;

	intr_mask_reg_va = devm_ioremap(noc_dev->dev, noc_dev->intr_mask_reg, INTR_MASK_SIZE);
	if (!intr_mask_reg_va) {
		dev_err(noc_dev->dev, "Cannot map intr mask reg\n");
		return -ENOMEM;
	}

	/* unmask intr */
	writel(INTR_MASK_L, intr_mask_reg_va + INTR_MASK_L_OFFSET);
	writel(INTR_MASK_H, intr_mask_reg_va + INTR_MASK_H_OFFSET);

	return 0;
}

static void err_clr_o3(struct noc_dev *noc_dev, u32 bus_num)
{
	if (bus_num == XRSE_BUS_IDX)
		clr_xrse_noc_err();
	else
		writel(ERRCLR, noc_dev->regs[bus_num] + SERVICE_ERR_0_ERRCLR);
}

extern const struct noc_bus_info noc_bus_info_o3;

struct noc_platform_data g_noc_data_o3 = {
	.plat_bus_info = &noc_bus_info_o3,
	.dt_parse_plat = noc_dt_parse_o3,
	.is_bus_idle = is_bus_idle_o3,
	.parse_mid = parse_mid_o3,
	.get_errlog_regs = get_errlog_regs_o3,
	.parse_cpuid = parse_cpuid_o3,
	.set_irq_mask = set_irq_mask_o3,
	.err_clr = err_clr_o3,
};
