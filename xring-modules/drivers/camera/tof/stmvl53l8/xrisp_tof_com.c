// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */
#define pr_fmt(fmt)  "[%14s] %s(%d): " fmt, "tof_stmvl53l8_com", __func__, __LINE__
#define dev_fmt(fmt) "[%s] %s(%d): " fmt, "tof_stmvl53l8_com", __func__, __LINE__

#include "xrisp_tof.h"
#include "xrisp_tof_com.h"

#define XRISP_TOF_FW_VERSION_BH  ((uint32_t)0x54040080U)
#define XRISP_TOF_PATCH_VERSION_BH  ((uint32_t)0xD5040040U)
#define XRISP_TOF_TCPM_0_PAGE_BH ((uint32_t)0x0001000CU)
#define XRISP_TOF_TCPM_0_TCPM_PATCH_VERSION_BH  ((uint32_t)0x00040040U)
#define XRISP_TOF_MAP_VERSION_BH ((uint32_t)0x54000040U)
#define XRISP_TOF_MAP_VERSION_SIZE 4
#define XRISP_TOF_MAP_VERSION_MAJOR ((uint16_t)11U)
#define XRISP_TOF_MAP_VERSION_MINOR ((uint16_t)5U)

#define XRISP_TOF_DCI_CMD_ID_SET_PARMS   ((uint8_t)1U)
#define XRISP_TOF_DCI_CMD_ID_GET_PARMS   ((uint8_t)2U)
#define XRISP_TOF_DCI_CMD_ID_START_RANGE ((uint8_t)3U)
#define XRISP_TOF_DCI_CMD_ID_STOP_RANGE  ((uint8_t)4U)

#define XRISP_TOF_DCI_UI_RANGE_DATA_START_IDX ((uint32_t)0x810008)
#define XRISP_TOF_DCI_UI_COMMAND_WRITE_END_IDX ((uint32_t)0x812FFB - 0x04)
#define XRISP_TOF_DCI_UI_COMMAND_INFO_START_IDX (XRISP_TOF_DCI_UI_COMMAND_WRITE_END_IDX + 1)
#define XRISP_TOF_MAX_CMD_UI_SIZE_BYTES (((XRISP_TOF_DCI_UI_COMMAND_INFO_START_IDX - \
		XRISP_TOF_DCI_UI_RANGE_DATA_START_IDX) & 0xFFFF) - 4)

#define XRISP_TOF_DCI_COMMAND_STATUS_SIZE 4
#define XRISP_TOF_DCI_COMMAND_FOOTER_SIZE 4
#define XRISP_TOF_DCI_END_OF_DATA_FOOTER_SIZE 4

#define XRISP_TOF_UI_DUMMY_BYTES 4

#define XRISP_TOF_DRIVER_VER_MAJOR 4
#define XRISP_TOF_DRIVER_VER_MINOR 3
#define XRISP_TOF_DRIVER_VER_BUILD 0
#define XRISP_TOF_DRIVER_VER_REVISION 1

union dci_union_block_header {
	uint32_t bytes;
	struct {
		uint32_t type : 4;
		uint32_t size : 12;
		uint32_t idx : 16;
	};
};

struct glare_filter_tuning {
	int32_t min_clip;
	int32_t max_filter;
	bool remove_glare;
	int32_t range_x4[8];
	uint32_t thresh_x256[8];
	int32_t lut_range[8];
	uint32_t thresh_num[8];
};

union dci_union_cmd_footer {
	uint32_t bytes;
	struct {
		uint32_t data_size : 16;
		uint32_t command_id : 8;
		uint32_t trans_id : 8;
	};
};

static int dci_byte_swap_order(uint8_t *buffer, uint32_t count)
{
	int ret = 0;

	if (!buffer || count % 4) {
		ret = -EFAULT;
		return ret;
	}
	for (int i = 0; i < count; i += 4) {
		uint8_t temp = *buffer;
		*buffer = *(buffer + 3);
		*(buffer + 3) = temp;
		temp = *(buffer + 1);
		*(buffer + 1) = *(buffer + 2);
		*(buffer + 2) = temp;
		buffer += 4;
	}

	return ret;
}

