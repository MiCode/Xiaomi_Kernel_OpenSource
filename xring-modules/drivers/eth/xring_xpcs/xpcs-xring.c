// SPDX-License-Identifier: GPL-2.0
/*
 * Synopsys DesignWare XPCS platform device driver
 *
 * Copyright (C) 2024 Serge Semin
 */

 #include <linux/atomic.h>
 #include <linux/bitfield.h>
 #include <linux/clk.h>
 #include <linux/device.h>
 #include <linux/kernel.h>
 #include <linux/mdio.h>
 #include <linux/module.h>
 #include <linux/of.h>
 #include <linux/pm_runtime.h>
 #include <linux/phy.h>
 #include <linux/platform_device.h>
 #include <linux/property.h>
 #include <linux/reset.h>
 #include <linux/regulator/consumer.h>
 #include <linux/sizes.h>
 #include <linux/version.h>
 #include <eth_sctrl.h>
 #include <hss2_sub_crg.h>
 #include <pctrl.h>
 #include <pcie_phy.h>
 #include <pcie_eth_sys_sctrl.h>

 #include "pcs-xpcs.h"
 #include "xpcs-xring.h"

static int mspeed;
module_param(mspeed, int, 0644);

static ptrdiff_t xpcs_mmio_addr_format(struct xr_dw_xpcs *pxpcs, int dev, int reg)
{
	if (pxpcs->apb_mode == APB_MODE_NONE)
		return FIELD_PREP(0x1f0000, dev) | FIELD_PREP(0xffff, reg);
	else
		return (ptrdiff_t)reg;
}

static u16 xpcs_mmio_addr_page(struct xr_dw_xpcs *pxpcs, ptrdiff_t csr)
{
	switch (pxpcs->apb_mode) {
	case APB_MODE_LEGACY:
	default:
		return FIELD_GET(GENMASK(20, 8), csr);

	case APB_MODE_16:
		return FIELD_GET(GENMASK(21, 9), csr);

	case APB_MODE_32:
		return FIELD_GET(GENMASK(22, 10), csr);
	}
}

static ptrdiff_t xpcs_mmio_addr_offset(struct xr_dw_xpcs *pxpcs, ptrdiff_t csr)
{
	switch (pxpcs->apb_mode) {
	case APB_MODE_LEGACY:
	default:
		return FIELD_GET(GENMASK(7, 0), csr);

	case APB_MODE_16:
		return FIELD_GET(GENMASK(8, 0), csr);

	case APB_MODE_32:
		return FIELD_GET(GENMASK(9, 0), csr);
	}
}

static u32 xpcs_get_viewport_addr(struct xr_dw_xpcs *pxpcs)
{
	switch (pxpcs->apb_mode) {
	case APB_MODE_LEGACY:
		return DW_VR_CSR_VIEWPORT_LEGACY;

	case APB_MODE_16:
		return DW_VR_CSR_VIEWPORT_APB3_16;

	case APB_MODE_32:
		return DW_VR_CSR_VIEWPORT_APB3_32;

	default:
		return DW_VR_CSR_VIEWPORT_LEGACY;
	}
}

static int xpcs_mmio_read_reg_indirect(struct xr_dw_xpcs *pxpcs,
				       int dev, int reg)
{
	ptrdiff_t csr, ofs;
	u16 page;
	int ret;

	csr = xpcs_mmio_addr_format(pxpcs, dev, reg);
	page = xpcs_mmio_addr_page(pxpcs, csr);
	ofs = xpcs_mmio_addr_offset(pxpcs, csr);

	writel(page, pxpcs->xpcs_base + xpcs_get_viewport_addr(pxpcs));

	/* memory barrier */
	wmb();
	ret = readl(pxpcs->xpcs_base + ofs);

	return ret;
}

static int xpcs_mmio_write_reg_indirect(struct xr_dw_xpcs *pxpcs,
					int dev, int reg, u16 val)
{
	ptrdiff_t csr, ofs;
	u16 page;

	csr = xpcs_mmio_addr_format(pxpcs, dev, reg);
	page = xpcs_mmio_addr_page(pxpcs, csr);
	ofs = xpcs_mmio_addr_offset(pxpcs, csr);

	writel(page, pxpcs->xpcs_base + xpcs_get_viewport_addr(pxpcs));

	/* memory barrier */
	wmb();
	writel(val, pxpcs->xpcs_base + ofs);

	return 0;
}

static int xpcs_mmio_read_reg_direct(struct xr_dw_xpcs *pxpcs,
				     int dev, int reg)
{
	ptrdiff_t csr;
	int ret;

	csr = xpcs_mmio_addr_format(pxpcs, dev, reg);

	switch (pxpcs->reg_width) {
	case 4:
		ret = readl(pxpcs->xpcs_base + (csr << 2));
		break;
	default:
		ret = readw(pxpcs->xpcs_base + (csr << 1));
		break;
	}

	return ret;
}

