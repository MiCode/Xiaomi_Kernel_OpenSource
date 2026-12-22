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

#ifndef _DPU_DTS_DESC_H_
#define _DPU_DTS_DESC_H_

#include <linux/of.h>

#include "dsi_common.h"

extern const struct of_device_id dpu_kms_dt_match[];
extern const struct of_device_id cmdlist_dt_match[];
extern const struct of_device_id dp_of_match[];
extern const struct of_device_id dpu_wb_of_match[];
extern const struct of_device_id dsi_ctrl_dt_match[];
extern const struct of_device_id dsi_display_dt_match[];
extern const struct of_device_id dsi_phy_dt_match[];
extern const struct of_device_id xupe_wb_dev_of_match[];
extern const struct of_device_id veu_wb_dev_of_match[];

const char *dis_display_type_to_str(enum dsi_display_type type);

#endif
