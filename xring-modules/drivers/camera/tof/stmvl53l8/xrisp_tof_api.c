// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */
#define pr_fmt(fmt)  "[%14s] %s(%d): " fmt, "tof_stmvl53l8_api", __func__, __LINE__
#define dev_fmt(fmt) "[%s] %s(%d): " fmt, "tof_stmvl53l8_api", __func__, __LINE__

#include <linux/firmware.h>
#include <linux/uaccess.h>
#include "xrisp_tof.h"
#include "xrisp_tof_com.h"

#define DEVICE_ID_REG_ADDR    0x0000
#define REVISION_ID_REG_ADDR  0x0001
#define MCU_STATUS_0_REG_ADDR 0x0006
#define MCU_STATUS_1_REG_ADDR 0x0007
#define XSHUT_CTRL_REG_ADDR   0x0009
#define PAGE_SELECT_REG_ADDR  0x7FFF

#define DEVICE_ID 0xF0
#define REVISION_ID 0x0C

#define GO2_PAGE 0x00
#define GO1_PAGE 0x01
#define DEFAULT_PAGE 0x02

#define XHUT_GPIO_LOW 0
#define XHUT_GPIO_HIGH 1
#define REGULATOR_DISABLE 0
#define REGULATOR_ENABLE 1

#define GRID_4X4  4
#define GRID_8X8  8
#define TARGETS_1 1
#define TARGETS_2 2
#define GRID_4X4_1T (GRID_4X4 + TARGETS_1)
#define GRID_4X4_2T (GRID_4X4 + TARGETS_2)
#define GRID_8X8_1T (GRID_8X8 + TARGETS_1)
#define GRID_8X8_2T (GRID_8X8 + TARGETS_2)

#define BOOT_COMPLETION_TIMEOUT_MS 500
#define COMMS_BUFFER_SIZE_BYTES	5132

enum fw_boot_state {
	FW_BOOT_STATE_LOW = 0,
	FW_BOOT_STATE_HIGH = 1,
	FW_BOOT_STATE_ERROR = 2
};

struct fw_header {
	uint32_t ver_major;
	uint32_t ver_minor;
	uint32_t ver_build;
	uint32_t ver_revision;
	uint32_t fw_offset;
	uint32_t fw_size;
};

union mode_config {
	int64_t bytes;
	struct {
		int64_t grid : 5;
		int64_t num_targets : 3;
		int64_t ranging_rate : 24;
		uint64_t integration_time : 32;
	};
};

struct accumulate_zones {
	union {
		int64_t bytes;
		struct {
			int64_t zone_id0 : 9;
			int64_t zone_id1 : 9;
			int64_t zone_id2 : 9;
			int64_t zone_id3 : 9;
			int64_t grid_size : 5;
			int64_t padding : 23;
		};
	} asz_tuning;

	uint8_t asz_0[8];
	uint8_t asz_1[8];
	uint8_t asz_2[8];
	uint8_t asz_3[8];
};

static struct xrisp_tof_data *g_tofdev;
static union mode_config g_config;


static int set_manual_xshut_state(struct xrisp_tof_data *tof_data, uint8_t state)
{
	int ret = 0;
	uint16_t reg_addr = XSHUT_CTRL_REG_ADDR;
	uint8_t reg_val = 0;

	ret = tof_read_byte(tof_data, reg_addr, &reg_val);
	if (ret)
		return ret;

	reg_val &= 0xf8;
	reg_val |= state ? 0x04 : 0x02;
	ret = tof_write_byte(tof_data, reg_addr, reg_val);
	return ret;
}

static int set_regulators(struct xrisp_tof_data *tof_data, uint8_t lp_reg_enable,
		uint8_t hp_reg_enable)
{
	int ret = 0;
	uint16_t reg_addr = 0x000F;
	uint8_t reg_val = 0;
	uint8_t and_mask = 0xFC;
	uint8_t or_mask = 0;

	or_mask |= lp_reg_enable ? 0x00 : 0x02;
	or_mask |= hp_reg_enable ? 0x00 : 0x01;

	ret = tof_read_byte(tof_data, reg_addr, &reg_val);
	if (ret)
		goto exit;
	reg_val &= and_mask;
	reg_val |= or_mask;
	ret = tof_write_byte(tof_data, reg_addr, reg_val);

exit:
	return ret;
}

static int wait_mcu_boot(struct xrisp_tof_data *tof_data, enum fw_boot_state state,
		uint32_t wait_ms, uint32_t timeout_ms)
{
	int ret = 0;
	uint32_t start_ms = 0;
	uint32_t current_ms = 0;

	tof_get_tick_count(&start_ms);
	if (timeout_ms == 0)
		timeout_ms = BOOT_COMPLETION_TIMEOUT_MS;
	if (wait_ms > timeout_ms)
		wait_ms = timeout_ms;
	tof_data->firmware.mcu_reg0.bytes = 0;
	tof_data->firmware.mcu_reg1.bytes = 0;

	do {
		ret = tof_read_byte(tof_data, MCU_STATUS_0_REG_ADDR,
			&tof_data->firmware.mcu_reg0.bytes);
		if (ret)
			goto exit;
		else
			pr_info("Read reg_addr=0x%x, reg_val=0x%x", MCU_STATUS_0_REG_ADDR,
				tof_data->firmware.mcu_reg0.bytes);

		if (tof_data->firmware.mcu_reg0.mcu_hw_trap_flag) {
			ret = tof_read_byte(tof_data, MCU_STATUS_1_REG_ADDR,
				&tof_data->firmware.mcu_reg1.bytes);
			if (ret)
				goto exit;
			else
				pr_info("Read reg_addr=0x%x, reg_val=0x%x",
					MCU_STATUS_1_REG_ADDR, tof_data->firmware.mcu_reg1.bytes);

			if (tof_data->firmware.mcu_reg1.bytes) {
				pr_err("MCU error in hw state.");
				ret = -1;
				goto exit;
			} else {
				pr_err("MCU error in power state.");
				ret = -2;
				goto exit;
			}
		}

		if (state == FW_BOOT_STATE_ERROR) {
			if (tof_data->firmware.mcu_reg0.mcu_error_flag) {
				pr_err("MCU error in wait state.");
				return -3;
			}
		} else {
			if (((state == FW_BOOT_STATE_HIGH) &&
				tof_data->firmware.mcu_reg0.mcu_boot_complete) ||
				((state == FW_BOOT_STATE_LOW) &&
				(!tof_data->firmware.mcu_reg0.mcu_boot_complete)))
				goto exit_error;
		}

		tof_get_tick_count(&current_ms);
		ret = tof_check_for_timeout(start_ms, current_ms, timeout_ms);
		if (ret) {
			pr_err("MCU startup timeout.");
			goto exit;
		}
		mdelay(wait_ms);
	} while (true);

exit_error:
	if (tof_data->firmware.mcu_reg0.mcu_error_flag) {
		(void)tof_read_byte(tof_data, MCU_STATUS_1_REG_ADDR,
			&tof_data->firmware.mcu_reg1.bytes);
		if (tof_data->firmware.mcu_reg1.mcu_spare1) {
			pr_err("MCU NVM is not programmed.");
			ret = -4;
		} else {
			pr_err("MCU error in wait state.");
			ret = -3;
		}
	}
exit:
	return ret;
}

