// SPDX-License-Identifier: GPL-2.0-only
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of_device.h>
#include <linux/of_reserved_mem.h>
#include <linux/clk.h>
#include <linux/delay.h>
#include <linux/debugfs.h>
#include <linux/version.h>
#include <dt-bindings/xring/platform-specific/pcie_ctrl.h>
#include <dt-bindings/xring/platform-specific/pcie_phy.h>
#include <soc/xring/xring_smmu_wrapper.h>
#include "../../pci.h"
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
#include "../../pci/xring_o3/dwc_c20mpsr_phy_x1_ns_pcs_raw_ext_rom.h"
#include "../../pci/xring_o3/pcie-xring.h"
#include "../../pci/pcie-xring-interface.h"
#else
#include "xring_o3/dwc_c20mpsr_phy_x1_ns_pcs_raw_ext_rom.h"
#include "xring_o3/pcie-xring.h"
#include "pcie-xring-interface.h"
#endif

static int num_lanes;
static int link_gen;

module_param(num_lanes, int, 0644);
MODULE_PARM_DESC(num_lanes, "number of lanes");
module_param(link_gen, int, 0644);
MODULE_PARM_DESC(link_gen, "max link speed");
static DEFINE_SPINLOCK(phy_reg_lock);

#define MSI_CAP_OFFSET				0x50
#define  MSI_IRQ_NUM_32				5
#define MSIX_CAP_OFFSET				0xb0
#define  MSIX_IRQ_NUM_128			0x7f
#define XRING_PCIE_CAP_OFF			0x70
#define PCI_MSI_ENABLED				0x10000
#define PCI_MSIX_ENABLED			0x80000000
#define EP_ACCESS_RC_OFFSET			0x0
#define MSI_SLV_OFFSET				0x10000

#define EP_ACCESS_RC_ATU_INDEX			0
#define MSI_ATU_INDEX				1

#define NUM_HDMA_CHANNELS			8
#define HDMA_DIR_WR				0
#define HDMA_DIR_RD				1
#define HDMA_WAIT_MAX_RETRIES			1000
#define HDMA_WAIT_USLEEP_MIN			900
#define HDMA_WAIT_USLEEP_MAX			1000
#define HDMA_EN_OFF				0x0
#define  HDMA_ENABLE				BIT(0)
#define  HDMA_DISABLE				0x0
#define HDMA_DOORBELL_OFF			0x4
#define  HDMA_DOORBELL_START			BIT(0)
#define  HDMA_DOORBELL_STOP			BIT(1)
#define HDMA_XFERSIZE_OFF			0x1c
#define PCIE_HDMA_SAR_LOWER			0x20
#define PCIE_HDMA_SAR_UPPER			0x24
#define PCIE_HDMA_DAR_LOWER			0x28
#define PCIE_HDMA_DAR_UPPER			0x2c

#define BUFFER_SIZE 32

#define BAR_INFO_ELEMENT_NUM	2
const char *bar_names[] = {"bar0", "bar1", "bar2", "bar3", "bar4", "bar5"};
struct bar_info {
	bool	editable;
	u32	type;
	u32	mask;
};

struct xring_pcie_test {
	struct device		*dev;
	u64			pci_ctrl_base;
	void __iomem		*pci_ctrl;
	void __iomem		*pcie_phy;
	void __iomem		*pcie_phy_apb0;
	void __iomem		*pci_crg;
	void __iomem		*dbi;
	void __iomem		*dbi2;
	u64			slv_base;
	void __iomem		*va_slv_base;
	void __iomem		*atu;
	void __iomem		*dma;

	int			port_num;
	int			sys_intr;
	unsigned long	flags;
	const char		*resistor_connection;
	u32			rst_intrvl;
	u32			device_vendor_id;
	int			num_lanes;
	int			link_gen;

	/* platform-specific */
	bool		phy_reg_access;
	bool		mem_sd_disable;
	bool		phy_firmware_upd;
	bool		perstn_gpio_en;
	bool		used_ctrl1;
	bool		phy_pma_control;
	bool		diffbuff_control;
	bool		aux_always_on;
	u32		rc_port_num;

	unsigned long		*hdma_channel_map;
	struct mutex hdma_lock;

	u32			hss2_clk_rate;		//kHz
	u32			axi_slv_timeout;	//ms

	int			num_crg_rst;
	struct crg_rst_info	*crg_rst_info;
	u32			hss2_powerup_n[PWR_RST_INFO_LEN];

	int			num_clks;
	struct pcie_clk_info	*pcie_clk_info;

	struct regulator	*pwr_supply;
	char		*remote_tbu_name;
	char		*remote_tbu_bypass_name;
	char		*tbu_bypass_name;

	bool	smmu_bypass;

	struct bar_info			bar_info[PCI_STD_NUM_BARS];

	/* debugfs */
	struct dentry *dev_debugfs;
	struct dentry *pcie_debugfs;
	struct dentry *raise_msi;
	struct dentry *raise_msix;
	struct dentry *ep_access_rc;
	struct dentry *bar_bind_inbound;
	struct dentry *hdma_with_check;
	struct dentry *hdma_without_check;
	struct dentry *rc_probe;
#if IS_ENABLED(CONFIG_XRING_SMMU)
	struct dentry *smmu_test;
#endif
};

static int xring_pcie_get_reg_resources(struct xring_pcie_test *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	struct platform_device *pdev = to_platform_device(dev);
	struct resource *res;

	res = platform_get_resource_byname(pdev, IORESOURCE_MEM, "pci_ctrl");
	if (res) {
		xring_pcie->pci_ctrl_base = res->start;
		xring_pcie->pci_ctrl = devm_ioremap(dev, xring_pcie->pci_ctrl_base, resource_size(res));
		if (!xring_pcie->pci_ctrl)
			return -ENOMEM;
	} else {
		dev_err(dev, "failed to get pci_ctrl resource\n");
		return -ENODEV;
	}

	res = platform_get_resource_byname(pdev, IORESOURCE_MEM, "pci_crg");
	if (res) {
		xring_pcie->pci_crg = devm_ioremap(dev, res->start, resource_size(res));
		if (!xring_pcie->pci_crg)
			return -ENOMEM;
	} else {
		dev_err(dev, "failed to get pci_crg resource\n");
		return -ENODEV;
	}

	xring_pcie->dbi = devm_platform_ioremap_resource_byname(pdev, "dbi");
	if (IS_ERR(xring_pcie->dbi))
		return PTR_ERR(xring_pcie->dbi);

	xring_pcie->dbi2 = devm_platform_ioremap_resource_byname(pdev, "dbi2");
	if (IS_ERR(xring_pcie->dbi2))
		return PTR_ERR(xring_pcie->dbi2);

	xring_pcie->atu = devm_platform_ioremap_resource_byname(pdev, "atu");
	if (IS_ERR(xring_pcie->atu))
		return PTR_ERR(xring_pcie->atu);

	xring_pcie->dma = devm_platform_ioremap_resource_byname(pdev, "dma");
	if (IS_ERR(xring_pcie->dma))
		return PTR_ERR(xring_pcie->dma);

	res = platform_get_resource_byname(pdev, IORESOURCE_MEM, "slv");
	if (res) {
		xring_pcie->slv_base = res->start;
		xring_pcie->va_slv_base = devm_ioremap(xring_pcie->dev, xring_pcie->slv_base, resource_size(res));
		if (!xring_pcie->va_slv_base)
			return -ENOMEM;
	} else {
		dev_err(xring_pcie->dev, "failed to get slv resource\n");
		return -ENODEV;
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

	return 0;
}

static int xring_pcie_parse_crg_clk(struct xring_pcie_test *xring_pcie)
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

		dev_info(dev, "clk:%s, freq:%d\n", pcie_clk_info[i].name, pcie_clk_info[i].freq);
	}

	return 0;
}

static int xring_pcie_parse_crg_rst(struct xring_pcie_test *xring_pcie)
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

		dev_info(dev, "crg_rst_name:%s, offset:0x%x, shift:%d, need_clear:%d\n",
				crg_rst_info[i].name, crg_rst_info[i].offset,
				crg_rst_info[i].shift, crg_rst_info[i].need_clear);
	}

	ret = of_property_read_u32_array(np, "hss2_powerup_n", xring_pcie->hss2_powerup_n, PWR_RST_INFO_LEN);
	if (ret)
		dev_err(dev, "Failed to parse hss2_powerup_n\n");

	dev_info(dev, "hss2_powerup_n:0x%x,0x%x\n", xring_pcie->hss2_powerup_n[0], xring_pcie->hss2_powerup_n[1]);

	return 0;
}

static void xring_pcie_get_bar_info(struct xring_pcie_test *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	u32 bar_element[BAR_INFO_ELEMENT_NUM];
	int i;
	int ret;

	for (i = 0; i < PCI_STD_NUM_BARS; i++) {
		ret = of_property_read_u32_array(dev->of_node,
				bar_names[i], bar_element, BAR_INFO_ELEMENT_NUM);
		if (ret) {
			xring_pcie->bar_info[i].editable = false;
			dev_info(dev, "bar%d: not editable\n", i);
			continue;
		}

		xring_pcie->bar_info[i].editable = true;
		xring_pcie->bar_info[i].type = bar_element[1];
		xring_pcie->bar_info[i].mask = bar_element[0];
		dev_info(dev, "bar%d: editable, type = 0x%x, mask = 0x%x\n",
			i, xring_pcie->bar_info[i].type, xring_pcie->bar_info[i].mask);
	}
}

