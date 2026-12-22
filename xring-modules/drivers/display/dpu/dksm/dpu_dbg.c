// SPDX-License-Identifier: GPL-2.0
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

#include <linux/kernel.h>
#include <linux/debugfs.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/slab.h>
#include <linux/string.h>
#include <drm/drm_print.h>
#include <linux/mm.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/file.h>
#include <linux/time.h>
#include <linux/vmalloc.h>
#include <linux/iosys-map.h>
#include <linux/sched.h>
#include <linux/version.h>

#include "dpu_log.h"
#include "dpu_kms.h"
#include "dpu_core_perf.h"
#include "dpu_hw_mmu_top_ops.h"

extern uint32_t g_dsi_ctrl_lp_mask;

#ifndef DPU_DEFAULT_LOG_LEVEL
#define DPU_DEFAULT_LOG_LEVEL DPU_LOG_LEVEL_INFO
#endif

u32 g_dpu_msg_level = DPU_DEFAULT_LOG_LEVEL;
u32 g_dpu_msg_category = DPU_BASE|DPU_CPU_REG|DPU_CMDLIST|DPU_INT|
		DPU_SYNC|DPU_COLOR|DPU_DSI|DPU_DP|
		DPU_PERF|DPU_DFX|DPU_PROPERTY|DPU_CLK|
		DPU_POWER|DPU_IDLE|DPU_LAYER|DPU_RES|DPU_IOMMU|DPU_EVENT|DPU_COMPOSER;

u32 g_dpu_tpg_ctrl;
u32 g_dpu_tpg_param = 0x3ff;
u32 g_cmd_wait_data_en = 1;
u32 g_dpu_postpq_debug;
u32 g_debug_fence_timeline;
u32 g_enable_basic_dfx;
u32 g_dpu_cmdlist_enable = 1;
u32 g_dpu_dmmu_enable = 1;
u32 g_frame_timeout_ms = 20000;
u32 g_dpu_crc_test_enable;
u32 g_dpu_slc_enable;
u32 g_dpu_dscwr_slc_enable;
u32 g_dpu_outctrl_debug;
u32 g_dpu_dbg_log_save;
u32 g_dsi_clk_measure_en;

#ifdef CONFIG_DPU_VEU_SMMU_ENABLE
u32 g_dpu_smmu_enable_mode = DPU_SMMU_MODE_ENABLE;
#else
u32 g_dpu_smmu_enable_mode = DPU_SMMU_MODE_TBU_BYPASS;
#endif

/* macro and global varaibles below are for log buffer saving */
#define LOG_BUFFER_SIZE (1 * 1024 * 1024)
#define LOG_FILE_NUM_MAX 20
static char *g_dpu_log_buffer;
static int g_dpu_log_buffer_offset;
static bool g_dpu_log_buffer_enable;

static const struct dpu_log_map dpu_msg_level_map[] = {
	{"N",           DPU_LOG_LEVEL_NONE},
	{"E",           DPU_LOG_LEVEL_ERROR},
	{"W",           DPU_LOG_LEVEL_WARNING},
	{"I",           DPU_LOG_LEVEL_INFO},
	{"D",           DPU_LOG_LEVEL_DEBUG},
};

static const struct dpu_log_map dpu_msg_category_map[] = {
	{"CORE",        DPU_BASE},
	{"REG",         DPU_CPU_REG},
	{"CMDLIST",     DPU_CMDLIST},
	{"INT",         DPU_INT},
	{"ISR",         DPU_ISR},
	{"SYNC",        DPU_SYNC},
	{"COLOR",       DPU_COLOR},
	{"DSI",         DPU_DSI},
	{"PROPERTY",    DPU_PROPERTY},
	{"DP",          DPU_DP},
	{"PERF",        DPU_PERF},
	{"DFX",         DPU_DFX},
	{"CLK",         DPU_CLK},
	{"POWER",       DPU_POWER},
	{"IDLE",        DPU_IDLE},
	{"FLOW",        DPU_FLOWCTRL},
	{"IOMMU",       DPU_IOMMU},
	{"LAYER",       DPU_LAYER},
	{"RES",         DPU_RES},
	{"EVENT",       DPU_EVENT},
	{"COMPOSER",    DPU_COMPOSER},
	{"DVFSOK",      DPU_DVFSOK},
	{"ALL",         DPU_BASE|DPU_CPU_REG|DPU_CMDLIST|
			DPU_SYNC|DPU_COLOR|DPU_DSI|DPU_DP|
			DPU_PERF|DPU_DFX|DPU_PROPERTY|DPU_CLK|DPU_DVFSOK|
			DPU_POWER|DPU_IDLE|DPU_FLOWCTRL|DPU_IOMMU|DPU_LAYER|DPU_RES|DPU_EVENT|DPU_COMPOSER},
};