static int set_power_to_hp(struct xrisp_tof_data *tof_data)
{
	int ret = 0;
	enum xrisp_tof_power_mode current_mode = tof_data->power_mode;

	if (current_mode == XRISP_TOF_POWER_MODE_HP) {
		pr_info("The current power ret is already XRISP_TOF_POWER_MODE_HP");
		return ret;
	}

	ret = tof_write_byte(tof_data, PAGE_SELECT_REG_ADDR, GO2_PAGE);
	if (ret)
		goto exit;

	// if (current_mode == XRISP_TOF_POWER_MODE_OFF &&
	//	   tof_data->firmware.device_booted) {
	//     ret = set_manual_xshut_state(tof_data, XHUT_GPIO_HIGH);
	// } else if (current_mode == XRISP_TOF_POWER_MODE_ULP) {
	//     ret = set_manual_xshut_state(tof_data, XHUT_GPIO_HIGH) ||
	//         set_regulators(tof_data, REGULATOR_ENABLE, REGULATOR_ENABLE);
	// } else if (current_mode == XRISP_TOF_POWER_MODE_LP) {
	//     ret = set_manual_xshut_state(tof_data, XHUT_GPIO_HIGH);
	// } else {
	//     ret = -1;
	// }
	ret = set_manual_xshut_state(tof_data, XHUT_GPIO_HIGH);
	if (ret)
		goto restore_page;

	if (current_mode == XRISP_TOF_POWER_MODE_ULP) {
		ret = set_regulators(tof_data, REGULATOR_ENABLE, REGULATOR_ENABLE);
		if (ret)
			goto restore_page;
	}

	ret = wait_mcu_boot(tof_data, FW_BOOT_STATE_HIGH, 5, 0);
	if (ret) {
		pr_err("Set power mode to HP failed.");
		goto restore_page;
	} else {
		tof_data->power_mode = XRISP_TOF_POWER_MODE_HP;
		pr_info("Set power mode to HP successfully.");
	}

	ret = tof_write_byte(tof_data, PAGE_SELECT_REG_ADDR, DEFAULT_PAGE);
	if (ret)
		goto exit;

	if (current_mode == XRISP_TOF_POWER_MODE_ULP) {
		for (int i = 0; i < 5; i++) {
			ret = tof_load_firmware(tof_data);
			if (ret == 0)
				break;
		}
	}

	return ret;

restore_page:
	(void)tof_write_byte(tof_data, PAGE_SELECT_REG_ADDR, DEFAULT_PAGE);
exit:
	return ret;
}

static int set_power_to_lp(struct xrisp_tof_data *tof_data)
{
	int ret = 0;
	enum xrisp_tof_power_mode current_mode = tof_data->power_mode;

	if (current_mode == XRISP_TOF_POWER_MODE_LP) {
		pr_info("The current power mode is already XRISP_TOF_POWER_MODE_LP");
		return ret;
	} else if (current_mode != XRISP_TOF_POWER_MODE_HP) {
		ret = set_power_to_hp(tof_data);
		if (ret)
			goto exit;
	}

	ret = tof_write_byte(tof_data, PAGE_SELECT_REG_ADDR, GO2_PAGE);
	if (ret)
		goto exit;

	ret = set_manual_xshut_state(tof_data, XHUT_GPIO_LOW) ||
		wait_mcu_boot(tof_data, FW_BOOT_STATE_LOW, 5, 0);
	if (ret)
		pr_err("Set power mode to LP failed.");
	else {
		tof_data->power_mode = XRISP_TOF_POWER_MODE_LP;
		pr_info("Set power mode to LP successfully.");
	}

	(void)tof_write_byte(tof_data, PAGE_SELECT_REG_ADDR, DEFAULT_PAGE);
exit:
	return ret;
}

static int set_power_to_ulp(struct xrisp_tof_data *tof_data)
{
	int ret = 0;
	enum xrisp_tof_power_mode current_mode = tof_data->power_mode;

	if (current_mode == XRISP_TOF_POWER_MODE_ULP) {
		pr_info("The current power mode is already XRISP_TOF_POWER_MODE_ULP");
		return ret;
	} else if (current_mode != XRISP_TOF_POWER_MODE_HP) {
		ret = set_power_to_hp(tof_data);
		if (ret)
			goto exit;
	}

	ret = tof_write_byte(tof_data, PAGE_SELECT_REG_ADDR, GO2_PAGE);
	if (ret)
		goto exit;

	ret = set_manual_xshut_state(tof_data, XHUT_GPIO_LOW) ||
		wait_mcu_boot(tof_data, FW_BOOT_STATE_LOW, 5, 0) ||
		set_regulators(tof_data, REGULATOR_DISABLE, REGULATOR_DISABLE);
	if (ret)
		pr_err("Set power mode to ULP failed.");
	else {
		tof_data->power_mode = XRISP_TOF_POWER_MODE_ULP;
		pr_info("Set power mode to ULP successfully.");
	}

	(void)tof_write_byte(tof_data, PAGE_SELECT_REG_ADDR, DEFAULT_PAGE);
exit:
	return ret;
}

