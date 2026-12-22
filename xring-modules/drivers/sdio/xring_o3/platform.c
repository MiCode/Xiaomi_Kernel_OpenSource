// SPDX-License-Identifier: GPL-2.0-or-later
//
// Copyright (c) 2025 Xring.

#define pr_fmt(fmt)     "DWCMSHC-SDIO-PLTFM: " fmt

#include "../xr_sdio_platform.h"
#include <dt-bindings/xring/platform-specific/fcm_acpu_address_map.h>
#include <dt-bindings/xring/platform-specific/pctrl.h>
#include <dt-bindings/xring/platform-specific/peri_crg.h>
#include <dt-bindings/xring/platform-specific/hss2_crg.h>
#include <dt-bindings/xring/platform-specific/hss2_2_regsc.h>
#include <dt-bindings/xring/platform-specific/hss2_sctrl.h>
#include <dt-bindings/xring/platform-specific/lpis_actrl.h>
#include <linux/io.h>
#include <linux/printk.h>
#include <linux/types.h>
#include <linux/bits.h>
#include <linux/delay.h>
#include <soc/xring/xring_smmu_wrapper.h>

#define ACPU_PERI_PCTRL_BASE    ACPU_PERI_PCTRL
#define ACPU_HSS2_CRG_BASE      ACPU_HSS2_CRG
#define XR_SDIO_SMMU_TBU_BYPASS 0x3020

#define BM_OFFSET               (16)
#define BMRW_SET_BIT(bit)       ((1 << ((bit) + BM_OFFSET)) | (1 << (bit)))
#define BMRW_CLR_BIT(bit)       (1 << ((bit) + BM_OFFSET))

#define SDIO_SID  0x7
#define SDIO_SSID 0x7
//#define SDIO_CONFIG_SID

struct regmap_info {
	const char *name;
	u32 pa;
	size_t size;
	void __iomem *va;
};

static struct regmap_info s_regmap_tbl[] = {
	{"PERI_PCTRL",  ACPU_PERI_PCTRL,  ACPU_PERI_PCTRL_SIZE,  NULL},
	{"PERI_CRG",    ACPU_PERI_CRG,    ACPU_PERI_CRG_SIZE,  NULL},
	{"HSS2_CRG",    ACPU_HSS2_CRG,    ACPU_HSS2_CRG_SIZE,    NULL},
	{"HSS2_SCTRL",  ACPU_HSS2_SCTRL,  ACPU_HSS2_SCTRL_SIZE,  NULL},
	{"LPIS_ACTRL",  ACPU_LPIS_ACTRL,  ACPU_LPIS_ACTRL_SIZE,  NULL},
};

static bool s_power_flow_inited;

static void power_flow_deinit(void)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(s_regmap_tbl); i++) {
		if (s_regmap_tbl[i].va) {
			iounmap(s_regmap_tbl[i].va);
			s_regmap_tbl[i].va = NULL;
		}
	}

	s_power_flow_inited = false;
}

static int power_flow_init(void)
{
	int i;
	void __iomem *va;

	if (s_power_flow_inited)
		return 0;

	for (i = 0; i < ARRAY_SIZE(s_regmap_tbl); i++) {
		va = ioremap(s_regmap_tbl[i].pa, s_regmap_tbl[i].size);
		if (!va) {
			pr_err("fail to map %s\n", s_regmap_tbl[i].name);
			power_flow_deinit();
			return -ENOMEM;
		}
		s_regmap_tbl[i].va = va;
		pr_debug("%s vaddr=0x%llx\n", s_regmap_tbl[i].name, (u64)s_regmap_tbl[i].va);
	}

	s_power_flow_inited = true;

	return 0;
}

