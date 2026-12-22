// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (c) 2024-2025 Xring, Inc. All rights reserved.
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
#include <linux/iommu.h>
#include <ufs_sys_ctrl.h>
#include "../../ufs-xring.h"
#include "ufs-xring-platform.h"
#include "ufs-xring-mphy.h"
#include <peri_crg.h>
#include <hss1_crg.h>
#include <DWC_ufshc_header.h>
#include <lms_crg.h>
#include <lpis_actrl.h>
#include <sys_ctrl.h>
#include <cbuck/cbuck_vr_ctrl.h>
#include <soc/xring/xr-clk-provider.h>
#include <dt-bindings/xring/common/clk/include/xring_o3/clk_resource.h>
#if IS_ENABLED(CONFIG_XRING_CPU_TEST_LPI)
#include "soc/xring/test_lpi.h"
#endif
#include <ufs/ufshcd.h>
#include <linux/pinctrl/consumer.h>
#include "soc/xring/xring_smmu_wrapper.h"
#include "drivers/ufs/core/ufs_trace.h"

#define PRODUCTTYPE_YINGTIAN   (0x4)

/*
 * Mirror of the core-private UFSHCD_UIC_PA_GENERIC_ERROR (ufshcd.c). The core
 * skips its register dumps when saved_uic_err == PA_GENERIC_ERROR, so using
 * this value lets us still force a reset without the noisy dump.
 */
#define UFS_XRING_UIC_PA_GENERIC_ERROR  (1 << 6)

/* Max gap allowed between consecutive DL errors of the sequence */
#define UFS_XRING_DL_ERR_MAX_GAP_MS 100

/*
 * Expected DL error sequence that triggers ERR error recovery. Each value is
 * the raw REG_UIC_ERROR_CODE_DATA_LINK_LAYER register.
 */
static const u32 ufs_xring_dl_err_seq[] = {
	0x80008000, 0x80000001, 0x80008000, 0x80000001,
};

static u32 g_hs_mode = PA_HS_MODE_B;
static u32 g_work_mode = UFS_HS_MODE;
static u8 g_lss_mode = HS_LSS_MODE;

void ufs_set_hs_mode(u32 hs_mode)
{
	g_hs_mode = hs_mode;
}

void ufs_set_work_mode(u32 work_mode)
{
	g_work_mode = work_mode;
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

static void ufshcd_dump_calibration_data(struct ufs_hba *hba)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	dev_err(hba->dev, "dump calibration data\n");

	for (int i = 0; i < CALIBRATION_DATA_COUNT; i++) {
		if (((i + 1)  & 0x3) == 0)
			dev_err(hba->dev, "[%d]: 0x%04x\n", i, host->resv_mm->calibration_data[i]);
		else
			dev_err(hba->dev, "[%d]: 0x%04x, ", i, host->resv_mm->calibration_data[i]);
	}

	dev_err(hba->dev, "ufs software calibration done\n");

}

/**
 * ufs_xring_dump_dbg_regs() - dump debug reg
 * @hba: per-adapter instance
 *
 */
