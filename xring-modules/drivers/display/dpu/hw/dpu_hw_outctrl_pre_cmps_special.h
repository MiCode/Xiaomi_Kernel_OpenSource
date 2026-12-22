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

#ifndef _DPU_HW_OUTCTRL_PRE_CMPS_SPECIAL_H_
#define _DPU_HW_OUTCTRL_PRE_CMPS_SPECIAL_H_

#include "dpu_hw_parser.h"
#include "dpu_hw_common.h"
#include "dpu_hw_outctrl_pre_cmps_special_ops.h"
#include "dpu_hw_post_pipe_top_ops.h"

/**
 * dpu_hw_outctrl_pre_cmps_special_ops - the virtual function table of outctrl_pre_cmps class
 */
struct dpu_hw_outctrl_pre_cmps_special_ops {
	/**
	 * obuf_crossbar_config - config obuf crossbar
	 * @hw: the pointer of pre_cmps_special hardware block
	 * @cfg: parameters of post_pipe_cfg
	 */
	void (*obuf_crossbar_config)(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

	/**
	 * dsc_crossbar_config - config dsc crossbar
	 * @hw: the pointer of pre_cmps_special hardware block
	 * @cfg: parameters of post_pipe_cfg
	 */
	void (*dsc_crossbar_config)(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

	/**
	 * dsc_enable - enable dsc in outctrl
	 * @hw: the pointer of pre_cmps_special hardware block
	 * @cfg: parameters of post_pipe_cfg
	 */
	void (*dsc_enable)(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

	/**
	 * sbs_cfg - config sbs
	 * @hw: the pointer of pre_cmps_special hardware block
	 * @cfg: parameters of post_pipe_cfg
	 */
	void (*sbs_cfg)(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

	/**
	 * tpg_tmg_test_enable - enable tmg test from tpg
	 * @hw: the pointer of pre_cmps_special hardware block
	 * @cfg: parameters of post_pipe_cfg
	 */
	void (*tpg_tmg_test_enable)(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

	/**
	 * dd_crossbar_config - config dd crossbar
	 * @hw: the pointer of pre_cmps_special hardware block
	 * @cfg: parameters of post_pipe_cfg
	 */
	void (*dd_crossbar_config)(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

	/**
	 * outctrl_status_dump - dump outctrl status
	 * @pre0_cmps0_hw: the pointer of pre0_cmps0 hardware block
	 * @pre1_cmps1_hw: the pointer of pre1_cmps1 hardware block
	 */
	void (*outctrl_status_dump)(struct dpu_hw_blk *pre0_cmps0_hw,
			struct dpu_hw_blk *pre1_cmps1_hw);
};

/**
 * dpu_hw_outctrl_pre_cmps - outctrl_pre_cmps hardware object
 * @hw: the outctrl_pre_cmps hardware info
 * @blk_cap: the outctrl_pre_cmps hardware resource and capability
 * @ops: the outctrl_pre_cmps function table
 */
struct dpu_hw_outctrl_pre_cmps_special {
	struct dpu_hw_blk hw;
	const struct dpu_hw_base *blk_cap;

	struct dpu_hw_outctrl_pre_cmps_special_ops ops;
};

static inline struct dpu_hw_outctrl_pre_cmps_special *to_dpu_hw_outctrl_pre_cmps_special(
		struct dpu_hw_blk *hw)
{
	return container_of(hw, struct dpu_hw_outctrl_pre_cmps_special, hw);
}

/**
 * dpu_hw_outctrl_pre_cmps_special_init - init one outctrl_pre_cmps hw block with its capability
 * @base: the outctrl_pre_cmps caps pointer to indicate the capability
 * @base_mem: dpu base memory info
 *
 * Return: valid hw block pointer on success, error pointer on failure
 */
struct dpu_hw_blk *dpu_hw_outctrl_pre_cmps_special_init(
		struct dpu_hw_base *base,
		struct dpu_iomem *base_mem);

/**
 * dpu_hw_outctrl_pre_cmps_special_deinit - deinit one hw block with base hw block pointer
 * @hw: base hw block pointer
 */
void dpu_hw_outctrl_pre_cmps_special_deinit(struct dpu_hw_blk *hw);

#endif /* _DPU_HW_OUTCTRL_PRE_CMPS_SPECIAL_H_ */
