/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * xr coul sysfs driver for Xring coulomb meter
 *
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#ifndef _XR_COUL_SYSFS_H_
#define _XR_COUL_SYSFS_H_

int coul_sysfs_init(struct device *dev, int coul_id, const char *group_name);

void coul_sysfs_exit(struct device *dev, int coul_id);

#endif
