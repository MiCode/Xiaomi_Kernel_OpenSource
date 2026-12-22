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

#ifndef _DPU_FlOW_CTRL_H_
#define _DPU_FlOW_CTRL_H_

#include <linux/types.h>
#include <drm/drm_atomic.h>
#include <drm/drm_fourcc.h>

#include "dpu_kms.h"
#include "dpu_hw_format.h"
#include "dpu_hw_obuf.h"
#include "dpu_hw_rdma_ops.h"
#include "dpu_hw_wb_ops.h"
#include "dpu_hw_dmmu_tbu_ops.h"

enum dpu_flow_line_buf_level_type {
	FLOW_OBUF_LEVEL_DSI = 0,
	FLOW_OBUF_LEVEL_DP,
	FLOW_LBUF_LEVEL_RDMA,
	FLOW_LBUF_LEVEL_WB,
};

enum dpu_flow_qos_type {
	FLOW_QOS_CMDLIST = 0,
	FLOW_QOS_MMU,
	FLOW_QOS_DSC_RDMA,
	FLOW_QOS_DSC_WDMA,
	FLOW_QOS_WB_WDMA,
	FLOW_QOS_RCH_RDMA,
	FLOW_QOS_MAX,
};

/**
 * obuf_depth_info - dpu obuf depth information used for line buf level calculate
 * @obufen: obuffer mem used information
 * @fps: frame rate of panel
 * @vtotal: vtotal
 * @width: width of panel
 * @bpp: input format bpp of obuf
 * @sbs_en: side by side mode
 */
struct obuf_depth_info {
	u32 obufen;
	u32 fps;
	u32 vtotal;
	u32 width;
	u32 bpp;
	u32 obuf_id;
	bool sbs_en;
};

struct dpu_hw_ub_ops {
	/**
	 * ub_config - config ub register
	 */
	void (*ub_config)(void);
};

struct dpu_hw_tpc_ops {
	/**
	 * tpc_config - config TPC all
	 * @part_id: partion id of dpuX
	 */
	void (*tpc_config)(u32 part_id);
};

struct dpu_hw_buf_lvl_ops {
	/**
	 * dsi_obuf_line_buf_config - config dsi obuffer level
	 * @hw: the dsi tmg hardware pointer
	 * @obuffer: the obuffer parameter to config
	 */
	void (*dsi_obuf_level_config)(struct dpu_hw_blk *hw,
			struct obuf_parms *obuf);
	/**
	 * dp_obuf_line_buf_config - config dp obuffer level
	 * @hw: the dp tmg hardware pointer
	 * @obuffer: the obuffer parameter to config
	 */
	void (*dp_obuf_level_config)(struct dpu_hw_blk *hw,
			struct obuf_parms *obuf);

	/**
	 * rch_line_buf_config - config rch buffer level
	 * @hw: the rch rdma hardware pointer
	 */
	void (*rch_line_buf_level_config)(struct dpu_hw_blk *hw);
};

/**
 * dpu_flow_ctrl - dpu flow control structure
 * @qos_ops: qos config options
 * @tpc_ops: tpc config options
 * @buffer_level_ops: buffer level config options
 * @dev: drm device
 */
struct dpu_flow_ctrl {
	struct dpu_hw_buf_lvl_ops buf_lvl_ops;
	struct dpu_hw_tpc_ops tpc_ops;
	struct dpu_hw_ub_ops ub_ops;
	struct drm_device *dev;
};

/**
 * dpu_flow_qos_get - dpu qos get interface for other dpu module
 * @qos_master_type: source module type
 * @input_data: input data for qos get
 * @output_data: output qos data
 */
void dpu_flow_qos_get(u32 qos_master_type, void *input_data, void *output_data);

/**
 * dpu_flow_line_buf_level_cfg - dpu buffer level config interface for other dpu module
 * @flow_ctrl: flow control structure
 * @hw: hardware pointer of source module
 * @buffer_level_type: source module type
 * @data: paramters from source module to calculate buffer level
 */
void dpu_flow_line_buf_level_cfg(struct dpu_flow_ctrl *flow_ctrl, struct dpu_hw_blk *hw,
		u32 buffer_level_type, void *data);

/**
 * dpu_flow_static_module_cfg - tpc and ub module config
 * @flow_ctrl: pointer of flow control pointer
 * @part_id: partion id of dpuX
 */
void dpu_flow_static_module_cfg(struct dpu_flow_ctrl *flow_ctrl, u32 part_id);

/**
 * dpu_flow_ctrl_init - initlize flow control structure
 * @flow_ctrl: pointer of flow control pointer
 * @dev: drm device
 */
int dpu_flow_ctrl_init(struct dpu_flow_ctrl **flow_ctrl, struct drm_device *dev,
		struct dpu_kms *dpu_kms);

/**
 * dpu_flow_ctrl_deinit - deinit flow control
 * @flow_ctrl: pointer of flow control pointer
 */
int dpu_flow_ctrl_deinit(struct dpu_flow_ctrl *flow_ctrl);

/**
 * dpu_flow_ctrl_get - get flow ctrl pointer
 * @dev: drm device
 */
struct dpu_flow_ctrl *dpu_flow_ctrl_get(struct drm_device *drm_dev);

#endif /* _DPU_FlOW_CTRL_H_ */
