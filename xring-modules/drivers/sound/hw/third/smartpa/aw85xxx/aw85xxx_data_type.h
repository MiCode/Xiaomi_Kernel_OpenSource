/* SPDX-License-Identifier: GPL-2.0
 * aw85xxx_data_type.h   aw85xxx codec driver
 *
 * Copyright (c) 2025 AWINIC Technology CO., LTD
 *
 * Author: Zhouhuidong <zhouhuidong@awinic.com>
 *
 * This program is free software; you can redistribute  it and/or modify it
 * under  the terms of  the GNU General  Public License as published by the
 * Free Software Foundation;  either version 2 of the  License, or (at your
 * option) any later version.
 */
#ifndef __AW85XXX_DATA_TYPE_H__
#define __AW85XXX_DATA_TYPE_H__

#include <linux/types.h>

#define PROJECT_NAME_MAX			(24)
#define CUSTOMER_NAME_MAX			(16)
#define CFG_VERSION_MAX				(4)
#define DEV_NAME_MAX				(16)
#define PROFILE_STR_MAX				(32)
#define AW_NAME_BUF_MAX				(50)
#define AW_DEV_CHECK_MAX			(10)
#define AW_DEV_DEFAULT_NUM			(0)
#define AW_START_RETRIES			(5)
#define AW_RETRIES					(5)
#define AW_REG_NONE					(0)
#define AW_MAX_CHANNEL				(4)
#define AW_DSP_ODD_NUM_BIT_TEST		(0x5555)

#define AW_GET_MASK(start, len) (((1 << (len)) - 1) << (start))
#define AW_GET_SIGN_MASK(len) (1 << ((len) - 1))

#define AW_GET_MIN_VALUE(value1, value2) ((value1) > (value2) ? (value2) : (value1))
#define AW_GET_MAX_VALUE(value1, value2) ((value1) > (value2) ? (value1) : (value2))

#define ACF_FILE_ID (0xa15f908)

#define AW_DEV_MARK_BASE (0x41)
typedef enum {
	AW_RECORD_SEC_DATA = 0,
	AW_RECOVERY_SEC_DATA = 1,
} backup_sec_t;

enum {
	AW_STREAM_CLOSE = 0,
	AW_STREAM_OPEN,
};

enum {
	AW_RENAME_DISABLE = 0,
	AW_RENAME_ENABLE,
};

enum {
	AW_SYNC_DISABLE = 0,
	AW_SYNC_ENABLE,
};

enum {
	AW_UPDATA_EN_DEF = 0x0,
	AW_UPDATA_EN_DSP_FW = 0x1,
	AW_UPDATA_EN_FORCE = 0x2,
};

enum {
	AW_DSP_CRC_ON = 0,
	AW_DSP_CRC_BYPASS = 1,
};

enum {
	AW_500_US = 500,
	AW_1000_US = 1000,
	AW_1500_US = 1500,
	AW_2000_US = 2000,
	AW_3000_US = 3000,
	AW_4000_US = 4000,
	AW_5000_US = 5000,
	AW_10000_US = 10000,
	AW_100000_US = 100000,
};

enum {
	AW_DSP_16_DATA = 16,
	AW_DSP_32_DATA = 32,
};

enum {
	AW_DEV_FW_LOAD_FAILED = 0,
	AW_DEV_FW_LOAD_OK,
};

enum {
	AW_DEV_PW_OFF = 0,
	AW_DEV_PW_ON,
};

enum {
	AW_SYNC_START = 0,
	AW_ASYNC_START,
};

enum {
	AW_DEV_DISABLE = 0,
	AW_DEV_ENABLE = 1,
};

enum {
	AW_DEV_SYSST_PLL_CHECK = 0,
	AW_DEV_SYSST_ST_CHECK = 1,
	AW_DEV_SYSST_ANA_CHECK = 2,
};

enum {
	AW_PW_DOWN = 0,
	AW_PW_UP,
};

enum {
	AW_FORCE_UPDATE_OFF = 0,
	AW_FORCE_UPDATE_ON,
};

enum {
	AW_PROFILE_WAIT = 0,
	AW_PROFILE_OK,
};

enum profile_data_type {
	AW_DATA_TYPE_REG = 0,
	AW_DATA_TYPE_DSP_CFG,
	AW_DATA_TYPE_DSP_FW,
	AW_DATA_TYPE_MAX,
};

enum {
	AW_DEV_TYPE_OK = 0,
	AW_DEV_TYPE_NONE = 1,
};

enum aw_pw_status {
	AW_PW_ENABLE_NONE = 0,	/* all OFF */
	AW_PW_ENABLE_A,		/* a ON, b OFF */
	AW_PW_ENABLE_B,		/* a OFF, b ON */
	AW_PW_ENABLE_A_B,	/* all ON */
};

enum aw_prof_type {
	AW_PROFILE_MUSIC = 0,
	AW_PROFILE_VOICE,
	AW_PROFILE_VOIP,
	AW_PROFILE_RINGTONE,
	AW_PROFILE_RINGTONE_HS,
	AW_PROFILE_LOWPOWER,
	AW_PROFILE_BYPASS,
	AW_PROFILE_MMI,
	AW_PROFILE_FM,
	AW_PROFILE_NOTIFICATION,
	AW_PROFILE_RECEIVER,
	AW_PROFILE_MAX,
};

enum aw_cfg_hdr_version {
	AW_CFG_HDR_VER_0_0_0_1 = 0x00000001,
	AW_CFG_HDR_VER_1_0_0_0 = 0x01000000,
};

