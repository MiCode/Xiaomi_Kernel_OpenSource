// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (c) 2023 Xring, Inc. All rights reserved.
 */
#include <linux/acpi.h>
#include <linux/time.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/phy/phy.h>
#include <linux/gpio/consumer.h>
#include <linux/reset-controller.h>
#include <linux/of_address.h>
#include <linux/of_device.h>
#include <linux/errno.h>
#include <linux/clk.h>
#include <ufs_sys_ctrl.h>
#include "../../ufs-xring.h"
#include <peri_crg.h>
#include <hss1_crg.h>
#include <DWC_ufshc_header.h>
#include <lms_crg.h>
#include <lpis_actrl.h>
#include <sys_ctrl.h>
#if IS_ENABLED(CONFIG_XRING_CPU_TEST_LPI)
#include "soc/xring/test_lpi.h"
#endif
#include "ufs-xring-platform.h"

static u32 g_hs_mode = PA_HS_MODE_B;
static u32 g_work_mode = UFS_HS_MODE;

void ufs_set_hs_mode(u32 hs_mode)
{
	g_hs_mode = hs_mode;
}

void ufs_set_work_mode(u32 work_mode)
{
	g_work_mode = work_mode;
}

/**
 * ufs_xring_dump_dbg_regs() - dump debug reg
 * @hba: per-adapter instance
 *
 */
