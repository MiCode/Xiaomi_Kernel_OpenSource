// SPDX-License-Identifier: GPL-2.0-only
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

#include <linux/debugfs.h>
#include <linux/seq_file.h>

#include "dsi_display.h"
#include "dsi_connector.h"
#include "dpu_cont_display.h"
#include "dsi_hw_ctrl.h"
#include "dpu_hw_ulps.h"
#include "dpu_kms.h"
#include "dpu_cmdlist_node.h"
#include "dpu_cmdlist_frame_mgr.h"
#include "dpu_crtc.h"
#include "dsi_power.h"

#define DSI_CMDLIST_CFG_DONE_TIMEOUT_US 500
#define MAX_TX_BUF_SIZE 512
#define MAX_RX_BUF_SIZE 512

/*
 * DSI Command transfer flag
 * @DSI_CMD_FLAG_EXIT_ULPS:             The controller maybe in ulps, need exit.
 * @DSI_CMD_FLAG_ENTER_ULPS:            The current transfer need enter ulps.
 * @DSI_CMD_FLAG_LOCK_MIPITX:           Command flag to indicate that this
 *                                      transfer should protected by mipi state.
 * @DSI_CMD_FLAG_UNLOCK_MIPITX:         Command flag to indicate that this
 *                                      transfer should clear mipi state.
 * @DSI_CMD_FLAG_EARLY_CLEAR_MIPI_STATE:Command flag to indicate that this
 *                                      transfer should early clear mipi state.
 * @DSI_CMD_FLAG_WAIT_CRI_AVAILABLE:    Transfer cmd packets after check CRI
 *                                      is available.
 * @DSI_CMD_FLAG_CRI_HOLD:              Transfer cmd packets with stack mode begin.
 * @DSI_CMD_FLAG_CRI_UNHOLD             Transfer cmd packets with stack mode end.
 */
enum dsi_cmd_flag {
	DSI_CMD_FLAG_EXIT_ULPS                 = BIT(0),
	DSI_CMD_FLAG_ENTER_ULPS                = BIT(1),
	DSI_CMD_FLAG_LOCK_MIPITX               = BIT(2),
	DSI_CMD_FLAG_UNLOCK_MIPITX             = BIT(3),
	DSI_CMD_FLAG_EARLY_CLEAR_MIPI_STATE    = BIT(4),
	DSI_CMD_FLAG_WAIT_CRI_AVAILABLE        = BIT(5),
	DSI_CMD_FLAG_CRI_HOLD                  = BIT(6),
	DSI_CMD_FLAG_CRI_UNHOLD                = BIT(7),
};

/**
 * struct dsi_cmd_queue_node - Node for DSI command queue
 * @cmd_set: Pointer to DSI command set structure
 * @transfer_type: USE_CPU or USE_CMDLIST
 * @num_delayed_frame: number of frame that this cmd set
 * detained in priority queue
 */
struct dsi_cmd_queue_node {
	struct dsi_cmd_set *cmd_set;
	u8 transfer_type;
	u8 num_delayed_frame;
};

/**
 * struct dsi_cmd_mgr - DSI command manager structure
 * @display: Pointer to DSI display structure
 * @enable: Flag indicating if command manager is enabled
 * @num_cmd_set: Number of command sets in queue
 * @header_size: Size of command header in bytes
 * @payload_size: Size of command payload in bytes
 * @transfered_payload_size: Size of payload already transferred
 * @transfered_header_size: Size of header already transferred
 * @queue: Array of command queue nodes
 * @front: Front index of command queue
 * @rear: Rear index of command queue
 * @panel: Pointer to DSI panel structure
 * @cmd_mgr_lock: Mutex for command manager synchronization
 */
struct dsi_cmd_mgr {
	struct dsi_display *display;
	bool enable;
	u32 num_cmd_set;
	u32 header_size;
	u32 payload_size;
	u32 transfered_payload_size;
	u32 transfered_header_size;
	struct dsi_cmd_queue_node queue[DSI_HDR_MEM_MAX];
	u8 front;
	u8 rear;
	struct mutex cmd_mgr_lock;
};

/**
 * struct dsi_debug_cmd_node - Debug command node structure
 * @type: Command type identifier
 * @priority_level: Priority level of the command
 * @transfer_type: send this cmd set by USE_CPU or USE_CMDLIST
 * @head: List head for linking command nodes
 */
struct dsi_debug_cmd_node {
	u32 type;
	u32 priority_level;
	u8 transfer_type;
	struct list_head head;
};

/**
 * struct dsi_debug_cmd_list - Debug command list structure
 * @lock: Spinlock for thread-safe access to the list
 * @count: Number of commands in the list
 * @list: Head of the doubly-linked list containing debug commands
 */
struct dsi_debug_cmd_list {
	spinlock_t lock;
	u32 count;
	struct list_head list;
};

/**
 * @struct dsi_cmd_lock_handle
 * @brief Handle for managing DSI command send locking mechanism
 *
 * @display: Pointer to DSI display structure
 * @cmd_send: Pointer to DSI command send structure
 */
struct dsi_cmd_lock_handle {
	struct dsi_display *display;
	struct dsi_cmd_send *cmd_send;
};

/**
 * struct dsi_cmd_cmdlist_node - dsi command cmdlist nodes
 * @cri_no_busy_node_id: Unique identifier for the crinobusy node
 * @cri_busy_node_id: Unique identifier for the cribusy node
 * @cmd_set_name: Name of the command
 * @num_cmds: Number of commands in the node
 * @list: List head for linking command list nodes
 */
struct dsi_cmd_cmdlist_node {
	s64 cri_no_busy_node_id;
	s64 cri_busy_node_id;
	enum dsi_cmd_set_type type;
	const char *cmd_set_name;
	uint32_t num_cmds;
	struct list_head head;
};

/**
 * struct dsi_cmd_cmdlist_node_list - List of cmdlist nodes
 * @lock: Mutex for protecting concurrent access to the list
 * @ch_id: Channel ID for the command list node
 * @list: List head for linking command list nodes
 */
struct dsi_cmd_cmdlist_node_list {
	struct mutex lock;
	int16_t ch_id;
	struct list_head list;
};

/**
 * struct dsi_cmd_send - Structure for DSI command transmission
 * @display: Pointer to DSI display structure
 * @send_lock: Mutex for protecting DSI command send from concurrent access
 * @owner_caller: Identifies which code path holds the lock
 * @owner_pid: PID of the thread holding the lock
 * @locked_at_us: Timestamp (us) when the lock was acquired
 * @cmdlist_node_list: List of cmdlist nodes
 * @debug_cmd_list: Debug command list for tracking sent commands
 */
struct dsi_cmd_send {
	struct dsi_display *display;
	struct mutex send_lock;

	enum dsi_cmd_lock_caller owner_caller;
	pid_t owner_pid;
	u64 locked_at_us;

	struct dsi_cmd_cmdlist_node_list cmdlist_node_list;
	struct dsi_debug_cmd_list debug_cmd_list;
};

static int __dsi_cmd_set_send_with_cmdlist(struct dsi_display *display,
		struct dsi_cmd_set *cmd_set);
static int __dsi_cmd_set_send_with_cpu(struct dsi_display *display,
		struct dsi_cmd_set *cmd_set);

static int dsi_cmd_mgr_debugfs_enable_show(struct seq_file *s, void *unused)
{
	struct dsi_display *display = s->private;

	seq_printf(s, "dsi_cmd_mgr is %sabled\n",
			dsi_cmd_mgr_is_enabled(display->cmd_mgr) ? "en" : "dis");
	return 0;
}


static int dsi_cmd_mgr_debugfs_enable_open(struct inode *inode, struct file *file)
{
	return single_open(file, dsi_cmd_mgr_debugfs_enable_show, inode->i_private);
}


static ssize_t dsi_cmd_mgr_debugfs_enable_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct seq_file *s = file->private_data;
	struct dsi_display *display = s->private;
	int ret, enabled;
	u8 *buf;

	buf = memdup_user(ubuf, count);
	if (IS_ERR(buf))
		return -PTR_ERR(buf);

	ret = kstrtoint(buf, 10, &enabled);
	if (ret) {
		DSI_ERROR("failed to parse input, example: echo 1 > cmd_mgr_enable\n");
		ret = -EINVAL;
		goto error;
	}

	display->cmd_mgr->enable = !!enabled;
	DSI_INFO("current cmd_mgr_enabled:%d\n", display->cmd_mgr->enable);

	ret = count;
error:
	kfree(buf);
	return ret;
}


static const struct file_operations dsi_cmd_mgr_debugfs_enable_fops = {
	.open          = dsi_cmd_mgr_debugfs_enable_open,
	.write         = dsi_cmd_mgr_debugfs_enable_write,
	.read	       = seq_read,
	.release       = single_release,
};


int dsi_cmd_mgr_debugfs_create(struct dsi_display *display, struct dentry *root)
{
	int ret = 0;
	struct dentry *file;

	if (unlikely(!display || !display->cmd_mgr || !root)) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	file = debugfs_create_file("cmd_mgr_enable", 0600,
			root, display, &dsi_cmd_mgr_debugfs_enable_fops);
	if (!file) {
		DSI_ERROR("failed to create cmd_mgr_enable\n");
		ret = PTR_ERR(file);
	}

	return ret;
}