static int wait_for_boot_complete_before_fw_load(struct xrisp_tof_data *tof_data)
{
	int ret = 0;
	uint32_t start_ms = 0;
	uint32_t current_ms = 0;
	uint8_t reg_val = 0;

	ret = tof_write_byte(tof_data, PAGE_SELECT_REG_ADDR, GO1_PAGE);
	if (ret)
		goto exit;
	ret = tof_write_byte(tof_data, 0x0006, 0x01);
	if (ret)
		goto exit;

	tof_get_tick_count(&start_ms);
	while ((reg_val & 0x04) == 0) {
		ret = tof_read_byte(tof_data, 0x0021, &reg_val);
		if (ret)
			goto exit;
		tof_get_tick_count(&current_ms);
		ret = tof_check_for_timeout(start_ms, current_ms, BOOT_COMPLETION_TIMEOUT_MS);
		if (ret) {
			pr_err("Wait for MCU timeout, reg_val=0x%x", reg_val);
			goto exit;
		}
	}

	ret = tof_write_byte(tof_data, PAGE_SELECT_REG_ADDR, GO2_PAGE);
	if (ret)
		goto exit;
	ret = tof_write_byte(tof_data, 0x000C, 0x01);
	if (ret)
		goto exit;

	ret = tof_write_byte(tof_data, PAGE_SELECT_REG_ADDR, GO2_PAGE);
	if (ret)
		goto exit;

	ret = tof_write_byte(tof_data, 0x0101, 0x00) ||
		tof_write_byte(tof_data, 0x0102, 0x00) ||
		tof_write_byte(tof_data, 0x010A, 0x00);
	if (ret)
		goto exit;

	ret = tof_write_byte(tof_data, 0x4002, 0x01) ||
		tof_write_byte(tof_data, 0x4002, 0x00);
	if (ret)
		goto exit;

	ret = tof_write_byte(tof_data, 0x0103, 0x01) ||
		tof_write_byte(tof_data, 0x010A, 0x03);

exit:
	return ret;
}

static int wait_for_boot_complete_after_fw_load(struct xrisp_tof_data *tof_data)
{
	int ret = 0;
	uint8_t reg_val[] = {0x00, 0x00, 0x42, 0x00};

	ret = tof_write_byte(tof_data, PAGE_SELECT_REG_ADDR, GO2_PAGE);
	if (ret)
		goto exit;

	ret = tof_write_byte(tof_data, 0x400F, 0x00) ||
		tof_write_byte(tof_data, 0x021A, 0x43) ||
		tof_write_byte(tof_data, 0x021A, 0x03) ||
		tof_write_byte(tof_data, 0x021A, 0x01) ||
		tof_write_byte(tof_data, 0x021A, 0x00);
	if (ret)
		goto exit;

	ret = tof_write_byte(tof_data, 0x0219, 0x00) ||
		tof_write_byte(tof_data, 0x021B, 0x00);
	if (ret)
		goto exit;

	ret = tof_write_byte(tof_data, PAGE_SELECT_REG_ADDR, GO2_PAGE);
	if (ret)
		goto exit;

	ret = tof_write_block(tof_data, 0x0114, reg_val, 4);
	if (ret)
		goto exit;

	ret = tof_write_byte(tof_data, 0x000B, 0x00) ||
		tof_write_byte(tof_data, 0x000C, 0x00) ||
		tof_write_byte(tof_data, 0x000B, 0x01);
	if (ret)
		goto exit;

	ret = wait_mcu_boot(tof_data, FW_BOOT_STATE_HIGH, 50, 0);
exit:
	return ret;
}

static uint32_t fwbuf_decode_uint32_t(uint8_t *buf)
{
	uint32_t value = 0x00;

	for (int i = 0; i < 4; i++)
		value = (value << 8) | (uint32_t)buf[3 - i];
	return value;
}

static int write_data_to_ram(struct xrisp_tof_data *tof_data, uint8_t *fw_buffer)
{
	int ret = 0;
	uint32_t count = 0;
	uint8_t *comms_buffer = NULL;
	uint32_t tcpm_offset = fwbuf_decode_uint32_t(fw_buffer + 32);
	uint32_t tcpm_size = fwbuf_decode_uint32_t(fw_buffer + 36);//39096
	uint32_t tcpm_page = fwbuf_decode_uint32_t(fw_buffer + 40);//9
	// uint32_t tcpm_page_offset = fwbuf_decode_uint32_t(fw_buffer + 44);

	comms_buffer = kzalloc(COMMS_BUFFER_SIZE_BYTES, GFP_KERNEL);
	if (!comms_buffer)
		return -ENOMEM;

	for (uint32_t page = tcpm_page, page_size = 0; page < 12; page++) {
		ret = tof_write_byte(tof_data, PAGE_SELECT_REG_ADDR, (uint8_t)page);
		if (ret)
			goto exit;

		if (page == 9 || page == 10) // page9:32768, page10:6328
			page_size = 0x8000;
		else if (page == 11)
			page_size = 0x5000;
		if (tcpm_size - count < page_size)
			page_size = tcpm_size - count;

		for (uint32_t page_offset = 0; page_offset < page_size;
			page_offset += COMMS_BUFFER_SIZE_BYTES) {
			uint32_t len = page_offset + COMMS_BUFFER_SIZE_BYTES < page_size ?
				COMMS_BUFFER_SIZE_BYTES : page_size - page_offset;

			ret = tof_write_block(tof_data, page_offset,
				fw_buffer + tcpm_offset + count, len);
			if (ret)
				goto exit;
			count += len;
		}

		if (count == tcpm_size)
			break;
	}

exit:
	kfree(comms_buffer);
	return ret;
}

static int write_patch_code(struct xrisp_tof_data *tof_data, uint8_t *fw_buffer)
{
	int ret = 0;
	uint32_t offset = fwbuf_decode_uint32_t(fw_buffer + 112);
	uint32_t size = fwbuf_decode_uint32_t(fw_buffer + 116);// 4
	uint32_t page = fwbuf_decode_uint32_t(fw_buffer + 120);
	uint32_t page_offset = fwbuf_decode_uint32_t(fw_buffer + 124);

	ret = tof_write_byte(tof_data, PAGE_SELECT_REG_ADDR, page);
	if (ret)
		goto exit;

	ret = tof_write_block(tof_data, page_offset, fw_buffer + offset, size);
exit:
	return ret;
}

static int write_checksum_en(struct xrisp_tof_data *tof_data, uint8_t *fw_buffer)
{
	int ret = 0;
	uint32_t offset = fwbuf_decode_uint32_t(fw_buffer + 96);
	uint32_t size = fwbuf_decode_uint32_t(fw_buffer + 100);// 4
	uint32_t page = fwbuf_decode_uint32_t(fw_buffer + 104);
	uint32_t page_offset = fwbuf_decode_uint32_t(fw_buffer + 108);

	ret = tof_write_byte(tof_data, PAGE_SELECT_REG_ADDR, page);
	if (ret)
		goto exit;

	ret = tof_write_block(tof_data, page_offset, fw_buffer + offset, size);
exit:
	return ret;
}

