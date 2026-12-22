/* SPDX-License-Identifier: GPL-2.0 */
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

#ifndef _DPU_HW_PREPIPE_TOP_OPS_H_
#define _DPU_HW_PREPIPE_TOP_OPS_H_

#include "dpu_hw_color.h"

// v prepipe top
void dpu_hw_vprepipe_top_feature_enable(struct dpu_hw_blk *hw,
		struct prepq_feature_ctrl *ctrl);
void dpu_hw_vprepipe_top_dither_lite_enable(struct dpu_hw_blk *hw,
		bool enable);
void dpu_hw_vprepipe_rgb2yuv_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg, struct layer_config *config);
void dpu_hw_vprepipe_yuv2rgb_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg, struct layer_config *config);
void dpu_hw_vprepipe_non_prealpha_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg, struct layer_config *config);
void dpu_hw_vprepipe_top_flush(struct dpu_hw_blk *hw);
void dpu_hw_vprepipe_crc_enable(struct dpu_hw_blk *hw, bool enable);
void dpu_hw_vprepipe_crc_set(struct dpu_hw_blk *hw, struct prepq_hw_cfg *hw_cfg);
void dpu_hw_vprepipe_crc_get(struct dpu_hw_blk *hw, void *data);
void dpu_hw_vprepipe_status_dump(struct dpu_hw_blk *hw);

// g prepipe top
void dpu_hw_gprepipe_top_feature_enable(struct dpu_hw_blk *hw,
		struct prepq_feature_ctrl *ctrl);
void dpu_hw_gprepipe_top_dither_lite_enable(struct dpu_hw_blk *hw,
		bool enable);
void dpu_hw_gprepipe_rgb2yuv_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg, struct layer_config *config);
void dpu_hw_gprepipe_yuv2rgb_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg, struct layer_config *config);
void dpu_hw_gprepipe_non_prealpha_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg, struct layer_config *config);
void dpu_hw_gprepipe_top_flush(struct dpu_hw_blk *hw);
void dpu_hw_gprepipe_crc_enable(struct dpu_hw_blk *hw, bool enable);
void dpu_hw_gprepipe_crc_set(struct dpu_hw_blk *hw, struct prepq_hw_cfg *hw_cfg);
void dpu_hw_gprepipe_crc_get(struct dpu_hw_blk *hw, void *data);
void dpu_hw_gprepipe_status_dump(struct dpu_hw_blk *hw);

#endif /* _DPU_HW_PREPIPE_TOP_OPS_H_ */