static int dci_write_command(struct xrisp_tof_data *tof_data,
	uint8_t command_id, uint8_t trans_id)
{
	int ret = 0;
	uint8_t *p_buff = NULL;
	uint16_t reg_addr;
	union dci_union_block_header header = {0};
	union dci_union_cmd_footer footer = {0};
	uint32_t required_count = 4;
	uint32_t availble_count = XRISP_TOF_RW_BUFFER_SIZE - tof_data->rw_buff_count;

	if (XRISP_TOF_RW_BUFFER_SIZE)
		required_count += XRISP_TOF_DCI_END_OF_DATA_FOOTER_SIZE;

	if (required_count > availble_count) {
		ret = -EINVAL;
		goto exit;
	} else if (tof_data->rw_buff_count + required_count > XRISP_TOF_MAX_CMD_UI_SIZE_BYTES) {
		ret = -EINVAL;
		goto exit;
	}

	p_buff = tof_data->rw_buff + tof_data->rw_buff_count;
	if (tof_data->rw_buff_count) {
		header.type = 0xF;
		header.size = 0;
		header.idx = 0;
		memcpy(p_buff, &header.bytes, 4);
		p_buff += XRISP_TOF_DCI_END_OF_DATA_FOOTER_SIZE;
		tof_data->rw_buff_count += XRISP_TOF_DCI_END_OF_DATA_FOOTER_SIZE;
	}

	footer.data_size = tof_data->rw_buff_count;
	footer.command_id = command_id;
	footer.trans_id = trans_id;
	memcpy(p_buff, &footer.bytes, 4);
	tof_data->rw_buff_count += XRISP_TOF_DCI_COMMAND_FOOTER_SIZE;
	// for (int i = 0; i < tof_data->rw_buff_count; i++)
	//     pr_info("rw_buff[%d]=0x%x.", i, tof_data->rw_buff[i]);

	ret = dci_byte_swap_order(tof_data->rw_buff, tof_data->rw_buff_count);
	if (ret) {
		ret = -EFAULT;
		goto exit;
	}

	reg_addr = (uint16_t)((XRISP_TOF_DCI_UI_COMMAND_WRITE_END_IDX & 0xFFFF) - tof_data->rw_buff_count + 1);
	ret = tof_write_block(tof_data, reg_addr, tof_data->rw_buff, tof_data->rw_buff_count);

exit:
	return ret;
}

static int dci_read_command(struct xrisp_tof_data *tof_data)
{
	int ret = 0;
	uint16_t reg_addr;

	tof_data->rw_buff_count = 0;
	tof_data->cmd_info.data_size += XRISP_TOF_UI_DUMMY_BYTES;
	reg_addr = (uint16_t)((XRISP_TOF_DCI_UI_COMMAND_WRITE_END_IDX & 0xFFFF) - 0x04 -
			tof_data->cmd_info.data_size + 1);
	if ((tof_data->cmd_info.data_size > XRISP_TOF_RW_BUFFER_SIZE) ||
		(tof_data->cmd_info.data_size > XRISP_TOF_MAX_CMD_UI_SIZE_BYTES ||
		(tof_data->cmd_info.data_size == 0) ||
		(tof_data->cmd_info.data_size % 4 != 0))) {
		ret = -EFAULT;
		goto exit;
	}

	ret = tof_read_block(tof_data, reg_addr, tof_data->rw_buff, tof_data->cmd_info.data_size);
	if (ret)
		goto exit;
	tof_data->rw_buff_count = tof_data->cmd_info.data_size;
	ret = dci_byte_swap_order(tof_data->rw_buff, tof_data->rw_buff_count);
	// for (int i = 0; i < tof_data->rw_buff_count; i++)
	//     pr_info("rw_buff[%d]=0x%x.", i, tof_data->rw_buff[i]);

exit:
	return ret;
}

