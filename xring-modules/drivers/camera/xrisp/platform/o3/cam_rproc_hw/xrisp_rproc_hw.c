// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */


#ifdef CONFIG_DYNAMIC_DEBUG
#undef CONFIG_DYNAMIC_DEBUG
#endif
#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "rproc", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "rproc", __func__, __LINE__

#include <linux/io.h>
#include <linux/time.h>
#include <linux/delay.h>
#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/stddef.h>
#include <linux/arm-smccc.h>
#include <linux/interrupt.h>
#include <linux/platform_device.h>
#include <soc/xring/xring_smmu_wrapper.h>
#include <soc/xring/xr_tsens.h>

#include <dt-bindings/xring/platform-specific/mcu_crg.h>
#include <dt-bindings/xring/platform-specific/lms_crg.h>
#include <dt-bindings/xring/platform-specific/peri_crg.h>
#include <dt-bindings/xring/platform-specific/lpis_actrl.h>
#include <dt-bindings/xring/platform-specific/isp_mcu_ctrl.h>
#include <dt-bindings/xring/platform-specific/m2_smmu_ctrl.h>
#include <dt-bindings/xring/platform-specific/media2_sid_ssid.h>
#include <dt-bindings/xring/platform-specific/fcm_acpu_address_map.h>
#include <dt-bindings/xring/platform-specific/isp_acpu_intc.h>
#include <dt-bindings/xring/platform-specific/tsens/tsens_id.h>

#include "xrisp_log.h"
#include "xrisp_rproc.h"
#include "xrisp_reg_ops_api.h"

#define XRISP_SEC_SID	0x52UL
#define XRISP_SEC_SSID	0x5UL

#define MCU_CPU_TOP_WFI_STATUS_OFFSET 0x8C
#define MCU_CPU_TOP_WFI_STATUS_MASK   0x3

/* R82 cluster PPU register addresses */
#define R82_CORE0_PPU_PWPR   0xD5104000
#define R82_CORE1_PPU_PWPR   0xD5107000
#define R82_CORE0_PPU_PWSR   0xD5104008
#define R82_CORE1_PPU_PWSR   0xD5107008
#define R82_CLUSTER_PPU_PWPR 0xD5101000
#define R82_CLUSTER_PPU_PWSR 0xD5101008

#define XRISP_LOW_TEMP (5 * 1000)

enum xrisp_reg_type {
	PERI_PCTRL,
	PERI_CRG,
	MEDIA2_CRG,
	ISP_CRG,
	ISP_MCU_CRG,
	ISP_MCU_CTL,
	LPIS_ACTRL,
	MEDIA2_SID,
	M2_SMMU_CTRL,
	LMS_CRG,
	ISP_ACPU_INTC,
	MCU_CPU_TOP_REG,
	// ISP_NIC,
	XRISP_REG_MAX,
};

struct reg_addr_map reg_map_list[XRISP_REG_MAX] = {
	[PERI_PCTRL] = { ACPU_PERI_PCTRL, ACPU_PERI_PCTRL_SIZE, NULL, false, "peri_ctrl" },
	[PERI_CRG] = { ACPU_PERI_CRG, ACPU_PERI_CRG_SIZE, NULL, false, "peri_crg" },
	[MEDIA2_CRG] = { ACPU_M2_SUBSYS_CRG, ACPU_M2_SUBSYS_CRG_SIZE, NULL, false, "media2_crg" },
	[MEDIA2_SID] = { ACPU_M2_SID_SSID, ACPU_M2_SID_SSID_SIZE, NULL, false, "media2_sid" },
	[ISP_CRG] = { ACPU_ISP_CRG, ACPU_ISP_CRG_SIZE, NULL, false, "isp_crg" },
	[ISP_MCU_CRG] = { ACPU_ISP_MCU_CRG_REG, ACPU_ISP_MCU_CRG_REG_SIZE, NULL, false,
			  "isp_mcu_crg" },
	[ISP_MCU_CTL] = { ACPU_ISP_MCU_CTRL, ACPU_ISP_MCU_CTRL_SIZE, NULL, false, "isp_mcu_ctl" },
	[LPIS_ACTRL] = { ACPU_LPIS_ACTRL, ACPU_LPIS_ACTRL_SIZE, NULL, false, "lpis_actrl" },
	[M2_SMMU_CTRL] = { ACPU_M2_SMMU_CTRL, ACPU_M2_SMMU_CTRL_SIZE, NULL, false, "m2_smmu_ctrl" },
	[LMS_CRG] = { ACPU_LMS_CRG, ACPU_LMS_CRG_SIZE, NULL, false, "lms_crg" },
	[ISP_ACPU_INTC] = { ACPU_ISP_ACPU_INTC, ACPU_ISP_ACPU_INTC_SIZE, NULL, false,
			    "isp_acpu_intc" },
	[MCU_CPU_TOP_REG] = { ACPU_ISP_MCU_CPU_TOP_REG, ACPU_ISP_MCU_CPU_TOP_REG_SIZE, NULL, false,
			      "mcu_cpu_top_reg" },
	// [ISP_NIC]		= {XRISP_ISP_NIC_BASE, XRISP_ISP_NIC_BASE, 1, NULL, "isp_nic"},
};

