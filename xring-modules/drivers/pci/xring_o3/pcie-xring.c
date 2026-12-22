// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#include <linux/clk.h>
#include <linux/delay.h>
#include <linux/gpio.h>
#include <linux/pinctrl/consumer.h>
#include <linux/interrupt.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/of_device.h>
#include <linux/pci.h>
#include <linux/resource.h>
#include <linux/types.h>
#include <linux/mfd/syscon.h>
#include <linux/module.h>
#include <linux/gpio/consumer.h>
#include <linux/of_gpio.h>
#include <linux/version.h>
#include <linux/iopoll.h>
#include <linux/of_reserved_mem.h>
#include <linux/atomic.h>
#include <linux/mutex.h>
#include "dwc_c20mpsr_phy_x1_ns_pcs_raw_ext_rom.h"
#include "../../pci.h"
#include "pcie-xring.h"
#include <linux/of_platform.h>
#include <linux/pm.h>
#include "pcie-xring-interface.h"

static int num_lanes;
static DEFINE_SPINLOCK(phy_reg_lock);
module_param(num_lanes, int, 0644);
MODULE_PARM_DESC(num_lanes, "number of lanes (default: 2)");

static u32 xring_pcie_read_apb32_to_dbi(struct dw_pcie *pci, void __iomem *base, u32 reg,
					size_t size)
{
	void __iomem *addr = base + reg;
	void __iomem *aligned_addr = PTR_ALIGN_DOWN(addr, 0x4);
	u32 val = readl(aligned_addr);
	unsigned int offset = (unsigned long)addr & 0x3;

	if (!IS_ALIGNED((uintptr_t)addr, size)) {
		dev_err(pci->dev, "read Address %p and size %zd are not aligned\n", addr, size);
		return 0;
	}

	if (size == 4)
		return val;

	return (val >> (8 * offset)) & ((1 << (size * 8)) - 1);
}

static void xring_pcie_write_apb32_to_dbi(struct dw_pcie *pci, void __iomem *base, u32 reg,
					size_t size, u32 val)
{
	void __iomem *addr = base + reg;
	void __iomem *aligned_addr = PTR_ALIGN_DOWN(addr, 0x4);
	unsigned int offset = (unsigned long)addr & 0x3;
	u32 mask;
	u32 value;

	if (!IS_ALIGNED((uintptr_t)addr, size)) {
		dev_err(pci->dev, "write Address %p and size %zd are not aligned\n", addr, size);
		return;
	}

	if (size == 4) {
		writel(val, addr);
		return;
	}

	mask = ~(((1 << (size * 8)) - 1) << (offset * 8));
	value = readl(aligned_addr) & mask;
	value |= val << (offset * 8);
	writel(value, aligned_addr);
}

static int xring_pcie_smmu_init(struct xring_pcie *xring_pcie)
{
	struct device *dev = smmu_dev_list[xring_pcie->port_num];
	struct device_node *np = dev_of_node(dev);
	int ret;
	int retry;
	const char *tbu_name;

	if (xring_pcie->smmu_inited == true) {
		dev_info(xring_pcie->dev, "smmu already power on");
		return 0;
	}

	ret = of_property_read_string(np, "smmu-tbu-name", &tbu_name);
	if (ret) {
		dev_err(dev, "Failed to parse tbu_name\n");
		return ret;
	}
	xring_pcie->tbu_name = devm_kstrdup(dev, tbu_name, GFP_KERNEL);

	for (retry = 0; retry <= SMMU_LINK_MAX_RETRIES; retry++) {
		ret = xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_ON);
		if (!ret)
			break;

		if (retry == SMMU_LINK_MAX_RETRIES) {
			dev_err(dev, "Failed to power on tcu\n");
			return ret;
		}

		usleep_range(1000, 1500);
	}

	for (retry = 0; retry <= SMMU_LINK_MAX_RETRIES; retry++) {
		ret = xring_smmu_tbu_ctrl(dev, xring_pcie->tbu_name, XRING_SMMU_TBU_POWER_ON);
		if (!ret)
			break;

		if (retry == SMMU_LINK_MAX_RETRIES) {
			dev_err(dev, "Failed to power on tbu\n");
			return ret;
		}

		usleep_range(1000, 1500);
	}

	xring_pcie->smmu_inited = true;

	return 0;
}

static int xring_pcie_smmu_deinit(struct xring_pcie *xring_pcie)
{
	struct device *dev = smmu_dev_list[xring_pcie->port_num];
	int ret;
	int retry;

	if (xring_pcie->smmu_inited == false) {
		dev_info(xring_pcie->dev, "smmu already power off");
		return 0;
	}

	for (retry = 0; retry <= SMMU_LINK_MAX_RETRIES; retry++) {
		ret = xring_smmu_tbu_ctrl(dev, xring_pcie->tbu_name, XRING_SMMU_TBU_POWER_OFF);
		if (!ret)
			break;

		if (retry == SMMU_LINK_MAX_RETRIES) {
			dev_err(dev, "%s poweroff failed!\n", xring_pcie->tbu_name);
			return ret;
		}

		usleep_range(1000, 1500);
	}

	for (retry = 0; retry <= SMMU_LINK_MAX_RETRIES; retry++) {
		ret = xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_OFF);
		if (!ret)
			break;

		if (retry == SMMU_LINK_MAX_RETRIES) {
			dev_err(dev, "tcu poweroff failed!\n");
			return ret;
		}

		usleep_range(1000, 1500);
	}

	devm_kfree(dev, xring_pcie->tbu_name);

	xring_pcie->smmu_inited = false;

	return 0;
}

static int xring_pcie_wait_for_phystatus(struct xring_pcie *xring_pcie)
{
	int retries;
	u32 reg;

	for (retries = 0; retries < PHY_WAIT_MAX_RETRIES; retries++) {
		reg = readl(xring_pcie->pci_ctrl + XR_PCIE_PHY_STATUS);
		if ((reg & XR_PCIE_PHYSTATUS_MASK) == (0x1 << XR_PCIE_PHYSTATUS_SHIFT)) {
			dev_info(xring_pcie->dev, "phy status is ready\n");
			return 0;
		}
		usleep_range(PHY_WAIT_USLEEP_MIN, PHY_WAIT_USLEEP_MAX);
	}

	dev_err(xring_pcie->dev, "phy status is not ready\n");

	return -ETIMEDOUT;
}

static void xring_pcie_report_link(struct dw_pcie *pci)
{
	u32 offset, val;

	offset = dw_pcie_find_capability(pci, PCI_CAP_ID_EXP);
	val = dw_pcie_readw_dbi(pci, offset + PCI_EXP_LNKSTA);

	dev_info(pci->dev, "PCIe Gen.%u x%u link up\n",
		 FIELD_GET(PCI_EXP_LNKSTA_CLS, val),
		 FIELD_GET(PCI_EXP_LNKSTA_NLW, val));
}

static int xring_pcie_start_link(struct dw_pcie *pci)
{
	struct xring_pcie *xring_pcie = to_xring_pcie(pci);
	u32 reg;
	int retries;
	int ret;

	ret = xring_pcie_wait_for_phystatus(xring_pcie);
	if (ret)
		goto err_phy;

	reg = readl(xring_pcie->pci_ctrl + XR_PCIE_SII_GENERAL_CORE_CTRL);
	reg |= (0x1 << XR_PCIE_APP_LTSSM_ENABLE_SHIFT);
	writel(reg, xring_pcie->pci_ctrl + XR_PCIE_SII_GENERAL_CORE_CTRL);

	dev_info(pci->dev, "RC app ltssm enable.\n");

	for (retries = 0; retries < XRING_LINK_WAIT_MAX_RETRIES; retries++) {
		if (dw_pcie_link_up(pci)) {
			xring_pcie_report_link(pci);
			return 0;
		}
		usleep_range(XRING_LINK_WAIT_USLEEP_MIN, XRING_LINK_WAIT_USLEEP_MAX);
	}

	dev_err(pci->dev, "Phy link never came up\n");

err_phy:
	dw_pcie_get_ltssm(pci);
	if (IS_ENABLED(CONFIG_XRING_PCIE_TEST))
		return 0;

	dw_pcie_stop_link(pci);

	return -ETIMEDOUT;
}

static void xring_pcie_dev_rst_assert(struct xring_pcie *xring_pcie)
{
	u32 reg;

	if (xring_pcie->perstn_gpio_en)
		gpio_set_value(xring_pcie->perstn_gpio, 0);
	else {
		reg = readl(xring_pcie->pci_ctrl + XR_PCIE_PERST_N_TO_EP);
		reg &= ~XR_PCIE_PERST_N_TO_EP_MASK;
		writel(reg, xring_pcie->pci_ctrl + XR_PCIE_PERST_N_TO_EP);
	}


	dev_info(xring_pcie->dev, "pcie perst_n to ep assert done\n");
}

static void xring_pcie_stop_link(struct dw_pcie *pci)
{
	struct xring_pcie *xring_pcie = to_xring_pcie(pci);
	u32 reg;

	if (!xring_pcie->insr)
		xring_pcie_dev_rst_assert(xring_pcie);

	reg = readl(xring_pcie->pci_ctrl + XR_PCIE_SII_GENERAL_CORE_CTRL);
	reg &= ~XR_PCIE_APP_LTSSM_ENABLE_MASK;
	writel(reg, xring_pcie->pci_ctrl + XR_PCIE_SII_GENERAL_CORE_CTRL);

	dev_info(pci->dev, "RC app ltssm disable.\n");
}

#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
static int xring_pcie_link_up(struct dw_pcie *pci)
#else
static bool xring_pcie_link_up(struct dw_pcie *pci)
#endif
{
	struct xring_pcie *xring_pcie = to_xring_pcie(pci);
	u32 debug_info_0, link_statu;

	debug_info_0 = readl(xring_pcie->pci_ctrl + XR_PCIE_SII_DEBUG_INFO_0);
	link_statu = readl(xring_pcie->pci_ctrl + XR_PCIE_SII_LINK_RST_OR_STATU);

	return (debug_info_0 & XR_PCIE_RDLH_LINK_UP_MASK) &&
		(link_statu & XR_PCIE_SMLH_LINK_UP_MASK);
}

static void set_num_lanes(struct dw_pcie *pci)
{
	struct xring_pcie *xring_pcie = to_xring_pcie(pci);
	u32 val = 0;

	/* Set the number of lanes */
	val = dw_pcie_readl_dbi(pci, PCIE_PORT_LINK_CONTROL);
	val &= ~PORT_LINK_MODE_MASK;
	switch (xring_pcie->num_lanes) {
	case 1:
		val |= PORT_LINK_MODE_1_LANES;
		break;
	case 2:
		val |= PORT_LINK_MODE_2_LANES;
		break;
	case 4:
		val |= PORT_LINK_MODE_4_LANES;
		break;
	case 8:
		val |= PORT_LINK_MODE_8_LANES;
		break;
	default:
		dev_err(pci->dev,
			"num-lanes %u: invalid value, use default value\n",
			xring_pcie->num_lanes);
		return;
	}
	dw_pcie_writel_dbi(pci, PCIE_PORT_LINK_CONTROL, val);

	/* Set link width speed control register */
	val = dw_pcie_readl_dbi(pci, PCIE_LINK_WIDTH_SPEED_CONTROL);
	val &= ~PORT_LOGIC_LINK_WIDTH_MASK;
	switch (xring_pcie->num_lanes) {
	case 1:
		val |= PORT_LOGIC_LINK_WIDTH_1_LANES;
		break;
	case 2:
		val |= PORT_LOGIC_LINK_WIDTH_2_LANES;
		break;
	case 4:
		val |= PORT_LOGIC_LINK_WIDTH_4_LANES;
		break;
	case 8:
		val |= PORT_LOGIC_LINK_WIDTH_8_LANES;
		break;
	}
	dw_pcie_writel_dbi(pci, PCIE_LINK_WIDTH_SPEED_CONTROL, val);

	val = dw_pcie_readl_dbi(pci, PCIE_DBI_LINK_CAPABILITY);
	val &= ~PCIE_DBI_LANE_WIDTH_MASK;
	val |= (xring_pcie->num_lanes << PCIE_DBI_LANE_WIDTH_SHIFT);
	dw_pcie_writel_dbi(pci, PCIE_DBI_LINK_CAPABILITY, val);
}

static enum dw_pcie_ltssm xring_pcie_get_ltssm(struct dw_pcie *pci)
{
	struct xring_pcie *xring_pcie = to_xring_pcie(pci);
	int offset;
	u32 reg;

	reg = readl(xring_pcie->pci_ctrl + XR_PCIE_SMLH_LTSSM_STATE);
	dev_info(xring_pcie->dev, "Current smlh_state: 0x%x\n", reg);

	offset = XR_PCIE_SMLH_LTSSM_STATE_1D;
	while (offset < XR_PCIE_SMLH_LTSSM_STATE_32D) {
		dev_info(xring_pcie->dev, "smlh_state: 0x%x:\t0x%08x\t0x%08x\t0x%08x\t0x%08x\n", offset,
			readl(xring_pcie->pci_ctrl + PCI_CTRL_REG_INDEX_0 + offset),
			readl(xring_pcie->pci_ctrl + PCI_CTRL_REG_INDEX_4 + offset),
			readl(xring_pcie->pci_ctrl + PCI_CTRL_REG_INDEX_8 + offset),
			readl(xring_pcie->pci_ctrl + PCI_CTRL_REG_INDEX_C + offset));
		offset += 16;
	}

	offset = XR_PCIE_TIMER_SMLH_LTSSM_1;
	while (offset < XR_PCIE_TIMER_SMLH_LTSSM_32) {
		dev_info(xring_pcie->dev, "timer of last 32 smlh_state: 0x%04x:\t0x%08x\t0x%08x\t0x%08x\t0x%08x\n", offset,
			readl(xring_pcie->pci_ctrl + PCI_CTRL_REG_INDEX_0 + offset),
			readl(xring_pcie->pci_ctrl + PCI_CTRL_REG_INDEX_4 + offset),
			readl(xring_pcie->pci_ctrl + PCI_CTRL_REG_INDEX_8 + offset),
			readl(xring_pcie->pci_ctrl + PCI_CTRL_REG_INDEX_C + offset));
		offset += 16;
	}

	offset = XR_PCIE_SMLH_LTSSM_FIRST_1D;
	while (offset < XR_PCIE_SMLH_LTSSM_FIRST_32D) {
		dev_info(xring_pcie->dev, "first 32 smlh_state: 0x%04x:\t0x%08x\t0x%08x\t0x%08x\t0x%08x\n", offset,
			readl(xring_pcie->pci_ctrl + PCI_CTRL_REG_INDEX_0 + offset),
			readl(xring_pcie->pci_ctrl + PCI_CTRL_REG_INDEX_4 + offset),
			readl(xring_pcie->pci_ctrl + PCI_CTRL_REG_INDEX_8 + offset),
			readl(xring_pcie->pci_ctrl + PCI_CTRL_REG_INDEX_C + offset));
		offset += 16;
	}

	return reg;
}

static const struct dw_pcie_ops xring_dw_pcie_ops = {
	.read_dbi = xring_pcie_read_apb32_to_dbi,
	.write_dbi = xring_pcie_write_apb32_to_dbi,
	.start_link = xring_pcie_start_link,
	.stop_link = xring_pcie_stop_link,
	.link_up = xring_pcie_link_up,
	.get_ltssm = xring_pcie_get_ltssm,
};

