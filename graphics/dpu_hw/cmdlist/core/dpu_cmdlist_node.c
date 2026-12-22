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
#include "dpu_cmdlist_node.h"
#include "dpu_hw_cmdlist_ops.h"
#include "dpu_cmdlist_log.h"

int cmdlist_alloc_mini_node(struct cmdlist_node *node)
{
	struct mini_node *mnode;

	mnode = platform_zalloc(sizeof(*mnode));
	if (unlikely(!mnode)) {
		DPU_CMDLIST_ERROR("alloc mini node failed!\n");
		return -ENOMEM;
	}

	mnode->header = cmdlist_buffer_alloc(MINI_NODE_BUF_SIZE, &mnode->header_addr);
	if (unlikely(!mnode->header)) {
		platform_free(mnode);
		return -ENOMEM;
	}

	node->header = mnode->header;
	if (!node->header_addr)
		node->header_addr = mnode->header_addr;
	mnode->items = (struct cmdlist_item *)mnode->header + 1;

	list_add_tail(&mnode->head, &node->mini_node_list);
	node->mini_node_num++;

	DPU_CMDLIST_DEBUG("alloc mini node: 0x%llx\n", mnode->header_addr);

	return 0;
}

static struct cmdlist_channel *get_cmd_ch(struct cmdlist_base *base, uint8_t ch_id)
{
	if (unlikely(ch_id >= base->channel_count)) {
		DPU_CMDLIST_ERROR("bad cmdlist channel id: %d!\n", ch_id);
		return NULL;
	}

	return &base->cmdlist_channels[ch_id];
}

static void delete_node(struct cmdlist_node *node)
{
	struct mini_node *mnode;

	while (!list_empty(&node->mini_node_list)) {
		mnode = container_of(node->mini_node_list.next, typeof(*mnode), head);

		if (likely(mnode->header))
			cmdlist_buffer_free(mnode->header, mnode->header_addr, MINI_NODE_BUF_SIZE);

		list_del(&mnode->head);
		platform_free(mnode);
	}
	platform_free(node);
}

static struct cmdlist_id reserve_node_id(struct cmdlist_base *base, uint8_t ch_id,
		struct cmdlist_node *node)
{
	struct cmdlist_channel *ch;
	struct cmdlist_id cid = {.id = 0};
	int index;
	int i;
	int used_count = 0;

	ch = get_cmd_ch(base, ch_id);
	if (unlikely(!ch))
		return cid;

	spin_lock(&ch->lock);
	for (i = 0; i < MAX_CHANNEL_NODE; i++) {
		index = (ch->next_node_id + i) % MAX_CHANNEL_NODE;
		if (unlikely(ch->nodes[index])) {
			used_count++;
			continue;
		}

		ch->nodes[index] = node;
		ch->next_node_id = index + 1;
		cid.channel = ch_id;
		cid.seq = index;
		cid.sync_code = CMDLIST_NODE_FLAG;
		break;
	}
	spin_unlock(&ch->lock);

	if (unlikely(cid.id == 0)) {
		DPU_CMDLIST_ERROR("channel: %d cannot reserve id, used: %d/%d, next_node_id: %d\n",
			ch_id, used_count, MAX_CHANNEL_NODE, ch->next_node_id);
	} else {
		DPU_CMDLIST_DEBUG("channel: %d reserved id: %d:%u, used: %d/%d\n",
			ch_id, cid.seq, (uint32_t)cid.id, used_count + 1, MAX_CHANNEL_NODE);
	}

	return cid;
}

static void release_node_id(struct cmdlist_base *base, struct cmdlist_id cid)
{
	struct cmdlist_channel *ch;
	ch = get_cmd_ch(base, cid.channel);
	if (likely(ch)) {
		spin_lock(&ch->lock);
		ch->nodes[cid.seq] = NULL;
		spin_unlock(&ch->lock);
	}
}

int64_t cmdlist_node_create(uint8_t ch_id, uint8_t nod_type, uint64_t wait_event,
		enum cmdlist_top_subsys type)
{
	struct cmdlist_node *node;
	struct cmdlist_base *base;
	struct cmdlist_id cid;

	base = get_cmdlist_instance(type);
	if (unlikely(!base))
		goto error;

