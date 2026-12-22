// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2026 XiaoMi, Inc.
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
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/uaccess.h>
#include <linux/miscdevice.h>
#include <linux/fs.h>
#include <linux/device.h>
#include <linux/wait.h>
#include <linux/list.h>
#include <linux/genalloc.h>
#include <linux/jiffies.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/of_platform.h>
#include <linux/iommu.h>
#include <linux/spinlock.h>
#include <linux/completion.h>
#include "hpc_internal.h"

struct hpcrpc_ioctl_msg {
	size_t size;
	uintptr_t buf;
};

struct hpcrpc_pid_record {
	pid_t pid;
	bool flag;
	atomic_t count;
	struct list_head list;
};

struct hpcrpc_pid_info {
	atomic_t total_count;
	struct list_head head;
	struct mutex mutex;
};

struct hpcrpc_mem_mng {
	struct list_head mem_list;
	struct list_head rsv_iova_list;
	struct mutex map_lock;
};

struct hpcrpc_user_ctx {
	struct list_head node;
	int pid;
	int tid;
	int id;
	struct hpcrpc_device *hpcrpc;
	wait_queue_head_t readq;
	struct list_head recv_list;
	struct list_head send_list;
	struct mutex msg_list_lock;
	struct hpcrpc_mem_mng mem_mng;
	atomic_t fd_closed;
	struct kref refcount;
	struct file *filp;

	atomic_t pending_ops;
	wait_queue_head_t close_wait;
	bool closing;
};

enum hpcrpc_msg_type {
	OWNER_TYPE_UNKNOWN,
	OWNER_TYPE_KERNEL,
	OWNER_TYPE_USER,
	OWNER_TYPE_MAX,
};

enum hpcrpc_msg_send_type {
	SEND_TYPE_UNKNOWN,
	SEND_TYPE_ASYNC,
	SEND_TYPE_SYNC,
	SEND_TYPE_MAX,
};

struct hpcrpc_msg {
	unsigned int index;
	unsigned int owner_type;
	unsigned int send_mode;
	pid_t pid;
	uint64_t *data;
	uint64_t *data_recv;
	struct work_struct put_work;
	struct completion comp_sync;
	struct list_head ctx_mng_node;
	struct hpcrpc_user_ctx *uctx;
	struct hpcrpc_msgbuf *msgbuf;
	struct mutex op_mutex;
	spinlock_t list_lock;
	enum {
		MSG_STATE_IDLE,
		MSG_STATE_SENT,
		MSG_STATE_RECEIVED
	} state;
};

struct hpcrpc_msgbuf {
	unsigned int block_num;
	unsigned int reserved_block_num;
	unsigned int block_size_tx;
	unsigned int block_size_rx;
	void *buf_addr;
	struct mutex msg_lock;
	unsigned long *bitmap;
	struct hpcrpc_msg *msg_pool;
	wait_queue_head_t block_alloc_wait;
};

struct hpcrpc_block_recv_work {
	struct work_struct rx_work;
	unsigned int block_index;
	struct hpcrpc_device *rpc;
};

struct hpcrpc_device {
	struct hpc_device *hdev;
	struct device *dev;
	struct miscdevice miscdev;
	struct hpcrpc_msgbuf msg_info;
	struct mutex mbox_hw_lock;
	struct list_head uctxs;
	struct mutex uctx_list_lock;
	struct idr uctx_idr;
	struct hpcrpc_pid_info *pid_info;
	struct mbox_client mbox_cl;
	struct mbox_chan *mbox_tx;
	struct mbox_chan *mbox_rx;
	struct workqueue_struct *wq;
	uint64_t send_count;
	uint64_t recv_count;
	struct mutex seq_num_lock;
	struct mutex force_release_mutex;
};

static DEFINE_SPINLOCK(uctx_idr_spinlock);
struct hpcrpc_device *g_hpcrpc_dev;

#define RPCMSG_OP_LOCK(msgp) mutex_lock(&msgp->op_mutex)
#define RPCMSG_OP_UNLOCK(msgp) mutex_unlock(&msgp->op_mutex)

#define RPCMSG_LIST_LOCK(msgp) spin_lock(&msgp->list_lock)
#define RPCMSG_LIST_UNLOCK(msgp) spin_unlock(&msgp->list_lock)

#define CTX_FORCE_RELEASE_LOCK() mutex_lock(&g_hpcrpc_dev->force_release_mutex)
#define CTX_FORCE_RELEASE_UNLOCK() mutex_unlock(&g_hpcrpc_dev->force_release_mutex)

#define HPC_PWR_LOCK()   mutex_lock(&g_hpcrpc_dev->hdev->lock)
#define HPC_PWR_UNLOCK() mutex_unlock(&g_hpcrpc_dev->hdev->lock)

#define miscdev_to_hrpc(d) container_of(d, struct hpcrpc_device, miscdev)

static int hpcrpc_uctx_unmap_and_free_mem_nodes(struct hpcrpc_user_ctx *huctx);
static int hpcrpc_uctx_release_and_free_rsv_iova_nodes(struct hpcrpc_user_ctx *huctx);
static void hpcrpc_user_ctx_deinit(struct hpcrpc_user_ctx *huctx);

static inline void fd_closed_normal_init(struct hpcrpc_user_ctx *huctx)
{
	atomic_set(&huctx->fd_closed, 0);
}

static inline void fd_closed_normal_set(struct hpcrpc_user_ctx *huctx)
{
	atomic_set(&huctx->fd_closed, 1);
}

static inline bool is_fd_closed_normal(struct hpcrpc_user_ctx *huctx)
{
	return (atomic_read(&huctx->fd_closed) == 1);
}

static void hpcrpc_ctx_release(struct kref *ref)
{
	struct hpcrpc_user_ctx *huctx = container_of(ref, struct hpcrpc_user_ctx, refcount);

	hpcrpc_user_ctx_deinit(huctx);
}

static void hpcrpc_msg_buf_block_release(struct hpcrpc_msg *msg, bool need_op_lock)
{
	struct hpcrpc_msgbuf *msgbuf = msg->msgbuf;

	if (need_op_lock)
		RPCMSG_OP_LOCK(msg);
	msg->state = MSG_STATE_IDLE;
	msg->owner_type = OWNER_TYPE_UNKNOWN;
	msg->send_mode = SEND_TYPE_UNKNOWN;
	msg->pid = 0;
	msg->uctx = NULL;
	INIT_LIST_HEAD(&msg->ctx_mng_node);
	if (need_op_lock)
		RPCMSG_OP_UNLOCK(msg);

	mutex_lock(&msgbuf->msg_lock);
	clear_bit(msg->index, msgbuf->bitmap);
	mutex_unlock(&msgbuf->msg_lock);

	wake_up(&msgbuf->block_alloc_wait);
}

static struct hpcrpc_user_ctx *get_hpcuctx_from_filp(struct file *file)
{
	struct hpcrpc_user_ctx *ctx;

	if (!file->private_data)
		return NULL;

	ctx = file->private_data;
	if (!ctx->hpcrpc)
		return NULL;