static int check_fw_checksum(struct xrisp_tof_data *tof_data, uint8_t *fw_buffer)
{
	int ret = 0;
	uint32_t checksum = fwbuf_decode_uint32_t(fw_buffer + 28);// 0x29F61EEB
	uint32_t real_checksum = 0;
	uint16_t reg_addr = 0x812FFC & 0xFFFF;
	uint8_t reg_val[4] = {0};

	ret = tof_write_byte(tof_data, PAGE_SELECT_REG_ADDR, DEFAULT_PAGE);
	if (ret)
		goto exit;

	ret = tof_read_block(tof_data, reg_addr, reg_val, 4);
	if (ret)
		goto exit;
	real_checksum = (uint32_t)((reg_val[0] << 24) | (reg_val[1] << 16) |
		(reg_val[2] << 8) | reg_val[3]);

	if (real_checksum != checksum) {
		pr_err("expected checksum=0x%x, real checksum=0x%x",
			checksum, real_checksum);
		ret = -1;
	}

exit:
	return ret;
}

static int set_range_rate(uint32_t rate_hz)
{
	int ret = 0;
	uint8_t buffer[16] = {0x40, 0x00, 0x00, 0x54, 0x0b, 0x00, 0x05, 0x00};
	uint32_t range_rate_bh = 0x54640040;

	rate_hz = rate_hz << 8;
	memcpy(buffer + 8, &range_rate_bh, 4);
	memcpy(buffer + 12, &rate_hz, 4);
	ret = set_device_parameters(g_tofdev, buffer, sizeof(buffer));
	if (ret)
		pr_err("set range rate failed.");

	return ret;
}

static int set_integration_time(uint32_t time_us)
{
	int ret = 0;
	uint8_t buffer[16] = {0x40, 0x00, 0x00, 0x54, 0x0b, 0x00, 0x05, 0x00};
	uint32_t max_cfg_bh = 0x54680040;

	memcpy(buffer + 8, &max_cfg_bh, 4);
	memcpy(buffer + 12, &time_us, 4);
	ret = set_device_parameters(g_tofdev, buffer, sizeof(buffer));
	if (ret)
		pr_err("set integration time failed.");

	return ret;
}

static int set_asz_tuning(int64_t value)
{
	int ret = 0;
	uint8_t zone_id_max = 0;
	uint8_t asz_size = 2;
	uint8_t buffer[64] = {
		0x40, 0x00, 0x00, 0x54, 0x0b, 0x00, 0x05, 0x00,
		0x40, 0x00, 0x7c, 0xca, 0x04, 0x00, 0x00, 0x00};
	uint8_t edge = 0;
	uint8_t offset = 0;
	struct accumulate_zones asz_cfg;

	ret = stop_range(g_tofdev);
	if (ret)
		goto exit;

	asz_cfg.asz_tuning.bytes = value;
	for (int i = 1; i < asz_cfg.asz_tuning.grid_size; i++) {
		edge = asz_cfg.asz_tuning.grid_size * i - 1;
		if ((asz_cfg.asz_tuning.zone_id0 == edge) ||
		(asz_cfg.asz_tuning.zone_id1 == edge) ||
		(asz_cfg.asz_tuning.zone_id2 == edge) ||
		(asz_cfg.asz_tuning.zone_id3 == edge)) {
			pr_err("zone id is invalid.");
			ret = -EINVAL;
			goto exit;
		}
	}

	zone_id_max = asz_cfg.asz_tuning.grid_size == GRID_8X8 ?
		55 : 11;
	if ((asz_cfg.asz_tuning.zone_id0 >= zone_id_max) ||
	(asz_cfg.asz_tuning.zone_id1 >= zone_id_max) ||
	(asz_cfg.asz_tuning.zone_id2 >= zone_id_max) ||
	(asz_cfg.asz_tuning.zone_id3 >= zone_id_max)) {
		pr_err("zone id is invalid.");
		ret = -EINVAL;
		goto exit;
	}

	for (int i = 0; i < 4; i++) {
		offset = (i % asz_size) + (i / asz_size) * asz_cfg.asz_tuning.grid_size;
		asz_cfg.asz_0[i] = asz_cfg.asz_tuning.zone_id0 + offset;
		asz_cfg.asz_1[i] = asz_cfg.asz_tuning.zone_id1 + offset;
		asz_cfg.asz_2[i] = asz_cfg.asz_tuning.zone_id2 + offset;
		asz_cfg.asz_3[i] = asz_cfg.asz_tuning.zone_id3 + offset;
	}

	for (int i = 4; i < 8; i++) {
		asz_cfg.asz_0[i] = 255;
		asz_cfg.asz_1[i] = 255;
		asz_cfg.asz_2[i] = 255;
		asz_cfg.asz_3[i] = 255;
	}

	*((uint32_t *)(buffer + 16)) = 0xdfa00081;
	memcpy(buffer + 20, asz_cfg.asz_0, 8);
	*((uint32_t *)(buffer + 28)) = 0xdfe40081;
	memcpy(buffer + 32, asz_cfg.asz_1, 8);
	*((uint32_t *)(buffer + 40)) = 0xe0280081;
	memcpy(buffer + 44, asz_cfg.asz_2, 8);
	*((uint32_t *)(buffer + 52)) = 0xe06c0081;
	memcpy(buffer + 56, asz_cfg.asz_3, 8);

	ret = set_device_parameters(g_tofdev, buffer, sizeof(buffer));
	if (ret)
		pr_err("set accumulate zones failed.");

exit:
	return ret;
}