static void __iomem *reg_pa_to_va(u32 pa)
{
	int i;
	void __iomem *va = NULL;

	for (i = 0; i < ARRAY_SIZE(s_regmap_tbl); i++) {
		if (pa >= s_regmap_tbl[i].pa && (pa < s_regmap_tbl[i].pa + s_regmap_tbl[i].size)) {
			va = s_regmap_tbl[i].va + (pa - s_regmap_tbl[i].pa);
			return va;
		}
	}

	return NULL;
}

static void write_reg(u32 addr, u32 value)
{
	void __iomem *vaddr = NULL;

	vaddr = reg_pa_to_va(addr);
	if (!vaddr) {
		pr_err("fail to write addr 0x%x\n", addr);
		return;
	}

	pr_debug("%s 0x%x, value=0x%x\n", __func__, addr, value);
	writel(value, vaddr);
}

static void write_after_read_reg(u32 addr, u32 value, u32 mask)
{
	void __iomem *vaddr = NULL;
	u32 regval;
	u32 wr_val;

	vaddr = reg_pa_to_va(addr);
	if (!vaddr) {
		pr_err("fail to write_after_read addr 0x0x%x\n", addr);
		return;
	}

	pr_debug("%s 0x%x, value=0x%x, mask=0x%x\n", __func__, addr, value, mask);
	regval = readl(vaddr);
	wr_val = regval & ~mask;
	wr_val |= (value & mask);
	writel(wr_val, vaddr);
	pr_debug("rd_value=0x%x, wr_value=0x%x\n", regval, wr_val);
}

static void polling_reg(u32 addr, u32 value, u32 mask, u32 cycle_us, u32 timeout_us)
{
	void __iomem *va = NULL;
	uint32_t i = 0;
	uint32_t data = 0;

	va = reg_pa_to_va(addr);
	if (!va) {
		pr_err("fail to polling addr 0x0x%x\n", addr);
		return;
	}

	if (cycle_us == 0) {
		pr_err("%s 0x%x, cycle_us error!\n", __func__, addr);
		return;
	}

	pr_debug("%s 0x%x, value=0x%x, mask=0x%x\n", __func__, addr, value, mask);

	for (i = 0; i < timeout_us / cycle_us; i++) {
		data = readl(va);
		if ((data & mask) == value)
			return;
		udelay(cycle_us);
	}

	pr_err("%s 0x%x time out! reg_val=0x%x\n", __func__, addr, data);
}

static void task_sdio_mem_on(void)
{
	u32 val;

	/* sdio_mem_ds and sdio_mem_sd */
	val = BMRW_CLR_BIT(PCTRL_HSS2_MEM_LGROUP1_SC_SDIO_MEM_SD_SHIFT);
	val |= BMRW_CLR_BIT(PCTRL_HSS2_MEM_LGROUP1_SC_SDIO_MEM_DS_SHIFT);
	write_reg(ACPU_PERI_PCTRL + PCTRL_HSS2_MEM_LGROUP1, val);
}