u32 dpu_msg_value_get(enum dpu_log_cfg_type cfg_type, const char *log_cfg)
{
	const struct dpu_log_map *log_map;
	u32 count, value = 0;
	int i;

	switch (cfg_type) {
	case LOG_CATEGORY:
		log_map = dpu_msg_category_map;
		count = ARRAY_SIZE(dpu_msg_category_map);
		break;
	case LOG_LEVEL:
		log_map = dpu_msg_level_map;
		count = ARRAY_SIZE(dpu_msg_level_map);
		break;
	default:
		return 0;
	}

	for (i = 0; i < count; i++) {
		if (strcmp(log_cfg, log_map[i].user_cfg) == 0) {
			value = log_map[i].value;
			break;
		}
	}

	return value;
}

char *dpu_msg_value_string_get(u32 value)
{
	return dpu_msg_level_map[value].user_cfg;
}

char *dpu_category_string_get(u32 category)
{
	char *string = NULL;
	u32 count;
	int i;

	count = ARRAY_SIZE(dpu_msg_category_map);

	for (i = 0; i < count; ++i) {
		if (category != dpu_msg_category_map[i].value)
			continue;
		else
			string = dpu_msg_category_map[i].user_cfg;
	}

	return string;
}

char *dpu_category_strings_get(u32 category)
{
	static char res[256];
	char *tmp = NULL;
	u32 len;

	res[0] = '\0';
	for (int i = 0; i < ARRAY_SIZE(dpu_msg_category_map) - 1; i++) {
		if (category & dpu_msg_category_map[i].value) {
			tmp = dpu_msg_category_map[i].user_cfg;
			strcat(res, tmp);
			strcat(res, "|");
		}
	}

	len = strlen(res);
	if (len > 0 && res[len - 1] == '|')
		res[len - 1] = '\0';

	return res;
}

u32 dpu_msg_categorys_get(const char *log_categories_string)
{
	u32 log_categories = 0;
	char *cur, *sub_str;
	bool invalid = false;
	u32 value;

	cur = kstrdup(log_categories_string, GFP_KERNEL);
	if (!cur) {
		DPU_ERROR("memory alloc failed\n");
		return 0;
	}

	while ((sub_str = strsep(&cur, "|")) != NULL) {
		if (sub_str[0] == '\0')
			continue;

		value = dpu_msg_value_get(LOG_CATEGORY, sub_str);
		if (value == 0) {
			DPU_ERROR("invalid category:%s\n", sub_str);
			invalid = true;
		} else {
			log_categories |= value;
		}
	}

	if (invalid)
		DPU_WARN("part category failed, log_categories:0x%x\n", log_categories);

	kfree(cur);
	return log_categories;
}

static void dpu_msg_category_info_dump(uint32_t msg_category)
{
	const char *str0 = "-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+"
			"-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----";

	const char *str1 = "  20 |  19 |  18 |  17 |  16 |  15 |  14 |  13 |  12 |  11 |"
			"  10 |  9  |  8  |  7  |  6  |  5  |  4  |  3  |  2  |  1  |  0  ";

	const char *str2 = " comp|strip|event| res |layer|iommu| flow| idle|power| clk |"
			" dfx | perf|  dp | prop| dsi |color| sync| isr |cmdlt| reg |core ";

	char str3[]      = "     |     |     |     |     |     |     |     |     |     |"
			"     |     |     |     |     |     |     |     |     |     |     ";
	const int category_size = 21;
	int i = 0;

	DPU_INFO("%s\n%s\n%s\n%s\n", str0, str1, str2, str0);
	for (i = 0; i < category_size; i++) {
		if (msg_category & BIT(category_size - i - 1))
			str3[i*6 + 2] = '#';
	}
	DPU_INFO("%s\n%s\n", str3, str0);
}

static void dpu_msg_level_info_dump(uint32_t msg_level)
{
	const char *str0 = "---------+---------+---------+---------";
	const char *str1 = "    4    |    3    |    2    |    1    ";
	const char *str2 = "  debug  |   info  |   warn  |  error  ";
	char str3[]      = "         |         |         |         ";
	int level_size = 4;
	int i = 0;

	DPU_INFO("%s\n%s\n%s\n%s\n", str0, str1, str2, str0);
	for (i = 0; i < level_size; i++) {
		if (msg_level >= (level_size - i))
			str3[i*10 + 4] = '#';
	}
	DPU_INFO("%s\n%s\n", str3, str0);
}