void ufs_xring_dump_dbg_regs(struct ufs_hba *hba)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	u32 gpll_val;

	ufs_sysctrl_dump_regs(hba, UFS_SYS_CTRL_UFS_SYS_RST_SWGT_W1S, UFS_SYS_CTRL_UFS_FPGA,
		"UFS SysCtrl, ");

	/* read UFS debug_fsm */
	xr_ufs_rmwl(host->ufs_sctrl_mmio, 0xFF, 0xFF, 0xA8);
	ufs_sysctrl_dump_regs(hba, 0xA8, 0x30, "UFS SysCtrl Debug_FSM, ");
	xr_ufs_rmwl(host->ufs_sctrl_mmio, 0xFF, 0x00, 0xA8);

	/* GPLL */
	gpll_val = xr_ufs_syscon_readl(host->peri_crg_regmap, PERI_CRG_PLL_LOCK_STATE);

	dev_err(hba->dev, "PERI_CRG_PLL_LOCK_STATE:0x%08x bit[0]=0x%x\n", gpll_val,
		gpll_val & PERI_CRG_PLL_LOCK_STATE_GPLL_LOCK_MASK);

	/* hss1 crg offset:0x8 */
	dev_err(hba->dev, "HSS1_CRG_CLKGT0:0x%08x bit[2]=0x%x, bit[3]=0x%x,bit[5]=0x%x,\n",
			xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_CLKGT0_RO),
		(xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_CLKGT0_RO) & HSS1_CRG_CLKGT0_RO_GT_CLK_UFS_MPHY_CFG_MASK)
			>> HSS1_CRG_CLKGT0_RO_GT_CLK_UFS_MPHY_CFG_SHIFT,
		(xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_CLKGT0_RO) & HSS1_CRG_CLKGT0_RO_GT_PCLK_UFS_APB_MASK)
			>> HSS1_CRG_CLKGT0_RO_GT_PCLK_UFS_APB_SHIFT,
		(xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_CLKGT0_RO) & HSS1_CRG_CLKGT0_RO_GT_CLK_UFS_CORE_MASK)
			>> HSS1_CRG_CLKGT0_RO_GT_CLK_UFS_CORE_SHIFT);

	/* hss1 crg offset:0x40~0x48 */
	dev_err(hba->dev, "HSS1_CRG_CLKDIV0:0x%08x bit[5:0]=0x%x\n",
			xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_CLKDIV0),
			xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_CLKDIV0) & HSS1_CRG_CLKDIV0_DIV_CLK_HSS1_BUS_CFG_MASK);

	dev_err(hba->dev, "HSS1_CRG_CLKDIV1:0x%08x bit[13]=0x%x, bit[11:6]=0x%x\n",
			xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_CLKDIV1),
		(xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_CLKDIV1) & HSS1_CRG_CLKDIV1_SC_GT_CLK_UFS_CORE_MASK)
			>> HSS1_CRG_CLKDIV1_SC_GT_CLK_UFS_CORE_SHIFT,
		(xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_CLKDIV1) & HSS1_CRG_CLKDIV1_DIV_CLK_UFS_CORE_MASK)
			>> HSS1_CRG_CLKDIV1_DIV_CLK_UFS_CORE_SHIFT);

	dev_err(hba->dev, "HSS1_CRG_CLKDIV2:0x%08x bit[12]=0x%x bit[5:0]=0x%x\n",
			xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_CLKDIV2),
		(xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_CLKDIV2) & HSS1_CRG_CLKDIV2_SC_GT_CLK_UFS_MPHY_CFG_MASK)
			>> HSS1_CRG_CLKDIV2_SC_GT_CLK_UFS_MPHY_CFG_SHIFT,
		xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_CLKDIV2) & HSS1_CRG_CLKDIV2_DIV_CLK_UFS_MPHY_CFG_MASK);

	/* ufs hc vendor special reg */
	dev_err(hba->dev, "UFSHC Vendor special BUSTHRTL:0x%08x bit[12]=0x%lx\n",
		ufshcd_readl(hba, BUSTHRTL),
		(ufshcd_readl(hba, BUSTHRTL) & BUSTHRTL_CGE_MASK) >> BUSTHRTL_CGE_SHIFT);

	/* hss1 crg offset:0x28 */
	dev_err(hba->dev, "HSS1_CRG_RST0:0x%08x bit[0]=0x%x bit[7]=0x%x bit[20]=0x%x\n",
			xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_RST0_RO),
		xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_RST0_RO) & HSS1_CRG_RST0_RO_IP_RST_UFS_SYS_N_MASK,
		(xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_RST0_RO) & HSS1_CRG_RST0_RO_IP_PRST_UFS_APB_N_MASK)
			>> HSS1_CRG_RST0_RO_IP_PRST_UFS_APB_N_SHIFT,
		(xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_RST0_RO) & HSS1_CRG_RST0_RO_IP_RST_UFSCTRL_TPC_N_MASK)
			>> HSS1_CRG_RST0_RO_IP_RST_UFSCTRL_TPC_N_SHIFT);

	ufs_xring_mcq_dump_register(hba);

#if IS_ENABLED(CONFIG_XRING_CPU_TEST_LPI)
	unsigned int cpu;

	for_each_possible_cpu(cpu) {
		dev_err(hba->dev, "gic cpu %d lpi is %s\n", cpu,
					lpi_is_enabled(cpu) ? "enabled" : "disabled");
	}
#endif
}

void ufs_xring_init_pwr_dev_param(struct ufs_xring_host *host,
	struct ufs_host_params *dev_param)
{
	if (host->is_fpga) {
		dev_param->tx_lanes = 2;
		dev_param->rx_lanes = 2;
		dev_param->hs_rx_gear = UFS_HS_G1;
		dev_param->hs_tx_gear = UFS_HS_G1;

	} else {
		dev_param->tx_lanes = 2;
		dev_param->rx_lanes = 2;
		dev_param->hs_rx_gear = UFS_HS_G5;
		dev_param->hs_tx_gear = UFS_HS_G5;

	}
	dev_param->pwm_rx_gear = UFS_PWM_G1;
	dev_param->pwm_tx_gear = UFS_PWM_G1;
	dev_param->rx_pwr_pwm = SLOW_MODE;
	dev_param->tx_pwr_pwm = SLOW_MODE;
	dev_param->rx_pwr_hs = FAST_MODE;
	dev_param->tx_pwr_hs = FAST_MODE;
	dev_param->hs_rate = g_hs_mode;
	dev_param->desired_working_mode = g_work_mode;
}