	node = platform_zalloc(sizeof(*node));
	if (unlikely(!node)) {
		DPU_CMDLIST_ERROR("failed to alloc node!\n");
		goto error;
	}

	INIT_LIST_HEAD(&node->mini_node_list);

	cid = reserve_node_id(base, ch_id, node);
	if (unlikely(cid.id == 0)) {
		DPU_CMDLIST_ERROR("channel: %d cannot reserve id\n", ch_id);
		goto node_id_reserve_fail;
	}

	if (unlikely(cmdlist_alloc_mini_node(node))) {
		DPU_CMDLIST_ERROR("failed to alloc node item!\n");
		goto node_buf_alloc_fail;
	}

	cid.cmdlist_top = type;
	node->id = cid.id;
	node->node_type = nod_type;
	node->wait_event = wait_event;

	spin_lock_init(&node->lock);

	DPU_CMDLIST_DEBUG("id %d:%u, type %d, event 0x%llx\n",
			ch_id, (uint32_t)node->id, nod_type, wait_event);

	return cid.id;

node_buf_alloc_fail:
	release_node_id(base, cid);

node_id_reserve_fail:
	platform_free(node);

error:
	return 0;
}

int cmdlist_node_delete(int64_t id)
{
	struct cmdlist_node *node;
	struct cmdlist_base *base;
	struct cmdlist_id cid = {.id = id};

	node = get_cmdlist_node(id);
	if (unlikely(!node))
		return -ENOMEM;

	DPU_CMDLIST_DEBUG("%d:%u\n", cid.channel, cid.seq);
	base = get_cmdlist_instance(cid.cmdlist_top);
	release_node_id(base, cid);
	delete_node(node);

	return 0;
}

struct cmdlist_node *get_cmdlist_node(int64_t id)
{
	struct cmdlist_channel *channel;
	struct cmdlist_base *base;
	struct cmdlist_id cid = {.id = id};

	if (unlikely(cid.sync_code != CMDLIST_NODE_FLAG)) {
		DPU_CMDLIST_ERROR("not cmdlist node: 0x%llx\n", id);
		WARN_ON(true);
		return NULL;
	}

	base = get_cmdlist_instance(cid.cmdlist_top);
	channel = get_cmd_ch(base, cid.channel);
	if (unlikely(!channel))
		return NULL;

	if (unlikely(cid.seq >= MAX_CHANNEL_NODE)) {
		DPU_CMDLIST_ERROR("cannot find node: %d:%u!\n", channel->ch_id, cid.seq);
		return NULL;
	}

	return channel->nodes[cid.seq];
}

int cmdlist_node_config(int64_t id, uint32_t reg_addr, uint32_t value)
{
	struct cmdlist_node *node;
	struct cmdlist_item *item;
	struct mini_node *mnode;
	struct cmdlist_id cid = {.id = id};
	uint32_t offset;
	uint32_t *data;

	node = get_cmdlist_node(id);
	if (unlikely(!node))
		return -ENOMEM;

	DPU_REG_DEBUG("node %hhu:%u, reg_addr: 0x%x, val: 0x%x\n",
		cid.channel, cid.seq, reg_addr, value);

	mnode = list_last_entry(&node->mini_node_list, typeof(*mnode), head);
	offset = 0;
	reg_addr >>= 2;
	if (likely(node->last_info.cfg_addr != 0))
		offset = reg_addr - node->last_info.cfg_addr;
	else
		node->last_info.cfg_addr = reg_addr;

	if (offset > 2 || (offset == 2 && node->last_info.cfg_strobe == CFG_STROBE_UNIT)) {
		if (unlikely(mnode->current_index == MINI_NODE_CONFIG_LIMIT_IDX)) {
			if (unlikely(cmdlist_alloc_mini_node(node))) {
				DPU_CMDLIST_ERROR("failed to alloc mini node\n");
				return -ENOMEM;
			}
			mnode = list_last_entry(&node->mini_node_list, typeof(*mnode), head);
			DPU_CMDLIST_DEBUG("mini node : %p\n", mnode);
		} else {
			mnode->current_index++;
		}

		offset = 0;
		node->last_info.cfg_info = 0;
		node->last_info.cfg_addr = reg_addr;
	}

	item = &mnode->items[mnode->current_index];
	data = (uint32_t *)item + 1;
	data[offset] = value;
	node->last_info.cfg_strobe |= ITEM_CFG_STROBE(offset);;
	item->info = node->last_info;

	return 0;
}

