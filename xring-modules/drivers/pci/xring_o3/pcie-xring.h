/* SPDX-License-Identifier: GPL-2.0-only
 *
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#ifndef __PCIE_XRING_H__
#define __PCIE_XRING_H__

#include <linux/platform_device.h>
#include <linux/clk.h>
#include <linux/regulator/consumer.h>
#include <linux/iopoll.h>

#include "pcie-designware.h"
#include "pcie-xring-platform-f3.h"
#if IS_ENABLED(CONFIG_XRING_SMMU)
#include "soc/xring/xring_smmu_wrapper.h"
#include <soc/xring/xr_dmabuf_helper.h>
#else
enum xring_smmu_tbu_bypass_option {
	XRING_SMMU_TBU_BYPASS_ENABLE = 0,
	XRING_SMMU_TBU_BYPASS_DISABLE,
};

int xring_smmu_tbu_bypass(struct device *dev, char *tbu_bypass_name,
			enum xring_smmu_tbu_bypass_option option);
#endif

enum XR_PCIE_SMMU_BYPASS_OPTION {
	XR_PCIE_SMMU_BYPASS_DISABLE = 0,
	XR_PCIE_SMMU_BYPASS_ENABLE,
};

enum XRING_PCIE_PORT {
	XRING_PCIE_PORT_0 = 0,
	XRING_PCIE_PORT_1,
	XRING_PCIE_PORT_2,
	XRING_PCIE_PORT_3,
	XRING_PCIE_PORT_4,
};

#define to_xring_pcie(x)	dev_get_drvdata((x)->dev)

#define PHY_WAIT_MAX_RETRIES		1000
#define PHY_WAIT_USLEEP_MIN		900
#define PHY_WAIT_USLEEP_MAX		1000
#define REPEAT_CLK_LOCK_WAIT_MAX	1000
#define XRING_LINK_WAIT_MAX_RETRIES	10000
#define XRING_LINK_WAIT_USLEEP_MIN	90
#define XRING_LINK_WAIT_USLEEP_MAX	100

#define HOT_RESET_WAIT_MAX_RETRIES	200
#define HOT_RESET_WAIT_USLEEP_MIN	900
#define HOT_RESET_WAIT_USLEEP_STEP	1000
#define HOT_RESET_WAIT_USLEEP_MAX	(HOT_RESET_WAIT_USLEEP_STEP * 200)

#define PMA_WAIT_USLEEP_STEP		100
#define PMA_WAIT_USLEEP_MAX		(PMA_WAIT_USLEEP_STEP * 1000)

#define MEM_SD_USLEEP_MAX		1000
#define NOC_WAIT_USLEEP_MAX		100

#define RESET_INTERVAL_MS		100
#define AXI_SLV_TIMEOUT_MS		64
#define AXI_SLV_CLK_RATE_KHZ		417000
#define APB_TIMEOUT_MS			50
#define APB_CLK_RATE_KHZ		208000

#define SMMU_LINK_MAX_RETRIES		10

#define PWR_RST_INFO_LEN		2	//0:offset, 1:shift
#define CRG_RST_INFO_LEN		3	//0:offset, 1:shift, 2:need_clear
#define  CRG_RST_OFFSET			0
#define  CRG_RST_SHIFT			1
#define  CRG_RST_NEED_CLEAR		2

#define PF0_PORT_LOGIC				0x700
#define LANE_SKEW_OFF				(PF0_PORT_LOGIC + 0x14)
#define  ELASTIC_BUFFER_MODE			BIT(26)
#define COHERENCY_CONTROL_3_OFF			(PF0_PORT_LOGIC + 0x1e8)
#define  CFG_MSTER_AWCACHE_MODE_MASK		GENMASK(14, 11)
#define AUX_CLK_FREQ_OFF			(PF0_PORT_LOGIC + 0x440)
#define  AUX_CLK_FREQ_MASK			GENMASK(9, 0)
#define  AUX_CLK_FREQ				20
#define AMBA_ERROR_RESPONSE_DEFAULT_OFF		(PF0_PORT_LOGIC + 0x1d0)
#define  AMBA_ERROR_RESPONSE_CRS_BIT		3
#define  AMBA_ERROR_RESPONSE_CRS_MASK		GENMASK(4, 3)
#define  AMBA_ERROR_RESPONSE_CRS_OKAY_FFFF0001	2

/* pci dbi */
#define ASPM_CAP_L1_SS_PCIPM		(PCI_L1SS_CAP_PCIPM_L1_2 | \
					PCI_L1SS_CAP_PCIPM_L1_1 |\
					PCI_L1SS_CAP_L1_PM_SS)