static int xpcs_mmio_write_reg_direct(struct xr_dw_xpcs *pxpcs,
				      int dev, int reg, u16 val)
{
	ptrdiff_t csr;

	csr = xpcs_mmio_addr_format(pxpcs, dev, reg);

	switch (pxpcs->reg_width) {
	case 4:
		writel(val, pxpcs->xpcs_base + (csr << 2));
		break;
	default:
		writew(val, pxpcs->xpcs_base + (csr << 1));
		break;
	}

	return 0;
}

static int xpcs_mmio_read_c22(struct mii_bus *bus, int addr, int reg)
{
	struct xr_dw_xpcs *pxpcs = bus->priv;

	if (pxpcs->reg_indir)
		return xpcs_mmio_read_reg_indirect(pxpcs, MDIO_MMD_PCS, reg);
	else
		return xpcs_mmio_read_reg_direct(pxpcs, MDIO_MMD_PCS, reg);
}

static int xpcs_mmio_write_c22(struct mii_bus *bus, int addr, int reg, u16 val)
{
	struct xr_dw_xpcs *pxpcs = bus->priv;

	if (pxpcs->reg_indir)
		return xpcs_mmio_write_reg_indirect(pxpcs, MDIO_MMD_PCS, reg, val);
	else
		return xpcs_mmio_write_reg_direct(pxpcs, MDIO_MMD_PCS, reg, val);
}

static int xpcs_mmio_read_c45(struct mii_bus *bus, int addr, int dev, int reg)
{
	struct xr_dw_xpcs *pxpcs = bus->priv;

	if (addr != 0) {
		dev_err(&pxpcs->pdev->dev, "addr must be 0!\n");
		return -ENODEV;
	}

	if (pxpcs->reg_indir)
		return xpcs_mmio_read_reg_indirect(pxpcs, dev, reg);
	else
		return xpcs_mmio_read_reg_direct(pxpcs, dev, reg);
}

static int xpcs_mmio_write_c45(struct mii_bus *bus, int addr, int dev,
			       int reg, u16 val)
{
	struct xr_dw_xpcs *pxpcs = bus->priv;

	if (addr != 0)
		return -ENODEV;

	if (pxpcs->reg_indir)
		return xpcs_mmio_write_reg_indirect(pxpcs, dev, reg, val);
	else
		return xpcs_mmio_write_reg_direct(pxpcs, dev, reg, val);
}

static struct xr_dw_xpcs *xpcs_plat_create_data(struct platform_device *pdev)
{
	struct xr_dw_xpcs *pxpcs;

	pxpcs = devm_kzalloc(&pdev->dev, sizeof(*pxpcs), GFP_KERNEL);
	if (!pxpcs)
		return ERR_PTR(-ENOMEM);

	pxpcs->pdev = pdev;

	dev_set_drvdata(&pdev->dev, pxpcs);

	return pxpcs;
}

static void __iomem *xpcs_devm_ioremap_resource_byname(struct platform_device *pdev, const char *name, struct xr_dw_xpcs *pxpcs)
{
	struct resource *res;

	res = platform_get_resource_byname(pdev, IORESOURCE_MEM, name);
	if (!res) {
		dev_err(&pdev->dev, "Can not get %s for ioremap\n", name);
		return ERR_PTR(-EINVAL);
	}

	if (!res || resource_type(res) != IORESOURCE_MEM) {
		dev_err(&pdev->dev, "invalid resource %pR\n", res);
		return IOMEM_ERR_PTR(-EINVAL);
	}

	if (pxpcs) {
		pxpcs->phy5_cr_phyaddr = res->start;
		pxpcs->phy_sram_size = resource_size(res);
	}

	return devm_ioremap(&pdev->dev, res->start, resource_size(res));
}

static void xpcs_detect_apb_mode(struct xr_dw_xpcs *pxpcs)
{
	if (pxpcs->reg_width == 4)
		pxpcs->apb_mode = APB_MODE_32;
	else if (pxpcs->reg_width == 2)
		pxpcs->apb_mode = APB_MODE_16;
	else if (pxpcs->reg_width == 1)
		pxpcs->apb_mode = APB_MODE_LEGACY;
	else
		pxpcs->apb_mode = APB_MODE_NONE;
}

