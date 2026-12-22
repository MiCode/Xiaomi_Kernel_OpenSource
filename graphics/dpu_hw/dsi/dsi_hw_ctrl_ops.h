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

#ifndef _DSI_HW_CTRL_OPS_H_
#define _DSI_HW_CTRL_OPS_H_

#include "dpu_hw_dsi.h"

#define DEFAULT_WAIT_TIMEOUT_MS 25

void dsi_hw_sctrl_phy_reset(struct dpu_hw_blk *hw, struct dsi_ctrl_cfg *cfg);
void dsi_hw_sctrl_deinit(struct dpu_hw_blk *hw, struct dsi_ctrl_cfg *cfg);
int dsi_hw_sctrl_init(struct dpu_hw_blk *hw, struct dsi_ctrl_cfg *cfg);
int dsi_hw_sctrl_ipi_clk_config(struct dpu_hw_blk *hw,
		struct dsi_ctrl_cfg *cfg);
void dsi_hw_sctrl_vg_en(struct dpu_hw_blk *hw, struct dsi_ctrl_cfg *cfg);
void dsi_hw_sctrl_frame_update(struct dpu_hw_blk *hw, struct dsi_ctrl_cfg *cfg);
void dsi_hw_sctrl_dyn_mipi_phy_pll_config(struct dpu_hw_blk *hw, struct dsi_ctrl_cfg *cfg);
void dpu_dsi_ctrl_hw_gen_tx_hdr(struct dpu_hw_blk *hw, struct cri_tx_hdr *hdr);
void dpu_dsi_ctrl_hw_gen_tx_pld(struct dpu_hw_blk *hw, uint32_t payload);
uint32_t dpu_dsi_ctrl_hw_get_rx_hdr(struct dpu_hw_blk *hw, struct cri_rx_hdr *hdr);
uint32_t dpu_dsi_ctrl_hw_get_rx_pld(struct dpu_hw_blk *hw);
int dsi_hw_ctrl_read_pkt_cmd(struct dsi_ctrl_hw_blk *hw, struct dsi_msg *msg, uint32_t wait_timeout);
int dsi_hw_ctrl_partial_update(struct dsi_ctrl_hw_blk *hw, struct partial_parms *cfg);
int dsi_hw_ctrl_deep_lp11_ctrl(struct dsi_ctrl_hw_blk *hw, bool enter);
void dsi_hw_ctrl_dyn_freq_wait_ready(struct dpu_hw_blk *hw, struct dsi_ctrl_cfg *cfg);
/**
 * dsi_hw_sctrl_phy_pll_config - config the phy pll of sctrl
 * @hw: the pointer of sctrl dpu hw blk
 * @cfg: the pointer of dsi controller config
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_hw_sctrl_phy_pll_config(struct dpu_hw_blk *hw,
		struct dsi_ctrl_cfg *cfg);

/**
 * dsi_hw_sctrl_dyn_freq_wait_pll_lock - wait sctrl pll lock
 * @hw: the pointer of sctrl dpu hw blk
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_hw_sctrl_dyn_freq_wait_pll_lock(struct dpu_hw_blk *hw);

/**
 * dsi_hw_sctrl_dyn_freq_wait_pll_unlock - wait sctrl pll unlock
 * @hw: the pointer of sctrl dpu hw blk
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_hw_sctrl_dyn_freq_wait_pll_unlock(struct dpu_hw_blk *hw);

/**
 * dsi_hw_sctrl_dyn_freq_wait_phy_ready - wait sctrl phy ready
 * @hw: the pointer of sctrl dpu hw blk
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_hw_sctrl_dyn_freq_wait_phy_ready(struct dpu_hw_blk *hw);

/**
 * dsi_hw_sctrl_pll_fracn_cfg_update_enable - update sctrl phy fracn config
 * @hw: the pointer of sctrl dpu hw blk
 * @enable: true to enable, false to disable
 * Return: 0 on success or a negative number on failure.
 */
void dsi_hw_sctrl_pll_fracn_cfg_update_enable(struct dpu_hw_blk *hw, bool enable);

void dsi_hw_ctrl_deinit(struct dsi_ctrl_hw_blk *hw, struct dsi_ctrl_cfg *cfg);
int dsi_hw_ctrl_clk_cfg(struct dsi_ctrl_hw_blk *hw, struct dsi_ctrl_cfg *cfg);
int dsi_hw_ctrl_ulps_enter(struct dsi_ctrl_hw_blk *hw, struct dsi_ctrl_cfg *cfg);
int dsi_hw_ctrl_ulps_exit(struct dsi_ctrl_hw_blk *hw, struct dsi_ctrl_cfg *cfg);