static inline void dsi_cmd_mgr_lock(struct dsi_cmd_mgr *dsi_cmd_mgr)
{
	static int count;

	DSI_DEBUG("request dsi_cmd_mgr lock %d\n", count);
	mutex_lock(&dsi_cmd_mgr->cmd_mgr_lock);
	count++;
}


static inline void dsi_cmd_mgr_unlock(struct dsi_cmd_mgr *dsi_cmd_mgr)
{
	static int count;

	DSI_DEBUG("release dsi_cmd_mgr lock %d\n", count);
	mutex_unlock(&dsi_cmd_mgr->cmd_mgr_lock);
	count++;
}


static inline bool dsi_cmd_priority_cmp(const struct dsi_cmd_queue_node *a,
		const struct dsi_cmd_queue_node *b)
{
	if (a->cmd_set->priority_level != b->cmd_set->priority_level)
		return a->cmd_set->priority_level < b->cmd_set->priority_level;
	else
		return a->num_delayed_frame > b->num_delayed_frame;
}


static void dsi_cmd_mgr_status_dump(struct dsi_cmd_mgr *cmd_mgr)
{
	if (unlikely(!cmd_mgr)) {
		DSI_ERROR("invalid parameters, %pK\n", cmd_mgr);
		return;
	}

	DSI_DEBUG("dsi_cmd_mgr current status:\n");
	DSI_DEBUG("num_cmd_set: %d, payload_size: %d, header_size: %d\n",
			cmd_mgr->num_cmd_set, cmd_mgr->payload_size,
			cmd_mgr->header_size);
	DSI_DEBUG("front: %d, rear: %d\n", cmd_mgr->front, cmd_mgr->rear);
	DSI_DEBUG("transfered payload: %d, header: %d\n",
			cmd_mgr->transfered_payload_size,
			cmd_mgr->transfered_header_size);
}


static bool dsi_cmd_mgr_is_empty_locked(struct dsi_cmd_mgr *cmd_mgr)
{
	if (unlikely(!cmd_mgr)) {
		DSI_ERROR("invalid parameters, %pK\n", cmd_mgr);
		return true;
	}

	return cmd_mgr->front == cmd_mgr->rear;
}


static bool dsi_cmd_mgr_is_full_locked(struct dsi_cmd_mgr *cmd_mgr)
{
	bool is_queue_full;

	if (!cmd_mgr) {
		DSI_ERROR("invalid parameters, %pK\n", cmd_mgr);
		return true;
	}

	is_queue_full = (cmd_mgr->front ==
			(cmd_mgr->rear + 1) % DSI_HDR_MEM_MAX);
	if (unlikely(is_queue_full))
		DSI_WARN("queue full, front:%d, rear:%d, payload_size:%d, header_size:%d\n",
				cmd_mgr->front,
				cmd_mgr->rear,
				cmd_mgr->payload_size,
				cmd_mgr->header_size);

	return is_queue_full;
}


static struct dsi_cmd_queue_node *dsi_cmd_mgr_pop_locked(struct dsi_cmd_mgr *cmd_mgr)
{
	struct dsi_cmd_queue_node *node = NULL;

	if (!cmd_mgr) {
		DSI_ERROR("invalid parameters, %pK\n", cmd_mgr);
		return NULL;
	}

	if (!dsi_cmd_mgr_is_empty_locked(cmd_mgr)) {
		node = &cmd_mgr->queue[cmd_mgr->front];
		cmd_mgr->front = (cmd_mgr->front + 1) % DSI_HDR_MEM_MAX;
		cmd_mgr->num_cmd_set--;
		cmd_mgr->payload_size -= node->cmd_set->payload_size;
		cmd_mgr->header_size -= node->cmd_set->num_cmds;
		// dsi_cmd_mgr_status_dump(cmd_mgr);
	}

	return node;
}


static struct dsi_cmd_queue_node *dsi_cmd_mgr_front_get_locked(struct dsi_cmd_mgr *cmd_mgr)
{
	struct dsi_cmd_queue_node *cmd_set_node = NULL;

	if (!cmd_mgr) {
		DSI_ERROR("invalid parameters, %pK\n", cmd_mgr);
		return NULL;
	}

	if (!dsi_cmd_mgr_is_empty_locked(cmd_mgr))
		cmd_set_node = &cmd_mgr->queue[cmd_mgr->front];

	return cmd_set_node;
}


int dsi_cmd_mgr_flush(struct dsi_cmd_mgr *dsi_cmd_mgr)
{
	u32 transfered_payload, transfered_header;
	struct dsi_cmd_queue_node *next_node;
	bool updated = false;
	const char *cmd_set_name;
	int ret = 0;

	if (!dsi_cmd_mgr) {
		DSI_ERROR("invalid parameters, %pK\n", dsi_cmd_mgr);
		return -EINVAL;
	}

	dsi_cmd_mgr_lock(dsi_cmd_mgr);
	transfered_payload = dsi_cmd_mgr->transfered_payload_size;
	transfered_header = dsi_cmd_mgr->transfered_header_size;

	next_node = dsi_cmd_mgr_front_get_locked(dsi_cmd_mgr);
	if (next_node)
		updated = true;

	/* Send the CMDs in the queue in order of priority until the hardware buffer is exhausted. */
	while (next_node && (transfered_payload + next_node->cmd_set->payload_size) <= DSI_PLD_MEM_MAX &&
			(transfered_header + next_node->cmd_set->num_cmds) <= DSI_HDR_MEM_MAX) {
		/* Update cmd mgr info first, cause the duplicated cmd set will be deleted after used. */
		dsi_cmd_set_dump(next_node->cmd_set);
		cmd_set_name = dsi_panel_cmd_set_name_get(next_node->cmd_set->type);
		dsi_cmd_mgr_pop_locked(dsi_cmd_mgr);
		transfered_header += next_node->cmd_set->num_cmds;
		transfered_payload += next_node->cmd_set->payload_size;
		/* Send and delete the duplicated cmd set. */
		DSI_DEBUG("flush:%s, priority:%d, current quota:%d/%d(hdr/pld)\n",
				cmd_set_name,
				next_node->cmd_set->priority_level,
				transfered_header, transfered_payload);
		if (next_node->transfer_type == USE_CMDLIST) {
			ret = __dsi_cmd_set_send_with_cmdlist(dsi_cmd_mgr->display, next_node->cmd_set);
			if (ret && ret != -ECANCELED) {
				DSI_ERROR("failed to send cmd set with cmdlist, ret: %d\n", ret);
				goto exit;
			}
		} else {
			ret = __dsi_cmd_set_send_with_cpu(dsi_cmd_mgr->display, next_node->cmd_set);
			if (ret) {
				DSI_ERROR("failed to send cmd set with cpu, ret: %d\n", ret);
				goto exit;
			}
		}

		if (next_node->cmd_set->delete_after_usage) {
			dsi_cmd_set_delete(next_node->cmd_set);
			DSI_DEBUG("delete %s after use\n", cmd_set_name);
		}
		next_node = dsi_cmd_mgr_front_get_locked(dsi_cmd_mgr);
		DSI_DEBUG("flush num cmds %d\n", transfered_header);
	}

exit:
	/* Updated the transfered payload size */
	dsi_cmd_mgr->transfered_payload_size = transfered_payload;
	dsi_cmd_mgr->transfered_header_size = transfered_header;
	if (updated)
		dsi_cmd_mgr_status_dump(dsi_cmd_mgr);

	dsi_cmd_mgr_unlock(dsi_cmd_mgr);
	return 0;
}


void dsi_cmd_mgr_quota_reset(struct dsi_cmd_mgr *dsi_cmd_mgr)
{
	u8 front, rear;

	if (!dsi_cmd_mgr) {
		DSI_ERROR("invalid parameters, %pK\n", dsi_cmd_mgr);
		return;
	}

	dsi_cmd_mgr_lock(dsi_cmd_mgr);
	dsi_cmd_mgr->transfered_header_size = 0;
	dsi_cmd_mgr->transfered_payload_size = 0;
	if (!dsi_cmd_mgr_is_empty_locked(dsi_cmd_mgr)) {
		front = dsi_cmd_mgr->front;
		rear = dsi_cmd_mgr->rear;
		while (rear != front) {
			dsi_cmd_mgr->queue[rear].num_delayed_frame++;
			rear = (rear - 1 + DSI_HDR_MEM_MAX) % DSI_HDR_MEM_MAX;
		}
	}
	dsi_cmd_mgr_unlock(dsi_cmd_mgr);
}

static int dsi_cmd_mgr_quota_update(struct dsi_cmd_mgr *dsi_cmd_mgr,
		struct dsi_cmd_set *cmd_set)
{
	u32 pld_size, hdr_size, frame_pld_size, frame_hdr_size;

	if (!dsi_cmd_mgr || !cmd_set) {
		DSI_ERROR("invalid parameters, %pK, %pK\n", dsi_cmd_mgr, cmd_set);
		return -EINVAL;
	}

	if (cmd_set->type == DSI_CMD_SET_ON || cmd_set->type == DSI_CMD_SET_OFF) {
		DSI_DEBUG("skip update quota for on/off cmd set\n");
		return 0;
	}

	dsi_cmd_mgr_lock(dsi_cmd_mgr);