static int xring_pcie_check_feature_support(struct xring_pcie_test *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	struct device_node *np = dev->of_node;
	int ret;
	u32 val = 0;

	ret = of_property_read_u32(np, "rc_port_num", &val);
	xring_pcie->rc_port_num = val;
	dev_info(dev, "rc_port_num:%d\n", xring_pcie->rc_port_num);

	ret = of_property_read_u32(np, "smmu_bypass", &val);
	xring_pcie->smmu_bypass = (ret == 0) ? (!!val) : false;
	dev_info(dev, "smmu_bypass:%d\n", xring_pcie->smmu_bypass);

	ret = of_property_read_u32(np, "phy_reg_accessable", &val);
	xring_pcie->phy_reg_access = (ret == 0) ? (!!val) : false;
	dev_info(dev, "phy_reg_access:%d\n", xring_pcie->phy_reg_access);

	ret = of_property_read_u32(np, "mem_sd_disable", &val);
	xring_pcie->mem_sd_disable = (ret == 0) ? (!!val) : false;
	dev_info(dev, "mem_sd_disable:%d\n", xring_pcie->mem_sd_disable);

	ret = of_property_read_u32(np, "diffbuff_control", &val);
	xring_pcie->diffbuff_control = (ret == 0) ? (!!val) : false;
	dev_info(dev, "diffbuff_control:%d\n", xring_pcie->diffbuff_control);

	ret = of_property_read_u32(np, "phy_firmware_upd", &val);
	xring_pcie->phy_firmware_upd = (ret == 0) ? (!!val) : false;
	dev_info(dev, "phy_firmware_upd:%d\n", xring_pcie->phy_firmware_upd);

	ret = of_property_read_u32(np, "used_ctrl1", &val);
	xring_pcie->used_ctrl1 = (ret == 0) ? (!!val) : false;
	dev_info(dev, "used_ctrl1: %d\n", xring_pcie->used_ctrl1);

	ret = of_property_read_u32(np, "aux_always_on", &val);
	xring_pcie->aux_always_on = (ret == 0) ? (!!val) : false;
	dev_info(dev, "aux_always_on: %d\n", xring_pcie->aux_always_on);

	ret = of_property_read_string(np, "resistor_connection", &xring_pcie->resistor_connection);
	if (ret)
		dev_err(dev, "failed to get resistor_connection, use default config: series\n");

	return 0;
}

static int xring_pcie_get_resources(struct xring_pcie_test *xring_pcie, struct platform_device *pdev)
{
	struct device *dev = xring_pcie->dev;
	struct device_node *np = dev_of_node(xring_pcie->dev);
	int ret;
	const char *tbu_bypass_name;
	const char *remote_tbu_name;
	const char *remote_tbu_bypass_name;

	ret = xring_pcie_check_feature_support(xring_pcie);
	if (ret)
		return ret;

	xring_pcie->pwr_supply = devm_regulator_get(dev, "power");
	if (IS_ERR(xring_pcie->pwr_supply)) {
		dev_err(dev, "get power-supply failed(%ld)\n", PTR_ERR(xring_pcie->pwr_supply));
		return PTR_ERR(xring_pcie->pwr_supply);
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

	if (num_lanes) {
		xring_pcie->num_lanes = num_lanes;
	} else {
		ret = of_property_read_u32(np, "num-lanes", &xring_pcie->num_lanes);
		if (ret)
			dev_err(dev, "Failed to parse num-lanes, use default val: 2\n");
	}

	if (link_gen)
		xring_pcie->link_gen = link_gen;
	else
		xring_pcie->link_gen = of_pci_get_max_link_speed(np);

	ret = of_reserved_mem_device_init(&pdev->dev);
	if (ret)
		dev_err(dev, "Failed to parse reserved mem. Alloc 32-bit msi-data may fail\n");

	xring_pcie_get_bar_info(xring_pcie);

	ret = of_property_read_string(np, "tbu_bypass_name", &tbu_bypass_name);
	if (ret) {
		dev_err(dev, "Failed to parse tbu_bypass_name\n");
		return ret;
	}

	ret = of_property_read_string(np, "remote_tbu_name", &remote_tbu_name);
	if (ret) {
		dev_err(dev, "Failed to parse remote_tbu_name\n");
		return ret;
	}

	ret = of_property_read_string(np, "remote_tbu_bypass_name", &remote_tbu_bypass_name);
	if (ret) {
		dev_err(dev, "Failed to parse remote_tbu_bypass_name\n");
		return ret;
	}

	xring_pcie->tbu_bypass_name = devm_kstrdup(dev, tbu_bypass_name, GFP_KERNEL);
	xring_pcie->remote_tbu_name = devm_kstrdup(dev, remote_tbu_name, GFP_KERNEL);
	xring_pcie->remote_tbu_bypass_name = devm_kstrdup(dev, remote_tbu_bypass_name, GFP_KERNEL);

	return 0;
}

static int xring_pcie_clk_enable(struct xring_pcie_test *xring_pcie)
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

static void xring_pcie_clk_disable(struct xring_pcie_test *xring_pcie)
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

static void xring_pcie_crg_rst_init(struct xring_pcie_test *xring_pcie)
{
	int i;

	for (i = 0; i < xring_pcie->num_crg_rst; i++)
		writel((0x1 << xring_pcie->crg_rst_info[i].shift),
			xring_pcie->pci_crg + xring_pcie->crg_rst_info[i].offset);

	dev_info(xring_pcie->dev, "pcie CRG rst init.\n");
}

static void xring_pcie_crg_rst_deinit(struct xring_pcie_test *xring_pcie)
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

static void xring_pcie_powerup_rst_deassert(struct xring_pcie_test *xring_pcie)
{
	writel((0x1 << xring_pcie->hss2_powerup_n[1]),
		xring_pcie->pci_crg + xring_pcie->hss2_powerup_n[0]);

	dev_info(xring_pcie->dev, "pcie powerup_n deassert\n");
}

static void xring_pcie_powerup_rst_assert(struct xring_pcie_test *xring_pcie)
{
	writel((0x1 << xring_pcie->hss2_powerup_n[1]),
		xring_pcie->pci_crg + xring_pcie->hss2_powerup_n[0] + 0x4);

	dev_info(xring_pcie->dev, "pcie powerup_n assert\n");
}

static int xring_pcie_crg_init(struct xring_pcie_test *xring_pcie)
{
	int ret;

	ret = regulator_enable(xring_pcie->pwr_supply);
	if (ret) {
		dev_err(xring_pcie->dev, "Failed to enable power supply\n");
		return ret;
	}

	ret = xring_pcie_clk_enable(xring_pcie);
	if (ret)
		return ret;

	xring_pcie_crg_rst_init(xring_pcie);

	return 0;
}

static void xring_pcie_crg_deinit(struct xring_pcie_test *xring_pcie)
{
	xring_pcie_crg_rst_deinit(xring_pcie);
	xring_pcie_clk_disable(xring_pcie);
	regulator_disable(xring_pcie->pwr_supply);
}

static int xring_pcie_noc_link_enable(struct xring_pcie_test *xring_pcie)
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

static int xring_pcie_wait_sram_init_done(struct xring_pcie_test *xring_pcie)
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

static void xring_pcie_noc_link_disable(struct xring_pcie_test *xring_pcie)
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

static int xring_pcie_mem_sdds_disable(struct xring_pcie_test *xring_pcie)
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

	dev_info(dev, "mem sd/ds disable success\n");

	return 0;
}

static void xring_pcie_mem_sdds_enable(struct xring_pcie_test *xring_pcie)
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

static void xring_pcie_ep_rst_deassert(struct xring_pcie_test *xring_pcie)
{
	u32 reg;

	reg = readl(xring_pcie->pci_ctrl + XR_PCIE_PERST_N_OVERRIDE);
	reg |= (0x1 << XR_PCIE_PERST_N_SRC_OVER_SHIFT);
	writel(reg, xring_pcie->pci_ctrl + XR_PCIE_PERST_N_OVERRIDE);

	dev_info(xring_pcie->dev, "pcie perst_n deassert done\n");
}

static void xring_pcie_ep_rst_assert(struct xring_pcie_test *xring_pcie)
{
	u32 reg;

	reg = readl(xring_pcie->pci_ctrl + XR_PCIE_PERST_N_OVERRIDE);
	reg &= ~XR_PCIE_PERST_N_SRC_OVER_MASK;
	writel(reg, xring_pcie->pci_ctrl + XR_PCIE_PERST_N_OVERRIDE);

	dev_info(xring_pcie->dev, "pcie perst_n assert done\n");
}

static void xring_pcie_enable_repeat_clk(struct xring_pcie_test *xring_pcie)
{
	u32 val;

	writel(1, xring_pcie->pcie_phy + XR_PCIE_PHY_REPEAT_CLK);

	val = readl(xring_pcie->pcie_phy + XR_PCIE_PHY_MISC_CFG1);
	val |= 0x1 << XR_PCIE_PHY0_REF_REPEAT_CLK_EN_SHIFT;
	writel(val, xring_pcie->pcie_phy + XR_PCIE_PHY_MISC_CFG1);
}

static int pcie_sub_used_ctrl1_cfg(struct xring_pcie_test *xring_pcie)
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

	dev_info(dev, "pcie sub %d used ctrl1.\n", sub_id);

	return 0;
}

static void xring_pcie_resistor_conn_parallel(struct xring_pcie_test *xring_pcie)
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

	dev_info(xring_pcie->dev, "set resistor connection to parallel\n");
}

static void xring_pcie_phy_link_num_cfg(struct xring_pcie_test *xring_pcie)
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
	val |= 0x1 << XR_PCIE_PHY1_SRC_SEL_SHIFT;
	writel(val, xring_pcie->pcie_phy + XR_PCIE_PHY_LINE1_CFG);

	spin_unlock_irqrestore(&phy_reg_lock, xring_pcie->flags);
}

static void xring_pcie_phy_pg_mode_cfg(struct xring_pcie_test *xring_pcie)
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

static void xring_pcie_sram_load_done(struct xring_pcie_test *xring_pcie, bool state)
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

static int xring_pcie_sram_boot_x1(struct xring_pcie_test *xring_pcie, int phy_id)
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

static int xring_pcie_diffbuff_powerup(struct xring_pcie_test *xring_pcie)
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

