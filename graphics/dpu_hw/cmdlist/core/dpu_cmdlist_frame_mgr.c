// SPDX-License-Identifier: GPL-2.0-only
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

#include "dpu_cmdlist_priv.h"
#include "dpu_cmdlist_frame_mgr.h"
#include "dpu_cmdlist_node.h"
#include "dpu_hw_cmdlist_ops.h"
#include "dpu_cmdlist_log.h"

#define RCH_PREFETCH 24

static atomic_t g_frame_id[CMDLIST_TOP_MAX];

struct cmdlist_frame *get_cmdlist_frame(struct cmdlist_id cid)
{
	struct cmdlist_frame *frame;
	struct cmdlist_base *base;

	base = get_cmdlist_instance(cid.cmdlist_top);
	if (unlikely(cid.channel != base->frame_channel.ch_id)) {
		DPU_CMDLIST_ERROR("id: %d:%u is not a frame id!\n",
				cid.channel, cid.seq);
		return NULL;
	}

	spin_lock(&base->frame_channel.lock);
	list_for_each_entry(frame, &base->frame_channel.list, channel_head) {
		if (frame->id == cid.seq) {
			spin_unlock(&base->frame_channel.lock);
			return frame;
		}
	}
	spin_unlock(&base->frame_channel.lock);

	DPU_CMDLIST_ERROR("cannot find frame: %u\n", cid.seq);

	return NULL;
}

int64_t cmdlist_frame_create(enum cmdlist_top_subsys type)
{
	struct cmdlist_frame *frame;
	struct cmdlist_base *base = get_cmdlist_instance(type);
	struct cmdlist_id cid = {.id = 0};

	DPU_CMDLIST_DEBUG("+\n");

	if (!base) {
		DPU_CMDLIST_ERROR("base is nullptr\n");
		return -EINVAL;
	}

	frame = platform_zalloc(sizeof(*frame));
	if (unlikely(!frame)) {
		DPU_CMDLIST_ERROR("frame alloc failed!\n");
		return -ENOMEM;
	}

	frame->id = atomic_inc_return(&g_frame_id[type]);

	INIT_LIST_HEAD(&frame->frame_list);
	spin_lock(&base->frame_channel.lock);
	list_add_tail(&frame->channel_head, &base->frame_channel.list);
	spin_unlock(&base->frame_channel.lock);

	DPU_CMDLIST_DEBUG("cmdlist create frame: %u\n", frame->id);

	cid.channel = base->frame_channel.ch_id;
	cid.seq = frame->id;
	cid.cmdlist_top = type;
	cid.sync_code = CMDLIST_NODE_FLAG;
	return cid.id;
}

int cmdlist_frame_node_append(int64_t frame_id, int64_t *node_id, uint32_t flag)
{
	struct cmdlist_frame *frame;
	struct cmdlist_node *node;
	struct frame_node *f_node;
	struct cmdlist_id *cid = (struct cmdlist_id *)&frame_id;

	DPU_CMDLIST_DEBUG("+\n");

	if (unlikely(!node_id)) {
		DPU_CMDLIST_ERROR("node_id nullptr!\n");
		return -ENOMEM;
	}

	frame = get_cmdlist_frame(*cid);
	if (unlikely(!frame))
		return -ECHRNG;

	if (unlikely(frame->commited)) {
		DPU_CMDLIST_ERROR("frame: %u has been commited\n", frame->id);
		return -EPERM;
	}

	node = get_cmdlist_node(*node_id);
	if (unlikely(!node))
		return -ENOMEM;

	cid = (struct cmdlist_id *)node_id;
	if (unlikely(node->is_used)) {
		DPU_CMDLIST_ERROR("node: %d:%u cannot reuse for frame: %u\n",
				cid->channel, cid->seq, frame->id);
		return -EPERM;
	}

	f_node = platform_zalloc(sizeof(*f_node));
	if (unlikely(!f_node)) {
		DPU_CMDLIST_ERROR("f_node alloc failed!\n");
		return -ENOMEM;
	}

	DPU_CMDLIST_DEBUG("add node: %d:%u to frame: %u\n", cid->channel, cid->seq, frame->id);

	f_node->node_id = *node_id;
	f_node->flag = flag;
	cid->flags |= CMDLIST_NODE_USED_FLAG;
	list_add_tail(&f_node->frame_head, &frame->frame_list);

	DPU_CMDLIST_DEBUG("-\n");
	return 0;
}