	return ctx;
}

static int hpcrpc_input_para_parse(struct hpcrpc_ioctl_msg *user_msg,
	char __user *arg, unsigned int max_size)
{
	int ret;

	if (arg) {
		ret = copy_from_user(user_msg, arg, sizeof(*user_msg));
		if (ret != 0) {
			ret = -EFAULT;
			goto out;
		}
	}

	if (user_msg->size > max_size ||
		!access_ok((const void __user *)user_msg->buf, user_msg->size)) {
		ret = -EFAULT;
		goto out;
	}

	return 0;
out:
	return ret;
}

static int hpcrpc_msg_buf_block_alloc(struct hpcrpc_msgbuf *info, bool is_reserved)
{
	int id, ret;
	unsigned long start = 0;
	unsigned long size = info->block_num;

	if (is_reserved) {
		start = size;
		size += info->reserved_block_num;
	}

	for (;;) {
		mutex_lock(&info->msg_lock);
		id = find_next_zero_bit(info->bitmap, size, start);

		if (id < size) {
			set_bit(id, info->bitmap);
			mutex_unlock(&info->msg_lock);
			break;
		}

		mutex_unlock(&info->msg_lock);

		ret = wait_event_interruptible_timeout(
			info->block_alloc_wait,
			find_next_zero_bit(info->bitmap, size, start) < size,
			msecs_to_jiffies(60000)
		);

		if (ret < 0)
			return ret;
		else if (ret == 0)
			return -ETIME;
	}

	return id;
}

static inline int mbox_send_index(struct mbox_chan *chan, int index)
{
	int mbox_msg[2] = { 1, index };
	int ret;

	ret = mbox_send_message(chan, mbox_msg);
	if (ret < 0)
		return ret;

	return 0;
}

static struct hpcrpc_msg *hpcrpc_msg_send(struct hpcrpc_user_ctx *huctx,
	struct hpcrpc_ioctl_msg *user_msg, unsigned int owner, unsigned int send_mode)
{
	int id, length;
	struct hpcrpc_msgbuf *info = &huctx->hpcrpc->msg_info;
	struct hpcrpc_msg *msg;
	bool is_reserved_msg_node = (owner == OWNER_TYPE_KERNEL);
	uint64_t seq;
	int ret;

	id = hpcrpc_msg_buf_block_alloc(info, is_reserved_msg_node);
	if (id < 0)
		goto out;

	msg = &info->msg_pool[id];

	RPCMSG_OP_LOCK(msg);
	msg->owner_type = owner;
	msg->send_mode = send_mode;
	msg->pid = current->tgid;
	msg->uctx = huctx;

	if (owner == OWNER_TYPE_USER) {
		kref_get(&huctx->refcount);
		length = copy_from_user(msg->data, (const void __user *)user_msg->buf, user_msg->size);
		if (length != 0)
			goto release_block;
	} else if (owner == OWNER_TYPE_KERNEL) {
		memcpy(msg->data, (const void *)user_msg->buf, user_msg->size);
		dma_wmb();
	} else {
		goto release_block;
	}

	mutex_lock(&huctx->hpcrpc->mbox_hw_lock);
	seq = g_hpcrpc_dev->send_count++;
	ret = mbox_send_index(huctx->hpcrpc->mbox_tx, id);
	mutex_unlock(&huctx->hpcrpc->mbox_hw_lock);
	if (ret)
		goto release_block;

	msg->state = MSG_STATE_SENT;

	if (send_mode == SEND_TYPE_ASYNC && !is_reserved_msg_node) {
		mutex_lock(&huctx->msg_list_lock);
		RPCMSG_LIST_LOCK(msg);
		list_add_tail(&msg->ctx_mng_node, &huctx->send_list);
		RPCMSG_LIST_UNLOCK(msg);
		mutex_unlock(&huctx->msg_list_lock);
	}

	RPCMSG_OP_UNLOCK(msg);
	return msg;
release_block:
	if (msg->owner_type == OWNER_TYPE_USER)
		kref_put(&huctx->refcount, hpcrpc_ctx_release);
	hpcrpc_msg_buf_block_release(msg, false);
	RPCMSG_OP_UNLOCK(msg);
out:
	return NULL;
}

static int hpcrpc_msg_iovoker_async(struct hpcrpc_user_ctx *huctx, char __user *arg)
{
	int ret;
	struct hpcrpc_msg *msg;
	struct hpcrpc_ioctl_msg user_msg;
	struct hpcrpc_msgbuf *info = &huctx->hpcrpc->msg_info;

	atomic_inc(&huctx->pending_ops);
	smp_mb__after_atomic();
	if (huctx->closing) {
		ret = -ESHUTDOWN;
		goto out;
	}

	if (is_npu_excp_true()) {
		ret = -EREMOTEIO;
		goto out;
	}

	ret = hpcrpc_input_para_parse(&user_msg, arg, info->block_size_tx);
	if (ret)
		goto out;

	HPC_PWR_LOCK();
	if (hdev_booted(g_hpcrpc_dev->hdev) == false) {
		ret = -EREMOTEIO;
		goto out_unlock;
	}
	msg = hpcrpc_msg_send(huctx, &user_msg, OWNER_TYPE_USER, SEND_TYPE_ASYNC);
	HPC_PWR_UNLOCK();
	if (!msg) {
		ret = -ECOMM;
		goto out;
	}

	if (atomic_dec_and_test(&huctx->pending_ops))
		wake_up_all(&huctx->close_wait);
	return 0;
out_unlock:
	HPC_PWR_UNLOCK();
out:

	if (atomic_dec_and_test(&huctx->pending_ops))
		wake_up_all(&huctx->close_wait);
	return ret;
}

static int hpcrpc_msg_data_recv(struct hpcrpc_user_ctx *huctx,
				struct hpcrpc_msg *msg, struct hpcrpc_ioctl_msg *msg_buf)
{
	int ret = 0;

	RPCMSG_OP_LOCK(msg);
	if (msg->owner_type == OWNER_TYPE_USER) {
		ret = copy_to_user((void __user *)(msg_buf->buf), (void *)msg->data_recv, msg_buf->size);
		if (ret != 0) {
			ret = -EFAULT;
			goto release_block;
		}
	} else if (msg->owner_type == OWNER_TYPE_KERNEL) {
		dma_rmb();
		memcpy((void *)msg_buf->buf, (const void *)msg->data_recv, msg_buf->size);
	}

release_block:
	hpcrpc_msg_buf_block_release(msg, false);
	kref_put(&huctx->refcount, hpcrpc_ctx_release);
	RPCMSG_OP_UNLOCK(msg);

	return ret;
}

