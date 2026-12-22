/* SPDX-License-Identifier: GPL-2.0 */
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

#ifndef _DP_POWER_H_
#define _DP_POWER_H_

#include <linux/regulator/consumer.h>
#include "dp_hw_hss1.h"
#include "dp_hw_sctrl.h"
#include "dp_hw_ctrl.h"

struct dp_power;
struct dp_display;

enum dp_power_state {
	DP_POWER_STATE_OFF,
	DP_POWER_STATE_ON,
};

enum hdcp_smc_id {
	SMC_ID_NONE,
	SMC_ID_POWER_ON,
	SMC_ID_POWER_OFF,
	SMC_ID_MAX,
};

struct dp_power_funcs {
	/**
	 * on - dptx power on
	 * @power: handle of dp power
	 */
	int (*on)(struct dp_power *power);

	/**
	 * off - dptx power off
	 * @power: handle of dp power
	 */
	void (*off)(struct dp_power *power);

	/**
	 * hardware_prepare - prepare hardware
	 * @power: handle of dp power
	 *
	 * close aux, phy pll, set lane powermode to p3, close irq
	 */
	int (*hardware_prepare)(struct dp_power *power);

	/**
	 * hardware_release - release hardware
	 * @power: handle of dp power
	 *
	 * enable aux, phy pll, set lane powermode to p0, enable irq
	 */
	void (*hardware_release)(struct dp_power *power);
};

/**
 * dp_power - dp power structure, used to control dptx power
 * @state: state to record dptx power
 * @hw_hss1: the handle of hss1 hardware operation
 * @hw_sctrl: the handle of sctrl hardware operation
 * @hw_ctrl: the handle of dptx controller hardware operation
 * @display: pointer to record display
 * @funcs: the dp power supported functions
 */
struct dp_power {
	enum dp_power_state state;

	struct dp_hw_hss1 *hw_hss1;
	struct dp_hw_sctrl *hw_sctrl;
	struct dp_hw_ctrl *hw_ctrl;

	struct dp_display *display;

	struct regulator *media1;

	struct dp_power_funcs *funcs;
};

int dp_power_init(struct dp_display *display);
void dp_power_deinit(struct dp_power *power);

#endif
