/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (c) 2024 Xring.
 */
#ifndef __XR_PMIC_H__
#define __XR_PMIC_H__

#include <linux/regulator/consumer.h>

int xr_pmic_gpio_set_value(int gpio, int value);

int xr_pmic_gpio_get_value(int gpio, uint8_t *value);

int xr_pmic_gpio_direction_output(int gpio, int value);

int xr_bob_fpwm_set_enable(struct regulator *bob_regulator, bool en);


struct xr_pmic_threshold_param {
	int l1_enter_voltage;
	int l1_exit_voltage;
	int l2_enter_voltage;
};

#if IS_ENABLED(CONFIG_XRING_PMIC_MNTN)
int xr_pmic_set_vbd_threshold(struct xr_pmic_threshold_param *threshold);
int xr_pmic_get_vbd_threshold(struct xr_pmic_threshold_param *threshold);
#else
#define xr_pmic_set_vbd_threshold(threshold) ({ 0; })
#define xr_pmic_get_vbd_threshold(threshold) ({ 0; })
#endif

#endif /* __XR_PMIC_H__ */