static int xr_xpcs_powerup(struct xr_dw_xpcs *pxpcs, bool powerup)
{
	int ret = 0;
	struct platform_device *pdev = pxpcs->pdev;
	struct regulator *ldo = pxpcs->xpcs_regulator;

	if (ldo) {
		if (powerup) {
			ret = regulator_enable(ldo);
			if (ret) {
				dev_err(&pdev->dev, "fail to enable xpcs-supply\n");
				return ret;
			}
			pm_runtime_get_sync(&pdev->dev);
		} else if (!powerup) {
			ret = regulator_disable(ldo);
			if (ret) {
				dev_err(&pdev->dev, "fail to disable xpcs-supply\n");
				return ret;
			}
			pm_runtime_put_sync(&pdev->dev);
		}
	}

	/* Wait for minute */
	fsleep(50);

	return ret;
}

static int xr_phy5_mem_exit_sd_ds(struct xr_dw_xpcs *pxpcs)
{
	int ret = 0;
	u32 value = 0;

	value = (PCTRL_HSS2_MEM_LGROUP0_SC_PCIE4_MEM_SD_MASK | PCTRL_HSS2_MEM_LGROUP0_SC_PCIE4_MEM_DS_MASK) << 16;
	writel(value, pxpcs->pctrl_base + PCTRL_HSS2_MEM_LGROUP0);

	ret = readl_poll_timeout(pxpcs->pctrl_base + PCTRL_HSS2_MEM_LPSTATUS0, value,
		(value & (PCTRL_HSS2_MEM_LPSTATUS0_PCIE4_MEM_SD_ACK_MASK | PCTRL_HSS2_MEM_LPSTATUS0_PCIE4_MEM_DS_ACK_MASK)) == 0,
		1000, 100000);

	if (ret)
		dev_err(&pxpcs->pdev->dev, "PHY5 mem fail to exit sd ds\n");

	return ret;
}

static int xr_phy5_mem_enter_sd_ds(struct xr_dw_xpcs *pxpcs)
{
	int ret = 0;
	u32 value = 0;

	value = (PCTRL_HSS2_MEM_LGROUP0_SC_PCIE4_MEM_SD_MASK | PCTRL_HSS2_MEM_LGROUP0_SC_PCIE4_MEM_DS_MASK) << 16;
	value |= PCTRL_HSS2_MEM_LGROUP0_SC_PCIE4_MEM_SD_MASK | PCTRL_HSS2_MEM_LGROUP0_SC_PCIE4_MEM_DS_MASK;
	writel(value, pxpcs->pctrl_base + PCTRL_HSS2_MEM_LGROUP0);

	ret = readl_poll_timeout(pxpcs->pctrl_base + PCTRL_HSS2_MEM_LPSTATUS0, value,
			((value & PCTRL_HSS2_MEM_LPSTATUS0_PCIE4_MEM_SD_ACK_MASK) && (value & PCTRL_HSS2_MEM_LPSTATUS0_PCIE4_MEM_DS_ACK_MASK)), 1000, 100000);
	if (ret)
		dev_err(&pxpcs->pdev->dev, "PHY5 mem fail to enter sd ds\n");

	return ret;
}