int cmdlist_frame_commit(int64_t id)
{
	struct cmdlist_header **header;
	struct cmdlist_frame *frame;
	struct cmdlist_base *base;
	struct cmdlist_node *node;
	struct frame_node *f_node;
	struct cmdlist_id cid = {.id = id};
	uint32_t y;
	uint8_t i = 0;

	DPU_CMDLIST_DEBUG("+\n");
	base = get_cmdlist_instance(cid.cmdlist_top);
	frame = get_cmdlist_frame(cid);
	if (unlikely(!frame))
		return -ECHRNG;

	if (unlikely(frame->commited)) {
		DPU_CMDLIST_ERROR("frame: %u has been commited\n", cid.seq);
		return -EPERM;
	}

	if (unlikely(list_empty(&frame->frame_list))) {
		DPU_CMDLIST_ERROR("frame %u is empty!\n", cid.seq);
		return -ENOANO;
	}

	DPU_CMDLIST_DEBUG("cmdlist_frame_id: %u\n", cid.seq);

	header = platform_calloc(base->frame_channel.ch_id, sizeof(*header));
	if (unlikely(!header)) {
		DPU_CMDLIST_ERROR("temp node alloc error!\n");
		return -ENOMEM;
	}

	list_for_each_entry(f_node, &frame->frame_list, frame_head) {
		DPU_CMDLIST_DEBUG("node i = %d\n", i++);
		cid.id = f_node->node_id;
		node = get_cmdlist_node(f_node->node_id);
		if (!node) {
			DPU_CMDLIST_INFO("node: %d:%u not exist", cid.channel, cid.seq);
			continue;
		}

		if (header[cid.channel]) {
			header[cid.channel]->next_node_addr = node->header_addr;
		} else {
			cmdlist_first_addr_setup(base, cid.channel, node->header_addr);
		}

		if (node->is_y_pos_set) {
			y = node->layer_y_pos;
			cmdlist_node_config(node->id, base->ctl_top_offset +
					(cid.channel << 2) + DPU_CTL_RCH_START_CMPS_Y_OFFSET,
					(y > RCH_PREFETCH) ? (y - RCH_PREFETCH) : 0);

			if (header[cid.channel])
				cmdlist_node_config(node->id, base->cmdlist_offset +
						(cid.channel << 2) + CMDLIST_CH0_Y_OTHER_OFFSET, y);
			else
				cmdlist_first_layer_y_setup(base, cid.channel, y);
		}

		if (node->cfg_rdy)
			cmdlist_node_config(node->id, base->ctl_top_offset +
					CMDLIST_CFG_RDY_OFFSET, node->cfg_rdy);

		cmdlist_node_commit(node);

		header[cid.channel] = node->header;
		node->is_used = f_node->flag == DELETE_WITH_FRAME;
	}

	for (i = 0; i < base->channel_count; i++)
		if (header[i])
			header[i]->node_type = LAST_TYPE;

	platform_free(header);
	frame->commited = true;

	DPU_CMDLIST_DEBUG("-\n");
	return 0;
}