static int dci_poll_command_status(struct xrisp_tof_data *tof_data,
	uint32_t trans_id, uint32_t timeout_ms)
{
	int ret = 0;
	uint8_t *p_buff = NULL;
	uint16_t reg_addr;
	uint32_t start_ms;
	uint32_t end_ms;
	uint32_t count;

	if (timeout_ms == 0)
		timeout_ms = 1100;

	tof_get_tick_count(&start_ms);
	while (true) {
		tof_data->rw_buff_count = 0;
		count = XRISP_TOF_DCI_COMMAND_STATUS_SIZE * 2;
		reg_addr = (XRISP_TOF_DCI_UI_COMMAND_INFO_START_IDX & 0xFFFF) - XRISP_TOF_UI_DUMMY_BYTES;
		p_buff = &tof_data->rw_buff[XRISP_TOF_UI_DUMMY_BYTES];
		ret = tof_read_block(tof_data, reg_addr, tof_data->rw_buff, count);
		if (ret) {
			ret = -EFAULT;
			goto exit;
		}

		tof_data->rw_buff_count = count;
		ret = dci_byte_swap_order(tof_data->rw_buff, tof_data->rw_buff_count);
		if (ret)
			goto exit;
		// for (int i = 0; i < count; i++)
		//     pr_info("rw_buff[%d]=0x%x.", i, tof_data->rw_buff[i]);
		memcpy(&tof_data->cmd_info.bytes, p_buff, 4);

		if (tof_data->cmd_info.trans_id == trans_id)
			break;
		tof_get_tick_count(&end_ms);
		ret = tof_check_for_timeout(start_ms, end_ms, timeout_ms);
		if (ret) {
			pr_err("Cmd status timeout.");
			ret = -EFAULT;
			goto exit;
		}
		usleep_range(10000, 10010);
	}

	while (true) {
		tof_data->rw_buff_count = 0;
		count = XRISP_TOF_DCI_COMMAND_STATUS_SIZE * 2;
		reg_addr = (XRISP_TOF_DCI_UI_COMMAND_INFO_START_IDX & 0xFFFF) - XRISP_TOF_UI_DUMMY_BYTES;
		p_buff = &tof_data->rw_buff[XRISP_TOF_UI_DUMMY_BYTES];
		ret = tof_read_block(tof_data, reg_addr, tof_data->rw_buff, count);
		if (ret) {
			ret = -EFAULT;
			goto exit;
		}

		tof_data->rw_buff_count = count;
		ret = dci_byte_swap_order(tof_data->rw_buff, tof_data->rw_buff_count);
		if (ret)
			goto exit;
		// for (int i = 0; i < count; i++)
		//     pr_info("rw_buff[%d]=0x%x.", i, tof_data->rw_buff[i]);
		memcpy(&tof_data->cmd_info.bytes, p_buff, 4);

		if ((tof_data->cmd_info.trans_id == trans_id) && tof_data->cmd_info.cmd_status == 3U)
			break;
		if (tof_data->cmd_info.cmd_status == 4U) {
			ret = -EFAULT;
			goto exit;
		}
		tof_get_tick_count(&end_ms);
		ret = tof_check_for_timeout(start_ms, end_ms, timeout_ms);
		if (ret) {
			pr_err("Cmd status timeout.");
			ret = -EFAULT;
			goto exit;
		}
		usleep_range(10000, 10010);
	}

exit:
	return ret;
}


static int execute_command(struct xrisp_tof_data *tof_data, uint8_t command_id)
{
	int ret = 0;

	if (!tof_data->rw_buff) {
		ret = -EINVAL;
		goto exit;
	}

	ret = dci_write_command(tof_data, command_id, ++tof_data->trans_id);
	if (ret) {
		ret = -EFAULT;
		goto exit;
	}

	ret = dci_poll_command_status(tof_data, tof_data->trans_id, 0);
	if (ret) {
		ret = -EFAULT;
		goto exit;
	}

	if ((command_id == XRISP_TOF_DCI_CMD_ID_GET_PARMS) ||
		(command_id == XRISP_TOF_DCI_CMD_ID_START_RANGE)) {
		ret = dci_read_command(tof_data);
		if (ret) {
			ret = -EFAULT;
			goto exit;
		}
	}

exit:
	return ret;
}

