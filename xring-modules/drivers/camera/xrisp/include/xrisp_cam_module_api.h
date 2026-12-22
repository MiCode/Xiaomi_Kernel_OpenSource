/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#ifndef XRISP_CAM_MODULE_API_H
#define XRISP_CAM_MODULE_API_H

#include <dt-bindings/xring/platform-specific/xrisp.h>

#define CAM_SENSOR_NUM_MAX      (8)
#define SENSOR_ID_MAX           (5)
#define POWER_SET_SIZE_MAX      (320)
#define CAM_SH_POWER_REQUEST    (0x33)

struct sensor_type_info {
	int type;
	atomic_t power_count;
};

struct sensor_id_info {
	int sensor_id;
	struct sensor_type_info type_info[POWER_TYPE_MAX];
};

struct xrisp_sensor_module_ctx_data {
	int ctx_id;
	struct sensor_id_info id_info[SENSOR_ID_MAX];
};

void xrisp_cam_module_ctx_init(int ctx_id, struct xrisp_sensor_module_ctx_data *ctx_data);
void xrisp_cam_module_ctx_deinit(int ctx_id, struct xrisp_sensor_module_ctx_data *ctx_data);
int xrisp_cam_module_ioctl(struct xrisp_control_arg *arg,
	struct xrisp_sensor_module_ctx_data *ctx_data);

int xrisp_sensor_power_up(struct xrisp_sensor_power_ctrl *ctrl);
int xrisp_sensor_power_down(struct xrisp_sensor_power_ctrl *ctrl);
int xrisp_sensor_power_down_force(uint32_t sensor_id, enum cam_power_type type);
int xrisp_sensor_power_set_from_sh(int cam_id, int is_enable);

int xrisp_sensor_init(void);
void xrisp_sensor_exit(void);

#endif /* XRISP_CAM_MODULE_API_H */