int xring_isp_reg_iomap(void)
{
	return xrisp_reg_addr_ioremap(reg_map_list, ARRAY_SIZE(reg_map_list));
}

void xring_isp_reg_iounmap(void)
{
	xrisp_reg_addr_iounmap(reg_map_list, ARRAY_SIZE(reg_map_list));
}

static void xrisp_uart_set(void)
{
	struct xrisp_reg_seq uart_config[] = {
		REG_SEQ_WRITE(reg_map_list[LPIS_ACTRL], LPIS_ACTRL_UART_MUX_SEL0, 0x3e00140, 0, "uart ch6 mux"),
		REG_SEQ_WRITE(reg_map_list[PERI_CRG], PERI_CRG_CLKGT16_SET, 0x10000000, 0, "uart ch6 iomux"),
		REG_SEQ_WRITE(reg_map_list[PERI_CRG], PERI_CRG_CLKGT6_SET, 0x40000, 0, "uart ch6 iomux"),
		REG_SEQ_WRITE(reg_map_list[PERI_CRG], PERI_CRG_RST4_SET, 0x3000, 0, "uart ch6 iomux"),
	};

	XRISP_PR_INFO("xrisp uart set end!!!\n");
	xrisp_reg_seq_ops(uart_config, ARRAY_SIZE(uart_config));
}

static void xrisp_set_rv_baraddr(uint64_t bootaddr)
{
	struct xrisp_reg_seq isp_mcu_ctrl_rv_baraddr[] = {
		REG_SEQ_WRITE(reg_map_list[ISP_MCU_CRG], ISP_MCU_CTRL_CFG_RV_BARADDR0_LOW,
				(0x80000000 >> 2), 0, "core0 rv addr low"),
		REG_SEQ_WRITE(reg_map_list[ISP_MCU_CRG], ISP_MCU_CTRL_CFG_RV_BARADDR0_HIGH,
				0x0, 0, "core0 rv addr high"),
		REG_SEQ_WRITE(reg_map_list[ISP_MCU_CRG], ISP_MCU_CTRL_CFG_RV_BARADDR1_LOW,
				(0x80000000 >> 2), 0, "core1 rv addr low"),
		REG_SEQ_WRITE(reg_map_list[ISP_MCU_CRG], ISP_MCU_CTRL_CFG_RV_BARADDR1_HIGH,
				0x0, 0,	"core1 rv addr high"),
	};

	isp_mcu_ctrl_rv_baraddr[0].val = ((uint32_t)bootaddr) >> 2;
	isp_mcu_ctrl_rv_baraddr[1].val = (uint32_t)(bootaddr >> 32);
	isp_mcu_ctrl_rv_baraddr[2].val = ((uint32_t)bootaddr) >> 2;
	isp_mcu_ctrl_rv_baraddr[3].val = (uint32_t)(bootaddr >> 32);

	xrisp_reg_seq_ops(isp_mcu_ctrl_rv_baraddr, ARRAY_SIZE(isp_mcu_ctrl_rv_baraddr));
}

