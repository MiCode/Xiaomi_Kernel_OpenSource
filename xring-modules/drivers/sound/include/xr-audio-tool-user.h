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

#ifndef XR_AUDIO_TOOL_USER_H_
#define XR_AUDIO_TOOL_USER_H_
#define CALIBRATION_IOCTL_MAGIC 'C'

#define XR_GET_CALIBRATION		_IOWR(CALIBRATION_IOCTL_MAGIC, 222, void *)
#define XR_SET_CALIBRATION		_IOWR(CALIBRATION_IOCTL_MAGIC, 223, void *)
#define XR_SET_STATIC_CALIBRATION		_IOWR(CALIBRATION_IOCTL_MAGIC, 224, void *)
#define XR_GET_DEVICE_SND_TYPE			_IOWR(CALIBRATION_IOCTL_MAGIC, 228, void *)
#define XR_SET_CONFIG_INFO		_IOW(CALIBRATION_IOCTL_MAGIC, 229, void *)

#define TOOL_IOCTL_MAGIC 'a'

#define AUDIO_SET_CALIBRATION		_IOWR(TOOL_IOCTL_MAGIC, \
							223, void *)
#define AUDIO_GET_CALIBRATION		_IOWR(TOOL_IOCTL_MAGIC, \
							224, void *)
#define AUDIO_SET_DSP_LOG_PARAM		_IOWR(TOOL_IOCTL_MAGIC, \
							225, void *)
#define AUDIO_DUMP_DSP_LOG			_IOWR(TOOL_IOCTL_MAGIC, \
							226, void *)
#define AUDIO_SET_DSP_PCM_PARAM		_IOWR(TOOL_IOCTL_MAGIC, \
							227, void *)
#define AUDIO_DUMP_DSP_PCM			_IOWR(TOOL_IOCTL_MAGIC, \
							228, void *)
#define AUDIO_DEBUG_REG_READ_VALUE	_IOWR(TOOL_IOCTL_MAGIC, \
							229, void *)
#define AUDIO_DSP_UNCACHE_LOG		_IOWR(TOOL_IOCTL_MAGIC, \
							230, void *)
#define AUDIO_DEBUG_REG_WRITE_VALUE	_IOWR(TOOL_IOCTL_MAGIC, \
							231, void *)

enum cali_para_type {
	CALI_PARA_STATIC = 0,
	CALI_PARA_DYNAMIC = 1,
	CALI_PARA_MAX,
};

enum cali_para_pos_t {
	CALI_PARA_POS_STREAM0,
	CALI_PARA_POS_STREAM1,
	CALI_PARA_POS_DEVICE0,
	CALI_PARA_POS_DEVICE1,
	CALI_PARA_POS_MAX,
};

#define MAX_TOTAL_NODE (64)

struct xml_info_t {
	uint16_t type;   //cali_para_type
	uint8_t pos;   //cali_para_pos_t
	uint32_t size;
} __packed;

struct sceneParam {
	uint32_t stream;		//stream  id
	uint32_t port;
	bool audifFlag;
	int32_t update_flag;
} __packed;

struct SneceContent {
	struct sceneParam param;
	uint8_t crc[12];
	void *piplelineAddr;
	uint32_t pipelineSize;
};

struct dsp_log_dump_param_user {
	/* log level */
	uint8_t log_level;
	/* pord id */
	uint8_t log_port;
	/* core id */
	uint8_t core_id;
} __packed;

struct dsp_pcm_dump_param_user {
	uint32_t core_id;
	uint64_t point1;
	uint64_t point2;
	uint64_t point3;
	uint64_t point4;
} __packed;

#define TOPO_MAP_MAX (64)

struct scene_topo_map_item {
	/* pcm device id */
	uint32_t dev_id;
	/* 0: playback 1: capture */
	uint32_t strm_dir;
	/* topo id */
	uint32_t topo_id;
	/* scene local. 0: DSP0 1: DSP1 2: DSP0->1->0 */
	uint32_t sc_mode;
};

struct scene_topo_map {
	uint32_t total_num;
	struct scene_topo_map_item items[TOPO_MAP_MAX];
};

enum tool_type {
	TOOL_TYPE_PIPE_PARAM = 0,
	TOOL_TYPE_AUDIF_PARAM,
	TOOL_TYPE_REG,
	TOOL_TYPE_DUMP_LOG,
	TOOL_TYPE_DUMP_PCM,
	TOOL_TYPE_DUMP_UNCACHE,
	TOOL_TYPE_DYN_PARAM,
	TOOL_TYPE_TOPO_MAP_PARAM,
	TOOL_TYPE_MAX,
};

enum dsp_dump_type {
	DSP_DUMP_LOG = 1,
	DSP_DUMP_PCM,
	DSP_DUMP_REG,
	DSP_DUMP_CRASH_LOG,
};

struct aud_tool_header {
	int32_t size;
	int32_t version;
	/* enum cal_type */
	int32_t tool_type;
};

struct aud_tool_data {
	/* shared buffer size */
	int32_t tool_size;
	/* shared buffer handle */
	void *tool_data;
};

struct dsp_reg_read_info {
	uint32_t reg;
	uint32_t len;
	uint64_t user_addr;
};

struct dsp_reg_write_info {
	uint32_t reg;
	uint32_t value;
};

struct aud_tool_context {
	struct aud_tool_header tool_hdr;
	struct aud_tool_data tool_data;
};

#endif //_XR_AUDIO_TOOL_USER_H_