static void xring_pcie_diffbuff_powerdown(struct xring_pcie_test *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	void __iomem *pcie_eth_sctrl;
	u32 val;

	if (xring_pcie->port_num >= ARRAY_SIZE(xr_pcie_diffbuf_cfg)) {
		dev_err(xring_pcie->dev, "port_num = %d is out of range\n", xring_pcie->port_num);
		return;
	}

	pcie_eth_sctrl = devm_ioremap(dev, PCIE_ETH_SYS_SCTRL_BASE, PCIE_ETH_SYS_SCTRL_SIZE);
	if (!pcie_eth_sctrl) {
		dev_err(dev, "ioremap pcie_eth_sctrl failed\n");
		return;
	}

	val = readl(pcie_eth_sctrl + xr_pcie_diffbuf_cfg[xring_pcie->port_num]);
	val |= 0x1 << xr_pcie_diffbuf_pull_down_en_shift[xring_pcie->port_num];
	writel(val, pcie_eth_sctrl + xr_pcie_diffbuf_cfg[xring_pcie->port_num]);

	devm_iounmap(dev, pcie_eth_sctrl);

	dev_info(dev, "diffbuff powerdown, port_num = %d\n", xring_pcie->port_num);
}

static int xring_pcie_phy_x2_rst_deassert(struct xring_pcie_test *xring_pcie)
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

static int xring_pcie_sram_boot_mode(struct xring_pcie_test *xring_pcie)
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

static int xring_pcie_phy_rom_boot(struct xring_pcie_test *xring_pcie)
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

static int xring_pcie_phy_init(struct xring_pcie_test *xring_pcie)
{
	int ret;
	u32 reg;

	/* change device_type as ep */
	reg = readl(xring_pcie->pci_ctrl + XR_PCIE_DEVICE_TYPE);
	reg &= ~XR_PCIE_DEVICE_TYPE_MASK;
	reg |= (XR_PCIE_DEVICE_TYPE_EP << XR_PCIE_DEVICE_TYPE_SHIFT);
	writel(reg, xring_pcie->pci_ctrl + XR_PCIE_DEVICE_TYPE);

	/* perst_n src sel */
	reg = readl(xring_pcie->pci_ctrl + XR_PCIE_PERST_N_OVERRIDE);
	reg |= (0x1 << XR_PCIE_PERST_N_SRC_SEL_SHIFT);
	writel(reg, xring_pcie->pci_ctrl + XR_PCIE_PERST_N_OVERRIDE);

	if (xring_pcie->mem_sd_disable) {
		ret = xring_pcie_mem_sdds_disable(xring_pcie);
		if (ret)
			return ret;
	}

	if (xring_pcie->used_ctrl1)
		pcie_sub_used_ctrl1_cfg(xring_pcie);

	ret = xring_pcie_noc_link_enable(xring_pcie);
	if (ret)
		return ret;

	if (xring_pcie->phy_reg_access) {
		if ((strcasecmp(xring_pcie->resistor_connection, "parallel") == 0))
			xring_pcie_resistor_conn_parallel(xring_pcie);

		xring_pcie_phy_link_num_cfg(xring_pcie);

		xring_pcie_phy_pg_mode_cfg(xring_pcie);

		if (xring_pcie->diffbuff_control) {
			ret = xring_pcie_diffbuff_powerup(xring_pcie);
			if (ret)
				return ret;
		}

		if (xring_pcie->phy_firmware_upd)
			xring_pcie_sram_boot_mode(xring_pcie);
		else
			xring_pcie_phy_rom_boot(xring_pcie);

	} else
		xring_pcie_powerup_rst_deassert(xring_pcie);

	xring_pcie_ep_rst_deassert(xring_pcie);

	return 0;
}

static void xring_pcie_phy_deinit(struct xring_pcie_test *xring_pcie)
{
	xring_pcie_noc_link_disable(xring_pcie);

	if (xring_pcie->mem_sd_disable)
		xring_pcie_mem_sdds_enable(xring_pcie);

	if (xring_pcie->diffbuff_control)
		xring_pcie_diffbuff_powerdown(xring_pcie);

	xring_pcie_powerup_rst_assert(xring_pcie);
	xring_pcie_ep_rst_assert(xring_pcie);
}

static void xring_pcie_timeout_cfg(struct xring_pcie_test *xring_pcie)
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
	dev_info(xring_pcie->dev, "axi slv timeout cfg: %d ms, axi_slv_clk_rate:%d kHz\n",
		axi_slv_timeout, axi_slv_clk_rate);

	ret = device_property_read_u32(dev, "apb_clk_rate", &apb_clk_rate);
	if (ret)
		apb_clk_rate = APB_CLK_RATE_KHZ;

	ret = device_property_read_u32(dev, "apb_timeout", &apb_timeout);
	if (ret)
		apb_timeout = APB_TIMEOUT_MS;

	writel(apb_clk_rate * apb_timeout, xring_pcie->pci_ctrl + XR_PCIE_SC_APB_TIMEOUT_CFG);
	dev_info(xring_pcie->dev, "apb timeout cfg: %d ms, apb_clk_rate:%d kHz\n",
		apb_timeout, apb_clk_rate);
}

static int xring_pcie_tbu_bypass(struct xring_pcie_test *xring_pcie, bool enable)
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

static void xring_pcie_dbi_ro_wr_en(struct xring_pcie_test *xring_pcie)
{
	u32 reg;
	u32 val;

	reg = PCIE_MISC_CONTROL_1_OFF;
	val = readl(xring_pcie->dbi + reg);
	val |= PCIE_DBI_RO_WR_EN;
	writel(val, xring_pcie->dbi + reg);
}

static void xring_pcie_dbi_ro_wr_dis(struct xring_pcie_test *xring_pcie)
{
	u32 reg;
	u32 val;

	reg = PCIE_MISC_CONTROL_1_OFF;
	val = readl(xring_pcie->dbi + reg);
	val &= ~PCIE_DBI_RO_WR_EN;
	writel(val, xring_pcie->dbi + reg);
}

static void xring_pcie_clear_bar(struct xring_pcie_test *xring_pcie)
{
	u32 reg;
	int i;

	for (i = 0; i < PCI_STD_NUM_BARS; i++) {
		if (xring_pcie->bar_info[i].editable == true) {
			reg = PCI_BASE_ADDRESS_0 + (4 * i);
			writel(0x0, xring_pcie->dbi2 + reg);
			writel(0x0, xring_pcie->dbi + reg);
		}
	}
}

static void xring_pcie_set_bar(struct xring_pcie_test *xring_pcie)
{
	u32 reg;
	int i;

	for (i = 0; i < PCI_STD_NUM_BARS; i++) {
		if (xring_pcie->bar_info[i].editable == true) {
			reg = PCI_BASE_ADDRESS_0 + (4 * i);
			writel(xring_pcie->bar_info[i].mask, xring_pcie->dbi2 + reg);
			writel(xring_pcie->bar_info[i].type, xring_pcie->dbi + reg);
		}
	}
}

static void xring_pcie_set_msi_num(struct xring_pcie_test *xring_pcie)
{
	u32 val;

	val = readl(xring_pcie->dbi + MSI_CAP_OFFSET + 0x0);
	val &= ~(PCI_MSI_FLAGS_QMASK << 16);
	val |= ((MSI_IRQ_NUM_32 << 1) & PCI_MSI_FLAGS_QMASK) << 16;
	writel(val, xring_pcie->dbi + MSI_CAP_OFFSET + 0x0);
}

static void xring_pcie_set_msix_num(struct xring_pcie_test *xring_pcie)
{
	u32 val;

	val = readl(xring_pcie->dbi + MSIX_CAP_OFFSET + 0x0);
	val &= ~(PCI_MSIX_FLAGS_QSIZE << 16);
	val |= (MSIX_IRQ_NUM_128 & PCI_MSIX_FLAGS_QSIZE) << 16;
	writel(val, xring_pcie->dbi + MSIX_CAP_OFFSET + 0x0);
}

