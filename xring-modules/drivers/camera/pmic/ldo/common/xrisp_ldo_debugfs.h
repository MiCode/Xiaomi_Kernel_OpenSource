/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 *  <liangpan@xiaomi.com>
 */
#ifndef XRISP_LDO_DEBUGFS_H
#define XRISP_LDO_DEBUGFS_H
#include "xrisp_ldo_com.h"

int ldo_debugfs_init(struct chip_data *chip);
void ldo_debugfs_exit(struct chip_data *chip);

#endif /* XRISP_LDO_DEBUGFS_H */