	pld_size = dsi_cmd_mgr->payload_size;
	hdr_size = dsi_cmd_mgr->header_size;
	dsi_cmd_mgr->transfered_payload_size += cmd_set->payload_size;
	dsi_cmd_mgr->transfered_header_size += cmd_set->num_cmds;
	/* Too many command sets need to be sent, and some command sets will be delayed to the next frame. */
	frame_pld_size = pld_size + dsi_cmd_mgr->transfered_payload_size;
	frame_hdr_size = hdr_size + dsi_cmd_mgr->transfered_header_size;
	if (frame_pld_size > DSI_PLD_MEM_MAX || frame_hdr_size > DSI_HDR_MEM_MAX)
		DSI_WARN("exceed the hardware capacity, frame pld/hdr size: %d/%d\n",
				frame_pld_size, frame_hdr_size);

	DSI_DEBUG("tranfered pld/hdr size: %d/%d\n",
			dsi_cmd_mgr->transfered_payload_size,
			dsi_cmd_mgr->transfered_header_size);
	dsi_cmd_mgr_unlock(dsi_cmd_mgr);
	return 0;
}


static int dsi_cmd_mgr_push(struct dsi_cmd_mgr *dsi_cmd_mgr,
		struct dsi_cmd_set *cmd_set, u8 transfer_type)
{
	struct dsi_cmd_queue_node *queue, new_node;
	u32 pld_size, hdr_size, frame_pld_size, frame_hdr_size;
	int i;

	if (!dsi_cmd_mgr || !cmd_set) {
		DSI_ERROR("invalid parameters, %pK, %pK\n", dsi_cmd_mgr, cmd_set);
		return -EINVAL;
	}

	cmd_set->priority_level = dsi_cmd_set_priority_get(cmd_set->type);
	dsi_cmd_mgr_lock(dsi_cmd_mgr);
	/* The cmd mgr queue is full ? */
	if (dsi_cmd_mgr_is_full_locked(dsi_cmd_mgr)) {
		DSI_ERROR("failed to push cmd %s, queue is full\n",
				dsi_panel_cmd_set_name_get(cmd_set->type));
		dsi_cmd_mgr_unlock(dsi_cmd_mgr);
		return -ENOMEM;
	}

	/* Get new payload size and header size. */
	queue = dsi_cmd_mgr->queue;
	pld_size = dsi_cmd_mgr->payload_size + cmd_set->payload_size;
	hdr_size = dsi_cmd_mgr->header_size + cmd_set->num_cmds;
	/* Too many command sets need to be sent, and some command sets will be delayed to the next frame. */
	frame_pld_size = pld_size + dsi_cmd_mgr->transfered_payload_size;
	frame_hdr_size = hdr_size + dsi_cmd_mgr->transfered_header_size;
	if (frame_pld_size > DSI_PLD_MEM_MAX || frame_hdr_size > DSI_HDR_MEM_MAX)
		DSI_WARN("exceed the hardware capacity, frame pld/hdr size: %d/%d\n",
				frame_pld_size, frame_hdr_size);

	if (dsi_cmd_mgr_is_empty_locked(dsi_cmd_mgr)) {
		queue[dsi_cmd_mgr->rear].cmd_set = cmd_set;
		queue[dsi_cmd_mgr->rear].transfer_type = transfer_type;
		queue[dsi_cmd_mgr->rear].num_delayed_frame = 0;
	} else {
		/* Insert new cmd set by it's priority. */
		i = dsi_cmd_mgr->rear;
		new_node.cmd_set = cmd_set;
		new_node.num_delayed_frame = 0;
		while (i != dsi_cmd_mgr->front &&
				dsi_cmd_priority_cmp(&new_node,
						&queue[(i - 1 + DSI_HDR_MEM_MAX) %
								DSI_HDR_MEM_MAX])) {
			queue[i] = queue[(i - 1 + DSI_HDR_MEM_MAX) %
					DSI_HDR_MEM_MAX];
			i = (i - 1 + DSI_HDR_MEM_MAX) % DSI_HDR_MEM_MAX;
		}
		queue[i].cmd_set = cmd_set;
		queue[i].transfer_type = transfer_type;
		queue[i].num_delayed_frame = 0;
	}

	dsi_cmd_mgr->rear = (dsi_cmd_mgr->rear + 1) % DSI_HDR_MEM_MAX;
	dsi_cmd_mgr->num_cmd_set++;
	dsi_cmd_mgr->payload_size = pld_size;
	dsi_cmd_mgr->header_size = hdr_size;
	DSI_DEBUG("push cmd:%s, priority:%d\n",
			dsi_panel_cmd_set_name_get(cmd_set->type),
			cmd_set->priority_level);
	dsi_cmd_mgr_status_dump(dsi_cmd_mgr);

	dsi_cmd_mgr_unlock(dsi_cmd_mgr);
	return 0;
}

bool dsi_cmd_mgr_is_enabled(struct dsi_cmd_mgr *cmd_mgr)
{
	return cmd_mgr && cmd_mgr->enable;
}

int dsi_cmd_mgr_init(struct dsi_display *display)
{
	struct dsi_cmd_mgr *cmd_mgr;

	if (unlikely(!display))
		return -EINVAL;

	cmd_mgr = kzalloc(sizeof(*cmd_mgr), GFP_KERNEL);
	cmd_mgr->front = 0;
	cmd_mgr->rear = 0;
	cmd_mgr->num_cmd_set = 0;
	cmd_mgr->header_size = 0;
	cmd_mgr->payload_size = 0;
	cmd_mgr->transfered_payload_size = 0;

	mutex_init(&cmd_mgr->cmd_mgr_lock);

	cmd_mgr->display = display;
	display->cmd_mgr = cmd_mgr;

	return 0;
}

void dsi_cmd_mgr_deinit(struct dsi_display *display)
{
	struct dsi_cmd_mgr *cmd_mgr;

	if (unlikely(!display))
		return;

	cmd_mgr = display->cmd_mgr;
	mutex_destroy(&cmd_mgr->cmd_mgr_lock);
	kfree(display->cmd_mgr);
	display->cmd_mgr = NULL;
}





static const char *dsi_cmd_lock_caller_name(enum dsi_cmd_lock_caller caller)
{
	static const char * const names[] = {
		[DSI_CMD_LOCK_CALLER_NONE]          = "none",
		[DSI_CMD_LOCK_CALLER_CPU_CMD]       = "cpu_cmd",
		[DSI_CMD_LOCK_CALLER_CMDLIST]       = "cmdlist",
		[DSI_CMD_LOCK_CALLER_CTRL_MODE_INIT] = "ctrl_mode_init",
		[DSI_CMD_LOCK_CALLER_MIPI_FREQ]      = "mipi_freq",
	};

	if (caller >= ARRAY_SIZE(names) || !names[caller])
		return "unknown";
	return names[caller];
}


struct dsi_cmd_lock_handle *dsi_cmd_send_lock_create(struct dsi_cmd_send *cmd_send)
{
	struct dsi_cmd_lock_handle *handle;

	if (unlikely(!cmd_send))
		return NULL;

	handle = kzalloc(sizeof(*handle), GFP_KERNEL);
	handle->cmd_send = cmd_send;
	handle->display = cmd_send->display;

	return handle;
}


void dsi_cmd_send_lock_destroy(struct dsi_cmd_lock_handle *handle)
{
	if (unlikely(!handle))
		return;

	kfree(handle);
}


int dsi_cmd_send_lock(struct dsi_cmd_lock_handle *handle,
		enum dsi_cmd_lock_caller caller)
{
	ktime_t wait_start;
	u64 wait_us;

	if (unlikely(!handle)) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	wait_start = ktime_get();
	mutex_lock(&handle->cmd_send->send_lock);
	wait_us = ktime_us_delta(ktime_get(), wait_start);

	handle->cmd_send->owner_caller = caller;
	handle->cmd_send->owner_pid = current->pid;
	handle->cmd_send->locked_at_us = ktime_to_us(ktime_get());

	if (wait_us > 50000)
		DSI_WARN("[%s] %s waited %llu us, check debugfs for holder\n",
			 dsi_display_type_name_get(handle->display),
			 dsi_cmd_lock_caller_name(caller), wait_us);

	DSI_DEBUG("lock by %s\n", dsi_cmd_lock_caller_name(caller));
	return 0;
}


int dsi_cmd_send_unlock(struct dsi_cmd_lock_handle *handle)
{
	if (unlikely(!handle)) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	DSI_DEBUG("unlock %s\n", dsi_cmd_lock_caller_name(handle->cmd_send->owner_caller));

	/* Clear owner before unlock — holder writes exclusively */
	handle->cmd_send->owner_caller = DSI_CMD_LOCK_CALLER_NONE;
	handle->cmd_send->owner_pid = 0;
	handle->cmd_send->locked_at_us = 0;

	mutex_unlock(&handle->cmd_send->send_lock);
	return 0;
}


