/* SPDX-License-Identifier: GPL-2.0-or-later */
/**
 * Copyright (C) 2026 XiaoMi, Inc.
 */

#ifndef __PMODEL_SYSFS_H__
#define __PMODEL_SYSFS_H__

#include <linux/sysfs.h>

struct pmodel_chan_data;
struct pmodel_pcd_dev;
struct pmodel_dpm_dev;
struct pmodel_data;

void __pmodel_sysfs_dpm_per_ch_init(struct pmodel_chan_data *dpm_ch);
void __pmodel_sysfs_dpm_pcd_init(struct pmodel_pcd_dev *pcd);
void __pmodel_sysfs_dpm_pcd_exit(struct pmodel_pcd_dev *pcd);


void __pmodel_sysfs_dpm_pcd_sub_init(struct pmodel_pcd_dev *pcd);
void __pmodel_sysfs_dpm_pcd_sub_exit(struct pmodel_pcd_dev *pcd);

void pmodel_dpm_sysfs_create(struct pmodel_dpm_dev *dpm);
void pmodel_dpm_sysfs_destroy(struct pmodel_dpm_dev *dpm);
void pmodel_ddr_dpm_sysfs_create(struct pmodel_dpm_dev *dpm);
void pmodel_ddr_dpm_sysfs_destroy(struct pmodel_dpm_dev *dpm);

int pmodel_setup_sysfs(struct pmodel_data *data);
int pmodel_destory_sysfs(struct pmodel_data *data);

#endif /* __PMODEL_SYSFS_H__ */
