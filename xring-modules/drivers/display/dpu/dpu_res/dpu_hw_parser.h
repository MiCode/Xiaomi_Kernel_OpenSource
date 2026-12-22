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
/* Copyright (c) 2015-2018, The Linux Foundation. All rights reserved. */

#ifndef _DPU_HW_PARSER_H_
#define _DPU_HW_PARSER_H_

#include <linux/slab.h>
#include <drm/drm_device.h>
#include <display/xring_dpu_drm.h>
#include "dpu_reg_ops.h"
#include "dpu_osal.h"
#include "dpu_hw_def.h"

/* the maximum length of the base hardware name */
#define MAX_NAME_LEN 32

#define INVALID_BLK_ID -1

struct dpu_hw_res_caps_info;
struct dpu_iomem;

/**
 * dpu_hw_base - the capability base class
 * @name: the hardware module name
 * @id: the internal hardware module index
 * @addr: the relative address of hardware module
 * @len: the register length of hardware module
 * @features: the supported features of hardware module
 */
struct dpu_hw_base {
	char name[MAX_NAME_LEN];
	int id;
	u32 addr;
	u32 len;
	unsigned long features;
};

/* the supported feature of dpu rch */
enum dpu_rch_feature {
	RCH_V_FULL,
	RCH_V_LITE,
	RCH_G,
};

/* the supported feature */
enum dpu_prepipe_top_feature {
	PREPIPE_TOP_LITE,
	PREPIPE_TOP_FULL
};

/* the supported feature */
enum dpu_tm_feature {
	FEATURE_TM,
	FEATURE_TM_LITE,
};

/* the supported feature of dpu mixer */
enum dpu_mixer_feature {
	MIXER_PRIMARY,
	MIXER_SECONDARY,
	MIXER_THIRD,
	MIXER_FOURTH,
	MIXER_FIFTH,
	MIXER_SIXTH,
};

/* the feature of dpu wb_core */
enum dpu_wb_core_feature {
	WB_CORE_OFFLINE_0,
	WB_CORE_OFFLINE_1
};

/* the index of dpu mixer */
enum dpu_mixer {
	MIXER_NONE = -1,
	MIXER_0 = 0,
	MIXER_1,
	MIXER_2,
	MIXER_3,
	MIXER_4,
	MIXER_5,
	MIXER_MAX
};

/* the index of dpu wb_core */
enum dpu_wb_core {
	WB_CORE_NONE = -1,
	WB_CORE_0 = 0,
	WB_CORE_1,
	WB_CORE_MAX
};

/* the index of dpu dsc */
enum dpu_dsc {
	DSC_NONE = -1,
	DSC0_P0 = 0,
	DSC0_P1,
	DSC1_P0,
	DSC_MAX
};

/* the index of dpu glb */
enum dpu_glb {
	DPU_GLB_NONE = -1,
	DPU_GLB_0 = 0,
	DPU_GLB_MAX
};

/**
 * dpu_iomem - the structure of mapped dpu address
 * @base: the mapped basic address of dpu
 * @addr: the physical dpu address value for checking purpose
 * @len: the length of dpu memory space
 */
struct dpu_iomem {
	DPU_IOMEM base;
	u32 addr;
	u32 len;
};

/**
 * dpu_cap - dpu hardware capability structure
 * @dpu_mem: the dpu memory info
 * comments for other members are placed inside the structure
 */
struct dpu_cap {
	struct dpu_iomem dpu_mem;

	int blk_num[BLK_MAX];
	struct dpu_hw_base *hw_base[BLK_MAX];
};

/**
 * dpu_hw_res_caps_info - used for parse dpu hw blk info from dtb
 * @type: blk type
 * @parse_func: parse func for the hw blk
 * @hw_blk_init: hw blk func for the hw blk
 * @hw_blk_deinit: hw blk deinit func
 * @blk_num:
 * @prop_offset_name:
 * @prop_len_name:
 */