static int xring_pcie_get_sr_resource(struct xring_pcie *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	int ret = 0;

	xring_pcie->sr_data.sr_reg_list_len = of_property_count_elems_of_size(dev->of_node,
									"xring,sr_reg_list",
									sizeof(u32));

	ret = of_property_read_u32_array(dev->of_node,
						"xring,sr_reg_list",
						xring_pcie->sr_data.sr_reg_list,
						xring_pcie->sr_data.sr_reg_list_len);
	if (ret) {
		dev_err(dev, "Failed to read %d elements from xring,sr_reg_list: %d\n",
			xring_pcie->sr_data.sr_reg_list_len, ret);
		return ret;
	}
	xring_pcie->sr_data.sr_route_reg_len = of_property_count_elems_of_size(dev->of_node,
									"xring,route_data_address",
									sizeof(u32));
	ret = of_property_read_u32_array(dev->of_node,
						"xring,route_data_address",
						xring_pcie->sr_data.sr_route_reg_addr,
						xring_pcie->sr_data.sr_route_reg_len);
	if (ret) {
		dev_err(dev, "Failed to read %d elements from xring,route_data_address: %d\n",
			xring_pcie->sr_data.sr_route_reg_len, ret);
		return ret;
	}

	return ret;
}

static int xring_pcie_get_reg_resources(struct xring_pcie *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	struct platform_device *pdev = to_platform_device(dev);
	struct resource *res;

	xring_pcie->pci_ctrl = devm_platform_ioremap_resource_byname(pdev, "pci_ctrl");
	if (IS_ERR(xring_pcie->pci_ctrl))
		return PTR_ERR(xring_pcie->pci_ctrl);

	res = platform_get_resource_byname(pdev, IORESOURCE_MEM, "pci_crg");
	if (res) {
		xring_pcie->pci_crg = devm_ioremap(dev, res->start, resource_size(res));
		if (IS_ERR(xring_pcie->pci_crg))
			return PTR_ERR(xring_pcie->pci_crg);
	} else {
		dev_err(dev, "failed to get pci_crg resource\n");
		return -EINVAL;
	}

	if (xring_pcie->phy_reg_access) {
		res = platform_get_resource_byname(pdev, IORESOURCE_MEM, "pcie_phy");
		if (res) {
			xring_pcie->pcie_phy = devm_ioremap(dev, res->start, resource_size(res));
			if (IS_ERR(xring_pcie->pcie_phy))
				return PTR_ERR(xring_pcie->pcie_phy);
		} else {
			dev_err(dev, "failed to get pcie_phy resource\n");
			return -EINVAL;
		}
	}

	xring_pcie_get_sr_resource(xring_pcie);

	return 0;
}

static int xring_pcie_parse_crg_clk(struct xring_pcie *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	struct device_node *np = dev->of_node;
	struct pcie_clk_info *pcie_clk_info;
	int i;
	int ret = 0;

	xring_pcie->num_clks = of_property_count_strings(np, "clock-names");
	if (xring_pcie->num_clks <= 0) {
		dev_err(dev, "Invalid clk num:%d\n", xring_pcie->num_clks);
		return -EINVAL;
	}

	pcie_clk_info = devm_kzalloc(dev, sizeof(struct pcie_clk_info) * xring_pcie->num_clks, GFP_KERNEL);
	if (!pcie_clk_info)
		return -ENOMEM;

	xring_pcie->pcie_clk_info = pcie_clk_info;

	for (i = 0; i < xring_pcie->num_clks; i++) {
		ret = of_property_read_string_index(np, "clock-names",
					i, &pcie_clk_info[i].name);
		if (ret) {
			dev_err(dev, "Failed to read clock-names[%d]\n", i);
			return ret;
		}

		ret = of_property_read_u32_index(np, "clocks-freq", i, &pcie_clk_info[i].freq);
		if (ret) {
			dev_err(dev, "Failed to read clocks-freq[%d]\n", i);
			return ret;
		}

		pcie_clk_info[i].clk = devm_clk_get(dev, pcie_clk_info[i].name);
		if (IS_ERR(pcie_clk_info[i].clk)) {
			dev_err(dev, "Failed to get clk:%s\n", pcie_clk_info[i].name);
			return PTR_ERR(pcie_clk_info[i].clk);
		}
	}

	return 0;
}

static int xring_pcie_parse_crg_rst(struct xring_pcie *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	struct device_node *np = dev->of_node;
	struct crg_rst_info *crg_rst_info;
	int ret = 0;
	int i;

	xring_pcie->num_crg_rst = of_property_count_strings(np, "crg_rst_names");
	if (xring_pcie->num_crg_rst <= 0) {
		dev_err(dev, "Invalid crg rst num:%d\n", xring_pcie->num_crg_rst);
		return -EINVAL;
	}

	crg_rst_info = devm_kzalloc(dev, sizeof(struct crg_rst_info) * xring_pcie->num_crg_rst, GFP_KERNEL);
	if (!crg_rst_info)
		return -ENOMEM;

	xring_pcie->crg_rst_info = crg_rst_info;

	for (i = 0; i < xring_pcie->num_crg_rst; i++) {
		ret = of_property_read_string_index(np, "crg_rst_names", i, &crg_rst_info[i].name);
		if (ret) {
			dev_err(dev, "Failed to read crg_rst_names[%d]\n", i);
			return ret;
		}

		ret |= of_property_read_u32_index(np, "crg_rst_info",
					CRG_RST_INFO_LEN * i + CRG_RST_OFFSET, &crg_rst_info[i].offset);
		ret |= of_property_read_u32_index(np, "crg_rst_info",
					CRG_RST_INFO_LEN * i + CRG_RST_SHIFT, &crg_rst_info[i].shift);
		ret |= of_property_read_u32_index(np, "crg_rst_info",
					CRG_RST_INFO_LEN * i + CRG_RST_NEED_CLEAR, &crg_rst_info[i].need_clear);
		if (ret) {
			dev_err(dev, "Failed to read crg_rst_info[%d]\n", i);
			return ret;
		}
	}

	ret = of_property_read_u32_array(np, "hss2_powerup_n", xring_pcie->hss2_powerup_n, PWR_RST_INFO_LEN);
	if (ret)
		dev_err(dev, "Failed to parse hss2_powerup_n\n");

	return 0;
}

static int xring_pcie_check_feature_support(struct xring_pcie *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	struct device_node *np = dev->of_node;
	int ret;
	u32 val;

	ret = of_property_read_u32(np, "phy_reg_accessable", &val);
	xring_pcie->phy_reg_access = (ret == 0) ? (!!val) : false;
	dev_dbg(dev, "phy_reg_access:%d\n", xring_pcie->phy_reg_access);

	ret = of_property_read_u32(np, "mem_sd_disable", &val);
	xring_pcie->mem_sd_disable = (ret == 0) ? (!!val) : false;
	dev_dbg(dev, "mem_sd_disable:%d\n", xring_pcie->mem_sd_disable);

	ret = of_property_read_u32(np, "smmu_bypass", &val);
	xring_pcie->smmu_bypass = (ret == 0) ? (!!val) : false;
	dev_dbg(dev, "smmu_bypass:%d\n", xring_pcie->smmu_bypass);

	ret = of_property_read_u32(np, "phy_firmware_upd", &val);
	xring_pcie->phy_firmware_upd = (ret == 0) ? (!!val) : false;
	dev_dbg(dev, "phy_firmware_upd:%d\n", xring_pcie->phy_firmware_upd);

	ret = of_property_read_u32(np, "used_ctrl1", &val);
	xring_pcie->used_ctrl1 = (ret == 0) ? (!!val) : false;
	dev_dbg(dev, "used_ctrl1: %d\n", xring_pcie->used_ctrl1);

	ret = of_property_read_u32(np, "aux_always_on", &val);
	xring_pcie->aux_always_on = (ret == 0) ? (!!val) : false;
	dev_dbg(dev, "aux_always_on: %d\n", xring_pcie->aux_always_on);

	ret = of_property_read_string(np, "resistor_connection", &xring_pcie->resistor_connection);
	if (ret)
		dev_err(dev, "failed to get resistor_connection, use default config: series\n");
	return 0;
}

static int xring_pcie_get_resources(struct xring_pcie *xring_pcie, struct platform_device *pdev)
{
	struct device *dev = xring_pcie->dev;
	struct device_node *np = dev->of_node;
	const char *tbu_bypass_name;
	int ret;

	ret = xring_pcie_check_feature_support(xring_pcie);
	if (ret)
		return ret;

	if (device_property_present(dev, "power-supply")) {
		xring_pcie->pwr_supply = devm_regulator_get(dev, "power");
		if (IS_ERR(xring_pcie->pwr_supply)) {
			dev_err(dev, "get power-supply failed(%ld)\n", PTR_ERR(xring_pcie->pwr_supply));
			return PTR_ERR(xring_pcie->pwr_supply);
		}
	}

	ret = xring_pcie_get_reg_resources(xring_pcie);
	if (ret)
		return ret;

	ret = device_property_read_u32(dev, "reset-assert-ms", &xring_pcie->rst_intrvl);
	if (ret)
		xring_pcie->rst_intrvl = RESET_INTERVAL_MS;

	ret = xring_pcie_parse_crg_clk(xring_pcie);
	if (ret)
		return ret;

	ret = xring_pcie_parse_crg_rst(xring_pcie);
	if (ret)
		return ret;

	ret = of_reserved_mem_device_init(&pdev->dev);
	if (ret)
		dev_err(dev, "Failed to parse reserved mem. Alloc 32-bit msi-data may fail\n");

	ret = of_property_read_u32(np, "num-lanes", &xring_pcie->num_lanes);
	if (ret)
		dev_info(dev, "num-lanes not specified\n");

	if (num_lanes)
		xring_pcie->num_lanes = num_lanes;

	dev_info(dev, "num-lanes:%d\n", xring_pcie->num_lanes);

	if (xring_pcie->smmu_bypass) {
		ret = of_property_read_string(np, "tbu_bypass_name", &tbu_bypass_name);
		if (ret) {
			dev_err(dev, "failed to get tbu_bypass_name\n");
			return ret;
		}

		xring_pcie->tbu_bypass_name = devm_kstrdup(dev, tbu_bypass_name, GFP_KERNEL);
	}

	xring_pcie->perstn_gpio_en = of_property_read_bool(np, "perstn-gpio-enabled");

	if (xring_pcie->perstn_gpio_en) {
		xring_pcie->perstn_gpio = of_get_named_gpio(np, "perstn-gpios", 0);
		if (xring_pcie->perstn_gpio < 0) {
			dev_err(dev, "invalid perstn-gpio\n");
			return -EINVAL;
		}

		ret = gpio_direction_output(xring_pcie->perstn_gpio, 0);
		if (ret < 0)
			dev_err(xring_pcie->pci->dev, "gpio_direction_output failed:%d\n", ret);
	}

	return 0;
}

static int xring_pcie_clk_enable(struct xring_pcie *xring_pcie)
{
	int i, j, ret;

	for (i = 0; i < xring_pcie->num_clks; i++) {
		if ((strcasecmp(xring_pcie->pcie_clk_info[i].name, "clk_pcie_phy1_fw") == 0)
			 && (xring_pcie->num_lanes != 2))
			continue;

		if (strcasecmp(xring_pcie->pcie_clk_info[i].name, "clk_pcie_pll") == 0)
			continue;

		ret = clk_prepare_enable(xring_pcie->pcie_clk_info[i].clk);
		if (ret) {
			dev_err(xring_pcie->dev, "Failed to enable clk:%s\n", xring_pcie->pcie_clk_info[i].name);
			for (j = 0; j < i; j++)
				clk_disable_unprepare(xring_pcie->pcie_clk_info[j].clk);

			return ret;
		}
	}

	dev_info(xring_pcie->dev, "pcie clk enable.\n");

	return 0;
}

static void xring_pcie_clk_disable(struct xring_pcie *xring_pcie)
{
	int i;

	for (i = 0; i < xring_pcie->num_clks; i++) {
		if ((strcasecmp(xring_pcie->pcie_clk_info[i].name, "clk_pcie_phy1_fw") == 0)
		 && (xring_pcie->num_lanes != 2))
			continue;

		if (strcasecmp(xring_pcie->pcie_clk_info[i].name, "clk_pcie_pll") == 0)
			continue;

		clk_disable_unprepare(xring_pcie->pcie_clk_info[i].clk);
	}

	dev_info(xring_pcie->dev, "pcie clk disable.\n");
}

static int xring_pcie_clk_set_rate(struct xring_pcie *xring_pcie)
{
	int i, ret;

	for (i = 0; i < xring_pcie->num_clks; i++) {
		if ((strcasecmp(xring_pcie->pcie_clk_info[i].name, "clk_pcie_phy1_fw") == 0)
			 && (xring_pcie->num_lanes != 2))
			continue;

		if (!xring_pcie->pcie_clk_info[i].freq)
			continue;

		ret = clk_set_rate(xring_pcie->pcie_clk_info[i].clk, xring_pcie->pcie_clk_info[i].freq);
		if (ret) {
			dev_err(xring_pcie->dev, "Failed to set clk:%s rate:%d\n",
				xring_pcie->pcie_clk_info[i].name, xring_pcie->pcie_clk_info[i].freq);
			return ret;
		}
	}

	return 0;
}

static void xring_pcie_crg_rst_init(struct xring_pcie *xring_pcie)
{
	int i;

	for (i = 0; i < xring_pcie->num_crg_rst; i++)
		writel((0x1 << xring_pcie->crg_rst_info[i].shift),
			xring_pcie->pci_crg + xring_pcie->crg_rst_info[i].offset);

	dev_info(xring_pcie->dev, "pcie CRG rst init.\n");
}

static void xring_pcie_crg_rst_deinit(struct xring_pcie *xring_pcie)
{
	int i;

	for (i = 0; i < xring_pcie->num_crg_rst; i++) {
		if (xring_pcie->crg_rst_info[i].need_clear) {
			if ((strcasecmp(xring_pcie->crg_rst_info[i].name, "hss2_aux_n") == 0)
			 && xring_pcie->aux_always_on)
				continue;

			writel((0x1 << xring_pcie->crg_rst_info[i].shift),
				xring_pcie->pci_crg + xring_pcie->crg_rst_info[i].offset + 0x4);
		}
	}

	dev_info(xring_pcie->dev, "pcie CRG rst deinit.\n");
}

static int xring_pcie_diffbuff_powerdown(int id)
{
	void __iomem *pcie_eth_sctrl;
	u32 val;

	if (id >= ARRAY_SIZE(xr_pcie_diffbuf_cfg)) {
		pr_err("port_num = %d is out of range\n", id);
		return -EINVAL;
	}

	pcie_eth_sctrl = ioremap(PCIE_ETH_SYS_SCTRL_BASE, PCIE_ETH_SYS_SCTRL_SIZE);
	if (!pcie_eth_sctrl) {
		pr_err("ioremap pcie_eth_sctrl failed\n");
		return -ENOMEM;
	}

	val = readl(pcie_eth_sctrl + xr_pcie_diffbuf_cfg[id]);
	val |= 0x1 << xr_pcie_diffbuf_pull_down_en_shift[id];
	val |= 0x1 << PCIE_DIFFBUF_PULL_DOWN_VAL_SHIFT;
	writel(val, pcie_eth_sctrl + xr_pcie_diffbuf_cfg[id]);

	iounmap(pcie_eth_sctrl);

	return 0;
}