void dsi_cmd_send_lock_for_cmdlist(struct dpu_kms_module_param *param)
{
	struct dsi_connector *dsi_connector;
	struct drm_connector *drm_conn;
	struct dsi_display *display;

	if (unlikely(!param || !param->crtc))
		return;
	/**
	 * The offline commit may mistakenly get props from online commit.
	 *
	 *            Set Prop         Commit      ......
	 * Offline <-------------><-------------><-------->
	 *                                 ↑
	 *                              Set Prop         Commit      ......
	 * Online                   <-------------><-------------><-------->
	 *
	 */
	if (!param->virt_pipe->is_dsi_display)
		return;

	drm_conn = dsi_connector_get_from_crtc_state(param->new_state);
	if (!drm_conn)
		return;
	dsi_connector = to_dsi_connector(drm_conn);
	if (!dsi_connector)
		return;

	if (!dsi_connector->has_cmdlist_cmd)
		return;

	display = dsi_connector->display;
	dsi_connector->lock = dsi_cmd_send_lock_create(display->cmd_send);
	if (!dsi_connector->lock) {
		DSI_ERROR("failed to create cmd send lock\n");
		return;
	}

	atomic_set(&dsi_connector->cmdlist_cfg_done_flag, 0);
	dsi_cmd_send_lock(dsi_connector->lock, DSI_CMD_LOCK_CALLER_CMDLIST);

	DSI_DEBUG("lock cmd send in CONN-%d\n", drm_conn->base.id);
}

void dsi_cmd_send_unlock_for_cmdlist(struct dpu_kms_module_param *param)
{
	struct dsi_connector *dsi_connector;
	struct drm_connector *drm_conn;

	if (unlikely(!param || !param->crtc))
		return;

	/**
	 * The online and offline commit may mixed,
	 */
	if (!param->virt_pipe->is_dsi_display)
		return;

	drm_conn = dsi_connector_get_from_crtc_state(param->new_state);
	if (!drm_conn)
		return;
	dsi_connector = to_dsi_connector(drm_conn);
	if (!dsi_connector)
		return;

	if (!dsi_connector->has_cmdlist_cmd)
		return;

	/**
	 * Release the MIPI command state after the
	 * command list configuration is completed.
	 * Note that the cmdlist cfg done interrupt will not be
	 * triggered during the mount frame after power-on
	 * and the power-off frame.
	 */
	if (!wait_event_timeout(dsi_connector->cmdlist_cfg_done_wq,
			atomic_read(&dsi_connector->cmdlist_cfg_done_flag),
			usecs_to_jiffies(DSI_CMDLIST_CFG_DONE_TIMEOUT_US)))
		DSI_DEBUG("wait cmdlist cfg done timeout in %d us\n",
				DSI_CMDLIST_CFG_DONE_TIMEOUT_US);

	dsi_cmd_send_unlock(dsi_connector->lock);

	dsi_cmd_send_lock_destroy(dsi_connector->lock);
	dsi_connector->lock = NULL;

	DSI_DEBUG("unlock cmd send in CONN-%d\n", drm_conn->base.id);
}

static void dsi_cmd_cmdlist_node_list_create(struct dsi_cmd_send *cmd_send)
{
	mutex_init(&cmd_send->cmdlist_node_list.lock);
	INIT_LIST_HEAD(&cmd_send->cmdlist_node_list.list);
}

static void dsi_cmd_cmdlist_node_list_destroy(struct dsi_cmd_send *cmd_send)
{
	struct dsi_cmd_cmdlist_node *node, *next;

	mutex_lock(&cmd_send->cmdlist_node_list.lock);
	list_for_each_entry_safe(node, next, &cmd_send->cmdlist_node_list.list, head) {
		list_del(&node->head);
		kfree(node);
	}
	mutex_unlock(&cmd_send->cmdlist_node_list.lock);
}

void dsi_cmd_cmdlist_node_list_init(struct dsi_cmd_send *cmd_send,
		struct drm_crtc *crtc)
{
	struct dpu_crtc *dpu_crtc;

	if (unlikely(!cmd_send || !crtc)) {
		DSI_ERROR("invalid input param\n");
		return;
	}

	DSI_DEBUG("+\n");
	dpu_crtc = to_dpu_crtc(crtc);
	mutex_lock(&cmd_send->cmdlist_node_list.lock);
	cmd_send->cmdlist_node_list.ch_id = RCH_MAX + dpu_crtc->hw_mixer->hw.blk_id;
	mutex_unlock(&cmd_send->cmdlist_node_list.lock);
	DSI_DEBUG("-\n");
}

void dsi_cmd_cmdlist_node_list_deinit(struct dsi_cmd_send *cmd_send)
{
	if (unlikely(!cmd_send)) {
		DSI_ERROR("invalid input param\n");
		return;
	}

	DSI_DEBUG("+\n");
	mutex_lock(&cmd_send->cmdlist_node_list.lock);
	cmd_send->cmdlist_node_list.ch_id = -1;
	mutex_unlock(&cmd_send->cmdlist_node_list.lock);
	DSI_DEBUG("-\n");
}

static int dsi_cmd_cmdlist_node_create(struct dsi_cmd_send *cmd_send,
		struct dsi_cmd_set *cmd_set, s64 *node_id,
		struct dsi_cmd_cmdlist_node **out_node)
{
	struct dsi_cmd_cmdlist_node *node;
	struct dsi_cmd_desc *cmd_desc;
	struct dsi_display *display;
	bool is_dual_port;
	uint64_t cri_no_busy_wait_event, cri_busy_wait_event;

	if (cmd_send->cmdlist_node_list.ch_id == -1) {
		DSI_ERROR("invalid cmdlist node list ch_id\n");
		WARN_ON(1);
		return -EINVAL;
	}

	node = kzalloc(sizeof(*node), GFP_KERNEL);
	if (!node) {
		DSI_ERROR("no memory to kzalloc cmdlist node\n");
		return -ENOMEM;
	}

	display = cmd_send->display;
	cmd_desc = &cmd_set->cmds[0];
	is_dual_port = display->display_info.is_dual_port;

	if (is_dual_port && !(cmd_desc->msg.flags & MIPI_DSI_MSG_UNICAST_COMMAND)) {
		cri_no_busy_wait_event = CRI_NO_BUSY0 | CRI_NO_BUSY1;
		cri_busy_wait_event = CRI_BUSY1;
	} else if (is_dual_port && cmd_desc->port_index != DSI_PORT_MAX) {
		cri_no_busy_wait_event = (cmd_desc->port_index == DSI_PORT_0) ?
				CRI_NO_BUSY0 : CRI_NO_BUSY1;
		cri_busy_wait_event = (cmd_desc->port_index == DSI_PORT_0) ?
				CRI_BUSY0 : CRI_BUSY1;
	} else {
		cri_no_busy_wait_event = display->port[DSI_PORT_0].enabled ?
				CRI_NO_BUSY0 : CRI_NO_BUSY1;
		cri_busy_wait_event = display->port[DSI_PORT_0].enabled ?
				CRI_BUSY0 : CRI_BUSY1;
	}

	node->cri_no_busy_node_id = cmdlist_node_create(
			cmd_send->cmdlist_node_list.ch_id,
			NORMAL_TYPE, cri_no_busy_wait_event, CMDLIST_TOP_DPU);
	if (!is_cmdlist_node(node->cri_no_busy_node_id) ||
				!is_cmdlist_node_unused(node->cri_no_busy_node_id)) {
		DSI_ERROR("failed to create crinobusy cmdlist node 0x%llx\n",
				node->cri_no_busy_node_id);
		kfree(node);
		return -EBADF;
	}
	node->cri_busy_node_id = cmdlist_node_create(
			cmd_send->cmdlist_node_list.ch_id,
			NORMAL_TYPE, cri_busy_wait_event, CMDLIST_TOP_DPU);
	if (!is_cmdlist_node(node->cri_busy_node_id) ||
				!is_cmdlist_node_unused(node->cri_busy_node_id)) {
		DSI_ERROR("failed to create cribusy cmdlist node 0x%llx\n",
				node->cri_busy_node_id);
		kfree(node);
		return -EBADF;
	}

	node->type = cmd_set->type;
	node->cmd_set_name = dsi_panel_cmd_set_name_get(cmd_set->type);
	node->num_cmds = cmd_set->num_cmds;

	DSI_DEBUG("create cmdlist node of %s cmd, num_cmds %d\n",
			node->cmd_set_name, node->num_cmds);

	*node_id = node->cri_busy_node_id;
	if (out_node)
		*out_node = node;

	return 0;
}

int dsi_cmd_cmdlist_node_append(struct drm_connector *connector, s64 frame_id)
{
	struct dsi_connector *dsi_connector;
	struct dsi_cmd_send *cmd_send;
	struct dsi_cmd_cmdlist_node *node, *next;

	if (unlikely(!connector)) {
		DSI_ERROR("invalid parameter, %pK\n", connector);
		return -EINVAL;
	}

	dsi_connector = to_dsi_connector(connector);
	cmd_send = dsi_connector->display->cmd_send;

	mutex_lock(&cmd_send->cmdlist_node_list.lock);
	list_for_each_entry_safe(node, next, &cmd_send->cmdlist_node_list.list, head) {
		if (!is_cmdlist_node(node->cri_no_busy_node_id) ||
					!is_cmdlist_node_unused(node->cri_no_busy_node_id)) {
			DSI_ERROR("crinobusy cmdlist node 0x%llx is invalid\n",
					node->cri_no_busy_node_id);
			continue;
		}
		if (!is_cmdlist_node(node->cri_busy_node_id) ||
					!is_cmdlist_node_unused(node->cri_busy_node_id)) {
			DSI_ERROR("cribusy cmdlist node 0x%llx is invalid\n",
					node->cri_busy_node_id);
			continue;
		}
		cmdlist_frame_node_append(frame_id, &node->cri_no_busy_node_id, DELETE_WITH_FRAME);
		cmdlist_frame_node_append(frame_id, &node->cri_busy_node_id, DELETE_WITH_FRAME);

		DSI_DEBUG("append cmdlist node of %s cmd, num_cmds %d\n",
				node->cmd_set_name, node->num_cmds);
		list_del(&node->head);
		kfree(node);
	}
	mutex_unlock(&cmd_send->cmdlist_node_list.lock);

	return 0;
}

