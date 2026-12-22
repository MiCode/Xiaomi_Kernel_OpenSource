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

#ifndef _DPU_CMDLIST_FRAME_MGR_H_
#define _DPU_CMDLIST_FRAME_MGR_H_

#include "dpu_cmdlist_common.h"

/**
 * cmdlist delete type
 * DELETE_WITH_FRAME: delete cmdlist node with frame
 * USED_BY_FRAME: delete cmdlist node by user
 */
enum delete_type {
	DELETE_WITH_FRAME,
	USED_BY_FRAME,
};

struct cmdlist_base;
struct cmdlist_frame;
/**
 * cmdlist_frame_create - create a frame for one frame
 */
int64_t cmdlist_frame_create(enum cmdlist_top_subsys type);

/**
 * cmdlist_frame_node_append - add a node to this frame
 * @frame_id: id of this frame
 * @node_id: id of this node
 * @flag: 0 - destroy with frame, (other value) - self-define
 */
int cmdlist_frame_node_append(int64_t frame_id, int64_t *node_id, uint32_t flag);

/**
 * cmdlist_frame_commit - commit cfg to HW reg
 * @frame_id: id of this frame
 */
int cmdlist_frame_commit(int64_t frame_id);

/**
 * cmdlist_frame_commit_cpu - commit cfg to HW reg by cpu
 * @frame_id: id of this frame
 */
int cmdlist_frame_commit_cpu(int64_t frame_id);

/**
 * cmdlist_frame_dump - dump cfg to kernel log
 * @frame_id: cmdlist id of this frame
 * @frame_no: number of this frame
 */
int cmdlist_frame_dump(int64_t frame_id, uint64_t frame_no);

/**
 * cmdlist_frame_destroy - delete one frame
 * @frame_id: id of this frame
 */
int cmdlist_frame_destroy(int64_t frame_id);

/**
 * cmdlist_frame_release - release all nodes in a frame (for cleanup)
 * @frame: frame to release
 */
void cmdlist_frame_release(struct cmdlist_base *base, struct cmdlist_frame *frame);

#endif