void ufs_xring_ufs_subsystem_clk_cfg_platform(struct ufs_hba *hba)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	xr_ufs_writel(host->ufs_sctrl_mmio, 0xFF, 0xA8);

	/* ufs host controller CG tick config */
	/* TBD,[31:16]for TAG0509, [15:0] for TAG0529 */
	xr_ufs_rmwl(host->ufs_sctrl_mmio, GENMASK(15, 0), 0x13, UFS_SYS_CTRL_UFS_MISC_CTRL);
	dev_dbg(hba->dev, "%d: CTRL(0x%x), val = 0x%x\n",
			__LINE__, UFS_SYS_CTRL_UFS_MISC_CTRL,
			xr_ufs_readl(host->ufs_sctrl_mmio, UFS_SYS_CTRL_UFS_MISC_CTRL));
}

int ufs_xring_platform_ioremap(struct ufs_hba *hba)
{
	int ret = 0;
	struct resource *res;
	struct device *dev = hba->dev;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	struct platform_device *pdev = to_platform_device(dev);

	/* Setup the UFS_MPHY ioremap*/
	res = platform_get_resource_byname(pdev, IORESOURCE_MEM, "ufs_mphy_mem");
	if (!res) {
		dev_warn(dev, "UFS_MPHY registers not found\n");
		ret = -EIO;
		goto out;
	}

	host->ufs_mphy_mmio = devm_ioremap_resource(dev, res);
	if (IS_ERR(host->ufs_mphy_mmio)) {
		ret = PTR_ERR(host->ufs_mphy_mmio);
		dev_err(dev, "Failed to map UFS_MPHY registers; ret=%d\n", ret);
		goto out;
	}

out:
	return ret;
}

int ufs_xring_open_hss1_clk(struct ufs_hba *hba)
{
	int ret;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	struct ufs_xring_clk *clk = host->clk;

	ret = clk_prepare_enable(clk->clk_ufs_mphy_cfg);
	if (ret) {
		dev_err(hba->dev, "failed to enable clk clk_ufs_mphy_cfg\n");
		return ret;
	}

	ret = clk_prepare_enable(clk->pclk_ufs_apb);
	if (ret) {
		dev_err(hba->dev, "failed to enable clk pclk_ufs_apb\n");
		return ret;
	}

	ret = clk_prepare_enable(clk->clk_ufs_core);
	if (ret) {
		dev_err(hba->dev, "failed to enable clk clk_ufs_core\n");
		return ret;
	}

	ret = clk_prepare_enable(clk->aclk_ufsctrl_abrg_slv);
	if (ret) {
		dev_err(hba->dev, "failed to enable clk aclk_ufsctrl_abrg_slv\n");
		return ret;
	}

	ret = clk_prepare_enable(clk->aclk_ufsesi_abrg_slv);
	if (ret) {
		dev_err(hba->dev, "failed to enable clk aclk_ufsesi_abrg_slv\n");
		return ret;
	}

	ret = clk_prepare_enable(clk->aclk_ufsctrl_tpc);
	if (ret) {
		dev_err(hba->dev, "failed to enable clk aclk_ufsctrl_tpc\n");
		return ret;
	}

	return 0;
}

void ufs_xring_close_hss1_clk(struct ufs_hba *hba)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	struct ufs_xring_clk *clk = host->clk;

	clk_disable_unprepare(clk->clk_ufs_mphy_cfg);
	clk_disable_unprepare(clk->pclk_ufs_apb);
	clk_disable_unprepare(clk->clk_ufs_core);
	clk_disable_unprepare(clk->aclk_ufsctrl_abrg_slv);
	clk_disable_unprepare(clk->aclk_ufsesi_abrg_slv);
	clk_disable_unprepare(clk->aclk_ufsctrl_tpc);
}