struct dpu_hw_res_caps_info {
	enum dpu_blk_type type;
	int (*parse_func)(struct device_node *np, struct dpu_cap *dpu_cap,
			const struct dpu_hw_res_caps_info *hw_caps_info);
	struct dpu_hw_blk* (*hw_blk_init)(struct dpu_hw_base *base,
		struct dpu_iomem *base_mem);
	void (*hw_blk_deinit)(struct dpu_hw_blk *hw);
	int blk_num;
	char *prop_offset_name;
	char *prop_len_name;
};

/**
 * @g_dpu_hw_caps_info: each platform's hw blk caps info
 * @g_dpu_hw_caps_info_size: each platform's total hw blk number
 */
extern const struct dpu_hw_res_caps_info g_dpu_hw_caps_info[];
extern const int g_dpu_hw_caps_info_size;


/**
 * dpu_cap_init - initialize all dpu hardware capability
 * @dev: drm device pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 *
 * Return: error code on failure, 0 on success
 */
int dpu_cap_init(struct drm_device *dev, struct dpu_cap *dpu_cap);

/**
 * dpu_cap_deinit - deinit all dpu hardware capability
 * @dpu_cap: hardware capability pointer for storing the parsed data
 */
void dpu_cap_deinit(struct dpu_cap *dpu_cap);

/**
 * dpu_parse_common_blks - common parse func for simple blk, just has regs caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_common_blk(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_rch - parse rch blk's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_rch(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_prepipe_top - parse prepipe_top's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_prepipe_top(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_pre_scaler - parse pre_scaler's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_pre_scaler(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_tm - parse tm's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_tm(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_pre_lut3d - parse pre_lut3d's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_pre_lut3d(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_pre_hist - parse pre_hist's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_pre_hist(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_mixer - parse mixer's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_mixer(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_outctrl_pre_cmps - parse outctrl_pre_cmps's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_outctrl_pre_cmps(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_outctrl_pre_cmps_special - parse outctrl_pre_cmps_special's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_outctrl_pre_cmps_special(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_post_pipe_top - parse post_pipe_top's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_post_pipe_top(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_post_3dlut - parse post_3dlut's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_post_3dlut(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_post_gamma - parse post_gamma's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_post_gamma(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_post_hist - parse post_hist's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_post_hist(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_post_hist - parse post_scaler's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_post_scaler(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_pre_de - parse pre_de's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_pre_de(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_pre_cmlite - parse pre_cmlite's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_pre_cmlite(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_pre_scaler1d - parse pre_scaler1d's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_pre_scaler1d(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_pre_ltm - parse pre_ltm's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_pre_ltm(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_pre_hwblur - parse pre_pre_hwblur's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_pre_hwblur(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_post_gce - parse post_gce's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_post_gce(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_post_lm - parse post_lm's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_post_lm(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_post_cm - parse post_cm's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_post_cm(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_post_de - parse post_de's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_post_de(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_post_color_matrix - parse post_color_matrix's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_post_color_matrix(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);
/**
 * dpu_parse_post_lpus - parse post_lpus's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_post_lpus(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_post_spr - parse post_spr's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_post_spr(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_post_demura - parse post_demura's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_post_demura(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_post_demura_dcmp - parse post_demura_dcmp's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_post_demura_dcmp(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_post_deburnin - parse post_deburnin's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_post_deburnin(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_post_deburnin_dcmp - parse post_deburnin_dcmp's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_post_deburnin_dcmp(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

/**
 * dpu_parse_wb_core - parse wb_core's caps
 * @np: device tree node pointer
 * @dpu_cap: hardware capability pointer for storing the parsed data
 * @hw_caps_info: each platform's hw blk caps
 */
int dpu_parse_wb_core(struct device_node *np,
		struct dpu_cap *dpu_cap,
		const struct dpu_hw_res_caps_info *hw_caps_info);

#endif /* _DPU_HW_PARSER_H_ */