int set_device_parameters(struct xrisp_tof_data *tof_data,
	uint8_t *buffer, uint32_t count)
{
	int ret = 0;
	uint8_t *p_buff = tof_data->rw_buff;

	if (!tof_data->map_version_match) {
		ret = -EFAULT;
		goto exit;
	}
	if (buffer != p_buff)
		memcpy(p_buff, buffer, count);
	tof_data->rw_buff_count = count;

	if ((*(uint32_t *)p_buff) != XRISP_TOF_MAP_VERSION_BH) {
		ret = -EFAULT;
		goto exit;
	}
	p_buff += 4;
	if ((*((uint16_t *)p_buff) != XRISP_TOF_MAP_VERSION_MAJOR) ||
		(*(uint16_t *)(p_buff + 2) != XRISP_TOF_MAP_VERSION_MINOR)) {
		pr_err("Map version, major=%d, minor=%d.", *((uint16_t *)p_buff),
			*(uint16_t *)(p_buff + 2));
		ret = -EFAULT;
		goto exit;
	}
	ret = execute_command(tof_data, XRISP_TOF_DCI_CMD_ID_SET_PARMS);

exit:
	return ret;
}

int get_device_parameters(struct xrisp_tof_data *tof_data,
	uint32_t *buffer, uint32_t count)
{
	int ret = 0;
	uint32_t map_version_bh = XRISP_TOF_MAP_VERSION_BH;
	uint8_t *p_buff = tof_data->rw_buff + XRISP_TOF_UI_DUMMY_BYTES;

	if (!tof_data->map_version_match) {
		ret = -EFAULT;
		goto exit;
	}

	tof_data->rw_buff_count = 0;
	memcpy(&tof_data->rw_buff[tof_data->rw_buff_count], &map_version_bh, 4);
	tof_data->rw_buff_count += 4;
	for (int i = 0; i < count; i++) {
		if (buffer[i] == XRISP_TOF_MAP_VERSION_BH)
			continue;
		if (tof_data->rw_buff_count + 4 > XRISP_TOF_RW_BUFFER_SIZE) {
			pr_err("rw_buff overflow, count=%u, i=%d", count, i);
			ret = -EINVAL;
			goto exit;
		}
		memcpy(&tof_data->rw_buff[tof_data->rw_buff_count], buffer + i, 4);
		tof_data->rw_buff_count += 4;
	}

	ret = execute_command(tof_data, XRISP_TOF_DCI_CMD_ID_GET_PARMS);
	if (ret)
		goto exit;

	if ((*(uint32_t *)p_buff) != XRISP_TOF_MAP_VERSION_BH) {
		ret = -EFAULT;
		goto exit;
	}
	p_buff += 4;
	if ((*((uint16_t *)p_buff) != XRISP_TOF_MAP_VERSION_MAJOR) ||
		(*(uint16_t *)(p_buff + 2) != XRISP_TOF_MAP_VERSION_MINOR)) {
		pr_err("Map version, major=%d, minor=%d.",
		*((uint16_t *)p_buff), *(uint16_t *)(p_buff + 2));
		ret = -EFAULT;
		goto exit;
	}

exit:
	return ret;
}

