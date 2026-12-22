/* SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note */

#ifndef __AOC_AP_SH_H__
#define __AOC_AP_SH_H__

#if defined(_LINUX) || defined(__linux__)
#include <linux/stddef.h>
#include <linux/types.h>
#else
#include <stddef.h>
#endif

enum aoc_isp_event_type_e {
	AP_EVT_DUMP = 0,
	AP_EVT_IMPORT,
	AP_EVT_SCREEN_ON,
	AP_EVT_SCREEN_OFF,
	AP_EVT_GET_CAM,
	AP_EVT_PUT_CAM,
	AP_EVT_MODEL_INIT,
	AP_EVT_DEBUG_AON,
	AP_EVT_DEBUG_ISP,
	AP_EVT_DEBUG_NPU,
	AP_EVT_UPDATE,
	AP_EVT_BUTT,
};

enum aoc_isp_cam_type_e {
	AOC_CAM_TYPE_REAR = 0,
	AOC_CAM_TYPE_FRONT,
	AOC_CAM_TYPE_MAX,
};

struct aoc_update {
	uint32_t type;
	uint32_t cmd_id;
	uint32_t attr;
};

struct aoc_sensor_event {
	uint32_t type;
	uint32_t cam_type;
	uint32_t len;
	union {
		uint32_t dump_type;
		uint32_t import_type;
		uint32_t debug_data;
		uint8_t  data[0];
	};
};

enum aoc_cam_power_status {
	AOC_CAM_POWER_IDLE = 0,
	AOC_CAM_POWER_AP_CAM,
	AOC_CAM_POWER_SH_AOC,
	AOC_CAM_POWER_AP_AOC,
};

enum aoc_isp_pw_type_e {
	AOC_CAM_POWER_ON = 1,
	AOC_CAM_POWER_OFF,
	AOC_CAM_POWER_ON_ACK,
	AOC_CAM_POWER_OFF_ACK,
	AOC_CAM_POWER_MAX,
};

enum aoc_isp_result_e {
	AOC_ISP_SUCCESS = 0x22,
	AOC_ISP_FAIL,
};

struct aoc_isp_pw_request {
	uint32_t counter;
	uint32_t power_type;
	uint32_t cam_id;
};

struct aoc_isp_pw_ack {
	uint32_t counter;
	uint32_t power_type;
	uint32_t cam_id;
	uint32_t result;
};

struct sensor_virtual_aoc_feature_s
{
	uint64_t time;
	uint32_t aoc_type;
	int      data[14];
};

struct import_header_info {
	uint64_t addr;
	uint32_t img_count;
	uint32_t width;
	uint32_t height;
	uint32_t cam_id;
};

#endif
