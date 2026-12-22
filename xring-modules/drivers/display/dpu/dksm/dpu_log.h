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

#ifndef _DPU_LOG_H_
#define _DPU_LOG_H_

#include <drm/drm_print.h>
#include <linux/ktime.h>
#include "dpu_dbg.h"

enum {
	DPU_LOG_LEVEL_NONE = 0,
	DPU_LOG_LEVEL_ERROR = 1,
	DPU_LOG_LEVEL_WARNING = 2,
	DPU_LOG_LEVEL_INFO = 3,
	DPU_LOG_LEVEL_DEBUG = 4,
};

enum dpu_debug_category {
	DPU_BASE =        BIT(0),   /* used for dpu core log */
	DPU_CPU_REG =     BIT(1),   /* used for dpu cpu config register dump */
	DPU_CMDLIST =     BIT(2),   /* used in dpu cmdlist code */
	DPU_ISR =         BIT(3),   /* used in dpu isr handler */
	DPU_SYNC =        BIT(4),   /* used in dpu fence code */
	DPU_COLOR =       BIT(5),   /* used in dpu color code */
	DPU_DSI =         BIT(6),   /* used in dpu dsi code */
	DPU_PROPERTY =    BIT(7),   /* used in dpu property code */
	DPU_DP =          BIT(8),   /* used in dpu dp code */
	DPU_PERF =        BIT(9),   /* used in dpu core perf control code */
	DPU_DFX =         BIT(10),  /* used in dfx log */
	DPU_CLK =         BIT(11),  /* used in dpu clk */
	DPU_POWER =       BIT(12),  /* used in dpu power */
	DPU_IDLE =        BIT(13),  /* used in dpu idle */
	DPU_FLOWCTRL =    BIT(14),  /* used in dpu flow ctrl */
	DPU_IOMMU =       BIT(15),  /* used in dpu iommu map info */
	DPU_LAYER =       BIT(16),  /* used in dpu layer info */
	DPU_RES =         BIT(17),  /* used in dpu res mgr */
	DPU_EVENT =       BIT(18),  /* used in dpu crtc event */
	DPU_STRIPE =      BIT(19),  /* used in dpu stripe func */
	DPU_COMPOSER =    BIT(20),  /* used in dpu mixer */
	DPU_INT =         BIT(21),  /* used in dpu interrupt core */
	DPU_DVFSOK =      BIT(22),  /* used in dpu dvfsok */
};

#ifndef DPU_PLATFORM
#define DPU_PLATFORM ""
#endif