static int hpcrpc_msg_acquire_async(struct hpcrpc_user_ctx *huctx, char __user *arg)
{
	struct hpcrpc_ioctl_msg user_msg;
	struct hpcrpc_msgbuf *info = &huctx->hpcrpc->msg_info;
	struct hpcrpc_msg *msg;
	int ret;

	if (is_npu_excp_true())
		return -EREMOTEIO;

	if (hdev_booted(g_hpcrpc_dev->hdev) == false)
		return -EREMOTEIO;

	ret = hpcrpc_input_para_parse(&user_msg, arg, info->block_size_rx);
	if (ret)
		goto out;

	mutex_lock(&huctx->msg_list_lock);
	while (list_empty(&huctx->recv_list)) {
		mutex_unlock(&huctx->msg_list_lock);

		ret = wait_event_interruptible_exclusive(huctx->readq, !list_empty(&huctx->recv_list) || is_npu_excp_true());
		if (ret != 0) {
			ret = -ERESTARTSYS;
			goto out;
		}

		if (is_npu_excp_true()) {
			ret = -EREMOTEIO;
			goto out;
		}
		mutex_lock(&huctx->msg_list_lock);
	}

	msg = list_first_entry(&huctx->recv_list, struct hpcrpc_msg, ctx_mng_node);
	RPCMSG_LIST_LOCK(msg);
	list_del(&msg->ctx_mng_node);
	RPCMSG_LIST_UNLOCK(msg);
	mutex_unlock(&huctx->msg_list_lock);

	ret = hpcrpc_msg_data_recv(huctx, msg, &user_msg);
	if (ret)
		goto out;

	return 0;
out:
	return ret;
}

static int hpcrpc_msg_iovoker_sync(struct hpcrpc_user_ctx *huctx, char __user *arg)
{
	int ret;
	struct hpcrpc_msg *msg;
	struct hpcrpc_ioctl_msg user_msg;
	struct hpcrpc_msgbuf *info = &huctx->hpcrpc->msg_info;

	atomic_inc(&huctx->pending_ops);
	smp_mb__after_atomic();
	if (huctx->closing) {
		ret = -ESHUTDOWN;
		goto out;
	}

	if (is_npu_excp_true()) {
		ret = -EREMOTEIO;
		goto out;
	}

	ret = hpcrpc_input_para_parse(&user_msg, arg, info->block_size_tx);
	if (ret)
		goto out;

	HPC_PWR_LOCK();
	if (hdev_booted(g_hpcrpc_dev->hdev) == false) {
		ret = -EREMOTEIO;
		goto out_unlock;
	}
	msg = hpcrpc_msg_send(huctx, &user_msg, OWNER_TYPE_USER, SEND_TYPE_SYNC);
	HPC_PWR_UNLOCK();
	if (!msg) {
		ret = -ECOMM;
		goto out;
	}

	if (wait_for_completion_timeout(&msg->comp_sync, msecs_to_jiffies((4 * 1000))) == 0) {
		ret = -ETIME;
		goto out;
	}

	ret = hpcrpc_msg_data_recv(huctx, msg, &user_msg);
	if (ret)
		goto out;

	if (atomic_dec_and_test(&huctx->pending_ops))
		wake_up_all(&huctx->close_wait);

	return 0;
out_unlock:
	HPC_PWR_UNLOCK();
out:

	if (atomic_dec_and_test(&huctx->pending_ops))
		wake_up_all(&huctx->close_wait);

	return ret;
}

static int cancel_pid_info_push(struct hpcrpc_pid_info *info, pid_t pid)
{
	struct hpcrpc_pid_record *entry = NULL;
	int new_count = 0;

	if (!info)
		return -EINVAL;

	mutex_lock(&info->mutex);

	list_for_each_entry(entry, &info->head, list) {
		if (entry->pid == pid) {
			new_count = atomic_inc_return(&entry->count);

			mutex_unlock(&info->mutex);
			return new_count;
		}
	}

	entry = kzalloc(sizeof(*entry), GFP_KERNEL);
	if (!entry) {
		mutex_unlock(&info->mutex);
		return -ENOMEM;
	}

	entry->pid  = pid;
	entry->flag = false;
	atomic_set(&entry->count, 1);
	list_add_tail(&entry->list, &info->head);
	atomic_inc(&info->total_count);

	new_count = 1;

	mutex_unlock(&info->mutex);
	return new_count;
}

static int cancel_pid_info_pop(struct hpcrpc_pid_info *info, pid_t pid)
{
	struct hpcrpc_pid_record *entry = NULL, *tmp = NULL;
	int ret = -ENOENT;

	if (!info)
		return -EINVAL;

	mutex_lock(&info->mutex);

	list_for_each_entry_safe(entry, tmp, &info->head, list) {
		if (entry->pid == pid) {
			list_del(&entry->list);
			kfree(entry);
			atomic_dec(&info->total_count);
			ret = 0;
			break;
		}
	}

	mutex_unlock(&info->mutex);
	return ret;
}

static bool send_cancel_pid(struct hpcrpc_user_ctx *huctx, uint32_t pid)
{
	uint32_t cancel_msg[5] = { current->tgid, current->pid, 24, 0x1001, pid };
	struct hpcrpc_ioctl_msg kernel_msg;
	struct hpcrpc_msg *msg;
	bool is_cancel_succ = false;

	kernel_msg.size = sizeof(cancel_msg);
	kernel_msg.buf = (uintptr_t)&cancel_msg;

	msg = hpcrpc_msg_send(huctx, &kernel_msg, OWNER_TYPE_KERNEL, SEND_TYPE_SYNC);
	if (!msg)
		goto out;

	if (wait_for_completion_timeout(&msg->comp_sync, msecs_to_jiffies((4 * 1000))) > 0)
		is_cancel_succ = true;

	hpcrpc_msg_buf_block_release(msg, true);
	return is_cancel_succ;
out:
	return is_cancel_succ;
}

static bool pid_is_cancel(pid_t pid)
{
	struct hpcrpc_pid_record *entry = NULL;
	bool found = false;
	struct hpcrpc_pid_info *info = NULL;

	if (g_hpcrpc_dev)
		info = g_hpcrpc_dev->pid_info;

	mutex_lock(&info->mutex);
	list_for_each_entry(entry, &info->head, list) {
		if (entry->pid == pid) {
			found = true;
			break;
		}
	}
	mutex_unlock(&info->mutex);

	return found;
}

static void hpcrpc_cancel_all_user_ctx(void)
{
	struct hpcrpc_device *hrpc = g_hpcrpc_dev;
	struct hpcrpc_user_ctx *huctx = NULL;
	struct hpcrpc_pid_info *pid_info;
	bool mcu_alive = true;

	if (!hrpc)
		return;

	pid_info = hrpc->pid_info;
	if (!pid_info)
		return;

	mutex_lock(&hrpc->uctx_list_lock);
	list_for_each_entry(huctx, &hrpc->uctxs, node) {
		if (!mcu_alive)
			break;

		if (is_fd_closed_normal(huctx))
			continue;

		if (pid_is_cancel(huctx->tid))
			continue;

		if (cancel_pid_info_push(pid_info, huctx->tid) == 1) {
			mcu_alive = send_cancel_pid(huctx, (uint32_t)huctx->tid);
			cancel_pid_info_pop(pid_info, huctx->tid);
		}
	}
	mutex_unlock(&hrpc->uctx_list_lock);
}