static void print_range_data(uint8_t grid)
{
	uint16_t *temp1 = NULL;
	uint32_t *temp2 = NULL;
	uint8_t *temp3 = NULL;

	if ((grid != GRID_4X4) && (grid != GRID_8X8)) {
		pr_warn("grid=%d is invalid.", grid);
		return;
	}

	pr_info("time_ns = %llu ns", g_tofdev->range_data.time_ns);
	for (int row = 0; row < grid; row++) {
		temp1 = &g_tofdev->range_data.distance[row * grid];
		if (grid == GRID_8X8)
			pr_info("distance(confidence): [%d(%d), %d(%d), %d(%d), %d(%d), %d(%d), %d(%d), %d(%d), %d(%d)]",
			temp1[0] & 0x1FFF, temp1[0] >> 13, temp1[1] & 0x1FFF, temp1[1] >> 13,
			temp1[2] & 0x1FFF, temp1[2] >> 13, temp1[3] & 0x1FFF, temp1[3] >> 13,
			temp1[4] & 0x1FFF, temp1[4] >> 13, temp1[5] & 0x1FFF, temp1[5] >> 13,
			temp1[6] & 0x1FFF, temp1[6] >> 13, temp1[7] & 0x1FFF, temp1[7] >> 13);
		else
			pr_info("distance(confidence): [%d(%d), %d(%d), %d(%d), %d(%d)]",
			temp1[0] & 0x1FFF, temp1[0] >> 13, temp1[1] & 0x1FFF, temp1[1] >> 13,
			temp1[2] & 0x1FFF, temp1[2] >> 13, temp1[3] & 0x1FFF, temp1[3] >> 13);
	}

	for (int row = 0; row < grid; row++) {
		temp2 = &g_tofdev->range_data.ambient_rate[row * grid];
		if (grid == GRID_8X8)
			pr_info("ambient_rate: [%d, %d, %d, %d, %d, %d, %d, %d]",
			temp2[0], temp2[1], temp2[2], temp2[3], temp2[4], temp2[5], temp2[6], temp2[7]);
		else
			pr_info("ambient_rate: [%d, %d, %d, %d]", temp2[0], temp2[1], temp2[2], temp2[3]);
	}

	for (int row = 0; row < grid; row++) {
		temp2 = &g_tofdev->range_data.peak_rate[row * grid];
		if (grid == GRID_8X8)
			pr_info("peak_rate: [%d, %d, %d, %d, %d, %d, %d, %d]",
			temp2[0], temp2[1], temp2[2], temp2[3], temp2[4], temp2[5], temp2[6], temp2[7]);
		else
			pr_info("peak_rate: [%d, %d, %d, %d]", temp2[0], temp2[1], temp2[2], temp2[3]);
	}

	for (int row = 0; row < grid; row++) {
		temp1 = &g_tofdev->range_data.mean_mm[row * grid];
		if (grid == GRID_8X8)
			pr_info("mean_mm: [%d, %d, %d, %d, %d, %d, %d, %d]",
			temp1[0], temp1[1], temp1[2], temp1[3], temp1[4], temp1[5], temp1[6], temp1[7]);
		else
			pr_info("mean_mm: [%d, %d, %d, %d]", temp1[0], temp1[1], temp1[2], temp1[3]);
	}

	for (int row = 0; row < grid; row++) {
		temp1 = &g_tofdev->range_data.sigma_mm[row * grid];
		if (grid == GRID_8X8)
			pr_info("sigma_mm: [%d, %d, %d, %d, %d, %d, %d, %d]",
			temp1[0], temp1[1], temp1[2], temp1[3], temp1[4], temp1[5], temp1[6], temp1[7]);
		else
			pr_info("sigma_mm: [%d, %d, %d, %d]", temp1[0], temp1[1], temp1[2], temp1[3]);
	}

	for (int row = 0; row < grid; row++) {
		temp3 = &g_tofdev->range_data.reflectance[row * grid];
		if (grid == GRID_8X8)
			pr_info("reflectance: [%d, %d, %d, %d, %d, %d, %d, %d]",
			temp3[0], temp3[1], temp3[2], temp3[3], temp3[4], temp3[5], temp3[6], temp3[7]);
		else
			pr_info("reflectance: [%d, %d, %d, %d]", temp3[0], temp3[1], temp3[2], temp3[3]);
	}

	pr_info("rate_ratio=%d, confidence=%d, plane_detected=%d, ratio_detected=%d, glass_detected=%d",
		g_tofdev->range_data.glass_detect.rate_ratio, g_tofdev->range_data.glass_detect.confidence,
		g_tofdev->range_data.glass_detect.plane_detected, g_tofdev->range_data.glass_detect.ratio_detected,
		g_tofdev->range_data.glass_detect.glass_detected);
	pr_info("target_behind=%d, mirror_detected=%d, op_spare0=%d, op_spare1=%d",
		g_tofdev->range_data.glass_detect.target_behind, g_tofdev->range_data.glass_detect.mirror_detected,
		g_tofdev->range_data.glass_detect.op_spare0, g_tofdev->range_data.glass_detect.op_spare1);
}

static void print_calib_data(void)
{
	uint32_t *temp1 = NULL;
	uint16_t *temp2 = NULL;

	for (int row = 0; row < 8; row++) {
		temp1 = &g_tofdev->calib_data.xtalk_grid[row * 8];
		pr_info("xtalk_grid: [%d, %d, %d, %d, %d, %d, %d, %d]",
			temp1[0], temp1[1], temp1[2], temp1[3], temp1[4], temp1[5], temp1[6], temp1[7]);
	}

	for (int row = 0; row < 12; row++) {
		temp2 = &g_tofdev->calib_data.xtalk_shape[row * 12];
		pr_info("xtalk_shape: [%d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d]",
			temp2[0], temp2[1], temp2[2], temp2[3], temp2[4], temp2[5], temp2[6], temp2[7],
			temp2[8], temp2[9], temp2[10], temp2[11]);
	}
}

static int set_calib_data(uint8_t *calib, uint32_t calib_size)
{
	int ret = 0;

	if (!calib) {
		pr_err("calib is NULL.");
		ret = -EFAULT;
		goto exit;
	}

	if (g_tofdev->calib_data.is_valid == 0) {
		pr_warn("calib data is invalid.");
		return 0;
	}

	memcpy(g_tofdev->rw_buff, calib, calib_size);
	g_tofdev->rw_buff_count = calib_size;

	ret = decode_raw_data(g_tofdev, g_tofdev->rw_buff, g_tofdev->rw_buff_count, false);
	if (ret) {
		pr_err("decode raw data failed.");
		goto exit;
	}

	ret = set_device_parameters(g_tofdev, g_tofdev->rw_buff, g_tofdev->rw_buff_count);
	if (ret)
		pr_err("set calib data failed.");

exit:
	return ret;
}

