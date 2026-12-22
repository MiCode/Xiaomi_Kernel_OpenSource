/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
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
#ifndef __XR_DVS_CTRL_H__
#define __XR_DVS_CTRL_H__

#include "clk/xr-dvfs-private.h"

struct dvs_cfg_info *get_dvs_cfg(void);
unsigned int get_pmd_volt_code(unsigned int vote_id, unsigned int level);
void set_pmd_volt_code(unsigned int vote_id, unsigned int level,
	unsigned int code);

#endif /* __XR_DVS_CTRL_H__ */
