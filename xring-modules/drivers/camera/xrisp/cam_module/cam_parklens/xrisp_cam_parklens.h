/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#ifndef XRISP_CAM_PARKLENS_H
#define XRISP_CAM_PARKLENS_H

#include <dt-bindings/xring/platform-specific/xrisp_ipcc_top.h>

// #define I2C_WRITE_CONFIG_DISABLE (0x01)

enum parklens_state {
	PARKLENS_IDLE = 0,
	PARKLENS_RUNNING,
};

enum parklens_exit_reason {
	PARKLENS_EXIT_NONE = 0,
	PARKLENS_EXIT_DELAY_POWER_DOWN,
	PARKLENS_EXIT_SKIP_POWER_UP,
	PARKLENS_EXIT_ERROR,
};

enum parklens_set_result {
	PARKLENS_RESULT_FAIL = 0x10,
	PARKLENS_RESULT_SKIP_POWER_UP,
	PARKLENS_RESULT_DELAY_POWER_DOWN,
};

struct cam_sensor_pd_params {
	struct cam_hw_info *hw_info;
	struct cam_power_ctrl_gpio *gpio_seq;
	struct cam_power_setting *power_settings;
	uint32_t power_setting_count;
};

struct cam_parklens_slave_info {
	uint16_t addr;
	uint8_t reg_bits;
	uint8_t val_bits;
	bool running;
};

struct cam_parklens_ctrl {
	uint8_t cam_id;
	uint8_t num_slaves;
	struct cam_parklens_slave_info slaves[CAM_PARKLENS_SLAVE_DEV_MAX];
	struct i2c_adapter *adap;

	atomic_t state;
	atomic_t exit_reason;
	atomic_t active_slave_num;

	bool force_cleanup;
	struct completion done_comp;
	struct cam_sensor_pd_params saved_pd;
	struct wait_queue_head wq;
	struct mutex mtx;
	bool probe_done;

	uint32_t seq_id;
};

int xrisp_parklens_start_ioc(struct xrisp_control_arg *cmd);

int xrisp_sensor_powerup_parklens_set(uint32_t sensor_id);
int xrisp_sensor_powerdown_parklens_set(
	uint32_t sensor_id, struct cam_pm_dev *cam_pm,
	struct cam_power_setting *power_settings, uint32_t power_setting_count);

void xrisp_parklens_resources_cleanup(uint32_t sensor_id);

int xrisp_parklens_init(void);
void xrisp_parklens_exit(void);

#endif
