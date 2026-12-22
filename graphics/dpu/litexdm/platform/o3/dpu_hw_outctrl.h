#ifndef _DPU_HW_OUTCTRL_H_
#define _DPU_HW_OUTCTRL_H_

#include "dpu_res_mgr.h"
#include "dpu_log.h"
#include "osal.h"
#include "dpu_hw_common.h"
#include "dpu_hw_cap.h"
#include "dpu_hw_outctrl_pre_cmps_ops.h"
#include "dpu_hw_outctrl_pre_cmps_special_ops.h"

struct dpu_res_mgr_ctx;
struct composer;

struct dpu_pre_cmps_ops {
	/**
	 * port_config - config pre_cmps module
	 * @hw: the pointer of pre_cmps hardware block
	 * @cfg: parameters of post_pipe_cfg
	 */
	void (*port_config)(struct dpu_hw_blk *hw, struct post_pipe_cfg *cfg);
};

/**
 * dpu_pre_cmps_special_ops - the virtual function table of outctrl_pre_cmps class
 */
struct dpu_pre_cmps_special_ops {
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
};

/**
 * dpu_hw_pre_cmps - pre_cmps hardware object
 * @hw: the pre_cmps hardware info
 * @blk_cap: the pre_cmps_cap hardware resource and capability
 * @ops: the pre_cmps function table
 */
struct dpu_hw_pre_cmps {
	struct dpu_hw_blk hw;
	struct dpu_pre_cmps_cap *blk_cap;
	struct dpu_pre_cmps_ops ops;
};

/**
 * dpu_hw_pre_cmps_special - pre_cmps hardware object
 * @hw: the pre_cmps hardware info
 * @blk_cap: the pre_cmps_special_cap hardware resource and capability
 * @ops: the pre_cmps_special_ops function table
 */
struct dpu_hw_pre_cmps_special {
	struct dpu_hw_blk hw;
	struct dpu_pre_cmps_special_cap *blk_cap;
	struct dpu_pre_cmps_special_ops ops;
};

static inline struct dpu_hw_pre_cmps *to_dpu_hw_pre_cmps(
		struct dpu_hw_blk *hw)
{
	return container_of(hw, struct dpu_hw_pre_cmps, hw);
}

static inline struct dpu_hw_pre_cmps_special *to_dpu_hw_pre_cmps_special(
		struct dpu_hw_blk *hw)
{
	return container_of(hw, struct dpu_hw_pre_cmps_special, hw);
}

struct dpu_outctrl_conn {
	struct dpu_hw_pre_cmps *hw_pre_cmps;
	struct dpu_hw_pre_cmps_special *hw_pre0_cmps0_special;
	struct dpu_hw_pre_cmps_special *hw_pre1_cmps1_special;
 };

/**
 * dpu_outctrl_config - outctrol SubSys config
 *
 * @comp: composer
 * @cfg: postpipe config
 */
void dpu_outctrl_config(struct composer *comp, struct post_pipe_cfg *cfg);
/**
 * dpu_hw_pre_cmps_init - init SubSys pre comps hw block
 *
 * @dpu_cap: dpu cap
 * @hw: hw cap idx
 */
struct dpu_hw_blk *dpu_hw_pre_cmps_init(struct dpu_cap *dpu_cap, uint32_t cap_idx);
/**
 * dpu_hw_pre_cmps_inspecial_init - init SubSys pre comps inspecial hw block
 *
 * @dpu_cap: dpu cap
 * @hw: hw cap idx
 */
struct dpu_hw_blk *dpu_hw_pre_cmps_inspecial_init(struct dpu_cap *dpu_cap, uint32_t cap_idx);
/**
 * dpu_hw_pre_cmps_deinit - deinit SubSys pre comps hw block
 *
 * @hw: outctrol SubSys pre comps hw block
 */
void dpu_hw_pre_cmps_deinit(struct dpu_hw_blk *hw);
/**
 * dpu_hw_pre_cmps_special_deinit - deinit SubSys pre comps special hw block
 *
 * @hw: outctrol SubSys pre comps special hw block
 */
void dpu_hw_pre_cmps_special_deinit(struct dpu_hw_blk *hw);
#endif