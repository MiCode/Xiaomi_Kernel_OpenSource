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

#ifndef _DSI_TMG_H_
#define _DSI_TMG_H_

#include "hw/dsi_tmg_hw.h"

/**
 * dsi_tmg - dsi tmg structure
 * @tmg_hw: tmg hardware instance
 */
struct dsi_tmg {
	struct dsi_tmg_hw tmg_hw;
};

/**
 * dsi_tmg_frame_update - Update timing engine config.
 * @tmg: The dsi tmg phandle.
 * @cfg: The pointer of tmg configure.
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_tmg_frame_update(struct dsi_tmg *tmg, struct dsi_tmg_cfg *cfg);

/**
 * dsi_tmg_id_get - Get the timing engine hardware id.
 * @tmg: The phandle of dsi tmg.
 *
 * Return: hardware id or a negative number on failure.
 */
int dsi_tmg_id_get(struct dsi_tmg *tmg);

/**
 * dsi_tmg_create - create a tmg instance by given tmg of node
 * @pdev: the dsi platform device phandle
 * @np: the tmg of node phanlde
 *
 * Return: dsi tmg pointer on success, error pointer on failure.
 */
struct dsi_tmg *dsi_tmg_create(struct platform_device *pdev,
		struct device_node *np);

/**
 * dsi_obuf_create - create a obuf instance by given obuf of node
 * @pdev: the dsi platform device phandle
 * @np: the tmg of node phanlde
 * @tmg: dsi tmg pointer
 *
 * Return: 0 on success, otherwise on failure.
 */
int dsi_obuf_create(struct platform_device *pdev,
		struct device_node *np, struct dsi_tmg *tmg);

/**
 * dsi_tmg_destroy - destroy a tmg instance and release reserved resources.
 * @tmg: the dsi tmg phandle
 */
void dsi_tmg_destroy(struct dsi_tmg *tmg);

/**
 * dsi_tmg_enable - enable the tmg engine
 * @tmg: the dsi tmg phandle
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_tmg_enable(struct dsi_tmg *tmg);

/**
 * dsi_tmg_destroy - disable the tmg engine
 * @tmg: the dsi tmg phandle
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_tmg_disable(struct dsi_tmg *tmg);

/**
 * dsi_tmg_hw_init - init the timing engine hardware
 * @tmg: the dsi tmg phandle
 * @cfg: the pointer of tmg configure
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_tmg_hw_init(struct dsi_tmg *tmg, struct dsi_tmg_cfg *cfg);

/**
 * dsi_tmg_partial_update - update the roi tmg cfg
 * @tmg: the dsi tmg phandle
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_tmg_partial_update(struct dsi_tmg *tmg, struct dsi_tmg_cfg *cfg);

/**
 * dsi_tmg_ulps_enter - enter the ulps mode（only for video mode）
 * @tmg: the pointer of timing generator
 * @cfg: the config data pointer of timing generator
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_tmg_ulps_enter(struct dsi_tmg *tmg, struct dsi_tmg_cfg *cfg);

/**
 * ulps_exit - exit the ulps mode（only for video mode）
 * @tmg: the pointer of timing generator
 * @transfer_type: use cpu or cmdlist, only valid in cmd send.
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_tmg_ulps_exit(struct dsi_tmg *tmg, u8 transfer_type);

/**
 * dsi_tmg_timestamp_get - get tmg timie stamp, uint: ns
 * @tmg: the pointer of timing generator
 * Return: timestamp.
 */
u64 dsi_tmg_timestamp_get(struct dsi_tmg *tmg);

/**
 * dsi_tmg_dyn_freq_update - update tmg timing for dynamic frequency
 * @tmg: the pointer of timing generator
 * @cfg: dsi tmg config
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_tmg_dyn_freq_update(struct dsi_tmg *tmg, struct dsi_tmg_cfg *cfg);

/**
 * dsi_tmg_doze_enable - enable the tmg doze feature
 * @tmg: the dsi tmg phandle
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_tmg_doze_enable(struct dsi_tmg *tmg);

/**
 * dsi_tmg_debug_v_check - check the tmg debug_v information
 * @tmg: the dsi tmg phandle
 *
 * Return: true on debug_v abnormal.
 */
bool dsi_tmg_debug_v_check(struct dsi_tmg *tmg);

/**
 * dsi_tmg_status_dump - dump the tmg debug information
 * @tmg: the dsi tmg phandle
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_tmg_status_dump(struct dsi_tmg *tmg);

/**
 * dsi_obuf_status_dump - dump the obuf debug information
 * @tmg: the dsi tmg phandle
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_obuf_status_dump(struct dsi_tmg *tmg);

/**
 * dsi_tmg_hw_deep_lp11_en - enable deep lp11 function
 * @tmg: the dsi tmg phandle
 * @enable: enable or disable deep lp11 function
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_tmg_hw_deep_lp11_en(struct dsi_tmg *tmg, bool enable);

/**
 * dsi_tmg_suspend_set - set suspend function
 * @tmg: the dsi tmg phandle
 * @enable: enable or disable suspsend function
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_tmg_suspend_set(struct dsi_tmg *tmg, u8 enable);

/**
 * dsi_tmg_at_once_update - update tmg at once config,
 * the at_once should triggerd after config ready.
 *
 * @tmg: the dsi tmg phandle
 * @cfg: dsi tmg config
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_tmg_at_once_update(struct dsi_tmg *tmg, struct dsi_tmg_cfg *cfg);

/**
 * dsi_tmg_ipi_hsync_mask - set tmg ipi hsync function
 * @tmg: the dsi tmg phandle
 * @cfg: the config data pointer of timing generator
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_tmg_ipi_hsync_mask(struct dsi_tmg *tmg, struct dsi_tmg_cfg *cfg);

/**
 * dsi_tmg_ipi_hsync_get - get tmg ipi hsync function
 * @tmg: the dsi tmg phandle
 *
 * Return: reg value on success or a negative number on failure.
 */
int dsi_tmg_ipi_hsync_get(struct dsi_tmg *tmg);

/**
 * dsi_tmg_te_det_sel_force_update - force update TE detect selection
 * @tmg: the dsi tmg phandle
 * @te_sel: TE source selection (e.g. TMG_TE_NO_DETECT)
 *
 * CPU direct write with force pulse, takes effect immediately.
 *
 * Return: 0 on success or a negative number on failure.
 */
int dsi_tmg_te_det_sel_force_update(struct dsi_tmg *tmg, enum dsi_tmg_te_source te_sel);

#endif