#define ASPM_CAP_L1_SS			(PCI_L1SS_CAP_ASPM_L1_2 | PCI_L1SS_CAP_ASPM_L1_1)

#define ASPM_CAP_L1_2_PCIPM		(PCI_L1SS_CAP_PCIPM_L1_2 | \
					PCI_L1SS_CAP_L1_PM_SS)
#define ASPM_CAP_L1_2			(PCI_L1SS_CAP_ASPM_L1_2)

struct crg_rst_info {
	const char	*name;
	u32		offset;
	u32		shift;
	u32		need_clear;
};

struct pcie_clk_info {
	const char		*name;
	struct clk		*clk;
	u32			freq;
};

struct pcie_sr_data {
	/* Save the route data register of PCIe suspend and resume   */
	uint32_t		sr_route_data[100];
	uint32_t		sr_restore_data[100];
	uint32_t		sr_route_reg_addr[2];
	uint32_t		sr_route_reg_len;
	/* Save the PCIe dbi data register of PCIe suspend and resume   */
	uint32_t		sr_reg_list[100];
	uint32_t		sr_reg_list_len;
};

struct xring_pcie {
	struct device		*dev;
	struct dw_pcie		*pci;
	void __iomem		*pci_ctrl;
	void __iomem		*pcie_phy;
	void __iomem		*pcie_phy_apb0;
	void __iomem		*pci_crg;
	void __iomem		*pci_sctrl;
	void __iomem		*pctrl;
	int			port_num;
	int			num_lanes; /* number of lanes */
	int			phy1_disabled;
	u32			rst_intrvl;
	u32			device_vendor_id;
	struct pcie_sr_data	sr_data;
	unsigned long	flags;
	const char		*resistor_connection;
	int			sys_intr;
	u32			sys_int_mask[SYS_INT_SET_NUM];
	char			*tbu_name;
	int			num_crg_rst;
	struct crg_rst_info	*crg_rst_info;
	u32			hss2_powerup_n[PWR_RST_INFO_LEN];
	struct device		*smmu_dev;
	int			num_clks;
	struct pcie_clk_info	*pcie_clk_info;

	struct regulator	*pwr_supply;
	char		*tbu_bypass_name;
	int		perstn_gpio;
	int		ep_pmic_en_gpio;
	bool		smmu_inited;

	/* save restore */
	bool	insr;
	u32	saved_l1ss_ctl1;
	u32	saved_l1ss_ctl2;
	u32	saved_msi_mask[MAX_MSI_CTRLS];
	u32	saved_msi_enable[MAX_MSI_CTRLS];

	/* debugfs */
	struct dentry *pcie_debugfs;
	struct dentry *debugfs;
	struct dentry *aspm_control;
	struct dentry *l1ss_control;
	struct dentry *link_info;
	struct dentry *hot_reset;

	/* platform-specific */
	bool		phy_reg_access;
	bool		mem_sd_disable;
	bool		phy_firmware_upd;
	bool		smmu_bypass;
	bool		perstn_gpio_en;
	bool		used_ctrl1;
	bool		phy_pma_control;
	bool		diffbuff_control;
	bool		aux_always_on;
	bool		soft_off;
};

static struct platform_device *pdev_list[XRING_PCIE_MAX_PORT];
static struct device *smmu_dev_list[XRING_PCIE_MAX_PORT];
static struct platform_device *ep_pdev_list[XRING_PCIE_MAX_PORT];
int xring_pcie_create_debugfs(struct xring_pcie *xring_pcie);
void xring_pcie_remove_debugfs(struct xring_pcie *xring_pcie);
int xring_pcie_hot_reset(struct xring_pcie *xring_pcie, bool enable);

#endif /* __PCIE_XRING_H__ */