static int xpcs_plat_init_res(struct xr_dw_xpcs *pxpcs)
{
	struct platform_device *pdev = pxpcs->pdev;
	struct device_node *np = pdev->dev.of_node;

	pxpcs->xpcs_base = xpcs_devm_ioremap_resource_byname(pdev, "xpcs", NULL);
	if (IS_ERR(pxpcs->xpcs_base))
		return PTR_ERR(pxpcs->xpcs_base);

	pxpcs->sctrl_base = xpcs_devm_ioremap_resource_byname(pdev, "eth_sctrl", NULL);
	if (IS_ERR(pxpcs->sctrl_base))
		return PTR_ERR(pxpcs->sctrl_base);

	pxpcs->subcrg_base = xpcs_devm_ioremap_resource_byname(pdev, "hss2_subcrg", NULL);
	if (IS_ERR(pxpcs->subcrg_base))
		return PTR_ERR(pxpcs->subcrg_base);

	pxpcs->sys_sctrl_base = xpcs_devm_ioremap_resource_byname(pdev, "pcie_eth_sys_sctrl", NULL);
	if (IS_ERR(pxpcs->sys_sctrl_base))
		return PTR_ERR(pxpcs->sys_sctrl_base);

	pxpcs->phy45_ext_base = xpcs_devm_ioremap_resource_byname(pdev, "phy45_ext", NULL);
	if (IS_ERR(pxpcs->phy45_ext_base))
		return PTR_ERR(pxpcs->phy45_ext_base);

	pxpcs->phy5_cr_base = xpcs_devm_ioremap_resource_byname(pdev, "phy5_cr", pxpcs);
	if (IS_ERR(pxpcs->phy5_cr_base))
		return PTR_ERR(pxpcs->phy5_cr_base);

	pxpcs->pctrl_base = xpcs_devm_ioremap_resource_byname(pdev, "peri_pctrl", NULL);
	if (IS_ERR(pxpcs->pctrl_base))
		return PTR_ERR(pxpcs->pctrl_base);

	if (!of_property_read_u32(np, "reg-io-width", &pxpcs->reg_width)) {
		if (pxpcs->reg_width != 2 && pxpcs->reg_width != 4) {
			dev_err(&pdev->dev, "Invalid reg-space data width\n");
			return -EINVAL;
		}
	} else {
		pxpcs->reg_width = 2;
	}

	if (mspeed <= 0) {
		if (of_property_read_u32(np, "speed", &pxpcs->speed)) {
			pxpcs->speed = SPEED_1000;
			dev_warn(&pdev->dev, "Can not get speed, use default %dM\n", pxpcs->speed);
		}
	} else
		pxpcs->speed = mspeed;

	dev_info(&pdev->dev, "Set XPCS speed: %dM\n", pxpcs->speed);

	pxpcs->reg_indir = of_property_read_bool(np, "reg-indirect");

	pxpcs->xpcs_reset = devm_reset_control_get_exclusive(&pdev->dev, "rst_xpcs");
	if (IS_ERR(pxpcs->xpcs_reset)) {
		dev_err(&pdev->dev, "Can not get xpcs reset\n");
		return PTR_ERR(pxpcs->xpcs_reset);
	}

	pxpcs->phy_reset = devm_reset_control_get_exclusive(&pdev->dev, "rst_eth_phy");
	if (IS_ERR(pxpcs->phy_reset)) {
		dev_err(&pdev->dev, "Can not get phy reset\n");
		return PTR_ERR(pxpcs->phy_reset);
	}

	pxpcs->sctrl_reset = devm_reset_control_get_shared(&pdev->dev, "rst_sctrl");
	if (IS_ERR(pxpcs->sctrl_reset)) {
		dev_err(&pdev->dev, "Can not get sctrl reset\n");
		return PTR_ERR(pxpcs->sctrl_reset);
	}

	pxpcs->eth_reset = devm_reset_control_get_shared(&pdev->dev, "rst_eth");
	if (IS_ERR(pxpcs->eth_reset)) {
		dev_err(&pdev->dev, "Can not get eth reset\n");
		return PTR_ERR(pxpcs->eth_reset);
	}

	pxpcs->xpcs_regulator = devm_regulator_get(&pdev->dev, "xpcs");
	if (IS_ERR(pxpcs->xpcs_regulator)) {
		dev_err(&pdev->dev, "Can not get xpcs regulator\n");
		return PTR_ERR(pxpcs->xpcs_regulator);
	}

	xpcs_detect_apb_mode(pxpcs);
	return 0;
}