static inline void hpcrpc_mem_mng_init(struct hpcrpc_mem_mng *mng)
{
	INIT_LIST_HEAD(&mng->mem_list);
	INIT_LIST_HEAD(&mng->rsv_iova_list);
	mutex_init(&mng->map_lock);
}

static void hpcrpc_user_ctx_deinit(struct hpcrpc_user_ctx *huctx)
{
	struct hpcrpc_device *hrpc = huctx->hpcrpc;
	struct hpcrpc_msg *msg = NULL, *tmp_msg = NULL;
	struct hpcrpc_user_ctx *c = NULL;
	unsigned long flags;

	mutex_lock(&huctx->msg_list_lock);
	if (!list_empty(&huctx->recv_list)) {
		list_for_each_entry_safe(msg, tmp_msg, &huctx->recv_list, ctx_mng_node) {
			RPCMSG_LIST_LOCK(msg);
			list_del(&msg->ctx_mng_node);
			RPCMSG_LIST_UNLOCK(msg);
			hpcrpc_msg_buf_block_release(msg, true);
		}
	}

	if (!list_empty(&huctx->send_list)) {
		msg = tmp_msg = NULL;
		list_for_each_entry_safe(msg, tmp_msg, &huctx->send_list, ctx_mng_node) {
			RPCMSG_LIST_LOCK(msg);
			list_del(&msg->ctx_mng_node);
			RPCMSG_LIST_UNLOCK(msg);
			hpcrpc_msg_buf_block_release(msg, true);
		}
	}
	mutex_unlock(&huctx->msg_list_lock);

	mutex_lock(&hrpc->uctx_list_lock);
	list_del(&huctx->node);
	mutex_unlock(&hrpc->uctx_list_lock);

	spin_lock_irqsave(&uctx_idr_spinlock, flags);
	c = idr_remove(&hrpc->uctx_idr, (unsigned long)huctx->id);
	spin_unlock_irqrestore(&uctx_idr_spinlock, flags);
	hpcrpc_uctx_unmap_and_free_mem_nodes(huctx);
	hpcrpc_uctx_release_and_free_rsv_iova_nodes(huctx);
	mutex_destroy(&huctx->mem_mng.map_lock);
	mutex_destroy(&huctx->msg_list_lock);

	kfree(huctx);
}

static bool uctx_is_exist(struct hpcrpc_user_ctx *huctx)
{
	struct hpcrpc_device *hrpc = g_hpcrpc_dev;
	struct hpcrpc_user_ctx *pos = NULL;
	bool found = false;

	if (!hrpc)
		return found;

	mutex_lock(&hrpc->uctx_list_lock);
	list_for_each_entry(pos, &hrpc->uctxs, node) {
		if (pos->id == huctx->id) {
			found = true;
			break;
		}
	}
	mutex_unlock(&hrpc->uctx_list_lock);

	return found;
}

static struct hpc_rpmsg_mem_node *hpcrpc_find_mem_node(struct list_head *mem_list, struct hpc_rpmsg_mem_info *mem)
{
	struct hpc_rpmsg_mem_node *pos = NULL;

	list_for_each_entry(pos, mem_list, node) {
		if (pos->info.fd == mem->fd &&
			pos->info.size == mem->size &&
			pos->info.idr == mem->idr &&
			pos->info.mcu.flag == mem->mcu.flag &&
			pos->info.bell.flag == mem->bell.flag) {

			if (mem->mcu.flag && (pos->info.mcu.da != mem->mcu.da))
				continue;

			if (mem->bell.flag && (pos->info.bell.da != mem->bell.da))
				continue;

			return pos;
		}
	}

	return NULL;
}

static int hpcrpc_uctx_unmap_and_free_mem_nodes(struct hpcrpc_user_ctx *huctx)
{
	struct hpc_rpmsg_mem_node *mem = NULL, *tmp = NULL;
	int ret = 0;

	mutex_lock(&huctx->mem_mng.map_lock);
	list_for_each_entry_safe(mem, tmp, &huctx->mem_mng.mem_list, node) {
		ret = hpc_dma_buf_unmap(huctx->hpcrpc->hdev, mem);
		list_del(&mem->node);
		kfree(mem);
	}

	mutex_unlock(&huctx->mem_mng.map_lock);

	return ret;
}

static struct hpc_rpmsg_rsv_iova_node *hpcrpc_find_rsv_iova_node_by_info(
				struct list_head *rsv_iova_list, struct hpc_iova_reserve_info *rsv_info)
{
	struct hpc_rpmsg_rsv_iova_node *rsv_node = NULL;

	list_for_each_entry(rsv_node, rsv_iova_list, node) {
		if ((rsv_node->info.iova == rsv_info->iova) &&
			(rsv_node->info.size == rsv_info->size) &&
			(rsv_node->info.idr == rsv_info->idr))
			return rsv_node;
	}
	return NULL;
}

static int hpcrpc_uctx_release_and_free_rsv_iova_nodes(struct hpcrpc_user_ctx *huctx)
{
	struct hpc_rpmsg_rsv_iova_node *rsv_node = NULL, *tmp = NULL;
	int ret = 0;

	mutex_lock(&huctx->mem_mng.map_lock);
	list_for_each_entry_safe(rsv_node, tmp, &huctx->mem_mng.rsv_iova_list, node) {
		ret = hpc_iova_release(huctx->hpcrpc->hdev, &rsv_node->info);
		list_del(&rsv_node->node);
		kfree(rsv_node);
	}

	mutex_unlock(&huctx->mem_mng.map_lock);

	return ret;
}

static int hpcrpc_do_map(struct hpcrpc_user_ctx *huctx, void __user *argp)
{
	int ret;
	struct hpc_rpmsg_mem_node *mem;
	struct hpcrpc_mem_mng *mem_mng = &huctx->mem_mng;

	mutex_lock(&mem_mng->map_lock);

	mem = kzalloc(sizeof(*mem), GFP_KERNEL);
	if (!mem) {
		ret = -ENOMEM;
		goto put_lock;
	}

	ret = copy_from_user(&mem->info, argp, sizeof(mem->info));
	if (ret) {
		kfree(mem);
		ret = -EFAULT;
		goto put_lock;
	}

	ret = hpc_dma_buf_map(huctx->hpcrpc->hdev, mem);
	if (ret) {
		if (ret != -EINVAL)
			mem->info.heap_status = 1;

		ret = copy_to_user(argp, &mem->info, sizeof(mem->info));
		goto put_mem;
	}

	mem->info.heap_status = 0;
	ret = copy_to_user(argp, &mem->info, sizeof(mem->info));
	if (ret != 0)
		goto put_dma_buf;

	list_add_tail(&mem->node, &mem_mng->mem_list);
	mutex_unlock(&mem_mng->map_lock);

	return 0;
put_dma_buf:
	hpc_dma_buf_unmap(huctx->hpcrpc->hdev, mem);

put_mem:
	kfree(mem);

put_lock:
	mutex_unlock(&mem_mng->map_lock);

	return ret;
}