void ufs_xring_dump_dbg_regs(struct ufs_hba *hba)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	u32 reg_val;

	/* UFS SYS CTRL */
	ufs_sysctrl_dump_regs(hba, UFS_SYS_CTRL_UFS_SYS_RST_SWGT_SET, UFS_SYS_CTRL_EXT_ESI_INTERRUPT_CLR_5,
		"UFS SysCtrl, ");

	/* LMS_CRG : UFS */
	reg_val = xr_ufs_syscon_readl(host->lms_crg_regmap, LMS_CRG_RST0_READ);
	dev_err(hba->dev, "reset_ufs_sys_n:%d,preset_ufs_apb_n:%d reset_ufs_crg_async_n:%d\n",
		(reg_val & LMS_CRG_RST0_READ_IP_RST_UFS_SYS_N_MASK)
			>> LMS_CRG_RST0_READ_IP_RST_UFS_SYS_N_SHIFT,
		(reg_val & LMS_CRG_RST0_READ_IP_PRST_UFS_APB_N_MASK)
			>> LMS_CRG_RST0_READ_IP_PRST_UFS_APB_N_SHIFT,
		(reg_val & LMS_CRG_RST0_READ_IP_RST_UFS_CRG_N_MASK)
			>> LMS_CRG_RST0_READ_IP_RST_UFS_CRG_N_SHIFT);

	/* HSS1_CRG : UFS */
	reg_val = xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_RST0_READ);
	dev_err(hba->dev, "reset_ufs_ela_n:%d reset_hss1_sctrl_n:%d\n",
		(reg_val & HSS1_CRG_RST0_READ_IP_RST_UFS_ELA_N_MASK)
			>> HSS1_CRG_RST0_READ_IP_RST_UFS_ELA_N_SHIFT,
		(reg_val & HSS1_CRG_RST0_READ_IP_RST_HSS1_SCTRL_N_MASK)
			>> HSS1_CRG_RST0_READ_IP_RST_HSS1_SCTRL_N_SHIFT);

	reg_val = xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_CLKGT0_READ);
	dev_err(hba->dev, "clk_ufs_mphy_cfg_en:%d pclk_ufs_apb_en:%d clk_ufs_core_en:%d\n",
		(reg_val & HSS1_CRG_CLKGT0_READ_GT_CLK_UFS_MPHY_CFG_MASK)
			>> HSS1_CRG_CLKGT0_READ_GT_CLK_UFS_MPHY_CFG_SHIFT,
		(reg_val & HSS1_CRG_CLKGT0_READ_GT_PCLK_UFS_APB_MASK)
			>> HSS1_CRG_CLKGT0_READ_GT_PCLK_UFS_APB_SHIFT,
		(reg_val & HSS1_CRG_CLKGT0_READ_GT_CLK_UFS_CORE_MASK)
			>> HSS1_CRG_CLKGT0_READ_GT_CLK_UFS_CORE_SHIFT);

	reg_val = xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_CLKGT0_READ);
	dev_err(hba->dev, "pclk_ufs_perf_stat_en:%d pclk_hss1_sctrl_en:%d clk_hss1_noc_ufs_en:%d\n",
		(reg_val & HSS1_CRG_CLKGT0_READ_GT_PCLK_UFS_PERF_STAT_MASK)
			>> HSS1_CRG_CLKGT0_READ_GT_PCLK_UFS_PERF_STAT_SHIFT,
		(reg_val & HSS1_CRG_CLKGT0_READ_GT_PCLK_HSS1_SCTRL_MASK)
			>> HSS1_CRG_CLKGT0_READ_GT_PCLK_HSS1_SCTRL_SHIFT,
		(reg_val & HSS1_CRG_CLKGT0_READ_GT_CLK_HSS1_NOC_UFS_MASK)
			>> HSS1_CRG_CLKGT0_READ_GT_CLK_HSS1_NOC_UFS_SHIFT);

	reg_val = xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_CLKGT1_READ);
	dev_err(hba->dev, "pclk_ufsctrl_tpc_en:%d clk_ufs_ela_en:%d\n",
		(reg_val & HSS1_CRG_CLKGT1_READ_GT_PCLK_UFSCTRL_TPC_MASK)
			>> HSS1_CRG_CLKGT1_READ_GT_PCLK_UFSCTRL_TPC_SHIFT,
		(reg_val & HSS1_CRG_CLKGT1_READ_GT_CLK_UFS_ELA_MASK)
			>> HSS1_CRG_CLKGT1_READ_GT_CLK_UFS_ELA_SHIFT);

	/* UFS device reset state */
	reg_val = xr_ufs_readl(host->ufs_sctrl_mmio, UFS_SYS_CTRL_UFS_DEVC_RST_N);
	dev_err(hba->dev, "UFS device reset state:0x%x\n",
		(reg_val & UFS_SYS_CTRL_UFS_DEVC_RST_N_UFS_RST_N_MASK)
			>> UFS_SYS_CTRL_UFS_DEVC_RST_N_UFS_RST_N_SHIFT);

	/* UFS GT_CLK_HSS1 */
	reg_val = xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_CLKGT0_READ);
	dev_err(hba->dev, "GT_CLK_HSS1_NOC_UFS:0x%x,GT_CLK_UFS_CORE:0x%x GT_PCLK_UFS_APB:0x%x,GT_CLK_UFS_MPHY_CFG:0x%x GT_PCLK_UFS_PERF_STAT:0x%x,\n",
		(reg_val & HSS1_CRG_CLKGT0_READ_GT_CLK_HSS1_NOC_UFS_MASK)
			>> HSS1_CRG_CLKGT0_READ_GT_CLK_HSS1_NOC_UFS_SHIFT,
		(reg_val & HSS1_CRG_CLKGT0_READ_GT_CLK_UFS_CORE_MASK)
			>> HSS1_CRG_CLKGT0_READ_GT_CLK_UFS_CORE_SHIFT,
		(reg_val & HSS1_CRG_CLKGT0_READ_GT_PCLK_UFS_APB_MASK)
			>> HSS1_CRG_CLKGT0_READ_GT_PCLK_UFS_APB_SHIFT,
		(reg_val & HSS1_CRG_CLKGT0_READ_GT_CLK_UFS_MPHY_CFG_MASK)
			>> HSS1_CRG_CLKGT0_READ_GT_CLK_UFS_MPHY_CFG_SHIFT,
		(reg_val & HSS1_CRG_CLKGT0_READ_GT_PCLK_UFS_PERF_STAT_MASK)
			>> HSS1_CRG_CLKGT0_READ_GT_PCLK_UFS_PERF_STAT_SHIFT);

	/* SC_GT_CLK_UFS */
	reg_val = xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_CLKDIV1);
	dev_err(hba->dev, "SC_GT_CLK_UFS_MPHY_CFG:0x%x,SC_GT_CLK_UFS_CORE:0x%x\n",
		(reg_val & HSS1_CRG_CLKDIV1_SC_GT_CLK_UFS_MPHY_CFG_MASK)
			>> HSS1_CRG_CLKDIV1_SC_GT_CLK_UFS_MPHY_CFG_SHIFT,
		(reg_val & HSS1_CRG_CLKDIV1_SC_GT_CLK_UFS_CORE_MASK)
			>> HSS1_CRG_CLKDIV1_SC_GT_CLK_UFS_CORE_SHIFT);

	/* DIV_CLK_UFS */
	reg_val = xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_CLKDIV0);
	dev_err(hba->dev, "DIV_CLK_HSS1_NOC_CFG:0x%x\n",
		(reg_val & HSS1_CRG_CLKDIV0_DIV_CLK_HSS1_NOC_CFG_MASK)
			>> HSS1_CRG_CLKDIV0_DIV_CLK_HSS1_NOC_CFG_SHIFT);

	reg_val = xr_ufs_syscon_readl(host->hss1_regmap, HSS1_CRG_CLKDIV1);
	dev_err(hba->dev, "DIV_CLK_UFS_MPHY_CFG:0x%x, DIV_CLK_UFS_CORE:0x%x\n",
		(reg_val & HSS1_CRG_CLKDIV1_DIV_CLK_UFS_MPHY_CFG_MASK)
			>> HSS1_CRG_CLKDIV1_DIV_CLK_UFS_MPHY_CFG_SHIFT,
		(reg_val & HSS1_CRG_CLKDIV1_DIV_CLK_UFS_CORE_MASK)
			>> HSS1_CRG_CLKDIV1_DIV_CLK_UFS_CORE_SHIFT);

	dev_err(hba->dev, "ufs_use_rom_fw = %d\n", host->resv_mm->ufs_use_rom_fw);

	ufshcd_dump_calibration_data(hba);

	if (hba->mcq_enabled)
		ufs_xring_mcq_dump_register(hba);

#if IS_ENABLED(CONFIG_XRING_CPU_TEST_LPI)
	unsigned int cpu;

	for_each_possible_cpu(cpu) {
		dev_err(hba->dev, "gic cpu %d lpi is %s\n", cpu,
					lpi_is_enabled(cpu) ? "enabled" : "disabled");
	}
#endif
}

static int smmu_power_on(struct ufs_hba *hba)
{
	int err;
	struct device *dev = hba->dev;

	/* tbu1 bypass disable */
	err = xring_smmu_tbu_bypass(dev, "peri_smmu_tbu0_bypass", XRING_SMMU_TBU_BYPASS_DISABLE);
	if (err < 0) {
		dev_err(dev, "Failed to peri_smmu_tbu0_bypass disable, %d\n", err);
		return err;
	}

	/* turn on tcu */
	err = xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_ON);
	if (err < 0) {
		dev_err(dev, "Failed to turn on tcu, %d\n", err);
		return err;
	}

	/* turn on tbu */
	err = xring_smmu_tbu_ctrl(dev, "peri_smmu_tbu0", XRING_SMMU_TBU_POWER_ON);
	if (err < 0) {
		dev_err(dev, "Failed to turn on tbu, %d\n", err);
		goto tcu_power_off;
	}

	return 0;

tcu_power_off:
	(void)xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_OFF);

	return err;
}


static int smmu_power_off(struct ufs_hba *hba)
{
	int err;
	struct device *dev = hba->dev;

	/* turn off tbu */
	err = xring_smmu_tbu_ctrl(dev, "peri_smmu_tbu0", XRING_SMMU_TBU_POWER_OFF);
	if (err < 0) {
		dev_err(dev, "Failed to turn on tbu, %d\n", err);
		return err;
	}

	/* turn off tcu */
	err = xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_OFF);
	if (err < 0) {
		dev_err(dev, "Failed to turn on tcu, %d\n", err);
		return err;
	}

	/* tbu1 bypass enable */
	err = xring_smmu_tbu_bypass(dev, "peri_smmu_tbu0_bypass", XRING_SMMU_TBU_BYPASS_ENABLE);
	if (err < 0) {
		dev_err(dev, "Failed to peri_smmu_tbu0_bypass disable, %d\n", err);
		return err;
	}

	return err;
}

int ufs_dts_config_parse_platform(struct ufs_hba *hba)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	struct of_phandle_args smmu_configs;
	int ret = 0;
	struct device_node *np = hba->dev->of_node;

	if (!of_property_read_bool(np, "smmu_default_iommu")) {
		dev_info(hba->dev, "UFS smmu_default_iommu not opened.");
		return ret;
	}

	ret = of_parse_phandle_with_args(np, "iommus", "#iommu-cells",
					0, &smmu_configs);

	if (ret) {
		dev_err(hba->dev, "UFS parse iommus failed:%d!", ret);
		return ret;
	}

	host->smmu_sid = smmu_configs.args[0];
	host->smmu_ssid = smmu_configs.args[1];
	dev_info(hba->dev, "host->smmu_sid: %u host->smmu_ssid:%u\n",  host->smmu_sid, host->smmu_ssid);

	if (dev_iommu_priv_get(hba->dev) && !smmu_power_on(hba))
		host->smmu_enabled = true;
	else
		host->smmu_enabled = false;

	dev_info(hba->dev, "smmu_enabled: %d\n",  host->smmu_enabled);

	return ret;
}