static void xrisp_mcu_peri_dereset(void)
{
	struct xrisp_reg_seq mcu_crg_dereset[] = {
		REG_SEQ_READ(reg_map_list[ISP_MCU_CRG], MCU_CRG_RST0_READ, 0, "mcu reset status"),
		REG_SEQ_WRITE(reg_map_list[ISP_MCU_CRG], MCU_CRG_RST0_SET,
			      0xffffffff, 0, "mcu dereset"),
		REG_SEQ_READ(reg_map_list[ISP_MCU_CRG], MCU_CRG_RST0_READ, 0, "mcu reset status"),
	};

	__maybe_unused
	struct xrisp_reg_seq i3c_dereset[] = {
		REG_SEQ_READ(reg_map_list[PERI_CRG], PERI_CRG_CLKGT2_READ, 0, "i3c0~4 clk status"),
		REG_SEQ_WRITE(reg_map_list[PERI_CRG], PERI_CRG_CLKGT2_SET,
			      0x60ff, 0, "i3c0~4 clk"),
		REG_SEQ_READ(reg_map_list[PERI_CRG], PERI_CRG_CLKGT2_READ, 0, "i3c0~4 clk status"),

		REG_SEQ_READ(reg_map_list[PERI_CRG], PERI_CRG_RST0_READ, 0, "i3c0~4 reset status"),
		REG_SEQ_WRITE(reg_map_list[PERI_CRG], PERI_CRG_RST0_SET,
			      0x5e00, 0, "i3c0~4 dereset"),
		REG_SEQ_READ(reg_map_list[PERI_CRG], PERI_CRG_RST0_READ, 0, "i3c0~4 reset status"),
	};

	__maybe_unused
	struct xrisp_reg_seq i3c78_enable[] = {
		REG_SEQ_WRITE(reg_map_list[LMS_CRG], LMS_CRG_CLKGT8_SET, 0x90000, 0, "i3c7 clk enable"),
		REG_SEQ_WRITE(reg_map_list[LMS_CRG], LMS_CRG_CLKGT8_SET, 0x2400000, 0, "i3c8 clk enable"),
	};
	int temp;
	int ret;
	int low_temp = XRISP_LOW_TEMP;
	int mcu_rate;

	ret = xr_tsens_read_temp(TSENS_ID_MIN, &temp);
	if (ret != 0) {
		XRISP_PR_ERROR("get temperature fail, ret %d\n", ret);
		return;
	}
	XRISP_PR_INFO("low_temp %d, current temp %d\n", low_temp, temp);

	if (temp >= low_temp)
		mcu_rate = XRISP_MCU_CLK_RATE_1190M;
	else
		mcu_rate = XRISP_MCU_CLK_RATE_960M;

	xrisp_peri_clk_enable_init_rate(XRISP_CLK_I2C_19);
	xrisp_peri_clk_enable_init_rate(XRISP_CLK_I3C_2);
	xrisp_peri_clk_enable_init_rate(XRISP_CLK_I3C_3);
	xrisp_peri_clk_enable_init_rate(XRISP_CLK_I3C_4);
	xrisp_reg_seq_ops(i3c78_enable, ARRAY_SIZE(i3c78_enable));
	xrisp_mcu_clk_enable_init_rate(mcu_rate);
	xrisp_reg_seq_ops(mcu_crg_dereset, ARRAY_SIZE(mcu_crg_dereset));
	xrisp_crg_clk_enable_init_rate(XRISP_CLK_RATE_055V);
	// xrisp_reg_seq_ops(i3c_dereset, ARRAY_SIZE(i3c_dereset));
}

static void xrisp_mcu_halt_enable(bool enable)
{
	struct xrisp_reg_seq isp_mcu_ctrl_halt_enable[] = {
		REG_SEQ_WRITE(reg_map_list[ISP_MCU_CTL], ISP_MCU_CTRL_CPU_HALT0, 0x1,
			     0, "mcu core0 halt enable"),
		REG_SEQ_WRITE(reg_map_list[ISP_MCU_CTL], ISP_MCU_CTRL_CPU_HALT1, 0x1,
			     0, "mcu core1 halt enable"),
	};

	struct xrisp_reg_seq isp_mcu_ctrl_halt_disable[] = {
		REG_SEQ_WRITE(reg_map_list[ISP_MCU_CTL], ISP_MCU_CTRL_CPU_HALT0, 0x0,
			      0, "core0 halt disable"),
		REG_SEQ_WRITE(reg_map_list[ISP_MCU_CTL], ISP_MCU_CTRL_CPU_HALT1, 0x0,
			      0, "core1 halt disable"),
	};

	if (enable) {
		xrisp_reg_seq_ops(isp_mcu_ctrl_halt_enable,
				  ARRAY_SIZE(isp_mcu_ctrl_halt_enable));
	} else {
		xrisp_reg_seq_ops(isp_mcu_ctrl_halt_disable,
				  ARRAY_SIZE(isp_mcu_ctrl_halt_disable));
	}
}