static int hrpdev_do_unmap(struct hpcrpc_user_ctx *huctx, void __user *argp)
{
	struct hpcrpc_mem_mng *mem_mng = &huctx->mem_mng;
	struct hpc_rpmsg_mem_info user_info;
	struct hpc_rpmsg_mem_node *mem;
	int ret;

	mutex_lock(&mem_mng->map_lock);

	ret = copy_from_user(&user_info, argp, sizeof(user_info));
	if (ret) {
		ret = -EFAULT;
		goto put_lock;
	}

	mem = hpcrpc_find_mem_node(&mem_mng->mem_list, &user_info);
	if (!mem) {
		ret = -ENOENT;
		goto put_lock;
	}

	ret = hpc_dma_buf_unmap(huctx->hpcrpc->hdev, mem);
	if (ret != 0)
		goto put_lock;

	list_del(&mem->node);
	kfree(mem);

put_lock:
	mutex_unlock(&mem_mng->map_lock);

	return ret;
}

static int hpcrpc_iova_reserve(struct hpcrpc_user_ctx *huctx, void __user *argp)
{
	struct hpcrpc_mem_mng *mem_mng = &huctx->mem_mng;
	struct hpc_rpmsg_rsv_iova_node *rsv_node;
	int ret;

	mutex_lock(&mem_mng->map_lock);

	rsv_node = kmalloc(sizeof(*rsv_node), GFP_KERNEL);
	if (!rsv_node) {
		ret = -ENOMEM;
		goto put_lock;
	}

	ret = copy_from_user(&rsv_node->info, argp, sizeof(rsv_node->info));
	if (ret) {
		ret = -EFAULT;
		goto put_mem;
	}

	ret = hpc_iova_reserve(huctx->hpcrpc->hdev, &rsv_node->info);
	if (ret != 0)
		goto put_mem;

	ret = copy_to_user(argp, &rsv_node->info, sizeof(rsv_node->info));
	if (ret != 0) {
		ret = -EFAULT;
		goto put_iova;
	}

	list_add_tail(&rsv_node->node, &mem_mng->rsv_iova_list);
	mutex_unlock(&mem_mng->map_lock);
	return 0;
put_iova:
	hpc_iova_release(huctx->hpcrpc->hdev, &rsv_node->info);
put_mem:
	kfree(rsv_node);
put_lock:
	mutex_unlock(&mem_mng->map_lock);
	return ret;
}

static int hpcrpc_iova_release(struct hpcrpc_user_ctx *huctx, void __user *argp)
{
	struct hpcrpc_mem_mng *mem_mng = &huctx->mem_mng;
	struct hpc_iova_reserve_info rsv_info;
	struct hpc_rpmsg_rsv_iova_node *rsv_node;
	int ret;

	mutex_lock(&mem_mng->map_lock);

	ret = copy_from_user(&rsv_info, argp, sizeof(rsv_info));
	if (ret != 0) {
		ret = -EFAULT;
		goto put_lock;
	}

	rsv_node = hpcrpc_find_rsv_iova_node_by_info(&mem_mng->rsv_iova_list, &rsv_info);
	if (!rsv_node) {
		ret = -ENOENT;
		goto put_lock;
	}

	ret = hpc_iova_release(huctx->hpcrpc->hdev, &rsv_info);
	if (ret != 0)
		goto put_lock;

	list_del(&rsv_node->node);
	kfree(rsv_node);

put_lock:
	mutex_unlock(&mem_mng->map_lock);

	return ret;
}

static int hpcrpc_device_open(struct inode *inode, struct file *filp)
{
	struct hpcrpc_device *hrpc = miscdev_to_hrpc(filp->private_data);
	struct hpcrpc_user_ctx *huctx = NULL;
	unsigned long flags;
	int ret;

	if (is_npu_excp_true()) {
		ret = -EREMOTEIO;
		goto out;
	}

	if (hrpc->hdev->is_powering_off) {
		ret = -EREMOTEIO;
		goto out;
	}

	if (pid_is_cancel(current->tgid)) {
		ret = -ECANCELED;
		goto out;
	}

	huctx = kzalloc(sizeof(*huctx), GFP_KERNEL);
	if (!huctx) {
		ret = -ENOMEM;
		goto out;
	}

	spin_lock_irqsave(&uctx_idr_spinlock, flags);
	ret = idr_alloc(&hrpc->uctx_idr, huctx, 0, 512, GFP_ATOMIC);
	spin_unlock_irqrestore(&uctx_idr_spinlock, flags);
	if (ret < 0)
		goto free_huctx;
	INIT_LIST_HEAD(&huctx->send_list);
	INIT_LIST_HEAD(&huctx->recv_list);

	hpcrpc_mem_mng_init(&huctx->mem_mng);

	mutex_init(&huctx->msg_list_lock);
	init_waitqueue_head(&huctx->readq);
	huctx->id = ret;
	huctx->pid = current->pid;
	huctx->tid = current->tgid;
	huctx->hpcrpc = hrpc;
	kref_init(&huctx->refcount);

	fd_closed_normal_init(huctx);

	atomic_set(&huctx->pending_ops, 0);
	init_waitqueue_head(&huctx->close_wait);
	huctx->closing = false;

	huctx->filp = filp;
	filp->private_data = huctx;

	mutex_lock(&hrpc->uctx_list_lock);
	list_add_tail(&huctx->node, &hrpc->uctxs);
	mutex_unlock(&hrpc->uctx_list_lock);

	return 0;
free_huctx:
	kfree(huctx);
	huctx = NULL;
out:
	return ret;
}

static int hpcrpc_device_release(struct inode *inode, struct file *filp)
{
	struct hpcrpc_user_ctx *huctx = filp->private_data;
	struct hpcrpc_pid_info *pid_info;
	bool need_force_release = false;

	if (!huctx || !huctx->hpcrpc)
		goto out;

	if (!uctx_is_exist(huctx))
		goto out;

	huctx->closing = true;
	if (wait_event_timeout(huctx->close_wait,
					atomic_read(&huctx->pending_ops) == 0,
					msecs_to_jiffies(10 * 1000)) == 0) {
		atomic_set(&huctx->pending_ops, 0);
	}

	if (is_npu_excp_true())
		goto normal_release;

	if (is_fd_closed_normal(huctx)) 
		goto normal_release;

	if (pid_is_cancel(current->tgid))
		goto normal_release;

	HPC_PWR_LOCK();
	if (hdev_booted(g_hpcrpc_dev->hdev) == false) {
		HPC_PWR_UNLOCK();
		goto normal_release;
	}
	pid_info = huctx->hpcrpc->pid_info;
	if (cancel_pid_info_push(pid_info, huctx->tid) == 1) {
		send_cancel_pid(huctx, (uint32_t)huctx->tid);
		cancel_pid_info_pop(pid_info, huctx->tid);
		need_force_release = true;
	}
	HPC_PWR_UNLOCK();

	if (need_force_release) {
		CTX_FORCE_RELEASE_LOCK();
		kref_init(&huctx->refcount);
		kref_put(&huctx->refcount, hpcrpc_ctx_release);
		CTX_FORCE_RELEASE_UNLOCK();
		goto ctx_release_end;
	}

normal_release:
	kref_put(&huctx->refcount, hpcrpc_ctx_release);
ctx_release_end:
	filp->private_data = NULL;

	return 0;
out:
	return -1;
}

