/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef XRISP_PM_API_H
#define XRISP_PM_API_H
#include <linux/kernel.h>

#define PM_RGLTR_NUM_MAX (5)

enum isp_rgltr_type {
	ISP_REGULATOR_START = 0,
	ISP_FE_HDR = ISP_REGULATOR_START,
	ISP_FE_HRES0,
	ISP_FE_HRES1,
	ISP_PE,
	ISP_CVE,
	ISP_REGULATOR_END,
};

int xrisp_store_pipergltr_set(u8 rgltr_set[], int rgltr_num);
int xrisp_boot_pipe_rgltr_enable(void);

int xrisp_pipe_rgltr_enable(u8 rgltr_on_set[], int rgltr_num);
int xrisp_pipe_rgltr_disable(u8 rgltr_off_set[], int rgltr_num);
void xrisp_pipe_rgltr_release(void);

int xrisp_csi_rgltr_enable(void);
int xrisp_csi_rgltr_disable(void);

int xrisp_get_rgltr_open_cnt(int type);

#endif /* __XRISP_PM_HW_API_H__ */
