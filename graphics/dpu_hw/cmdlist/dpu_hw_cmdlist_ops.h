/* SPDX-License-Identifier: GPL-2.0-only */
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

#ifndef _DPU_HW_CMDLIST_OPS_H_
#define _DPU_HW_CMDLIST_OPS_H_

#include "dpu_cmdlist_priv.h"

/**
 * cmdlist_outp32 - write cmdlist reg value
 * @cmdlist: the pointer of struct cmdlist_base
 * @offset: offset of reg
 * @val: the write value
 */
void cmdlist_outp32(struct cmdlist_base *cmdlist, uint32_t offset, uint32_t val);

/**
 * cmdlist_inp32 - read cmdlist reg value
 * @offset: offset of reg
 */
uint32_t cmdlist_inp32(struct cmdlist_base *cmdlist, uint32_t offset);

/**
 * cmdlist_first_addr_setup - set cmdlist_ch(ch_id) first node addr
 * @ch_id: cmdlist channel id, range 0-12
 * @phy_addr: first_node physical addr
 */
void cmdlist_first_addr_setup(struct cmdlist_base *cmdlist, uint8_t ch_id, uint64_t phy_addr);

/**
 * cmdlist_first_layer_y_setup - set the first layer y pos
 * @ch_id: cmdlist channel id, range 0-12
 * @y: layer y pos
 */
void cmdlist_first_layer_y_setup(struct cmdlist_base *cmdlist, uint8_t ch_id, uint16_t y);

/**
 * cmdlist_config_enable - set cmdlist config enable
 * @ch_id: cmdlist channel id, range 0-12
 * @enable: enable cmdlist config
 */
void cmdlist_config_enable(struct cmdlist_base *cmdlist, uint8_t ch_id, bool enable);

/**
 * cmdlist_qos_config - set cmdlist qos
 * @ch_id: cmdlist channel id, range 0-12
 * @qos: qos value
 */
void cmdlist_qos_config(struct cmdlist_base *cmdlist, uint8_t ch_id, uint32_t qos);

/**
 * cmdlist_dbg_enable - enable or disable cmdlist dbg irq
 * @enable: mask or unmask the cmdlist dbg irq
 */
void cmdlist_dbg_enable(struct cmdlist_base *cmdlist, bool enable);

/**
 * cmdlist_dbg_clear - clear cmdlist dbg irq raw status
 */
void cmdlist_dbg_clear(struct cmdlist_base *cmdlist);

/**
 * cmdlist_dbg_save - return cmdlist dbg irq raw status
 */
uint32_t cmdlist_dbg_save(struct cmdlist_base *cmdlist);
#endif