__maybe_unused
static void syscub_power_req(void)
{

	struct xrisp_reg_seq syscub_pwr_sys_req[] = {
		REG_SEQ_WRITE(reg_map_list[PERI_PCTRL], 0x3188, 0x1, 1, "syscub power req"),
		REG_SEQ_READ(reg_map_list[PERI_PCTRL], 0x3188, 1, "syscub power req"),
		REG_SEQ_POLL(reg_map_list[PERI_PCTRL], 0x318c, 0x1, 0x1, 5, 100,
			     "syscub power ack"),
	};

	xrisp_reg_seq_ops(syscub_pwr_sys_req, ARRAY_SIZE(syscub_pwr_sys_req));
}


static char *smmu_tbu_name[] = {
	"isp_smmu_tburt",
	"isp_smmu_tbunm0",
	"isp_smmu_tbunm1",
	"isp_smmu_tbull",
};

static char *smmu_tbu_bypass_name[] = {
	"isp_smmu_tburt_bypass",
	"isp_smmu_tbunm0_bypass",
	"isp_smmu_tbunm1_bypass",
	"isp_smmu_tbull_bypass",
};

static void xrisp_smmu_set_sid(struct cam_rproc *xrisp_rproc)
{
	struct xrisp_reg_seq smmu_sid[] = {
		REG_SEQ_WRITE(reg_map_list[MEDIA2_SID], MEDIA2_SID_SSID_ISP_NS_SID,
			      (xrisp_rproc->sid << 0) | (XRISP_SEC_SID << 8), 0, "ns sid"),
		REG_SEQ_READ(reg_map_list[MEDIA2_SID], MEDIA2_SID_SSID_ISP_NS_SID, 1, "ns sid"),

		REG_SEQ_WRITE(reg_map_list[MEDIA2_SID], MEDIA2_SID_SSID_ISP_NS_SSID,
			      (xrisp_rproc->ssid << 0) | (XRISP_SEC_SSID << 8), 0, "ns ssid"),
		REG_SEQ_READ(reg_map_list[MEDIA2_SID], MEDIA2_SID_SSID_ISP_NS_SSID, 1, "ns ssid"),

		REG_SEQ_WRITE(reg_map_list[MEDIA2_SID], MEDIA2_SID_SSID_ISP_NS_SSIDV,
			      (0x1 << 0) | (0x1 << 1), 0, "ns ssidv"),
		REG_SEQ_READ(reg_map_list[MEDIA2_SID], MEDIA2_SID_SSID_ISP_NS_SSIDV, 1, "ns ssidv"),

		REG_SEQ_WRITE(reg_map_list[MEDIA2_SID], MEDIA2_SID_SSID_ISP_SID_SEL_ENABLE,
			      0x1, 0, "ns sid sel"),
		REG_SEQ_READ(reg_map_list[MEDIA2_SID], MEDIA2_SID_SSID_ISP_SID_SEL_ENABLE,
			     1, "ns sid sel"),
	};
	xrisp_reg_seq_ops(smmu_sid, ARRAY_SIZE(smmu_sid));
}