static int xring_pcie_pma_powerup(int phy_id)
{
	void __iomem *pcie_phy_pma;
	u32 val;

	pcie_phy_pma = ioremap(xr_pcie_sub_phy_ext_base[phy_id/2], ACPU_PHY01_EXT_SIZE);

	val = readl(pcie_phy_pma + XR_PCIE_PHY_PMA_PWR_EN);

	if (phy_id % 2 == 0)
		val &= ~(0x1 << XR_PCIE_PHY0_PMA_PWR_EN_SHIFT);
	else
		val &= ~(0x1 << XR_PCIE_PHY1_PMA_PWR_EN_SHIFT);

	writel(val, pcie_phy_pma + XR_PCIE_PHY_PMA_PWR_EN);

	return 0;
}

static void xring_pcie_pma_powerdown(int phy_id)
{
	void __iomem *pcie_phy_pma;
	u32 val;

	pcie_phy_pma = ioremap(xr_pcie_sub_phy_ext_base[phy_id/2], ACPU_PHY01_EXT_SIZE);

	val = readl(pcie_phy_pma + XR_PCIE_PHY_PMA_PWR_EN);

	if (phy_id % 2 == 0)
		val |= (0x1 << XR_PCIE_PHY0_PMA_PWR_EN_SHIFT);
	else
		val |= (0x1 << XR_PCIE_PHY1_PMA_PWR_EN_SHIFT);

	writel(val, pcie_phy_pma + XR_PCIE_PHY_PMA_PWR_EN);

	iounmap(pcie_phy_pma);
}

static int xring_pcie_crg_init(struct xring_pcie *xring_pcie)
{
	int ret;

	if (xring_pcie->pwr_supply) {
		ret = regulator_enable(xring_pcie->pwr_supply);
		if (ret) {
			dev_err(xring_pcie->dev, "Failed to enable power supply\n");
			return ret;
		}
	}

	xring_pcie_crg_rst_init(xring_pcie);

	ret = xring_pcie_clk_enable(xring_pcie);
	if (ret)
		return ret;

	ret = xring_pcie_clk_set_rate(xring_pcie);
	if (ret) {
		xring_pcie_clk_disable(xring_pcie);
		return ret;
	}

	return 0;
}

static int xring_pcie_crg_deinit(struct xring_pcie *xring_pcie)
{
	xring_pcie_clk_disable(xring_pcie);
	xring_pcie_crg_rst_deinit(xring_pcie);

	if (xring_pcie->pwr_supply)
		regulator_disable(xring_pcie->pwr_supply);

	return 0;
}

static int xring_pcie_rd_own_conf(struct pci_bus *bus, unsigned int devfn,
					int where, int size, u32 *val)
{
	struct dw_pcie *pci = to_dw_pcie_from_pp(bus->sysdata);

	if (PCI_SLOT(devfn))
		return PCIBIOS_DEVICE_NOT_FOUND;

	*val = dw_pcie_read_dbi(pci, where, size);
	return PCIBIOS_SUCCESSFUL;
}

static int xring_pcie_wr_own_conf(struct pci_bus *bus, unsigned int devfn,
					int where, int size, u32 val)
{
	struct dw_pcie *pci = to_dw_pcie_from_pp(bus->sysdata);

	if (PCI_SLOT(devfn))
		return PCIBIOS_DEVICE_NOT_FOUND;

	dw_pcie_write_dbi(pci, where, size, val);
	return PCIBIOS_SUCCESSFUL;
}

static struct pci_ops xring_pcie_ops = {
	.map_bus = dw_pcie_own_conf_map_bus,
	.read = xring_pcie_rd_own_conf,
	.write = xring_pcie_wr_own_conf,
};

static void xring_pcie_rc_rst_assert(struct xring_pcie *xring_pcie)
{
	u32 reg;

	reg = readl(xring_pcie->pci_ctrl + XR_PCIE_PERST_N_OVERRIDE);
	reg &= ~XR_PCIE_PERST_N_SRC_OVER_MASK;
	writel(reg, xring_pcie->pci_ctrl + XR_PCIE_PERST_N_OVERRIDE);

	dev_info(xring_pcie->dev, "pcie perst_n assert done\n");
}

static void xring_pcie_rc_rst_deassert(struct xring_pcie *xring_pcie)
{
	u32 reg;

	reg = readl(xring_pcie->pci_ctrl + XR_PCIE_PERST_N_OVERRIDE);
	reg |= (0x1 << XR_PCIE_PERST_N_SRC_OVER_SHIFT);
	writel(reg, xring_pcie->pci_ctrl + XR_PCIE_PERST_N_OVERRIDE);

	dev_info(xring_pcie->dev, "pcie perst_n deassert done\n");
}

static void xring_pcie_dev_rst_deassert(struct xring_pcie *xring_pcie)
{
	u32 reg;

	if (xring_pcie->perstn_gpio_en)
		gpio_set_value(xring_pcie->perstn_gpio, 1);
	else {
		reg = readl(xring_pcie->pci_ctrl + XR_PCIE_PERST_N_TO_EP);
		reg |= (0x1 << XR_PCIE_PERST_N_TO_EP_SHIFT);
		writel(reg, xring_pcie->pci_ctrl + XR_PCIE_PERST_N_TO_EP);
	}

	dev_info(xring_pcie->dev, "pcie perst_n to ep deassert done\n");
}

static void xring_pcie_dis_l1ss_cap(struct dw_pcie_rp *pp)
{
	struct dw_pcie *pci = to_dw_pcie_from_pp(pp);
	struct device *dev = pci->dev;
	int offset;
	u32 val;

	offset = dw_pcie_find_ext_capability(pci, PCI_EXT_CAP_ID_L1SS);

	val = dw_pcie_readl_dbi(pci, offset + PCI_L1SS_CTL1);
	val &= ~(PCI_L1SS_CTL1_ASPM_L1_1 | PCI_L1SS_CTL1_ASPM_L1_2);
	dw_pcie_writel_dbi(pci, offset + PCI_L1SS_CTL1, val);

	val = dw_pcie_readl_dbi(pci, offset + PCI_L1SS_CAP);
	val &= ~(ASPM_CAP_L1_SS_PCIPM | ASPM_CAP_L1_SS);
	dw_pcie_writel_dbi(pci, offset + PCI_L1SS_CAP, val);

	dev_info(dev, "aspm l1 substates disable\n");
}

static void xring_pcie_enable_l12_cap(struct dw_pcie_rp *pp)
{
	struct dw_pcie *pci = to_dw_pcie_from_pp(pp);
	struct device *dev = pci->dev;
	int offset;
	u32 val;

	offset = dw_pcie_find_ext_capability(pci, PCI_EXT_CAP_ID_L1SS);

	val = dw_pcie_readl_dbi(pci, offset + PCI_L1SS_CTL1);
	val |= PCI_L1SS_CTL1_ASPM_L1_2;
	dw_pcie_writel_dbi(pci, offset + PCI_L1SS_CTL1, val);

	val = dw_pcie_readl_dbi(pci, offset + PCI_L1SS_CAP);
	val |= (ASPM_CAP_L1_2_PCIPM | ASPM_CAP_L1_2);
	dw_pcie_writel_dbi(pci, offset + PCI_L1SS_CAP, val);

	dev_info(dev, "aspm l1.2 substates enabled\n");
}

static void xring_pcie_enable_l1ss_cap(struct dw_pcie_rp *pp)
{
	struct dw_pcie *pci = to_dw_pcie_from_pp(pp);
	struct device *dev = pci->dev;
	int offset;
	u32 val;

	offset = dw_pcie_find_ext_capability(pci, PCI_EXT_CAP_ID_L1SS);

	val = dw_pcie_readl_dbi(pci, offset + PCI_L1SS_CTL1);
	val |= (PCI_L1SS_CTL1_ASPM_L1_1 | PCI_L1SS_CTL1_ASPM_L1_2);
	dw_pcie_writel_dbi(pci, offset + PCI_L1SS_CTL1, val);

	val = dw_pcie_readl_dbi(pci, offset + PCI_L1SS_CAP);
	val |= (ASPM_CAP_L1_SS_PCIPM | ASPM_CAP_L1_SS);
	dw_pcie_writel_dbi(pci, offset + PCI_L1SS_CAP, val);

	dev_info(dev, "aspm l1 substates enabled\n");
}

static void xring_pcie_dis_aspm_cap(struct dw_pcie_rp *pp)
{
	struct dw_pcie *pci = to_dw_pcie_from_pp(pp);
	struct device *dev = pci->dev;
	int offset;
	u32 val;

	xring_pcie_dis_l1ss_cap(pp);

	offset = dw_pcie_find_capability(pci, PCI_CAP_ID_EXP);
	val = dw_pcie_readl_dbi(pci, offset + PCI_EXP_LNKCAP);
	val &= ~PCI_EXP_LNKCAP_ASPMS;
	dw_pcie_writel_dbi(pci, offset + PCI_EXP_LNKCAP, val);

	dev_info(dev, "aspm disable\n");
}

static void xring_pcie_timeout_cfg(struct xring_pcie *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	u32 axi_slv_timeout, apb_timeout;
	u32 axi_slv_clk_rate, apb_clk_rate;
	int ret;

	ret = device_property_read_u32(dev, "axi_slv_clk_rate", &axi_slv_clk_rate);
	if (ret)
		axi_slv_clk_rate = AXI_SLV_CLK_RATE_KHZ;

	ret = device_property_read_u32(dev, "axi_slv_timeout", &axi_slv_timeout);
	if (ret)
		axi_slv_timeout = AXI_SLV_TIMEOUT_MS;

	writel(axi_slv_clk_rate * axi_slv_timeout, xring_pcie->pci_ctrl + XR_PCIE_AXI_SLV_TIMEOUT_CFG);
	dev_dbg(xring_pcie->dev, "axi slv timeout cfg: %d ms, axi_slv_clk_rate:%d kHz\n",
		axi_slv_timeout, axi_slv_clk_rate);

	ret = device_property_read_u32(dev, "apb_clk_rate", &apb_clk_rate);
	if (ret)
		apb_clk_rate = APB_CLK_RATE_KHZ;

	ret = device_property_read_u32(dev, "apb_timeout", &apb_timeout);
	if (ret)
		apb_timeout = APB_TIMEOUT_MS;

	writel(apb_clk_rate * apb_timeout, xring_pcie->pci_ctrl + XR_PCIE_SC_APB_TIMEOUT_CFG);
	dev_dbg(xring_pcie->dev, "apb timeout cfg: %d ms, apb_clk_rate:%d kHz\n",
		apb_timeout, apb_clk_rate);
}

static int xring_pcie_smmu_sid_init(struct xring_pcie *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	void __iomem *base;
	u32 sid, sid_size;
	int i;
	int ret = 0;
	u32 ssid = 0;

	ret |= device_property_read_u32(dev, "smmu_sid", &sid);
	ret |= device_property_read_u32(dev, "smmu_sid_size", &sid_size);
	if (ret)
		return -EINVAL;

	ret = device_property_read_u32(dev, "smmu_ssid", &ssid);
	if (ret)
		dev_dbg(dev, "ssid is not used");

	if (xring_pcie->port_num >= ARRAY_SIZE(xr_pcie_smmu_sid_offset)) {
		dev_err(xring_pcie->dev, "port_num = %d is out of range\n", xring_pcie->port_num);
		return -EINVAL;
	}

	if (xring_pcie->port_num != XRING_PCIE_PORT_4)
		base = devm_ioremap(dev, HSS2_SCTRL_BASE, HSS2_SCTRL_SIZE);
	else
		base = devm_ioremap(dev, PCIE_ETH_SYS_SCTRL_BASE, PCIE_ETH_SYS_SCTRL_SIZE);

	if (!base) {
		dev_err(dev, "failed to map hss2_sctrl/pcie_eth_sctrl\n");
		return -ENOMEM;
	}

	for (i = 0; i < sid_size; i++)
		writel(sid, base + xr_pcie_smmu_sid_offset[xring_pcie->port_num] + i * 4);

	if (ssid)
		writel(PCIE_SMMU_SSID(ssid), base + xr_pcie_smmu_ssid_offset[xring_pcie->port_num]);

	devm_iounmap(dev, base);

	dev_dbg(xring_pcie->dev, "smmu sid init: %d\n", sid);

	return 0;
}

static int xring_pcie_set_qos(struct xring_pcie *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	void __iomem *base;
	u32 val;
	u32 reg;
	int ret;

	base = devm_ioremap(dev, xr_pcie_tpc_base[xring_pcie->port_num], PCIE_TPC_SIZE);
	if (!base) {
		dev_err(dev, "failed to map tpc base\n");
		return -ENOMEM;
	}

	val = readl(base + PCIE_TPC_ASYNC);
	if (val & (1 << PCIE_WR_CFG_DONE_SHIFT)) {
		dev_err(dev, "pcie set qos failed: wr_cfg_done is not done\n");
		return -EINVAL;
	}

	/* set ost */
	val = readl(base + PCIE_TPC_CFG_0);
	val = (val & ~PCIE_TPC_COUNT_AW_MASK) | (1 << PCIE_TPC_COUNT_AW_SHIFT);
	writel(val, base + PCIE_TPC_CFG_0);

	val = readl(base + PCIE_TPC_CFG_0);
	val |= 1 << PCIE_TPC_COUNT_AW_EN;
	writel(val, base + PCIE_TPC_CFG_0);

	/* set qos */
	writel(PCIE_QOS_VALUE, base + PCIE_TPC_CFG_7);
	writel(PCIE_QOS_VALUE, base + PCIE_TPC_CFG_8);

	val = readl(base + PCIE_TPC_ASYNC);
	val |= 1 << PCIE_WR_CFG_EN_SHIFT;
	writel(val, base + PCIE_TPC_ASYNC);

	ret = readl_poll_timeout(base + PCIE_TPC_ASYNC,
		reg, reg & (1 << PCIE_WR_CFG_DONE_SHIFT), 1, 100);
	if (ret) {
		dev_err(dev, "pcie set qos failed: poll wr_cfg_done is not done\n");
		return ret;
	}

	val = readl(base + PCIE_TPC_ASYNC);
	val &= ~(1 << PCIE_WR_CFG_EN_SHIFT);
	writel(val, base + PCIE_TPC_ASYNC);

	devm_iounmap(dev, base);

	dev_dbg(dev, "pcie set qos done\n");

	return 0;
}

static int xring_pcie_tbu_bypass(struct xring_pcie *xring_pcie, bool enable)
{
	struct device *dev = xring_pcie->dev;
	void __iomem *base;

	if (xring_pcie->port_num != XRING_PCIE_PORT_4)
		base = devm_ioremap(dev, ACPU_HSS2_SMMU_CTRL, ACPU_HSS2_SMMU_CTRL_SIZE);
	else
		base = devm_ioremap(dev, ACPU_PCIE_ETH_SMMU_SCTRL, ACPU_PCIE_ETH_SMMU_SCTRL_SIZE);

	if (!base) {
		dev_err(dev, "failed to map hss2_smmu/pcie_eth_smmu_sctrl\n");
		return -ENOMEM;
	}

	if (enable)
		writel(1, base + xr_pcie_smmu_tbu_bypass[xring_pcie->port_num]);
	else
		writel(0, base + xr_pcie_smmu_tbu_bypass[xring_pcie->port_num]);

	devm_iounmap(dev, base);

	dev_info(dev, "pcie tbu bypass: %d\n", enable);

	return 0;
}