static void xring_pcie_link_set_max_speed(struct xring_pcie_test *xring_pcie)
{
	u32 cap, ctrl2, link_speed;
	u8 offset = XRING_PCIE_CAP_OFF;

	cap = readl(xring_pcie->dbi + offset + PCI_EXP_LNKCAP);
	ctrl2 = readl(xring_pcie->dbi + offset + PCI_EXP_LNKCTL2);
	ctrl2 &= ~PCI_EXP_LNKCTL2_TLS;

	switch (pcie_link_speed[xring_pcie->link_gen]) {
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

	writel(ctrl2 | link_speed, xring_pcie->dbi + offset + PCI_EXP_LNKCTL2);
	cap &= ~((u32)PCI_EXP_LNKCAP_SLS);
	writel(cap | link_speed, xring_pcie->dbi + offset + PCI_EXP_LNKCAP);
}

static void xring_pcie_link_set_max_link_width(struct xring_pcie_test *xring_pcie)
{
	u32 lnkcap, lwsc, plc;
	u8 cap;

	if (!xring_pcie->num_lanes)
		return;

	/* Set the number of lanes */
	plc = readl(xring_pcie->dbi + PCIE_PORT_LINK_CONTROL);
	plc &= ~PORT_LINK_FAST_LINK_MODE;
	plc &= ~PORT_LINK_MODE_MASK;

	/* Set link width speed control register */
	lwsc = readl(xring_pcie->dbi + PCIE_LINK_WIDTH_SPEED_CONTROL);
	lwsc &= ~PORT_LOGIC_LINK_WIDTH_MASK;

	switch (xring_pcie->num_lanes) {
	case 1:
		plc |= PORT_LINK_MODE_1_LANES;
		lwsc |= PORT_LOGIC_LINK_WIDTH_1_LANES;
		break;
	case 2:
		plc |= PORT_LINK_MODE_2_LANES;
		lwsc |= PORT_LOGIC_LINK_WIDTH_2_LANES;
		break;
	case 4:
		plc |= PORT_LINK_MODE_4_LANES;
		lwsc |= PORT_LOGIC_LINK_WIDTH_4_LANES;
		break;
	case 8:
		plc |= PORT_LINK_MODE_8_LANES;
		lwsc |= PORT_LOGIC_LINK_WIDTH_8_LANES;
		break;
	default:
		dev_err(xring_pcie->dev, "num-lanes %u: invalid value\n", xring_pcie->num_lanes);
		return;
	}

	writel(plc, xring_pcie->dbi + PCIE_PORT_LINK_CONTROL);
	writel(lwsc, xring_pcie->dbi + PCIE_LINK_WIDTH_SPEED_CONTROL);
	cap = XRING_PCIE_CAP_OFF;
	lnkcap = readl(xring_pcie->dbi + cap + PCI_EXP_LNKCAP);
	lnkcap &= ~PCI_EXP_LNKCAP_MLW;
	lnkcap |= FIELD_PREP(PCI_EXP_LNKCAP_MLW, xring_pcie->num_lanes);
	writel(lnkcap, xring_pcie->dbi + cap + PCI_EXP_LNKCAP);
}

static void xring_pcie_l12_doze_en(struct xring_pcie_test *xring_pcie)
{
	u32 reg;

	writel(0, xring_pcie->pci_ctrl + PCIE_CTRL_MASK_L12_DOZE);

	reg = readl(xring_pcie->pci_ctrl + PCIE_CTRL_APP_DOZE12_EN);
	reg |= 1 << PCIE_CTRL_APP_DOZE12_EN_APP_DOZE1_EN_SHIFT;
	writel(reg, xring_pcie->pci_ctrl + PCIE_CTRL_APP_DOZE12_EN);
}

static int xring_pcie_control_init(struct xring_pcie_test *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	int ret;

	xring_pcie_timeout_cfg(xring_pcie);

	if (xring_pcie->smmu_bypass) {
		ret = xring_pcie_tbu_bypass(xring_pcie, XR_PCIE_SMMU_BYPASS_ENABLE);
		if (ret) {
			dev_err(dev, "failed to bypass %s\n", xring_pcie->tbu_bypass_name);
			return ret;
		}
	}

	xring_pcie_ep_rst_deassert(xring_pcie);

	xring_pcie_dbi_ro_wr_en(xring_pcie);

	if (!of_property_read_u32(xring_pcie->dev->of_node, "device-vendor-id", &xring_pcie->device_vendor_id))
		writel(xring_pcie->device_vendor_id, xring_pcie->dbi + PCI_VENDOR_ID);

	xring_pcie_clear_bar(xring_pcie);
	xring_pcie_set_bar(xring_pcie);

	xring_pcie_set_msi_num(xring_pcie);
	xring_pcie_set_msix_num(xring_pcie);

	if (xring_pcie->link_gen)
		xring_pcie_link_set_max_speed(xring_pcie);

	xring_pcie_link_set_max_link_width(xring_pcie);

	xring_pcie_dbi_ro_wr_dis(xring_pcie);

	xring_pcie_l12_doze_en(xring_pcie);

	return 0;
}

static void xring_pcie_control_deinit(struct xring_pcie_test *xring_pcie)
{
}

static irqreturn_t xring_pcie_sys_irq_handler(int irq, void *arg)
{
	struct xring_pcie_test *xring_pcie = arg;
	u32 reg;

	reg = readl(xring_pcie->pci_ctrl + XR_PCIE_RC_TO_EP_INT_STATUS);
	writel(reg, xring_pcie->pci_ctrl + XR_PCIE_RC_TO_EP_INT_RAW);

	dev_info(xring_pcie->dev, "rc to ep int triggered: 0x%x\n", reg);

	return IRQ_HANDLED;
}

static void xring_pcie_unmask_sys_int(struct xring_pcie_test *xring_pcie)
{
	struct device *dev = xring_pcie->dev;

	writel(0x0, xring_pcie->pci_ctrl + XR_PCIE_RC_TO_EP_INT_MASK);

	dev_info(dev, "unmask sys int\n");
}

static void xring_pcie_mask_sys_int(struct xring_pcie_test *xring_pcie)
{
	struct device *dev = xring_pcie->dev;

	writel(0xffffffff, xring_pcie->pci_ctrl + XR_PCIE_RC_TO_EP_INT_MASK);

	dev_info(dev, "mask all sys int\n");
}

static int xring_pcie_sys_int_init(struct xring_pcie_test *xring_pcie, struct platform_device *pdev)
{
	int ret;
	struct device *dev = xring_pcie->dev;

	xring_pcie->sys_intr = platform_get_irq_byname(pdev, "sys_intr");
	if (xring_pcie->sys_intr < 0)
		return xring_pcie->sys_intr;

	ret = devm_request_irq(dev, xring_pcie->sys_intr, xring_pcie_sys_irq_handler,
				IRQF_SHARED, "xring-pcie-test-sys", xring_pcie);
	if (ret) {
		dev_err(dev, "failed to request sys irq\n");
		return ret;
	}

	xring_pcie_unmask_sys_int(xring_pcie);

	return 0;
}

static void xring_pcie_sys_int_deinit(struct xring_pcie_test *xring_pcie)
{
	xring_pcie_mask_sys_int(xring_pcie);
	devm_free_irq(xring_pcie->dev, xring_pcie->sys_intr, xring_pcie);
}

static int xring_pcie_wait_for_phystatus(struct xring_pcie_test *xring_pcie)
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

static void xring_pcie_start_link(struct xring_pcie_test *xring_pcie)
{
	u32 reg;
	int ret;

	ret = xring_pcie_wait_for_phystatus(xring_pcie);
	if (ret)
		return;

	reg = readl(xring_pcie->pci_ctrl + XR_PCIE_SII_GENERAL_CORE_CTRL);
	reg |= (0x1 << XR_PCIE_APP_LTSSM_ENABLE_SHIFT);
	writel(reg, xring_pcie->pci_ctrl + XR_PCIE_SII_GENERAL_CORE_CTRL);

	dev_info(xring_pcie->dev, "EP app ltssm enable.\n");
}

static void xring_pcie_stop_link(struct xring_pcie_test *xring_pcie)
{
	u32 reg;

	reg = readl(xring_pcie->pci_ctrl + XR_PCIE_SII_GENERAL_CORE_CTRL);
	reg &= ~XR_PCIE_APP_LTSSM_ENABLE_MASK;
	writel(reg, xring_pcie->pci_ctrl + XR_PCIE_SII_GENERAL_CORE_CTRL);

	dev_info(xring_pcie->dev, "EP app ltssm disable.\n");
}

static int xring_pcie_prog_outbound_atu(struct xring_pcie_test *xring_pcie, int index, int type,
					u64 cpu_addr, u64 pci_addr, u64 size)
{
	u32 retries, val;
	u32 offset = index << 9;
	u64 limit_addr = cpu_addr + size - 1;

	writel(lower_32_bits(cpu_addr), xring_pcie->atu + offset + PCIE_ATU_UNR_LOWER_BASE);
	writel(upper_32_bits(cpu_addr), xring_pcie->atu + offset + PCIE_ATU_UNR_UPPER_BASE);
	writel(lower_32_bits(limit_addr), xring_pcie->atu + offset + PCIE_ATU_UNR_LOWER_LIMIT);
	writel(upper_32_bits(limit_addr), xring_pcie->atu + offset + PCIE_ATU_UNR_UPPER_LIMIT);
	writel(lower_32_bits(pci_addr), xring_pcie->atu + offset + PCIE_ATU_UNR_LOWER_TARGET);
	writel(upper_32_bits(pci_addr), xring_pcie->atu + offset + PCIE_ATU_UNR_UPPER_TARGET);

	val = type;
	if (upper_32_bits(limit_addr) > upper_32_bits(cpu_addr))
		val |= PCIE_ATU_INCREASE_REGION_SIZE;

	writel(val, xring_pcie->atu + offset + PCIE_ATU_UNR_REGION_CTRL1);
	writel(PCIE_ATU_ENABLE, xring_pcie->atu + offset + PCIE_ATU_UNR_REGION_CTRL2);

	for (retries = 0; retries < LINK_WAIT_MAX_IATU_RETRIES; retries++) {
		val = readl(xring_pcie->atu + offset + PCIE_ATU_UNR_REGION_CTRL2);
		if (val & PCIE_ATU_ENABLE)
			return 0;
		mdelay(LINK_WAIT_IATU);
	}
	dev_err(xring_pcie->dev, "Outbound iATU is not being enabled\n");

	return -ENOMEM;
}

static void xring_pcie_disable_outbound_atu(struct xring_pcie_test *xring_pcie, int index)
{
	u32 offset = index << 9;

	writel(0, xring_pcie->atu + offset + PCIE_ATU_UNR_REGION_CTRL2);
}

static int xring_pcie_prog_inbound_atu(struct xring_pcie_test *xring_pcie, int index, int type,
					dma_addr_t cpu_addr, int bar_num)
{
	u32 retries, val;
	u32 offset = (index << 9) | BIT(8);

	writel(lower_32_bits(cpu_addr), xring_pcie->atu + offset + PCIE_ATU_UNR_LOWER_TARGET);
	writel(upper_32_bits(cpu_addr), xring_pcie->atu + offset + PCIE_ATU_UNR_UPPER_TARGET);

	writel(type, xring_pcie->atu + offset + PCIE_ATU_UNR_REGION_CTRL1);
	writel(PCIE_ATU_ENABLE | PCIE_ATU_FUNC_NUM_MATCH_EN | PCIE_ATU_BAR_MODE_ENABLE | (bar_num << 8),
			xring_pcie->atu + offset + PCIE_ATU_UNR_REGION_CTRL2);

	for (retries = 0; retries < LINK_WAIT_MAX_IATU_RETRIES; retries++) {
		val = readl(xring_pcie->atu + offset + PCIE_ATU_UNR_REGION_CTRL2);
		if (val & PCIE_ATU_ENABLE)
			return 0;
		mdelay(LINK_WAIT_IATU);
	}
	dev_err(xring_pcie->dev, "Iutbound iATU is not being enabled\n");

	return -ENOMEM;
}

static void xring_pcie_hdma_config(struct xring_pcie_test *xring_pcie, int index, int direction,
				dma_addr_t sar, dma_addr_t dar, u32 size)
{
	int offset;

	if (direction == HDMA_DIR_WR)
		offset = index << 9;
	else if (direction == HDMA_DIR_RD)
		offset = (index << 9) | BIT(8);
	else
		return;

	writel(lower_32_bits(sar), xring_pcie->dma + offset + PCIE_HDMA_SAR_LOWER);
	writel(upper_32_bits(sar), xring_pcie->dma + offset + PCIE_HDMA_SAR_UPPER);
	writel(lower_32_bits(dar), xring_pcie->dma + offset + PCIE_HDMA_DAR_LOWER);
	writel(upper_32_bits(dar), xring_pcie->dma + offset + PCIE_HDMA_DAR_UPPER);
	writel(size, xring_pcie->dma + offset + HDMA_XFERSIZE_OFF);
	writel(HDMA_ENABLE, xring_pcie->dma + offset + HDMA_EN_OFF);
}

static void xring_pcie_hdma_disable(struct xring_pcie_test *xring_pcie, int index, int direction)
{
	int offset;

	if (direction == HDMA_DIR_WR)
		offset = index << 9;
	else if (direction == HDMA_DIR_RD)
		offset = (index << 9) | BIT(8);
	else
		return;

	writel(HDMA_DISABLE, xring_pcie->dma + offset + HDMA_EN_OFF);
}

static void xring_pcie_hdma_start(struct xring_pcie_test *xring_pcie, int index, int direction)
{
	int offset;

	if (direction == HDMA_DIR_WR)
		offset = index << 9;
	else if (direction == HDMA_DIR_RD)
		offset = (index << 9) | BIT(8);
	else
		return;

	writel(HDMA_DOORBELL_START, xring_pcie->dma + offset + HDMA_DOORBELL_OFF);
}

static int wait_for_hdma_done(struct xring_pcie_test *xring_pcie, int index, int direction)
{
	u32 size;
	int retries;
	int offset;

	if (direction == HDMA_DIR_WR)
		offset = index << 9;
	else if (direction == HDMA_DIR_RD)
		offset = (index << 9) | BIT(8);
	else
		return -EINVAL;

	for (retries = 0; retries < HDMA_WAIT_MAX_RETRIES; retries++) {
		size = readl(xring_pcie->dma + offset + HDMA_XFERSIZE_OFF);
		if (size == 0)
			return 0;

		mdelay(LINK_WAIT_IATU);
	}
	dev_err(xring_pcie->dev, "HDMA trans not done in 1s. direction:%d, size:0x%x\n", direction, size);

	return -ENOMEM;
}

static int xring_pcie_hdma_check(struct xring_pcie_test *xring_pcie, void *sar, void *dar, u32 size)
{
	int offset = 0;
	u32 hdma_sar_val, hdma_dar_val;

	dev_info(xring_pcie->dev, "hdma compare dar and sar data...\n");
	while (offset < size) {
		hdma_sar_val = readl(sar + offset);
		hdma_dar_val = readl(dar + offset);

		if (hdma_sar_val != hdma_dar_val) {
			dev_err(xring_pcie->dev, "hdma check fail!!! offset:0x%x, sar:0x%x, dar:0x%x\n",
					offset, hdma_sar_val, hdma_dar_val);
			return -EINVAL;
		}

		offset += 4;
	}

	dev_info(xring_pcie->dev, "hdma check success!\n");

	return 0;
}

static ssize_t xring_pcie_raise_msi_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	struct xring_pcie_test *xring_pcie = file->private_data;

	dev_info(xring_pcie->dev, "raise msi: echo [irq_num] > raise_msi.(1-32)\n");
	return 0;
}