static ssize_t hpcrpc_write(struct file *filp, const char __user *buf, size_t len, loff_t *pos)
{
	struct hpcrpc_ioctl_msg user_msg;
	struct hpcrpc_user_ctx *huctx;
	struct hpcrpc_msg *msg;
	unsigned int max_size;
	int ret;

	huctx = get_hpcuctx_from_filp(filp);
	if (!huctx) {
		ret = -EBADFD;
		goto out_return;
	}

	atomic_inc(&huctx->pending_ops);
	smp_mb__after_atomic();
	if (huctx->closing) {
		ret = -ESHUTDOWN;
		goto out;
	}

	if (!uctx_is_exist(huctx)) {
		ret = -EBADFD;
		goto out;
	}

	if (is_npu_excp_true()) {
		ret = -EREMOTEIO;
		goto out;
	}

	if (pid_is_cancel(current->tgid)) {
		ret = -ECANCELED;
		goto out;
	}

	user_msg.size = len;
	user_msg.buf = (uintptr_t)buf;

	max_size = huctx->hpcrpc->msg_info.block_size_tx;
	ret = hpcrpc_input_para_parse(&user_msg, NULL, max_size);
	if (ret)
		goto out;

	HPC_PWR_LOCK();
	if (hdev_booted(g_hpcrpc_dev->hdev) == false) {
		ret = -EREMOTEIO;
		goto out_unlock;
	}
	msg = hpcrpc_msg_send(huctx, &user_msg, OWNER_TYPE_USER, SEND_TYPE_ASYNC);
	HPC_PWR_UNLOCK();
	if (!msg) {
		ret = -ECOMM;
		goto out;
	}

	if (atomic_dec_and_test(&huctx->pending_ops))
		wake_up_all(&huctx->close_wait);
	return len;
out_unlock:
	HPC_PWR_UNLOCK();
out:

	if (atomic_dec_and_test(&huctx->pending_ops))
		wake_up_all(&huctx->close_wait);
out_return:
	return ret;
}

static ssize_t hpcrpc_read(struct file *filp, char __user *buf, size_t len, loff_t *pos)
{
	struct hpcrpc_ioctl_msg user_msg;
	struct hpcrpc_user_ctx *huctx;
	unsigned int max_size;
	struct hpcrpc_msg *msg;
	int ret;

	huctx = get_hpcuctx_from_filp(filp);
	if (!huctx) {
		ret = -EBADFD;
		goto out_return;
	}

	atomic_inc(&huctx->pending_ops);
	smp_mb__after_atomic();
	if (huctx->closing) {
		ret = -ESHUTDOWN;
		goto out;
	}

	if (!uctx_is_exist(huctx)) {
		ret = -EBADFD;
		goto out;
	}

	if (is_npu_excp_true()) {
		ret = -EREMOTEIO;
		goto out;
	}

	if (hdev_booted(g_hpcrpc_dev->hdev) == false) {
		ret = -EREMOTEIO;
		goto out;
	}

	if (pid_is_cancel(current->tgid)) {
		ret = -ECANCELED;
		goto out;
	}

	user_msg.buf = (uintptr_t)buf;
	user_msg.size = len;

	max_size = huctx->hpcrpc->msg_info.block_size_rx;
	if (user_msg.size > max_size)
		user_msg.size = max_size;

	mutex_lock(&huctx->msg_list_lock);
	while (list_empty(&huctx->recv_list)) {
		mutex_unlock(&huctx->msg_list_lock);

		ret = wait_event_interruptible_exclusive(huctx->readq, !list_empty(&huctx->recv_list) || is_npu_excp_true());
		if (ret != 0) {
			ret = -ERESTARTSYS;
			goto out;
		}

		if (is_npu_excp_true()) {
			ret = -EREMOTEIO;
			goto out;
		}

		mutex_lock(&huctx->msg_list_lock);
	}

	msg = list_first_entry(&huctx->recv_list, struct hpcrpc_msg, ctx_mng_node);
	RPCMSG_LIST_LOCK(msg);
	list_del(&msg->ctx_mng_node);
	RPCMSG_LIST_UNLOCK(msg);
	mutex_unlock(&huctx->msg_list_lock);

	ret = hpcrpc_msg_data_recv(huctx, msg, &user_msg);
	if (ret)
		goto out;

	if (atomic_dec_and_test(&huctx->pending_ops))
		wake_up_all(&huctx->close_wait);

	return user_msg.size;
out:

	if (atomic_dec_and_test(&huctx->pending_ops))
		wake_up_all(&huctx->close_wait);
out_return:
	return ret;
}

static long hpcrpc_device_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
	struct hpcrpc_user_ctx *ctx;
	char __user *argp = (char __user *)arg;
	int ret;

	ctx = get_hpcuctx_from_filp(filp);
	if (!ctx)
		goto out;

	if (pid_is_cancel(ctx->pid))
		goto out;

	switch (cmd) {
	case _IOWR('R', 1, struct hpcrpc_ioctl_msg):
		ret = hpcrpc_msg_iovoker_sync(ctx, argp);
		break;
	case _IOWR('R', 2, struct hpcrpc_ioctl_msg):
		ret = hpcrpc_msg_iovoker_async(ctx, argp);
		break;
	case _IOWR('R', 3, struct hpcrpc_ioctl_msg):
		ret = hpcrpc_msg_acquire_async(ctx, argp);
		break;
	case _IOW('H', 1, struct hpc_rpmsg_mem_info):
		ret = hpcrpc_do_map(ctx, argp);
		break;
	case _IOW('H', 2, struct hpc_rpmsg_mem_info):
		ret = hrpdev_do_unmap(ctx, argp);
		break;
	case _IOR('H', 5, struct hpc_iova_reserve_info):
		ret = hpcrpc_iova_reserve(ctx, argp);
		break;
	case _IOW('H', 6, struct hpc_iova_reserve_info):
		ret = hpcrpc_iova_release(ctx, argp);
		break;
	case _IO('H', 7):
		fd_closed_normal_set(ctx);
		ret = 0;
		break;
	default:
		ret = -ENOTTY;
		break;
	}
	return ret;
out:
	return -ENOTTY;
}

static const struct file_operations hpcrpc_fops = {
	.open = hpcrpc_device_open,
	.release = hpcrpc_device_release,
	.write = hpcrpc_write,
	.read = hpcrpc_read,
	.unlocked_ioctl = hpcrpc_device_ioctl,
	.compat_ioctl = hpcrpc_device_ioctl,
};