static void xring_pcie_phy_pg_mode_cfg(struct xring_pcie *xring_pcie)
{
	u32 reg;

	reg = readl(xring_pcie->pcie_phy + PCIE_PHY_PHY_MISC_CFG);
	if (xring_pcie->num_lanes == 2) {
		reg |= 1 << PCIE_PHY_PHY_MISC_CFG_PG0_MODE_EN_SHIFT;
		reg |= 1 << PCIE_PHY_PHY_MISC_CFG_PG1_MODE_EN_SHIFT;
	} else {
		if (xring_pcie->port_num % 2)
			reg |= 1 << PCIE_PHY_PHY_MISC_CFG_PG1_MODE_EN_SHIFT;
		else
			reg |= 1 << PCIE_PHY_PHY_MISC_CFG_PG0_MODE_EN_SHIFT;
	}

	writel(reg, xring_pcie->pcie_phy + PCIE_PHY_PHY_MISC_CFG);
}

static void xring_pcie_l12_doze_en(struct xring_pcie *xring_pcie)
{
	u32 reg;

	writel(0, xring_pcie->pci_ctrl + PCIE_CTRL_MASK_L12_DOZE);

	reg = readl(xring_pcie->pci_ctrl + PCIE_CTRL_APP_DOZE12_EN);
	reg |= 1 << PCIE_CTRL_APP_DOZE12_EN_APP_DOZE1_EN_SHIFT;
	writel(reg, xring_pcie->pci_ctrl + PCIE_CTRL_APP_DOZE12_EN);
}

static void xring_pcie_mask_app_msi(struct xring_pcie *xring_pcie)
{
	writel(APP_MSI_MASK_VAL, xring_pcie->pci_ctrl + PCIE_CTRL_APP_MSI_MASK);
}

static void xring_pcie_enable_autofs(struct xring_pcie *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	void __iomem *base;
	int port = xring_pcie->port_num;

	if (port == 4)
		base = devm_ioremap(dev, ACPU_HSS2_CRG, ACPU_HSS2_CRG_SIZE);
	else
		base = xring_pcie->pci_crg;
	if (!base) {
		dev_err(dev, "failed to map hss2_smmu/pcie_eth_smmu_sctrl\n");
		return;
	}

	writel(1 << AUTOFS_DOZE_REQ_AXI_BYPASS_SHIFT,
		base + PCIE0_AUTOFS_CTRL0 + port * AUTOFS_BLOCK_SIZE);
	writel(PCIE_AUTOFS_CTRL1_VAL,
		base + PCIE0_AUTOFS_CTRL1 + port * AUTOFS_BLOCK_SIZE);
	writel(PCIE_AUTOFS_CTRL1_VAL | (1 << AUTOFS_EN_SHIFT),
		base + PCIE0_AUTOFS_CTRL1 + port * AUTOFS_BLOCK_SIZE);

	if (port == 4)
		devm_iounmap(dev, base);

	dev_dbg(dev, "pcie autofs init done\n");
}

static int xring_pcie_rc_init(struct dw_pcie_rp *pp)
{
	struct dw_pcie *pci = to_dw_pcie_from_pp(pp);
	struct xring_pcie *xring_pcie = to_xring_pcie(pci);
	struct device *dev = xring_pcie->dev;
	struct device_node *np = dev->of_node;
	int reg;

	/* Dynamically modifying the number of lanes when insmod */
	if (xring_pcie->num_lanes)
		pci->num_lanes = num_lanes;

	pp->bridge->ops = &xring_pcie_ops;

	xring_pcie_timeout_cfg(xring_pcie);
	xring_pcie_smmu_sid_init(xring_pcie);

	if (smmu_dev_list[xring_pcie->port_num])
		xring_pcie_smmu_init(xring_pcie);

	if (xring_pcie->smmu_bypass)
		xring_pcie_tbu_bypass(xring_pcie, XR_PCIE_SMMU_BYPASS_ENABLE);

	/* set elastic buff half full mode */
	reg = dw_pcie_readl_dbi(pci, LANE_SKEW_OFF);
	reg &= ~ELASTIC_BUFFER_MODE;
	dw_pcie_writel_dbi(pci, LANE_SKEW_OFF, reg);

	dw_pcie_dbi_ro_wr_en(pci);

	if (!of_property_read_u32(np, "device-vendor-id", &xring_pcie->device_vendor_id))
		dw_pcie_writel_dbi(pci, PCI_VENDOR_ID, xring_pcie->device_vendor_id);

	/* set axcache as 0 */
	reg = dw_pcie_readl_dbi(pci, COHERENCY_CONTROL_3_OFF);
	reg |= CFG_MSTER_AWCACHE_MODE_MASK;
	dw_pcie_writel_dbi(pci, COHERENCY_CONTROL_3_OFF, reg);

	/* set aux clk rate */
	reg = dw_pcie_readl_dbi(pci, AUX_CLK_FREQ_OFF);
	reg &= ~AUX_CLK_FREQ_MASK;
	reg |= AUX_CLK_FREQ;
	dw_pcie_writel_dbi(pci, AUX_CLK_FREQ_OFF, reg);

	/* Enable as 0xFFFF0001 response for CRS */
	reg = dw_pcie_readl_dbi(pci, AMBA_ERROR_RESPONSE_DEFAULT_OFF);
	reg &= ~AMBA_ERROR_RESPONSE_CRS_MASK;
	reg |= (AMBA_ERROR_RESPONSE_CRS_OKAY_FFFF0001 <<
		AMBA_ERROR_RESPONSE_CRS_BIT);
	dw_pcie_writel_dbi(pci, AMBA_ERROR_RESPONSE_DEFAULT_OFF, reg);

	if (of_property_read_bool(np, "aspm-disable"))
		xring_pcie_dis_aspm_cap(pp);
	else if (!of_property_read_bool(np, "l1ss-disable")) {
		if (of_property_read_bool(np, "l11-disable"))
			xring_pcie_enable_l12_cap(pp);
		else
			xring_pcie_enable_l1ss_cap(pp);
	}

	set_num_lanes(pci);

	dw_pcie_dbi_ro_wr_dis(pci);

	xring_pcie_l12_doze_en(xring_pcie);

	xring_pcie_set_qos(xring_pcie);

	xring_pcie_mask_app_msi(xring_pcie);

	xring_pcie_enable_autofs(xring_pcie);

	return 0;
}

static void xring_pcie_rc_deinit(struct dw_pcie_rp *pp)
{
	struct dw_pcie *pci = to_dw_pcie_from_pp(pp);
	struct xring_pcie *xring_pcie = to_xring_pcie(pci);

	xring_pcie_rc_rst_assert(xring_pcie);
}

static const struct dw_pcie_host_ops xring_pcie_host_ops = {
#if KERNEL_VERSION(6, 12, 0) <= LINUX_VERSION_CODE
	.init = xring_pcie_rc_init,
	.deinit = xring_pcie_rc_deinit
#else
	.host_init =		xring_pcie_rc_init,
	.host_deinit =		xring_pcie_rc_deinit,
#endif
};

static void xring_pcie_powerup_rst_deassert(struct xring_pcie *xring_pcie)
{
	writel((0x1 << xring_pcie->hss2_powerup_n[1]),
		xring_pcie->pci_crg + xring_pcie->hss2_powerup_n[0]);

	dev_info(xring_pcie->dev, "pcie powerup_n deassert\n");
}

static void xring_pcie_powerup_rst_assert(struct xring_pcie *xring_pcie)
{
	writel((0x1 << xring_pcie->hss2_powerup_n[1]),
		xring_pcie->pci_crg + xring_pcie->hss2_powerup_n[0] + 0x4);

	dev_info(xring_pcie->dev, "pcie powerup_n assert\n");
}

static void xring_pcie_enable_repeat_clk(struct xring_pcie *xring_pcie)
{
	u32 val;

	writel(1, xring_pcie->pcie_phy + XR_PCIE_PHY_REPEAT_CLK);

	val = readl(xring_pcie->pcie_phy + XR_PCIE_PHY_MISC_CFG1);
	val |= 0x1 << XR_PCIE_PHY0_REF_REPEAT_CLK_EN_SHIFT;
	writel(val, xring_pcie->pcie_phy + XR_PCIE_PHY_MISC_CFG1);
}

static int xring_pcie_phy_x2_rst_deassert(struct xring_pcie *xring_pcie)
{
	u32 reg;
	u32 val;
	int ret;

	xring_pcie_enable_repeat_clk(xring_pcie);

	val = readl(xring_pcie->pcie_phy + XR_PCIE_PHY_RESET_OVRD_VAL);
	val |= (0x1 << XR_PCIE_PHY1_RESET_OVRD_VAL_SHIFT);
	writel(val, xring_pcie->pcie_phy + XR_PCIE_PHY_RESET_OVRD_VAL);

	val = readl(xring_pcie->pcie_phy + XR_PCIE_PHY_RESET_OVRD_EN);
	val |= 0x1 << XR_PCIE_PHY1_RESET_OVRD_EN_SHIFT;
	writel(val, xring_pcie->pcie_phy + XR_PCIE_PHY_RESET_OVRD_EN);

	xring_pcie_powerup_rst_deassert(xring_pcie);

	ret = readl_poll_timeout(xring_pcie->pcie_phy + XR_PCIE_PHY_REPEAT_CLK_LOCK,
			reg, reg, 1, REPEAT_CLK_LOCK_WAIT_MAX);
	if (ret) {
		dev_err(xring_pcie->dev, "repeat clk lock failed, ret = %d\n", ret);
		return ret;
	}

	val = readl(xring_pcie->pcie_phy + XR_PCIE_PHY_RESET_OVRD_VAL);
	val &= ~(0x1 << XR_PCIE_PHY1_RESET_OVRD_VAL_SHIFT);
	writel(val, xring_pcie->pcie_phy + XR_PCIE_PHY_RESET_OVRD_VAL);

	dev_info(xring_pcie->dev, "phy reset deassert done");

	return 0;
}

static int xring_pcie_mem_sdds_disable(struct xring_pcie *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	void __iomem *pctrl;
	u32 reg;
	u32 status_mask;
	int ret;

	if (xring_pcie->port_num >= ARRAY_SIZE(xr_pcie_mem_sd_shift)) {
		dev_err(xring_pcie->dev, "port_num = %d is out of range\n", xring_pcie->port_num);
		return -EINVAL;
	}

	pctrl = devm_ioremap(dev, PERI_PCTRL_BASE, PERI_PCTRL_SIZE);
	if (!pctrl) {
		dev_err(dev, "ioremap peri pctrl failed\n");
		return -ENOMEM;
	}

	if (xring_pcie->num_lanes == 2 && xring_pcie->port_num != XRING_PCIE_PORT_4) {
		writel(0x1 << (xr_pcie_mem_sd_shift[xring_pcie->port_num] + 16), pctrl + XR_PCIE_MEM_LGROUP);
		writel(0x1 << (xr_pcie_mem_ds_shift[xring_pcie->port_num] + 16), pctrl + XR_PCIE_MEM_LGROUP);
		writel(0x1 << (xr_pcie_mem_sd_shift[xring_pcie->port_num + 1] + 16), pctrl + XR_PCIE_MEM_LGROUP);
		writel(0x1 << (xr_pcie_mem_ds_shift[xring_pcie->port_num + 1] + 16), pctrl + XR_PCIE_MEM_LGROUP);
		status_mask = (0x1 << xr_pcie_mem_sd_shift[xring_pcie->port_num]) |
				(0x1 << xr_pcie_mem_ds_shift[xring_pcie->port_num]) |
				(0x1 << xr_pcie_mem_sd_shift[xring_pcie->port_num + 1]) |
				(0x1 << xr_pcie_mem_ds_shift[xring_pcie->port_num + 1]);
	} else {
		writel(0x1 << (xr_pcie_mem_sd_shift[xring_pcie->port_num] + 16), pctrl + XR_PCIE_MEM_LGROUP);
		writel(0x1 << (xr_pcie_mem_ds_shift[xring_pcie->port_num] + 16), pctrl + XR_PCIE_MEM_LGROUP);
		status_mask = (0x1 << xr_pcie_mem_sd_shift[xring_pcie->port_num]) |
				(0x1 << xr_pcie_mem_ds_shift[xring_pcie->port_num]);
	}

	ret = readl_poll_timeout(pctrl + XR_PCIE_MEM_LPSTATUS,
			reg, (reg & status_mask) == 0, 1, MEM_SD_USLEEP_MAX);
	if (ret) {
		dev_err(dev, "mem sd/ds disable failed, ret = %d\n", ret);
		devm_iounmap(dev, pctrl);
		return ret;
	}

	devm_iounmap(dev, pctrl);

	dev_dbg(dev, "mem sd/ds disable success\n");

	return 0;
}

static void xring_pcie_mem_sdds_enable(struct xring_pcie *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	void __iomem *pctrl;

	if (xring_pcie->port_num >= ARRAY_SIZE(xr_pcie_mem_sd_shift)) {
		dev_err(xring_pcie->dev, "port_num = %d is out of range\n", xring_pcie->port_num);
		return;
	}

	pctrl = devm_ioremap(dev, PERI_PCTRL_BASE, PERI_PCTRL_SIZE);
	if (!pctrl) {
		dev_err(dev, "ioremap peri pctrl failed\n");
		return;
	}

	if (xring_pcie->num_lanes == 2 && xring_pcie->port_num != XRING_PCIE_PORT_4) {
		writel((0x1 << (xr_pcie_mem_sd_shift[xring_pcie->port_num + 1] + 16)) |
				(0x1 << xr_pcie_mem_sd_shift[xring_pcie->port_num + 1]),
				pctrl + XR_PCIE_MEM_LGROUP);
		writel((0x1 << (xr_pcie_mem_ds_shift[xring_pcie->port_num + 1] + 16)) |
				(0x1 << xr_pcie_mem_ds_shift[xring_pcie->port_num + 1]),
				pctrl + XR_PCIE_MEM_LGROUP);
	}

	writel((0x1 << (xr_pcie_mem_sd_shift[xring_pcie->port_num] + 16)) |
			(0x1 << xr_pcie_mem_sd_shift[xring_pcie->port_num]),
			pctrl + XR_PCIE_MEM_LGROUP);
	writel((0x1 << (xr_pcie_mem_ds_shift[xring_pcie->port_num] + 16)) |
			(0x1 << xr_pcie_mem_ds_shift[xring_pcie->port_num]),
			pctrl + XR_PCIE_MEM_LGROUP);

	devm_iounmap(dev, pctrl);
}

static int pcie_sub_used_ctrl1_cfg(struct xring_pcie *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	void __iomem *base;
	u32 val;
	int sub_id;

	sub_id = xring_pcie->port_num / 2;

	base = devm_ioremap(dev, xr_pcie_sub_sii_base[sub_id], PCIE_SII_SIZE);
	if (!base) {
		dev_err(dev, "failed to pcie sii\n");
		return -ENOMEM;
	}

	val = readl(base + XRING_PCIE_USED_CTL1);
	val |= 0x1 << XRING_PCIE_USED_CTL1_SHIFT;
	writel(val, base + XRING_PCIE_USED_CTL1);

	dev_dbg(dev, "pcie sub %d used ctrl1.\n", sub_id);

	return 0;
}