static bool ufs_xring_is_devfreq_scaling_required(struct ufs_hba *hba,
					       unsigned long freq, bool scale_up)
{
	struct ufs_clk_info *clki;
	struct list_head *head = &hba->clk_list_head;

	if (list_empty(head))
		return false;

	if (hba->use_pm_opp)
		return freq != hba->clk_scaling.target_freq;

	list_for_each_entry(clki, head, list) {
		if (!IS_ERR_OR_NULL(clki->clk)) {
			if (scale_up && clki->max_freq) {
				if (clki->curr_freq == clki->max_freq)
					continue;
				return true;
			} else if (!scale_up && clki->min_freq) {
				if (clki->curr_freq == clki->min_freq)
					continue;
				return true;
			}
		}
	}

	return false;
}

static int ufs_xring_devfreq_scale(struct ufs_hba *hba, bool scale_up)
{
	int ret;
	struct ufs_clk_info *clki;
	struct list_head *head = &hba->clk_list_head;

	/* ufs vote peri vdd */
	if (scale_up) {
		ret = peribus_set_rate(VOTE_MNG2_PERIBUS_CH3, PERI_DVFS_VOLT_3);
		if (ret) {
			dev_err(hba->dev, "%s: failed to vote peri DVFS during scale-up, ret= %d!\n",
							__func__, ret);
			return ret;
		}
	} else {
		ret = peribus_set_rate(VOTE_MNG2_PERIBUS_CH3, PERI_DVFS_VOLT_0);
		if (ret) {
			dev_err(hba->dev, "%s: failed to vote peri DVFS during scale-down, ret= %d!\n",
							__func__, ret);
			return ret;
		}
	}

	if (list_empty(head))
		goto out;

	list_for_each_entry(clki, head, list) {
		if (!IS_ERR_OR_NULL(clki->clk)) {
			if (scale_up && clki->max_freq) {
				if (clki->curr_freq == clki->max_freq)
					continue;

				clki->curr_freq = clki->max_freq;

			} else if (!scale_up && clki->min_freq) {
				if (clki->curr_freq == clki->min_freq)
					continue;

				clki->curr_freq = clki->min_freq;
			}
		}
	}

out:
	return ret;
}

static int ufs_xring_devfreq_target(struct device *dev,
				unsigned long *freq, u32 flags)
{
	int ret = 0;
	struct ufs_hba *hba = dev_get_drvdata(dev);
	ktime_t start;
	bool scale_up = false, sched_clk_scaling_suspend_work = false;
	struct list_head *clk_list = &hba->clk_list_head;
	struct ufs_clk_info *clki = NULL;

	if (!ufshcd_is_clkscaling_supported(hba))
		return -EINVAL;

	if (hba->use_pm_opp) {
		struct dev_pm_opp *opp;

		/* Get the recommended frequency from OPP framework */
		opp = devfreq_recommended_opp(dev, freq, flags);
		if (IS_ERR(opp))
			return PTR_ERR(opp);

		dev_pm_opp_put(opp);
	} else {
		/* Override with the closest supported frequency */
		clki = list_first_entry(&hba->clk_list_head, struct ufs_clk_info,
					list);
		*freq =	(unsigned long) clk_round_rate(clki->clk, *freq);
	}

	scoped_guard(spinlock_irqsave, &hba->clk_scaling.lock)
	{
		/* Skip scaling clock when err handler progress, 0x1: UFSHCD_EH_IN_PROGRESS */
		if (hba->eh_flags & 0x1)
			return 0;

		/* Skip scaling clock when clock scaling is suspended */
		if (hba->clk_scaling.is_suspended) {
			dev_warn(hba->dev, "clock scaling is suspended, skip");
			return 0;
		}

		if (!hba->clk_scaling.active_reqs)
			sched_clk_scaling_suspend_work = true;

		if (list_empty(clk_list))
			goto out;

		/* Decide based on the target or rounded-off frequency and update */
		if (hba->use_pm_opp)
			scale_up = *freq > hba->clk_scaling.target_freq;
		else
			scale_up = *freq == clki->max_freq;

		if (!hba->use_pm_opp && !scale_up)
			*freq = clki->min_freq;

		/* Update the frequency */
		if (!ufs_xring_is_devfreq_scaling_required(hba, *freq, scale_up)) {
			ret = 0;
			goto out; /* no state change required */
		}
	}

	start = ktime_get();
	ret = ufs_xring_devfreq_scale(hba, scale_up);
	if (!ret)
		hba->clk_scaling.target_freq = *freq;

	trace_ufshcd_profile_clk_scaling(hba,
		(scale_up ? "up" : "down"),
		ktime_to_us(ktime_sub(ktime_get(), start)), ret);

out:
	if (sched_clk_scaling_suspend_work &&
			(!scale_up || hba->clk_scaling.suspend_on_no_request))
		queue_work(hba->clk_scaling.workq,
			   &hba->clk_scaling.suspend_work);

	return ret;
}

/**
 * ufs_xring_config_scaling_param - called to configure clock scaling parameters
 * @hba: host controller instance
 * @p: devfreq's user device profile
 * @d: ``void *data`` fed to struct devfreq and devfreq_add_device
 *
 */
void ufs_xring_config_scaling_param(struct ufs_hba *hba,
				struct devfreq_dev_profile *p,
				struct devfreq_simple_ondemand_data *d)
{
	p->polling_ms = 60;
	p->timer = DEVFREQ_TIMER_DELAYED;
	p->target = ufs_xring_devfreq_target;
	d->upthreshold = 70;
	d->downdifferential = 65;
}

int ufs_xring_link_startup_notify(struct ufs_hba *hba,
					enum ufs_notify_change_status status)
{
	int ret;

	switch (status) {
	case PRE_CHANGE:
		g_lss_mode = LS_LSS_MODE;
		ret = ufs_xring_save_config_time_set(hba);
		if (ret)
			dev_err(hba->dev, "%s: Failed to set savecfgtime, ret= %d\n",
					__func__, ret);
		break;
	case POST_CHANGE:
		g_lss_mode = HS_LSS_MODE;
		break;
	default:
		break;
	}

	return 0;
}