static void dsi_cmd_dump(struct dsi_cmd_desc *cmds)
{
	bool is_read_pkt;
	u8 *buf;
	size_t buf_len;
	int i;

	if (!cmds) {
		DSI_ERROR("invalid parameter, %pK\n", cmds);
		return;
	}

	is_read_pkt = cmds->msg.rx_len > 0 ? true : false;
	DSI_INFO("%s, port_index:%d, tx_len: %zu\n",
			is_read_pkt > 0 ? "read" : "send",
			cmds->port_index, cmds->msg.tx_len);

	buf = (u8 *)cmds->msg.tx_buf;
	buf_len = cmds->msg.tx_len;
	DSI_INFO("tx_buf:");
	for (i = 0; i < buf_len; i++)
		DSI_INFO("0x%x ", buf[i]);
}

static inline bool dsi_cmd_type_is_read(u8 type)
{
	switch (type) {
	case MIPI_DSI_DCS_READ:
	case MIPI_DSI_GENERIC_READ_REQUEST_0_PARAM:
	case MIPI_DSI_GENERIC_READ_REQUEST_1_PARAM:
	case MIPI_DSI_GENERIC_READ_REQUEST_2_PARAM:
		return true;
	default:
		return false;
	}
}

/*
 * function - Perform DSI command transfer operation
 *
 * This function is used to execute DSI command transfers, controlling the
 * transfer behavior based on the input parameters.
 * It allows specifying the transfer type, transfer flags, etc. The transfer
 * flags can be used to control the state of the DSI controller, such as exiting
 * or entering the ULPS mode, getting or clearing the MIPI state, and waiting
 * for the CRI to be available.
 *
 * @host:           A pointer to the mipi_dsi_host structure, representing the
 *                  DSI host device. This structure typically contains relevant
 *                  information about the DSI host and function pointers for
 *                  interacting with the hardware.
 * @cmd_desc:       A pointer to the dsi_cmd_desc structure, which describes the
 *                  DSI command to be transferred. This structure may contain
 *                  details such as the specific content and length of the command.
 * @transfer_type:  The transfer type, specifying the way the DSI command is
 *                  transferred, such as synchronous transfer or asynchronous
 *                  transfer. It can be a combination of the following flags:
 *                  USE_CPU
 *                  USE_CMDLIST
 * @transfer_flag:  Transfer flags used to control some special behaviors during
 *                  the DSI transfer, defined in dsi_common.h.
 *                  It can be a combination of the following flags:
 *                  DSI_CMD_FLAG_EXIT_ULPS
 *                  DSI_CMD_FLAG_ENTER_ULPS
 *                  DSI_CMD_FLAG_LOCK_MIPITX
 *                  DSI_CMD_FLAG_UNLOCK_MIPITX
 *                  DSI_CMD_FLAG_WAIT_CRI_AVAILABLE
 *                  DSI_CMD_FLAG_CRI_HOLD
 *                  DSI_CMD_FLAG_CRI_UNHOLD
 *
 * Return:
 * Returns 0 on success, indicating that the DSI command transfer operation was
 * executed successfully. Returns a negative error code on failure.
 */
static int dsi_cmd_send(struct dsi_display *display,
		struct dsi_cmd_desc *cmd_desc, u8 transfer_type,
		u32 transfer_flag)
{
	bool is_dual_port, is_broadcast_mode = false;
	bool is_read_pkt, is_already_dumpd = false;
	bool is_video_mode = false;
	struct dsi_ctrl *ctrl;
	int master_ctrl_index;
	int i, ctrl_index;
	u32 wait_timeout;
	int vid_ret = 0;
	int ret = 0;

	if (unlikely(!display || !cmd_desc || transfer_type > USE_CPU)) {
		DSI_ERROR("[%s] invalid parameters, %pK, %pK, %u\n",
				dsi_display_type_name_get(display), display, cmd_desc, transfer_type);
		return -EINVAL;
	}

	if (unlikely(dsi_panel_is_fake(display->panel))) {
		DSI_INFO("[%s] bypass the send cmd for fake panel\n",
				dsi_display_type_name_get(display));
		return 0;
	}

	is_read_pkt = dsi_cmd_type_is_read(cmd_desc->msg.type);
	if (is_read_pkt)
		is_video_mode = !dsi_display_is_cmd_mode(display) && !dsi_display_is_ipi_command_mode(display);

	is_dual_port = display->display_info.is_dual_port;

	if (is_dual_port && !(cmd_desc->msg.flags & MIPI_DSI_MSG_UNICAST_COMMAND))
		is_broadcast_mode = true;
	else if (is_dual_port && cmd_desc->port_index != DSI_PORT_MAX)
		master_ctrl_index = cmd_desc->port_index;
	else
		master_ctrl_index = display->port[DSI_PORT_0].enabled ?
				DSI_PORT_0 : DSI_PORT_1;

	display_frame_timeout_get(display, &wait_timeout);

	if (transfer_type == USE_CPU && (transfer_flag & DSI_CMD_FLAG_EXIT_ULPS)) {
		dpu_idle_ulps_exit(display->display_type);
		dpu_hw_ulps_ctrl_dyn(display->connector, false);
		dsi_display_cmd_flush(display);
	}

	display_for_each_active_port(i, display) {
		ctrl = display->port[i].ctrl;
		ctrl_index = dsi_ctrl_hw_blk_id_get(ctrl);
		if (!is_broadcast_mode && (master_ctrl_index != ctrl_index))
			continue;

		/* wait all dsi ctrl cri is not busy */
		if (transfer_type == USE_CPU && (transfer_flag & DSI_CMD_FLAG_WAIT_CRI_AVAILABLE)) {
			if (dsi_ctrl_cri_is_busy(ctrl, wait_timeout)) {
				DSI_WARN("[%s] check dsi-%d cri avail timeout!, timeout %d\n",
						dsi_display_type_name_get(display),
						dsi_ctrl_hw_blk_id_get(ctrl), wait_timeout);
				dsi_cmd_dump(cmd_desc);
				is_already_dumpd = true;
			}
			DSI_DEBUG("wait cri available\n");
		}
	}

	/* get cmd state, make sure that the consistency of cmd in dual port */
	if (transfer_type == USE_CPU && (transfer_flag & DSI_CMD_FLAG_LOCK_MIPITX))
		dsi_cmd_send_lock(cmd_desc->lock, DSI_CMD_LOCK_CALLER_CPU_CMD);

	/* video mode scenario, prepare for video mode read back */
	if (is_read_pkt && is_video_mode) {
		dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_VIDEO_READ_BACK, false);
		vid_ret = dsi_video_read_back_prepare(display);
	}

	if (transfer_type == USE_CPU && (transfer_flag & DSI_CMD_FLAG_CRI_HOLD)) {
		display_for_each_active_port(i, display) {
			ctrl = display->port[i].ctrl;
			ctrl_index = dsi_ctrl_hw_blk_id_get(ctrl);
			if (!is_broadcast_mode && (master_ctrl_index != ctrl_index))
				continue;

			dsi_ctrl_cri_tx_ctrl(ctrl, CRI_MODE_PKT_STACK, 1);
		}
	}

	/* Send pre tx pkt for this read ops */
	if (is_read_pkt) {
		display_for_each_active_port(i, display) {
			ctrl = display->port[i].ctrl;
			ctrl_index = dsi_ctrl_hw_blk_id_get(ctrl);
			if (!is_broadcast_mode && (master_ctrl_index != ctrl_index))
				continue;

			if (is_video_mode && vid_ret)
				break;

			ret = dsi_ctrl_cmd_read_pre_tx(ctrl, cmd_desc);
			if (ret) {
				DSI_ERROR("[%s] failed to send pre tx cmd in dsi-%d\n",
					dsi_display_type_name_get(display),
					dsi_ctrl_hw_blk_id_get(ctrl));
				if (!is_already_dumpd) {
					dsi_cmd_dump(cmd_desc);
					is_already_dumpd = true;
				}
			}
		}
	}

	/**
	 * In the hw_ulps scenario, it is necessary to force refresh one frame
	 * to exit the ULPS state. However, for the read operation,
	 * the ULPS state needs to be exited before sending the read ops.
	 * Therefore, the MIPI State needs to be released in advance
	 * so that the dsip_commit thread can properly obtain the MIPI State
	 * for successfuly exit ULPS.
	 */
	if (transfer_flag & DSI_CMD_FLAG_EARLY_CLEAR_MIPI_STATE) {
		dsi_cmd_send_unlock(cmd_desc->lock);
		DSI_DEBUG("early clear mipi status\n");
	}

	display_for_each_active_port(i, display) {
		ctrl = display->port[i].ctrl;
		ctrl_index = dsi_ctrl_hw_blk_id_get(ctrl);
		if (!is_broadcast_mode && (master_ctrl_index != ctrl_index))
			continue;

		if (is_read_pkt && is_video_mode && vid_ret)
			break;

		ret = dsi_ctrl_cmd_transfer(ctrl, cmd_desc, transfer_type, wait_timeout);
		if (unlikely(ret)) {
			DSI_ERROR("[%s] failed to transfer cmd desc in dsi-%d\n",
					dsi_display_type_name_get(display),
					dsi_ctrl_hw_blk_id_get(ctrl));
			if (!is_already_dumpd) {
				dsi_cmd_dump(cmd_desc);
				is_already_dumpd = true;
			}
			break;
		}
	}

	/* video mode scenario, unprepare for video mode read back */
	if (is_read_pkt && is_video_mode) {
		if (vid_ret != -EPERM)
			dsi_video_read_back_unprepare(display);

		dpu_idle_enable_ctrl(IDLE_VOTE_TYPE_VIDEO_READ_BACK, true);
	}

	if (transfer_type == USE_CPU && (transfer_flag & DSI_CMD_FLAG_CRI_UNHOLD)) {
		display_for_each_active_port(i, display) {
			ctrl = display->port[i].ctrl;
			ctrl_index = dsi_ctrl_hw_blk_id_get(ctrl);
			if (!is_broadcast_mode && (master_ctrl_index != ctrl_index))
				continue;

			dsi_ctrl_cri_tx_ctrl(ctrl, CRI_MODE_PKT_STACK, 0);
		}
	}

	if (transfer_type == USE_CPU && (transfer_flag & DSI_CMD_FLAG_UNLOCK_MIPITX))
		dsi_cmd_send_unlock(cmd_desc->lock);

	if (transfer_type == USE_CPU && (transfer_flag & DSI_CMD_FLAG_ENTER_ULPS)) {
		dpu_idle_ulps_enter(display->display_type);
		dpu_hw_ulps_ctrl_dyn(display->connector, true);
	}

	return ret;
}