static void xrisp_smmu_bypass(void)
{
	struct xrisp_reg_seq smmu_bypass[] = {
		REG_SEQ_WRITE(reg_map_list[M2_SMMU_CTRL], M2_SMMU_CTRL_SMMU_TBURT_BYPASS,
			      0x1, 0, "tburt bypass"),
		REG_SEQ_READ(reg_map_list[M2_SMMU_CTRL], M2_SMMU_CTRL_SMMU_TBURT_BYPASS,
			     1, "tburt bypass"),
		REG_SEQ_WRITE(reg_map_list[M2_SMMU_CTRL], M2_SMMU_CTRL_SMMU_TBUNM0_BYPASS,
			      0x1, 0, "tbunm0 bypass"),
		REG_SEQ_READ(reg_map_list[M2_SMMU_CTRL], M2_SMMU_CTRL_SMMU_TBUNM0_BYPASS,
			     1, "tbunm0 bypass"),
		REG_SEQ_WRITE(reg_map_list[M2_SMMU_CTRL], M2_SMMU_CTRL_SMMU_TBUNM1_BYPASS,
			      0x1, 0, "tbunm1 bypass"),
		REG_SEQ_READ(reg_map_list[M2_SMMU_CTRL], M2_SMMU_CTRL_SMMU_TBUNM1_BYPASS,
			     1, "tbunm1 bypass"),
		REG_SEQ_WRITE(reg_map_list[M2_SMMU_CTRL], M2_SMMU_CTRL_SMMU_TBULL_BYPASS,
			      0x1, 0, "tbull bypass"),
		REG_SEQ_READ(reg_map_list[M2_SMMU_CTRL], M2_SMMU_CTRL_SMMU_TBULL_BYPASS,
			     1, "tbull bypass"),
	};
	xrisp_reg_seq_ops(smmu_bypass, ARRAY_SIZE(smmu_bypass));
}

__maybe_unused
static int xrisp_smmu_bypass_disable(struct cam_rproc *xrisp_rproc)
{
	int ret = 0;
	int i = 0;

	XRISP_PR_ERROR("bypass disable");
	for (i = 0; i < ARRAY_SIZE(smmu_tbu_bypass_name); i++) {
		ret = xring_smmu_tbu_bypass(xrisp_rproc->dev, smmu_tbu_bypass_name[i],
					    XRING_SMMU_TBU_BYPASS_DISABLE);
		if (ret) {
			XRISP_PR_ERROR("%s bypass disable fail: %d",
					smmu_tbu_bypass_name[i], ret);
			return ret;
		}
	}
	return 0;
}

__maybe_unused
static int xrisp_smmu_bypass_enable(struct cam_rproc *xrisp_rproc)
{
	int ret = 0;
	int i = 0;

	XRISP_PR_ERROR("bypass enable");
	for (i = 0; i < ARRAY_SIZE(smmu_tbu_bypass_name); i++) {
		ret = xring_smmu_tbu_bypass(xrisp_rproc->dev, smmu_tbu_bypass_name[i],
					    XRING_SMMU_TBU_BYPASS_ENABLE);
		if (ret) {
			XRISP_PR_ERROR("%s bypass enable fail: %d",
					smmu_tbu_bypass_name[i], ret);
			return ret;
		}
	}
	return 0;
}

__maybe_unused
int xrisp_smmu_power_on(struct cam_rproc *xrisp_rproc)
{
	int ret = 0;
	int i = 0;

	if (xrisp_rproc->bypass_smmu) {
		xrisp_smmu_bypass();
		return ret;
	}

	xrisp_smmu_set_sid(xrisp_rproc);

	ret = xring_smmu_tcu_ctrl(xrisp_rproc->dev, XRING_SMMU_TCU_POWER_ON);
	if (ret) {
		XRISP_PR_ERROR("power on tcu fail:%d\n", ret);
		return ret;
	}

	for (i = 0; i < ARRAY_SIZE(smmu_tbu_name); i++) {
		ret = xring_smmu_tbu_ctrl(xrisp_rproc->dev, smmu_tbu_name[i],
					  XRING_SMMU_TBU_POWER_ON);
		if (ret) {
			XRISP_PR_ERROR("power on %s fail", smmu_tbu_name[i]);
			goto smmu_tbu_power_off;
		}
	}

	return 0;

smmu_tbu_power_off:
	for (--i; i >= 0; i--) {
		ret = xring_smmu_tbu_ctrl(xrisp_rproc->dev, smmu_tbu_name[i],
					  XRING_SMMU_TBU_POWER_OFF);
		if (ret)
			XRISP_PR_ERROR("power off %s fail", smmu_tbu_name[i]);
	}

	ret = xring_smmu_tcu_ctrl(xrisp_rproc->dev, XRING_SMMU_TCU_POWER_OFF);
	if (ret)
		XRISP_PR_ERROR("power off tcu fail.");

	return -EINVAL;
}