int ufs_xring_subsys_reset(struct ufs_hba *hba)
{
	int ret;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	xr_ufs_syscon_writel(host->hss1_regmap, UFS_HSS1_CRG_RESET_DERESET_VALUE, HSS1_CRG_RST0_W1C);

	usleep_range(5, 10);

	ufs_xring_close_hss1_clk(hba);

	xr_ufs_syscon_writel(host->hss1_regmap, UFS_HSS1_CRG_RESET_DERESET_VALUE, HSS1_CRG_RST0_W1S);

	usleep_range(5, 10);

	ret = ufs_xring_open_hss1_clk(hba);
	if (ret) {
		dev_err(hba->dev, "ufs open hss1_clk fail\n");
		return ret;
	}

	return 0;
}

int ufs_host_controller_init(struct ufs_hba *hba)
{
	int ret = 0;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	/* step: UFS HC init,do de-assert reset */
	/* UFS_SCTRL: ufshc reset de-assert */
	xr_ufs_writel(host->ufs_sctrl_mmio, 0x1, UFS_SYS_CTRL_UFS_SYS_RST_SWGT_W1S);

	if (host->is_fpga) {
		/* UFS_CTRL: HCE set 1 */
		ufshcd_writel(hba, CONTROLLER_ENABLE, REG_CONTROLLER_ENABLE);

		/* UFS_CTRL: HCE completion is 1 */
		ret = xr_ufs_wait_for_reg_timeout(hba->mmio_base, REG_CONTROLLER_ENABLE,
						CONTROLLER_ENABLE, CONTROLLER_ENABLE,
						10, UFS_WAIT_FOR_REG_TIMEOUT);
		if (ret) {
			dev_err(hba->dev, "%s: %d, REG_CONTROLLER_ENABLE = 0x%x.\n",
				__func__, __LINE__, ufshcd_readl(hba, REG_CONTROLLER_ENABLE));
			dev_err(hba->dev, "%s: Controller enable failed\n", __func__);
			return ret;
		}

		/* add enable_intc ops : enable UIC intc*/
		ufshcd_writel(hba, ufshcd_readl(hba,
			REG_INTERRUPT_ENABLE) | UFSHCD_UIC_MASK, REG_INTERRUPT_ENABLE);
	}

	return ret;
}

/**
 * ufs_xring_program_clk_div()
 * This function programs the clk divider value.
 * @hba: Private Structure pointer
 *
 */
int ufs_xring_program_div_clk(struct ufs_hba *hba)
{
	int ret;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	struct ufs_xring_clk *clk = host->clk;

	/* config div_ufs_clk_core: 1 */
	ret = clk_set_rate(clk->clk_ufs_core, 417792000);
	if (ret) {
		dev_err(hba->dev, "config div_ufs_clk_core fail:%d\n", ret);
		return ret;
	}

	/* config div_clk_ufs_mphy_cfg: 4 */
	ret = clk_set_rate(clk->clk_ufs_mphy_cfg, 104450000);
	if (ret) {
		dev_err(hba->dev, "config div_ufs_clk_core fail:%d\n", ret);
		return ret;
	}

	/* plk_ufs_apb :2 */
	ret = clk_set_rate(clk->pclk_ufs_apb, 208900000);
	if (ret) {
		dev_err(hba->dev, "config pclk_ufs_apb fail:%d\n", ret);
		return ret;
	}

	return ret;
}

