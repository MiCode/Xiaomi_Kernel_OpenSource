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

#ifndef _DPU_CMDLIST_NODE_H_
#define _DPU_CMDLIST_NODE_H_

#include "dpu_cmdlist_common.h"

enum CMDLIST_NODE_TYPE {
	NORMAL_TYPE = 0,
	LAST_TYPE = 1,
	PENDING_TYPE = 2,
	NOP_TYPE = 4,
};

bool is_cmdlist_node(int64_t id);
bool is_cmdlist_node_unused(int64_t id);
uint8_t get_cmdlist_ch(int64_t id);

/**
 * cmdlist_node_create - create a node for cmdlist_ch(ch_id)
 * @ch_id: index of cmdlist_channel
 * @nod_type: the type of this node
 * @nod_len: the length of this node buffer
 * @wait_event: which HW event this node should wait
 */
int64_t cmdlist_node_create(uint8_t ch_id, uint8_t nod_type, uint64_t wait_event,
		enum cmdlist_top_subsys type);

/**
 * cmdlist_node_delete - delete a node for cmdlist_ch(id)
 * @id: index of cmdlist_channel
 */
int cmdlist_node_delete(int64_t id);

/**
 * cmdlist_node_config - fill node buffer with reg_addr and reg_value
 * @id: id of a node
 * @reg_addr: reg offset of dpu_base
 * @value: value of reg
 */
int cmdlist_node_config(int64_t id, uint32_t reg_addr, uint32_t value);

/**
 * cmdlist_node_same_config - to config same reg with diff value
 * @id: id of a node
 * @reg_addr: reg offset of dpu_base
 * @value: value of reg
 */
int cmdlist_node_same_config(int64_t id, uint32_t reg_addr, uint32_t value);

/**
 * cmdlist_cfg_rdy_set - set cmdlist_xxx_cfg_rdy of this node
 * @id: id of a node
 * @cfg_rdy: cmdlist_xxx_cfg_rdy
 */
int cmdlist_cfg_rdy_set(int64_t id, uint32_t cfg_rdy);

/**
 * cmdlist_wait_event_update - update wait_event of this node
 * @id: id of a node
 * @wait_event: which HW event this node should wait
 */
int cmdlist_wait_event_update(int64_t id, uint64_t wait_event);

/**
 * cmdlist_node_type_update - update node type of this node
 * @id: id of a node
 * @node_type: which HW event this node should wait
 */
int cmdlist_node_type_update(int64_t id, uint8_t node_type);

/**
 * cmdlist_cfg_rdy_set - set cmdlist_xxx_cfg_rdy of this node
 * @id: id of a node
 * @y: layer y pos
 */
int cmdlist_layer_y_pos_set(int64_t id, uint32_t y);

#endif