#define DPU_INFO(msg, ...) \
	do { if (g_dpu_msg_level >= DPU_LOG_LEVEL_INFO) \
			pr_info("[" DPU_PLATFORM "DPU-I]: [CORE]: %s: "msg, __func__, ## __VA_ARGS__); \
		DPU_LOG_SAVE("[" DPU_PLATFORM "DPU-I]: [CORE]: %s: "msg, __func__, ## __VA_ARGS__); \
	} while (0)

#define DPU_WARN(msg, ...) \
	do { if (g_dpu_msg_level >= DPU_LOG_LEVEL_WARNING) \
			pr_warn("[" DPU_PLATFORM "DPU-W]: [CORE]: %s: "msg, __func__, ## __VA_ARGS__); \
		DPU_LOG_SAVE("[" DPU_PLATFORM "DPU-W]: [CORE]: %s: "msg, __func__, ## __VA_ARGS__); \
	} while (0)

#define DPU_ERROR(msg, ...) \
	do { if (g_dpu_msg_level >= DPU_LOG_LEVEL_ERROR) \
			pr_err("[" DPU_PLATFORM "DPU-E]: [CORE]: %s: "msg, __func__, ## __VA_ARGS__); \
		DPU_LOG_SAVE("[" DPU_PLATFORM "DPU-E]: [CORE]: %s: "msg, __func__, ## __VA_ARGS__); \
	} while (0)

#define DPU_LOGD_IF(tag, msg, ...) \
	do { if (g_dpu_msg_level >= DPU_LOG_LEVEL_DEBUG && (g_dpu_msg_category & tag)) \
		pr_info("[" DPU_PLATFORM "DPU-D]: [%s]: %s: "msg, \
				(dpu_category_string_get(tag)), __func__, ## __VA_ARGS__); \
		if (g_dpu_msg_category & tag) \
			DPU_LOG_SAVE("[" DPU_PLATFORM "DPU-D]: [%s]: %s: "msg, \
					(dpu_category_string_get(tag)), __func__, ## __VA_ARGS__); \
	} while (0)

#define DPU_LOGI(tag, msg, ...) \
	do { if (g_dpu_msg_level >= DPU_LOG_LEVEL_INFO) { \
		pr_info("[" DPU_PLATFORM "DPU-I]: [%s]: %s: "msg, \
				(dpu_category_string_get(tag)), __func__, ## __VA_ARGS__); \
		DPU_LOG_SAVE("[" DPU_PLATFORM "DPU-I]: [%s]: %s: "msg, \
				(dpu_category_string_get(tag)), __func__, ## __VA_ARGS__); \
		} \
	} while (0)

#define DPU_CMDLIST_INFO(msg, ...) DPU_LOGI(DPU_CMDLIST, msg, ## __VA_ARGS__)
#define DPU_CMDLIST_ERROR DPU_ERROR

#define DPU_COLOR_INFO(msg, ...) DPU_LOGI(DPU_COLOR, msg, ## __VA_ARGS__)

#define DSI_INFO(msg, ...) DPU_LOGI(DPU_DSI, msg, ## __VA_ARGS__)
#define DSI_ERROR DPU_ERROR
#define DSI_WARN DPU_WARN

#define DP_INFO(msg, ...) DPU_LOGI(DPU_DP, msg, ## __VA_ARGS__)
#define DP_ERROR DPU_ERROR
#define DP_WARN DPU_WARN
#define DP_STREAM_INFO(msg, id, ...) DP_INFO("[dp-%u]: "msg, id, ## __VA_ARGS__)
#define DP_STREAM_WARN(msg, id, ...) DP_WARN("[dp-%u]: "msg, id, ## __VA_ARGS__)
#define DP_STREAM_ERROR(msg, id, ...) DP_ERROR("[dp-%u]: "msg, id, ## __VA_ARGS__)

#define PERF_INFO(msg, ...) DPU_LOGI(DPU_PERF, msg, ## __VA_ARGS__)
#define PERF_ERROR DPU_ERROR

#define CLK_INFO(msg, ...) DPU_LOGI(DPU_CLK, msg, ## __VA_ARGS__)
#define CLK_ERROR DPU_ERROR

#define POWER_INFO(msg, ...) DPU_LOGI(DPU_POWER, msg, ## __VA_ARGS__)
#define POWER_ERROR DPU_ERROR

#define IDLE_INFO(msg, ...) DPU_LOGI(DPU_IDLE, msg, ## __VA_ARGS__)
#define IDLE_ERROR DPU_ERROR

#define DFX_INFO(msg, ...) DPU_LOGI(DPU_DFX, msg, ## __VA_ARGS__)
#define DFX_ERROR DPU_ERROR

#define DVFSOK_DEBUG(msg, ...) DPU_LOGD_IF(DPU_DVFSOK, msg, ## __VA_ARGS__)
#define FLOWCTRL_DEBUG(msg, ...) DPU_LOGD_IF(DPU_FLOWCTRL, msg, ## __VA_ARGS__)
#define IOMMU_DEBUG(msg, ...) DPU_LOGD_IF(DPU_IOMMU, msg, ## __VA_ARGS__)
#define EVENT_DEBUG(msg, ...) DPU_LOGD_IF(DPU_EVENT, msg, ## __VA_ARGS__)
#define STRIPE_DEBUG(msg, ...) DPU_LOGD_IF(DPU_STRIPE, msg, ## __VA_ARGS__)
#define COMPOSER_DEBUG(msg, ...) DPU_LOGD_IF(DPU_COMPOSER, msg, ## __VA_ARGS__)
#define DFX_DEBUG(msg, ...) DPU_LOGD_IF(DPU_DFX, msg, ## __VA_ARGS__)
#define IDLE_DEBUG(msg, ...) DPU_LOGD_IF(DPU_IDLE, msg, ## __VA_ARGS__)
#define POWER_DEBUG(msg, ...) DPU_LOGD_IF(DPU_POWER, msg, ## __VA_ARGS__)
#define CLK_DEBUG(msg, ...) DPU_LOGD_IF(DPU_CLK, msg, ## __VA_ARGS__)
#define PERF_DEBUG(msg, ...) DPU_LOGD_IF(DPU_PERF, msg, ## __VA_ARGS__)
#define DP_STREAM_DEBUG(msg, id, ...) DP_DEBUG("[dp-%u]: "msg, id, ## __VA_ARGS__)
#define DP_DEBUG(msg, ...) DPU_LOGD_IF(DPU_DP, msg, ## __VA_ARGS__)
#define DSI_DEBUG(msg, ...) DPU_LOGD_IF(DPU_DSI, msg, ## __VA_ARGS__)
#define DPU_COLOR_DEBUG(msg, ...) DPU_LOGD_IF(DPU_COLOR, msg, ## __VA_ARGS__)
#define DPU_ISR_DEBUG(msg, ...) DPU_LOGD_IF(DPU_ISR, msg, ## __VA_ARGS__)
#define DPU_INT_DEBUG(msg, ...) DPU_LOGD_IF(DPU_INT, msg, ## __VA_ARGS__)
#define DPU_SYNC_DEBUG(msg, ...) DPU_LOGD_IF(DPU_SYNC, msg, ## __VA_ARGS__)
#define DPU_PROPERTY_DEBUG(msg, ...) DPU_LOGD_IF(DPU_PROPERTY, msg, ## __VA_ARGS__)
#define DPU_CMDLIST_DEBUG(msg, ...) DPU_LOGD_IF(DPU_CMDLIST, msg, ## __VA_ARGS__)
#define DPU_REG_DEBUG(msg, ...) DPU_LOGD_IF(DPU_CPU_REG, msg, ## __VA_ARGS__)
#define LAYER_DEBUG(msg, ...) DPU_LOGD_IF(DPU_LAYER, msg, ## __VA_ARGS__)
#define RES_DEBUG(msg, ...) DPU_LOGD_IF(DPU_RES, msg, ## __VA_ARGS__)

#define DPU_DEBUG(msg, ...) \
	do { if (g_dpu_msg_level >= DPU_LOG_LEVEL_DEBUG || g_enable_basic_dfx) \
			pr_info("[" DPU_PLATFORM "DPU-D]: [CORE]: %s: " msg, __func__, ## __VA_ARGS__); \
		DPU_LOG_SAVE("[" DPU_PLATFORM "DPU-D]: [CORE]: %s: "msg, __func__, ## __VA_ARGS__); \
	} while (0)

#define DPU_LOG_SAVE(msg, ...) \
	do { \
		if (g_dpu_dbg_log_save) { \
			char log_buffer[512]; \
			int log_size; \
			log_size = snprintf(log_buffer, sizeof(log_buffer), msg, ## __VA_ARGS__); \
			dpu_log_buffer_write(log_buffer, log_size); \
		} \
	} while (0)

static inline void dpu_get_timestamp(u64 *start_ns)
{
	*start_ns = ktime_get_mono_fast_ns();
}

#define DPU_TRACE_TS_BEGIN(start_ns) dpu_get_timestamp(start_ns)
#define DPU_PRINT_TIMESTAMP(start_ns, msg)  do { \
		u64 end_ns; \
		dpu_get_timestamp(&end_ns); \
		DPU_INFO("%s timediff=%llu us", msg, div_u64(end_ns - *start_ns, 1000)); \
	} while (0)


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