static int get_calib_data(uint8_t *calib, uint32_t calib_size,
		uint32_t *buffer, uint32_t size)
{
	int ret = 0;

	ret = get_device_parameters(g_tofdev, buffer, size);
	if (ret) {
		pr_err("get calib data failed.");
		goto exit;
	}

	if (!calib || (g_tofdev->rw_buff_count != calib_size)) {
		pr_err("calib data error, buff_count=%d.", g_tofdev->rw_buff_count);
		ret = -EFAULT;
		goto exit;
	}
	memcpy(calib, g_tofdev->rw_buff + 4, g_tofdev->rw_buff_count);

	ret = decode_raw_data(g_tofdev, g_tofdev->rw_buff + 4, g_tofdev->rw_buff_count, false);
	if (ret) {
		pr_err("decode raw data failed.");
		goto exit;
	}

exit:
	return ret;
}

static int xtalk_calibration(uint8_t *buffer, uint32_t size)
{
	int ret = 0;
	int count = 0;
	uint32_t xtalk_grid_header[18] = {
		0x54000040, 0xB48000C0, 0xB48C0140, 0xB4A00040,
		0xB4A40404, 0xB5A40402, 0xB6240100, 0xB6340100,
		0xBAF80040, 0xBAFC0081, 0xBB040081, 0xBB0C0081,
		0xBB140081, 0xBB1C0084, 0xBB3C0082, 0xBBD800C0,
		0xBBE40402, 0xBC6400c0};
	uint32_t xtalk_shape_header[3] = { 0x54000040, 0xB9CC00C0, 0xB9D80902 };

	if (!g_tofdev->map_version_match) {
		ret = -EFAULT;
		goto exit;
	}

	ret = set_device_parameters(g_tofdev, buffer, size);
	if (ret)
		pr_err("set calibration param failed.");
	ret = start_range(g_tofdev);
	if (ret)
		pr_err("xtalk calibration start failed.");

	pr_info("xtalk calibration start.");
	do {
		msleep(1000);
		ret = read_range_data(g_tofdev, 8);
	} while (ret && (count++ < 5));

	if (ret) {
		pr_err("xtalk calibration failed.");
		goto exit;
	}
	pr_info("xtalk calibration end.");

	ret = get_calib_data(g_tofdev->calib_data.grid_buff, XRISP_TOF_XTALK_GRID_BUFF_SIZE,
		xtalk_grid_header, 18);
	if (ret) {
		pr_err("get xtalk grid data failed.");
		goto exit;
	}

	ret = get_calib_data(g_tofdev->calib_data.shape_buff, XRISP_TOF_XTALK_SHAPE_BUFF_SIZE,
		xtalk_shape_header, 3);
	if (ret) {
		pr_err("get xtalk shape data failed.");
		goto exit;
	}

	print_calib_data();

exit:
	return ret;
}

static int switch_config(int64_t config)
{
	int ret = 0;
	union mode_config temp_config;

	if (g_config.bytes == config)
		goto exit;
	if (g_tofdev->ranging) {
		ret = stop_range(g_tofdev);
		if (ret) {
			pr_err("stop range failed.");
			goto exit;
		}
	}

	temp_config.bytes = config;
	switch (temp_config.grid + temp_config.num_targets) {
	case GRID_4X4_1T: {
		uint8_t config_buff[] = XRISP_TOF_CONFIG_4X4_1T;

		memcpy(g_tofdev->rw_buff, config_buff, sizeof(config_buff));
		g_tofdev->rw_buff_count = sizeof(config_buff);
		break;
	}
	case GRID_4X4_2T: {
		uint8_t config_buff[] = XRISP_TOF_CONFIG_4X4_2T;

		memcpy(g_tofdev->rw_buff, config_buff, sizeof(config_buff));
		g_tofdev->rw_buff_count = sizeof(config_buff);
		break;
	}
	case GRID_8X8_1T: {
		uint8_t config_buff[] = XRISP_TOF_CONFIG_8X8_1T;

		memcpy(g_tofdev->rw_buff, config_buff, sizeof(config_buff));
		g_tofdev->rw_buff_count = sizeof(config_buff);
		break;
	}
	case GRID_8X8_2T: {
		uint8_t config_buff[] = XRISP_TOF_CONFIG_8X8_2T;

		memcpy(g_tofdev->rw_buff, config_buff, sizeof(config_buff));
		g_tofdev->rw_buff_count = sizeof(config_buff);
		break;
	}
	default:
		ret = -EFAULT;
		goto exit;
	}

	ret = set_device_parameters(g_tofdev, g_tofdev->rw_buff, g_tofdev->rw_buff_count);
	if (ret) {
		pr_err("parameters config failed.");
		goto exit;
	}
	ret = set_range_rate(temp_config.ranging_rate);
	if (ret)
		goto exit;
	ret = set_integration_time(temp_config.integration_time);
	if (ret)
		goto exit;

	g_config.bytes = temp_config.bytes;

exit:
	return ret;
}

int tof_read_chip_info(struct xrisp_tof_data *tof_data)
{
	int ret = 0;

	ret = tof_write_byte(tof_data, PAGE_SELECT_REG_ADDR, GO2_PAGE);
	if (ret)
		goto exit;

	ret = tof_read_byte(tof_data, DEVICE_ID_REG_ADDR,
		&tof_data->firmware.device_id);
	if (ret)
		goto restore_page;
	else
		pr_info("Read device_id=0x%X.", tof_data->firmware.device_id);

	ret = tof_read_byte(tof_data, REVISION_ID_REG_ADDR,
			&tof_data->firmware.revision_id);
	if (ret)
		goto restore_page;
	else
		pr_info("Read revision_id=0x%X.", tof_data->firmware.revision_id);

	if ((tof_data->firmware.device_id != DEVICE_ID) ||
		(tof_data->firmware.revision_id != REVISION_ID)) {
		pr_err("device_id or revision_id is invalid.");
		ret = -1;
	}

restore_page:
	(void)tof_write_byte(tof_data, PAGE_SELECT_REG_ADDR, DEFAULT_PAGE);
exit:
	return ret;
}

int tof_set_power_mode(struct xrisp_tof_data *tof_data, enum xrisp_tof_power_mode mode)
{
	int ret = 0;

	switch (mode) {
	case XRISP_TOF_POWER_MODE_HP:
		ret = set_power_to_hp(tof_data);
		break;
	case XRISP_TOF_POWER_MODE_LP:
		ret = set_power_to_lp(tof_data);
		break;
	case XRISP_TOF_POWER_MODE_ULP:
		ret = set_power_to_ulp(tof_data);
		break;
	case XRISP_TOF_POWER_MODE_RANGING:
	case XRISP_TOF_POWER_MODE_OFF:
	default:
		pr_err("power mode is invalid.");
		break;
	}

	return ret;
}