static int xring_pcie_parse_user_buf(struct xring_pcie_test *xring_pcie, const char __user *user_buf, size_t count)
{
	int val;
	char content[BUFFER_SIZE];

	if (copy_from_user(content, user_buf, count))
		return -EFAULT;

	content[count] = '\0';
	if (kstrtoint(content, 0, &val) < 0) {
		dev_err(xring_pcie->dev, "%s: %d unexpect.\n", __func__, val);
		return -EFAULT;
	}

	return val;
}

static ssize_t xring_pcie_raise_msi_write(struct file *file, const char __user *buf, size_t count, loff_t *ppos)
{
	struct xring_pcie_test *xring_pcie = file->private_data;
	int irq_num;
	u32 msg_addr_lower, msg_addr_upper;
	u32 msg_ctrl, msg_data;
	u64 msg_addr;
	bool has_upper;
	int ret;

	irq_num = xring_pcie_parse_user_buf(xring_pcie, buf, count);
	if (irq_num < 0)
		return irq_num;

	if ((irq_num <= 0) || (irq_num > 32)) {
		dev_err(xring_pcie->dev, "msi irq num invalid value:%d!\n", irq_num);
		return -EFAULT;
	}

	msg_ctrl = readl(xring_pcie->dbi + MSI_CAP_OFFSET + 0x0);
	if (!(msg_ctrl & PCI_MSI_ENABLED)) {
		dev_err(xring_pcie->dev, "No IRQ is requested for msi yet. Please echo msi_alloc first,val = 0x%x", msg_ctrl);
		return count;
	}

	has_upper = !!(msg_ctrl & (PCI_MSI_FLAGS_64BIT << 16));
	msg_addr_lower = readl(xring_pcie->dbi + MSI_CAP_OFFSET + PCI_MSI_ADDRESS_LO);
	if (has_upper) {
		msg_addr_upper = readl(xring_pcie->dbi + MSI_CAP_OFFSET + PCI_MSI_ADDRESS_HI);
		msg_data = readl(xring_pcie->dbi + MSI_CAP_OFFSET + PCI_MSI_DATA_64);

	} else {
		msg_addr_upper = 0;
		msg_data = readl(xring_pcie->dbi + MSI_CAP_OFFSET + PCI_MSI_DATA_32);
	}

	msg_data = msg_data & 0xffff;
	msg_addr = ((u64)msg_addr_upper) << 32 | (msg_addr_lower);
	ret = xring_pcie_prog_outbound_atu(xring_pcie, MSI_ATU_INDEX, PCIE_ATU_TYPE_MEM,
					(u64)(xring_pcie->slv_base + MSI_SLV_OFFSET), msg_addr, SZ_4K);
	if (ret)
		return ret;

	writel(msg_data | (irq_num - 1), xring_pcie->va_slv_base + MSI_SLV_OFFSET);
	xring_pcie_disable_outbound_atu(xring_pcie, MSI_ATU_INDEX);

	return count;
}

static ssize_t xring_pcie_raise_msix_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	struct xring_pcie_test *xring_pcie = file->private_data;

	dev_info(xring_pcie->dev, "raise msix: echo [irq_num] > raise_msix.(1-128)\n");

	return 0;
}

static ssize_t xring_pcie_raise_msix_write(struct file *file, const char __user *buf, size_t count, loff_t *ppos)
{
	struct xring_pcie_test *xring_pcie = file->private_data;
	int irq_num;
	u32 val;

	irq_num = xring_pcie_parse_user_buf(xring_pcie, buf, count);
	if (irq_num < 0)
		return irq_num;

	if ((irq_num <= 0) || (irq_num > 128)) {
		dev_err(xring_pcie->dev, "msi irq num invalid value:%d!\n", irq_num);
		return -EFAULT;
	}

	val = readl(xring_pcie->dbi + MSIX_CAP_OFFSET);
	if (!(val & PCI_MSIX_ENABLED)) {
		dev_err(xring_pcie->dev, "No IRQ is requested for msix yet. Please echo msix_alloc first");
		return count;
	}

	writel((irq_num - 1), xring_pcie->dbi + PCIE_MSIX_DOORBELL);

	return count;
}

static ssize_t xring_pcie_ep_access_rc_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	struct xring_pcie_test *xring_pcie = file->private_data;

	dev_info(xring_pcie->dev, "test ep access rc mem: echo [size] > ep_access_rc.(size should be 4k aligned)\n");

	return 0;
}

static ssize_t xring_pcie_ep_access_rc_write(struct file *file, const char __user *buf, size_t count, loff_t *ppos)
{
	struct xring_pcie_test *xring_pcie = file->private_data;
	int size;
	void __iomem	*va_target_addr;
	dma_addr_t phy_target_addr;
	int offset = 0;
	u32 init_data;
	u32 slv_data, ddr_data;
	int ret;

	size = xring_pcie_parse_user_buf(xring_pcie, buf, count);
	if (size < 0)
		return size;

	if (size & (SZ_4K - 1)) {
		dev_err(xring_pcie->dev, "size should be 4k aligned!\n");
		return -EFAULT;
	}

	va_target_addr = dma_alloc_coherent(xring_pcie->dev, size, &phy_target_addr, GFP_KERNEL);
	if (!va_target_addr)
		return -ENOMEM;

	ret = xring_pcie_prog_outbound_atu(xring_pcie, EP_ACCESS_RC_ATU_INDEX, PCIE_ATU_TYPE_MEM,
					(u64)(xring_pcie->slv_base + EP_ACCESS_RC_OFFSET), phy_target_addr, size);
	if (ret)
		return ret;

	dev_info(xring_pcie->dev, "init ddr by slv\n");
	while (offset < size) {
		get_random_bytes(&init_data, sizeof(u32));
		writel(init_data, xring_pcie->va_slv_base + EP_ACCESS_RC_OFFSET + offset);
		offset = offset + 4;
	}

	dev_info(xring_pcie->dev, "compare ddr data and slv data\n");
	while (offset < size) {
		slv_data = readl(xring_pcie->va_slv_base + EP_ACCESS_RC_OFFSET + offset);
		ddr_data = readl(va_target_addr + offset);
		if (slv_data != ddr_data) {
			dev_err(xring_pcie->dev, "slv data: 0x%x, ddr data: 0x%x, offset: 0x%x\n", slv_data, ddr_data, offset);
			xring_pcie_disable_outbound_atu(xring_pcie, EP_ACCESS_RC_ATU_INDEX);
			dma_free_coherent(xring_pcie->dev, size, va_target_addr, phy_target_addr);
			return -EFAULT;
		}
		offset = offset + 4;
	}

	dev_info(xring_pcie->dev, "ep access rc mem test pass!\n");
	xring_pcie_disable_outbound_atu(xring_pcie, EP_ACCESS_RC_ATU_INDEX);
	dma_free_coherent(xring_pcie->dev, size, va_target_addr, phy_target_addr);

	return count;
}