int check_map_version(struct xrisp_tof_data *tof_data)
{
	int ret = 0;
	uint8_t *p_buff = NULL;
	uint32_t map_version_bh = XRISP_TOF_MAP_VERSION_BH;
	uint16_t map_major = 0;
	uint16_t map_minor = 0;
	uint32_t header = 0;

	tof_data->map_version_match = false;
	if (!tof_data->rw_buff) {
		ret = -EINVAL;
		goto exit;
	}
	tof_data->rw_buff_count = 0;
	memcpy(&tof_data->rw_buff[tof_data->rw_buff_count], &map_version_bh, 4);
	tof_data->rw_buff_count += 4;

	ret = execute_command(tof_data, XRISP_TOF_DCI_CMD_ID_GET_PARMS);
	if (ret)
		goto exit;
	if ((tof_data->rw_buff[XRISP_TOF_UI_DUMMY_BYTES + XRISP_TOF_MAP_VERSION_SIZE +
		XRISP_TOF_DCI_COMMAND_STATUS_SIZE] & 0x0F) != 0x0F) {
		ret = -EFAULT;
		goto exit;
	}

	p_buff = tof_data->rw_buff + XRISP_TOF_UI_DUMMY_BYTES;
	memcpy(&header, p_buff, sizeof(header));
	if (header != XRISP_TOF_MAP_VERSION_BH) {
		ret = -EFAULT;
		goto exit;
	}
	p_buff += 4;
	memcpy(&map_major, p_buff, 2);
	p_buff += 2;
	memcpy(&map_minor, p_buff, 2);
	if ((map_major != XRISP_TOF_MAP_VERSION_MAJOR) || (map_minor != XRISP_TOF_MAP_VERSION_MINOR)) {
		pr_err("Map version, major=%d, minor=%d.", map_major, map_minor);
		ret = -EFAULT;
		goto exit;
	}
	tof_data->map_version_match = true;

exit:
	return ret;
}