int cmdlist_frame_commit_cpu(int64_t id)
{
	struct cmdlist_frame *frame;
	struct cmdlist_base *base;
	struct cmdlist_node *node;
	struct frame_node *f_node;
	struct cmdlist_id cid = {.id = id};
	uint32_t y;
	uint8_t i = 0;

	DPU_CMDLIST_DEBUG("+\n");
	base = get_cmdlist_instance(cid.cmdlist_top);
	frame = get_cmdlist_frame(cid);
	if (unlikely(!frame))
		return -ECHRNG;

	if (unlikely(frame->commited)) {
		DPU_CMDLIST_ERROR("frame: %u has been commited\n", cid.seq);
		return -EPERM;
	}

	if (unlikely(list_empty(&frame->frame_list))) {
		DPU_CMDLIST_ERROR("frame %u is empty!\n", cid.seq);
		return -ENOANO;
	}

	DPU_CMDLIST_DEBUG("cmdlist_frame_id: %u\n", cid.seq);

	list_for_each_entry(f_node, &frame->frame_list, frame_head) {
		DPU_CMDLIST_DEBUG("node i = %d\n", i++);
		cid.id = f_node->node_id;
		node = get_cmdlist_node(f_node->node_id);
		if (!node) {
			DPU_CMDLIST_INFO("node: %d:%u not exist", cid.channel, cid.seq);
			continue;
		}

		if (node->is_y_pos_set) {
			y = node->layer_y_pos;
			cmdlist_outp32(base, base->ctl_top_offset + (cid.channel << 2) +
					DPU_CTL_RCH_START_CMPS_Y_OFFSET,
					(y > RCH_PREFETCH) ? (y - RCH_PREFETCH) : 0);
		}

		cmdlist_node_commit_cpu(node);

		node->is_used = f_node->flag == DELETE_WITH_FRAME;
	}

	frame->commited = true;

	DPU_CMDLIST_DEBUG("-\n");
	return 0;
}

int cmdlist_frame_dump(int64_t id, uint64_t frame_no)
{
	struct cmdlist_frame *frame;
	struct frame_node *f_node;
	struct cmdlist_node *node;
	struct cmdlist_id cid = {.id = id};
	frame = get_cmdlist_frame(cid);
	if (unlikely(!frame))
		return -ECHRNG;

	if (unlikely(list_empty(&frame->frame_list))) {
		DPU_CMDLIST_ERROR("frame_no: %llu is empty!\n", frame_no);
		return -ENODATA;
	}

	DPU_CMDLIST_DEBUG("frame_no: %llu\n", frame_no);

	list_for_each_entry(f_node, &frame->frame_list, frame_head) {
		node = get_cmdlist_node(f_node->node_id);
		if (!node) {
			DPU_CMDLIST_INFO("node: %d:%u not exist", cid.channel, cid.seq);
			continue;
		}
		cmdlist_node_dump(node);
	}
	DPU_CMDLIST_DEBUG("end\n");

	return 0;
}

static bool cmdlist_frame_already_cleaned(struct cmdlist_base *base, u32 frame_id)
{
	struct cleaned_frame_entry **pp, *entry;

	for (pp = &base->cleaned_list; *pp; pp = &(*pp)->next) {
		if ((*pp)->frame_id == frame_id) {
			entry = *pp;
			*pp = entry->next;
			platform_free(entry);
			return true;
		}
	}

	return false;
}

void cmdlist_frame_release(struct cmdlist_base *base, struct cmdlist_frame *frame)
{
	struct frame_node *f_node;

	if (unlikely(!base || !frame))
		return;

	while (!list_empty(&frame->frame_list)) {
		f_node = container_of(frame->frame_list.next,
				typeof(*f_node), frame_head);
		list_del(&f_node->frame_head);
		if (f_node->flag == DELETE_WITH_FRAME)
			cmdlist_node_delete(f_node->node_id);
		platform_free(f_node);
	}

	spin_lock(&base->frame_channel.lock);
	list_del(&frame->channel_head);
	spin_unlock(&base->frame_channel.lock);
	platform_free(frame);
}

int cmdlist_frame_destroy(int64_t id)
{
	struct cmdlist_frame *frame;
	struct cmdlist_base *base;
	struct cmdlist_id cid = {.id = id};

	base = get_cmdlist_instance(cid.cmdlist_top);

	if (cmdlist_frame_already_cleaned(base, cid.seq)) {
		DPU_CMDLIST_INFO("frame %u already cleaned, skip\n", cid.seq);
		return 0;
	}

	frame = get_cmdlist_frame(cid);
	if (unlikely(!frame))
		return -ECHRNG;

	DPU_CMDLIST_DEBUG("frame: %u destroy!\n", (uint32_t)id);
	cmdlist_frame_release(base, frame);

	DPU_CMDLIST_DEBUG("-\n");
	return 0;
}