int ufs_xring_clk_scale_notify(struct ufs_hba *hba, bool scale_up,
			unsigned long target_freq, enum ufs_notify_change_status status)
{
	int ret = 0;
	unsigned long uic_cmd_timeout = jiffies + msecs_to_jiffies(UFS_UIC_CMD_TIMEOUT_DEFAULT);
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	static u32 ahit;

	/* check the host controller state before config auto hibern8 status */
	/* clk_scaling.is_allowed maybe modify in ufs sr flow*/
	if (!ufshcd_is_hba_active(hba) || !hba->clk_scaling.is_allowed)
		return 0;

	if (status == PRE_CHANGE) {
		/* check ufs uic cmd in execution */
		while (mutex_trylock(&hba->uic_cmd_mutex)) {
			usleep_range(10, 100);
			if (time_after(jiffies, uic_cmd_timeout)) {
				if (mutex_trylock(&hba->uic_cmd_mutex))
					return -ETIMEDOUT;
			}
		}

		/* check UFS_IDLE_IND */
		ret = xr_ufs_wait_for_reg_timeout(host->ufs_sctrl_mmio, UFS_SYS_CTRL_DWC_UFSHC_STAT,
							UFS_SYS_CTRL_DWC_UFSHC_STAT_UFS_IDLE_IND_MASK,
							UFS_SYS_CTRL_DWC_UFSHC_STAT_UFS_IDLE_IND_MASK,
							10, UFS_WAIT_FOR_REG_TIMEOUT);
		if (ret)
			return ret;

		/* disable auto hibernat8 */
		ahit = hba->ahit;
		ufshcd_auto_hibern8_update(hba, 0);

		/* ufs vote peri vdd */
		if (scale_up) {
			ret = peribus_set_rate(VOTE_MNG2_PERIBUS_CH3, PERI_DVFS_VOLT_3);
			if (ret) {
				dev_err(hba->dev, "%s: failed to vote peri DVFS during scale-up, ret= %d!\n",
								__func__, ret);
				return ret;
			}
		}
	} else {
		mutex_unlock(&hba->uic_cmd_mutex);
		/* enable auto hibernat8 */
		ufshcd_auto_hibern8_update(hba, ahit);
		if (!scale_up) {
			ret = peribus_set_rate(VOTE_MNG2_PERIBUS_CH3, PERI_DVFS_VOLT_0);
			if (ret) {
				dev_err(hba->dev, "%s: failed to vote peri DVFS during scale-down, ret= %d!\n",
								__func__, ret);
				return ret;
			}
		}
	}

	return ret;
}

void ufs_xring_set_platform_caps(struct ufs_hba *hba)
{
	hba->caps |= UFSHCD_CAP_CLK_SCALING;

	/* Disable WriteBooster */
	//hba->caps &= ~UFSHCD_CAP_WB_EN;

	/* Disable ufs crypt */
	//hba->caps &= ~UFSHCD_CAP_CRYPTO;
}

void ufs_xring_ufs_subsystem_clk_cfg_platform(struct ufs_hba *hba)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	if (host->is_fpga) {
		xr_ufs_rmwl(host->ufs_sctrl_mmio, GENMASK(15, 0), 0x13, UFS_SYS_CTRL_UFS_MISC_CTRL);
		xr_ufs_rmwl(host->ufs_sctrl_mmio, GENMASK(2, 0), 0x00, UFS_SYS_CTRL_DWC_MPHY_CTRL_1);
	}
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

__maybe_unused static void ufs_xring_open_hss1_clk_by_cfgreg(struct ufs_hba *hba)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	/* ufs clk open */
	/* ufs clk front gate */
	xr_ufs_syscon_writel(host->hss1_regmap, 0x30003000, HSS1_CRG_CLKDIV1);
	/* ufs clk back gate */
	xr_ufs_syscon_writel(host->hss1_regmap, 0x000000f2, HSS1_CRG_CLKGT0_SET);
	/* ufs clk back gate */
	xr_ufs_syscon_writel(host->hss1_regmap, 0x00000080, HSS1_CRG_CLKGT1_SET);
}

int ufs_xring_open_hss1_clk(struct ufs_hba *hba)
{
	int ret = 0;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	struct ufs_xring_clk *clk = host->clk;

	if (IS_ERR_OR_NULL(clk->clk_ufs_mphy_cfg) || IS_ERR_OR_NULL(clk->pclk_ufs_apb) ||
		IS_ERR_OR_NULL(clk->clk_ufs_core) || IS_ERR_OR_NULL(clk->pclk_ufs_perf_stat) ||
		IS_ERR_OR_NULL(clk->clk_hss1_noc_ufs) || IS_ERR_OR_NULL(clk->pclk_ufsctrl_tpc))
		goto err_handle;

	ret = clk_prepare_enable(clk->clk_ufs_mphy_cfg);
	if (ret) {
		dev_err(hba->dev, "[UFS] failed to enable clk clk_ufs_mphy_cfg\n");
		return ret;
	}

	ret = clk_prepare_enable(clk->pclk_ufs_apb);
	if (ret) {
		dev_err(hba->dev, "[UFS] failed to enable clk pclk_ufs_apb\n");
		return ret;
	}

	ret = clk_prepare_enable(clk->clk_ufs_core);
	if (ret) {
		dev_err(hba->dev, "[UFS] failed to enable clk clk_ufs_core\n");
		return ret;
	}

	ret = clk_prepare_enable(clk->pclk_ufs_perf_stat);
	if (ret) {
		dev_err(hba->dev, "[UFS] failed to enable clk pclk_ufs_perf_stat\n");
		return ret;
	}

	ret = clk_prepare_enable(clk->clk_hss1_noc_ufs);
	if (ret) {
		dev_err(hba->dev, "[UFS] failed to enable clk clk_hss1_noc_ufs\n");
		return ret;
	}

	ret = clk_prepare_enable(clk->pclk_ufsctrl_tpc);
	if (ret) {
		dev_err(hba->dev, "[UFS] failed to enable clk pclk_ufsctrl_tpc\n");
		return ret;
	}

	return ret;

err_handle:
	if (host->is_fpga || host->is_emu) {
		/* config ufs clk by conifg hss1 crg reg */
		ufs_xring_open_hss1_clk_by_cfgreg(hba);
	}

	return ret;
}

__maybe_unused static void ufs_xring_close_hss1_clk_by_cfgreg(struct ufs_hba *hba)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	/* ufs clk close */
	/* ufs clk back gate */
	xr_ufs_syscon_writel(host->hss1_regmap, 0x000000f2, HSS1_CRG_CLKGT0_CLR);
	/* ufs clk back gate */
	xr_ufs_syscon_writel(host->hss1_regmap, 0x00000080, HSS1_CRG_CLKGT1_CLR);
	/* ufs clk front gate */
	xr_ufs_syscon_writel(host->hss1_regmap, 0x30000000, HSS1_CRG_CLKDIV1);
}

void ufs_xring_close_hss1_clk(struct ufs_hba *hba)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	struct ufs_xring_clk *clk = host->clk;

	if (IS_ERR_OR_NULL(clk->clk_ufs_mphy_cfg) || IS_ERR_OR_NULL(clk->pclk_ufs_apb) ||
		IS_ERR_OR_NULL(clk->clk_ufs_core) || IS_ERR_OR_NULL(clk->pclk_ufs_perf_stat) ||
		IS_ERR_OR_NULL(clk->clk_hss1_noc_ufs) || IS_ERR_OR_NULL(clk->pclk_ufsctrl_tpc))
		goto err_handle;

	clk_disable_unprepare(clk->clk_ufs_mphy_cfg);
	clk_disable_unprepare(clk->pclk_ufs_apb);
	clk_disable_unprepare(clk->clk_ufs_core);
	clk_disable_unprepare(clk->pclk_ufs_perf_stat);
	clk_disable_unprepare(clk->clk_hss1_noc_ufs);
	clk_disable_unprepare(clk->pclk_ufsctrl_tpc);

	return;

err_handle:
	if (host->is_fpga || host->is_emu) {
		/* config ufs clk by conifg hss1 crg reg */
		ufs_xring_close_hss1_clk_by_cfgreg(hba);
	}
}