int tof_read_version(struct xrisp_tof_data *tof_data)
{
	int ret = 0;
	uint8_t *p_buff = NULL;
	uint32_t fw_version_bh = XRISP_TOF_FW_VERSION_BH;
	uint32_t map_version_bh = XRISP_TOF_MAP_VERSION_BH;
	uint32_t patch_version_bh[3] = {XRISP_TOF_PATCH_VERSION_BH,
		XRISP_TOF_TCPM_0_PAGE_BH, XRISP_TOF_TCPM_0_TCPM_PATCH_VERSION_BH};

	if (!tof_data->map_version_match) {
		ret = -EFAULT;
		goto exit;
	}

	tof_data->rw_buff_count = 0;
	memcpy(&tof_data->rw_buff[tof_data->rw_buff_count], &fw_version_bh, 4);
	tof_data->rw_buff_count += 4;
	ret = execute_command(tof_data, XRISP_TOF_DCI_CMD_ID_GET_PARMS);
	if (ret)
		goto exit;

	p_buff = tof_data->rw_buff + XRISP_TOF_UI_DUMMY_BYTES;
	if ((p_buff[12] & 0x0F) != 0x0F) {
		ret = -EFAULT;
		goto exit;
	}
	if (*((uint32_t *)p_buff) != XRISP_TOF_FW_VERSION_BH) {
		ret = -EFAULT;
		goto exit;
	}
	p_buff += 4;
	tof_data->version.firmware.revision = *((uint16_t *)p_buff);
	p_buff += 2;
	tof_data->version.firmware.build = *((uint16_t *)p_buff);
	p_buff += 2;
	tof_data->version.firmware.minor = *((uint16_t *)p_buff);
	p_buff += 2;
	tof_data->version.firmware.major = *((uint16_t *)p_buff);
	pr_info("firmware version: %u.%u.%u.%u", tof_data->version.firmware.major,
		tof_data->version.firmware.minor, tof_data->version.firmware.build,
		tof_data->version.firmware.revision);

	p_buff = tof_data->rw_buff + XRISP_TOF_UI_DUMMY_BYTES;
	tof_data->rw_buff_count = 0;
	memcpy(&tof_data->rw_buff[tof_data->rw_buff_count], &map_version_bh, 4);
	tof_data->rw_buff_count += 4;
	for (int i = 0; i < 3; i++) {
		memcpy(&tof_data->rw_buff[tof_data->rw_buff_count], patch_version_bh + i, 4);
		tof_data->rw_buff_count += 4;
	}
	ret = execute_command(tof_data, XRISP_TOF_DCI_CMD_ID_GET_PARMS);
	if (ret)
		goto exit;

	if (*((uint32_t *)p_buff) != XRISP_TOF_MAP_VERSION_BH) {
		ret = -EFAULT;
		goto exit;
	}
	p_buff += 4;

	if ((*((uint16_t *)p_buff) != XRISP_TOF_MAP_VERSION_MAJOR) ||
		(*(uint16_t *)(p_buff + 2) != XRISP_TOF_MAP_VERSION_MINOR)) {
		pr_err("Map version, major=%d, minor=%d.",
		*((uint16_t *)p_buff), *(uint16_t *)(p_buff + 2));
		ret = -EFAULT;
		goto exit;
	}

	p_buff = tof_data->rw_buff + XRISP_TOF_UI_DUMMY_BYTES;
	if ((p_buff[28] & 0x0F) != 0x0F) {
		ret = -EFAULT;
		goto exit;
	}
	p_buff += 8;
	if (*((uint32_t *)p_buff) != XRISP_TOF_PATCH_VERSION_BH) {
		ret = -EFAULT;
		goto exit;
	}
	p_buff += 4;
	tof_data->version.patch.patch_major = *((uint16_t *)p_buff);
	tof_data->version.patch.patch_minor = *(uint16_t *)(p_buff + 2);
	p_buff += 8;
	if (*((uint32_t *)p_buff) != XRISP_TOF_TCPM_0_TCPM_PATCH_VERSION_BH) {
		ret = -EFAULT;
		goto exit;
	}
	p_buff += 4;
	tof_data->version.patch.tcpm_major = *((uint16_t *)p_buff);
	tof_data->version.patch.tcpm_minor = *(uint16_t *)(p_buff + 2);
	pr_info("Patch version:%u.%u, %u.%u", tof_data->version.patch.patch_major,
		tof_data->version.patch.patch_minor, tof_data->version.patch.tcpm_major,
		tof_data->version.patch.tcpm_minor);

	tof_data->version.patch.major = 2;
	tof_data->version.patch.minor = 1;
	tof_data->version.patch.build = 0;
	tof_data->version.patch.revision = 0;

	tof_data->version.driver.major = XRISP_TOF_DRIVER_VER_MAJOR;
	tof_data->version.driver.minor = XRISP_TOF_DRIVER_VER_MINOR;
	tof_data->version.driver.build = XRISP_TOF_DRIVER_VER_BUILD;
	tof_data->version.driver.major = XRISP_TOF_DRIVER_VER_REVISION;

exit:
	return ret;
}

int start_range(struct xrisp_tof_data *tof_data)
{
	int ret = 0;
	uint16_t start_addr = 0;
	uint16_t offset_bytes = 0;
	uint16_t size_bytes = 0;
	uint32_t range_data_bh = 0x544400c0;
	uint8_t *p_buff = tof_data->rw_buff + XRISP_TOF_UI_DUMMY_BYTES;

	if (!tof_data->map_version_match) {
		ret = -EFAULT;
		goto exit;
	}

	tof_data->rw_buff_count = 0;
	ret = execute_command(tof_data, XRISP_TOF_DCI_CMD_ID_START_RANGE);
	if (ret)
		goto exit;

	if (((p_buff[16] & 0x0F) != 0x0F) || (*((uint32_t *)p_buff) != range_data_bh)) {
		ret = -EFAULT;
		goto exit;
	}
	p_buff += 10;
	offset_bytes = *(uint16_t *)p_buff;
	size_bytes = *(uint16_t *)(p_buff + 2);
	start_addr = *(uint16_t *)(p_buff + 4);
	if (size_bytes == 0) {
		ret = -EFAULT;
		goto exit;
	}

	tof_data->range_data_addr.start_addr = start_addr;
	tof_data->range_data_addr.offset_bytes = offset_bytes + 4;
	tof_data->range_data_addr.size_bytes = size_bytes - offset_bytes - 4;
	pr_info("start range successfully, start_addr=0x%x, offset_bytes=%d, size_bytes=%d",
		tof_data->range_data_addr.start_addr,
		tof_data->range_data_addr.offset_bytes,
		tof_data->range_data_addr.size_bytes);
	tof_data->stream_count = 0xFF;
	tof_data->ranging = true;

exit:
	return ret;
}