static int xring_pcie_diffbuff_powerup(struct xring_pcie *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	void __iomem *pcie_eth_sctrl;
	u32 val;

	if (xring_pcie->port_num >= ARRAY_SIZE(xr_pcie_diffbuf_cfg)) {
		dev_err(xring_pcie->dev, "port_num = %d is out of range\n", xring_pcie->port_num);
		return -EINVAL;
	}

	pcie_eth_sctrl = devm_ioremap(dev, PCIE_ETH_SYS_SCTRL_BASE, PCIE_ETH_SYS_SCTRL_SIZE);
	if (!pcie_eth_sctrl) {
		dev_err(dev, "ioremap pcie_eth_sctrl failed\n");
		return -ENOMEM;
	}

	val = readl(pcie_eth_sctrl + xr_pcie_diffbuf_cfg[xring_pcie->port_num]);
	val &= ~(0x1 << xr_pcie_diffbuf_pull_down_en_shift[xring_pcie->port_num]);
	writel(val, pcie_eth_sctrl + xr_pcie_diffbuf_cfg[xring_pcie->port_num]);

	devm_iounmap(dev, pcie_eth_sctrl);

	dev_info(dev, "diffbuff powerup, port_num = %d\n", xring_pcie->port_num);

	return 0;
}

static int xring_pcie_noc_link_enable(struct xring_pcie *xring_pcie)
{
	void __iomem *lpis_actrl;
	u32 val;
	int ret;

	lpis_actrl = devm_ioremap(xring_pcie->dev, LPIS_ACTRL_BASE, LPIS_ACTRL_SIZE);

	writel(0x1 << (xr_pcie_pdom_pcie_idlereq_shift[xring_pcie->port_num] + 16),
			lpis_actrl + xr_pcie_noc_pdom_req[xring_pcie->port_num]);

	ret = readl_poll_timeout(lpis_actrl + xr_pcie_noc_pdom_idle[xring_pcie->port_num], val,
			!(val & (0x1 << xr_pcie_noc_pdom_idleack_shift[xring_pcie->port_num])),
			1, NOC_WAIT_USLEEP_MAX);
	if (ret) {
		dev_err(xring_pcie->dev, "noc link enable failed, port_num = %d\n", xring_pcie->port_num);
		devm_iounmap(xring_pcie->dev, lpis_actrl);
		return ret;
	}

	devm_iounmap(xring_pcie->dev, lpis_actrl);

	return 0;
}

static void xring_pcie_noc_link_disable(struct xring_pcie *xring_pcie)
{
	void __iomem *lpis_actrl;
	u32 val;
	int ret;

	lpis_actrl = devm_ioremap(xring_pcie->dev, LPIS_ACTRL_BASE, LPIS_ACTRL_SIZE);

	writel(0x1 << (xr_pcie_pdom_pcie_idlereq_shift[xring_pcie->port_num] + 16) |
			(0x1 << xr_pcie_pdom_pcie_idlereq_shift[xring_pcie->port_num]),
			lpis_actrl + xr_pcie_noc_pdom_req[xring_pcie->port_num]);

	ret = readl_poll_timeout(lpis_actrl + xr_pcie_noc_pdom_idle[xring_pcie->port_num], val,
			val & (0x1 << xr_pcie_noc_pdom_idleack_shift[xring_pcie->port_num]),
			1, NOC_WAIT_USLEEP_MAX);
	if (ret)
		dev_err(xring_pcie->dev, "noc link disable failed, port_num = %d\n", xring_pcie->port_num);

	devm_iounmap(xring_pcie->dev, lpis_actrl);
}

static void xring_pcie_resistor_conn_parallel(struct xring_pcie *xring_pcie)
{
	u32 val;

	spin_lock_irqsave(&phy_reg_lock, xring_pcie->flags);

	val = readl(xring_pcie->pcie_phy + XR_PCIE_PHY1_RES_REQ_IN_SEL);
	val &= ~(0x1 << XR_PCIE_PHY1_RES_REQ_IN_SEL_SHIFT);
	writel(val, xring_pcie->pcie_phy + XR_PCIE_PHY1_RES_REQ_IN_SEL);

	val = readl(xring_pcie->pcie_phy + XR_PCIE_PHY0_RES_ACK_IN_SEL);
	val &= ~(0x1 << XR_PCIE_PHY0_RES_ACK_IN_SEL_SHIFT);
	writel(val, xring_pcie->pcie_phy + XR_PCIE_PHY0_RES_ACK_IN_SEL);

	spin_unlock_irqrestore(&phy_reg_lock, xring_pcie->flags);

	dev_dbg(xring_pcie->dev, "set resistor connection to parallel\n");
}

static void xring_pcie_phy_link_num_cfg(struct xring_pcie *xring_pcie)
{
	u32 val;

	if (xring_pcie->num_lanes != 1)
		return;

	spin_lock_irqsave(&phy_reg_lock, xring_pcie->flags);

	val = readl(xring_pcie->pcie_phy + XR_PCIE_PHY_LINE0_CFG);
	val &= ~XR_PCIE_PIPE_LANE0_LINK_NUM_MASK;
	val &= ~XR_PCIE_PHY0_SRC_SEL_MASK;
	writel(val, xring_pcie->pcie_phy + XR_PCIE_PHY_LINE0_CFG);

	val = readl(xring_pcie->pcie_phy + XR_PCIE_PHY_LINE1_CFG);
	val &= ~XR_PCIE_PIPE_LANE1_LINK_NUM_MASK;
	val &= ~XR_PCIE_PHY1_SRC_SEL_MASK;
	val |= 0x1 << XR_PCIE_PIPE_LANE1_LINK_NUM_SHIFT;
	val |= 0x1 << XR_PCIE_PHY1_SRC_SEL_SHIFT;
	writel(val, xring_pcie->pcie_phy + XR_PCIE_PHY_LINE1_CFG);

	spin_unlock_irqrestore(&phy_reg_lock, xring_pcie->flags);
}

static int xring_pcie_wait_sram_init_done(struct xring_pcie *xring_pcie)
{
	u32 reg;
	int ret;

	if (xring_pcie->num_lanes == 2) {
		ret = readl_poll_timeout(xring_pcie->pcie_phy + XR_PCIE_PHY_MISC_RPT,
			reg, reg & XR_PCIE_PHY0_INIT_DONE_MASK, 100, 10000);
		if (ret) {
			dev_err(xring_pcie->dev, "phy0 sram init done timeout\n");
			return ret;
		}

		ret = readl_poll_timeout(xring_pcie->pcie_phy + XR_PCIE_PHY_MISC_RPT,
			reg, reg & XR_PCIE_PHY1_INIT_DONE_MASK, 100, 10000);
		if (ret) {
			dev_err(xring_pcie->dev, "phy1 sram init done timeout\n");
			return ret;
		}
	} else {
		if ((xring_pcie->port_num % 2) == 0) {
			ret = readl_poll_timeout(xring_pcie->pcie_phy + XR_PCIE_PHY_MISC_RPT,
				reg, reg & XR_PCIE_PHY0_INIT_DONE_MASK, 100, 10000);
			if (ret) {
				dev_err(xring_pcie->dev, "phy0 sram init done timeout\n");
				return ret;
			}
		} else {
			ret = readl_poll_timeout(xring_pcie->pcie_phy + XR_PCIE_PHY_MISC_RPT,
				reg, reg & XR_PCIE_PHY1_INIT_DONE_MASK, 100, 10000);
			if (ret) {
				dev_err(xring_pcie->dev, "phy1 sram init done timeout\n");
				return ret;
			}
		}
	}

	return 0;
}

static void xring_pcie_sram_load_done(struct xring_pcie *xring_pcie, bool state)
{
	u32 reg;

	reg = readl(xring_pcie->pcie_phy + PCIE_PHY_PHY_MISC_CFG2);
	if (xring_pcie->port_num % 2 == 0) {
		if (state)
			reg |= (1 << PCIE_PHY_PHY_MISC_CFG2_PHY0_SRAM_EXT_LD_DONE_SHIFT);
		else
			reg &= ~(1 << PCIE_PHY_PHY_MISC_CFG2_PHY0_SRAM_EXT_LD_DONE_SHIFT);
	}

	if ((xring_pcie->port_num % 2) || (xring_pcie->num_lanes == 2)) {
		if (state)
			reg |= (1 << PCIE_PHY_PHY_MISC_CFG2_PHY1_SRAM_EXT_LD_DONE_SHIFT);
		else
			reg &= ~(1 << PCIE_PHY_PHY_MISC_CFG2_PHY1_SRAM_EXT_LD_DONE_SHIFT);
	}

	writel(reg, xring_pcie->pcie_phy + PCIE_PHY_PHY_MISC_CFG2);
}

static int xring_pcie_sram_boot_x1(struct xring_pcie *xring_pcie, int phy_id)
{
	int reg;
	int i;
	int ret;
	void __iomem *pcie_phy_sram_base;

	pcie_phy_sram_base = devm_ioremap(xring_pcie->dev, xr_pcie_phy_sram_base[xring_pcie->port_num], PCIE_PHY_SRAM_SIZE);

	spin_lock_irqsave(&phy_reg_lock, xring_pcie->flags);

	xring_pcie_sram_load_done(xring_pcie, false);

	reg = readl(xring_pcie->pcie_phy + PCIE_PHY_PHY_MISC_CFG);
	if (phy_id == 0) {
		reg &= ((~XR_PCIE_PHY0_SRAM_BYPASS_MODE_MASK) &
			(~XR_PCIE_PHY0_SRAM_BOOTLOAD_BYPASS_MODE_MASK));
		reg |= 0x3 << XR_PCIE_PHY0_SRAM_BOOTLOAD_BYPASS_MODE_SHIFT;
	} else {
		reg &= ((~XR_PCIE_PHY1_SRAM_BYPASS_MODE_MASK) &
			(~XR_PCIE_PHY1_SRAM_BOOTLOAD_BYPASS_MODE_MASK));
		reg |= 0x3 << XR_PCIE_PHY1_SRAM_BOOTLOAD_BYPASS_MODE_SHIFT;
	}
	writel(reg, xring_pcie->pcie_phy + PCIE_PHY_PHY_MISC_CFG);

	spin_unlock_irqrestore(&phy_reg_lock, xring_pcie->flags);

	/* ext sel*/
	if (phy_id == 0)
		writel((1 << XR_PCIE_PHY0_SRAM_EXT_SEL_SHIFT),
			xring_pcie->pcie_phy + XR_PCIE_PHY0_SRAM_EXT_SEL);
	else
		writel((1 << XR_PCIE_PHY1_SRAM_EXT_SEL_SHIFT),
			xring_pcie->pcie_phy + XR_PCIE_PHY1_SRAM_EXT_SEL);

	/* Load Firmware to SRAM  */
	for (i = 0; i < sizeof(xring_pcie_phy_firmware) / sizeof(u32); i++)
		writel_relaxed(xring_pcie_phy_firmware[i], pcie_phy_sram_base + (i << 2));

	/* wmb after writel_relaxed */
	wmb();

	/* ext sel*/
	if (phy_id == 0)
		writel(0, xring_pcie->pcie_phy + XR_PCIE_PHY0_SRAM_EXT_SEL);
	else
		writel(0, xring_pcie->pcie_phy + XR_PCIE_PHY1_SRAM_EXT_SEL);

	xring_pcie_powerup_rst_deassert(xring_pcie);

	ret = xring_pcie_wait_sram_init_done(xring_pcie);
	if (ret) {
		devm_iounmap(xring_pcie->dev, pcie_phy_sram_base);
		return ret;
	}

	spin_lock_irqsave(&phy_reg_lock, xring_pcie->flags);

	xring_pcie_sram_load_done(xring_pcie, true);

	spin_unlock_irqrestore(&phy_reg_lock, xring_pcie->flags);

	devm_iounmap(xring_pcie->dev, pcie_phy_sram_base);

	return ret;
};

static int xring_pcie_sram_boot_mode(struct xring_pcie *xring_pcie)
{
	u32 reg;
	int ret;
	int i;
	void __iomem *phy0_sram_base;
	void __iomem *phy1_sram_base;

	dev_info(xring_pcie->dev, "pcie enter sram boot mode\n");

	if (xring_pcie->num_lanes == 2) {
		phy0_sram_base = devm_ioremap(xring_pcie->dev, xr_pcie_phy_sram_base[xring_pcie->port_num], PCIE_PHY_SRAM_SIZE);
		phy1_sram_base = devm_ioremap(xring_pcie->dev, xr_pcie_phy_sram_base[xring_pcie->port_num + 1], PCIE_PHY_SRAM_SIZE);

		xring_pcie_sram_load_done(xring_pcie, false);

		/* phy boot mode */
		reg = readl(xring_pcie->pcie_phy + PCIE_PHY_PHY_MISC_CFG);
		reg &= ((~XR_PCIE_PHY0_SRAM_BYPASS_MODE_MASK) &
			(~XR_PCIE_PHY1_SRAM_BYPASS_MODE_MASK) &
			(~XR_PCIE_PHY0_SRAM_BOOTLOAD_BYPASS_MODE_MASK) &
			(~XR_PCIE_PHY1_SRAM_BOOTLOAD_BYPASS_MODE_MASK));
		reg |= 0x3 << XR_PCIE_PHY0_SRAM_BOOTLOAD_BYPASS_MODE_SHIFT;
		reg |= 0x3 << XR_PCIE_PHY1_SRAM_BOOTLOAD_BYPASS_MODE_SHIFT;
		writel(reg, xring_pcie->pcie_phy + PCIE_PHY_PHY_MISC_CFG);

		/* ext sel*/
		writel((1 << XR_PCIE_PHY0_SRAM_EXT_SEL_SHIFT), xring_pcie->pcie_phy + XR_PCIE_PHY0_SRAM_EXT_SEL);
		writel((1 << XR_PCIE_PHY1_SRAM_EXT_SEL_SHIFT), xring_pcie->pcie_phy + XR_PCIE_PHY1_SRAM_EXT_SEL);

		/* Load Firmware to SRAM  */
		for (i = 0; i < sizeof(xring_pcie_phy_firmware) / sizeof(u32); i++) {
			writel_relaxed(xring_pcie_phy_firmware[i], phy0_sram_base + (i << 2));
			writel_relaxed(xring_pcie_phy_firmware[i], phy1_sram_base + (i << 2));
		}

		/* wmb after writel_relaxed */
		wmb();

		/* ext sel*/
		writel(0, xring_pcie->pcie_phy + XR_PCIE_PHY0_SRAM_EXT_SEL);
		writel(0, xring_pcie->pcie_phy + XR_PCIE_PHY1_SRAM_EXT_SEL);

		xring_pcie_phy_x2_rst_deassert(xring_pcie);

		ret = xring_pcie_wait_sram_init_done(xring_pcie);
		if (ret) {
			devm_iounmap(xring_pcie->dev, phy0_sram_base);
			devm_iounmap(xring_pcie->dev, phy1_sram_base);
			return ret;
		}

		xring_pcie_sram_load_done(xring_pcie, true);

		devm_iounmap(xring_pcie->dev, phy0_sram_base);
		devm_iounmap(xring_pcie->dev, phy1_sram_base);
	} else
		return xring_pcie_sram_boot_x1(xring_pcie, xring_pcie->port_num % 2);

	return 0;
}