static ssize_t xring_pcie_bar_bind_inbound_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	struct xring_pcie_test *xring_pcie = file->private_data;

	dev_info(xring_pcie->dev, "set bar to inbound atu:\n");
	dev_info(xring_pcie->dev, "echo 1 > bar_bind_inbound, enable ib atu.\n");

	return 0;
}

static ssize_t xring_pcie_bar_bind_inbound_write(struct file *file, const char __user *buf, size_t count, loff_t *ppos)
{
	struct xring_pcie_test *xring_pcie = file->private_data;
	struct device *dev = xring_pcie->dev;
	int val;
	void __iomem	*bar_virt_addr;
	dma_addr_t	bar_inbound_tar[PCI_STD_NUM_BARS];
	int i, type;
	bool bar_enable;
	u32 bar_size;

	val = xring_pcie_parse_user_buf(xring_pcie, buf, count);
	if (val < 0)
		return val;

	if (!val) {
		dev_err(dev, "invalid augument:%d!\n", val);
		return -EFAULT;
	}

	for (i = 0; i < PCI_STD_NUM_BARS; i++) {
		bar_size = xring_pcie->bar_info[i].mask + 1;
		bar_enable = xring_pcie->bar_info[i].mask & 0x1;
		if (!bar_enable || !xring_pcie->bar_info[i].editable)
			continue;

		if (i == 3) {
			dev_info(xring_pcie->dev, "bar%d bind to pci ctrl\n", i);
			xring_pcie_prog_inbound_atu(xring_pcie, i, PCIE_ATU_TYPE_MEM,
					xring_pcie->pci_ctrl_base, i);
			continue;
		}

		bar_virt_addr = dma_alloc_coherent(xring_pcie->dev, bar_size, &bar_inbound_tar[i], GFP_KERNEL);
		if (!bar_virt_addr)
			return -ENOMEM;

		dev_info(xring_pcie->dev, "bar%d target addr 0x%llx\n", i, bar_inbound_tar[i]);

		if (!(xring_pcie->bar_info[i].type & PCI_BASE_ADDRESS_SPACE))
			type = PCIE_ATU_TYPE_MEM;
		else
			type = PCIE_ATU_TYPE_IO;

		xring_pcie_prog_inbound_atu(xring_pcie, i, type, bar_inbound_tar[i], i);
	}

	return count;
}

static ssize_t xring_pcie_hdma_with_check_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	struct xring_pcie_test *xring_pcie = file->private_data;

	dev_info(xring_pcie->dev, "test hdma with check\n");
	dev_info(xring_pcie->dev, "echo [size] > hdma_with_check.\n");

	return 0;
}

static ssize_t xring_pcie_hdma_with_check_write(struct file *file, const char __user *buf, size_t count, loff_t *ppos)
{
	struct xring_pcie_test *xring_pcie = file->private_data;
	struct device *dev = xring_pcie->dev;
	int size;
	u32 free_channel;
	void __iomem	*virt_hdma_write_sar;
	void __iomem	*virt_hdma_write_dar;
	void __iomem	*virt_hdma_read_sar;
	void __iomem	*virt_hdma_read_dar;
	dma_addr_t write_sar_phy, write_dar_phy;
	dma_addr_t read_sar_phy, read_dar_phy;
	int offset_dma = 0;
	u32 sar;
	int ret;

	size = xring_pcie_parse_user_buf(xring_pcie, buf, count);
	if (size < 0)
		return size;

	size = ALIGN(size, 4);
	if (size <= 0) {
		dev_err(dev, "invalid size:%d!\n", size);
		return -EFAULT;
	}

	dev_info(xring_pcie->dev, "hdma size: 0x%x\n", size);

	mutex_lock(&xring_pcie->hdma_lock);
	free_channel = find_first_zero_bit(xring_pcie->hdma_channel_map, NUM_HDMA_CHANNELS);
	if (free_channel >= NUM_HDMA_CHANNELS) {
		dev_err(xring_pcie->dev, "no free channel!\n");
		mutex_unlock(&xring_pcie->hdma_lock);
		return -EFAULT;
	}
	set_bit(free_channel, xring_pcie->hdma_channel_map);
	mutex_unlock(&xring_pcie->hdma_lock);

	virt_hdma_write_sar = dma_alloc_coherent(dev, size, &write_sar_phy, GFP_KERNEL);
	virt_hdma_write_dar = dma_alloc_coherent(dev, size, &write_dar_phy, GFP_KERNEL);
	virt_hdma_read_sar = dma_alloc_coherent(dev, size, &read_sar_phy, GFP_KERNEL);
	virt_hdma_read_dar = dma_alloc_coherent(dev, size, &read_dar_phy, GFP_KERNEL);
	if (!virt_hdma_write_sar || !virt_hdma_write_dar || !virt_hdma_read_sar || !virt_hdma_read_dar) {
		dev_err(xring_pcie->dev, "dma_alloc_coherent failed!\n");
		dma_free_coherent(dev, size, virt_hdma_write_sar, write_sar_phy);
		dma_free_coherent(dev, size, virt_hdma_write_dar, write_dar_phy);
		dma_free_coherent(dev, size, virt_hdma_read_sar, read_sar_phy);
		dma_free_coherent(dev, size, virt_hdma_read_dar, read_dar_phy);
		clear_bit(free_channel, xring_pcie->hdma_channel_map);
		return -ENOMEM;
	}
	dev_info(xring_pcie->dev, "hdma_write_sar: 0x%llx, hdma_write_dar: 0x%llx\n", write_sar_phy, write_dar_phy);
	dev_info(xring_pcie->dev, "hdma_read_sar: 0x%llx, hdma_read_dar: 0x%llx\n", read_sar_phy, read_dar_phy);

	dev_info(dev, "init sar...\n");
	while (offset_dma < size) {
		get_random_bytes(&sar, sizeof(u32));
		writel(sar, (virt_hdma_write_sar + offset_dma));
		writel(sar, (virt_hdma_read_sar + offset_dma));
		offset_dma = offset_dma + 4;
	}
	dev_info(dev, "init sar done.\n");

	xring_pcie_hdma_config(xring_pcie, free_channel, HDMA_DIR_WR, write_sar_phy, write_dar_phy, size);
	xring_pcie_hdma_config(xring_pcie, free_channel, HDMA_DIR_RD, read_sar_phy, read_dar_phy, size);

	dev_info(dev, "start hdma...\n");
	xring_pcie_hdma_start(xring_pcie, free_channel, HDMA_DIR_WR);
	xring_pcie_hdma_start(xring_pcie, free_channel, HDMA_DIR_RD);

	ret = wait_for_hdma_done(xring_pcie, free_channel, HDMA_DIR_WR);
	if (ret)
		dev_err(dev, "hdma_wr failed!, index:%d\n", free_channel);

	ret = wait_for_hdma_done(xring_pcie, free_channel, HDMA_DIR_RD);
	if (ret)
		dev_err(dev, "hdma_rd failed!, index:%d\n", free_channel);

	ret = xring_pcie_hdma_check(xring_pcie, virt_hdma_write_sar, virt_hdma_write_dar, size);
	if (ret) {
		dev_err(dev, "hdma write check failed!, index:%d\n", free_channel);
		for (offset_dma = 0; offset_dma < size; offset_dma = offset_dma + 4)
			dev_err(dev, "offset:0x%x,sar:0x%x, dar0x%x\n", offset_dma, readl(virt_hdma_write_sar + offset_dma), readl(virt_hdma_write_dar + offset_dma));
	}

	ret = xring_pcie_hdma_check(xring_pcie, virt_hdma_read_sar, virt_hdma_read_dar, size);
	if (ret) {
		dev_err(dev, "hdma read check failed!, index:%d\n", free_channel);
		for (offset_dma = 0; offset_dma < size; offset_dma = offset_dma + 4)
			dev_err(dev, "offset:0x%x,sar:0x%x, dar0x%x\n", offset_dma, readl(virt_hdma_read_sar + offset_dma), readl(virt_hdma_read_dar + offset_dma));
	}

	xring_pcie_hdma_disable(xring_pcie, free_channel, HDMA_DIR_WR);
	xring_pcie_hdma_disable(xring_pcie, free_channel, HDMA_DIR_RD);

	dma_free_coherent(dev, size, virt_hdma_write_sar, write_sar_phy);
	dma_free_coherent(dev, size, virt_hdma_write_dar, write_dar_phy);
	dma_free_coherent(dev, size, virt_hdma_read_sar, read_sar_phy);
	dma_free_coherent(dev, size, virt_hdma_read_dar, read_dar_phy);

	clear_bit(free_channel, xring_pcie->hdma_channel_map);

	return count;
}