int stop_range(struct xrisp_tof_data *tof_data)
{
	int ret = 0;

	if (!tof_data->map_version_match) {
		ret = -EFAULT;
		goto exit;
	}
	tof_data->rw_buff_count = 0;
	ret = execute_command(tof_data, XRISP_TOF_DCI_CMD_ID_STOP_RANGE);
	if (ret)
		goto exit;
	tof_data->ranging = false;
	pr_info("stop range successfully.");

exit:
	return ret;
}

int read_range_data(struct xrisp_tof_data *tof_data, uint32_t size)
{
	int ret = 0;
	uint8_t last_stream = tof_data->stream_count;
	uint8_t *p_buff = NULL;
	uint16_t reg_addr = tof_data->range_data_addr.start_addr - 4;

	tof_data->rw_buff_count = 0;
	ret = tof_read_block(tof_data, reg_addr, tof_data->rw_buff, size);
	if (ret)
		goto exit;

	tof_data->rw_buff_count = size;
	ret = dci_byte_swap_order(tof_data->rw_buff, tof_data->rw_buff_count);
	if (ret)
		goto exit;
	// for(int i = 0; i < tof_data->rw_buff_count; i++)
	//     pr_info("rw_buff[%d]=0x%x.", i, tof_data->rw_buff[i]);

	p_buff = tof_data->rw_buff + 4;
	tof_data->firmware.mcu_reg0.bytes = *(p_buff);
	tof_data->firmware.mcu_reg1.bytes = *(p_buff + 1);
	tof_data->device_status = *(p_buff + 2);
	tof_data->stream_count = *(p_buff + 3);

	if (tof_data->firmware.mcu_reg0.mcu_hw_trap_flag ||
		tof_data->firmware.mcu_reg0.mcu_error_flag) {
		pr_err("device mcu error.");
		ret = -EFAULT;
		goto reset_stream;
	}
	if (tof_data->firmware.mcu_reg1.mcu_cp_collapse_flag) {
		pr_err("too high ambient warning.");
		tof_data->stream_count = 0xFF;
		ret = -EFAULT;
		goto exit;
	}
	if ((tof_data->stream_count == last_stream) ||
		(tof_data->firmware.mcu_reg0.mcu_ui_range_data_present == 0)) {
		pr_err("no new range data.");
		ret = -EFAULT;
	}

reset_stream:
	if (size == 8)
		tof_data->stream_count = last_stream;
exit:
	return ret;
}

