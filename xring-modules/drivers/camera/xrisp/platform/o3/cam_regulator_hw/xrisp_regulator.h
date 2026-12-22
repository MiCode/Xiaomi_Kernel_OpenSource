/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef XRISP_REGULATOR_H
#define XRISP_REGULATOR_H

#include <linux/debugfs.h>
#include <linux/regulator/driver.h>
#include <linux/regulator/machine.h>
#include "linux/dcache.h"
#include "xrisp_reg_ops_api.h"

enum xrisp_reg_map_type {
	REG_LMS_CRG,
	REG_LPIS_ACTRL,
	REG_PERI_PCTRL,
	REG_PERI_CRG,
	REG_CSI_SUBSYS_SCTRL,
	REG_MINIISP_TOP_LPCTRL,
	REG_CSI_MAP_MAX,
};

extern struct reg_addr_map regulator_reg_map[REG_CSI_MAP_MAX];

struct xrisp_regulator_match_data {
	void (*power_on)(void);
	void (*power_off)(void);
};

struct xrisp_regulator_desc {
	struct device *dev;
	struct regulator_dev *regu_dev;
	atomic_t power_cnt;
	struct regulator_desc desc;
	const struct xrisp_regulator_match_data *match_data;
	struct dentry *dir;
	struct dentry *power;
	struct regulator *regu;
};

void csi_power_on(void);
void csi_power_off(void);
void miniisp_power_on(void);
void miniisp_power_off(void);

#endif
