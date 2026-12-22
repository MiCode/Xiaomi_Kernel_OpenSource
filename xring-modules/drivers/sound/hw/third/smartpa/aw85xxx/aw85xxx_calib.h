/* SPDX-License-Identifier: GPL-2.0
 * aw85xxx_calib.h
 *
 * Copyright (c) 2025 AWINIC Technology CO., LTD
 *
 *  Author: Bruce zhao <zhaolei@awinic.com>
 *
 * This program is free software; you can redistribute  it and/or modify it
 * under  the terms of  the GNU General  Public License as published by the
 * Free Software Foundation;  either version 2 of the  License, or (at your
 * option) any later version.
 */
#ifndef __AW85XXX_CALIBRATION_H__
#define __AW85XXX_CALIBRATION_H__

/*#define AW_CALI_STORE_EXAMPLE*/
#include "aw85xxx_data_type.h"

//#define AW_CALI_STORE_EXAMPLE

#define AW_ERRO_CALI_RE_VALUE (0)
#define AW_CALI_RE_DEFAULT_MIN (1000)
#define AW_CALI_RE_DEFAULT_MAX (40000)
#define AW_CALI_RE_MIN_EXECUTE_TIME_MS (1000)
#define AW_CALI_RE_DEFAULT_EXECUTE_TIME_MS (3000)
#define AW_CALI_READ_CNT_MAX (8)
#define AW_CALI_DATA_SUM_RM (2)
#define AW_DSP_RE_TO_SHOW_RE(re, shift) (((re) * (1000)) >> (shift))
#define AW_SHOW_RE_TO_DSP_RE(re, shift)  (((re) << shift) / (1000))

#define AW_ERRO_CALI_F0_VALUE (2600)
#define AW_CALI_F0_TIME (5000)
#define F0_READ_CNT_MAX (5)

#define MSGS_SIZE (512)
#define RESERVED_SIZE (252)
#define AW_GET_IV_CNT_MAX (6)
#define AW_DEV_CH_MAX	(16)
#define AW_DEV_RE_RANGE	(RE_RANGE_NUM * AW_DEV_CH_MAX)

enum {
	CALI_RESULT_NONE = 0,
	CALI_RESULT_NORMAL = 1,
	CALI_RESULT_ERROR = -1,
};

enum {
	CALI_OPS_HMUTE = 0X0001,
	CALI_OPS_NOISE = 0X0002,
};

enum {
	CALI_TYPE_RE = 0,
	CALI_TYPE_F0,
};

enum{
	AW_GET_RE_FROM_BIN = 0,
	AW_GET_RE_FROM_PA,
};

enum {
	GET_RE_TYPE = 0,
	GET_F0_TYPE,
	GET_Q_TYPE,
};

enum {
	AW_CALI_CMD_RE = 0,
	AW_CALI_CMD_F0,
	AW_CALI_CMD_RE_F0,
	AW_CALI_CMD_F0_Q,
	AW_CALI_CMD_RE_F0_Q,
};

enum {
	CALI_STR_NONE = 0,
	CALI_STR_CALI_RE_F0,
	CALI_STR_CALI_RE,
	CALI_STR_CALI_F0,
	CALI_STR_SET_RE,
	CALI_STR_SHOW_RE,		/*show cali_re*/
	CALI_STR_SHOW_R0,		/*show real r0*/
	CALI_STR_SHOW_CALI_F0,		/*GET DEV CALI_F0*/
	CALI_STR_SHOW_F0,		/*SHOW REAL F0*/
	CALI_STR_SHOW_TE,
	CALI_STR_DEV_SEL,		/*switch device*/
	CALI_STR_VER,
	CALI_STR_SHOW_RE_RANGE,
	CALI_STR_MAX,
};

enum {
	RE_MIN_FLAG = 0,
	RE_MAX_FLAG = 1,
	RE_RANGE_NUM = 2,
};

struct re_data {
	uint32_t re_range[2];
};

#define AW_IOCTL_MAGIC				'a'

#define AW_IOCTL_GET_F0				_IOWR(AW_IOCTL_MAGIC, 5, int32_t)
#define AW_IOCTL_SET_CALI_RE			_IOWR(AW_IOCTL_MAGIC, 6, int32_t)

#define AW_IOCTL_GET_RE				_IOWR(AW_IOCTL_MAGIC, 17, int32_t)
#define AW_IOCTL_GET_CALI_F0			_IOWR(AW_IOCTL_MAGIC, 18, int32_t)
#define AW_IOCTL_GET_REAL_R0			_IOWR(AW_IOCTL_MAGIC, 19, int32_t)
#define AW_IOCTL_GET_TE				_IOWR(AW_IOCTL_MAGIC, 20, int32_t)
#define AW_IOCTL_GET_RE_RANGE			_IOWR(AW_IOCTL_MAGIC, 21, struct re_data)

struct aw_re_desc {
	uint32_t high_reg;
	uint32_t low_reg;
	uint32_t shift;
	uint32_t re_min;
	uint32_t re_max;
};

struct aw_dsp_vol_desc {
	uint32_t reg;
	uint32_t mute_st;
	uint32_t noise_st;
	uint32_t mask;
	uint32_t original_vol;
};

struct aw_dsm_zth_desc {
	uint32_t reg;
	uint32_t mask;
	uint32_t reset;
	uint32_t original_val;
};

struct aw_cali_desc {
	bool available;
	bool enabled;
	bool status;
	bool running;
	bool check_enabled;
	int8_t cali_result;

	uint32_t cali_re;	/*cali value*/
	uint32_t f0;
	uint32_t q;

	struct aw_reg_fld re_switch;
	struct aw_reg_fld f0_switch;
	struct aw_reg_fld noise_switch;
	struct aw_reg_fld f0_desc;
	struct aw_reg_fld q_desc;
	struct aw_reg_fld dsp_re_desc;
	struct aw_reg_fld r0_desc;
	struct aw_reg_fld iv_desc;
	struct aw_reg_fld spkr_temp_desc;
	struct aw_re_desc re_desc;
	struct aw_dsp_vol_desc dsp_vol_desc;
	struct aw_dsm_zth_desc dsm_zth_desc;
};

void aw85xxx_cali_init(struct aw_cali_desc *cali_desc);
void aw85xxx_cali_deinit(struct aw_cali_desc *cali_desc);
int aw85xxx_cali_set_cali_re(struct aw_cali_desc *cali_desc);
int aw85xxx_cali_get_cali_re(struct aw_cali_desc *cali_desc, uint32_t *re, uint32_t type);
int aw85xxx_cali_get_te(struct aw_cali_desc *cali_desc, int32_t *te);
bool aw85xxx_cali_check_result(struct aw_cali_desc *cali_desc);
bool aw85xxx_cali_get_cali_status(struct aw_cali_desc *cali_desc);
#endif