static int xring_pcie_phy_rom_boot(struct xring_pcie *xring_pcie)
{
	int ret;

	if (xring_pcie->num_lanes == 2) {
		ret = xring_pcie_phy_x2_rst_deassert(xring_pcie);
		if (ret < 0) {
			dev_err(xring_pcie->dev, "failed to deassert x2 phy\n");
			return ret;
		}
	} else
		xring_pcie_powerup_rst_deassert(xring_pcie);

	ret = xring_pcie_wait_sram_init_done(xring_pcie);
	if (ret < 0)
		return ret;

	return 0;
}

static int xring_pcie_phy_init(struct xring_pcie *xring_pcie)
{
	int ret;
	int reg;

	if (xring_pcie->phy_reg_access) {
		xring_pcie_pma_powerup(xring_pcie->port_num);
		if (xring_pcie->num_lanes == 2)
			xring_pcie_pma_powerup(xring_pcie->port_num + 1);
	}

	/* perst_n src sel */
	reg = readl(xring_pcie->pci_ctrl + XR_PCIE_PERST_N_OVERRIDE);
	reg |= (0x1 << XR_PCIE_PERST_N_SRC_SEL_SHIFT);
	writel(reg, xring_pcie->pci_ctrl + XR_PCIE_PERST_N_OVERRIDE);

	if (xring_pcie->mem_sd_disable) {
		ret = xring_pcie_mem_sdds_disable(xring_pcie);
		if (ret)
			return ret;
	}

	ret = xring_pcie_noc_link_enable(xring_pcie);
	if (ret)
		return ret;

	if (xring_pcie->used_ctrl1)
		pcie_sub_used_ctrl1_cfg(xring_pcie);

	if (xring_pcie->phy_reg_access) {
		if ((strcasecmp(xring_pcie->resistor_connection, "parallel") == 0))
			xring_pcie_resistor_conn_parallel(xring_pcie);

		xring_pcie_phy_link_num_cfg(xring_pcie);

		xring_pcie_phy_pg_mode_cfg(xring_pcie);

		ret = xring_pcie_diffbuff_powerup(xring_pcie);
		if (ret)
			return ret;

		if (xring_pcie->phy_firmware_upd)
			xring_pcie_sram_boot_mode(xring_pcie);
		else
			xring_pcie_phy_rom_boot(xring_pcie);

	} else
		xring_pcie_powerup_rst_deassert(xring_pcie);

	xring_pcie_dev_rst_deassert(xring_pcie);
	xring_pcie_rc_rst_deassert(xring_pcie);

	return 0;
}

static void xring_pcie_phy_deinit(struct xring_pcie *xring_pcie)
{

	xring_pcie_powerup_rst_assert(xring_pcie);

	xring_pcie_noc_link_disable(xring_pcie);

	if (xring_pcie->mem_sd_disable)
		xring_pcie_mem_sdds_enable(xring_pcie);

	xring_pcie_diffbuff_powerdown(xring_pcie->port_num);

	if (xring_pcie->phy_reg_access) {
		xring_pcie_pma_powerdown(xring_pcie->port_num);
		if (xring_pcie->num_lanes == 2)
			xring_pcie_pma_powerdown(xring_pcie->port_num + 1);
	}

	if (smmu_dev_list[xring_pcie->port_num])
		xring_pcie_smmu_deinit(xring_pcie);
}

static void xring_pcie_unmask_sys_int(struct xring_pcie *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	struct device_node *np = dev->of_node;
	int ret, i;

	ret = of_property_read_variable_u32_array(np, "sys-int-mask",
			xring_pcie->sys_int_mask, SYS_INT_SET_NUM, SYS_INT_SET_NUM);
	if (ret < 0) {
		dev_err(dev, "failed to parse sys-int-mask\n");
		return;
	}

	for (i = 0; i < SYS_INT_SET_NUM; i++)
		writel(xring_pcie->sys_int_mask[i],
			xring_pcie->pci_ctrl + XR_PCIE_SYS_INT_0_MASK + i * SYS_INT_BLOCK_SIZE);
}

static void xring_pcie_mask_sys_int(struct xring_pcie *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	int i;

	for (i = 0; i < SYS_INT_SET_NUM; i++)
		writel(0xffffffff, xring_pcie->pci_ctrl + XR_PCIE_SYS_INT_0_MASK + i * SYS_INT_BLOCK_SIZE);

	dev_dbg(dev, "mask all sys int\n");
}

static void xring_pcie_clear_sys_int(struct xring_pcie *xring_pcie)
{
	struct device *dev = xring_pcie->pci->dev;
	int i;

	for (i = 0; i < SYS_INT_SET_NUM; i++)
		writel(0xffffffff, xring_pcie->pci_ctrl + XR_PCIE_SYS_INT_0_RAW + i * SYS_INT_BLOCK_SIZE);

	dev_dbg(dev, "Clear sys int.\n");
}

static irqreturn_t xring_pcie_sys_irq_handler(int irq, void *arg)
{
	struct xring_pcie *xring_pcie = arg;
	u32 reg;
	unsigned long val;
	int i, pos;

	for (i = 0; i < SYS_INT_SET_NUM; i++) {
		reg = readl(xring_pcie->pci_ctrl + XR_PCIE_SYS_INT_0_STATUS + i * SYS_INT_BLOCK_SIZE);
		if (!reg)
			continue;

		val = reg;
		pos = 0;
		while ((pos = find_next_bit(&val, MAX_SYS_INT_PER_SET, pos)) != MAX_SYS_INT_PER_SET) {
			dev_err(xring_pcie->dev, "pcie sys int triggered: %s, set=%d, pos=%d\n",
						sys_int_string[i][pos], i, pos);
			pos++;
		}

		writel(reg, xring_pcie->pci_ctrl + XR_PCIE_SYS_INT_0_RAW + i * SYS_INT_BLOCK_SIZE);
	}

	return IRQ_HANDLED;
}

static int xring_pcie_sys_int_init(struct xring_pcie *xring_pcie, struct platform_device *pdev)
{
	int ret;
	struct device *dev = xring_pcie->dev;

	xring_pcie_mask_sys_int(xring_pcie);

	xring_pcie->sys_intr = platform_get_irq_byname(pdev, "sys_intr");
	if (xring_pcie->sys_intr < 0)
		return xring_pcie->sys_intr;

	ret = devm_request_threaded_irq(dev, xring_pcie->sys_intr,
				NULL, xring_pcie_sys_irq_handler,
				IRQF_SHARED | IRQF_ONESHOT, "xring-pcie-sys", xring_pcie);
	if (ret) {
		dev_err(dev, "failed to request sys irq\n");
		return ret;
	}

	xring_pcie_clear_sys_int(xring_pcie);
	xring_pcie_unmask_sys_int(xring_pcie);

	return 0;
}

static void xring_pcie_sys_int_deinit(struct xring_pcie *xring_pcie)
{
	xring_pcie_mask_sys_int(xring_pcie);
	devm_free_irq(xring_pcie->dev, xring_pcie->sys_intr, xring_pcie);
}

static int xring_pcie_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct xring_pcie *xring_pcie;
	struct dw_pcie *pci;
	struct dw_pcie_rp *pp;
	struct device_node *np = dev->of_node;
	int ret;

	xring_pcie = devm_kzalloc(dev, sizeof(*xring_pcie), GFP_KERNEL);
	if (!xring_pcie)
		return -ENOMEM;

	pci = devm_kzalloc(dev, sizeof(*pci), GFP_KERNEL);
	if (!pci)
		return -ENOMEM;

	pci->dev = dev;
	pci->ops = &xring_dw_pcie_ops;
	pci->l1ss_support = true;
	xring_pcie->pci = pci;
	xring_pcie->dev = dev;

	platform_set_drvdata(pdev, xring_pcie);

	xring_pcie->port_num = of_get_pci_domain_nr(np);
	if (xring_pcie->port_num < 0 || xring_pcie->port_num >= XRING_PCIE_MAX_PORT)
		dev_err(dev, "failed to get domain number\n");
	else
		pdev_list[xring_pcie->port_num] = pdev;

	dev_dbg(dev, "pcie port_num:%d\n", xring_pcie->port_num);

	if (of_property_read_bool(np, "check-ep-state")) {
		dev_dbg(dev, "check whether ep is powered up\n");

		xring_pcie->ep_pmic_en_gpio = of_get_named_gpio(np, "ep-pmic-en-gpio", 0);
		if (xring_pcie->ep_pmic_en_gpio < 0) {
			dev_err(dev, "Failed to request GPIO ep pmic\n");
			return xring_pcie->ep_pmic_en_gpio;
		}

		if (!gpio_get_value(xring_pcie->ep_pmic_en_gpio)) {
			dev_err(dev, "EP not powered up yet, return here\n");
			return -EINVAL;
		}
	}

	ret = xring_pcie_get_resources(xring_pcie, pdev);
	if (ret)
		return ret;

	ret = xring_pcie_crg_init(xring_pcie);
	if (ret)
		return ret;

	ret = xring_pcie_phy_init(xring_pcie);
	if (ret)
		goto err_phy_init;

	ret = xring_pcie_sys_int_init(xring_pcie, pdev);
	if (ret)
		dev_err(dev, "failed to request sys int\n");

	pp = &pci->pp;
	pp->num_vectors = MAX_MSI_IRQS;
	pp->ops = &xring_pcie_host_ops;
	pp->use_linkup_irq = true;

	ret = dw_pcie_host_init(pp);
	if (ret) {
		dev_err(xring_pcie->dev, "Failed to initialize host\n");
		goto err_host_init;
	}

	ret = xring_pcie_create_debugfs(xring_pcie);
	if (ret)
		dev_err(xring_pcie->dev, "Failed to create debugfs.\n");

	return 0;

err_host_init:
	xring_pcie_sys_int_deinit(xring_pcie);
	xring_pcie_phy_deinit(xring_pcie);
err_phy_init:
	xring_pcie_crg_deinit(xring_pcie);

	return ret;
}

static void xring_pcie_irq_save_restore(struct xring_pcie *xring_pcie, bool save)
{
	uint32_t num = 0, route_reg_addr = 0;
	uint32_t reg_index = 0;

	if (save) {
		for (route_reg_addr = xring_pcie->sr_data.sr_route_reg_addr[0];
			route_reg_addr <= xring_pcie->sr_data.sr_route_reg_addr[1];
				++num, route_reg_addr += 4)
			xring_pcie->sr_data.sr_route_data[num] = readl(xring_pcie->pci_ctrl + route_reg_addr);
		for (reg_index = 0; reg_index < xring_pcie->sr_data.sr_reg_list_len; reg_index++)
			xring_pcie->sr_data.sr_restore_data[reg_index] = readl(xring_pcie->pci->dbi_base +
						xring_pcie->sr_data.sr_reg_list[reg_index]);
	} else {
		for (route_reg_addr = xring_pcie->sr_data.sr_route_reg_addr[0];
			route_reg_addr <= xring_pcie->sr_data.sr_route_reg_addr[1]; ++num, route_reg_addr += 4)
			writel(xring_pcie->sr_data.sr_route_data[num], xring_pcie->pci_ctrl + route_reg_addr);
		for (reg_index = 0; reg_index < xring_pcie->sr_data.sr_reg_list_len; reg_index++)
			writel(xring_pcie->sr_data.sr_restore_data[reg_index], (xring_pcie->pci->dbi_base +
			xring_pcie->sr_data.sr_reg_list[reg_index]));
	}
}

static void xring_pcie_set_target_speed(struct dw_pcie *pci, u32 link_gen)
{
	u32 cap, ctrl2, link_speed;
	u8 offset = dw_pcie_find_capability(pci, PCI_CAP_ID_EXP);

	cap = dw_pcie_readl_dbi(pci, offset + PCI_EXP_LNKCAP);
	ctrl2 = dw_pcie_readl_dbi(pci, offset + PCI_EXP_LNKCTL2);
	ctrl2 &= ~PCI_EXP_LNKCTL2_TLS;

	switch (pcie_link_speed[link_gen]) {
	case PCIE_SPEED_2_5GT:
		link_speed = PCI_EXP_LNKCTL2_TLS_2_5GT;
		break;
	case PCIE_SPEED_5_0GT:
		link_speed = PCI_EXP_LNKCTL2_TLS_5_0GT;
		break;
	case PCIE_SPEED_8_0GT:
		link_speed = PCI_EXP_LNKCTL2_TLS_8_0GT;
		break;
	case PCIE_SPEED_16_0GT:
		link_speed = PCI_EXP_LNKCTL2_TLS_16_0GT;
		break;
	default:
		/* Use hardware capability */
		link_speed = FIELD_GET(PCI_EXP_LNKCAP_SLS, cap);
		ctrl2 &= ~PCI_EXP_LNKCTL2_HASD;
		break;
	}

	dw_pcie_writel_dbi(pci, offset + PCI_EXP_LNKCTL2, ctrl2 | link_speed);
	dev_info(pci->dev, "set target speed to %d\n", link_speed);
}

static void xring_pcie_d3hot_ctrl(struct xring_pcie *xring_pcie, bool enable)
{
	int pm;
	u16 pmc;

	if (enable) {
		pm = dw_pcie_find_capability(xring_pcie->pci, PCI_CAP_ID_PM);
		pmc = dw_pcie_readw_dbi(xring_pcie->pci, pm + PCI_PM_CTRL);
		pmc |= PCI_PM_CTRL_PME_ENABLE | PCI_D3hot;
		dw_pcie_writew_dbi(xring_pcie->pci, pm + PCI_PM_CTRL, pmc);
	} else {
		pm = dw_pcie_find_capability(xring_pcie->pci, PCI_CAP_ID_PM);
		pmc = dw_pcie_readw_dbi(xring_pcie->pci, pm + PCI_PM_CTRL);
		pmc &= ~(PCI_PM_CTRL_PME_ENABLE | PCI_D3hot);
		dw_pcie_writew_dbi(xring_pcie->pci, pm + PCI_PM_CTRL, pmc);
	}
}

static int xring_pcie_config_l2(struct xring_pcie *xring_pcie)
{
	u32 reg;
	u32 sii_power_mange2;
	u32 smlh_ltssm_state;
	int timeout = 1000;
	int ret = 0;

	xring_pcie_d3hot_ctrl(xring_pcie, true);

	reg = readl(xring_pcie->pci_ctrl + PCIE_CTRL_L2_ENTRY_EN);
	reg |= BIT(PCIE_CTRL_L2_ENTRY_EN_APPS_PM_XMT_TURNOFF_SHIFT);
	writel(reg, xring_pcie->pci_ctrl + PCIE_CTRL_L2_ENTRY_EN);

	while (timeout--) {
		sii_power_mange2 = readl(xring_pcie->pci_ctrl + PCIE_CTRL_SII_PWR_MGM_2);
		smlh_ltssm_state = readl(xring_pcie->pci_ctrl + PCIE_CTRL_SMLH_LTSSM_STATE);
		if ((sii_power_mange2 & PCIE_CTRL_SII_PWR_MGM_2_PM_LINKST_IN_L2_MASK)
			== PCIE_CTRL_SII_PWR_MGM_2_PM_LINKST_IN_L2_MASK) {
			dev_info(xring_pcie->pci->dev, "pm_linkst_in_l2");
			goto enter_L2;
		}
		if (((sii_power_mange2 >> PCIE_CTRL_SII_PWR_MGM_2_PM_STATUS_SHIFT) &
			L23RDY) == L23RDY) {
			dev_info(xring_pcie->pci->dev, "L23RDY");
			goto enter_L2;
		}
		if ((smlh_ltssm_state & L2_IDLE) == L2_IDLE) {
			dev_info(xring_pcie->pci->dev, "L2_IDLE");
			goto enter_L2;
		}
		udelay(10);
	}

	dev_err(xring_pcie->pci->dev, "failed to enter L2 state");
	reg = readl(xring_pcie->pci_ctrl + PCIE_CTRL_L2_ENTRY_EN);
	reg &= ~BIT(PCIE_CTRL_L2_ENTRY_EN_APPS_PM_XMT_TURNOFF_SHIFT);
	writel(reg, xring_pcie->pci_ctrl + PCIE_CTRL_L2_ENTRY_EN);

	xring_pcie_d3hot_ctrl(xring_pcie, false);

	return -1;
enter_L2:
	dev_info(xring_pcie->pci->dev, "Enter L2 state successfully");
	return ret;
}

