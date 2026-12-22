/* SPDX-License-Identifier: GPL-2.0-only
 *
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#ifndef AUDIO_CALIBRATION_CAR_H_
#define AUDIO_CALIBRATION_CAR_H_

#define MAX_CMD_PARAM_NUM  12

enum c1_static_mode {
	LOAD_PARAM,
	UPDT_PARAM,
	SET_STATIC_MAX,
};

enum c1_dynamic_mode {
	SET_VOL,
	SET_MUTE,
	SET_WORKMODE,
	SET_DUMP,
	SET_BYPASS,
	SET_DYNAMIC_MAX,
};

struct c1_xml_info {
	uint16_t type;    //0:C1_STATIC_MODE 1:C1_DYNAMIC_MODE
	uint16_t mode;    //
	uint32_t num;     //num <= MAX_CMD_PARAM_NUM
} __packed;

struct c1_xml_param {
	uint32_t topo_num;
	uint64_t para_addr;//addr
	uint32_t para_len;
	uint32_t resv;
} __packed;

struct c1_dynm_param {
	uint32_t topo_id;
	uint64_t addr;
	uint32_t length;
	uint32_t resv1;
} __packed;

struct c1_update_param {
	uint32_t topo_id;
	uint64_t offset; //addr
	uint32_t resv;
	uint32_t resv1;
} __packed;

union c1_topo_para {
	struct c1_xml_param xml;
	struct c1_update_param updt_xml;
	struct c1_dynm_param dy_para;
};

struct c1_cal_param_info {
	struct c1_xml_info info;
	union c1_topo_para para_info[MAX_CMD_PARAM_NUM];
} __packed;


#endif //_AUDIO_CALIBRATION_CAR_H_