void dpu_debug_drm_mask_debug_set(struct dpu_kms *kms, uint64_t value)
{
	/* __drm_debug in <drm/drm_print.h> */
	DPU_INFO("set debug drm mask: [0x%lx] -> [0x%llx]\n", __drm_debug, value);
	__drm_debug = value;
}

void dpu_msg_level_debug_set(struct dpu_kms *kms, uint64_t value)
{
	u32 msg_level_temp = (value > DPU_LOG_LEVEL_DEBUG) ? DPU_LOG_LEVEL_DEBUG : value;

	DPU_INFO("set debug dpu_msg_level: [0x%x] -> [0x%x]\n", g_dpu_msg_level, msg_level_temp);
	g_dpu_msg_level = msg_level_temp;
	dpu_msg_level_info_dump(msg_level_temp);
}

void dpu_msg_category_debug_set(struct dpu_kms *kms, uint64_t value)
{
	u32 msg_category_temp = (value & 0xffffffff);

	DPU_INFO("set debug dpu_msg_category: [0x%x] -> [0x%x]\n",
			g_dpu_msg_category, msg_category_temp);
	g_dpu_msg_category = msg_category_temp;
	dpu_msg_category_info_dump(msg_category_temp);
}

void dpu_tpg_ctrl_debug_set(struct dpu_kms *kms, uint64_t value)
{
	DPU_INFO("set debug dpu_tpg_ctrl: [0x%x] -> [0x%llx]\n",
			g_dpu_tpg_ctrl, value);
	/**
	 * bit[16] - tpg enable
	 * bit[15:8] - tpg position in enum tpg_position
	 * bit[7:0] - tpg mode in enum tpg_mode_index
	 */
	g_dpu_tpg_ctrl = value;
}

void dpu_tpg_param_debug_set(struct dpu_kms *kms, uint64_t value)
{
	DPU_INFO("set debug dpu_tpg_param: [0x%x] -> [0x%llx]\n",
			g_dpu_tpg_param, value);
	g_dpu_tpg_param = value;
}

void cmd_wait_data_en_debug_set(struct dpu_kms *kms, uint64_t value)
{
	DPU_INFO("set debug cmd_wait_data_en: [0x%x] -> [0x%llx]\n",
			g_cmd_wait_data_en, value);
	g_cmd_wait_data_en = value;
}

void dpu_postpq_debug_debug_set(struct dpu_kms *kms, uint64_t value)
{
	DPU_INFO("set debug dpu_postpq_debug: [0x%x] -> [0x%llx]\n",
			g_dpu_postpq_debug, value);
	g_dpu_postpq_debug = value;
}

void debug_fence_timeline_debug_set(struct dpu_kms *kms, uint64_t value)
{
	DPU_INFO("set debug debug_fence_timeline: [0x%x] -> [0x%llx]\n",
			g_debug_fence_timeline, value);
	g_debug_fence_timeline = value;
}

void enable_basic_dfx_debug_set(struct dpu_kms *kms, uint64_t value)
{
	DPU_INFO("set debug enable_basic_dfx: [0x%x] -> [0x%llx]\n",
			g_enable_basic_dfx, value);
	g_enable_basic_dfx = value;
}

void dpu_frame_timeout_ms_debug_set(struct dpu_kms *kms, uint64_t value)
{
	DPU_INFO("set debug frame_timeout_ms: [0x%x] -> [0x%llx]\n",
			g_frame_timeout_ms, value);
	g_frame_timeout_ms = value;
}

void dpu_crc_test_enable_debug_set(struct dpu_kms *kms, uint64_t value)
{
	DPU_INFO("set debug dpu_crc_test_enable: [0x%x] -> [0x%llx]\n",
			g_dpu_crc_test_enable, value);
	g_dpu_crc_test_enable = value;
}

void dpu_outctrl_debug_debug_set(struct dpu_kms *kms, uint64_t value)
{
	DPU_INFO("set debug dpu_outctrl_debug: [0x%x] -> [0x%llx]\n",
			g_dpu_outctrl_debug, value);
	g_dpu_outctrl_debug = value;
}

