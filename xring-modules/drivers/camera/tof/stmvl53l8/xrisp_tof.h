/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef _XRISP_CAM_TOF_H_
#define _XRISP_CAM_TOF_H_
#include <linux/types.h>
#include <linux/delay.h>
#include <linux/spi/spi.h>
#include <linux/i2c.h>
#include <linux/mutex.h>
#include <linux/miscdevice.h>
#include <linux/regulator/consumer.h>
#include <linux/pinctrl/consumer.h>
#include <dt-bindings/xring/platform-specific/xrisp.h>

#define XRISP_TOF_SPI_MODE
#define XRISP_TOF_RW_BUFFER_SIZE 2184
#define XRISP_TOF_XTALK_GRID_BUFF_SIZE 772
#define XRISP_TOF_XTALK_SHAPE_BUFF_SIZE 324

union mcu_register_status_0 {
	uint8_t bytes;
	struct {
		uint8_t mcu_boot_complete : 1;
		uint8_t mcu_analog_checks_ok : 1;
		uint8_t mcu_threshold_triggered : 1;
		uint8_t mcu_error_flag: 1;
		uint8_t mcu_ui_range_data_present : 1;
		uint8_t mcu_ui_new_range_data_avail : 1;
		uint8_t mcu_ui_update_blocked : 1;
		uint8_t mcu_hw_trap_flag : 1;
	};
};

union mcu_register_status_1 {
	uint8_t bytes;
	struct {
		uint8_t mcu_avdd_reg_ok : 1;
		uint8_t mcu_pll_lock_ok : 1;
		uint8_t mcu_ls_watchdog_pass : 1;
		uint8_t mcu_warning_flag : 1;
		uint8_t mcu_cp_collapse_flag : 1;
		uint8_t mcu_spare0 : 1;
		uint8_t mcu_initial_ram_boot_complete : 1;
		uint8_t mcu_spare1 : 1;
	};
};

union dci_union_cmd_info {
	uint32_t bytes;
	struct {
		uint32_t data_size : 16;
		uint32_t cmd_status : 8;
		uint32_t trans_id : 8;
	};
};

enum xrisp_tof_work_mode {
	MODE_INVALID = 0x00,
	MODE_SWITCH_CONFIG,
	MODE_START_RANGE,
	MODE_STOP_RANGE,
	MODE_SET_RANGE_RATE,
	MODE_SET_INT_TIME,
	MODE_SET_ASZ_TUNING,
	MODE_XTALK_CALIB_GEN1_600  = 0x00020,
	MODE_XTALK_CALIB_GEN1_1000 = 0x00030,
	MODE_XTALK_CALIB_GEN2_300  = 0x00040,
	MODE_CHECK_XTALK_GEN2      = 0x00070,
	MODE_8x8_15_1T = 0x10001,
	MODE_8x8_15_2T = 0x20001,
	MODE_8x8_07_1T = 0x10002,
	MODE_8x8_07_2T = 0x20002,
	MODE_4x4_30_1T = 0x10003,
	MODE_4x4_30_2T = 0x20003,
	MODE_4x4_15_1T = 0x10004,
	MODE_4x4_15_2T = 0x20004,
	MODE_4x4_07_1T = 0x10005,
	MODE_4x4_07_2T = 0x20005,
};

enum xrisp_tof_power_mode {
	XRISP_TOF_POWER_MODE_OFF = 0,
	XRISP_TOF_POWER_MODE_ULP = 1,
	XRISP_TOF_POWER_MODE_LP = 2,
	XRISP_TOF_POWER_MODE_HP = 3,
	XRISP_TOF_POWER_MODE_RANGING = 4
};

struct tof_version {
	struct {
		uint16_t major;
		uint16_t minor;
		uint16_t build;
		uint16_t revision;
	} driver;
	struct {
		uint16_t major;
		uint16_t minor;
		uint16_t build;
		uint16_t revision;
	} firmware;
	struct {
		uint16_t patch_major;
		uint16_t patch_minor;
		uint16_t tcpm_major;
		uint16_t tcpm_minor;
		uint16_t major;
		uint16_t minor;
		uint16_t build;
		uint16_t revision;
	} patch;
};

