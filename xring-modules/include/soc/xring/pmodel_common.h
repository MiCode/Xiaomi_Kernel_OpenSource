/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */

#ifndef __PMODEL_COMMON_H__
#define __PMODEL_COMMON_H__

#include <dt-bindings/xring/common/pmodel/rpc.h>

int pmodel_get_dpm_sw_pth_cfg(struct dpm_sw_pth_cfg *pth_cfg);
int pmodel_get_dpm_sw_glv_cfg(struct dpm_sw_glv_cfg *glv_cfg);
int pmodel_get_dpm_soc_pcd_cfg(int high_low_type, int gear_mask, struct dpm_sw_totpwr_th *totpwr_th);
int pmodel_set_dpm_sw_pth_cfg(int sw_mask, unsigned int val);
int pmodel_set_dpm_sw_glv_cfg(int sw_mask, unsigned int val);
int pmodel_set_dpm_sw_plmt(int sw_mask, unsigned int val);
int pmodel_set_dpm_sw_plmt_rsend(void);
int pmodel_set_dpm_soc_pcd_cfg(int high_low_type, int gear_mask, unsigned int val);

#endif