static ssize_t xring_pcie_hdma_without_check_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	struct xring_pcie_test *xring_pcie = file->private_data;

	dev_info(xring_pcie->dev, "test hdma without check\n");
	dev_info(xring_pcie->dev, "echo [size] > hdma_without_check.\n");

	return 0;
}

static ssize_t xring_pcie_hdma_without_check_write(struct file *file, const char __user *buf, size_t count, loff_t *ppos)
{
	struct xring_pcie_test *xring_pcie = file->private_data;
	struct device *dev = xring_pcie->dev;
	int size;
	u32 free_channel;
	void __iomem	*virt_hdma_write_sar;
	void __iomem	*virt_hdma_write_dar;
	void __iomem	*virt_hdma_read_sar;
	void __iomem	*virt_hdma_read_dar;
	dma_addr_t write_sar_phy, write_dar_phy;
	dma_addr_t read_sar_phy, read_dar_phy;
	int offset_dma = 0;
	u32 sar;
	int ret;

	size = xring_pcie_parse_user_buf(xring_pcie, buf, count);
	if (size < 0)
		return size;

	dev_info(xring_pcie->dev, "hdma size: 0x%x\n", size);

	mutex_lock(&xring_pcie->hdma_lock);
	free_channel = find_first_zero_bit(xring_pcie->hdma_channel_map, NUM_HDMA_CHANNELS);
	if (free_channel >= NUM_HDMA_CHANNELS) {
		dev_err(xring_pcie->dev, "no free channel!\n");
		mutex_unlock(&xring_pcie->hdma_lock);
		return -EFAULT;
	}
	set_bit(free_channel, xring_pcie->hdma_channel_map);
	mutex_unlock(&xring_pcie->hdma_lock);

	virt_hdma_write_sar = dma_alloc_coherent(dev, size, &write_sar_phy, GFP_KERNEL);
	virt_hdma_write_dar = dma_alloc_coherent(dev, size, &write_dar_phy, GFP_KERNEL);
	virt_hdma_read_sar = dma_alloc_coherent(dev, size, &read_sar_phy, GFP_KERNEL);
	virt_hdma_read_dar = dma_alloc_coherent(dev, size, &read_dar_phy, GFP_KERNEL);
	if (!virt_hdma_write_sar || !virt_hdma_write_dar || !virt_hdma_read_sar || !virt_hdma_read_dar) {
		dev_err(xring_pcie->dev, "dma_alloc_coherent failed!\n");
		dma_free_coherent(dev, size, virt_hdma_write_sar, write_sar_phy);
		dma_free_coherent(dev, size, virt_hdma_write_dar, write_dar_phy);
		dma_free_coherent(dev, size, virt_hdma_read_sar, read_sar_phy);
		dma_free_coherent(dev, size, virt_hdma_read_dar, read_dar_phy);
		clear_bit(free_channel, xring_pcie->hdma_channel_map);
		return -ENOMEM;
	}
	dev_info(xring_pcie->dev, "hdma_write_sar: 0x%llx, hdma_write_dar: 0x%llx\n", write_sar_phy, write_dar_phy);
	dev_info(xring_pcie->dev, "hdma_read_sar: 0x%llx, hdma_read_dar: 0x%llx\n", read_sar_phy, read_dar_phy);

	dev_info(dev, "init sar...\n");
	while (offset_dma < size) {
		get_random_bytes(&sar, sizeof(u32));
		writel(sar, (virt_hdma_write_sar + offset_dma));
		writel(sar, (virt_hdma_read_sar + offset_dma));
		offset_dma = offset_dma + 4;
	}
	dev_info(dev, "init sar done.\n");

	xring_pcie_hdma_config(xring_pcie, free_channel, HDMA_DIR_WR, write_sar_phy, write_dar_phy, size);
	xring_pcie_hdma_config(xring_pcie, free_channel, HDMA_DIR_RD, read_sar_phy, read_dar_phy, size);

	dev_info(dev, "start hdma...\n");
	xring_pcie_hdma_start(xring_pcie, free_channel, HDMA_DIR_WR);
	xring_pcie_hdma_start(xring_pcie, free_channel, HDMA_DIR_RD);

	ret = wait_for_hdma_done(xring_pcie, free_channel, HDMA_DIR_WR);
	if (ret)
		dev_err(dev, "hdma_wr failed!, index:%d\n", free_channel);

	ret = wait_for_hdma_done(xring_pcie, free_channel, HDMA_DIR_RD);
	if (ret)
		dev_err(dev, "hdma_rd failed!, index:%d\n", free_channel);

	dev_info(dev, "hdma without check success.\n");

	xring_pcie_hdma_disable(xring_pcie, free_channel, HDMA_DIR_WR);
	xring_pcie_hdma_disable(xring_pcie, free_channel, HDMA_DIR_RD);

	dma_free_coherent(dev, size, virt_hdma_write_sar, write_sar_phy);
	dma_free_coherent(dev, size, virt_hdma_write_dar, write_dar_phy);
	dma_free_coherent(dev, size, virt_hdma_read_sar, read_sar_phy);
	dma_free_coherent(dev, size, virt_hdma_read_dar, read_dar_phy);

	clear_bit(free_channel, xring_pcie->hdma_channel_map);

	return count;
}

static ssize_t xring_pcie_rc_probe_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	return 0;
}

static ssize_t xring_pcie_rc_probe_write(struct file *file, const char __user *buf, size_t count, loff_t *ppos)
{
	return count;
}

#if IS_ENABLED(CONFIG_XRING_SMMU)
static ssize_t xring_pcie_smmu_test_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	struct xring_pcie_test *xring_pcie = file->private_data;

	dev_info(xring_pcie->dev, "test smmu: echo [size] > smmu_test.(size should be 4k aligned)\n");

	return 0;
}

static int xring_pcie_smmu_sid_init(struct xring_pcie_test *xring_pcie)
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
		dev_info(dev, "ssid is not used");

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

	dev_info(xring_pcie->dev, "smmu sid init: %d\n", sid);

	return 0;
}

static int xring_pcie_smmu_init(struct xring_pcie_test *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	int ret;

	ret = xring_pcie_tbu_bypass(xring_pcie, XR_PCIE_SMMU_BYPASS_DISABLE);
	if (ret)
		return ret;

	ret = xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_ON);
	if (ret)
		return ret;

	ret = xring_smmu_tbu_ctrl(dev, xring_pcie->remote_tbu_name, XRING_SMMU_TBU_POWER_ON);
	if (ret)
		return ret;

	xring_pcie_smmu_sid_init(xring_pcie);

	return 0;
}

static ssize_t xring_pcie_smmu_test_write(struct file *file, const char __user *buf, size_t count, loff_t *ppos)
{
	struct xring_pcie_test *xring_pcie = file->private_data;
	int size;
	static int smmu_inited;
	int ret;
	int prot = IOMMU_READ | IOMMU_WRITE;
	gfp_t gfp = GFP_KERNEL;
	struct iommu_domain *domain;
	struct device *dev = xring_pcie->dev;
	u32 free_channel;
	void __iomem	*virt_hdma_write_sar;
	void __iomem	*virt_hdma_read_dar;
	dma_addr_t write_sar_phy;
	dma_addr_t read_dar_phy;
	int offset_dma = 0;
	u32 sar;

	size = xring_pcie_parse_user_buf(xring_pcie, buf, count);
	if (size < 0)
		return size;

	if (smmu_inited == 0) {
		ret = xring_pcie_smmu_init(xring_pcie);
		if (ret) {
			dev_err(xring_pcie->dev, "xring_pcie_smmu_init failed!\n");
			return ret;
		}

		smmu_inited = 1;
	}

	domain  = iommu_get_domain_for_dev(xring_pcie->dev);
	if (!domain) {
		dev_err(xring_pcie->dev, "iommu_get_domain_for_dev failed!\n");
		return -EFAULT;
	}

	size = ALIGN(size, 4);
	if (size <= 0) {
		dev_err(dev, "invalid size:%d!\n", size);
		return -EFAULT;
	}

	dev_info(xring_pcie->dev, "hdma size: 0x%x\n", size);

	mutex_lock(&xring_pcie->hdma_lock);
	free_channel = find_first_zero_bit(xring_pcie->hdma_channel_map, NUM_HDMA_CHANNELS);
	if (free_channel >= NUM_HDMA_CHANNELS) {
		dev_err(xring_pcie->dev, "no free channel!\n");
		mutex_unlock(&xring_pcie->hdma_lock);
		return -EFAULT;
	}
	set_bit(free_channel, xring_pcie->hdma_channel_map);
	mutex_unlock(&xring_pcie->hdma_lock);

	virt_hdma_write_sar = dma_alloc_coherent(dev, size, &write_sar_phy, GFP_KERNEL);
	virt_hdma_read_dar = dma_alloc_coherent(dev, size, &read_dar_phy, GFP_KERNEL);

	if (!virt_hdma_write_sar || !virt_hdma_read_dar) {
		dev_err(xring_pcie->dev, "dma_alloc_coherent failed!\n");
		dma_free_coherent(dev, size, virt_hdma_write_sar, write_sar_phy);
		dma_free_coherent(dev, size, virt_hdma_read_dar, read_dar_phy);
		clear_bit(free_channel, xring_pcie->hdma_channel_map);
		return -ENOMEM;
	}
	dev_info(xring_pcie->dev, "hdma_write_sar: 0x%llx\n", write_sar_phy);
	dev_info(xring_pcie->dev, "hdma_read_dar: 0x%llx\n", read_dar_phy);

	xring_smmu_iommu_map(domain, write_sar_phy, write_sar_phy, size, prot, gfp);
	xring_smmu_iommu_map(domain, read_dar_phy, read_dar_phy, size, prot, gfp);

	dev_info(dev, "init sar...\n");
	while (offset_dma < size) {
		get_random_bytes(&sar, sizeof(u32));
		writel(sar, (virt_hdma_write_sar + offset_dma));
		offset_dma = offset_dma + 4;
	}
	dev_info(dev, "init sar done.\n");

	xring_pcie_hdma_config(xring_pcie, free_channel, HDMA_DIR_WR, write_sar_phy, 0x80000000, size);
	xring_pcie_hdma_start(xring_pcie, free_channel, HDMA_DIR_WR);

	dev_info(dev, "start hdma write...\n");

	ret = wait_for_hdma_done(xring_pcie, free_channel, HDMA_DIR_WR);
	if (ret)
		dev_err(dev, "hdma_wr failed!, index:%d\n", free_channel);

	xring_pcie_hdma_config(xring_pcie, free_channel, HDMA_DIR_RD, 0x80000000, read_dar_phy, size);
	xring_pcie_hdma_start(xring_pcie, free_channel, HDMA_DIR_RD);

	dev_info(dev, "start hdma read...\n");

	ret = wait_for_hdma_done(xring_pcie, free_channel, HDMA_DIR_RD);
	if (ret)
		dev_err(dev, "hdma_rd failed!, index:%d\n", free_channel);

	ret = xring_pcie_hdma_check(xring_pcie, virt_hdma_write_sar, virt_hdma_read_dar, size);
	if (ret) {
		dev_err(dev, "hdma write check failed!, index:%d\n", free_channel);
		for (offset_dma = 0; offset_dma < size; offset_dma = offset_dma + 4)
			dev_err(dev, "offset:0x%x,sar:0x%x, dar0x%x\n", offset_dma, readl(virt_hdma_write_sar + offset_dma), readl(virt_hdma_read_dar + offset_dma));
	}

	xring_pcie_hdma_disable(xring_pcie, free_channel, HDMA_DIR_WR);
	xring_pcie_hdma_disable(xring_pcie, free_channel, HDMA_DIR_RD);

	dma_free_coherent(dev, size, virt_hdma_write_sar, write_sar_phy);
	dma_free_coherent(dev, size, virt_hdma_read_dar, read_dar_phy);

	clear_bit(free_channel, xring_pcie->hdma_channel_map);

	return count;
}
#endif

