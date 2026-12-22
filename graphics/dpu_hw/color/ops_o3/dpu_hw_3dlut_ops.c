// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2025-2025 XRing Technologies Co., Ltd.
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

#include "dpu_lut_3d.h"
#include "dpu_hw_3dlut_ops.h"
#include "dpu_color_common.h"

void dpu_hw_3dlut_enable(struct dpu_hw_blk *hw, bool enable, struct layer_config *config)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	DPU_REG_WRITE(hw, DPU_LUT_3D_LUT_3D_EN, enable, CMDLIST_WRITE);
}

static void dpu_hw_3dlut_set(struct dpu_hw_blk *hw,
		struct dpu_lut_3d_cfg_v1 *tbl)
{
	int i;
	uint32_t val;
	DPU_COLOR_DEBUG("3dlut set\n");
	DPU_REG_WRITE(hw, DPU_LUT_3D_DEBUG_MODE, 0, CMDLIST_WRITE);
	for (i = 0; i < 17; i++) {
		DPU_REG_WRITE(hw, ENTRY_BASE_0 + (i << 2), tbl->entry[i], CMDLIST_WRITE);
	}
	for (i = 0; i < 16; i++) {
		DPU_REG_WRITE(hw, INTER_RECIPROCAL_BASE_0 + (i << 2), tbl->inter_reciprocal[i], CMDLIST_WRITE);
	}
	for (i = 0; i < (LUT_3D_SIZE >> 1); i++) {
		val = 0;
		val = MERGE_BITS(val, tbl->lut_3d[i << 1],
				DPU_LUT_3D_LUT_3D_COEFREG_0_R_SHIFT, DPU_LUT_3D_LUT_3D_COEFREG_0_R_LENGTH);
		val = MERGE_BITS(val, tbl->lut_3d[(i << 1) + 1],
				DPU_LUT_3D_LUT_3D_COEFREG_0_G_SHIFT, DPU_LUT_3D_LUT_3D_COEFREG_0_G_LENGTH);
		DPU_REG_WRITE_NO_LOG_CMDLIST(hw, DPU_LUT_3D_LUT_3D_COEFREG_0_R_OFFSET + (i << 2), val, CMDLIST_WRITE);
	}
}

void dpu_hw_post_3dlut_set(struct dpu_hw_blk *hw,
		struct postpq_hw_cfg *hw_cfg)
{
	struct dpu_lut_3d_cfg_v1 *tbl;

	if (!hw) {
		DPU_ERROR("invalid hw %pK\n", hw);
		return;
	}

	if (!hw_cfg->data)
		return;

	if (hw_cfg->len != sizeof(*tbl)) {
		DPU_ERROR("invalid data size %d, expected size %lu\n",
				hw_cfg->len, sizeof(*tbl));
	}

	tbl = hw_cfg->data;
	dpu_hw_3dlut_set(hw, tbl);
}

void dpu_hw_pre_3dlut_set(struct dpu_hw_blk *hw,
		struct prepq_hw_cfg *hw_cfg, struct layer_config *config)
{
	struct dpu_lut_3d_cfg_v1 *tbl;

	if (!hw) {
		DPU_ERROR("invalid hw %pK\n", hw);
		return;
	}

	if (!hw_cfg->data)
		return;

	if (hw_cfg->len != sizeof(*tbl)) {
		DPU_ERROR("invalid data size %d, expected size %lu\n",
				hw_cfg->len, sizeof(*tbl));
	}

	tbl = hw_cfg->data;
	dpu_hw_3dlut_set(hw, tbl);
}

void dpu_hw_3dlut_flush(struct dpu_hw_blk *hw, bool use_cpu, struct layer_config *config)
{
	if (!hw) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	if (use_cpu) {
		DPU_REG_WRITE(hw, DPU_LUT_3D_LUT_CFG_DONE, 1, DIRECT_WRITE);
	} else {
		DPU_REG_WRITE(hw, DPU_LUT_3D_LUT_CFG_DONE, 1, CMDLIST_WRITE);
	}

	DPU_COLOR_DEBUG("done\n");
}

void dpu_hw_3dlut_get(struct dpu_hw_blk *hw, void *data)
{
	int i;
	uint32_t val;
	struct dpu_lut_3d_cfg_v1 *tbl_data;

	if (!hw || !data) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	/* In 3dlut debug mode, after reading a number
	 * the addr will be accumulated by itself.
	 * Not truely support reading reg based addr index
	 */
	tbl_data = (struct dpu_lut_3d_cfg_v1 *)data;
	DPU_REG_WRITE(hw, DPU_LUT_3D_DEBUG_MODE, 1, CMDLIST_WRITE);

	for (i = 0; i < (LUT_3D_SIZE >> 1); i++) {
		val = DPU_REG_READ(hw, DPU_LUT_3D_LUT_3D_COEFREG_0_R_OFFSET);
		tbl_data->lut_3d[i << 1] =  val & 0xFFF;
		tbl_data->lut_3d[(i << 1) + 1] =  (val >> 16) & 0xFFF;
	}
}

void dpu_hw_post_3dlut_get_flag(struct dpu_hw_blk *hw, bool *pong)
{
	uint32_t val = 0;
	if (!hw || !pong) {
		DPU_ERROR("invalid parameter\n");
		return;
	}

	val = DPU_REG_READ(hw, DPU_LUT_3D_PING_PANG_FLAG);
	*pong = val & 0x1;

	DPU_COLOR_DEBUG("done\n");
}

void dpu_hw_3dlut_status_dump(struct dpu_hw_blk *hw)
{
	dpu_lut_3d_lut_3d_en_t en_ctrl;

	if (!hw) {
		DPU_ERROR("invalid hw\n");
		return;
	}

	en_ctrl.val = DPU_REG_READ(hw, DPU_LUT_3D_LUT_3D_EN);

	DPU_COLOR_INFO("3dlut: en=%d\n", en_ctrl.reg.lut_3d_en);
}
