/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef XRISP_CDM_H
#define XRISP_CDM_H
#include <linux/spinlock.h>
#include <linux/miscdevice.h>
#include "xrisp_cdm_api.h"
#include "xrisp_rproc_api.h"
#include "xrisp_cam_module_api.h"

struct xrisp_cdm_data {
	struct miscdevice mdev;
	atomic_t open_count;
	spinlock_t lock;
	struct idr ctx_idr;
};

struct xrisp_cdm_ctx {
	int id;
	struct xrisp_cdm_data *driver_data;
	struct xrisp_rproc_ctx_data rproc_data;
	struct xrisp_sensor_module_ctx_data sensor_module_data;
};

int xrisp_common_set_ioctl(void *arg, uint32_t uid);
#endif /* XRISP_CDM_H */