int check_rom_firmware_boot(struct xrisp_tof_data *tof_data)
{
	int ret = 0;

	ret = tof_write_byte(tof_data, PAGE_SELECT_REG_ADDR, GO2_PAGE);
	if (ret)
		goto exit;

	tof_data->firmware.mcu_reg1.bytes = 0x00;
	ret = tof_read_byte(tof_data, MCU_STATUS_1_REG_ADDR,
		&tof_data->firmware.mcu_reg1.bytes);
	if (ret)
		goto restore_page;

	tof_data->firmware.device_booted = tof_data->firmware.mcu_reg1.mcu_spare0 ?
		true : false;

	if (tof_data->firmware.device_booted)
		goto restore_page;

	ret = wait_mcu_boot(tof_data, FW_BOOT_STATE_HIGH, 5, 0);
	(void)tof_write_byte(tof_data, 0x000E, 0x01);

restore_page:
	(void)tof_write_byte(tof_data, PAGE_SELECT_REG_ADDR, DEFAULT_PAGE);
exit:
	return ret;
}

int tof_load_firmware(struct xrisp_tof_data *tof_data)
{
	int ret = 0;
	uint8_t *fw_buffer = NULL;
	const struct firmware *fw = NULL;
	const struct fw_header *header = NULL;

	ret = request_firmware(&fw, tof_data->firmware.fw_name,
		&tof_data->device->dev);
	if (ret || !fw) {
		pr_err("Failed to request firmware %s.",
			tof_data->firmware.fw_name);
		return -1;
	}

	header = (struct fw_header *)(fw->data);
	pr_info("Firmware version info: major=%d, minor=%d, build=%d, revision=%d",
		header->ver_major,
		header->ver_minor,
		header->ver_build,
		header->ver_revision);

	if (header->fw_offset + header->fw_size > fw->size) {
		pr_err("Firmware size is too large.");
		ret = -ENOMEM;
		goto exit;
	}

	fw_buffer = kzalloc(header->fw_size, GFP_KERNEL);
	if (!fw_buffer) {
		ret = -ENOMEM;
		goto exit;
	}
	memcpy(fw_buffer, &(fw->data)[header->fw_offset], header->fw_size);

	pr_info("Start to load firmware.");
	ret = wait_for_boot_complete_before_fw_load(tof_data);
	if (ret)
		goto restore_page;

	ret = write_data_to_ram(tof_data, fw_buffer);
	if (ret)
		goto restore_page;

	ret = write_patch_code(tof_data, fw_buffer);
	if (ret)
		goto restore_page;

	ret = write_checksum_en(tof_data, fw_buffer);
	if (ret)
		goto restore_page;

	ret = wait_for_boot_complete_after_fw_load(tof_data);
	if (ret)
		goto restore_page;

	ret = check_fw_checksum(tof_data, fw_buffer);
	tof_data->firmware.fw_loaded = ret ? false : true;
	if (ret)
		goto restore_page;
	pr_info("Load firmware '%s' successfully.", tof_data->firmware.fw_name);

restore_page:
	(void)tof_write_byte(tof_data, PAGE_SELECT_REG_ADDR, DEFAULT_PAGE);
	kfree(fw_buffer);
exit:
	release_firmware(fw);
	return ret;
}

int xrisp_tof_mode_switch(uint32_t mode, int64_t value)
{
	int ret = 0;
	union mode_config temp_config;

	g_tofdev->ranging = false;

	switch (mode) {
	case MODE_SWITCH_CONFIG:
		ret = switch_config(value);
		break;
	case MODE_START_RANGE:
		ret = start_range(g_tofdev);
		break;
	case MODE_STOP_RANGE:
		ret = stop_range(g_tofdev);
		break;
	case MODE_SET_RANGE_RATE:
		if (g_config.ranging_rate == (uint32_t)value)
			break;
		ret = stop_range(g_tofdev);
		if (ret)
			break;
		ret = set_range_rate((uint32_t)value);
		if (ret)
			break;
		g_config.ranging_rate = (uint32_t)value;
		ret = start_range(g_tofdev);
		break;
	case MODE_SET_INT_TIME:
		if (g_config.integration_time == (uint32_t)value)
			break;
		ret = set_integration_time((uint32_t)value);
		if (ret)
			break;
		g_config.integration_time = (uint32_t)value;
		break;
	case MODE_SET_ASZ_TUNING:
		ret = set_asz_tuning(value);
		break;
	case MODE_XTALK_CALIB_GEN1_600: {
		uint8_t buff[] = XRISP_TOF_XTALK_GEN1_8X8_1000_DATA;

		(void)stop_range(g_tofdev);
		ret = xtalk_calibration(buff, sizeof(buff));
		g_config.bytes = MODE_XTALK_CALIB_GEN1_600;
		break;
	}
	case MODE_XTALK_CALIB_GEN1_1000: {
		uint8_t buff[] = XRISP_TOF_XTALK_GEN1_8X8_1000_DATA;

		(void)stop_range(g_tofdev);
		ret = xtalk_calibration(buff, sizeof(buff));
		g_config.bytes = MODE_XTALK_CALIB_GEN1_1000;
		break;
	}
	case MODE_XTALK_CALIB_GEN2_300: {
		uint8_t buff[] = XRISP_TOF_XTALK_GEN2_8X8_300_DATA;

		(void)stop_range(g_tofdev);
		ret = xtalk_calibration(buff, sizeof(buff));
		g_config.bytes = MODE_XTALK_CALIB_GEN2_300;
		break;
	}
	case MODE_CHECK_XTALK_GEN2:
		(void)stop_range(g_tofdev);
		g_config.bytes = MODE_CHECK_XTALK_GEN2;
		break;
	case MODE_8x8_15_1T:
		temp_config.grid = GRID_8X8;
		temp_config.num_targets = TARGETS_1;
		temp_config.ranging_rate = 15;
		temp_config.integration_time = 7000;
		ret = switch_config(temp_config.bytes);
		break;
	case MODE_8x8_15_2T:
		temp_config.grid = GRID_8X8;
		temp_config.num_targets = TARGETS_2;
		temp_config.ranging_rate = 15;
		temp_config.integration_time = 5000;
		ret = switch_config(temp_config.bytes);
		break;
	case MODE_8x8_07_1T:
		temp_config.grid = GRID_8X8;
		temp_config.num_targets = TARGETS_1;
		temp_config.ranging_rate = 7;
		temp_config.integration_time = 5000;
		ret = switch_config(temp_config.bytes);
		break;
	case MODE_8x8_07_2T:
		temp_config.grid = GRID_8X8;
		temp_config.num_targets = TARGETS_2;
		temp_config.ranging_rate = 7;
		temp_config.integration_time = 5000;
		ret = switch_config(temp_config.bytes);
		break;
	case MODE_4x4_30_1T:
		temp_config.grid = GRID_4X4;
		temp_config.num_targets = TARGETS_1;
		temp_config.ranging_rate = 30;
		temp_config.integration_time = 5000;
		ret = switch_config(temp_config.bytes);
		break;
	case MODE_4x4_30_2T:
		temp_config.grid = GRID_4X4;
		temp_config.num_targets = TARGETS_2;
		temp_config.ranging_rate = 30;
		temp_config.integration_time = 5000;
		ret = switch_config(temp_config.bytes);
		break;
	case MODE_4x4_15_1T:
		temp_config.grid = GRID_4X4;
		temp_config.num_targets = TARGETS_1;
		temp_config.ranging_rate = 15;
		temp_config.integration_time = 5000;
		ret = switch_config(temp_config.bytes);
		break;
	case MODE_4x4_15_2T:
		temp_config.grid = GRID_4X4;
		temp_config.num_targets = TARGETS_2;
		temp_config.ranging_rate = 15;
		temp_config.integration_time = 5000;
		ret = switch_config(temp_config.bytes);
		break;
	case MODE_4x4_07_1T:
		temp_config.grid = GRID_4X4;
		temp_config.num_targets = TARGETS_1;
		temp_config.ranging_rate = 7;
		temp_config.integration_time = 5000;
		ret = switch_config(temp_config.bytes);
		break;
	case MODE_4x4_07_2T:
		temp_config.grid = GRID_4X4;
		temp_config.num_targets = TARGETS_2;
		temp_config.ranging_rate = 7;
		temp_config.integration_time = 5000;
		ret = switch_config(temp_config.bytes);
		break;
	default:
		ret = -EFAULT;
		pr_err("mode is invalid.");
		break;
	}

	return ret;
}