int ufs_xring_subsys_reset(struct ufs_hba *hba)
{
	int ret;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	if (host->is_fpga) {
		ret = regmap_write(host->lms_crg_regmap, LMS_CRG_RST0_CLR, 0x00000004);
		if (ret) {
			dev_err(hba->dev, "[UFS] write LMS_CRG_RST0_CLR reg fail\n");
			return ret;
		}

		/* ufs clk close */
		ufs_xring_close_hss1_clk(hba);

		/* ufs reset */
		ret = regmap_write(host->lms_crg_regmap, LMS_CRG_RST0_CLR, 0x00000003);
		if (ret) {
			dev_err(hba->dev, "[UFS] write LMS_CRG_RST0_CLR reg fail\n");
			return ret;
		}
		ret = regmap_write(host->lms_crg_regmap, LMS_CRG_RST0_SET, 0x00000003);
		if (ret) {
			dev_err(hba->dev, "[UFS] write LMS_CRG_RST0_CLR reg fail\n");
			return ret;
		}
		usleep_range(5, 10);

		/* ufs clk open */
		ret = ufs_xring_open_hss1_clk(hba);
		if (ret) {
			dev_err(hba->dev, "[UFS] ufs open hss1_clk fail\n");
			return ret;
		}

		/* ufs reset */
		ret = regmap_write(host->lms_crg_regmap, LMS_CRG_RST0_SET, 0x00000004);
		if (ret) {
			dev_err(hba->dev, "[UFS] write LMS_CRG_RST0_SET reg fail\n");
			return ret;
		}
	} else {
		if (host->dl_err_reset) {
			dev_err(hba->dev, "dl err seq trigger reset\n");
			/* UFS bus deconnect */
			ret = regmap_write(host->lpis_actrl_regmap, LPIS_ACTRL_HSS1_NOC_PDOM_REQ, 0x00020002);
			if (ret) {
				dev_err(hba->dev, "write UFS bus deconnect reg fail\n");
				return ret;
			}

			ret = xr_ufs_syscon_wait_for_reg_timeout(host->lpis_actrl_regmap, LPIS_ACTRL_HSS1_NOC_PDOM_IDLE,
					GENMASK(3, 2),
					GENMASK(3, 2),
					1, 100);
			if (ret) {
				dev_err(hba->dev, "Failed to entering idle status\n");
				return ret;
			}
		}

		/* ufs crg reset */
		xr_ufs_syscon_writel(host->lms_crg_regmap, 0x00000004, LMS_CRG_RST0_CLR);
		usleep_range(5, 10);

		ufs_xring_close_hss1_clk(hba);

		usleep_range(5, 10);

		/* ufs subsystem reset */
		xr_ufs_syscon_writel(host->lms_crg_regmap, 0x00000003, LMS_CRG_RST0_CLR);

		if (host->dl_err_reset) {
			/* UFS bus reconnect */
			ret = regmap_write(host->lpis_actrl_regmap, LPIS_ACTRL_HSS1_NOC_PDOM_REQ, 0x00020000);
			if (ret) {
				dev_err(hba->dev, "write LPIS_ACTRL_HSS1_BUS_PDOM_REQ reg fail\n");
				return ret;
			}

			ret = xr_ufs_syscon_wait_for_reg_timeout(host->lpis_actrl_regmap, LPIS_ACTRL_HSS1_NOC_PDOM_IDLE,
					LPIS_ACTRL_HSS1_NOC_PDOM_IDLE_HSS1_NOC_PDOM_UFS_IDLEACK_MASK, 0x0, 1, 100);
			if (ret) {
				dev_err(hba->dev, "UFS bus reconnect failed.\n");
				return ret;
			}
		}

		/* ufs subsystem de-reset */
		xr_ufs_syscon_writel(host->lms_crg_regmap, 0x00000003, LMS_CRG_RST0_SET);

		ret = ufs_xring_open_hss1_clk(hba);
		if (ret) {
			dev_err(hba->dev, "ufs open hss1_clk fail\n");
			return ret;
		}

		usleep_range(5, 10);

		/* ufs crg de-reset */
		xr_ufs_syscon_writel(host->lms_crg_regmap, 0x00000004, LMS_CRG_RST0_SET);
		host->dl_err_reset = false;
	}

	UFS_LOG_DEBUG("ufs xring subsys reset done!\n");

	return 0;
}

static int ufs_hslss_config(struct ufs_hba *hba)
{
	static struct pinctrl *hslss_pinctrl;
	static struct pinctrl_state *pinctrl_init_state;
	static struct pinctrl_state *pinctrl_defult_state;
	struct device *dev = hba->dev;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	int ret;

	/* get pinctrl */
	if (!hslss_pinctrl) {
		/* get pinctrl handle */
		hslss_pinctrl = devm_pinctrl_get(dev);
		if (IS_ERR_OR_NULL(hslss_pinctrl)) {
			ret = PTR_ERR(hslss_pinctrl);
			dev_err(dev, "%s: Target does not use pinctrl %d\n", __func__, ret);
			return ret;
		}

		/* find pinctrl state by name */
		pinctrl_init_state = pinctrl_lookup_state(hslss_pinctrl, "init");
		if (IS_ERR_OR_NULL(pinctrl_init_state)) {
			ret = PTR_ERR(pinctrl_init_state);
			dev_err(dev, "%s: Can not lookup default pinstate %d\n", __func__, ret);
			return ret;
		}

		pinctrl_defult_state = pinctrl_lookup_state(hslss_pinctrl, "default");
		if (IS_ERR_OR_NULL(pinctrl_defult_state)) {
			ret = PTR_ERR(pinctrl_defult_state);
			dev_err(dev, "%s: Can not lookup default pinstate %d\n", __func__, ret);
			return ret;
		}
	}

	if (host->resv_mm->hs_lss && g_lss_mode == HS_LSS_MODE) {
		/* set host hs resetmode */
		xr_ufs_rmwl(host->ufs_sctrl_mmio, BIT(1), BIT(1), UFS_SYS_CTRL_DWC_UFSHC_CTRL);
		usleep_range(5, 10);

		/* set device lss pin to high */
		ret = pinctrl_select_state(hslss_pinctrl, pinctrl_defult_state);
		if (ret) {
			dev_err(dev, "could not select defult state\n");
			return ret;
		}
		dev_info(hba->dev, "%s: Gpio66 set high\n", __func__);
	} else {
		/* set device lss pin to low */
		ret = pinctrl_select_state(hslss_pinctrl, pinctrl_init_state);
		if (ret) {
			dev_err(dev, "could not select init state\n");
			return ret;
		}
		dev_err(hba->dev, "%s: Gpio66 set low\n", __func__);

		if (g_lss_mode == LS_LSS_MODE)
			host->resv_mm->hsLss_fail_count = (host->resv_mm->hsLss_fail_count & 0xFFFF) |
					(((host->resv_mm->hsLss_fail_count >> 16) + 1) & 0xFFFF) << 16;

		dev_err(hba->dev, "%s: hsLss_fail_count=0x%x\n", __func__, host->resv_mm->hsLss_fail_count);
	}

	return 0;
}

