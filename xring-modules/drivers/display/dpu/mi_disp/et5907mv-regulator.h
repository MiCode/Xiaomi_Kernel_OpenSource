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

#ifndef _DET5907MV_REGULATOR_H_
#define _DET5907MV_REGULATOR_H_

#include <linux/types.h>

/* Reset callback function type */
typedef void (*et5907mv_reset_callback_t)(void *data);

/**
 * et5907mv_register_reset_callback - Register a callback for reset completion
 * @callback: The callback function to be called when reset is complete
 * @data: Private data to be passed to the callback function
 *
 * Returns: 0 on success, negative error code on failure
 */
int et5907mv_register_reset_callback(et5907mv_reset_callback_t callback, void *data);

/**
 * et5907mv_unregister_reset_callback - Unregister a reset callback
 * @callback: The callback function to be unregistered
 */
void et5907mv_unregister_reset_callback(et5907mv_reset_callback_t callback);

/**
 * et5907mv_reset - Reset the et5907mv regulator
 *
 * This function performs a hardware reset of the et5907mv regulator
 * and notifies all registered callbacks when the reset is complete.
 *
 * Returns: 0 on success, negative error code on failure
 */
int et5907mv_reset(void);

void et5907mv_reset_before(void);

int et5907mv_regulator_init(void);

#endif/* _DET5907MV_REGULATOR_H_ */