int xrisp_tof_chip_initialize(struct xrisp_tof_data *tof_data)
{
	int ret = 0;
	uint8_t static_config[] = XRISP_TOF_STATIC_CONFIG;

	g_tofdev = tof_data;
	g_config.bytes = 0;
	g_tofdev->ranging = false;

	ret = tof_set_power_mode(g_tofdev, XRISP_TOF_POWER_MODE_HP);
	if (ret)
		goto exit;
	ret = check_rom_firmware_boot(g_tofdev);
	if (ret)
		goto exit;
	for (int i = 0; i < 5; i++) {
		ret = tof_load_firmware(tof_data);
		if (ret == 0)
			break;
	}
	if (ret)
		goto exit;
	ret = check_map_version(g_tofdev);
	if (ret)
		goto exit;
	ret = tof_read_version(g_tofdev);
	if (ret)
		goto exit;
	ret = set_calib_data(g_tofdev->calib_data.grid_buff, XRISP_TOF_XTALK_GRID_BUFF_SIZE) ||
		set_calib_data(g_tofdev->calib_data.shape_buff, XRISP_TOF_XTALK_SHAPE_BUFF_SIZE);
	if (ret)
		goto exit;
	print_calib_data();

	ret = set_device_parameters(g_tofdev, static_config, sizeof(static_config));
	if (ret)
		goto exit;
	ret = xrisp_tof_mode_switch(MODE_8x8_15_1T, 0);
	if (ret)
		goto exit;
	ret = tof_set_power_mode(g_tofdev, XRISP_TOF_POWER_MODE_LP);
	if (ret)
		goto exit;

	pr_info("Chip init success.");

exit:
	return ret;
}

int xrisp_tof_chip_term(struct xrisp_tof_data *tof_data)
{
	int ret = 0;

	if (tof_data->ranging)
		(void)stop_range(tof_data);

	ret = tof_set_power_mode(tof_data, XRISP_TOF_POWER_MODE_ULP);
	if (ret)
		goto exit;

	tof_data->rw_buff_count = 0;
	tof_data->map_version_match = false;
	pr_info("Chip terminate success.");

exit:
	return ret;
}

int xrisp_tof_get_range_data(struct xrisp_tof_data *tof_data)
{
	int ret = 0;
	uint8_t *p_buff = tof_data->rw_buff + 4;
	uint32_t read_size = 8;
	uint16_t header_id = 0;
	uint16_t footer_id = 0;
	uint32_t start_idx = tof_data->range_data_addr.offset_bytes - 4;
	uint32_t end_idx = tof_data->range_data_addr.size_bytes;

	if (!tof_data->map_version_match) {
		ret = -EFAULT;
		goto exit;
	}

	ret = read_range_data(tof_data, read_size);
	if (ret) {
		pr_err("range data is not ready.");
		goto exit;
	}

	if (tof_data->range_data_addr.size_bytes == 0) {
		ret = -EFAULT;
		goto exit;
	}
	read_size += tof_data->range_data_addr.offset_bytes +
		tof_data->range_data_addr.size_bytes;

	ret = read_range_data(tof_data, read_size);
	if (ret) {
		pr_err("read range data failed.");
		goto exit;
	}

	p_buff += start_idx;
	header_id = *(uint16_t *)p_buff;
	p_buff += end_idx;
	footer_id = *(uint16_t *)p_buff;
	if (((uint16_t)(~header_id)) != footer_id) {
		pr_err("header_id=0x%x, footer_id=0x%x.", header_id, footer_id);
		ret = -EFAULT;
		goto exit;
	}
	pr_info("read range data success.");

	p_buff = tof_data->rw_buff + tof_data->range_data_addr.offset_bytes + 4;
	ret = decode_raw_data(tof_data, p_buff, tof_data->range_data_addr.size_bytes, true);
	if (ret) {
		pr_err("decode raw data failed.");
		goto exit;
	}

	tof_data->range_data.time_ns = ktime_get_boottime();

	print_range_data(g_config.grid);

exit:
	return ret;
}