static void xring_pcie_linkup_retry(struct platform_device *pdev,
				struct xring_pcie *xring_pcie, struct device *dev)
{
#if KERNEL_VERSION(6, 6, 0) > LINUX_VERSION_CODE
	struct pcie_port *pp;
#else
	struct dw_pcie_rp *pp;
#endif

	pp = &xring_pcie->pci->pp;
	xring_pcie_dev_rst_assert(xring_pcie);
	mdelay(10);
	xring_pcie_powerup_rst_assert(xring_pcie);

	xring_pcie_rc_rst_assert(xring_pcie);
	xring_pcie->pci->ops->stop_link(xring_pcie->pci);

	xring_pcie_phy_init(xring_pcie);

	xring_pcie_rc_init(pp);
	dw_pcie_setup_rc(pp);

	if (xring_pcie_start_link(xring_pcie->pci) == 0)
		dev_info(dev, "link up");
	else
		dev_info(dev, "link up failed");
}

static void xring_pcie_save_l1ss_ctrl(struct xring_pcie *xring_pcie)
{
	struct dw_pcie *pci = xring_pcie->pci;
	struct device *dev = pci->dev;
	u16 l1ss_cap;

	l1ss_cap = dw_pcie_find_ext_capability(pci, PCI_EXT_CAP_ID_L1SS);
	if (!l1ss_cap) {
		dev_info(dev, "Can't find L1SS capability\n");
		return;
	}

	xring_pcie->saved_l1ss_ctl2 = dw_pcie_readl_dbi(pci, l1ss_cap + PCI_L1SS_CTL2);
	xring_pcie->saved_l1ss_ctl1 = dw_pcie_readl_dbi(pci, l1ss_cap + PCI_L1SS_CTL1);
	dev_info(dev, "Save L1SS CTL1=%#x, CTL2=%#x\n", xring_pcie->saved_l1ss_ctl1,
			xring_pcie->saved_l1ss_ctl2);
}

static void xring_pcie_restore_l1ss_ctrl(struct xring_pcie *xring_pcie)
{
	struct dw_pcie *pci = xring_pcie->pci;
	struct device *dev = pci->dev;
	u16 l1ss_cap;

	l1ss_cap = dw_pcie_find_ext_capability(pci, PCI_EXT_CAP_ID_L1SS);
	if (!l1ss_cap) {
		dev_info(dev, "Can't find L1SS capability\n");
		return;
	}

	dw_pcie_writel_dbi(pci, l1ss_cap + PCI_L1SS_CTL2, xring_pcie->saved_l1ss_ctl2);
	dw_pcie_writel_dbi(pci, l1ss_cap + PCI_L1SS_CTL1, xring_pcie->saved_l1ss_ctl1);
	dev_info(dev, "Restore L1SS CTL1=%#x, CTL2=%#x\n", xring_pcie->saved_l1ss_ctl1,
			xring_pcie->saved_l1ss_ctl2);
}

static int pcie_wait_for_link_retrain(struct pci_dev *pdev)
{
	u16 lnksta, lnkctl2;
	unsigned long end_jiffies;

	end_jiffies = jiffies + msecs_to_jiffies(PCIE_LINK_RETRAIN_TIMEOUT_MS);
	do {
		pcie_capability_read_word(pdev, PCI_EXP_LNKCTL2, &lnkctl2);
		pcie_capability_read_word(pdev, PCI_EXP_LNKSTA, &lnksta);
		if ((lnkctl2 & PCI_EXP_LNKCTL2_TLS) == (lnksta & PCI_EXP_LNKSTA_CLS))
			return 0;
		usleep_range(900, 1000);
	} while (time_before(jiffies, end_jiffies));

	return -ETIMEDOUT;
}

static int xring_pcie_retrain_link(struct pci_dev *pdev, int speed)
{
	int ret;
	u16 linkctl2;

	/* Make sure that there is no ongoing link retrain */
	ret = pcie_wait_for_link_retrain(pdev);
	if (ret)
		return ret;

	pcie_capability_read_word(pdev, PCI_EXP_LNKCTL2, &linkctl2);
	linkctl2 &= ~PCI_EXP_LNKCTL2_TLS;
	linkctl2 |= speed;
	pcie_capability_write_word(pdev, PCI_EXP_LNKCTL2, linkctl2);

	pcie_capability_set_word(pdev, PCI_EXP_LNKCTL, PCI_EXP_LNKCTL_RL);

	return pcie_wait_for_link_retrain(pdev);
}

int xring_pcie_set_speed(struct pci_dev *dev, int speed)
{
	struct pci_dev *parent;
	u16 linksta, linkctl2;
	u32 plinkcap, linkcap;
	struct dw_pcie_rp *pp;
	struct dw_pcie *pci;
	struct xring_pcie *xring_pcie;

	pp = dev->bus->sysdata;
	pci = to_dw_pcie_from_pp(pp);
	xring_pcie = to_xring_pcie(pci);
	if (xring_pcie->insr) {
		dev_err(pci->dev, "pcie in suspend, can't set speed\n");
		return -ENODEV;
	}

	parent = dev->bus->self;

	pcie_capability_read_dword(parent, PCI_EXP_LNKCAP, &plinkcap);
	pcie_capability_read_dword(dev, PCI_EXP_LNKCAP, &linkcap);

	if ((speed < PCI_EXP_LNKCTL2_TLS_2_5GT) ||
		(speed > (plinkcap & PCI_EXP_LNKCAP_SLS)) ||
		(speed > (linkcap & PCI_EXP_LNKCAP_SLS))) {
		dev_err(&parent->dev, "Invalid target speed:%d; parent SLS:%d; dev SLS:%d\n",
			speed, (plinkcap & PCI_EXP_LNKCAP_SLS), (linkcap & PCI_EXP_LNKCAP_SLS));
		return -EINVAL;
	}

	pcie_capability_read_word(parent, PCI_EXP_LNKSTA, &linksta);
	if (speed == (linksta & PCI_EXP_LNKSTA_CLS)) {
		dev_info(&parent->dev, "Current link speed is already %d\n", (linksta & PCI_EXP_LNKSTA_CLS));
		return 0;
	}
	dev_info(&parent->dev, "Current link speed before gen switch:%d", (linksta & PCI_EXP_LNKSTA_CLS));

	if (xring_pcie_retrain_link(parent, speed)) {
		dev_err(&parent->dev, "failed to retrain link\n");
		pcie_capability_read_word(parent, PCI_EXP_LNKCTL2, &linkctl2);
		linkctl2 &= ~PCI_EXP_LNKCTL2_TLS;
		linkctl2 |= (linksta & PCI_EXP_LNKSTA_CLS);
		pcie_capability_write_word(parent, PCI_EXP_LNKCTL2, linkctl2);
		return -1;
	}

	dev_info(&parent->dev, "Succeed to set speed as:%d", speed);

	return 0;
}
EXPORT_SYMBOL(xring_pcie_set_speed);

static void xring_pcie_xfer_pending(struct dw_pcie_rp *pp, u32 ctrl)
{
	struct dw_pcie *pci = to_dw_pcie_from_pp(pp);
	struct device *dev = pci->dev;
	struct xring_pcie *xring_pcie = to_xring_pcie(pci);
	u32 val;

	if (ctrl) {
		val = readl(xring_pcie->pci_ctrl + PCIE_CTRL_SII_PWR_MGM_0);
		val |= 1 << PCIE_CTRL_SII_PWR_MGM_0_APP_XFER_PENDING_SHIFT;
		writel(val, xring_pcie->pci_ctrl + PCIE_CTRL_SII_PWR_MGM_0);
		dev_info(dev, "aspm xfer pending enable 0x%x\n", val);
	} else {
		val = readl(xring_pcie->pci_ctrl + PCIE_CTRL_SII_PWR_MGM_0);
		val &= ~(1 << PCIE_CTRL_SII_PWR_MGM_0_APP_XFER_PENDING_SHIFT);
		writel(val, xring_pcie->pci_ctrl + PCIE_CTRL_SII_PWR_MGM_0);
		dev_info(dev, "aspm xfer pending disable 0x%x\n", val);
	}
}

static void xring_pcie_clkreq_ovrd(struct xring_pcie *xring_pcie, bool enable)
{
	u32 reg;

	reg = readl(xring_pcie->pci_ctrl + PCIE_CTRL_CLKREQ_N_OE_OVRD);
	if (enable) {
		reg |= 1 << PCIE_CTRL_CLKREQ_N_OE_OVRD_OVRD_CLKREQ_N_OE_EN_SHIFT;
		reg &= ~(1 << PCIE_CTRL_CLKREQ_N_OE_OVRD_OVRD_CLKREQ_N_OE_VAL_SHIFT);
	} else {
		reg &= ~(1 << PCIE_CTRL_CLKREQ_N_OE_OVRD_OVRD_CLKREQ_N_OE_EN_SHIFT);
		reg |= 1 << PCIE_CTRL_CLKREQ_N_OE_OVRD_OVRD_CLKREQ_N_OE_VAL_SHIFT;
	}

	writel(reg, xring_pcie->pci_ctrl + PCIE_CTRL_CLKREQ_N_OE_OVRD);
}

static int xring_pcie_suspend_noirq(struct device *dev)
{
	struct platform_device *pdev;
	struct xring_pcie *xring_pcie;
	struct dw_pcie *pci;
	struct pinctrl *pinctrl;
	struct pinctrl_state *pinctrl_state;

	int ret = 0;

	pdev = container_of(dev, struct platform_device, dev);
	xring_pcie = platform_get_drvdata(pdev);
	pci = xring_pcie->pci;

	dev_info(pci->dev, "%s: xring pcie suspend enter\n", __func__);
	xring_pcie->insr = true;
	/* PCIe route address:
	 * route_reg_addr[0] is the starting address of the route data register
	 * route_reg_addr[1] is the end address of the route data register
	 */
	xring_pcie_save_l1ss_ctrl(xring_pcie);

	ret = xring_pcie_config_l2(xring_pcie);
	if (ret) {
		dev_info(pci->dev, "cannot enter L2 state\n");
		/* need reset pcie and try linkup again*/
		xring_pcie_linkup_retry(pdev, xring_pcie, dev);
		xring_pcie_restore_l1ss_ctrl(xring_pcie);
		xring_pcie->insr = false;
		return ret;
	}

	xring_pcie_clkreq_ovrd(xring_pcie, true);

	pinctrl = devm_pinctrl_get(xring_pcie->dev);
	if (IS_ERR(pinctrl)) {
		dev_err(xring_pcie->dev, "cannot get pinctrl\n");
		return PTR_ERR(pinctrl);
	}

	pinctrl_state = pinctrl_lookup_state(pinctrl, "sleep");
	if (IS_ERR(pinctrl_state))
		dev_dbg(xring_pcie->dev, "cannot get pinctrl state\n");
	else {
		ret = pinctrl_select_state(pinctrl, pinctrl_state);
		if (ret)
			dev_info(xring_pcie->dev, "cannot select pinctrl state\n");
	}

	xring_pcie_dev_rst_assert(xring_pcie);
	xring_pcie_irq_save_restore(xring_pcie, true);

	xring_pcie_phy_deinit(xring_pcie);
	xring_pcie_crg_deinit(xring_pcie);

	dev_info(pci->dev, "%s: xring pcie suspend success\n", __func__);

	return 0;
}

static int xring_pcie_resume_noirq(struct device *dev)
{
	struct platform_device *pdev;
	struct xring_pcie *xring_pcie;
	struct dw_pcie *pci;
#if KERNEL_VERSION(6, 6, 0) > LINUX_VERSION_CODE
	struct pcie_port *pp;
#else
	struct dw_pcie_rp *pp;
#endif
	struct pinctrl *pinctrl;
	struct pinctrl_state *pinctrl_state;
	int ret = 0;

	pdev = container_of(dev, struct platform_device, dev);
	xring_pcie = platform_get_drvdata(pdev);
	dev = &pdev->dev;
	pci = xring_pcie->pci;
	pp = &pci->pp;

	dev_info(pci->dev, "%s: xring pcie resume enter\n", __func__);
	xring_pcie_powerup_rst_assert(xring_pcie);

	ret = xring_pcie_crg_init(xring_pcie);
	if (ret)
		goto err_resume;

	xring_pcie_clkreq_ovrd(xring_pcie, false);

	pinctrl = devm_pinctrl_get(xring_pcie->dev);
	if (IS_ERR(pinctrl)) {
		dev_err(xring_pcie->dev, "cannot get pinctrl\n");
		return PTR_ERR(pinctrl);
	}

	pinctrl_state = pinctrl_lookup_state(pinctrl, "default");
	if (IS_ERR(pinctrl_state))
		dev_dbg(xring_pcie->dev, "cannot get pinctrl state\n");
	else {
		ret = pinctrl_select_state(pinctrl, pinctrl_state);
		if (ret)
			dev_info(xring_pcie->dev, "cannot select pinctrl state\n");
	}

	//hurry up pull up ep's perst because we need stable clk req.
	xring_pcie_dev_rst_deassert(xring_pcie);

	// /* rc exit from L2 if in ap sr */
	xring_pcie_rc_rst_assert(xring_pcie);
	pci->ops->stop_link(pci);

	xring_pcie_phy_init(xring_pcie);

	xring_pcie_rc_init(pp);

	xring_pcie_clear_sys_int(xring_pcie);
	xring_pcie_unmask_sys_int(xring_pcie);

	dw_pcie_setup_rc(pp);

	if (of_property_read_bool(dev->of_node, "resume_gen1_link"))
		xring_pcie_set_target_speed(pci, PCI_EXP_LNKCTL2_TLS_2_5GT);

	if (xring_pcie_start_link(pci))
		goto err_resume;

	/* PCI_CTRL register,  restore route data
	 * PCIe route address:
	 * route_reg_addr[0] is the starting address of the route data register
	 * route_reg_addr[1] is the end address of the route data register
	 */
	xring_pcie_irq_save_restore(xring_pcie, false);

	xring_pcie_restore_l1ss_ctrl(xring_pcie);
	xring_pcie_xfer_pending(pp, 1);

err_resume:
	xring_pcie->insr = false;
	dev_info(pci->dev, "%s: xring pcie resume done\n", __func__);

	return ret;
}