int ufs_subsys_power_off(struct ufs_hba *hba)
{
	int ret;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	/* sel ufs reset iso value */
	ret = regmap_write(host->lms_crg_regmap, LMS_CRG_CLKDIV2, 0x1000100);
	if (ret) {
		dev_err(hba->dev, "write LMS_CRG_CLKDIV2 reg fail\n");
		return ret;
	}

	/* HSS1 bus enter idle */
	ret = regmap_write(host->lpis_actrl_regmap, LPIS_ACTRL_HSS1_BUS_PDOM_REQ, 0x180018);
	if (ret) {
		dev_err(hba->dev, "write LPIS_ACTRL_HSS1_BUS_PDOM_REQ reg fail\n");
		return ret;
	}

	ret = xr_ufs_syscon_wait_for_reg_timeout(host->lpis_actrl_regmap, LPIS_ACTRL_HSS1_BUS_PDOM_IDLE,
			GENMASK(4, 3) | GENMASK(10, 9),
			GENMASK(4, 3) | GENMASK(10, 9),
			10, 50);
	if (ret) {
		dev_err(hba->dev, "Failed to entering idle status\n");
		return ret;
	}

	ufs_xring_close_hss1_clk(hba);

	/* ufs iso en */
	ret = regmap_write(host->sys_ctrl_regmap, SYS_CTRL_ISOLATION_GROUP_USEC, 0x10001);
	if (ret) {
		dev_err(hba->dev, "write SYS_CTRL_ISOLATION_GROUP_USEC reg fail\n");
		return ret;
	}

	return 0;
}

int ufs_subsys_power_on(struct ufs_hba *hba)
{
	int ret;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	ret = ufs_xring_open_hss1_clk(hba);
	if (ret) {
		dev_err(hba->dev, "ufs open hss1_clk fail:%d\n", ret);
		return ret;
	}

	ufs_xring_close_hss1_clk(hba);

	/* ufs iso disable */
	ret = regmap_write(host->sys_ctrl_regmap, SYS_CTRL_ISOLATION_GROUP_USEC, 0x10000);
	if (ret) {
		dev_err(hba->dev, "write SYS_CTRL_ISOLATION_GROUP_USEC reg fail\n");
		return ret;
	}

	ret = xr_ufs_syscon_wait_for_reg_timeout(host->lpis_actrl_regmap, LPIS_ACTRL_MRC_ACK_1,
			BIT(15), BIT(15), 10, 100);
	if (ret) {
		dev_err(hba->dev, "ufs mem repair fail\n");
		return ret;
	}

	ret = ufs_xring_open_hss1_clk(hba);
	if (ret) {
		dev_err(hba->dev, "ufs open hss1_clk fail:%d\n", ret);
		return ret;
	}

	/* HSS1 bus exit idle */
	ret = regmap_write(host->lpis_actrl_regmap, LPIS_ACTRL_HSS1_BUS_PDOM_REQ, 0x180000);
	if (ret) {
		dev_err(hba->dev, "write LPIS_ACTRL_HSS1_BUS_PDOM_REQ reg fail\n");
		return ret;
	}

	ret = xr_ufs_syscon_wait_for_reg_timeout(host->lpis_actrl_regmap, LPIS_ACTRL_HSS1_BUS_PDOM_IDLE,
			GENMASK(4, 3), 0, 10, 50);
	if (ret) {
		dev_err(hba->dev, "Failed to exit idle status\n");
		return ret;
	}

	return 0;
}

int ufs_xring_link_startup_notify(struct ufs_hba *hba,
					enum ufs_notify_change_status status)
{
	int ret;
	u32 pa_tactivate;

	switch (status) {
	case POST_CHANGE:
		ret = ufshcd_dme_get(hba, UIC_ARG_MIB(PA_TACTIVATE), &pa_tactivate);
		if (!ret) {
			ret = ufshcd_dme_set(hba, UIC_ARG_MIB(PA_TACTIVATE), pa_tactivate + 1);
			if (ret)
				dev_err(hba->dev, "%s: Failed to set PA_TACTIVATE, ret= %d\n",
					__func__, ret);
			else
				dev_info(hba->dev, "%s: PA_TACTIVATE=%d\n", __func__, pa_tactivate + 1);
		} else {
			dev_err(hba->dev, "%s: Failed to get PA_TACTIVATE, ret= %d\n",
				__func__, ret);
		}
		break;
	default:
		break;
	}