int ufs_host_controller_init(struct ufs_hba *hba)
{
	int ret = 0;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	if (IS_ERR_OR_NULL(host->resv_mm)) {
		dev_err(hba->dev, "[UFS] %s host reserved mm is err or fail!\n", __func__);
		return PTR_ERR(host->resv_mm);
	}

	if (host->is_fpga) {
		if (host->resv_mm->hs_lss == HS_LSS_MODE) {
			/* cfg ufs hs link up mode */
			xr_ufs_rmwl(host->ufs_sctrl_mmio, BIT(1), BIT(1), UFS_SYS_CTRL_DWC_UFSHC_CTRL);

			/* cfg ufs device hs lss */
			xr_ufs_rmwl(host->ufs_sctrl_mmio, BIT_MASK(9), BIT_MASK(9), UFS_SYS_CTRL_UFS_FPGA);
		}
	} else {
		if (host->resv_mm->board_id == PRODUCTTYPE_YINGTIAN) {
			ret = ufs_hslss_config(hba);
			if (ret) {
				dev_err(hba->dev, "ufs hslss config fail\n");
				return ret;
			}
		} else {
			/* set ufs ls lss */
			if (host->resv_mm->hs_lss) {
				xr_ufs_rmwl(host->ufs_sctrl_mmio, BIT(1), BIT(1), UFS_SYS_CTRL_DWC_UFSHC_CTRL);
				usleep_range(5, 10);
			}
		}
	}

	xr_ufs_writel(host->ufs_sctrl_mmio, 0x1, UFS_SYS_CTRL_UFS_SYS_RST_SWGT_SET);

	if (host->is_fpga) {
		/* UFS_CTRL: HCE set 1 */
		ufshcd_writel(hba, 0x01, 0x34);
		/* UFS_CTRL: HCE completion is 1 */
		ret = xr_ufs_wait_for_reg_timeout(hba->mmio_base, REG_CONTROLLER_ENABLE,
				CONTROLLER_ENABLE, CONTROLLER_ENABLE,
				10, UFS_WAIT_FOR_REG_TIMEOUT);
		if (ret) {
			dev_err(hba->dev, "[UFS] %s: Controller enable failed\n", __func__);
			return ret;
		}

		/* UFS_CTRL: dis LP_AH8 */
		ufshcd_rmwl(hba, GENMASK(17, 16), 0x0, BUSTHRTL);

		/* UFS_CTRL: cfg HCLKDIV */
		ufshcd_rmwl(hba, GENMASK(15, 0), 0x05, HCLKDIV);
		/* add enable_intc ops : enable UIC intc*/
		ufshcd_writel(hba, ufshcd_readl(hba,
			REG_INTERRUPT_ENABLE) | UFSHCD_UIC_MASK, REG_INTERRUPT_ENABLE);
	}

	UFS_LOG_DEBUG("ufs host controller init done! hs_lss=%d\n", host->resv_mm->hs_lss);
	if (host->smmu_enabled) {
		/* config sid */
		for (int i = 0; i < 8; i++) {
			xr_ufs_writel(host->ufs_sctrl_mmio, (host->smmu_sid & 0xff) |
						(host->smmu_sid & 0xff) << 8 |
						(host->smmu_sid & 0xff) << 16 |
						(host->smmu_sid & 0xff) << 24,
						UFS_SYS_CTRL_SID_0_3_MAP + i * 4);
		}
		/* config ssid */
		for (int i = 0; i < 8; i++) {
			xr_ufs_writel(host->ufs_sctrl_mmio, (host->smmu_ssid & 0xff) |
						(host->smmu_ssid & 0xff) << 8 |
						(host->smmu_ssid & 0xff) << 16 |
						(host->smmu_ssid & 0xff) << 24,
						UFS_SYS_CTRL_SSID_0_3_MAP + i * 4);
		}
		if (host->smmu_ssid) {
			/* config ssidv */
			xr_ufs_writel(host->ufs_sctrl_mmio, 0x1, UFS_SYS_CTRL_SSID_RELATED);
		}

	}

	return ret;
}

__maybe_unused static int ufs_xring_program_div_clk_byreg(struct ufs_hba *hba)
{
	int ret = 0;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	xr_ufs_syscon_writel(host->hss1_regmap, 0x0fc00040, HSS1_CRG_CLKDIV1);

	xr_ufs_syscon_writel(host->hss1_regmap, 0x003f0007, HSS1_CRG_CLKDIV1);

	xr_ufs_syscon_writel(host->hss1_regmap, 0x003f0003, HSS1_CRG_CLKDIV0);

	ret = xr_ufs_syscon_wait_for_reg_timeout(host->hss1_regmap, HSS1_CRG_CLKST3,
		F3_UFS_CLK_DIV_READY, F3_UFS_CLK_DIV_READY, 10, UFS_WAIT_FOR_REG_TIMEOUT);
	if (ret)
		dev_err(hba->dev, "wait for div clk fail:%d\n", ret);

	UFS_LOG_DEBUG("ufs xring program div clk done!\n");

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
	int ret = 0;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	struct ufs_xring_clk *clk = host->clk;

	if (host->is_fpga)
		return ret;

	if (IS_ERR_OR_NULL(clk->clk_ufs_mphy_cfg) || IS_ERR_OR_NULL(clk->pclk_ufs_apb) ||
		IS_ERR_OR_NULL(clk->clk_ufs_core) || IS_ERR_OR_NULL(clk->pclk_ufs_perf_stat) ||
		IS_ERR_OR_NULL(clk->clk_hss1_noc_ufs) || IS_ERR_OR_NULL(clk->pclk_ufsctrl_tpc))
		goto err_handle;

	ret = peribus_set_rate(VOTE_MNG2_PERIBUS_CH3, PERI_DVFS_VOLT_3);
	if (ret) {
		dev_err(hba->dev, "%s: failed to vote peri DVFS during init, ret= %d!\n",
				__func__, ret);
		return ret;
	}

	/* config div_ufs_clk_core: 2 */
	ret = clk_set_rate(clk->clk_ufs_core, 417792000);
	if (ret) {
		dev_err(hba->dev, "[UFS] config div_ufs_clk_core fail:%d\n", ret);
		return ret;
	}

	/* config div_clk_ufs_mphy_cfg: 8 */
	ret = clk_set_rate(clk->clk_ufs_mphy_cfg, 104448000);
	if (ret) {
		dev_err(hba->dev, "[UFS] config div_ufs_clk_core fail:%d\n", ret);
		return ret;
	}

	/* div_clk_hss1_noc_cfg :4 */
	ret = clk_set_rate(clk->clk_hss1_noc_cfg, 208896000);
	if (ret) {
		dev_err(hba->dev, "[UFS] config clk_hss1_noc_cfg fail:%d\n", ret);
		return ret;
	}

	return ret;

err_handle:
	if (host->is_emu) {
		/* emu platform program div clk */
		ret = ufs_xring_program_div_clk_byreg(hba);
	}

	return ret;
}

static void ufs_xring_esi_disable_irq(struct ufs_hba *hba)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	unsigned int irq;

	if (!host->esi_supported || !host->is_esi_intr_enabled)
		return;

	for (int i = 0; i < ESI_NR_IRQS; i++) {
		irq = msi_get_virq(hba->dev, i);
		if (irq)
			disable_irq(irq);
	}

	host->is_esi_intr_enabled = false;
}