static void xr_xpcs_set_gt_clk(struct xr_dw_xpcs *pxpcs, bool enable)
{
	u32 value = 0;

	if (enable) {
		/* gt_clk_rx0 */
		value = (ETH_SCTRL_CFG47_GT_CLK_RX0_MASK | ETH_SCTRL_CFG47_GT_CLK_RX0_MASK << 16);
		/* gt_clk_mplla */
		value |= (ETH_SCTRL_CFG47_GT_CLK_MPLLA_MID_MASK | ETH_SCTRL_CFG47_GT_CLK_MPLLA_MID_MASK << 16);
		/* gt_clk_ref_dig */
		value |= (ETH_SCTRL_CFG47_GT_CLK_REF_DIG_FR_MASK | ETH_SCTRL_CFG47_GT_CLK_REF_DIG_FR_MASK << 16);
		writel(value, pxpcs->sctrl_base + ETH_SCTRL_CFG47);

		value = readl(pxpcs->sctrl_base + ETH_SCTRL_CFG49_SET);
		value |= (1 << ETH_SCTRL_CFG49_SET_GT_CLK_XGMAC_TXPATH_SHIFT) |
				 (1 << ETH_SCTRL_CFG49_SET_GT_CLK_XGMAC_RXPATH_SHIFT) |
				 (1 << ETH_SCTRL_CFG49_SET_GT_CLK_XGMAC_TXPATH_INV_SHIFT) |
				 (1 << ETH_SCTRL_CFG49_SET_GT_CLK_XGMAC_RXPATH_INV_SHIFT) |
				 (1 << ETH_SCTRL_CFG49_SET_GT_CLK_XGMIIRX_SHIFT) |
				 (1 << ETH_SCTRL_CFG49_SET_GT_CLK_XGMIITX_SHIFT) |
				 (1 << ETH_SCTRL_CFG49_SET_GT_CLK_MIITX_SHIFT) |
				 (1 << ETH_SCTRL_CFG49_SET_GT_CLK_MIIRX_SHIFT) |
				 (1 << ETH_SCTRL_CFG49_SET_GT_CLK_CKO_ALIVE_SHIFT) |
				 (1 << ETH_SCTRL_CFG49_SET_GT_CLK_EEE_SHIFT);
		writel(value, pxpcs->sctrl_base + ETH_SCTRL_CFG49_SET);
	} else {
		/* gt_clk_rx0 */
		value = ETH_SCTRL_CFG47_GT_CLK_RX0_MASK << 16;
		value &= ~ETH_SCTRL_CFG47_GT_CLK_RX0_MASK;
		/* gt_clk_mplla */
		value |= ETH_SCTRL_CFG47_GT_CLK_MPLLA_MID_MASK << 16;
		value &= ~ETH_SCTRL_CFG47_GT_CLK_MPLLA_MID_MASK;
		/* gt_clk_ref_dig */
		value |= ETH_SCTRL_CFG47_GT_CLK_REF_DIG_FR_MASK << 16;
		value &= ~ETH_SCTRL_CFG47_GT_CLK_REF_DIG_FR_MASK;
		writel(value, pxpcs->sctrl_base + ETH_SCTRL_CFG47);

		value = readl(pxpcs->sctrl_base + ETH_SCTRL_CFG49_CLR);
		value |= ETH_SCTRL_CFG49_CLR_GT_CLK_XGMAC_TXPATH_SHIFT |
				 ETH_SCTRL_CFG49_CLR_GT_CLK_XGMAC_RXPATH_SHIFT |
				 ETH_SCTRL_CFG49_CLR_GT_CLK_XGMAC_TXPATH_INV_SHIFT |
				 ETH_SCTRL_CFG49_CLR_GT_CLK_XGMAC_RXPATH_INV_SHIFT |
				 ETH_SCTRL_CFG49_CLR_GT_CLK_XGMIIRX_SHIFT |
				 ETH_SCTRL_CFG49_CLR_GT_CLK_XGMIITX_SHIFT |
				 ETH_SCTRL_CFG49_CLR_GT_CLK_MIITX_SHIFT |
				 ETH_SCTRL_CFG49_CLR_GT_CLK_MIIRX_SHIFT |
				 ETH_SCTRL_CFG49_CLR_GT_CLK_CKO_ALIVE_SHIFT |
				 ETH_SCTRL_CFG49_CLR_GT_CLK_EEE_SHIFT;
		writel(value, pxpcs->sctrl_base + ETH_SCTRL_CFG49_SET);
	}
}

int xpcs_clk_enable(struct xr_xpcs_clk *xpcs_clk, bool enable)
{
	int ret;

	if (enable) {
		ret = clk_prepare_enable(xpcs_clk->clk);
		if (ret)
			return ret;

		ret = clk_set_rate(xpcs_clk->clk, xpcs_clk->rate);
		if (ret)
			return ret;
	} else
		clk_disable_unprepare(xpcs_clk->clk);

	return 0;
}

static int xpcs_plat_init_clk(struct xr_dw_xpcs *pxpcs)
{
	struct device *dev = &pxpcs->pdev->dev;
	struct device_node *np = dev->of_node;
	u32 rate;
	int ret;

	/* sctrl clk */
	pxpcs->eth_sctrl_pclk.clk = devm_clk_get(dev, "pclk_eth_sctrl");
	if (IS_ERR(pxpcs->eth_sctrl_pclk.clk))
		return dev_err_probe(dev, PTR_ERR(pxpcs->eth_sctrl_pclk.clk),
					 "Failed to get eth_sctrl_pclk clock\n");

	/* Get clk rate */
	ret = of_property_read_u32_index(np, "clocks-freq", 0, &rate);
	if (ret)
		return dev_err_probe(dev, ret, "Failed to get eth_sctrl_pclk rate\n");

	pxpcs->eth_sctrl_pclk.rate = rate;

	/* CSR clk */
	pxpcs->csr_clk.clk = devm_clk_get(dev, "xpcs_csr");
	if (IS_ERR(pxpcs->csr_clk.clk))
		return dev_err_probe(dev, PTR_ERR(pxpcs->csr_clk.clk),
					 "Failed to get CSR clock\n");

	/* Get clk rate */
	ret = of_property_read_u32_index(np, "clocks-freq", 1, &rate);
	if (ret)
		return dev_err_probe(dev, ret, "Failed to get CSR clock rate\n");

	pxpcs->csr_clk.rate = rate;

	pxpcs->pcie_sub2_pclk.clk = devm_clk_get(dev, "pclk_pcie_sub2_apb");
	if (IS_ERR(pxpcs->pcie_sub2_pclk.clk))
		return dev_err_probe(dev, PTR_ERR(pxpcs->pcie_sub2_pclk.clk),
					 "Failed to get pclk_pcie_sub2_apb clock\n");

	/* Get clk rate */
	ret = of_property_read_u32_index(np, "clocks-freq", 2, &rate);
	if (ret)
		return dev_err_probe(dev, ret, "Failed to get pclk_pcie_sub2_apb clock rate\n");

	pxpcs->pcie_sub2_pclk.rate = rate;

	pxpcs->combophy_ref.clk = devm_clk_get(dev, "eth_combophy_ref");
	if (IS_ERR(pxpcs->combophy_ref.clk))
		return dev_err_probe(dev, PTR_ERR(pxpcs->combophy_ref.clk),
					 "Failed to get eth_combophy_ref clock\n");

	ret = of_property_read_u32_index(np, "clocks-freq", 3, &rate);
	if (ret)
		return dev_err_probe(dev, ret, "Failed to get eth_combophy_ref clock rate\n");

	pxpcs->combophy_ref.rate = rate;

	return 0;
}

