// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#include <linux/slab.h>
#include "dp_power.h"
#include "dp_display.h"
#include "dpu_idle_helper.h"
#include "dpu_hw_common.h"

static int __maybe_unused __dptx_power_on(void)
{
	struct arm_smccc_res res = {0};

	arm_smccc_smc(FID_BL31_DPU_DP_POWER_ENABLE,
			SMC_ID_POWER_ON, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0) {
		DP_ERROR("failed to power on dptx controller\n");
		return -EBUSY;
	}

	return 0;
}

static int dp_power_on(struct dp_power *power)
{
	struct dp_hw_sctrl *hw_sctrl = power->hw_sctrl;
	int ret;

	if (power->state == DP_POWER_STATE_ON) {
		DP_INFO("dptx hardware module is already powered-on\n");
		return 0;
	}

	dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_DP_PLUG_IN, false);

	ret = regulator_enable(power->media1);
	if (ret)
		return ret;

	ret = __dptx_power_on();
	if (ret) {
		regulator_disable(power->media1);
		return ret;
	}

	hw_sctrl->ops->default_config(hw_sctrl, power->display->max_stream_count);

	/* software status update */
	power->state = DP_POWER_STATE_ON;
	dp_hw_ctrl_reset_last_link_rate();
	DP_INFO("dptx hardware module is powered-on\n");

	return 0;
}

static void __dptx_power_off(void)
{
	struct arm_smccc_res res = {0};

	arm_smccc_smc(FID_BL31_DPU_DP_POWER_ENABLE,
			SMC_ID_POWER_OFF, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0)
		DP_ERROR("failed to power off dptx controller\n");
}

static void dp_power_off(struct dp_power *power)
{
	if (power->state == DP_POWER_STATE_OFF) {
		DP_INFO("dptx hardware module is already powered-off\n");
		return;
	}

	__dptx_power_off();
	regulator_disable(power->media1);

	dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_DP_PLUG_IN, true);

	/* software status update */
	power->state = DP_POWER_STATE_OFF;
	DP_INFO("dptx hardware module is powered-off\n");
}

static int dp_power_hardware_prepare(struct dp_power *power)
{
	struct dp_display *display = power->display;
	struct dp_hw_sctrl *hw_sctrl = display->hw_modules.hw_sctrl;
	struct dp_hw_ctrl *hw_ctrl = display->hw_modules.hw_ctrl;

	dp_hw_ctrl_reset_last_link_rate();
	hw_sctrl->ops->reset_module(hw_sctrl->hw);
	hw_sctrl->ops->pll_request(hw_sctrl->hw, DP_MAXPCLKREQ_PLL_ON_REF_CLK_ON);
	hw_sctrl->ops->aux_enable(hw_sctrl->hw, true);
	hw_sctrl->ops->hpd_trigger(hw_sctrl->hw, 1);
	hw_ctrl->ops->disable_fast_link_training(hw_ctrl->hw);
	hw_ctrl->ops->set_aux_wait_timeout(hw_ctrl->hw, DP_AUX_TIMEOUT_3_2MS);
	dp_hw_msgbus_set_default_vboost();

	/* aux and video irq */
	dptx_irq_enable(display, true);

	/* according synop spec. delay for AUX hardware startup */
	DPU_MDELAY(100);

	return 0;
}

static void dp_power_hardware_release(struct dp_power *power)
{
	struct dp_display *display = power->display;
	struct dp_hw_sctrl *hw_sctrl = display->hw_modules.hw_sctrl;
	struct dp_hw_ctrl *hw_ctrl = display->hw_modules.hw_ctrl;

	dptx_irq_enable(display, false);
	hw_ctrl->ops->set_per_lane_power_mode(hw_ctrl, PHY_POWERDOWN_STATE_POWER_DOWN);
	hw_sctrl->ops->hpd_trigger(hw_sctrl->hw, 0);
	hw_sctrl->ops->aux_enable(hw_sctrl->hw, false);
	hw_sctrl->ops->pll_request(hw_sctrl->hw, DP_MAXPCLKREQ_PLL_OFF_REF_CLK_OFF);
}

static int dp_power_regulator_get(struct dp_power *power)
{
	struct regulator *media1;
	int ret = 0;

	media1 = devm_regulator_get(&power->display->pdev->dev, "media1");
	if (IS_ERR(media1)) {
		ret = PTR_ERR(media1);
		DP_ERROR("failed to get supply media1, ret %d\n", ret);
		return ret;
	}

	power->media1 = media1;
	return 0;
}

static struct dp_power_funcs dp_power_funcs = {
	.on                 = dp_power_on,
	.off                = dp_power_off,
	.hardware_prepare   = dp_power_hardware_prepare,
	.hardware_release   = dp_power_hardware_release,
};

int dp_power_init(struct dp_display *display)
{
	struct dp_power *power_priv;
	int ret = 0;

	power_priv = kzalloc(sizeof(*power_priv), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(power_priv))
		return -ENOMEM;

	power_priv->display    = display;
	power_priv->hw_sctrl   = display->hw_modules.hw_sctrl;
	power_priv->hw_ctrl    = display->hw_modules.hw_ctrl;
	power_priv->hw_hss1    = display->hw_modules.hw_hss1;
	power_priv->funcs      = &dp_power_funcs;

	display->power = power_priv;

	ret = dp_power_regulator_get(display->power);
	if (ret) {
		DP_ERROR("failed to get regulator power node, ret %d\n", ret);
		kfree(display->power);
		display->power = NULL;
		return -EBUSY;
	}

	return 0;
}

void dp_power_deinit(struct dp_power *power)
{
	if (power->state == DP_POWER_STATE_ON)
		dp_power_off(power);

	kfree(power);
}