static void ufs_xring_esi_enable_irq(struct ufs_hba *hba)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	unsigned int irq;

	if (!host->esi_supported || host->is_esi_intr_enabled)
		return;

	for (int i = 0; i < ESI_NR_IRQS; i++) {
		irq = msi_get_virq(hba->dev, i);
		if (irq)
			enable_irq(irq);
	}

	host->is_esi_intr_enabled = true;
}

int ufs_subsys_power_off(struct ufs_hba *hba)
{
	int ret;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	ufs_xring_esi_disable_irq(hba);

	if(host->smmu_enabled) {
		ret = smmu_power_off(hba);
		if (ret) {
			dev_err(hba->dev, "Failed to power off smmu, %d\n", ret);
			return ret;
		}
        }


	/* UFS bus deconnect */
	ret = regmap_write(host->lpis_actrl_regmap, LPIS_ACTRL_HSS1_NOC_PDOM_REQ, 0x00020002);
	if (ret) {
		dev_err(hba->dev, "write UFS bus deconnect reg fail\n");
		return ret;
	}

	ret = xr_ufs_syscon_wait_for_reg_timeout(host->lpis_actrl_regmap, LPIS_ACTRL_HSS1_NOC_PDOM_IDLE,
			GENMASK(3, 2),
			GENMASK(3, 2),
			1, 100);
	if (ret) {
		dev_err(hba->dev, "Failed to entering idle status\n");
		return ret;
	}

	ufs_xring_close_hss1_clk(hba);

	usleep_range(1, 5);

	/* ufs iso assert */
	ret = regmap_write(host->sys_ctrl_regmap, SYS_CTRL_ISOLATION_GROUP_USEC, 0x00010001);
	if (ret) {
		dev_err(hba->dev, "write SYS_CTRL_ISOLATION_GROUP_USEC reg fail\n");
		return ret;
	}

	/* UFS mem enter sd power off */
	ret = regmap_write(host->sys_ctrl_regmap, SYS_CTRL_MEM_LPCTRL_GROUP_USEC, 0x00230023);
	if (ret) {
		dev_err(hba->dev, "write UFS mem enter sd power off reg fail\n");
		return ret;
	}

	ret = xr_ufs_syscon_wait_for_reg_timeout(host->sys_ctrl_regmap, SYS_CTRL_MEM_LPSTATUS_USEC,
		F3_UFS_MEM_SD_READY_MASK,
		F3_UFS_MEM_SD_READY_MASK,
		1, 100);
	if (ret) {
		dev_err(hba->dev, "ufs wait for mem enter sd fail\n");
		return ret;
	}

	return 0;
}

int ufs_subsys_power_on(struct ufs_hba *hba)
{
	int ret;
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	/* UFS mem exit sd */
	ret = regmap_write(host->sys_ctrl_regmap, SYS_CTRL_MEM_LPCTRL_GROUP_USEC, 0x00230000);
	if (ret) {
		dev_err(hba->dev, "write SYS_CTRL_MEM_LPCTRL_GROUP_USEC reg fail\n");
		return ret;
	}

	ret = xr_ufs_syscon_wait_for_reg_timeout(host->sys_ctrl_regmap, SYS_CTRL_MEM_LPSTATUS_USEC,
		F3_UFS_MEM_SD_READY_MASK,
		0x0, 1, 100);
	if (ret) {
		dev_err(hba->dev, "ufs wait for mem exit sd fail\n");
		return ret;
	}

	ret = ufs_xring_open_hss1_clk(hba);
	if (ret) {
		dev_err(hba->dev, "ufs open hss1_clk fail:%d\n", ret);
		return ret;
	}

	usleep_range(1, 5);

	ufs_xring_close_hss1_clk(hba);

	usleep_range(1, 5);

	/* ufs iso disable : mem repair */
	ret = regmap_write(host->sys_ctrl_regmap, SYS_CTRL_ISOLATION_GROUP_USEC, 0x00010000);
	if (ret) {
		dev_err(hba->dev, "write SYS_CTRL_ISOLATION_GROUP_USEC reg fail\n");
		return ret;
	}

	ret = xr_ufs_syscon_wait_for_reg_timeout(host->lpis_actrl_regmap, 0x00001F1C,
			BIT(2), BIT(2), 1, UFS_WAIT_FOR_REG_TIMEOUT);
	if (ret) {
		dev_err(hba->dev, "ufs mem repair fail\n");
		return ret;
	}

	ret = ufs_xring_open_hss1_clk(hba);
	if (ret) {
		dev_err(hba->dev, "ufs open hss1_clk fail:%d\n", ret);
		return ret;
	}

	/* UFS bus reconnect */
	ret = regmap_write(host->lpis_actrl_regmap, LPIS_ACTRL_HSS1_NOC_PDOM_REQ, 0x00020000);
	if (ret) {
		dev_err(hba->dev, "write LPIS_ACTRL_HSS1_BUS_PDOM_REQ reg fail\n");
		return ret;
	}

	ret = xr_ufs_syscon_wait_for_reg_timeout(host->lpis_actrl_regmap, LPIS_ACTRL_HSS1_NOC_PDOM_IDLE,
			LPIS_ACTRL_HSS1_NOC_PDOM_IDLE_HSS1_NOC_PDOM_UFS_IDLEACK_MASK, 0x0, 1, 100);
	if (ret) {
		dev_err(hba->dev, "UFS bus reconnect failed.\n");
		return ret;
	}

	if(host->smmu_enabled) {
		ret = smmu_power_on(hba);
		if (ret) {
			dev_err(hba->dev, "Failed to power on smmu, %d\n", ret);
			return ret;
		}
	}

	ufs_xring_esi_enable_irq(hba);

	return 0;
}

int xring_ufs_platform_parse_clk(struct ufs_hba *hba)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	struct device *dev = hba->dev;
	struct ufs_xring_clk *clk = host->clk;
	int ret = 0;

	clk->clk_ufs_core = devm_clk_get(dev, "clk_ufs_core");
	if (IS_ERR(clk->clk_ufs_core)) {
		dev_err(dev, "[UFS] failed to parse clk clk_ufs_core\n");
		ret = PTR_ERR(clk->clk_ufs_core);
		goto err_handle;
	}

	clk->clk_ufs_mphy_cfg = devm_clk_get(dev, "clk_ufs_mphy_cfg");
	if (IS_ERR(clk->clk_ufs_mphy_cfg)) {
		dev_err(dev, "[UFS] failed to parse clk clk_ufs_mphy_cfg\n");
		ret = PTR_ERR(clk->clk_ufs_mphy_cfg);
		goto err_handle;
	}

	clk->pclk_ufs_apb = devm_clk_get(dev, "pclk_ufs_apb");
	if (IS_ERR(clk->pclk_ufs_apb)) {
		dev_err(dev, "[UFS] failed to parse clk pclk_ufs_apb\n");
		ret = PTR_ERR(clk->pclk_ufs_apb);
		goto err_handle;
	}

	clk->pclk_ufs_perf_stat = devm_clk_get(dev, "pclk_ufs_perf_stat");
	if (IS_ERR(clk->pclk_ufs_perf_stat)) {
		dev_err(dev, "[UFS] failed to parse clk pclk_ufs_perf_stat\n");
		ret = PTR_ERR(clk->pclk_ufs_perf_stat);
		goto err_handle;
	}

	clk->clk_hss1_noc_ufs = devm_clk_get(dev, "clk_hss1_noc_ufs");
	if (IS_ERR(clk->clk_hss1_noc_ufs)) {
		dev_err(dev, "[UFS] failed to parse clk clk_hss1_noc_ufs\n");
		ret = PTR_ERR(clk->clk_hss1_noc_ufs);
		goto err_handle;
	}

	clk->pclk_ufsctrl_tpc = devm_clk_get(dev, "pclk_ufsctrl_tpc");
	if (IS_ERR(clk->pclk_ufsctrl_tpc)) {
		dev_err(dev, "[UFS] failed to parse clk pclk_ufsctrl_tpc\n");
		ret = PTR_ERR(clk->pclk_ufsctrl_tpc);
		goto err_handle;
	}

	clk->clk_hss1_noc_cfg = devm_clk_get(dev, "clk_hss1_noc_cfg");
	if (IS_ERR(clk->clk_hss1_noc_cfg)) {
		dev_err(dev, "[UFS] failed to parse clk clk_hss1_noc_cfg\n");
		ret = PTR_ERR(clk->clk_hss1_noc_cfg);
		goto err_handle;
	}

	return ret;