__maybe_unused
void xrisp_smmu_power_off(struct cam_rproc *xrisp_rproc)
{
	int ret = 0;
	int i = 0;

	if (xrisp_rproc->bypass_smmu)
		return;

	for (i = 0; i < ARRAY_SIZE(smmu_tbu_name); i++) {
		ret = xring_smmu_tbu_ctrl(xrisp_rproc->dev, smmu_tbu_name[i],
					  XRING_SMMU_TBU_POWER_OFF);
		if (ret)
			XRISP_PR_ERROR("power off %s fail: %d", smmu_tbu_name[i], ret);
	}

	ret = xring_smmu_tcu_ctrl(xrisp_rproc->dev, XRING_SMMU_TCU_POWER_OFF);
	if (ret)
		XRISP_PR_ERROR("power off tcu fail: %d\n", ret);
}

/* SOFT IRQ 0 UNMASK */
static void xrisp_rproc_hw_wfi_ack_irq_unmask(void)
{
	write_reg(&reg_map_list[ISP_ACPU_INTC],
		  ISP_ACPU_INTC_INTR_ISP_ACPU_SOFT_INT_MASK, 0xFE,
		  "isp_acpu_soft_irq_mask");
}

void xrisp_rproc_isp_start(struct cam_rproc *xrisp_rproc)
{
	// syscub_power_req();

	if (xrisp_rproc->uart_mux_enable == true)
		xrisp_uart_set();

	xrisp_set_rv_baraddr(xrisp_rproc->rproc->bootaddr);

	xrisp_mcu_peri_dereset();

	xrisp_rproc_hw_wfi_ack_irq_unmask();

	xrisp_mcu_halt_enable(false);
}

static bool xrisp_rproc_check_mcu_into_wfi(void)
{
	uint32_t val;

	val = read_reg(&reg_map_list[MCU_CPU_TOP_REG], MCU_CPU_TOP_WFI_STATUS_OFFSET,
		       "mcu wfi status");
	return (val & MCU_CPU_TOP_WFI_STATUS_MASK) == MCU_CPU_TOP_WFI_STATUS_MASK;
}

static void xrisp_rproc_wait_mcu_wfi(void)
{
	for (int i = 0; i < 3; i++) {
		if (xrisp_rproc_check_mcu_into_wfi()) {
			XRISP_PR_INFO("mcu into wfi success\n");
			return;
		}
		mdelay(1);
	}
	XRISP_PR_WARN("mcu not into wfi\n");
}

static void xrisp_rproc_r82_cluster_power_off(void)
{
	xrisp_reg_write_smc(0, R82_CORE0_PPU_PWPR);
	xrisp_reg_write_smc(0, R82_CORE1_PPU_PWPR);

	for (int i = 0; i < 3; i++) {
		int v0 = xrisp_reg_read_smc(R82_CORE0_PPU_PWSR);
		int v1 = xrisp_reg_read_smc(R82_CORE1_PPU_PWSR);

		if (v0 == 0 && v1 == 0)
			break;
		mdelay(1);
		if (i == 2)
			XRISP_PR_WARN("core0 pwsr=0x%x core1 pwsr=0x%x not in off mode\n", v0, v1);
	}

	xrisp_reg_write_smc(0x0, R82_CLUSTER_PPU_PWPR);

	for (int i = 0; i < 3; i++) {
		int v = xrisp_reg_read_smc(R82_CLUSTER_PPU_PWSR);

		if (v == 0)
			break;
		mdelay(1);
		if (i == 2)
			XRISP_PR_WARN("cluster ppu not in off mode, pwsr=0x%x\n", v);
	}

	XRISP_PR_INFO("r82 cluster into off_mode done\n");
}

