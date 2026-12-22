/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2026 XiaoMi, Inc.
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

#ifndef _VEU_CONFIG_COMMON_H_
#define _VEU_CONFIG_COMMON_H_

#include "ops/veu_ops_common.h"

/**
 * struct veu_platform_config - VEU platform configuration
 * @reg_offset: Register offset configuration
 * @ops: Operation function configuration
 */
struct veu_platform_config {
	const struct veu_reg_offset *reg_offset;
	const struct veu_ops *ops;
	int (*setup_config)(struct veu_data *priv);
};

/* Compile-time platform selection macro */
extern const struct veu_platform_config veu_config_o3;
#define VEU_PLATFORM_CONFIG (&veu_config_o3)

#endif /* _VEU_CONFIG_COMMON_H_ */