static void task_sdio_clk_enable(void)
{
	u32 val, mask;

	/* auto clk gate bypass   0 */
	val = 0;
	mask = HSS2_CRG_HSS2CTRL0_SDIO_CLK2CARD_ON_BYPASS_MASK;
	mask |= HSS2_CRG_HSS2CTRL0_SDIO_TX_CLK_EN_BYPASS_MASK;
	mask |= HSS2_CRG_HSS2CTRL0_SDIO_BASE_CLK_EN_BYPASS_MASK;
	mask |= HSS2_CRG_HSS2CTRL0_SDIO_ACLK_EN_BYPASS_MASK;
	write_after_read_reg(ACPU_HSS2_CRG + HSS2_CRG_HSS2CTRL0, val, mask);

	/* dereset */
	val = BIT(HSS2_CRG_RST1_SET_IP_ARST_SDIO_N_SHIFT);
	val |= BIT(HSS2_CRG_RST1_SET_IP_RST_SDIO_BASE_N_SHIFT);
	val |= BIT(HSS2_CRG_RST1_SET_IP_RST_SDIO_TIMER_N_SHIFT);
	val |= BIT(HSS2_CRG_RST1_SET_IP_RST_SDIO_CTIMER_N_SHIFT);
	val |= BIT(HSS2_CRG_RST1_SET_IP_RST_SDIO_TX_N_SHIFT);
	val |= BIT(HSS2_CRG_RST1_SET_IP_RST_SDIO_RX_N_SHIFT);
	val |= BIT(HSS2_CRG_RST1_SET_IP_HRST_SDIO_N_SHIFT);
	write_reg(ACPU_HSS2_CRG + HSS2_CRG_RST1_SET, val);

	/* clk_en */
	val = BIT(HSS2_CRG_CLKGT1_SET_GT_ACLK_SDIO_SHIFT);
	val |= BIT(HSS2_CRG_CLKGT1_SET_GT_CLK_SDIO_BASE_SHIFT);
	val |= BIT(HSS2_CRG_CLKGT1_SET_GT_CLK_SDIO_TIMER_SHIFT);
	val |= BIT(HSS2_CRG_CLKGT1_SET_GT_CLK_SDIO_CTIMER_SHIFT);
	val |= BIT(HSS2_CRG_CLKGT1_SET_GT_CLK_SDIO_TX_SHIFT);
	val |= BIT(HSS2_CRG_CLKGT1_SET_GT_CLK_SDIO_CARD_SHIFT);
	val |= BIT(HSS2_CRG_CLKGT1_SET_GT_HCLK_SDIO_SHIFT);
	val |= BIT(HSS2_CRG_CLKGT1_SET_GT_ACLK_SDIO_ABRG_MST_SHIFT);
	write_reg(ACPU_HSS2_CRG + HSS2_CRG_CLKGT1_SET, val);
}

static void task_sdio_config_sid(void)
{
#ifdef SDIO_CONFIG_SID
	u8 sid = SDIO_SID;
	u8 ssid = SDIO_SSID;

	/* config sid and ssid */
	write_reg(ACPU_HSS2_SCTRL + HSS2_SCTRL_SMMU_TBU4,
			(sid << HSS2_SCTRL_SMMU_TBU4_SMMU_TBU4_ARMMUSID_S_SHIFT) |
			(sid << HSS2_SCTRL_SMMU_TBU4_SMMU_TBU4_AWMMUSID_S_SHIFT));

	write_reg(ACPU_HSS2_SCTRL + HSS2_SCTRL_TBU4_SSID,
			(ssid << HSS2_SCTRL_TBU4_SSID_TBU4_ARSSID_SHIFT) |
			(1 << HSS2_SCTRL_TBU4_SSID_TBU4_ARSSIDV_S_SHIFT) |
			(ssid << HSS2_SCTRL_TBU4_SSID_TBU4_AWSSID_SHIFT) |
			(1 << HSS2_SCTRL_TBU4_SSID_TBU4_AWSSIDV_S_SHIFT));
#endif
}

static void task_sdio_poweron(void)
{
	/* TODO: add iomux config */

	task_sdio_mem_on();

	/* tbu4 clkrst_enable */
	write_reg(ACPU_HSS2_CRG + HSS2_CRG_CLKGT1_SET,
			BIT(HSS2_CRG_CLKGT1_SET_GT_ACLK_HSS2_SDIO_TBU_SHIFT));
	write_reg(ACPU_HSS2_CRG + HSS2_CRG_RST1_SET,
			BIT(HSS2_CRG_RST1_SET_IP_ARST_HSS2_SDIO_TBU_N_SHIFT));

	/* peri_sdio_clk_enable */
	write_reg(ACPU_PERI_CRG + PERI_CRG_CLKGT12_SET,
			(1 << PERI_CRG_CLKGT12_SET_GT_CLK_HSS2_SDIO_SHIFT));

	task_sdio_clk_enable();

	/* noc on */
	write_reg(ACPU_LPIS_ACTRL + LPIS_ACTRL_HSS2_NOC_PDOM_REQ,
			(LPIS_ACTRL_HSS2_NOC_PDOM_REQ_HSS2_NOC_PDOM_SDIO_IDLEREQ_MASK << 16));

	polling_reg(ACPU_LPIS_ACTRL + LPIS_ACTRL_HSS2_NOC_PDOM_IDLE, 0,
			(LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_SDIO_IDLEACK_MASK |
			LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_SDIO_IDLE_MASK),
			1, 100);

	task_sdio_config_sid();
}

