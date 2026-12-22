// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2023-2023 XRing Technologies Co., Ltd.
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

#ifndef _DPU_LOG_H_
#define _DPU_LOG_H_

#include "osal.h"

extern uint32_t g_dpu_msg_level;
extern uint32_t g_dpu_msg_category;

enum {
	DPU_LOG_LVL_ERR = 0,
	DPU_LOG_LVL_WARNING,
	DPU_LOG_LVL_INFO,
	DPU_LOG_LVL_DEBUG,
	DPU_LOG_LVL_MAX,
};

enum dpu_debug_category {
	DPU_BASE =        BIT(0),   /* used for dpu core log */
	DPU_CPU_REG =     BIT(1),   /* used for dpu cpu config register dump */
	DPU_CMDLIST =     BIT(2),   /* used in dpu cmdlist code */
	DPU_DSI =         BIT(3),   /* used in dpu dsi code */
	DPU_DP =          BIT(4),   /* used in dpu dp code */
	DPU_INT =         BIT(5),  /* used in dpu interrupt core */
};

#define DPU_EFI_DEBUG EFI_D_INFO

#define _DPU_DEBUG(EfiD, Expression, ...) DEBUG((EfiD, Expression, ##__VA_ARGS__))
#define DPU_ERROR(msg, ...) _DPU_DEBUG (EFI_D_ERROR, "LITEXDM [E][%a:%d]"msg"", __FUNCTION__, __LINE__, ##__VA_ARGS__)
#define DPU_WARN(msg, ...) _DPU_DEBUG (EFI_D_ERROR, "LITEXDM [W][%a:%d]"msg"", __FUNCTION__, __LINE__, ##__VA_ARGS__)
#define DPU_INFO(msg, ...) _DPU_DEBUG (EFI_D_XRINFO, "LITEXDM [I][%a:%d]"msg"", __FUNCTION__, __LINE__, ##__VA_ARGS__)
#define DPU_DEBUG(msg, ...) _DPU_DEBUG (DPU_EFI_DEBUG, "LITEXDM [D][%a:%d]"msg"", __FUNCTION__, __LINE__, ##__VA_ARGS__)

#define DPU_LOGD_IF(tag, msg, ...) \
	do { \
		if ((g_dpu_msg_level >= DPU_LOG_LVL_DEBUG) && (g_dpu_msg_category & tag)) \
			_DPU_DEBUG (EFI_D_ERROR, "LITEXDM [D][%a:%d]"msg"", __FUNCTION__, __LINE__, ##__VA_ARGS__); \
		else \
			_DPU_DEBUG (EFI_D_INFO, "LITEXDM [D][%a:%d]"msg"", __FUNCTION__, __LINE__, ##__VA_ARGS__); \
	} while (0)

#define DPU_ISR_DEBUG(msg, ...) \
	DPU_LOGD_IF(DPU_INT, msg, ## __VA_ARGS__)
#define DPU_REG_DEBUG(msg, ...) \
	DPU_LOGD_IF(DPU_CPU_REG, msg, ## __VA_ARGS__)
#define DSI_DEBUG(msg, ...) \
	DPU_LOGD_IF(DPU_DSI, msg, ## __VA_ARGS__)

#define DSI_INFO DPU_INFO
#define DSI_ERROR DPU_ERROR
#define DSI_WARN DPU_WARN

/* for lowlevel build */
#define DPU_COLOR_INFO DPU_INFO
#define DPU_COLOR_DEBUG DPU_DEBUG
#define DPU_COLOR_WARN DPU_WARN
#define DPU_COLOR_ERROR DPU_ERROR

#define PERF_INFO DPU_INFO
#define PERF_DEBUG DPU_DEBUG
#define PERF_ERROR DPU_ERROR

#define DFX_DEBUG DPU_DEBUG
#define DFX_ERROR DPU_ERROR

#define IOMMU_DEBUG DPU_DEBUG

#define COMPOSER_DEBUG DPU_DEBUG

#define dpu_check_and_return(condition, ret, msg, ...) \
	do { \
		if (condition) { \
			DPU_ERROR(msg, ##__VA_ARGS__);\
			return ret; \
		} \
	} while (0)

#define dpu_check_and_no_retval(condition, msg, ...) \
	do { \
		if (condition) { \
			DPU_ERROR(msg, ##__VA_ARGS__);\
			return; \
		} \
	} while (0)

#endif /* _DPU_LOG_H_ */