static int xpcs_plat_init_bus(struct xr_dw_xpcs *pxpcs)
{
	struct device *dev = &pxpcs->pdev->dev;
	static atomic_t id = ATOMIC_INIT(-1);
	int ret;

	pxpcs->bus = devm_mdiobus_alloc_size(dev, 0);
	if (!pxpcs->bus)
		return -ENOMEM;

	pxpcs->bus->name = XRING_XPCS_BUS_NAME;
	pxpcs->bus->read = xpcs_mmio_read_c22;
	pxpcs->bus->write = xpcs_mmio_write_c22;
	pxpcs->bus->read_c45 = xpcs_mmio_read_c45;
	pxpcs->bus->write_c45 = xpcs_mmio_write_c45;
	pxpcs->bus->phy_mask = ~0;
	pxpcs->bus->parent = dev;
	pxpcs->bus->priv = pxpcs;

	snprintf(pxpcs->bus->id, MII_BUS_ID_SIZE,
		 "dwxpcs-%x", atomic_inc_return(&id));

	dev_set_name(&pxpcs->bus->dev, pxpcs->bus->id);
	/* MDIO-bus here serves as just a back-end engine abstracting out
	 * the MDIO and MCI/APB3 IO interfaces utilized for the DW XPCS CSRs
	 * access.
	 */
	ret = devm_mdiobus_register(dev, pxpcs->bus);
	if (ret) {
		dev_err(dev, "Failed to create MDIO bus\n");
		return ret;
	}

	dev_info(dev, "MDIO BUS(%s) register success\n", pxpcs->bus->id);

	return 0;
}

/* Note there is no need in the next function antagonist because the MDIO-bus
 * de-registration will effectively remove and destroy all the MDIO-devices
 * registered on the bus.
 */
static int xpcs_plat_init_dev(struct xr_dw_xpcs *pxpcs)
{
	struct device *dev = &pxpcs->pdev->dev;
	struct mdio_device *mdiodev;
	int ret;

	/* There is a single memory-mapped DW XPCS device */
	mdiodev = mdio_device_create(pxpcs->bus, XRING_XPCS_DEV_ID);
	if (IS_ERR(mdiodev))
		return PTR_ERR(mdiodev);

	pxpcs->mdiodev = mdiodev;

	/* Associate the FW-node with the device structure so it can be looked
	 * up later. Make sure DD-core is aware of the OF-node being re-used.
	 */
	device_set_node(&mdiodev->dev, fwnode_handle_get(dev_fwnode(dev)));
	mdiodev->dev.of_node_reused = true;

	/* Pass the data further so the DW XPCS driver core could use it */
	mdiodev->dev.platform_data = (void *)device_get_match_data(dev);

	mdiodev->bus = pxpcs->bus;

	ret = mdio_device_register(mdiodev);
	if (ret) {
		dev_err(dev, "Failed to register MDIO device\n");
		goto err_clean_data;
	}

	return 0;

err_clean_data:
	mdiodev->dev.platform_data = NULL;

	fwnode_handle_put(dev_fwnode(&mdiodev->dev));
	device_set_node(&mdiodev->dev, NULL);

	mdio_device_free(mdiodev);

	return ret;
}

static void xpcs_plat_deinit_dev(struct xr_dw_xpcs *pxpcs)
{
	struct mdio_device *mdiodev = pxpcs->mdiodev;

	mdiodev->dev.platform_data = NULL;
	fwnode_handle_put(dev_fwnode(&mdiodev->dev));
	device_set_node(&mdiodev->dev, NULL);
	mdio_device_remove(mdiodev);
}