static void task_sdio_mem_off(void)
{
	u32 val;

	/* sdio_mem_ds and sdio_mem_sd */
	val = BMRW_SET_BIT(PCTRL_HSS2_MEM_LGROUP1_SC_SDIO_MEM_SD_SHIFT);
	val |= BMRW_SET_BIT(PCTRL_HSS2_MEM_LGROUP1_SC_SDIO_MEM_DS_SHIFT);

	write_reg(ACPU_PERI_PCTRL + PCTRL_HSS2_MEM_LGROUP1, val);
}

static void task_sdio_clk_disable(void)
{
	u32 val;

	/* clk disable */
	val = BIT(HSS2_CRG_CLKGT1_CLR_GT_ACLK_SDIO_SHIFT);
	val |= BIT(HSS2_CRG_CLKGT1_CLR_GT_CLK_SDIO_BASE_SHIFT);
	val |= BIT(HSS2_CRG_CLKGT1_CLR_GT_CLK_SDIO_TX_SHIFT);
	val |= BIT(HSS2_CRG_CLKGT1_CLR_GT_CLK_SDIO_CARD_SHIFT);
	val |= BIT(HSS2_CRG_CLKGT1_CLR_GT_CLK_SDIO_TIMER_SHIFT);
	val |= BIT(HSS2_CRG_CLKGT1_CLR_GT_CLK_SDIO_CTIMER_SHIFT);
	val |= BIT(HSS2_CRG_CLKGT1_CLR_GT_HCLK_SDIO_SHIFT);
	val |= BIT(HSS2_CRG_CLKGT1_CLR_GT_ACLK_SDIO_ABRG_MST_SHIFT);
	write_reg(ACPU_HSS2_CRG + HSS2_CRG_CLKGT1_CLR, val);

	/* reset */
	val = BIT(HSS2_CRG_RST1_CLR_IP_ARST_SDIO_N_SHIFT);
	write_reg(ACPU_HSS2_CRG + HSS2_CRG_RST1_CLR, val);

	val = BIT(HSS2_CRG_RST1_CLR_IP_HRST_SDIO_N_SHIFT);
	write_reg(ACPU_HSS2_CRG + HSS2_CRG_RST1_CLR, val);

	val = BIT(HSS2_CRG_RST1_CLR_IP_RST_SDIO_TIMER_N_SHIFT);
	val |= BIT(HSS2_CRG_RST1_CLR_IP_RST_SDIO_CTIMER_N_SHIFT);
	val |= BIT(HSS2_CRG_RST1_CLR_IP_RST_SDIO_BASE_N_SHIFT);
	val |= BIT(HSS2_CRG_RST1_CLR_IP_RST_SDIO_TX_N_SHIFT);
	val |= BIT(HSS2_CRG_RST1_CLR_IP_RST_SDIO_RX_N_SHIFT);
	write_reg(ACPU_HSS2_CRG + HSS2_CRG_RST1_CLR, val);
}