int dsi_hw_ctrl_enable(struct dsi_ctrl_hw_blk *hw, struct dsi_ctrl_cfg *cfg);
int dsi_hw_ctrl_disable(struct dsi_ctrl_hw_blk *hw, struct dsi_ctrl_cfg *cfg);
void dsi_hw_ctrl_reset(struct dsi_ctrl_hw_blk *hw);

int dsi_hw_ctrl_init_phy(struct dsi_ctrl_hw_blk *hw, struct dsi_ctrl_cfg *cfg);

int dsi_hw_init(struct dsi_ctrl_hw_blk *hw, struct dsi_ctrl_cfg *cfg);
int dsi_hw_wait_ready(struct dsi_ctrl_hw_blk *hw, struct dsi_ctrl_cfg *cfg);

int dsi_hw_ctrl_send_pkt(struct dsi_ctrl_hw_blk *hw, struct dsi_msg *msg);
int dsi_hw_ctrl_read_pkt(struct dsi_ctrl_hw_blk *hw, struct dsi_msg *msg, uint32_t wait_timeout);
int dsi_hw_ctrl_cmdlist_send(struct dsi_ctrl_hw_blk *hw, struct dsi_cmds *cmds);
int dsi_hw_ctrl_send_pkt_by_cmdlist(struct dsi_ctrl_hw_blk *hw,
		struct dsi_msg *msg);

/**
 * dsi_hw_ctrl_mipi_freq_update - update mipi frequency
 * @hw: the pointer of ctrl hw blk
 * @cfg: the pointer of dsi controller config
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_hw_ctrl_mipi_freq_update(struct dsi_ctrl_hw_blk *hw,
		struct dsi_ctrl_cfg *cfg);

/**
 * dsi_hw_debug - for dsi debug interface
 * @hw: the pointer of ctrl hw blk
 * @type: debug funcion select
 * @parm_cnt: parameters count
 * @parm: debug parmeters
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_hw_debug(struct dsi_ctrl_hw_blk *hw,
		enum dsi_debug type, uint8_t parm_cnt, uint8_t *parm);

/**
 * dsi_hw_status_dump - dump all DSI status registers (ctrl + sctrl)
 * @hw: the pointer of ctrl hw blk
 */
void dsi_hw_status_dump(struct dsi_ctrl_hw_blk *hw);

/**
 * dsi_hw_check_ulps_state - check ulps state
 *
 * @ctrl_hw_blk：the pointer of ctrl hw blk
 * @enter: enter or exit
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_hw_check_ulps_state(struct dsi_ctrl_hw_blk *ctrl_hw_blk, uint8_t enter);

/**
 * dsi_hw_ctrl_cri_is_busy
 *
 * @hw: the pointer of ctrl hw blk
 * @timeout_ms: threshold for timeout
 * Return: 0 on success or a negative number on failure.
 */
int dsi_hw_ctrl_cri_is_busy(struct dsi_ctrl_hw_blk *hw, uint32_t timeout_ms);

int dsi_hw_ctrl_tx_ctrl(struct dsi_ctrl_hw_blk *hw, uint8_t cri_mode, uint8_t cri_hold);

int dsi_hw_ctrl_read_pkt_pre_tx(struct dsi_ctrl_hw_blk *hw, struct dsi_msg *msg);

int dsi_hw_ctrl_dsi_mode_ctrl(struct dsi_ctrl_hw_blk *hw, enum ipi_mode_ctrl mode, int timeout_us);

void dsi_hw_ctrl_dsi_mode_set(struct dsi_ctrl_hw_blk *hw,
		enum ipi_mode_ctrl mode);

int dsi_hw_ctrl_dsi_mode_wait(struct dsi_ctrl_hw_blk *hw,
		enum ipi_mode_ctrl mode, int timeout_us);

int dsi_hw_ctrl_dsi_mode_check(struct dsi_ctrl_hw_blk *hw, enum ipi_mode_ctrl mode);

void dsi_hw_ctrl_perf_get(struct dsi_ctrl_perf *ctrl_perf);

/*
 * dsi_hw_ctrl_deep_lp11_status
 * Check if the DSI controller is in deep LP11 mode.
 *
 * @hw: the pointer of ctrl hw blk
 *
 * Return: 0 if the controller is not in deep LP11 mode,
 * return 1 if the controller is in deep LP11 mode, otherwise return -1.
 */
int dsi_hw_ctrl_deep_lp11_status(struct dsi_ctrl_hw_blk *hw);

#endif /* _DSI_HW_CTRL_OPS_H_ */