struct xrisp_tof_firmware {
	const char *fw_name;
	bool fw_loaded;
	bool device_booted;
	uint8_t device_id;
	uint8_t revision_id;
	union mcu_register_status_0 mcu_reg0;
	union mcu_register_status_1 mcu_reg1;
};

struct xrisp_tof_range_data {
	struct {
		uint32_t time_stamp;
		uint8_t device_status;
		uint8_t trans_id;
		uint8_t buffer_id;
		uint8_t stream_count;
		uint8_t silicon_tempature;
		uint8_t buf_pad0;
		uint8_t buf_pad1;
		uint8_t buf_pad2;
	} meta;

	struct {
		uint16_t dmax_mm;
		uint8_t num_zones;
		uint8_t max_targets;
		uint8_t acc_zones;
		uint8_t acc_zone_id;
		uint8_t com_spare0;
		uint8_t com_spare1;
	} common;

	uint16_t distance[136];
	uint32_t ambient_rate[68];
	uint32_t peak_rate[136];
	uint16_t mean_mm[136];
	uint16_t sigma_mm[136];
	uint8_t reflectance[136];
	uint8_t min_delta[136];
	uint8_t max_delta[136];
	uint64_t time_ns;

	struct {
		uint32_t rate_ratio;
		uint8_t confidence;
		uint8_t plane_detected;
		uint8_t ratio_detected;
		uint8_t glass_detected;
		uint8_t target_behind;
		uint8_t mirror_detected;
		uint8_t op_spare0;
		uint8_t op_spare1;
	} glass_detect;
};

struct xrisp_tof_calib_data {
	uint32_t xtalk_grid[64];
	uint16_t xtalk_shape[144];
	uint8_t  grid_buff[XRISP_TOF_XTALK_GRID_BUFF_SIZE];
	uint8_t  shape_buff[XRISP_TOF_XTALK_SHAPE_BUFF_SIZE];
	uint8_t  is_valid;
};

struct xrisp_tof_data {
#ifdef XRISP_TOF_SPI_MODE
	struct spi_device *device;
#else
	struct i2c_client *device;
#endif
	struct miscdevice miscdev;
	struct xrisp_tof_firmware firmware;
	struct mutex tof_mutex;
	struct regulator *regulator_1V2;
	struct regulator *regulator_1V8;
	struct regulator *regulator_3V3;
	struct tof_version version;
	struct xrisp_tof_range_data range_data;
	struct xrisp_tof_calib_data calib_data;
	enum xrisp_tof_power_mode power_mode;
	uint32_t power_refs;
	uint32_t transfer_speed_hz;
	uint32_t rw_buff_count;
	uint8_t *rw_buff;
	int inter_gpio;
	int inter_irq;
	uint32_t trans_id;
	uint8_t device_status;
	uint8_t stream_count;
	union dci_union_cmd_info cmd_info;
	bool map_version_match;
	bool ranging;

	struct {
		uint16_t start_addr;
		uint16_t offset_bytes;
		uint16_t size_bytes;
	} range_data_addr;
};

int tof_write_byte(struct xrisp_tof_data *tof_data, uint16_t reg_addr,
		uint8_t reg_val);
int tof_read_byte(struct xrisp_tof_data *tof_data, uint16_t reg_addr,
		uint8_t *reg_val);
int tof_write_block(struct xrisp_tof_data *tof_data, uint16_t reg_addr,
		uint8_t *data, uint32_t count);
int tof_read_block(struct xrisp_tof_data *tof_data, uint16_t reg_addr,
		uint8_t *data, uint32_t count);

int tof_get_tick_count(uint32_t *time_ms);
int tof_check_for_timeout(uint32_t start_ms, uint32_t end_ms, uint32_t timeout);

int tof_read_chip_info(struct xrisp_tof_data *tof_data);
int tof_set_power_mode(struct xrisp_tof_data *tof_data,
	enum xrisp_tof_power_mode mode);
int check_rom_firmware_boot(struct xrisp_tof_data *tof_data);
int tof_load_firmware(struct xrisp_tof_data *tof_data);
int xrisp_tof_chip_initialize(struct xrisp_tof_data *tof_data);
int xrisp_tof_chip_term(struct xrisp_tof_data *tof_data);
int xrisp_tof_mode_switch(uint32_t mode, int64_t value);
int xrisp_tof_get_range_data(struct xrisp_tof_data *tof_data);

#endif