int cmdlist_node_same_config(int64_t id, uint32_t reg_addr, uint32_t value)
{
	struct cmdlist_node *node;
	struct cmdlist_item *item;
	struct mini_node *mnode;
	struct cmdlist_id cid = {.id = id};

	node = get_cmdlist_node(id);
	if (unlikely(!node))
		return -ENOMEM;

	if (unlikely(node->is_used)) {
		DPU_CMDLIST_ERROR("[RACE] cmdlist node %hhu:%u reused after frame commit\n",
			cid.channel, cid.seq);
		WARN_ON(1);
		return -EPERM;
	}

	DPU_CMDLIST_DEBUG("cmdlist write node %hhu:%u, reg_addr: 0x%x, val: 0x%x\n",
		cid.channel, cid.seq, reg_addr, value);

	mnode = list_last_entry(&node->mini_node_list, typeof(*mnode), head);
	if (node->last_info.cfg_addr != 0) {
		if (unlikely(mnode->current_index == MINI_NODE_CONFIG_LIMIT_IDX)) {
			if (unlikely(cmdlist_alloc_mini_node(node))) {
				DPU_CMDLIST_ERROR("failed to alloc mini node\n");
				return -ENOMEM;
			}
			mnode = list_last_entry(&node->mini_node_list, typeof(*mnode), head);
		} else {
			mnode->current_index++;
		}
	}

	node->last_info.cfg_addr = reg_addr >> 2;
	node->last_info.cfg_strobe = CFG_STROBE_UNIT;
	item = &mnode->items[mnode->current_index];
	item->info = node->last_info;
	item->data[0] = value;

	return 0;
}

int cmdlist_cfg_rdy_set(int64_t id, uint32_t cfg_rdy)
{
	struct cmdlist_node *node;
	struct cmdlist_id cid = {.id = id};

	node = get_cmdlist_node(id);
	if (unlikely(!node))
		return -ENOMEM;

	DPU_CMDLIST_DEBUG("node: %hhu:%u cfg_rdy: 0x%x\n", cid.channel, cid.seq, cfg_rdy);

	node->cfg_rdy = cfg_rdy;

	return 0;
}

int cmdlist_wait_event_update(int64_t id, uint64_t wait_event)
{
	struct cmdlist_node *node;
	struct cmdlist_id cid = {.id = id};

	node = get_cmdlist_node(id);
	if (unlikely(!node))
		return -ENOMEM;

	DPU_CMDLIST_DEBUG("node: %hhu:%u event 0x%llx\n", cid.channel, cid.seq, wait_event);

	node->wait_event = wait_event;
	return 0;
}

int cmdlist_node_type_update(int64_t id, uint8_t node_type)
{
	struct cmdlist_node *node;
	struct cmdlist_id cid = {.id = id};

	node = get_cmdlist_node(id);
	if (unlikely(!node))
		return -ENOMEM;

	DPU_CMDLIST_DEBUG("node: %hhu:%u type 0x%x\n", cid.channel, cid.seq, node_type);

	node->node_type = node_type;
	return 0;
}

int cmdlist_layer_y_pos_set(int64_t id, uint32_t y)
{
	struct cmdlist_node *node;
	struct cmdlist_id cid = {.id = id};

	node = get_cmdlist_node(id);
	if (unlikely(!node))
		return -ENOMEM;

	DPU_CMDLIST_DEBUG("node: %hhu:%u y: 0x%x\n", cid.channel, cid.seq, y);

	if (!node->is_y_pos_set || node->layer_y_pos > y)
		node->layer_y_pos = y;

	node->is_y_pos_set = true;

	return 0;
}

int cmdlist_node_commit(struct cmdlist_node *node)
{
	struct cmdlist_header *last_header = NULL;
	struct mini_node *mnode;
	struct cmdlist_id cid;

	if (unlikely(!node))
		return -ENOMEM;

	cid.id = node->id;
	DPU_CMDLIST_DEBUG("%d:%u\n", cid.channel, cid.seq);

	list_for_each_entry(mnode, &node->mini_node_list, head) {
		mnode->header->node_length = mnode->current_index + 2;
		mnode->items[mnode->current_index].info.last_row = 1;
		if (last_header)
			last_header->next_node_addr = mnode->header_addr;
		last_header = mnode->header;
	}
	if (last_header) {
		last_header->wait_event_l = node->wait_event;
		last_header->wait_event_h = node->wait_event >> 5;
		last_header->node_type = node->node_type;
	}

	return 0;
}