static void hpcrpc_user_msg_parse(struct hpcrpc_msg *msg, uint64_t seq)
{
	switch (msg->send_mode) {
	case SEND_TYPE_ASYNC:
		mutex_lock(&msg->uctx->msg_list_lock);
		RPCMSG_LIST_LOCK(msg);
		list_move_tail(&msg->ctx_mng_node, &msg->uctx->recv_list);
		RPCMSG_LIST_UNLOCK(msg);
		mutex_unlock(&msg->uctx->msg_list_lock);
		wake_up_interruptible(&msg->uctx->readq);
		break;
	case SEND_TYPE_SYNC:
		complete(&msg->comp_sync);
		break;
	default:
		break;
	}
}

static void hpcrpc_kernel_msg_parse(struct hpcrpc_msg *msg)
{
	switch (msg->send_mode) {
	case SEND_TYPE_ASYNC:
		break;
	case SEND_TYPE_SYNC:
		complete(&msg->comp_sync);
		break;
	default:
		break;
	}
}

static void hpcrpc_rx_work_func(struct work_struct *work)
{
	struct hpcrpc_block_recv_work *recv_work;
	struct hpcrpc_msgbuf *msgbuf;
	struct hpcrpc_msg *msg;
	unsigned int index;
	uint64_t seq;

	mutex_lock(&g_hpcrpc_dev->seq_num_lock);
	seq = g_hpcrpc_dev->recv_count - 1;
	mutex_unlock(&g_hpcrpc_dev->seq_num_lock);

	recv_work = container_of(work, struct hpcrpc_block_recv_work, rx_work);
	msgbuf = &recv_work->rpc->msg_info;
	index = recv_work->block_index;
	kfree(recv_work);

	if (!msgbuf)
		goto out;

	if (index >= msgbuf->block_num + msgbuf->reserved_block_num)
		goto out;

	if (!test_bit(index, msgbuf->bitmap))
		goto out;

	msg = &msgbuf->msg_pool[index];

	CTX_FORCE_RELEASE_LOCK();
	RPCMSG_OP_LOCK(msg);
	if (!msg->uctx)
		goto unlock_op_lock;

	if (msg->uctx->closing && (msg->owner_type == OWNER_TYPE_USER))
		goto unlock_op_lock;

	if (!kref_get_unless_zero(&msg->uctx->refcount))
		goto unlock_op_lock;

	if (msg->state != MSG_STATE_SENT)
		goto put_refcount;
	msg->state = MSG_STATE_RECEIVED;

	switch (msg->owner_type) {
	case OWNER_TYPE_USER:
		hpcrpc_user_msg_parse(msg, seq);
		break;
	case OWNER_TYPE_KERNEL:
		hpcrpc_kernel_msg_parse(msg);
		break;
	default:
		break;
	}

put_refcount:
	kref_put(&msg->uctx->refcount, hpcrpc_ctx_release);
unlock_op_lock:
	RPCMSG_OP_UNLOCK(msg);
	CTX_FORCE_RELEASE_UNLOCK();
out:
	return;
}

static void hpcrpc_rx_callback(struct mbox_client *cl, void *msg)
{
	struct hpcrpc_block_recv_work *recv_work;
	struct hpcrpc_device *rpc;

	++g_hpcrpc_dev->recv_count;

	rpc = container_of(cl, struct hpcrpc_device, mbox_cl);
	if (!rpc)
		return;

	recv_work = kmalloc(sizeof(*recv_work), GFP_ATOMIC);
	if (!recv_work)
		return;
	recv_work->block_index = *(unsigned int *)msg;
	recv_work->rpc = rpc;

	INIT_WORK(&recv_work->rx_work, hpcrpc_rx_work_func);
	queue_work(rpc->wq, &recv_work->rx_work);
}

static int hpcrpc_msgbuf_dts_parse(struct hpcrpc_msgbuf *msg_info, struct device *dev)
{
	int ret = 0;
	unsigned int info[3];

	ret = of_property_read_u32_array(dev->of_node, "msg-cfg", info, 3);
	if (ret)
		goto out;

	msg_info->block_num = info[0];
	msg_info->block_size_tx = info[1];
	msg_info->block_size_rx = info[2];
	return 0;
out:
	return ret;
}

static int hpcrpc_msg_pool_init(struct hpcrpc_msgbuf *msg_info, struct device *dev)
{
	int ret = 0;
	struct hpcrpc_msg *msg;
	unsigned int block_size;
	unsigned int blk_num;

	msg_info->reserved_block_num = 32;
	blk_num = msg_info->block_num + msg_info->reserved_block_num;

	msg = devm_kzalloc(dev, blk_num * sizeof(*msg), GFP_KERNEL);
	if (!msg) {
		ret = -ENOMEM;
		goto out;
	}

	msg_info->msg_pool = msg;
	msg_info->bitmap = devm_kzalloc(dev,
		BITS_TO_LONGS(blk_num) * sizeof(unsigned long), GFP_KERNEL);
	if (!msg_info->bitmap) {
		ret = -ENOMEM;
		goto free_msg_pool;
	}

	block_size = msg_info->block_size_tx + msg_info->block_size_rx;
	mutex_init(&msg_info->msg_lock);
	bitmap_zero(msg_info->bitmap, blk_num);
	for (int i = 0; i < blk_num; i++) {
		msg = msg_info->msg_pool + i;
		msg->index = i;
		msg->data = (uint64_t *)((uintptr_t)msg_info->buf_addr + i * block_size);
		msg->data_recv = (uint64_t *)((uintptr_t)msg->data + msg_info->block_size_tx);
		msg->msgbuf = msg_info;
		INIT_LIST_HEAD(&msg->ctx_mng_node);
		msg->state = MSG_STATE_IDLE;
		init_completion(&msg->comp_sync);
		mutex_init(&msg->op_mutex);
		spin_lock_init(&msg->list_lock);
	}

	init_waitqueue_head(&msg_info->block_alloc_wait);

	return 0;
free_msg_pool:
	devm_kfree(dev, msg_info->msg_pool);
	msg_info->msg_pool = NULL;
out:
	return ret;
}

static int hpcrpc_msg_buf_init(struct hpcrpc_device *hrpc)
{
	int ret;
	struct hpc_mem_info *rpc_mem;
	struct hpcrpc_msgbuf *msg_info = &hrpc->msg_info;
	unsigned int block_size;
	unsigned int blk_num;

	ret = hpcrpc_msgbuf_dts_parse(msg_info, hrpc->dev);
	if (ret)
		goto out;

	rpc_mem = &hrpc->hdev->hbm[HBM_RPC_TYPE];
	msg_info->buf_addr = rpc_mem->va;
	block_size = msg_info->block_size_tx + msg_info->block_size_rx;
	blk_num = msg_info->block_num + msg_info->reserved_block_num;
	if ((blk_num * block_size) > rpc_mem->size) {
		ret = -ENOMEM;
		goto out;
	}

	ret = hpcrpc_msg_pool_init(msg_info, hrpc->dev);
	if (ret) 
		goto out;

	return 0;
out:
	return ret;
}

