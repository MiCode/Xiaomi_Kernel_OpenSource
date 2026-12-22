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

#include "dpu_cmdlist_log.h"
#include "dpu_cmdlist_common.h"
#include "dpu_cmdlist_priv.h"
#include "dpu_cmdlist_node.h"
#include "dpu_cmdlist_frame_mgr.h"

static struct cmdlist_base *g_cmdlist_base[CMDLIST_TOP_MAX];

struct cmdlist_base *get_cmdlist_instance(enum cmdlist_top_subsys type)
{
	if ((type >= CMDLIST_TOP_MAX) || (type < CMDLIST_TOP_DPU)) {
		DPU_ERROR("cmdlist top type not support\n");
		return NULL;
	}

	if (!g_cmdlist_base[type]) {
		DPU_DEBUG("alloc cmdlist base for %s\n",
				(type == CMDLIST_TOP_VEU) ? "VEU" : "DPU");
		g_cmdlist_base[type] = platform_zalloc(sizeof(*g_cmdlist_base[type]));
		if (!g_cmdlist_base[type]) {
			DPU_ERROR("base alloc failed!\n");
			return NULL;
		}
	}

	return g_cmdlist_base[type];
}
int release_cmdlist_by_type(enum cmdlist_top_subsys type, const char *label)
{
	struct cmdlist_base *base = get_cmdlist_instance(type);
	struct cmdlist_channel *ch;
	struct cmdlist_frame *frame;
	struct cleaned_frame_entry *entry;
	int seq, count, total = 0;
	s64 node_ids[MAX_CHANNEL_NODE];
	u32 ch_id;
	void *node;

	if (!base || !base->initialized)
		return 0;

	while (!list_empty(&base->frame_channel.list)) {
		frame = container_of(base->frame_channel.list.next,
				typeof(*frame), channel_head);

		entry = platform_zalloc(sizeof(*entry));
		if (entry) {
			entry->frame_id = frame->id;
			entry->next = base->cleaned_list;
			base->cleaned_list = entry;
		}

		DPU_CMDLIST_INFO("%s: destroy frame %u\n", label, frame->id);
		cmdlist_frame_release(base, frame);
	}

	for (ch_id = 0; ch_id < base->channel_count; ch_id++) {
		ch = &base->cmdlist_channels[ch_id];

		count = 0;
		for (seq = 0; seq < MAX_CHANNEL_NODE; seq++) {
			node = ch->nodes[seq];
			if (node && !((struct cmdlist_node *)node)->persistent)
				node_ids[count++] = ((struct cmdlist_node *)node)->id;
		}

		if (!count)
			continue;

		for (seq = 0; seq < count; seq++) {
			DPU_CMDLIST_INFO("%s: free node ch=%u id=0x%llx\n",
					label, ch_id, node_ids[seq]);
			cmdlist_node_delete(node_ids[seq]);
		}
		total += count;
	}

	return total;
}

void release_cmdlist_instance(void)
{
	for (int i = 0; i < CMDLIST_TOP_MAX; i++)
		platform_free(g_cmdlist_base[i]);
}

int dpu_cmdlist_init(void *hw_base, int channel_count, uint32_t cmdlist_offset, uint32_t ctl_top_offset,
		enum cmdlist_top_subsys type)
{
	struct cmdlist_base *base = get_cmdlist_instance(type);
	int i;

	if (channel_count < 1) {
		DPU_CMDLIST_ERROR("cmdlist channel cannot init by ch_num: %d\n", channel_count);
		return -ENODATA;
	}

	base->dpu_base = hw_base;
	base->cmdlist_offset = cmdlist_offset;
	base->channel_count = channel_count;
	base->ctl_top_offset = ctl_top_offset;
	base->type = type;

	base->frame_channel.ch_id = channel_count;
	INIT_LIST_HEAD(&base->frame_channel.list);
	spin_lock_init(&base->frame_channel.lock);

	base->cmdlist_channels = platform_calloc(channel_count,
			sizeof(*base->cmdlist_channels));
	for (i = 0; i < channel_count; i++) {
		base->cmdlist_channels[i].ch_id = i;
		spin_lock_init(&base->cmdlist_channels[i].lock);
	}

	spin_lock_init(&base->channel_mask_lock);
	base->initialized = true;

	DPU_CMDLIST_DEBUG("init by ch_num: %d\n", channel_count);
	return 0;
}

void dpu_cmdlist_deinit(enum cmdlist_top_subsys type)
{
	struct cmdlist_base *base = get_cmdlist_instance(type);
	struct cmdlist_channel *ch;
	struct cmdlist_frame *frame;
	struct frame_node *f_node;
	int i, j;

	DPU_CMDLIST_INFO("+\n");

	if (!base->initialized)
		return;

	for (i = 0; i < base->channel_count; i++) {
		ch = &base->cmdlist_channels[i];
		for (j = 0; j < MAX_CHANNEL_NODE; j++)
			if (ch->nodes[j])
				cmdlist_node_delete(((struct cmdlist_node *)ch->nodes[j])->id);
	}
	platform_free(base->cmdlist_channels);

	while (!list_empty(&base->frame_channel.list)) {
		frame = container_of(base->frame_channel.list.next, typeof(*frame),
				channel_head);
		list_del(&frame->channel_head);
		while (!list_empty(&frame->frame_list)) {
			f_node = container_of(frame->frame_list.next, typeof(*f_node),
					frame_head);

			list_del(&f_node->frame_head);
			platform_free(f_node);
		}

		platform_free(frame);
	}
}