int decode_raw_data(struct xrisp_tof_data *tof_data, uint8_t *buff,
	uint32_t buff_size, bool is_range_data)
{
	int ret = 0;
	uint32_t count = 0;
	uint16_t page_index = 0;
	union dci_union_block_header header = {0};

	do {
		header.bytes = *(uint32_t *)(buff + count);

		if ((header.type > 0) && (header.type < 0x0D))
			header.size *= header.type;
		else if (header.type >= 0x0D)
			header.size = 0;
		if (header.type == 0x0F)
			break;

		if ((header.type == 0x0D) || (header.type == 0x0E)) {
			if ((!is_range_data) && (header.idx > 0)) {
				ret = -EFAULT;
				goto exit;
			}
			count += 4;
			continue;
		}
		if (header.type == 0x0C) {
			page_index = header.idx;
			count += 4;
			continue;
		}
		count += 4;

		if (page_index == 0) {
			switch (header.idx) {
			case 0xB4A4:
				if (header.size > sizeof(tof_data->calib_data.xtalk_grid) ||
				    count + header.size > buff_size) {
					ret = -EINVAL;
					break;
				}
				memcpy(&tof_data->calib_data.xtalk_grid, buff + count, header.size);
				break;
			case 0xB9D8:
				if (header.size > sizeof(tof_data->calib_data.xtalk_shape) ||
				    count + header.size > buff_size) {
					ret = -EINVAL;
					break;
				}
				memcpy(&tof_data->calib_data.xtalk_shape, buff + count, header.size);
				break;
			default:
				pr_warn("header.idx=0x%x will be skipped.", header.idx);
				break;
			}
			if (ret != 0)
				goto exit;
		} else if (page_index == 1) {
			switch (header.idx) {
			case 0x0008:
				if (header.size > sizeof(tof_data->range_data.meta) ||
				    count + header.size > buff_size) {
					ret = -EINVAL;
					break;
				}
				memcpy(&tof_data->range_data.meta, buff + count, header.size);
				break;
			case 0x0014:
				if (header.size > sizeof(tof_data->range_data.common) ||
				    count + header.size > buff_size) {
					ret = -EINVAL;
					break;
				}
				memcpy(&tof_data->range_data.common, buff + count, header.size);
				break;
			case 0x0028:
				if (header.size > sizeof(tof_data->range_data.ambient_rate) ||
				    count + header.size > buff_size) {
					ret = -EINVAL;
					break;
				}
				memcpy(&tof_data->range_data.ambient_rate, buff + count, header.size);
				break;
			case 0x0424:
				if (header.size > sizeof(tof_data->range_data.peak_rate) ||
				    count + header.size > buff_size) {
					ret = -EINVAL;
					break;
				}
				memcpy(&tof_data->range_data.peak_rate, buff + count, header.size);
				break;
			case 0x1304:
				if (header.size > sizeof(tof_data->range_data.sigma_mm) ||
				    count + header.size > buff_size) {
					ret = -EINVAL;
					break;
				}
				memcpy(&tof_data->range_data.sigma_mm, buff + count, header.size);
				break;
			case 0x1524:
				if (header.size > sizeof(tof_data->range_data.mean_mm) ||
				    count + header.size > buff_size) {
					ret = -EINVAL;
					break;
				}
				memcpy(&tof_data->range_data.mean_mm, buff + count, header.size);
				break;
			case 0x1b84:
				if (header.size > sizeof(tof_data->range_data.min_delta) ||
				    count + header.size > buff_size) {
					ret = -EINVAL;
					break;
				}
				memcpy(&tof_data->range_data.min_delta, buff + count, header.size);
				break;
			case 0x1c94:
				if (header.size > sizeof(tof_data->range_data.max_delta) ||
				    count + header.size > buff_size) {
					ret = -EINVAL;
					break;
				}
				memcpy(&tof_data->range_data.max_delta, buff + count, header.size);
				break;
			case 0x1da4:
				if (header.size > sizeof(tof_data->range_data.reflectance) ||
				    count + header.size > buff_size) {
					ret = -EINVAL;
					break;
				}
				memcpy(&tof_data->range_data.reflectance, buff + count, header.size);
				break;
			case 0x292c:
				if (header.size > sizeof(tof_data->range_data.glass_detect) ||
				    count + header.size > buff_size) {
					ret = -EINVAL;
					break;
				}
				memcpy(&tof_data->range_data.glass_detect, buff + count, header.size);
				break;
			case 0x29b8:
				if (header.size > sizeof(tof_data->range_data.distance) ||
				    count + header.size > buff_size) {
					ret = -EINVAL;
					break;
				}
				memcpy(&tof_data->range_data.distance, buff + count, header.size);
				break;
			default:
				pr_warn("header.idx=0x%x will be skipped.", header.idx);
				break;
			}
			if (ret != 0)
				goto exit;
		}

		count += header.size;
	} while (count < buff_size);

	if (header.type != 0x0F)
		ret = -EFAULT;

exit:
	return ret;
}