static int hpcrpc_mbox_ch_init(struct hpcrpc_device *hrpc)
{
	struct mbox_client *cl = &hrpc->mbox_cl;
	struct mbox_chan *tx;
	struct mbox_chan *rx;
	int ret;

	hrpc->wq = alloc_ordered_workqueue("hpcwork1", WQ_HIGHPRI | WQ_MEM_RECLAIM);
	if (!hrpc->wq) {
		ret = -ENOMEM;
		goto out;
	}

	if (!of_get_property(hrpc->dev->of_node, "mbox-names", NULL)) {
		ret = -ENOENT;
		goto free_wq;
	}

	cl->dev = hrpc->dev;
	cl->tx_block = true;
	cl->tx_tout = 1200;
	cl->knows_txdone = false;
	cl->rx_callback = hpcrpc_rx_callback;

	tx = mbox_request_channel_byname(cl, "acpu2npu");
	if (IS_ERR(tx)) {
		ret = PTR_ERR(tx);
		goto free_wq;
	}

	rx = mbox_request_channel_byname(cl, "npu2acpu");
	if (IS_ERR(rx)) {
		ret = PTR_ERR(rx);
		goto free_tx;
	}

	hrpc->mbox_tx = tx;
	hrpc->mbox_rx = rx;

	return 0;
free_tx:
	mbox_free_channel(tx);
free_wq:
	destroy_workqueue(hrpc->wq);
out:
	return ret;
}

static void hpcrpc_mbox_ch_deinit(struct hpcrpc_device *hrpc)
{
	if (hrpc->mbox_tx)
		mbox_free_channel(hrpc->mbox_tx);
	if (hrpc->mbox_rx)
		mbox_free_channel(hrpc->mbox_rx);

	hrpc->mbox_tx = NULL;
	hrpc->mbox_rx = NULL;
}

static inline void hpcrpc_pid_info_init(struct hpcrpc_pid_info *info)
{
	atomic_set(&info->total_count, 0);
	INIT_LIST_HEAD(&info->head);
	mutex_init(&info->mutex);
}

static int hpcrpc_probe(struct platform_device *pdev)
{
	struct device *this_dev = &pdev->dev;
	struct hpcrpc_device *hrpc;
	struct miscdevice *misc;
	int ret;

	hrpc = devm_kzalloc(this_dev, sizeof(*hrpc), GFP_KERNEL);
	if (!hrpc) {
		ret = -ENOMEM;
		goto out;
	}

	hrpc->hdev = platform_get_drvdata(to_platform_device(this_dev->parent));
	hrpc->dev = this_dev;

	hrpc->hdev->cancel_all_user_ctx = hpcrpc_cancel_all_user_ctx;

	ret = hpcrpc_msg_buf_init(hrpc);
	if (ret)
		goto out;

	ret = hpcrpc_mbox_ch_init(hrpc);
	if (ret) {
		devm_kfree(this_dev, hrpc);
		goto out;
	}

	misc = &hrpc->miscdev;
	misc->minor = MISC_DYNAMIC_MINOR;
	misc->fops = &hpcrpc_fops;
	misc->name = "hpc-rpmsg";
	misc->parent = this_dev;

	ret = misc_register(misc);
	if (ret != 0)
		goto deinit_mbox;

	hrpc->pid_info = devm_kzalloc(this_dev, sizeof(struct hpcrpc_pid_info), GFP_KERNEL);
	if (!hrpc->pid_info) {
		ret = -ENOMEM;
		goto deinit_mbox;
	}

	hpcrpc_pid_info_init(hrpc->pid_info);
	INIT_LIST_HEAD(&hrpc->uctxs);
	idr_init(&hrpc->uctx_idr);

	ret = of_platform_populate(this_dev->of_node, NULL, NULL, this_dev);
	if (ret != 0)
		goto populate_error;

	mutex_init(&hrpc->uctx_list_lock);
	mutex_init(&hrpc->force_release_mutex);
	mutex_init(&hrpc->mbox_hw_lock);
	mutex_init(&hrpc->seq_num_lock);

	platform_set_drvdata(pdev, hrpc);
	g_hpcrpc_dev = hrpc;

	return 0;
populate_error:
	idr_destroy(&hrpc->uctx_idr);
	misc_deregister(&hrpc->miscdev);
deinit_mbox:
	hpcrpc_mbox_ch_deinit(hrpc);
out:
	return ret;
}

static int hpcrpc_remove_do(struct platform_device *pdev)
{
	struct hpcrpc_device *hrpc = platform_get_drvdata(pdev);
	struct hpcrpc_user_ctx *huctx = NULL, *h = NULL;

	if (!hrpc)
		goto out;

	hrpc->hdev->cancel_all_user_ctx = NULL;

	mutex_lock(&hrpc->uctx_list_lock);
	list_for_each_entry_safe(huctx, h, &hrpc->uctxs, node) {
		hpcrpc_user_ctx_deinit(huctx);
	}

	if (hrpc->pid_info) {
		struct hpcrpc_pid_record *pid_entry, *pid_tmp;

		mutex_lock(&hrpc->pid_info->mutex);
		list_for_each_entry_safe(pid_entry, pid_tmp, &hrpc->pid_info->head, list) {
			list_del(&pid_entry->list);
			kfree(pid_entry);
		}
		mutex_unlock(&hrpc->pid_info->mutex);
	}

	mutex_destroy(&hrpc->msg_info.msg_lock);
	destroy_workqueue(hrpc->wq);
	hpcrpc_mbox_ch_deinit(hrpc);
	mutex_unlock(&hrpc->uctx_list_lock);

	mutex_destroy(&hrpc->uctx_list_lock);
	mutex_destroy(&hrpc->force_release_mutex);
	mutex_destroy(&hrpc->mbox_hw_lock);
	mutex_destroy(&hrpc->seq_num_lock);

	idr_destroy(&hrpc->uctx_idr);
	misc_deregister(&hrpc->miscdev);

	return 0;
out:
	return -1;
}

#if KERNEL_VERSION_LT(6, 12, 0)
static int hpcrpc_remove(struct platform_device *pdev)
{
	return hpcrpc_remove_do(pdev);
}
#else
static void hpcrpc_remove(struct platform_device *pdev)
{
	(void)hpcrpc_remove_do(pdev);
}
#endif

static const struct of_device_id hpcrpc_id_table[] = {
	{ .compatible = "xring,hpc-rpc" },
	{ /* Sentinel */ },
};
MODULE_DEVICE_TABLE(of, hpcrpc_id_table);

static struct platform_driver hpcrpc_driver = {
	.probe = hpcrpc_probe,
	.remove = hpcrpc_remove,
	.driver = {
		.name = "hpc-rpc",
		.of_match_table = of_match_ptr(hpcrpc_id_table),
	},
};

module_platform_driver(hpcrpc_driver);

MODULE_SOFTDEP("pre: hpc-mbox");
MODULE_SOFTDEP("pre: hpc-boot");
MODULE_AUTHOR("High Performance Computing Group");
MODULE_DESCRIPTION("HPC RPC Driver");
MODULE_LICENSE("GPL v2");
