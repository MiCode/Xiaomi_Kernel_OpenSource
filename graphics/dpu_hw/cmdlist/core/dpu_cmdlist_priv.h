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

#ifndef _DPU_CMDLIST_PRIV_H_
#define _DPU_CMDLIST_PRIV_H_

#include "dpu_cmdlist_common.h"

/**
 * frame_node - cmdlist_node in frame
 * @frame_head: head in frame channel
 * @node: cmdlist_node
 * @flag: 0 - destroy with frame, (other value) - self-define
 */
struct frame_node {
	struct list_head frame_head;
	s64 node_id;
	uint32_t flag;
};

/**
 * cmdlist_frame - manage each node for a frame
 * @channel_head: head in frame channel
 * @frame_list: list header for each node head
 * @id: cmdlist frame id
 * @commited: cmdlist frame has been commited
 */
struct cmdlist_frame {
	struct list_head channel_head;
	struct list_head frame_list;

	uint32_t id;
	bool commited;
};

/**
 * cmdlist_frame_channel - in order to manage cmdlist frame
 * @list: cmdlist_frame list
 * @lock: protect frames
 * @ch_id: id(index) of frame_channel
 */
struct cmdlist_frame_channel {
	struct list_head list;
	spinlock_t lock;
	uint8_t ch_id;
};


/* 128bit align */
struct cmdlist_item {
	/* cmdlist to dpu config register address */
	struct item_info info;
	/* modules_cfg_data[3] */
	uint32_t data[3];
};

/**
 * mini_node - for mini node
 * @head: the list head
 * @header_addr: the header dma address
 * @header: the header pointer
 * @items: the item pointer
 * @current_index: the current index
*/
struct mini_node {
	struct list_head head;

	dma_addr_t header_addr;
	struct cmdlist_header *header;
	struct cmdlist_item *items;

	uint32_t current_index;
};

/**
 * cmdlist_node - in order to manage cmdlist node
 * @mini_node_list: list head for mini node
 * @header: virtual addr of last node header
 * @header_addr: physical addr of first node buffer
 * @id: node id
 * @mini_node_num: mini node number
 * @last_info: last cfg info of cmdlist_item
 * @wait_event: which HW event this node should wait
 * @cfg_rdy: cmdlist_xxx_cfg_rdy
 * @layer_y_pos: layer y pos
 * @is_y_pos_set: is user set the layer y pos
 * @node_type: node type
 * @is_used: set true if node is used
 * @persistent: true: bind-level node, skip in cmdlist_release
 */
struct cmdlist_node {
	struct list_head mini_node_list;
	struct cmdlist_header *header;
	dma_addr_t header_addr;

	int64_t id;

	int mini_node_num;
	struct item_info last_info;
	uint64_t wait_event;
	uint32_t cfg_rdy;
	uint32_t layer_y_pos;
	bool is_y_pos_set;
	uint8_t node_type;
	bool is_used;
	bool persistent;

	spinlock_t lock;
	void *fence;
};

/**
 * cmdlist_channel - in order to manage cmdlist node
 * @nodes: connect each node
 * @lock: protect nodes
 * @ch_id: id(index) of channel
 * @next_node_id: next reserve node id
 */
struct cmdlist_channel {
	void *nodes[MAX_CHANNEL_NODE];
	spinlock_t lock;
	uint8_t ch_id;
	uint8_t next_node_id;
};

struct cmdlist_id {
	union {
		int64_t id;
		struct {
			uint32_t seq;
			uint8_t channel;
			uint8_t cmdlist_top : 4;
			uint8_t flags : 4;
			uint16_t sync_code;
		};
	};
};

#define MINI_NODE_BUF_SIZE PAGE_SIZE
#define MINI_NODE_CONFIG_LIMIT_IDX (MINI_NODE_BUF_SIZE / sizeof(struct cmdlist_item) - 2)

#define CMDLIST_NODE_FLAG 0x7B01
#define CMDLIST_NODE_USED_FLAG 0x1

struct cleaned_frame_entry {
	u32 frame_id;
	struct cleaned_frame_entry *next;
};

/**
 * cmdlist_base - the must args for cmdlist module
 * @dpu_base: dpu base virtual addr
 * @cmdlist_offset: dpu cmdlist offset of dpu base
 * @channel_count: the num of cmdlist channel
 * @ctl_top_offset: ctl_top offset of dpu base
 * @frame_channel: in order to manage a frame
 * @cmdlist_channels: to manage per cmdlist channel
 * @channel_mask_lock: lock used for cmdlist channel mask
 * @channel_mask: each display's cmdlist channel mask
 * @cleaned_list: linked list of frame IDs cleaned by fd-release path
 * @initialized: is cmdlist initialized ?
 * @type: cmdlist top subsystem type (DPU or VEU)
 */
struct cmdlist_base {
	void __iomem *dpu_base;

	uint32_t cmdlist_offset;
	uint32_t channel_count;
	uint32_t ctl_top_offset;

	struct cmdlist_frame_channel frame_channel;
	struct cmdlist_channel *cmdlist_channels;

	spinlock_t channel_mask_lock;
	uint32_t channel_mask[MAX_PIPELINE_COUNT];

	struct cleaned_frame_entry *cleaned_list;
	bool initialized;
	enum cmdlist_top_subsys type;
};

struct cmdlist_base *get_cmdlist_instance(enum cmdlist_top_subsys type);

void release_cmdlist_instance(void);

/**
 * cmdlist_alloc_mini_node - alloc mini node
 * @node: ptr of node
*/
int cmdlist_alloc_mini_node(struct cmdlist_node *node);

/**
 * get_cmdlist_node - check and get node by node_id
 * @id: id of a node
 */
struct cmdlist_node *get_cmdlist_node(int64_t id);

/**
 * cmdlist_node_commit - commit node
 * @node: ptr of node
*/
int cmdlist_node_commit(struct cmdlist_node *node);

/**
 * cmdlist_node_commit_cpu - commit node by cpu
 * @node: ptr of node
*/
int cmdlist_node_commit_cpu(struct cmdlist_node *node);

/**
 * cmdlist_node_dump - dump reg info in this node
 * @node: ptr of node
 */
void cmdlist_node_dump(struct cmdlist_node *node);

/**
 * get_cmdlist_frame - check and get frame by frame_id
 * @cid: id of a frame
*/
struct cmdlist_frame *get_cmdlist_frame(struct cmdlist_id cid);

#endif