void dpu_msg_level_debug_get(struct dpu_kms *kms, uint64_t value)
{
	int ret = 0;

	ret = copy_to_user(u64_to_user_ptr(value), &g_dpu_msg_level, sizeof(g_dpu_msg_level));
	if (ret)
		DPU_INFO("fail to copy g_dpu_msg_level value to user\n");
	DPU_DEBUG("get debug dpu_msg_level: [0x%x]\n", g_dpu_msg_level);
}

void dpu_msg_category_debug_get(struct dpu_kms *kms, uint64_t value)
{
	int ret = 0;

	ret = copy_to_user(u64_to_user_ptr(value), &g_dpu_msg_category, sizeof(g_dpu_msg_category));
	if (ret)
		DPU_INFO("fail to copy g_dpu_msg_category value to user\n");
	DPU_DEBUG("get debug dpu_msg_category: [0x%x]\n", g_dpu_msg_category);
}

void dpu_tpg_ctrl_debug_get(struct dpu_kms *kms, uint64_t value)
{
	int ret = 0;

	ret = copy_to_user(u64_to_user_ptr(value), &g_dpu_tpg_ctrl, sizeof(g_dpu_tpg_ctrl));
	if (ret)
		DPU_INFO("fail to copy g_dpu_tpg_ctrl value to user\n");
	DPU_DEBUG("get debug dpu_tpg_ctrl: [0x%x]\n", g_dpu_tpg_ctrl);
}

void dpu_tpg_param_debug_get(struct dpu_kms *kms, uint64_t value)
{
	int ret = 0;

	ret = copy_to_user(u64_to_user_ptr(value), &g_dpu_tpg_param, sizeof(g_dpu_tpg_param));
	if (ret)
		DPU_INFO("fail to copy g_dpu_tpg_param value to user\n");
	DPU_DEBUG("get debug dpu_tpg_param: [0x%x]\n", g_dpu_tpg_param);
}

void dpu_cmd_wait_data_en_debug_get(struct dpu_kms *kms, uint64_t value)
{
	int ret = 0;

	ret = copy_to_user(u64_to_user_ptr(value), &g_cmd_wait_data_en, sizeof(g_cmd_wait_data_en));
	if (ret)
		DPU_INFO("fail to copy g_cmd_wait_data_en value to user\n");
	DPU_DEBUG("get debug cmd_wait_data_en: [%d]\n", g_cmd_wait_data_en);
}

/* log buffer saving api*/
int dpu_log_buffer_alloc(void)
{
	g_dpu_log_buffer = vmalloc(LOG_BUFFER_SIZE);
	if (!g_dpu_log_buffer) {
		DPU_INFO("fail to allocate log buffer 0 for kmd");
		return -1;
	}

	memset(g_dpu_log_buffer, 0, LOG_BUFFER_SIZE);

	g_dpu_log_buffer_enable = true;

	return 0;
}

void dpu_log_buffer_free(void)
{
	if (g_dpu_dbg_log_save) {
		vfree(g_dpu_log_buffer);
		g_dpu_log_buffer = NULL;
		g_dpu_log_buffer_offset = 0;
		g_dpu_log_buffer_enable = false;
	}
}

void dpu_log_write_to_file(void)
{

}

static void get_kernel_boot_timestamp(char *timestamp)
{
	ktime_t cur_time = ktime_get_boottime();
	s64 seconds = cur_time / NSEC_PER_SEC;
	s64 nanoseconds = cur_time % NSEC_PER_SEC;
	u32 microseconds = (nanoseconds * 1000ULL) / NSEC_PER_MSEC;

	snprintf(timestamp, 256, "%lld.%06us", seconds, microseconds);
}

void dpu_log_buffer_write(const char *data, int len)
{
	int avail_buffer_size;
	char timestamp[256] = {0};
	struct task_struct *task = current;
	pid_t pid = task->pid;

	if (!data || !len) {
		pr_info("[DPU W] log data invalid");
		return;
	}

	if (!g_dpu_log_buffer_enable) {
		pr_info("[DPU W] log buffer not enable");
		return;
	}

	get_kernel_boot_timestamp(timestamp);

	avail_buffer_size = LOG_BUFFER_SIZE - g_dpu_log_buffer_offset - 128;
	if (avail_buffer_size < len) {
		g_dpu_log_buffer_offset = 0;
		avail_buffer_size = LOG_BUFFER_SIZE;
	}

	g_dpu_log_buffer_offset += snprintf(g_dpu_log_buffer + g_dpu_log_buffer_offset,
			avail_buffer_size, "[%s]\t[T%d]\t%s", timestamp, pid, data);
}