static u32 dsi_basic_cmd_flag_get(struct dsi_cmd_desc *cmd, u8 transfer_type,
		u32 cur_index, u32 num_cmds)
{
	u32 flag = 0;
	bool is_read_pkt;

	if (unlikely(!cmd || !num_cmds || cur_index >= num_cmds)) {
		DSI_ERROR("get invalid paramters, %pK, cur: %d, num:%d\n",
				cmd, cur_index, num_cmds);
		return flag;
	}

	if (transfer_type == USE_CMDLIST)
		return flag;

	is_read_pkt = dsi_cmd_type_is_read(cmd->msg.type);
	if (num_cmds == 1) {
		flag |= DSI_CMD_FLAG_EXIT_ULPS;
		flag |= DSI_CMD_FLAG_ENTER_ULPS;
		flag |= DSI_CMD_FLAG_LOCK_MIPITX;
		flag |= DSI_CMD_FLAG_WAIT_CRI_AVAILABLE;
		if (is_read_pkt)
			flag |= DSI_CMD_FLAG_EARLY_CLEAR_MIPI_STATE;
		else
			flag |= DSI_CMD_FLAG_UNLOCK_MIPITX;
	} else if (cur_index == 0) {
		flag |= DSI_CMD_FLAG_EXIT_ULPS;
		flag |= DSI_CMD_FLAG_LOCK_MIPITX;
		flag |= DSI_CMD_FLAG_WAIT_CRI_AVAILABLE;
		if (!is_read_pkt)
			flag |= DSI_CMD_FLAG_CRI_HOLD;
	} else if (cur_index == (num_cmds - 1)) {
		flag |= DSI_CMD_FLAG_UNLOCK_MIPITX;
		flag |= DSI_CMD_FLAG_ENTER_ULPS;
		if (!is_read_pkt)
			flag |= DSI_CMD_FLAG_CRI_UNHOLD;
	}

	DSI_DEBUG("get basic flag:0x%x\n", flag);
	return flag;
}

static int __dsi_cmd_set_send_with_cmdlist(struct dsi_display *display,
		struct dsi_cmd_set *cmd_set)
{
	struct dsi_cmd_desc *cmd_descs;
	struct dsi_cmd_desc *cmd_desc;
	struct dsi_cmd_cmdlist_node *created_node = NULL;
	struct dsi_cmd_cmdlist_node *dup_node, *next;
	enum dsi_cmd_set_state state;
	const char *cmd_set_name;
	int num_cmds, port_index;
	uint16_t flags = 0;
	int i, ret = 0;
	s64 cmdlist_node_id = 0;
	int grp_beg_idx = 0, grp_end_idx = -1;
	bool need_new_group = true;
	struct list_head pending_list;

	port_index = cmd_set->port_index;
	cmd_descs = cmd_set->cmds;
	num_cmds = cmd_set->num_cmds;
	state = cmd_set->cmd_state;
	cmd_set_name = dsi_panel_cmd_set_name_get(cmd_set->type);

	if (state == DSI_CMD_SET_STATE_LP)
		flags = MIPI_DSI_MSG_USE_LPM;

	mutex_lock(&display->cmd_send->cmdlist_node_list.lock);

	if (display->cmd_send->cmdlist_node_list.ch_id == -1) {
		DSI_WARN("[%s] cmdlist node list has been deinit\n",
				dsi_display_type_name_get(display));
		mutex_unlock(&display->cmd_send->cmdlist_node_list.lock);
		return -ECANCELED;
	}

	/* Remove duplicate node with same type before creating new one,
	 * to prevent cmdlist node accumulation when display is not updating.
	 */
	list_for_each_entry_safe(dup_node, next,
			&display->cmd_send->cmdlist_node_list.list, head) {
		if (dup_node->type == cmd_set->type) {
			DSI_INFO("[%s] replace duplicate %s cmdlist node\n",
					dsi_display_type_name_get(display), cmd_set_name);
			if (is_cmdlist_node(dup_node->cri_no_busy_node_id))
				cmdlist_node_delete(dup_node->cri_no_busy_node_id);
			if (is_cmdlist_node(dup_node->cri_busy_node_id))
				cmdlist_node_delete(dup_node->cri_busy_node_id);
			list_del(&dup_node->head);
			kfree(dup_node);
		}
	}

	DSI_DEBUG("send %s with %d cmds by cmdlist begin\n", cmd_set_name, num_cmds);
	INIT_LIST_HEAD(&pending_list);
	for (i = 0; i < num_cmds; i++) {
		cmd_desc = &cmd_descs[i];
		cmd_desc->port_index = port_index;
		cmd_desc->msg.flags |= flags;

		if (need_new_group) {
			ret = dsi_cmd_cmdlist_node_create(display->cmd_send,
					cmd_set, &cmdlist_node_id, &created_node);
			if (ret < 0)
				DSI_ERROR("[%s] failed to create cmdlist node 0x%llx\n",
					dsi_display_type_name_get(display), cmdlist_node_id);

			if (created_node) {
				list_add_tail(&created_node->head, &pending_list);
				created_node = NULL;
			}

			grp_beg_idx = i;
			need_new_group = false;
		}

		cmd_desc->cmdlist_node_id = cmdlist_node_id;

		if (!(cmd_desc->msg.flags & MIPI_DSI_MSG_BATCH_COMMAND) || i == num_cmds - 1) {
			need_new_group = true;
			grp_end_idx = i;
		}
		if (i == grp_beg_idx)
			cmd_desc->msg.flags |= MIPI_DSI_MSG_HOLD_COMMAND;
		if (i == grp_end_idx)
			cmd_desc->msg.flags |= MIPI_DSI_MSG_UNHOLD_COMMAND;

		DSI_DEBUG("get msg flag:0x%x\n", cmd_desc->msg.flags);
		ret = dsi_cmd_send(display, cmd_desc, USE_CMDLIST, 0);
		if (ret)
			DSI_ERROR("[%s] failed to send %s %d-th cmd, ret=%d\n",
					dsi_display_type_name_get(display),
					cmd_set_name, i, ret);
	}

	DSI_DEBUG("send %s with %d cmds by cmdlist success\n", cmd_set_name, num_cmds);

	/* add all nodes to list after all packets are written, avoid race with frame commit */
	if (!list_empty(&pending_list))
		list_splice_tail(&pending_list, &display->cmd_send->cmdlist_node_list.list);

	mutex_unlock(&display->cmd_send->cmdlist_node_list.lock);

	return ret;
}

static int __dsi_cmd_set_send_with_cpu(struct dsi_display *display,
		struct dsi_cmd_set *cmd_set)
{
	struct dsi_cmd_desc *cmd_descs;
	struct dsi_cmd_desc *cmd_desc;
	enum dsi_cmd_set_state state;
	const char *cmd_set_name;
	int num_cmds, port_index;
	uint16_t flags = 0;
	int i, ret = 0;
	u32 transfer_flag;
	struct dsi_cmd_lock_handle *lock = NULL;

	port_index = cmd_set->port_index;
	cmd_descs = cmd_set->cmds;
	num_cmds = cmd_set->num_cmds;
	state = cmd_set->cmd_state;
	cmd_set_name = dsi_panel_cmd_set_name_get(cmd_set->type);

