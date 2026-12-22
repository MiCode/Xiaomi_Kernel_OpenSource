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

#ifndef _DPU_DBG_H_
#define _DPU_DBG_H_

struct dpu_kms;

extern u32 g_dpu_msg_level;
extern u32 g_dpu_msg_category;

/*
 * bit[23:18] - tmg selftest from tpg enable
 * bit[17] - mixer/postpq tpg enable
 * bit[16] - prepq tpg enable
 * bit[15:8] - tpg position in enum tpg_position
 * bit[7:0] - tpg mode in enum tpg_mode_index
 */
extern u32 g_dpu_tpg_ctrl;
extern u32 g_dpu_tpg_param;
extern u32 g_cmd_wait_data_en;
extern u32 g_dpu_postpq_debug;
extern u32 g_debug_fence_timeline;
extern u32 g_enable_basic_dfx;
extern u32 g_dpu_dmmu_enable;
extern u32 g_dpu_smmu_enable_mode;
extern u32 g_dpu_cmdlist_enable;
extern u32 g_frame_timeout_ms;
extern u32 g_dpu_crc_test_enable;
extern u32 g_dpu_slc_enable;
extern u32 g_dpu_dscwr_slc_enable;
extern u32 g_dpu_outctrl_debug;
extern u32 g_dpu_dbg_log_save;
extern u32 g_dsi_clk_measure_en;

typedef void (*dpu_debug_func_t)(struct dpu_kms *dpu_kms, uint64_t value);

/*
 * interfaces below are used for set value for debug parameter
 * from user space
 */
void dpu_debug_drm_mask_debug_set(struct dpu_kms *kms, uint64_t value);
void dpu_msg_level_debug_set(struct dpu_kms *kms, uint64_t value);
void dpu_msg_category_debug_set(struct dpu_kms *kms, uint64_t value);
void dpu_tpg_ctrl_debug_set(struct dpu_kms *kms, uint64_t value);
void dpu_tpg_param_debug_set(struct dpu_kms *kms, uint64_t value);
void cmd_wait_data_en_debug_set(struct dpu_kms *kms, uint64_t value);
void dpu_postpq_debug_debug_set(struct dpu_kms *kms, uint64_t value);
void debug_fence_timeline_debug_set(struct dpu_kms *kms, uint64_t value);
void enable_basic_dfx_debug_set(struct dpu_kms *kms, uint64_t value);
void dpu_frame_timeout_ms_debug_set(struct dpu_kms *kms, uint64_t value);
void dpu_crc_test_enable_debug_set(struct dpu_kms *kms, uint64_t value);
void dpu_outctrl_debug_debug_set(struct dpu_kms *kms, uint64_t value);

/*
 * interfaces below are used for get value from debug parameter
 * and return value to user space
 */
void dpu_msg_level_debug_get(struct dpu_kms *kms, uint64_t value);
void dpu_msg_category_debug_get(struct dpu_kms *kms, uint64_t value);
void dpu_tpg_ctrl_debug_get(struct dpu_kms *kms, uint64_t value);
void dpu_tpg_param_debug_get(struct dpu_kms *kms, uint64_t value);
void dpu_cmd_wait_data_en_debug_get(struct dpu_kms *kms, uint64_t value);
#define GET_TMG_VG_FROM_TPG_ENABLE(cfg) \
		(((cfg) & 0xFC0000) >> 18)
#define GET_TPG_ENABLE(cfg) \
		(((cfg) & 0x10000) >> 16)
#define GET_TPG_POSITION(cfg) \
		(((cfg) & 0xFF00) >> 8)
#define GET_TPG_MODE(cfg) \
		((cfg) & 0xFF)

struct dpu_log_map {
	char *user_cfg;
	u32 value;
};

/* the supported modules for this log config */
enum dpu_log_cfg_type {
	LOG_LEVEL = 0,
	LOG_CATEGORY,
};

u32 dpu_msg_value_get(enum dpu_log_cfg_type cfg_type, const char *log_cfg);
char *dpu_msg_value_string_get(u32 level);
u32 dpu_msg_categorys_get(const char *log_categories_string);
char *dpu_category_string_get(u32 category);
char *dpu_category_strings_get(u32 category);
int dpu_log_buffer_alloc(void);
void dpu_log_buffer_free(void);
void dpu_log_buffer_write(const char *data, int len);
void dpu_log_write_to_file(void);


#endif /* _DPU_DBG_H_ */