static void xr_xpcs_speed_select_clk(struct xr_dw_xpcs *pxpcs)
{
	u32 value0 = 0;
	u32 value1 = 0;

	value1 = readl(pxpcs->sctrl_base + ETH_SCTRL_CFG11);
	value1 &= ~ETH_SPEED_SEL_MASK;

	if (pxpcs->speed == SPEED_1000) {
		value0 = (~ETH_SCTRL_CFG46_SW_XPCS_2PT5G_MODE_MASK) & (ETH_SCTRL_CFG46_SW_XPCS_2PT5G_MODE_MASK << 16);
		value1 |= GMII_1G_MODE;
	} else if (pxpcs->speed == SPEED_2500) {
		value0 = ETH_SCTRL_CFG46_SW_XPCS_2PT5G_MODE_MASK | (ETH_SCTRL_CFG46_SW_XPCS_2PT5G_MODE_MASK << 16);
#ifdef CONFIG_XRING_XGMAC_2G5_XGMII_MODE
		value1 |= XGMII_2G5_MODE;
#else
		value1 |= GMII_2G5_MODE;
#endif
	} else {
		dev_warn(&pxpcs->pdev->dev, "Unsupported speed %d\n", pxpcs->speed);
		dev_warn(&pxpcs->pdev->dev, "Defaulting to 1G mode\n");
		value0 = (~ETH_SCTRL_CFG46_SW_XPCS_2PT5G_MODE_MASK) & (ETH_SCTRL_CFG46_SW_XPCS_2PT5G_MODE_MASK << 16);
		value1 |= GMII_1G_MODE;
	}

	writel(value0, pxpcs->sctrl_base + ETH_SCTRL_CFG46);
	writel(value1, pxpcs->sctrl_base + ETH_SCTRL_CFG11);
}

static int xpcs_plat_init_hw(struct xr_dw_xpcs *pxpcs)
{
	int ret;

	ret = xr_xpcs_powerup(pxpcs, true);
	if (ret)
		return ret;

	ret = xr_phy5_mem_exit_sd_ds(pxpcs);
	if (ret)
		goto exit_sd_ds_err;

	/* Release eth sub-system reset */
	ret = reset_control_deassert(pxpcs->eth_reset);
	if (ret) {
		dev_err(&pxpcs->pdev->dev, "Failed to deassert eth reset\n");
		goto eth_reset_err;
	}
	/* Release reset sctrl */
	ret = reset_control_deassert(pxpcs->sctrl_reset);
	if (ret) {
		dev_err(&pxpcs->pdev->dev, "Failed to deassert sctrl reset\n");
		goto sctrl_reset_err;
	}

	ret = xpcs_clk_enable(&pxpcs->eth_sctrl_pclk, true);
	if (ret) {
		dev_err_probe(&pxpcs->pdev->dev, ret, "Failed to enable CSR clock\n");
		goto sctrl_pclk_err;
	}

	xr_xpcs_speed_select_clk(pxpcs);

	/* After poweron must wait for 15us to xpcs release reset */
	fsleep(50);
	/* Release reset */
	ret = reset_control_deassert(pxpcs->xpcs_reset);
	if (ret) {
		dev_err(&pxpcs->pdev->dev, "Failed to deassert xpcs reset\n");
		goto xpcs_reset_err;
	}

	ret = xpcs_clk_enable(&pxpcs->csr_clk, true);
	if (ret) {
		dev_err_probe(&pxpcs->pdev->dev, ret, "Failed to enable CSR clock\n");
		goto csr_clk_err;
	}

	xr_xpcs_set_gt_clk(pxpcs, true);

	return 0;

csr_clk_err:
	reset_control_assert(pxpcs->xpcs_reset);
xpcs_reset_err:
	xpcs_clk_enable(&pxpcs->eth_sctrl_pclk, false);
sctrl_pclk_err:
	reset_control_assert(pxpcs->sctrl_reset);
sctrl_reset_err:
	reset_control_assert(pxpcs->eth_reset);
eth_reset_err:
	xr_phy5_mem_enter_sd_ds(pxpcs);
exit_sd_ds_err:
	xr_xpcs_powerup(pxpcs, false);
return ret;
}

static void xpcs_plat_deinit_hw(struct xr_dw_xpcs *pxpcs)
{
	xr_xpcs_set_gt_clk(pxpcs, false);
	reset_control_assert(pxpcs->xpcs_reset);
	xpcs_clk_enable(&pxpcs->eth_sctrl_pclk, false);
	reset_control_assert(pxpcs->sctrl_reset);
	reset_control_assert(pxpcs->eth_reset);
	xr_phy5_mem_enter_sd_ds(pxpcs);
	xr_xpcs_powerup(pxpcs, false);
}