	lock = dsi_cmd_send_lock_create(display->cmd_send);
	if (!lock) {
		DSI_ERROR("[%s] failed to create cmd send lock\n",
				dsi_display_type_name_get(display));
		return -EAGAIN;
	}

	if (state == DSI_CMD_SET_STATE_LP)
		flags = MIPI_DSI_MSG_USE_LPM;

	DSI_DEBUG("send %s with %d cmds by cpu begin\n", cmd_set_name, num_cmds);

	/* group by BATCH_COMMAND (same as cmdlist) */
	int grp_beg_idx = 0;
	bool need_new_group = true;

	for (i = 0; i < num_cmds; i++) {
		cmd_desc = &cmd_descs[i];
		cmd_desc->port_index = port_index;
		cmd_desc->msg.flags |= flags;

		transfer_flag = dsi_basic_cmd_flag_get(cmd_desc, USE_CPU, i, num_cmds);

		/* clear hold/unhold from dsi_basic_cmd_flag_get */
		transfer_flag &= (~DSI_CMD_FLAG_CRI_HOLD);
		transfer_flag &= (~DSI_CMD_FLAG_CRI_UNHOLD);

		/* group by BATCH_COMMAND (consistent with cmdlist) */
		if (need_new_group) {
			grp_beg_idx = i;
			need_new_group = false;
			transfer_flag |= DSI_CMD_FLAG_WAIT_CRI_AVAILABLE;
			DSI_DEBUG("cmd[%d] new group start\n", i);
		}

		if (!(cmd_desc->msg.flags & MIPI_DSI_MSG_BATCH_COMMAND) ||
				i == num_cmds - 1) {
			need_new_group = true;
			if (grp_beg_idx != i) {
				transfer_flag |= DSI_CMD_FLAG_CRI_UNHOLD;
				DSI_DEBUG("cmd[%d] group [%d-%d] UNHOLD\n",
						i, grp_beg_idx, i);
			} else {
				DSI_DEBUG("cmd[%d] single cmd group, no hold/unhold\n", i);
			}
		} else {
			if (i == grp_beg_idx) {
				transfer_flag |= DSI_CMD_FLAG_CRI_HOLD;
				DSI_DEBUG("cmd[%d] group [%d-...] HOLD\n", i, grp_beg_idx);
			}
		}

		cmd_desc->lock = lock;

		DSI_DEBUG("get flag:0x%x, 0x%hx\n", transfer_flag, cmd_desc->msg.flags);
		ret = dsi_cmd_send(display, cmd_desc, USE_CPU, transfer_flag);
		if (ret)
			DSI_ERROR("[%s] failed to send %s %d-th cmd, ret=%d\n",
					dsi_display_type_name_get(display),
					cmd_set_name, i, ret);

		/* post wait for cmdlist send is useless */
		if (unlikely(cmd_desc->post_wait_us))
			usleep_range(cmd_desc->post_wait_us, (cmd_desc->post_wait_us + 10));

		cmd_desc->lock = NULL;
	}

	dsi_cmd_send_lock_destroy(lock);
	lock = NULL;

	DSI_DEBUG("send %s with %d cmds by cpu success\n", cmd_set_name, num_cmds);
	return ret;
}

static struct dsi_cmd_set *dsi_cmd_set_duplicate(struct dsi_cmd_set *cmd_set)
{
	struct dsi_cmd_set *new_cmd_set = NULL;
	struct dsi_cmd_desc *cmd, *cmds = NULL;
	struct dsi_cmd_set_update_info *infos = NULL;
	uint8_t *tx_buf, *rx_buf;
	int i, ret;

	new_cmd_set = kzalloc(sizeof(struct dsi_cmd_set), GFP_KERNEL);
	if (unlikely(!new_cmd_set))
		return ERR_PTR(-ENOMEM);

	cmds = kcalloc(cmd_set->num_cmds, sizeof(*cmd_set->cmds), GFP_KERNEL);
	if (unlikely(!cmds)) {
		DSI_ERROR("cmds alloc failed!\n");
		ret = -ENOMEM;
		goto error_with_release_cmd_set;
	}

	// dsi_cmd_set_dump(cmd_set);

	memcpy(new_cmd_set, cmd_set, sizeof(struct dsi_cmd_set));
	/* duplicate cmds */
	for (i = 0; i < cmd_set->num_cmds; ++i) {
		cmd = &cmds[i];
		memcpy(cmd, &cmd_set->cmds[i], sizeof(struct dsi_cmd_desc));
		tx_buf = NULL;
		rx_buf = NULL;
		cmd->msg.tx_buf = NULL;
		cmd->msg.rx_buf = NULL;
		if (likely(cmd->msg.tx_len)) {
			tx_buf = kzalloc(cmd->msg.tx_len, GFP_KERNEL);
			if (unlikely(!tx_buf)) {
				ret = -ENOMEM;
				goto error_with_release_cmds;
			}
			memcpy(tx_buf, (const void *)cmd_set->cmds[i].msg.tx_buf, cmd->msg.tx_len);
		}

		if (unlikely(cmd->msg.rx_len)) {
			rx_buf = kzalloc(cmd->msg.rx_len, GFP_KERNEL);
			if (unlikely(!rx_buf)) {
				ret = -ENOMEM;

				kfree(tx_buf);
				goto error_with_release_cmds;
			}
			memcpy(rx_buf, cmd_set->cmds[i].msg.rx_buf, cmd->msg.rx_len);
		}
		cmd->msg.tx_buf = tx_buf;
		cmd->msg.rx_buf = rx_buf;
	}

	if (cmd_set->num_infos) {
		infos = kcalloc(cmd_set->num_infos, sizeof(*cmd_set->infos), GFP_KERNEL);
		if (unlikely(!infos)) {
			DSI_ERROR("infos alloc failed!\n");
			ret = -ENOMEM;
			goto error_with_release_cmds;
		}
		memcpy(infos, cmd_set->infos, sizeof(*cmd_set->infos) * cmd_set->num_infos);
	}

	new_cmd_set->cmds = cmds;
	new_cmd_set->num_infos = cmd_set->num_infos;
	new_cmd_set->infos = infos;
	/* delete in __dsi_cmd_set_send */
	new_cmd_set->delete_after_usage = true;
	// dsi_cmd_set_dump(new_cmd_set);
	return new_cmd_set;

error_with_release_cmds:
	while (--i >= 0) {
		kfree(cmds[i].msg.tx_buf);
		kfree(cmds[i].msg.rx_buf);
	}
	kfree(cmds);
error_with_release_cmd_set:
	kfree(new_cmd_set);
	return ERR_PTR(ret);
}

int dsi_cmd_set_send(struct dsi_display *display, enum dsi_cmd_set_type type,
		struct dsi_cmd_set *cmd_set, u8 transfer_type)
{
	struct dsi_cmd_set *new_cmd_set;
	struct dsi_cmd_desc *cmd_descs;
	const char *cmd_set_name;
	const char *display_name;
	int num_cmds;
	int ret = 0;

	if (unlikely(!display)) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	display_name = dsi_display_type_name_get(display);
	cmd_set_name = cmd_set ? dsi_panel_cmd_set_name_get(cmd_set->type) :
			dsi_panel_cmd_set_name_get(type);

	if (unlikely(dsi_panel_is_fake(display->panel))) {
		DSI_INFO("[%s] bypass send %s for fake panel\n", display_name, cmd_set_name);
		return 0;
	}

	if (!cmd_set) {
		cmd_set = dsi_panel_cmd_set_get_by_type(display->panel, type);
		if (!cmd_set) {
			DSI_ERROR("[%s] fail to find the cmd_set of type %d\n", display_name, type);
			return -EINVAL;
		}
	}

	cmd_descs = cmd_set->cmds;
	num_cmds = cmd_set->num_cmds;
	if (IS_ERR_OR_NULL(cmd_descs) || unlikely(!num_cmds)) {
		DSI_DEBUG("no commands in %s to send, num cmds = %d\n",
				cmd_set_name, num_cmds);
		goto error;
	}

	cmd_set->delete_after_usage = false;

	if (transfer_type == USE_CMDLIST) {
		if (dsi_cmd_mgr_is_enabled(display->cmd_mgr)) {
			/* delete after use */
			new_cmd_set = dsi_cmd_set_duplicate(cmd_set);
			if (IS_ERR_OR_NULL(new_cmd_set)) {
				DSI_ERROR("[%s] failed to duplicate %s\n", display_name, cmd_set_name);
				return -EAGAIN;
			}
			new_cmd_set->delete_after_usage = true;
			ret = dsi_cmd_mgr_push(display->cmd_mgr, new_cmd_set, transfer_type);
		} else {
			ret = __dsi_cmd_set_send_with_cmdlist(display, cmd_set);
		}
	} else {  /* USE_CPU */
		dsi_display_cmd_power_prepare(display->connector);
		ret = __dsi_cmd_set_send_with_cpu(display, cmd_set);
		dsi_display_cmd_power_unprepare(display->connector);

		/* reduce the quota in this frame immediately. */
		if (dsi_cmd_mgr_is_enabled(display->cmd_mgr))
			dsi_cmd_mgr_quota_update(display->cmd_mgr, cmd_set);
	}

