/* SPDX-License-Identifier: GPL-2.0 */
/*
 * X-Ring XPCS driver.
 *
 * Copyright (C) 2025 XiaoMi, Inc.
 *
 */

#ifndef __XPCS_XRING_H__
#define __XPCS_XRING_H__

#include <linux/pcs/pcs-xpcs.h>

/* Page select register for the indirect MMIO CSRs access */
#define DW_VR_CSR_VIEWPORT_LEGACY    0xFF
#define DW_VR_CSR_VIEWPORT_APB3_16   0x1FE
#define DW_VR_CSR_VIEWPORT_APB3_32   0x3FC

#define CRG_RST_OFFSET        0x04
#define ARRARY_SIZE           3
#define MAX_NAME_LEN          32
#define MAX_CLK_NUM           30

// ETH Speed select
#define ETH_SPEED_SEL_SHIFT       ETH_SCTRL_CFG11_CFG_SPEED_SEL_SHIFT
#define ETH_SPEED_SEL_MASK        ETH_SCTRL_CFG11_CFG_SPEED_SEL_MASK
#define XGMII_10G_MODE            (0x00 << ETH_SPEED_SEL_SHIFT)
#define GMII_2G5_MODE             (0x02 << ETH_SPEED_SEL_SHIFT)
#define GMII_1G_MODE              (0x03 << ETH_SPEED_SEL_SHIFT)
#define MII_100M_MODE             (0x04 << ETH_SPEED_SEL_SHIFT)
#define XGMII_5G_MODE             (0x05 << ETH_SPEED_SEL_SHIFT)
#define XGMII_2G5_MODE            (0x06 << ETH_SPEED_SEL_SHIFT)
#define MII_10M_MODE              (0x07 << ETH_SPEED_SEL_SHIFT)

#define XRING_XPCS_BUS_NAME       "DW_XPCS_MCI/APB3"
#define XRING_XPCS_DEV_ID         0

enum apb3_mode {
	APB_MODE_NONE = 0,
	APB_MODE_LEGACY,
	APB_MODE_16,
	APB_MODE_32
};

struct xr_xpcs_clk {
	struct clk *clk;
	u32 rate;
};

struct xr_dw_xpcs {
	struct platform_device *pdev;
	void __iomem *xpcs_base;
	void __iomem *sctrl_base;
	void __iomem *subcrg_base;
	void __iomem *sys_sctrl_base;
	void __iomem *phy45_ext_base;
	void __iomem *phy5_cr_base;
	void __iomem *pctrl_base;
	resource_size_t phy5_cr_phyaddr;
	struct mii_bus *bus;
	struct mdio_device *mdiodev;
	bool reg_indir;
	int reg_width;
	int speed;
	int phy_sram_size; /* in bytes */
	enum apb3_mode apb_mode;
	struct reset_control *xpcs_reset;
	struct reset_control *phy_reset;
	struct reset_control *sctrl_reset;
	struct reset_control *eth_reset;
	struct xr_xpcs_clk eth_sctrl_pclk;
	struct xr_xpcs_clk csr_clk;
	struct xr_xpcs_clk pcie_sub2_pclk;
	struct xr_xpcs_clk combophy_ref;
	struct regulator *xpcs_regulator;
};

int xpcs_clk_enable(struct xr_xpcs_clk *xpcs_clk, bool enable);

#endif /* __XPCS_XRING_H__ */