int cmdlist_node_commit_cpu(struct cmdlist_node *node)
{
	struct cmdlist_base *base;
	struct mini_node *mnode;
	struct cmdlist_id cid;
	struct item_info info;
	uint32_t addr;
	int i;

	if (cmdlist_node_commit(node) != 0)
		return -ENOMEM;

	cid.id = node->id;
	base = get_cmdlist_instance(cid.cmdlist_top);
	DPU_CMDLIST_DEBUG("%d:%u\n", cid.channel, cid.seq);

	list_for_each_entry(mnode, &node->mini_node_list, head) {
		for (i = 0; i <= mnode->current_index; i++) {
			info = mnode->items[i].info;
			addr = info.cfg_addr << 2;
			cmdlist_outp32(base, addr, mnode->items[i].data[0]);

			if (info.cfg_strobe & ITEM_CFG_STROBE(1))
				cmdlist_outp32(base, addr + 4, mnode->items[i].data[1]);

			if (info.cfg_strobe & ITEM_CFG_STROBE(2))
				cmdlist_outp32(base, addr + 8, mnode->items[i].data[2]);
		}
	}

	return 0;
}

void cmdlist_node_dump(struct cmdlist_node *node)
{
	struct cmdlist_item *item;
	struct mini_node *mnode;
	struct cmdlist_id cid;
	uint32_t items_count;
	uint64_t wait_event;
	uint32_t i;

	if (unlikely(!node)) {
		DPU_CMDLIST_ERROR("nullptr!\n");
		return;
	}

	if (!cmdlist_dump_enabled())
		return;

	cid.id = node->id;
	DPU_CMDLIST_DEBUG("cmdlist node: %hhu:%u, fence: %pK\n",
			cid.channel, cid.seq, node->fence);

	list_for_each_entry(mnode, &node->mini_node_list, head) {
		wait_event = mnode->header->wait_event_l |
				mnode->header->wait_event_h << 5;
		DPU_CMDLIST_DEBUG(" node_type | node_len | wait_event |    node_addr | nxt_node_addr |\n");
		DPU_CMDLIST_DEBUG("-----------+----------+------------+-------------------------------\n");
		DPU_CMDLIST_DEBUG("    0x%01x    |   %04d   |    0x%03llx   |   0x%09llx  | 0x%09llx |\n",
				mnode->header->node_type, mnode->header->node_length, wait_event,
				mnode->header_addr, mnode->header->next_node_addr);
		DPU_CMDLIST_DEBUG("--------+-----+----+----------+----------+----------\n");
		DPU_CMDLIST_DEBUG("cfg_addr|strob|type|  data0   |  data1   |  data2\n");
		DPU_CMDLIST_DEBUG("--------+-----+----+----------+----------+----------\n");

		items_count = mnode->header->node_length - 1;
		for (i = 0; i < items_count; i++) {
			item = &mnode->items[i];
			DPU_CMDLIST_DEBUG("0x%06x|0x%03x| %1d  |0x%08x|0x%08x|0x%08x\n",
					item->info.cfg_addr << 2, item->info.cfg_strobe,
					item->info.last_row, item->data[0], item->data[1],
					item->data[2]);
			if (item->info.last_row == 1)
				break;
		}
	}
}

bool is_cmdlist_node(int64_t id)
{
	bool ret = false;

	ret = ((struct cmdlist_id *)&id)->sync_code == CMDLIST_NODE_FLAG;
	if (!ret)
		DPU_CMDLIST_DEBUG("id: %lld is not cmdlist node\n", id);

	return ret;
}

bool is_cmdlist_node_unused(int64_t id)
{
	return !(((struct cmdlist_id *)&id)->flags & CMDLIST_NODE_USED_FLAG);
}

uint8_t get_cmdlist_ch(int64_t id)
{
	return ((struct cmdlist_id *)&id)->channel;
}