enum aw_cfg_dde_type {
	AW_DEV_NONE_TYPE_ID = 0xFFFFFFFF,
	AW_DEV_TYPE_ID = 0x00000000,
	AW_SKT_TYPE_ID = 0x00000001,
	AW_DEV_DEFAULT_TYPE_ID = 0x00000002,
};

enum aw_sec_type {
	ACF_SEC_TYPE_REG = 0,
	ACF_SEC_TYPE_DSP,
	ACF_SEC_TYPE_DSP_CFG,
	ACF_SEC_TYPE_DSP_FW,
	ACF_SEC_TYPE_HDR_REG,
	ACF_SEC_TYPE_HDR_DSP_CFG,
	ACF_SEC_TYPE_HDR_DSP_FW,
	ACF_SEC_TYPE_MUTLBIN,
	ACF_SEC_TYPE_SKT_PROJECT,
	ACF_SEC_TYPE_DSP_PROJECT,
	ACF_SEC_TYPE_MONITOR,
	ACF_SEC_TYPE_MAX,
};

typedef enum {
	AW_GET_DEV_PARAMS = 0,
	AW_SET_DEV_PARAMS = 1,
} params_option_t;

typedef enum {
	AW_DEV_NONE_MSG = 0,
	AW_DEV_DSP_PARAMS,
	AW_DEV_HMUTE_PARAMS,
	AW_DEV_INT_PARAMS,
	AW_DEV_VOLUME_PARAMS,
	AW_DEV_FADE_STEP_PARAMS,
	AW_DEV_FADE_IN_TIME_PARAMS,
	AW_DEV_FADE_OUT_TIME_PARAMS,
	AW_DEV_CHANNEL_MODE_PARAMS,
	AW_DEV_CRC_FLAG_PARAMS,
	AW_DEV_SYSST_PARAMS,
	AW_DEV_CALI_RE_PARAMS,
	AW_DEV_BIN_RE_PARAMS,
	AW_DEV_TE_PARAMS,
	AW_DEV_HOLD_SPIN_PARAMS,
	AW_DEV_REALTIME_CRC_GET_PARAMS,
	AW_DEV_REALTIME_CRC_SET_PARAMS,
	AW_DEV_DSP_NOISE_GATE_PARAMS,
	AW_DEV_DSP_LOW_POWER_PARAMS,
	AW_DEV_PLL_PARAMS,
	AW_DEV_WDT_PARAMS,
	AW_DEV_INT_STATUS_PARAMS,
} dev_params_t;

struct aw_container {
	int len;
	uint8_t data[];
};

struct aw_cfg_hdr {
	uint32_t a_id;					/* acf file ID 0xa15f908 */
	char a_project[PROJECT_NAME_MAX];		/* project name */
	char a_custom[CUSTOMER_NAME_MAX];		/* custom name */
	char a_version[CFG_VERSION_MAX];		/* author update version */
	uint32_t a_author_id;				/* author id */
	uint32_t a_ddt_size;				/* sub section table entry size */
	uint32_t a_ddt_num;				/* sub section table entry num */
	uint32_t a_hdr_offset;				/* sub section table offset in file */
	uint32_t a_hdr_version;				/* sub section table version */
	uint32_t reserve[3];
};

struct aw_cfg_dde {
	uint32_t type;					/* DDE type id */
	char dev_name[DEV_NAME_MAX];
	uint16_t dev_index;				/* dev id */
	uint16_t dev_bus;				/* dev bus id */
	uint16_t dev_addr;				/* dev addr id */
	uint16_t dev_profile;				/* dev profile id */
	uint32_t data_type;				/* data type id */
	uint32_t data_size;
	uint32_t data_offset;
	uint32_t data_crc;
	uint32_t reserve[5];
};

struct aw_cfg_dde_v_1_0_0_0 {
	uint32_t type;					/* DDE type id */
	char dev_name[DEV_NAME_MAX];
	uint16_t dev_index;				/* dev id */
	uint16_t dev_bus;				/* dev bus id */
	uint16_t dev_addr;				/* dev addr id */
	uint16_t dev_profile;				/* dev profile id */
	uint32_t data_type;				/* data type id */
	uint32_t data_size;
	uint32_t data_offset;
	uint32_t data_crc;
	char dev_profile_str[PROFILE_STR_MAX];
	uint32_t chip_id;
	uint32_t reserve[4];
};

struct dsp_reg_header {
	uint32_t dsp_addr_offset;
	uint32_t dsp_reg_addr_num;
	uint32_t reserve;
};

struct aw_sec_data_desc {
	uint32_t cfg_type;
	uint32_t dsp_start_addr;
	uint32_t dsp_reg_ddr_num;
	struct dsp_reg_header *dsp_reg_header;
	uint32_t addr;
	uint32_t len;
	unsigned char *data;
	unsigned char crc_value[6];
	unsigned char reserve[2];
};

struct aw_prof_desc {
	uint32_t id;
	uint32_t prof_st;
	char *prf_str;
	uint32_t fw_ver;
	struct aw_sec_data_desc sec_desc[AW_DATA_TYPE_MAX];
};

struct aw_all_prof_info {
	struct aw_prof_desc prof_desc[AW_PROFILE_MAX];
};

struct aw_prof_info {
	int count;
	int prof_type;
	char **prof_name_list;
	struct aw_prof_desc *prof_desc;
};

struct aw_reg_fld {
	bool invalid;
	uint8_t data_type;
	uint32_t reg;
	uint32_t start;
	uint32_t len;
	uint32_t enable;
	uint32_t disable;
};

#endif
