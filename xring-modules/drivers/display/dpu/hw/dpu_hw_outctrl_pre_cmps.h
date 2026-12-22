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

#ifndef _DPU_HW_OUTCTRL_PRE_CMPS_H_
#define _DPU_HW_OUTCTRL_PRE_CMPS_H_

#include "dpu_hw_parser.h"
#include "dpu_hw_common.h"
#include "dpu_hw_outctrl_pre_cmps_ops.h"
#include "dpu_hw_post_pipe_top_ops.h"

/**
 * dpu_hw_outctrl_pre_cmps_ops - the virtual function table of outctrl_pre_cmps class
 */
struct dpu_hw_outctrl_pre_cmps_ops {
	/**
	 * port_config - config pre_cmps module
	 * @hw: the pointer of pre_cmps hardware block
	 * @cfg: parameters of post_pipe_cfg
	 */
	void (*port_config)(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);

	/**
	 * enable - enable or disable the post inspect module
	 * @hw: the post_inspect hardware pointer
	 * @enable: true for enabling or false for disabling
	 */
	void (*inspect_enable)(struct dpu_hw_blk *hw, bool enable);
	/**
	 * set_hist - set inspect table
	 * @hw: the post_inspect hardware pointer
	 * @hw_cfg: pointer to postpq_hw_cfg
	 */
	void (*inspect_set)(struct dpu_hw_blk *hw,
		struct postpq_hw_cfg *hw_cfg);
	/**
	 * get_hist - get inspect collected data
	 * @hw: the post_inspect hardware pointer
	 * @data: the collectd data from inspect
	 */
	void (*inspect_get)(struct dpu_hw_blk *hw, void *data);

	/**
	 * status_dump - hw status dump
	 * @hw: the post_inspect hardware pointer
	 */
	void (*inspect_status_dump)(struct dpu_hw_blk *hw);

	/**
	 * status_dump - dump hw status for debug
	 * @hw: the post_inspect hardware pointer
	 */
	void (*status_dump)(struct dpu_hw_blk *hw);
};

/**
 * dpu_hw_outctrl_pre_cmps - outctrl_pre_cmps hardware object
 * @hw: the outctrl_pre_cmps hardware info
 * @blk_cap: the outctrl_pre_cmps hardware resource and capability
 * @ops: the outctrl_pre_cmps function table
 */
struct dpu_hw_outctrl_pre_cmps {
	struct dpu_hw_blk hw;
	const struct dpu_hw_base *blk_cap;

	struct dpu_hw_outctrl_pre_cmps_ops ops;
};

static inline struct dpu_hw_outctrl_pre_cmps *to_dpu_hw_outctrl_pre_cmps(
		struct dpu_hw_blk *hw)
{
	return container_of(hw, struct dpu_hw_outctrl_pre_cmps, hw);
}

/**
 * dpu_hw_outctrl_pre_cmps_init - init one outctrl_pre_cmps hw block with its capability
 * @base: the outctrl_pre_cmps capability pointer to indicate the capability
 * @base_mem: dpu base memory info
 *
 * Return: valid hw block pointer on success, error pointer on failure
 */
struct dpu_hw_blk *dpu_hw_outctrl_pre_cmps_init(
		struct dpu_hw_base *base,
		struct dpu_iomem *base_mem);

/**
 * dpu_hw_outctrl_pre_cmps_deinit - deinit one outctrl_pre_cmps hw block with base hw block pointer
 * @hw: base hw block pointer
 */
void dpu_hw_outctrl_pre_cmps_deinit(struct dpu_hw_blk *hw);

#endif /* _DPU_HW_OUTCTRL_PRE_CMPS_H_ */
