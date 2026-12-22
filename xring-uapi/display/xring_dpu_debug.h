/* SPDX-License-Identifier: GPL-2.0 */
/*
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

#ifndef __XRING_DPU_DEBUG_H__
#define __XRING_DPU_DEBUG_H__

enum dpu_debug_ctrl_mode {
	DPU_DEBUG_CTRL_MODE_SET = 0,
	DPU_DEBUG_CTRL_MODE_GET,
	DPU_DEBUG_CTRL_MODE_MAX,
};

enum dpu_debug_cfg_type {
	DPU_DEBUG_CFG_DRM_DEBUG_MASK = 0,
	DPU_DEBUG_CFG_MSG_LEVEL,
	DPU_DEBUG_CFG_MSG_CATEGORY,
	DPU_DEBUG_CFG_TPG_CTRL,
	DPU_DEBUG_CFG_TPG_PARAM,
	DPU_DEBUG_CFG_CMD_WAIT_DATA_EN,
	DPU_DEBUG_CFG_POSTPQ_DEBUG,
	DPU_DEBUG_CFG_MDR_EN,
	DPU_DEBUG_CFG_DEBUG_FENCE_TIMELINE,
	DPU_DEBUG_CFG_ENABLE_BASIC_DFX,
	DPU_DEBUG_CFG_FRAME_TIMEOUT_MS,
	DPU_DEBUG_CFG_CRC_TEST_ENABLE,
	DPU_DEBUG_CFG_FR_CRC_ENABLE,
	DPU_DEBUG_CFG_OUTCTRL_DEBUG,
	DPU_DEBUGFS_LP_CTRL,
	DPU_BIGDATA_IDLE_COUNT,
	DPU_BIGDATA_ERROR_COUNT,
	DPU_BIGDATA_ACQUIRE_FENCE_TMO_COUNT,
	DPU_DEBUG_CFG_TYPE_MAX,
};

/**
 * struct dpu_debug_cfg - control the configuration of dpu debug
 * @type: dpu_debug_cfg_type value
 * @mode: DPU_DEBUG_CTRL_MODE_SET - user set to kernl
 *        DPU_DEBUG_CTRL_MODE_GET - user get from kernel
 * @values: the detailed set/read values
 */
#define DPU_DEBUG_VALUE_MAX 10
struct dpu_debug_ctrl_cfg {
	__u16 type;
	__u16 mode;
	__u64 values;
};

#define DRM_DPU_DEBUG_CTRL             0x4

#define DRM_IOCTL_DPU_DEBUG_CTRL DRM_IOW((DRM_COMMAND_BASE + \
		DRM_DPU_DEBUG_CTRL), struct dpu_debug_ctrl_cfg)
#endif