static int xring_pcie_resume_early(struct device *dev)
{
	struct platform_device *pdev;
	struct xring_pcie *xring_pcie;
	struct dw_pcie *pci;
	u8 offset;
	u16 linksta;

	pdev = container_of(dev, struct platform_device, dev);
	xring_pcie = platform_get_drvdata(pdev);
	pci = xring_pcie->pci;

	dev_info(dev, "%s: xring pcie resume early enter\n", __func__);

	if (of_property_read_bool(dev->of_node, "resume_gen1_link")) {
		/* Set TLS = CLS */
		offset = dw_pcie_find_capability(pci, PCI_CAP_ID_EXP);
		linksta = dw_pcie_readw_dbi(pci, offset + PCI_EXP_LNKSTA);
		xring_pcie_set_target_speed(pci, FIELD_GET(PCI_EXP_LNKSTA_CLS, linksta));
	}

	xring_pcie_xfer_pending(&pci->pp, 0);
	return 0;
}

static void xring_pcie_resume_complete(struct device *dev)
{
	struct platform_device *pdev;
	struct xring_pcie *xring_pcie;
	struct dw_pcie *pci;
	struct pci_bus *bus;
	struct pci_dev *pci_dev;

	dev_info(dev, ">>>enter %s\n", __func__);

	pdev = container_of(dev, struct platform_device, dev);
	xring_pcie = platform_get_drvdata(pdev);
	pci = xring_pcie->pci;

	bus = pci_find_bus(xring_pcie->port_num, 1);
	if (!bus) {
		dev_err(dev, "can not find bus>>>>%s\n", __func__);
		return;
	}

	pci_dev = pci_get_slot(bus, 0);
	if (!pci_dev) {
		dev_err(dev, "can not find pci_dev>>>>%s\n", __func__);
		return;
	}
	if (of_property_read_bool(dev->of_node, "resume_gen1_link"))
		xring_pcie_set_speed(pci_dev, pci->max_link_speed);

	pci_dev_put(pci_dev);
}

static const struct dev_pm_ops xring_pcie_pm_ops = {
	SET_NOIRQ_SYSTEM_SLEEP_PM_OPS(xring_pcie_suspend_noirq,
				      xring_pcie_resume_noirq)
	SET_LATE_SYSTEM_SLEEP_PM_OPS(NULL, xring_pcie_resume_early)
	.complete = xring_pcie_resume_complete,
};

#if KERNEL_VERSION(6, 12, 0) <= LINUX_VERSION_CODE
static void xring_pcie_remove(struct platform_device *pdev)
#else
static int xring_pcie_remove(struct platform_device *pdev)
#endif
{
	struct xring_pcie *xring_pcie = platform_get_drvdata(pdev);
	struct dw_pcie_rp *pp = &xring_pcie->pci->pp;

	xring_pcie_remove_debugfs(xring_pcie);
	dw_pcie_host_deinit(pp);
	xring_pcie_sys_int_deinit(xring_pcie);
	xring_pcie_phy_deinit(xring_pcie);
	xring_pcie_crg_deinit(xring_pcie);

#if KERNEL_VERSION(6, 12, 0) <= LINUX_VERSION_CODE
#else
	return 0;
#endif
}

static struct platform_device *xring_pcie_find_pdev_by_port(int port)
{
	struct platform_device *pdev = NULL;

	if ((port < XRING_PCIE_MAX_PORT) && (port >= 0) && pdev_list[port])
		pdev = pdev_list[port];

	return pdev;
}

void xring_pcie_set_smmu_dev(int port_id, struct device *smmu_dev)
{
	smmu_dev_list[port_id] = smmu_dev;
}
EXPORT_SYMBOL(xring_pcie_set_smmu_dev);

static DECLARE_RWSEM(xring_pcie_probe_rwsem);

int xring_pcie_probe_port_by_port(int port)
{
	struct platform_device *pdev;
	int ret = 0;

	down_read(&xring_pcie_probe_rwsem);

	pdev = xring_pcie_find_pdev_by_port(port);
	if (!pdev) {
		pr_err("xring-pcie: pcie platform %d device not found!\n", port);
		ret = -ENODEV;
		goto out;
	}

	dev_info(&pdev->dev, "%s:enter pcie port %d probe port\n", __func__, port);

	if (device_attach(&pdev->dev) < 0) {
		device_release_driver(&pdev->dev);
		dev_err(&pdev->dev, "%s: pcie probe fail!\n", __func__);
		ret = -ENODEV;
		goto out;
	}

out:
	up_read(&xring_pcie_probe_rwsem);
	return ret;
}
EXPORT_SYMBOL(xring_pcie_probe_port_by_port);

int xring_pcie_remove_port_by_port(int port)
{
	struct platform_device *pdev;
	int ret = 0;

	down_write(&xring_pcie_probe_rwsem);

	pdev = xring_pcie_find_pdev_by_port(port);
	if (!pdev) {
		pr_err("xring-pcie: pcie platform %d device not found!\n", port);
		ret = -ENODEV;
		goto unlock;
	}

	dev_info(&pdev->dev, "%s:enter pcie port %d remove port\n", __func__, port);

	device_release_driver(&pdev->dev);

unlock:
	up_write(&xring_pcie_probe_rwsem);
	return ret;
}
EXPORT_SYMBOL(xring_pcie_remove_port_by_port);

static void xring_pcie_save_restore_l1ss(struct xring_pcie *xring_pcie, bool save)
{
	struct dw_pcie *pci = xring_pcie->pci;
	struct device *dev = xring_pcie->dev;
	u16 l1ss_cap;

	l1ss_cap = dw_pcie_find_ext_capability(pci, PCI_EXT_CAP_ID_L1SS);

	if (save) {
		xring_pcie->saved_l1ss_ctl2 = dw_pcie_readl_dbi(pci, l1ss_cap + PCI_L1SS_CTL2);
		xring_pcie->saved_l1ss_ctl1 = dw_pcie_readl_dbi(pci, l1ss_cap + PCI_L1SS_CTL1);
		dev_info(dev, "Save L1SS CTL1=%#x, CTL2=%#x\n",
				xring_pcie->saved_l1ss_ctl1, xring_pcie->saved_l1ss_ctl2);
	} else {
		dw_pcie_writel_dbi(pci, l1ss_cap + PCI_L1SS_CTL2, xring_pcie->saved_l1ss_ctl2);
		dw_pcie_writel_dbi(pci, l1ss_cap + PCI_L1SS_CTL1, xring_pcie->saved_l1ss_ctl1);
		dev_info(dev, "Restore L1SS CTL1=%#x, CTL2=%#x\n",
				xring_pcie->saved_l1ss_ctl1, xring_pcie->saved_l1ss_ctl2);
	}
}

static void xring_pcie_save_restore_msi(struct xring_pcie *xring_pcie, bool save)
{
	struct dw_pcie *pci = xring_pcie->pci;
	struct device *dev = xring_pcie->dev;
	u32 ctrl;

	if (save) {
		for (ctrl = 0; ctrl < MAX_MSI_CTRLS; ctrl++) {
			xring_pcie->saved_msi_mask[ctrl] =
					dw_pcie_readl_dbi(pci, PCIE_MSI_INTR0_MASK +
							(ctrl * MSI_REG_CTRL_BLOCK_SIZE));
			xring_pcie->saved_msi_enable[ctrl] =
					dw_pcie_readl_dbi(pci, PCIE_MSI_INTR0_ENABLE +
							(ctrl * MSI_REG_CTRL_BLOCK_SIZE));
			dev_info(dev, "Save MSI CTRL%d MASK=%#x, ENABLE=%#x\n",
					ctrl, xring_pcie->saved_msi_mask[ctrl],
					xring_pcie->saved_msi_enable[ctrl]);
		}
	} else {
		for (ctrl = 0; ctrl < MAX_MSI_CTRLS; ctrl++) {
			dw_pcie_writel_dbi(pci, PCIE_MSI_INTR0_MASK + (ctrl * MSI_REG_CTRL_BLOCK_SIZE),
					xring_pcie->saved_msi_mask[ctrl]);
			dw_pcie_writel_dbi(pci, PCIE_MSI_INTR0_ENABLE + (ctrl * MSI_REG_CTRL_BLOCK_SIZE),
					xring_pcie->saved_msi_enable[ctrl]);
			dev_info(dev, "Restore MSI CTRL%d MASK=%#x, ENABLE=%#x\n",
					ctrl, xring_pcie->saved_msi_mask[ctrl],
					xring_pcie->saved_msi_enable[ctrl]);
		}
	}
}

static int xring_pcie_save_restore_state(struct xring_pcie *xring_pcie, bool save)
{
	struct pci_bus *bus;
	struct pci_dev *pdev;
	struct device *dev = xring_pcie->dev;

	bus = pci_find_bus(xring_pcie->port_num, 0);
	if (!bus) {
		dev_err(dev, "can not find bus>>>>%s\n", __func__);
		return -ENODEV;
	}

	pdev = pci_get_slot(bus, 0);
	if (!pdev) {
		dev_err(dev, "can not find pdev>>>>%s\n", __func__);
		return -ENODEV;
	}

	if (save)
		pci_save_state(pdev);
	else
		pci_restore_state(pdev);

	xring_pcie_save_restore_l1ss(xring_pcie, save);
	xring_pcie_save_restore_msi(xring_pcie, save);

	return 0;
}

static void xring_pcie_trigger_hot_reset(struct xring_pcie *xring_pcie, bool enable)
{
	u32 val;

	dev_info(xring_pcie->dev, "trigger hot reset %s\n", enable ? "enable" : "disable");

	val = readl(xring_pcie->pci_ctrl + XR_PCIE_HOT_RESET_CTRL);
	if (enable)
		val |= 0x1 << XR_PCIE_APP_INIT_RST_SHIFT;
	else
		val &= ~XR_PCIE_APP_INIT_RST_MASK;

	writel(val, xring_pcie->pci_ctrl + XR_PCIE_HOT_RESET_CTRL);
}

static int xring_pcie_wait_for_hot_reset(struct xring_pcie *xring_pcie)
{
	u32 val;
	int retries;

	for (retries = 0; retries < HOT_RESET_WAIT_MAX_RETRIES; retries++) {
		val = readl(xring_pcie->pci_ctrl + XR_PCIE_SMLH_LTSSM_STATE);
		if ((val & XR_PCIE_SMLH_LTSSM_STATE_MASK) == XR_PCIE_LTSSM_HOT_RESET_STATE)
			return 0;
		usleep_range(HOT_RESET_WAIT_USLEEP_MIN, HOT_RESET_WAIT_USLEEP_MAX);
	}

	dev_err(xring_pcie->dev, "wait hot reset timeout\n");

	return -ETIMEDOUT;
}

int xring_pcie_hot_reset(struct xring_pcie *xring_pcie, bool enable)
{
	struct dw_pcie *pci = xring_pcie->pci;

	dev_info(xring_pcie->dev, "enter hot reset %s\n", enable ? "enable" : "disable");

	if (enable) {
		xring_pcie_save_restore_state(xring_pcie, enable);
		xring_pcie_trigger_hot_reset(xring_pcie, enable);
		xring_pcie_wait_for_hot_reset(xring_pcie);
	} else {
		xring_pcie_trigger_hot_reset(xring_pcie, enable);
		dw_pcie_wait_for_link(pci);
		xring_pcie_save_restore_state(xring_pcie, enable);
	}

	return 0;
}

int xring_pcie_soft_off(struct pci_bus *bus)
{
	struct dw_pcie_rp *pp;
	struct dw_pcie *pci;
	struct xring_pcie *xring_pcie;

	if (!bus) {
		pr_info("xring-pcie: There is no bus, please check the host driver\n");
		return -ENODEV;
	}

	pp = bus->sysdata;
	pci = to_dw_pcie_from_pp(pp);
	xring_pcie = to_xring_pcie(pci);

	dev_info(pci->dev, "enter xring pcie soft off...\n");

	if (xring_pcie->soft_off) {
		dev_info(pci->dev, "The soft_off is true, can't soft off\n");
		return -EPERM;
	}

	xring_pcie->soft_off = true;

	xring_pcie_save_restore_state(xring_pcie, 1);
	xring_pcie_mask_sys_int(xring_pcie);
	xring_pcie_dev_rst_assert(xring_pcie);
	xring_pcie_rc_rst_assert(xring_pcie);
	xring_pcie_phy_deinit(xring_pcie);
	disable_irq(xring_pcie->sys_intr);
	xring_pcie_crg_deinit(xring_pcie);

	dev_info(pci->dev, "xring pcie soft off done\n");

	return 0;
}
EXPORT_SYMBOL(xring_pcie_soft_off);

int xring_pcie_soft_on(struct pci_bus *bus)
{
	struct dw_pcie_rp *pp;
	struct dw_pcie *pci;
	struct xring_pcie *xring_pcie;

	if (!bus) {
		pr_info("xring-pcie: There is no bus, please check the host driver\n");
		return -ENODEV;
	}

	pp = bus->sysdata;
	pci = to_dw_pcie_from_pp(pp);
	xring_pcie = to_xring_pcie(pci);

	dev_info(pci->dev, "enter xring pcie soft on...\n");

	if (!xring_pcie->soft_off)
		dev_info(pci->dev, "The soft_off is false, can't soft on\n");

	xring_pcie_crg_init(xring_pcie);

	xring_pcie_rc_rst_assert(xring_pcie);
	pci->ops->stop_link(pci);

	xring_pcie_phy_init(xring_pcie);
	xring_pcie_rc_init(pp);
	dw_pcie_setup_rc(pp);

	xring_pcie_clear_sys_int(xring_pcie);
	xring_pcie_unmask_sys_int(xring_pcie);
	enable_irq(xring_pcie->sys_intr);

	if (xring_pcie_start_link(pci)) {
		xring_pcie->soft_off = false;
		return -EFAULT;
	}

	xring_pcie_save_restore_state(xring_pcie, 0);

	xring_pcie->soft_off = false;

	dev_info(pci->dev, "xring pcie soft on done\n");

	return 0;
}
EXPORT_SYMBOL(xring_pcie_soft_on);

int xring_pcie_disable_data_trans(int port)
{
	return 0;
}
EXPORT_SYMBOL(xring_pcie_disable_data_trans);

void xring_pcie_pm_runtime_allow(int port, bool en)
{
}
EXPORT_SYMBOL(xring_pcie_pm_runtime_allow);

int xring_pcie_app_l1sub_cfg(int port, bool enable)
{
	return 0;
}
EXPORT_SYMBOL(xring_pcie_app_l1sub_cfg);

static const struct of_device_id xring_pcie_of_match[] = {
	{ .compatible = "xring,dw-pcie0" },
	{ .compatible = "xring,dw-pcie1" },
	{ .compatible = "xring,dw-pcie2" },
	{ .compatible = "xring,dw-pcie3" },
	{ .compatible = "xring,dw-pcie4" },
	{},
};

static struct platform_driver xring_pcie_driver = {
	.driver = {
		.name	= "xring-pcie",
		.of_match_table = xring_pcie_of_match,
		.pm = &xring_pcie_pm_ops,
	},
	.probe = xring_pcie_probe,
	.remove = xring_pcie_remove,
};
module_platform_driver(xring_pcie_driver);
MODULE_LICENSE("GPL v2");
MODULE_DEVICE_TABLE(of, xring_pcie_of_match);