static const struct file_operations raise_msi_fops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = xring_pcie_raise_msi_read,
	.write = xring_pcie_raise_msi_write,
};

static const struct file_operations raise_msix_fops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = xring_pcie_raise_msix_read,
	.write = xring_pcie_raise_msix_write,
};

static const struct file_operations ep_access_rc_fops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = xring_pcie_ep_access_rc_read,
	.write = xring_pcie_ep_access_rc_write,
};

static const struct file_operations bar_bind_inbound_fops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = xring_pcie_bar_bind_inbound_read,
	.write = xring_pcie_bar_bind_inbound_write,
};

static const struct file_operations hdma_with_check_fops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = xring_pcie_hdma_with_check_read,
	.write = xring_pcie_hdma_with_check_write,
};

static const struct file_operations hdma_without_check_fops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = xring_pcie_hdma_without_check_read,
	.write = xring_pcie_hdma_without_check_write,
};

static const struct file_operations rc_probe_fops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = xring_pcie_rc_probe_read,
	.write = xring_pcie_rc_probe_write,
};

#if IS_ENABLED(CONFIG_XRING_SMMU)
static const struct file_operations smmu_test_fops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = xring_pcie_smmu_test_read,
	.write = xring_pcie_smmu_test_write,
};
#endif

static int xring_pcie_ep_create_debugfs(struct xring_pcie_test *xring_pcie)
{
	struct device *dev = xring_pcie->dev;

	xring_pcie->pcie_debugfs = debugfs_lookup("pcie_debugfs", NULL);
	if (IS_ERR_OR_NULL(xring_pcie->pcie_debugfs)) {
		dev_err(dev, "fail to lookup the pcie_debugfs dir for debugfs,create one\n");

		xring_pcie->pcie_debugfs = debugfs_create_dir("pcie_debugfs", NULL);
		if (IS_ERR_OR_NULL(xring_pcie->pcie_debugfs)) {
			dev_err(dev, "fail to create the pcie_debugfs dir for debugfs\n");
			return -ENOMEM;
		}
	}

	xring_pcie->dev_debugfs = debugfs_create_dir(dev_name(dev), xring_pcie->pcie_debugfs);
	if (!xring_pcie->dev_debugfs)
		return -ENOMEM;

	xring_pcie->raise_msi = debugfs_create_file("raise_msi", 0644, xring_pcie->dev_debugfs,
				xring_pcie, &raise_msi_fops);
	if (!xring_pcie->raise_msi)
		dev_err(dev, "create raise_msi file failed\n");

	xring_pcie->raise_msix = debugfs_create_file("raise_msix", 0644, xring_pcie->dev_debugfs,
				xring_pcie, &raise_msix_fops);
	if (!xring_pcie->raise_msix)
		dev_err(dev, "create raise_msix file failed\n");

	xring_pcie->ep_access_rc = debugfs_create_file("ep_access_rc", 0644, xring_pcie->dev_debugfs,
				xring_pcie, &ep_access_rc_fops);
	if (!xring_pcie->ep_access_rc)
		dev_err(dev, "create ep_access_rc file failed\n");

	xring_pcie->bar_bind_inbound = debugfs_create_file("bar_bind_inbound", 0644, xring_pcie->dev_debugfs,
				xring_pcie, &bar_bind_inbound_fops);
	if (!xring_pcie->bar_bind_inbound)
		dev_err(dev, "create bar_bind_inbound file failed\n");

	xring_pcie->hdma_with_check = debugfs_create_file("hdma_with_check", 0644, xring_pcie->dev_debugfs,
				xring_pcie, &hdma_with_check_fops);
	if (!xring_pcie->hdma_with_check)
		dev_err(dev, "create hdma_with_check file failed\n");

	xring_pcie->hdma_without_check = debugfs_create_file("hdma_without_check", 0644, xring_pcie->dev_debugfs,
				xring_pcie, &hdma_without_check_fops);
	if (!xring_pcie->hdma_without_check)
		dev_err(dev, "create hdma_without_check file failed\n");

	xring_pcie->rc_probe = debugfs_create_file("rc_probe", 0644, xring_pcie->dev_debugfs,
				xring_pcie, &rc_probe_fops);
	if (!xring_pcie->rc_probe)
		dev_err(dev, "create rc_probe file failed\n");
#if IS_ENABLED(CONFIG_XRING_SMMU)
	xring_pcie->smmu_test = debugfs_create_file("smmu_test", 0644, xring_pcie->dev_debugfs,
				xring_pcie, &smmu_test_fops);
	if (!xring_pcie->smmu_test)
		dev_err(dev, "create smmu_test file failed\n");
#endif

	return 0;
}

static void xring_pcie_ep_remove_debugfs(struct xring_pcie_test *xring_pcie)
{
	debugfs_remove_recursive(xring_pcie->dev_debugfs);
}

static int xring_pcie_cycle_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct xring_pcie_test *xring_pcie;
	struct device_node *np = dev->of_node;
	int ret;

	xring_pcie = devm_kzalloc(dev, sizeof(*xring_pcie), GFP_KERNEL);
	if (!xring_pcie)
		return -ENOMEM;

	xring_pcie->dev = dev;

	platform_set_drvdata(pdev, xring_pcie);

	xring_pcie->port_num = of_get_pci_domain_nr(np);
	if (xring_pcie->port_num < 0)
		dev_err(dev, "failed to get domain number\n");
	else
		ep_pdev_list[xring_pcie->port_num] = pdev;

	ret = xring_pcie_get_resources(xring_pcie, pdev);
	if (ret)
		return ret;

	xring_pcie->hdma_channel_map = devm_kzalloc(dev, NUM_HDMA_CHANNELS, GFP_KERNEL);
	mutex_init(&xring_pcie->hdma_lock);

	xring_pcie_remove_port_by_port(xring_pcie->rc_port_num);

	ret = xring_pcie_crg_init(xring_pcie);
	if (ret)
		return ret;

	ret = xring_pcie_sys_int_init(xring_pcie, pdev);
	if (ret)
		dev_err(dev, "failed to request sys int\n");

	ret = xring_pcie_phy_init(xring_pcie);
	if (ret)
		return ret;

	ret = xring_pcie_control_init(xring_pcie);
	if (ret)
		return ret;

	xring_pcie_start_link(xring_pcie);
	xring_pcie_ep_create_debugfs(xring_pcie);

	xring_pcie_probe_port_by_port(xring_pcie->rc_port_num);

	return 0;
}

#if KERNEL_VERSION(6, 12, 0) <= LINUX_VERSION_CODE
static void xring_pcie_cycle_remove(struct platform_device *pdev)
#else
static int xring_pcie_cycle_remove(struct platform_device *pdev)
#endif
{
	struct xring_pcie_test *xring_pcie = platform_get_drvdata(pdev);

	xring_pcie_ep_remove_debugfs(xring_pcie);
	xring_pcie_stop_link(xring_pcie);
	xring_pcie_sys_int_deinit(xring_pcie);
	xring_pcie_control_deinit(xring_pcie);
	xring_pcie_phy_deinit(xring_pcie);
	xring_pcie_crg_deinit(xring_pcie);

#if KERNEL_VERSION(6, 12, 0) <= LINUX_VERSION_CODE
#else
	return 0;
#endif
}

static const struct of_device_id xring_pcie_sysfs_of_match[] = {
	{ .compatible = "xring,pcie-test-pcie0" },
	{ .compatible = "xring,pcie-test-pcie1" },
	{ .compatible = "xring,pcie-test-pcie4" },
	{},
};

static struct platform_driver xring_pcie_sysfs_driver = {
	.driver = {
		.name	= "xring-pcie_sysfs_test",
		.of_match_table = xring_pcie_sysfs_of_match,
	},
	.probe = xring_pcie_cycle_probe,
	.remove = xring_pcie_cycle_remove,
};
module_platform_driver(xring_pcie_sysfs_driver);
MODULE_LICENSE("GPL v2");
