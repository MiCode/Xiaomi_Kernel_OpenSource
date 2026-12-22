/*
 * Copyright (C) 2026 XiaoMi, Inc.
 *
 */

#ifndef __PCIE_PMA_DIFFBUF_H__
#define __PCIE_PMA_DIFFBUF_H__

#include "../soc_addr_base.h"
#include "../pcie_eth_sys_sctrl.h"
#include "../pcie_phy.h"
#include "../hss2_crg.h"
#include "../hss2_sub_crg.h"
#include "power_flow.h"

#define PCIE_PMA_DIFFBUF_PORT_NUM	5
#define PCIE_PMA_DIFFBUF_PHY_EXT_NUM	3

static inline void pcie_pma_diffbuf_powerdown(void)
{

	static const u32 diffbuf_cfg[] = {
		PCIE_ETH_SYS_SCTRL_PCIE0_DIFFBUF_CFG,
		PCIE_ETH_SYS_SCTRL_PCIE1_DIFFBUF_CFG,
		PCIE_ETH_SYS_SCTRL_PCIE2_DIFFBUF_CFG,
		PCIE_ETH_SYS_SCTRL_PCIE3_DIFFBUF_CFG,
		PCIE_ETH_SYS_SCTRL_PCIE4_DIFFBUF_CFG,
	};

	static const u32 phy_ext_base[] = {
		F3_ACPU_ADDRESS_MAP_PHY01_EXT_BASE,
		F3_ACPU_ADDRESS_MAP_PHY23_EXT_BASE,
		F3_ACPU_ADDRESS_MAP_PHY45_EXT_BASE,
	};

	int i;
	u32 mask, value;

	mask = (1 << PCIE_ETH_SYS_SCTRL_PCIE0_DIFFBUF_CFG_SW_PCIE0_DIFFBUF_PULL_DOWN_EN_SHIFT) |
	       (1 << PCIE_ETH_SYS_SCTRL_PCIE0_DIFFBUF_CFG_SW_PCIE0_DIFFBUF_PULL_DOWN_VAL_SHIFT);
	value = mask;
	for (i = 0; i < PCIE_PMA_DIFFBUF_PORT_NUM; i++)
		write_after_read_reg(F3_ACPU_ADDRESS_MAP_PCIE_ETH_SYS_SCTRL_BASE + diffbuf_cfg[i],
				     value, mask, "");

	write_reg(F3_ACPU_ADDRESS_MAP_HSS2_CRG_BASE + HSS2_CRG_CLKGT0_SET,
		  (1 << HSS2_CRG_CLKGT0_SET_GT_PCLK_PCIE_SUB0_APB_SHIFT) |
		  (1 << HSS2_CRG_CLKGT0_SET_GT_PCLK_PCIE_SUB1_APB_SHIFT), "");

	write_reg(F3_ACPU_ADDRESS_MAP_HSS2_SUB_CRG_BASE + HSS2_SUB_CRG_CLKGT0_SET,
		  (1 << HSS2_SUB_CRG_CLKGT0_SET_GT_PCLK_PCIE_SUB2_APB_SHIFT), "");

	write_reg(F3_ACPU_ADDRESS_MAP_HSS2_CRG_BASE + HSS2_CRG_RST0_SET,
		  (1 << HSS2_CRG_RST0_SET_IP_PRST_PCIE_SUB0_APB_N_SHIFT) |
		  (1 << HSS2_CRG_RST0_SET_IP_PRST_PCIE_SUB1_APB_N_SHIFT), "");

	write_reg(F3_ACPU_ADDRESS_MAP_HSS2_SUB_CRG_BASE + HSS2_SUB_CRG_RST0_SET,
		  (1 << HSS2_SUB_CRG_RST0_SET_IP_PRST_PCIE_SUB2_APB_N_SHIFT), "");

	mask = (1 << PCIE_PHY_APP_PHY_PMA_PWR_EN_SW_PHY0_PMA_PWR_EN_SHIFT) |
	       (1 << PCIE_PHY_APP_PHY_PMA_PWR_EN_SW_PHY1_PMA_PWR_EN_SHIFT);
	value = mask;
	for (i = 0; i < PCIE_PMA_DIFFBUF_PHY_EXT_NUM; i++)
		write_after_read_reg(phy_ext_base[i] + PCIE_PHY_APP_PHY_PMA_PWR_EN,
				     value, mask, "");

	write_reg(F3_ACPU_ADDRESS_MAP_HSS2_CRG_BASE + HSS2_CRG_CLKGT0_CLR,
		  (1 << HSS2_CRG_CLKGT0_SET_GT_PCLK_PCIE_SUB0_APB_SHIFT) |
		  (1 << HSS2_CRG_CLKGT0_SET_GT_PCLK_PCIE_SUB1_APB_SHIFT), "");

	write_reg(F3_ACPU_ADDRESS_MAP_HSS2_SUB_CRG_BASE + HSS2_SUB_CRG_CLKGT0_CLR,
		  (1 << HSS2_SUB_CRG_CLKGT0_SET_GT_PCLK_PCIE_SUB2_APB_SHIFT), "");
}

#endif