static void xrisp_mcu_peri_reset(void)
{
	struct xrisp_reg_seq mcu_crg_reset[] = {
		REG_SEQ_READ(reg_map_list[ISP_MCU_CRG], MCU_CRG_RST0_READ, 0, "mcu reset status"),
		REG_SEQ_WRITE(reg_map_list[ISP_MCU_CRG], MCU_CRG_RST0_CLR,
			      0xffffffff, 0, "mcu crg dereset"),
		REG_SEQ_READ(reg_map_list[ISP_MCU_CRG], MCU_CRG_RST0_READ, 0, "mcu reset status"),
	};

	__maybe_unused
	struct xrisp_reg_seq i3c_reset[] = {
		REG_SEQ_READ(reg_map_list[PERI_CRG], PERI_CRG_CLKGT2_READ, 1, "i3c0~4 clk status"),
		REG_SEQ_WRITE(reg_map_list[PERI_CRG], PERI_CRG_CLKGT2_CLR, 0x60ff, 1, "i3c0~4 clk"),
		REG_SEQ_READ(reg_map_list[PERI_CRG], PERI_CRG_CLKGT2_READ, 1, "i3c0~4 clk status"),

		REG_SEQ_READ(reg_map_list[PERI_CRG], PERI_CRG_RST0_READ, 1, "i3c0~4 reset status"),
		REG_SEQ_WRITE(reg_map_list[PERI_CRG], PERI_CRG_RST0_CLR, 0x5e00, 1, "i3c0~4 reset"),
		REG_SEQ_READ(reg_map_list[PERI_CRG], PERI_CRG_RST0_READ, 1, "i3c0~4 reset status"),
	};

	__maybe_unused
	struct xrisp_reg_seq i3c78_disable[] = {
		REG_SEQ_WRITE(reg_map_list[LMS_CRG], LMS_CRG_CLKGT8_CLR, 0x90000, 0, "i3c7 clk disable"),
		REG_SEQ_WRITE(reg_map_list[LMS_CRG], LMS_CRG_CLKGT8_CLR, 0x2400000, 0, "i3c8 clk disable"),
	};

	xrisp_rproc_wait_mcu_wfi();

	xrisp_rproc_r82_cluster_power_off();

	xrisp_reg_seq_ops(mcu_crg_reset, ARRAY_SIZE(mcu_crg_reset));
	xrisp_crg_clk_deinit();
	xrisp_mcu_clk_deinit();
	xrisp_crg_clk_disable();
	xrisp_mcu_clk_disable();
	xrisp_peri_clk_disable(XRISP_CLK_I2C_19);
	xrisp_peri_clk_disable(XRISP_CLK_I3C_2);
	xrisp_peri_clk_disable(XRISP_CLK_I3C_3);
	xrisp_peri_clk_disable(XRISP_CLK_I3C_4);
	xrisp_reg_seq_ops(i3c78_disable, ARRAY_SIZE(i3c78_disable));
	// xrisp_reg_seq_ops(i3c_reset, ARRAY_SIZE(i3c_reset));
}

void xrisp_rproc_isp_stop(struct cam_rproc *xrisp_rproc)
{
	xrisp_mcu_peri_reset();
}

int xrisp_dvfs_set(uint8_t dvfs_level)
{
	if (dvfs_level >= XRISP_CAM_DVFS_LEVEL_MAX) {
		XRISP_PR_ERROR("invalid dvfs level %d\n", dvfs_level);
		return -EINVAL;
	}

	return xrisp_crg_clk_set_rate(dvfs_level);
}

static irqreturn_t xrisp_rproc_wfi_ack_irq_handler(int irq, void *data)
{
	struct cam_rproc *rproc = (struct cam_rproc *)data;

	complete(&rproc->rproc_ipcm.wfi_ack_complete);
	return IRQ_HANDLED;
}

void xrisp_rproc_wfi_ack_irq_mask(struct cam_rproc *xrisp_rproc)
{
	write_reg(&reg_map_list[ISP_ACPU_INTC],
		  ISP_ACPU_INTC_INTR_ISP_ACPU_SOFT_INT_MASK, 0xFF,
		  "isp_acpu_soft_irq_mask_all");
}

int xrisp_rproc_wfi_ack_irq_register(struct cam_rproc *xrisp_rproc)
{
	struct platform_device *pdev = to_platform_device(xrisp_rproc->dev);
	int irq, ret;

	if (!pdev)
		return -ENODEV;

	irq = platform_get_irq(pdev, 0);
	if (irq < 0) {
		XRISP_PR_ERROR("Failed to get WFI ACK IRQ: %d\n", irq);
		return irq;
	}

	init_completion(&xrisp_rproc->rproc_ipcm.wfi_ack_complete);

	ret = devm_request_irq(xrisp_rproc->dev, irq,
			       xrisp_rproc_wfi_ack_irq_handler,
			       IRQF_TRIGGER_RISING, "isp_wfi", xrisp_rproc);
	if (ret) {
		XRISP_PR_ERROR("Failed to request WFI ACK IRQ: %d\n", ret);
		return ret;
	}

	XRISP_PR_INFO("WFI ACK IRQ registered successfully\n");
	return 0;
}