err_handle:
	/* fpga/emu platform maybe not support clk framework */
	if (host->is_fpga || host->is_emu) {
		ret = 0;
		dev_info(dev, "[UFS] platform not support clk framework\n");
	}

	return ret;
}

void ufs_xring_enable_esi(struct ufs_hba *hba)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	unsigned int ufs_esi_reg[ESI_NR_IRQS/32];
	unsigned int ufs_esi_mask[ESI_NR_IRQS/32 + 1];
	int i;

	xr_ufs_writel(host->ufs_sctrl_mmio, 0xDDC50040, UFS_ESI_GITS_ADDR);

	ufs_esi_reg[0] = UFS_SYS_CTRL_UFS_ESI_MASK_0;
	ufs_esi_reg[1] = UFS_SYS_CTRL_UFS_ESI_MASK_1;
	ufs_esi_reg[2] = UFS_SYS_CTRL_UFS_ESI_MASK_2;
	ufs_esi_reg[3] = UFS_SYS_CTRL_UFS_ESI_MASK_3;
	ufs_esi_reg[4] = UFS_SYS_CTRL_UFS_ESI_MASK_4;
	ufs_esi_reg[5] = UFS_SYS_CTRL_UFS_ESI_MASK_5;
	ufs_esi_mask[0] = 0xffffffff;
	ufs_esi_mask[1] = 0xffffffff;
	ufs_esi_mask[2] = 0xffffffff;
	ufs_esi_mask[3] = 0xffffffff;
	ufs_esi_mask[4] = 0xffffffff;
	ufs_esi_mask[5] = 0xffffffff;

	xr_ufs_rmwl(host->ufs_sctrl_mmio, UFS_ESI_DEVICE_ID_MASK, (0xff << 16),
				UFS_ESI_DEVICE_ID_OFFSET);
	xr_ufs_rmwl(host->ufs_sctrl_mmio, GENMASK(1, 0), 0x3, UFS_SYS_CTRL_UFS_ERR_INT_MASK);

	for (i = 0; i < ESI_NR_IRQS; i++) {
		if (i % ESI_IRQ_TYPE == CQ_TEPS_OFFSET)
			__clear_bit(i % 32, (unsigned long *)(&(ufs_esi_mask[i / 32])));
	}
	for (i = 0; i < (ESI_NR_IRQS / 32); i++)
		xr_ufs_writel(host->ufs_sctrl_mmio, ufs_esi_mask[i], ufs_esi_reg[i]);

	ufshcd_writel(hba, ufshcd_readl(hba, REG_UFS_MEM_CFG) | 0x2,
		      REG_UFS_MEM_CFG);
}

static void ufshcd_cdr_workaround_apply(struct ufs_hba *hba)
{
	/* Apply CDR Workaround on Lane 0 (Write on 0x10FB Value 0x2D56) */
	ufshcd_write_mphy_register(hba, 0x10FB, 0x2D56);

	/* Apply CDR Workaround on Lane 1 (Write on 0x12FB Value 0x2D56) */
	ufshcd_write_mphy_register(hba, 0x12FB, 0x2D56);

	/* Apply BG Workaround (Write on 0x0C6 Value 0x000C) */
	ufshcd_write_mphy_register(hba, 0x00C6, 0x000C);
}

static void ufshcd_cdr_workaround_remove(struct ufs_hba *hba)
{
	/* Remove BG Workaround (Write on 0x0C6 Value 0x0000) */
	ufshcd_write_mphy_register(hba, 0x00C6, 0x0000);

	/* Remove CDR Workaround on Lane 0 (Write on 0x10FB Value 0x1546) */
	ufshcd_write_mphy_register(hba, 0x10FB, 0x1546);

	/* Remove CDR Workaround on Lane 1 (Write on 0x12FB Value Ox1546) */
	ufshcd_write_mphy_register(hba, 0x12FB, 0x1546);
}

void ufs_pwr_change_ops_pre(struct ufs_hba *hba)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	if (host->resv_mm->hs_lss == HS_LSS_MODE)
		ufshcd_cdr_workaround_apply(hba);
}

void ufs_pwr_change_ops_post(struct ufs_hba *hba)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	if (host->resv_mm->hs_lss == HS_LSS_MODE)
		ufshcd_cdr_workaround_remove(hba);
}

/*
 * Watch the DL error events for the back-to-back ERR sequence
 * (0x80008000, 0x80000001, 0x80008000, 0x80000001) with no more than
 * UFS_XRING_DL_ERR_MAX_GAP_MS between consecutive errors. When the full sequence
 * is seen in time, request a full reset via the error handler.
 *
 * Called from ufshcd_update_uic_error() under host_lock, so hba->uic_error and
 * hba->force_reset can be updated directly and are consumed by the error
 * handler queued right after this callback returns.
 */
static void ufs_xring_dl_err_seq_check(struct ufs_hba *hba, u32 val)
{
	struct ufs_xring_host *host = ufshcd_get_variant(hba);
	unsigned long now = jiffies;

	/*
	 * If the gap since the previous matched error is too large, drop any
	 * partial progress before evaluating the current value.
	 */
	if (host->dl_err_seq_idx &&
	    time_after(now, host->dl_err_last_jiffies +
			    msecs_to_jiffies(UFS_XRING_DL_ERR_MAX_GAP_MS)))
		host->dl_err_seq_idx = 0;

	/*
	 * If this isn't the next expected value, the only way to stay in a
	 * sequence is for it to start a fresh one (i.e. equal seq[0]).
	 */
	if (val != ufs_xring_dl_err_seq[host->dl_err_seq_idx]) {
		host->dl_err_seq_idx = 0;
		if (val != ufs_xring_dl_err_seq[0])
			return;
	}

	host->dl_err_last_jiffies = now;
	if (++host->dl_err_seq_idx == ARRAY_SIZE(ufs_xring_dl_err_seq)) {
		host->dl_err_seq_idx = 0;
		host->dl_err_reset = true;
		hba->uic_error = UFS_XRING_UIC_PA_GENERIC_ERROR;
		hba->force_reset = true;
	}
}

void ufs_xring_event_notify(struct ufs_hba *hba,
				 enum ufs_event_type evt, void *data)
{
	if (evt != UFS_EVT_DL_ERR || !data)
		return;

	ufs_xring_dl_err_seq_check(hba, *(u32 *)data);
}