	return 0;
}

int xring_ufs_platform_parse_clk(struct ufs_hba *hba)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	struct device *dev = hba->dev;
	struct ufs_xring_clk *clk = host->clk;

	clk->clk_ufs_core = devm_clk_get(dev, "clk_ufs_core");
	if (IS_ERR(clk->clk_ufs_core)) {
		dev_err(dev, "failed to parse clk clk_ufs_core\n");
		return PTR_ERR(clk->clk_ufs_core);
	}

	clk->clk_ufs_mphy_cfg = devm_clk_get(dev, "clk_ufs_mphy_cfg");
	if (IS_ERR(clk->clk_ufs_mphy_cfg)) {
		dev_err(dev, "failed to parse clk clk_ufs_mphy_cfg\n");
		return PTR_ERR(clk->clk_ufs_mphy_cfg);
	}

	clk->pclk_ufs_apb = devm_clk_get(dev, "pclk_ufs_apb");
	if (IS_ERR(clk->pclk_ufs_apb)) {
		dev_err(dev, "failed to parse clk pclk_ufs_apb\n");
		return PTR_ERR(clk->pclk_ufs_apb);
	}

	clk->aclk_ufsctrl_abrg_slv = devm_clk_get(dev, "aclk_ufsctrl_abrg_slv");
	if (IS_ERR(clk->aclk_ufsctrl_abrg_slv)) {
		dev_err(dev, "failed to parse clk aclk_ufsctrl_abrg_slv\n");
		return PTR_ERR(clk->aclk_ufsctrl_abrg_slv);
	}

	clk->aclk_ufsesi_abrg_slv = devm_clk_get(dev, "aclk_ufsesi_abrg_slv");
	if (IS_ERR(clk->aclk_ufsesi_abrg_slv)) {
		dev_err(dev, "failed to parse clk aclk_ufsesi_abrg_slv\n");
		return PTR_ERR(clk->aclk_ufsesi_abrg_slv);
	}

	clk->aclk_ufsctrl_tpc = devm_clk_get(dev, "aclk_ufsctrl_tpc");
	if (IS_ERR(clk->aclk_ufsctrl_tpc)) {
		dev_err(dev, "failed to parse clk aclk_ufsctrl_tpc\n");
		return PTR_ERR(clk->aclk_ufsctrl_tpc);
	}

	return 0;
}

void ufs_xring_enable_esi(struct ufs_hba *hba)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	unsigned int ufs_esi_reg[ESI_NR_IRQS/32];
	unsigned int ufs_esi_mask[ESI_NR_IRQS/32 + 1];
	int i;

	ufs_esi_reg[0] = UFS_ESI_MASK_2_OFFSET;
	ufs_esi_reg[1] = UFS_ESI_MASK_1_OFFSET;
	ufs_esi_reg[2] = UFS_ESI_MASK_0_OFFSET;

	ufs_esi_mask[0] = 0xffffffff;
	ufs_esi_mask[1] = 0xffffffff;
	ufs_esi_mask[2] = 0xffffffff;
	xr_ufs_rmwl(host->ufs_sctrl_mmio, UFS_ESI_DEVICE_ID_MASK, (0xff << 16),
				UFS_ESI_DEVICE_ID_OFFSET);

	for (i = 0; i < ESI_NR_IRQS; i++) {
		if (i % ESI_IRQ_TYPE == CQ_TEPS_OFFSET)
			__clear_bit(i % 32, (unsigned long *)(&(ufs_esi_mask[i / 32])));
	}
	for (i = 0; i < (ESI_NR_IRQS / 32); i++)
		xr_ufs_writel(host->ufs_sctrl_mmio, ufs_esi_mask[i], ufs_esi_reg[i]);

	ufshcd_writel(hba, ufshcd_readl(hba, REG_UFS_MEM_CFG) | 0x2,
		      REG_UFS_MEM_CFG);
}
