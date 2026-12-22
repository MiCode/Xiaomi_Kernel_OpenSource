/* SPDX-License-Identifier: GPL-2.0-or-later */

#ifndef __CPNV_INTERFACE_H__
#define __CPNV_INTERFACE_H__

#define CPNV_MIN_FREQ_DELTA 38400
#define CPNV_MAX_PROFILE_NUM 50
#define CPNV_MAGIC 'c'

enum {
	CPNV_DEVICE_TYPE_NONE = 0,

	CPNV_DEVICE_TYPE_GPU,
	CPNV_DEVICE_TYPE_CPU_CLUSTER0,
	CPNV_DEVICE_TYPE_CPU_CLUSTER1,
	CPNV_DEVICE_TYPE_CPU_CLUSTER2,
	CPNV_DEVICE_TYPE_CPU_CLUSTER3,
	CPNV_DEVICE_TYPE_MAX
};

enum {
	CPNV_FREQ_TYPE_NORMAL = 0,
	CPNV_FREQ_TYPE_MODIFY,
	CPNV_FREQ_TYPE_ADDED,
	CPNV_FREQ_TYPE_TURBO
};

#define CPNV_CMD(idx)			_IO(CPNV_MAGIC, idx)
#define CPNV_R_CMD(idx, struct)		_IOR(CPNV_MAGIC, idx, struct)
#define CPNV_W_CMD(idx, struct)		_IOW(CPNV_MAGIC, idx, struct)
#define CPNV_RW_CMD(idx, struct)	_IOWR(CPNV_MAGIC, idx, struct)

struct device_profile {
	uint32_t freq;
	uint16_t voltage;
	uint16_t type;
};

struct cpnv_profile_info {
	uint32_t device_type;
	uint32_t profile_cnt;
	struct device_profile profile[CPNV_MAX_PROFILE_NUM];
};

struct cpnv_freq_info {
	uint32_t device_type;
	uint32_t freq_cnt;
	uint32_t freq[CPNV_MAX_PROFILE_NUM];
};

struct cpnv_freq_request {
	uint32_t device_type;
	uint32_t freq;
	uint32_t request;
};

struct cpnv_freq_range {
	uint32_t device_type;
	uint32_t min_freq;
	uint32_t max_freq;
};

struct cpnv_device_list {
	uint32_t device_cnt;
	uint32_t device_list[CPNV_DEVICE_TYPE_MAX];
};

struct device_profile_offset {
	uint32_t freq;
	int16_t voltage_offset;
	uint16_t type;
};

struct cpnv_profile_info_offset {
	uint32_t device_type;
	uint32_t profile_cnt;
	struct device_profile_offset profile[CPNV_MAX_PROFILE_NUM];
};

struct cpnv_freq_request_offset {
	uint32_t device_type;
	uint32_t freq;
	int32_t request_offset;
};

typedef int cpnv_test_info;

enum {
	CPNV_GET_AVAILABLE_FREQS = 0,
	CPNV_GET_AVAILABLE_PROFILES,
	CPNV_GET_MAX_VOLTAGE,
	CPNV_GET_MIN_VOLTAGE,
	CPNV_GET_NEXT_FREQ,
	CPNV_GET_PREV_FREQ,
	CPNV_ADD_PROFILE,
	CPNV_UPDATE_PROFILE,
	CPNV_RESET_PROFILES,
	CPNV_RESET_PROFILE,
	CPNV_GET_AVALIABLE_FREQ_RANGE,
	CPNV_TEST_INFO,
	CPNV_DEVICE_LIST,
	CPNV_UPDATE_PROFILE_OFFSET,
	CPNV_ADD_PROFILE_OFFSET,
	CPNV_GET_MAX_VOLT_OFFSET,
	CPNV_GET_MIN_VOLT_OFFSET,
	CPNV_GET_AVAILABLE_PROFILES_OFFSET,
	CPNV_NEED_REBOOT,
	CPNV_MODIFY_DIY_FREQ,
	CPNV_MAX_NR
};

#define CMD_CPNV_GET_AVAILABLE_FREQS		CPNV_RW_CMD(CPNV_GET_AVAILABLE_FREQS, struct cpnv_freq_info)
#define CMD_CPNV_GET_AVAILABLE_PROFILES		CPNV_RW_CMD(CPNV_GET_AVAILABLE_PROFILES, struct cpnv_profile_info)
#define CMD_CPNV_GET_MAX_VOLTAGE		CPNV_RW_CMD(CPNV_GET_MAX_VOLTAGE, struct cpnv_freq_request)
#define CMD_CPNV_GET_MIN_VOLTAGE		CPNV_RW_CMD(CPNV_GET_MIN_VOLTAGE, struct cpnv_freq_request)
#define CMD_CPNV_GET_NEXT_FREQ			CPNV_RW_CMD(CPNV_GET_NEXT_FREQ, struct cpnv_freq_request)
#define CMD_CPNV_GET_PREV_FREQ			CPNV_RW_CMD(CPNV_GET_PREV_FREQ, struct cpnv_freq_request)
#define CMD_CPNV_ADD_PROFILE			CPNV_RW_CMD(CPNV_ADD_PROFILE, struct cpnv_freq_request)
#define CMD_CPNV_UPDATE_PROFILE			CPNV_RW_CMD(CPNV_UPDATE_PROFILE, struct cpnv_freq_request)
#define CMD_CPNV_RESET_PROFILES			CPNV_CMD(CPNV_RESET_PROFILES)
#define CMD_CPNV_RESET_PROFILE			CPNV_RW_CMD(CPNV_RESET_PROFILE, struct cpnv_freq_request)
#define CMD_CPNV_GET_AVALIABLE_FREQ_RANGE	CPNV_RW_CMD(CPNV_GET_AVALIABLE_FREQ_RANGE, struct cpnv_freq_range)
#define CMD_CPNV_TEST_INFO			CPNV_R_CMD(CPNV_TEST_INFO, cpnv_test_info)
#define CMD_CPNV_DEVICE_LIST			CPNV_R_CMD(CPNV_DEVICE_LIST, struct cpnv_device_list)

#define CMD_CPNV_UPDATE_PROFILE_OFFSET		CPNV_RW_CMD(CPNV_UPDATE_PROFILE_OFFSET, struct cpnv_freq_request_offset)
#define CMD_CPNV_ADD_PROFILE_OFFSET		CPNV_RW_CMD(CPNV_ADD_PROFILE_OFFSET, struct cpnv_freq_request_offset)
#define CMD_CPNV_GET_MAX_VOLTAGE_OFFSET		CPNV_RW_CMD(CPNV_GET_MAX_VOLT_OFFSET, struct cpnv_freq_request_offset)
#define CMD_CPNV_GET_MIN_VOLTAGE_OFFSET		CPNV_RW_CMD(CPNV_GET_MIN_VOLT_OFFSET, struct cpnv_freq_request_offset)
#define CMD_CPNV_GET_AVAILABLE_PROFILES_OFFSET	CPNV_RW_CMD(CPNV_GET_AVAILABLE_PROFILES_OFFSET, struct cpnv_profile_info_offset)
#define CMD_CPNV_NEED_REBOOT			CPNV_R_CMD(CPNV_NEED_REBOOT, uint8_t)
#define CMD_CPNV_MODIFY_DIY_FREQ		CPNV_W_CMD(CPNV_MODIFY_DIY_FREQ, struct cpnv_freq_request)

#endif