static void task_sdio_poweroff(void)
{
	/* noc_off */
	write_reg(ACPU_LPIS_ACTRL + LPIS_ACTRL_HSS2_NOC_PDOM_REQ,
			(1 << LPIS_ACTRL_HSS2_NOC_PDOM_REQ_HSS2_NOC_PDOM_SDIO_IDLEREQ_SHIFT) |
			(LPIS_ACTRL_HSS2_NOC_PDOM_REQ_HSS2_NOC_PDOM_SDIO_IDLEREQ_MASK << 16));

	polling_reg(ACPU_LPIS_ACTRL + LPIS_ACTRL_HSS2_NOC_PDOM_IDLE,
			((1 << LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_SDIO_IDLEACK_SHIFT) |
			(1 << LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_SDIO_IDLE_SHIFT)),
			(LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_SDIO_IDLEACK_MASK |
			LPIS_ACTRL_HSS2_NOC_PDOM_IDLE_HSS2_NOC_PDOM_SDIO_IDLE_MASK),
			1, 100);

	/* tbu4 clkrst disable */
	write_reg(ACPU_HSS2_CRG + HSS2_CRG_CLKGT1_CLR,
			BIT(HSS2_CRG_CLKGT1_CLR_GT_ACLK_HSS2_SDIO_TBU_SHIFT));
	write_reg(ACPU_HSS2_CRG + HSS2_CRG_RST1_CLR,
			BIT(HSS2_CRG_RST1_CLR_IP_ARST_HSS2_SDIO_TBU_N_SHIFT));

	task_sdio_clk_disable();

	/* peri_sdio_clk_disable */
	write_reg(ACPU_PERI_CRG + PERI_CRG_CLKGT12_CLR,
			(1 << PERI_CRG_CLKGT12_CLR_GT_CLK_HSS2_SDIO_SHIFT));

	task_sdio_mem_off();

	/* TODO: iomux_disable */
}


int xr_sdio_platform_init(void)
{
	int ret;

	ret = power_flow_init();

	return ret;
}

void xr_sdio_platform_deinit(void)
{
	power_flow_deinit();
}

int xr_sdio_platform_poweron(void)
{
	task_sdio_poweron();

	return 0;
}

void xr_sdio_platform_poweroff(void)
{
	task_sdio_poweroff();
}


void xr_sdio_smmu_tbu_bypass(struct xr_sdio_pltfm_data *pltfm_data, int bypass)
{
	if (bypass)
		writel(1, pltfm_data->smmu_ctrl_base + XR_SDIO_SMMU_TBU_BYPASS);
	else
		writel(0, pltfm_data->smmu_ctrl_base + XR_SDIO_SMMU_TBU_BYPASS);
}

int xr_sdio_smmu_enable(struct device *dev)
{
	int ret;

	ret = xring_smmu_tbu_bypass(dev, "hss2_smmu_tbu4_bypass", XRING_SMMU_TBU_BYPASS_DISABLE);
	if (ret) {
		dev_err(dev, "enable tbu4 failed(%d)\n", ret);
		return ret;
	}

	ret = xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_ON);
	if (ret) {
		dev_err(dev, "power on tcu failed(%d)\n", ret);
		xring_smmu_tbu_bypass(dev, "hss2_smmu_tbu4_bypass", XRING_SMMU_TBU_BYPASS_ENABLE);
		return ret;
	}

	ret = xring_smmu_tbu_ctrl(dev, "hss2_smmu_tbu4", XRING_SMMU_TBU_POWER_ON);
	if (ret) {
		dev_err(dev, "power on tbu4 failed(%d)\n", ret);
		xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_OFF);
		xring_smmu_tbu_bypass(dev, "hss2_smmu_tbu4_bypass", XRING_SMMU_TBU_BYPASS_ENABLE);
		return ret;
	}

	return 0;
}

void xr_sdio_smmu_disable(struct device *dev)
{
	xring_smmu_tbu_ctrl(dev, "hss2_smmu_tbu4", XRING_SMMU_TBU_POWER_OFF);
	xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_OFF);
	xring_smmu_tbu_bypass(dev, "hss2_smmu_tbu4_bypass", XRING_SMMU_TBU_BYPASS_ENABLE);
}