	if (ret) {
		if (ret == -ECANCELED)
			DSI_WARN("[%s] %s canceled, display is shutting down\n",
					display_name, cmd_set_name);
		else
			DSI_ERROR("[%s] failed to send %s, ret = %d\n",
					display_name, cmd_set_name, ret);
	}
error:
	DSI_DEBUG("cmd set:%s, tansfer_type:%s, cmd_mgr:%s\n", cmd_set_name,
			transfer_type == USE_CPU ? "cpu" : "cmdlist",
			dsi_cmd_mgr_is_enabled(display->cmd_mgr) ? "enabled" : "disable");
	return ret;
}


static int dsi_debugfs_cmd_set_send_show(struct seq_file *s, void *unused)
{
	struct dsi_display *display = s->private;
	struct dsi_debug_cmd_list *debug_cmd_list = &display->cmd_send->debug_cmd_list;
	struct dsi_debug_cmd_node *node = NULL;

	if (list_empty(&debug_cmd_list->list))
		return 0;

	spin_lock(&debug_cmd_list->lock);
	list_for_each_entry(node, &debug_cmd_list->list, head) {
		seq_printf(s, "%s, priority_level:%d, transfer type:%s\n",
				dsi_panel_cmd_set_name_get(node->type),
				node->priority_level,
				node->transfer_type == USE_CPU ? "cpu" : "cmdlist");
	}
	spin_unlock(&debug_cmd_list->lock);

	return 0;
}


bool dsi_cmd_set_send_debug(struct dsi_cmd_send *cmd_send)
{
	struct dsi_debug_cmd_list *debug_cmd_list;
	struct dsi_debug_cmd_node *node = NULL, *next;
	struct dsi_display *display;
	struct dsi_panel *panel;
	struct dsi_cmd_set *cmd_set;
	bool has_cmdlist_cmd = false;
	int ret;

	if (!unlikely(cmd_send)) {
		DSI_ERROR("invalid parameter\n");
		return false;
	}

	debug_cmd_list = &cmd_send->debug_cmd_list;

	spin_lock(&debug_cmd_list->lock);
	if (list_empty(&debug_cmd_list->list)) {
		spin_unlock(&debug_cmd_list->lock);
		DSI_DEBUG("not cmd set to be send by debugfs\n");
		return false;
	}

	display = cmd_send->display;
	panel = display->panel;
	list_for_each_entry_safe(node, next, &debug_cmd_list->list, head) {
		cmd_set = dsi_panel_cmd_set_get_by_type(panel, node->type);
		if (!cmd_set->num_cmds) {
			DSI_WARN("cmd set type: %d is unsupported for this mode\n",
					node->type);
			continue;
		}
		cmd_set->priority_level = node->priority_level;
		ret = dsi_cmd_set_send(display, cmd_set->type, cmd_set, node->transfer_type);
		if (ret) {
			DSI_WARN("faied to push cmd set %d to priority queue\n",
					node->type);
			continue;
		}

		if (node->transfer_type == USE_CMDLIST)
			has_cmdlist_cmd = true;
		DSI_DEBUG("push cmd set %d to queue and update priority level %d\n",
				node->type, node->priority_level);
	}
	spin_unlock(&debug_cmd_list->lock);

	return has_cmdlist_cmd;
}


static ssize_t dsi_cmd_send_debugfs_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct seq_file *s = file->private_data;
	struct dsi_display *display = s->private;
	struct dsi_debug_cmd_list *debug_cmd_list = &display->cmd_send->debug_cmd_list;
	struct dsi_debug_cmd_node *node, *next;
	u32 priority_level, transfer_type;
	u8 *buf;
	int ret, type;

	buf = memdup_user(ubuf, count);
	if (IS_ERR(buf))
		return -PTR_ERR(buf);

	/**
	 * format: cmd_set_type,priority_level,transfer_type
	 */
	ret = sscanf(buf, "%d,%d,%d", &type, &priority_level, &transfer_type);
	if (ret != 3) {
		DSI_ERROR("failed to parse cmd set send info, example: echo 2,0,1 > cmd_set_send\n");
		ret = -EINVAL;
		goto error;
	}

	if (type < 0) {
		spin_lock(&debug_cmd_list->lock);
		list_for_each_entry_safe(node, next, &debug_cmd_list->list, head) {
			list_del(&node->head);
			kfree(node);
		}
		debug_cmd_list->count = 0;
		spin_unlock(&debug_cmd_list->lock);
		DSI_INFO("cmd set list has been cleared");
		ret = count;
		goto error;
	}

	if (type >= DSI_CMD_SET_MAX) {
		DSI_ERROR("invalid cmd set type: %d\n", type);
		ret = -EINVAL;
		goto error;
	}

	node = kzalloc(sizeof(*node), GFP_KERNEL);
	if (!node) {
		DSI_ERROR("no memory to store cmd set %d, %d\n",
				type, priority_level);
		ret = -ENOMEM;
		goto error;
	}

	spin_lock(&debug_cmd_list->lock);

	node->type = type;
	node->priority_level = priority_level;
	node->transfer_type = transfer_type ? USE_CPU : USE_CMDLIST;
	debug_cmd_list->count++;
	list_add_tail(&node->head, &debug_cmd_list->list);

	ret = count;
	kfree(buf);
	DSI_INFO("add cmd set:%s, priority:%d, transfer type:%s,success\n",
			dsi_panel_cmd_set_name_get(type), priority_level,
			node->transfer_type == USE_CPU ? "cpu" : "cmdlist");

	spin_unlock(&debug_cmd_list->lock);

	return ret;

error:
	kfree(buf);
	return ret;
}


static int dsi_cmd_send_lock_debugfs_show(struct seq_file *s, void *unused)
{
	struct dsi_display *display = s->private;
	struct dsi_cmd_send *cmd_send = display->cmd_send;
	u64 held_us;

	if (cmd_send->owner_caller == DSI_CMD_LOCK_CALLER_NONE) {
		seq_puts(s, "unlocked\n");
	} else {
		held_us = ktime_to_us(ktime_get()) - cmd_send->locked_at_us;
		seq_printf(s, "locked by %s pid=%d for %llu us\n",
			   dsi_cmd_lock_caller_name(cmd_send->owner_caller),
			   cmd_send->owner_pid, held_us);
	}

	return 0;
}

static int dsi_cmd_send_lock_debugfs_open(struct inode *inode, struct file *file)
{
	return single_open(file, dsi_cmd_send_lock_debugfs_show, inode->i_private);
}

static const struct file_operations dsi_cmd_send_lock_debugfs_fops = {
	.open    = dsi_cmd_send_lock_debugfs_open,
	.read    = seq_read,
	.llseek  = seq_lseek,
	.release = single_release,
};

static int dsi_cmd_send_debugfs_open(struct inode *inode, struct file *file)
{
	return single_open(file, dsi_debugfs_cmd_set_send_show, inode->i_private);
}

static const struct file_operations dsi_cmd_send_debugfs_fops = {
	.open          = dsi_cmd_send_debugfs_open,
	.write         = dsi_cmd_send_debugfs_write,
	.read	       = seq_read,
	.release       = single_release,
};

int dsi_cmd_send_debugfs_create(struct dsi_display *display, struct dentry *root)
{
	int ret = 0;
	struct dentry *file;

	if (unlikely(!display || !display->cmd_send || !root)) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	file = debugfs_create_file("cmd_set_send", 0600,
			root, display, &dsi_cmd_send_debugfs_fops);
	if (!file) {
		DSI_ERROR("failed to create cmd_set_send\n");
		ret = PTR_ERR(file);
	}

	file = debugfs_create_file("cmd_send_lock", 0400,
			root, display, &dsi_cmd_send_lock_debugfs_fops);
	if (!file) {
		DSI_ERROR("failed to create cmd_send_lock\n");
		ret = PTR_ERR(file);
	}

	return ret;
}

void dsi_cmd_send_debugfs_destroy(struct dsi_display *display)
{
	struct dsi_debug_cmd_node *node, *next;

	if (unlikely(!display || !display->cmd_send)) {
		DSI_ERROR("invalid parameter\n");
		return;
	}

	list_for_each_entry_safe(node, next, &display->cmd_send->debug_cmd_list.list, head) {
		list_del(&node->head);
		kfree(node);
	}
}


int dsi_cmd_send_init(struct dsi_display *display)
{
	struct dsi_cmd_send *cmd_send;

	if (unlikely(!display))
		return -EINVAL;

	cmd_send = kzalloc(sizeof(*cmd_send), GFP_KERNEL);
	if (!cmd_send) {
		DSI_ERROR("cmd_send alloc failed!\n");
		return -ENOMEM;
	}

	mutex_init(&cmd_send->send_lock);

	spin_lock_init(&cmd_send->debug_cmd_list.lock);
	INIT_LIST_HEAD(&cmd_send->debug_cmd_list.list);

	dsi_cmd_cmdlist_node_list_create(cmd_send);

	cmd_send->display = display;
	display->cmd_send = cmd_send;

	return 0;
}


void dsi_cmd_send_deinit(struct dsi_display *display)
{
	mutex_destroy(&display->cmd_send->send_lock);
	dsi_cmd_cmdlist_node_list_destroy(display->cmd_send);

	kfree(display->cmd_send);
	display->cmd_send = NULL;
}