static int xpcs_plat_probe(struct platform_device *pdev)
{
	struct xr_dw_xpcs *pxpcs;
	int ret;

	pxpcs = xpcs_plat_create_data(pdev);
	if (IS_ERR(pxpcs))
		return PTR_ERR(pxpcs);

	ret = xpcs_plat_init_res(pxpcs);
	if (ret)
		return ret;

	ret = xpcs_plat_init_clk(pxpcs);
	if (ret)
		return ret;

	ret = xpcs_plat_init_bus(pxpcs);
	if (ret)
		return ret;

	ret = xpcs_plat_init_dev(pxpcs);
	if (ret)
		return ret;

	ret = xpcs_plat_init_hw(pxpcs);
	if (ret) {
		xpcs_plat_deinit_dev(pxpcs);
		return ret;
	}

	dev_info(&pdev->dev, "XPCS driver load success!\n");

	return 0;
}

static void xpcs_plat_remove(struct platform_device *pdev)
{
	struct xr_dw_xpcs *pxpcs = platform_get_drvdata(pdev);

	xpcs_plat_deinit_hw(pxpcs);
	xpcs_plat_deinit_dev(pxpcs);
}

static int __maybe_unused xpcs_plat_suspend(struct device *dev)
{
	struct xr_dw_xpcs *pxpcs = dev_get_drvdata(dev);

	xpcs_plat_deinit_hw(pxpcs);
	return 0;
}

static int __maybe_unused xpcs_plat_resume(struct device *dev)
{
	struct xr_dw_xpcs *pxpcs = dev_get_drvdata(dev);

	xpcs_plat_init_hw(pxpcs);
	return 0;
}

static SIMPLE_DEV_PM_OPS(xpcs_plat_pm_ops, xpcs_plat_suspend, xpcs_plat_resume);

DW_XPCS_INFO_DECLARE(xpcs_generic, DW_XPCS_ID_NATIVE, DW_XPCS_PMA_ID_NATIVE);
DW_XPCS_INFO_DECLARE(xpcs_pma_gen1_3g, DW_XPCS_ID_NATIVE, DW_XPCS_PMA_GEN1_3G_ID);
DW_XPCS_INFO_DECLARE(xpcs_pma_gen2_3g, DW_XPCS_ID_NATIVE, DW_XPCS_PMA_GEN2_3G_ID);
DW_XPCS_INFO_DECLARE(xpcs_pma_gen2_6g, DW_XPCS_ID_NATIVE, DW_XPCS_PMA_GEN2_6G_ID);
DW_XPCS_INFO_DECLARE(xpcs_pma_gen4_3g, DW_XPCS_ID_NATIVE, DW_XPCS_PMA_GEN4_3G_ID);
DW_XPCS_INFO_DECLARE(xpcs_pma_gen4_6g, DW_XPCS_ID_NATIVE, DW_XPCS_PMA_GEN4_6G_ID);
DW_XPCS_INFO_DECLARE(xpcs_pma_gen5_10g, DW_XPCS_ID_NATIVE, DW_XPCS_PMA_GEN5_10G_ID);
DW_XPCS_INFO_DECLARE(xpcs_pma_gen5_12g, DW_XPCS_ID_NATIVE, DW_XPCS_PMA_GEN5_12G_ID);

static const struct of_device_id xpcs_of_ids[] = {
	{ .compatible = "snps,dw-xpcs", .data = &xpcs_generic },
	{ .compatible = "snps,dw-xpcs-gen1-3g", .data = &xpcs_pma_gen1_3g },
	{ .compatible = "snps,dw-xpcs-gen2-3g", .data = &xpcs_pma_gen2_3g },
	{ .compatible = "snps,dw-xpcs-gen2-6g", .data = &xpcs_pma_gen2_6g },
	{ .compatible = "snps,dw-xpcs-gen4-3g", .data = &xpcs_pma_gen4_3g },
	{ .compatible = "snps,dw-xpcs-gen4-6g", .data = &xpcs_pma_gen4_6g },
	{ .compatible = "snps,dw-xpcs-gen5-10g", .data = &xpcs_pma_gen5_10g },
	{ .compatible = "snps,dw-xpcs-gen5-12g", .data = &xpcs_pma_gen5_12g },
	{ /* sentinel */ },
};
MODULE_DEVICE_TABLE(of, xpcs_of_ids);

static struct platform_driver xpcs_plat_driver = {
	.probe = xpcs_plat_probe,
#if (KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE)
	.remove_new = xpcs_plat_remove,
#else
	.remove = xpcs_plat_remove,
#endif
	.driver = {
		.name = "dwxpcs",
		.pm = &xpcs_plat_pm_ops,
		.of_match_table = xpcs_of_ids,
	},
};
module_platform_driver(xpcs_plat_driver);

MODULE_DESCRIPTION("Synopsys DesignWare XPCS platform device driver");
MODULE_AUTHOR("Signed-off-by: Serge Semin <fancer.lancer@gmail.com>");
MODULE_AUTHOR("Signed-off-by: Xandy Xiong <xiongliang@xiaomi.com>");
MODULE_LICENSE("GPL");
