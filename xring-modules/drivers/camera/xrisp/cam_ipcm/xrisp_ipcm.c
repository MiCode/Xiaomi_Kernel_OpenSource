// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#define pr_fmt(fmt) "[XRISP_DRV][%14s] %s(%d): " fmt, "ipcm", __func__, __LINE__

#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/of.h>
#include <linux/slab.h>
#include <linux/atomic.h>
#include <linux/mempool.h>
#include <linux/workqueue.h>
#include <linux/iommu.h>
#include <linux/dma-heap.h>
#include <linux/dma-buf.h>
#include <linux/dma-mapping.h>
#include <linux/kthread.h>
#include <linux/iova.h>
#include <linux/delay.h>
#include <linux/poll.h>
#include <linux/remoteproc.h>
#include <asm/cache.h>
#include <asm/barrier.h>
#include <soc/xring/xr_timestamp.h>
#include <soc/xring/ipc/xr_rproc.h>
#include <soc/xring/xring_smmu_wrapper.h>
#include <dt-bindings/xring/platform-specific/xrisp.h>

#include "xrisp_top.h"
#include "xrisp_ipcm.h"
#include "xrisp_rproc.h"
#include "xrisp_log.h"

static struct ipcm_user_ctx_s user_shm_ctx[IPCM_SUPPORT_USER_MAX];
static struct msg_handle_s msg_handle[IPCC_TOPIC_MAX];
static struct ipcm_ctrl_s *ipcm_ctrl;
static DEFINE_MUTEX(ipcm_mtx);

static struct ipcm_ctrl_s *get_ipcm_ctrl(void)
{
	return ipcm_ctrl;
}

static int xrisp_copy_hdl_from_user(struct xrisp_control_arg *cmd, void *hdl, size_t size)
{
	if (!cmd || !hdl) {
		XRISP_PR_ERROR("invalid args");
		return -EINVAL;
	}

	if (cmd->size != size) {
		XRISP_PR_ERROR("op %d size mismatch (exp %zu, got %u)\n", cmd->op_code, size,
			       cmd->size);
		return -EINVAL;
	}
	if (copy_from_user(hdl, u64_to_user_ptr((u64)cmd->handle), size) != 0) {
		XRISP_PR_ERROR("op %d copy_from_user failed\n", cmd->op_code);
		return -EFAULT;
	}

	return 0;
}

ktime_t xrisp_ipcm_get_ts_us(void)
{
	return xr_timestamp_gettime() / 1000;
}

static inline bool atomic_dec_not_zero(atomic_t *v)
{
	return atomic_add_unless((v), -1, 0);
}

static uint64_t xrisp_ipcm_get_msgid(void *msg)
{
	return (*(uint64_t *)msg);
}

static inline bool xrisp_ipcm_topic_need_top_handle(uint8_t topic, const void *payload)
{
	bool ret = true;

	switch (topic) {
	case IPCC_TOPIC_ISP_CDM:
	case IPCC_TOPIC_RPC_ISP2HAL:
		ret = true;
		break;

	case IPCC_TOPIC_RPC_HAL2ISP: {
		const struct xrisp_rpc_head *rpc_head = payload;

		ret =  rpc_head->request_id == 0 && rpc_head->dir == XRISP_RPC_DIR_RESPONSE;
		break;
	}

	default:
		ret = false;
		break;
	}
	return ret;
}

static inline bool xrisp_ipcm_user_shm_get(uint8_t uid)
{
	return atomic_inc_not_zero(&user_shm_ctx[uid].ref_cnt);
}

static inline void xrisp_ipcm_user_shm_put(uint8_t uid)
{
	atomic_dec(&user_shm_ctx[uid].ref_cnt);
}

static int xrisp_ipcm_user_shm_alloc(struct ipcm_ctrl_s *ctrl, uint32_t len, uint8_t uid)
{
	struct dma_buf *dmabuf = NULL;
	struct iosys_map kmap = { 0 };
	int fd = -1;
	int ret = 0;

	if (!ctrl || !ctrl->dma_heap) {
		XRISP_PR_ERROR("dma heap is null");
		return -EINVAL;
	}

	if (user_shm_ctx[uid].dmabuf) {
		XRISP_PR_ERROR("uid %u already has shm", uid);
		return -EBUSY;
	}

	dmabuf = dma_heap_buffer_alloc(ctrl->dma_heap, len, O_RDWR, 0);
	if (IS_ERR(dmabuf)) {
		ret = PTR_ERR(dmabuf);
		XRISP_PR_ERROR("failed to alloc dma buf, err=%d", ret);
		return -ENOMEM;
	}

	get_dma_buf(dmabuf);

	ret = dma_buf_vmap(dmabuf, &kmap);
	if (ret) {
		XRISP_PR_ERROR("kernel vmap failed, err=%d", ret);
		goto err_free_buf;
	}

	fd = dma_buf_fd(dmabuf, O_RDWR);
	if (fd < 0) {
		XRISP_PR_ERROR("get fd failed, err=%d", fd);
		ret = fd;
		goto err_unmap;
	}

	memset(kmap.vaddr, 0, len);

	user_shm_ctx[uid].dmabuf = dmabuf;
	user_shm_ctx[uid].kva = (uintptr_t)kmap.vaddr;
	user_shm_ctx[uid].len = len;
	user_shm_ctx[uid].fd = fd;

	XRISP_PR_DEBUG("user shm alloc done, fd=%d kva=0x%lx len=%d", fd, user_shm_ctx[uid].kva,
		       len);

	return fd;

err_unmap:
	dma_buf_vunmap(dmabuf, &kmap);

err_free_buf:
	dma_buf_put(dmabuf);
	dma_heap_buffer_free(dmabuf);
	user_shm_ctx[uid].dmabuf = NULL;
	user_shm_ctx[uid].kva = 0;
	user_shm_ctx[uid].len = 0;
	user_shm_ctx[uid].fd = -1;

	return ret;
}

static void xrisp_ipcm_user_shm_free(uint8_t uid)
{
	struct ipcm_user_ctx_s *ctx;
	struct iosys_map kmap;

	if (uid >= IPCM_SUPPORT_USER_MAX)
		return;

	ctx = &user_shm_ctx[uid];

	if (!ctx->dmabuf)
		return;

	kmap.vaddr = (void *)(uintptr_t)ctx->kva;
	kmap.is_iomem = 0;
	dma_buf_vunmap(ctx->dmabuf, &kmap);

	dma_heap_buffer_free(ctx->dmabuf);

	user_shm_ctx[uid].dmabuf = NULL;
	user_shm_ctx[uid].kva = 0;
	user_shm_ctx[uid].len = 0;
	user_shm_ctx[uid].fd = -1;

	XRISP_PR_DEBUG("uid:%d user shm free done", uid);
}

static int xrisp_ipcm_user_shm_register(uint32_t len, uint8_t uid)
{
	struct ipcm_ctrl_s *ctrl = get_ipcm_ctrl();
	int fd;

	if (!ctrl) {
		XRISP_PR_ERROR("ipcm ctrl is null");
		return -EINVAL;
	}

	if (uid >= IPCM_SUPPORT_USER_MAX) {
		XRISP_PR_ERROR("invalid uid: %u", uid);
		return -EINVAL;
	}

	if (len < 50 * IPCM_PACKET_SIZE) {
		XRISP_PR_ERROR("shm size %u too small", len);
		return -EINVAL;
	}

	mutex_lock(&ipcm_mtx);
	if (user_shm_ctx[uid].is_registered) {
		XRISP_PR_ERROR("uid %d shm has been registered\n", uid);
		mutex_unlock(&ipcm_mtx);
		return -EBUSY;
	}

	fd = xrisp_ipcm_user_shm_alloc(ctrl, len, uid);
	if (fd < 0) {
		XRISP_PR_ERROR("user shm alloc failed, err=%d\n", fd);
		mutex_unlock(&ipcm_mtx);
		return fd;
	}

	user_shm_ctx[uid].pid = current->pid;
	user_shm_ctx[uid].count = (len - 2 * L1_CACHE_BYTES) / IPCM_PACKET_SIZE;
	user_shm_ctx[uid].shm = (struct shm_area *)(user_shm_ctx[uid].kva);
	user_shm_ctx[uid].is_registered = true;

	atomic_set(&user_shm_ctx[uid].ref_cnt, USER_SHM_STATUS_ACTIVE);

	mutex_unlock(&ipcm_mtx);

	XRISP_PR_DEBUG("uid:%d (%s pid: %d) shm registered, kva 0x%lx len %u count %d\n", uid,
		      current->comm, current->pid, user_shm_ctx[uid].kva, len,
		      user_shm_ctx[uid].count);
	return fd;
}

int xrisp_ipcm_user_shm_unregister(uint8_t uid)
{
	struct ipcm_ctrl_s *ctrl = get_ipcm_ctrl();
	int i;

	if (!ctrl)
		return -ENODEV;

	if (uid >= IPCM_SUPPORT_USER_MAX) {
		XRISP_PR_ERROR("invalid uid: %u", uid);
		return -EINVAL;
	}

	mutex_lock(&ipcm_mtx);
	if (!user_shm_ctx[uid].is_registered) {
		//XRISP_PR_INFO("uid %d shm not registered", uid);
		mutex_unlock(&ipcm_mtx);
		return -EINVAL;
	}

	for (i = 0; i < USER_SHM_RELEASE_RETRY_CNT; i++) {
		if (atomic_cmpxchg(&user_shm_ctx[uid].ref_cnt, USER_SHM_STATUS_ACTIVE,
				   USER_SHM_STATUS_RELEASE) == USER_SHM_STATUS_ACTIVE) {
			XRISP_PR_DEBUG("uid:%d shm set status release\n", uid);
			break;
		}

		usleep_range(1000, 1001);
	}

	if (atomic_read(&user_shm_ctx[uid].ref_cnt) != USER_SHM_STATUS_RELEASE) {
		XRISP_PR_ERROR("uid:%d shm busy, try again\n", uid);
		mutex_unlock(&ipcm_mtx);
		return -EAGAIN;
	}

	user_shm_ctx[uid].is_registered = false;

	xrisp_ipcm_user_shm_free(uid);

	user_shm_ctx[uid].pid = 0;
	user_shm_ctx[uid].count = 0;
	user_shm_ctx[uid].shm = NULL;

	mutex_unlock(&ipcm_mtx);

	XRISP_PR_DEBUG("uid:%d (%s pid: %d) shm unregistered\n", uid, current->comm, current->pid);
	return 0;
}

static inline int xrisp_ipcm_user_shm_up_availcnt(uint8_t uid)
{
	// PR_IPCM_INFO("polling: uid=%d rptr%d wptr%d\n", uid, user_shm_ctx[uid].shm->rptr,
	//	user_shm_ctx[uid].shm->wptr);

	return (user_shm_ctx[uid].shm->wptr + user_shm_ctx[uid].count -
		user_shm_ctx[uid].shm->rptr) %
	       user_shm_ctx[uid].count;
}

//poll func
__poll_t xrisp_ipcm_poll_msg(struct file *file, struct poll_table_struct *wait, uint8_t uid)
{
	int avail_cnt;

	if (unlikely(uid >= IPCM_SUPPORT_USER_MAX)) {
		XRISP_PR_ERROR("invalid uid: %u\n", uid);
		return POLLERR;
	}

	if (unlikely(user_shm_ctx[uid].is_registered == false)) {
		XRISP_PR_ERROR("shm is not registered: uid=%d\n", uid);
		return POLLERR;
	}

	if (!xrisp_ipcm_user_shm_get(uid))
		return 0;

	poll_wait(file, &user_shm_ctx[uid].wq, wait);

	avail_cnt = xrisp_ipcm_user_shm_up_availcnt(uid);
	xrisp_ipcm_user_shm_put(uid);

	if (avail_cnt > 0)
		return POLLPRI;

	return 0;
}

static void *xrisp_ipcm_get_send_shm_base(int id)
{
	struct ipcm_ctrl_s *ipcm_ctrl = get_ipcm_ctrl();

	if (unlikely(!ipcm_ctrl || id > ipcm_ctrl->ch_num))
		return NULL;

	return ipcm_ctrl->mbox[id].send_shm_base;
}

static void *xrisp_ipcm_get_recv_shm_base(int id)
{
	struct ipcm_ctrl_s *ipcm_ctrl = get_ipcm_ctrl();

	if (unlikely(!ipcm_ctrl || id > ipcm_ctrl->ch_num))
		return NULL;

	return ipcm_ctrl->mbox[id].recv_shm_base;
}

static int xrisp_ipcm_acquire_channel(void)
{
	struct ipcm_ctrl_s *ipcm_ctrl = get_ipcm_ctrl();
	static uint8_t try_cnt;
	int id;

	if (unlikely(!ipcm_ctrl))
		return -EBUSY;

	for (;;) {
		if (!atomic_dec_not_zero(&ipcm_ctrl->ch_free_cnt)) {
			wait_event(ipcm_ctrl->wait_queue, atomic_read(&ipcm_ctrl->ch_free_cnt) > 0);
			continue;
		}

		for (id = 0; id < ipcm_ctrl->ch_num; id++) {
			if (!test_and_set_bit_lock(id, ipcm_ctrl->ch_bitmap)) { //bit1 is busy
				return id;
			}
		}

		if (try_cnt++ >= IPCM_CH_TRY_MAX) {
			try_cnt = 0;
			XRISP_PR_ERROR("ipcm status error, no free channel");
			return -EINVAL;
		}
	}

	return -EINVAL;
}

static void xrisp_ipcm_release_channel(int id)
{
	struct ipcm_ctrl_s *ipcm_ctrl = get_ipcm_ctrl();

	if (unlikely(!ipcm_ctrl || id >= ipcm_ctrl->ch_num))
		return;

	clear_bit_unlock(id, ipcm_ctrl->ch_bitmap); //zero is free
	atomic_inc(&ipcm_ctrl->ch_free_cnt);
	wake_up(&ipcm_ctrl->wait_queue);
}

int xrisp_ipcm_msg_send_core(void *buff, size_t len, uint8_t flags, uint8_t topic, uint8_t uid)
{
	struct ipcm_ctrl_s *ipcm_ctrl = get_ipcm_ctrl();
	struct ipcc_msg_meta meta;
	struct ipcc_msg_head head;
	ktime_t send_ts = xrisp_ipcm_get_ts_us();
	void *send_shm;
	int id, ret = 0;

	if (unlikely(!ipcm_ctrl || !buff || !len)) {
		XRISP_PR_ERROR("invalid args: ctrl=%p, buff=%p, len=%zu\n", ipcm_ctrl, buff, len);
		return -EINVAL;
	}

	if (unlikely(len > IPCM_PACKET_PAYLOAD_SIZE)) {
		XRISP_PR_ERROR("len %zu > max %lu\n", len, IPCM_PACKET_PAYLOAD_SIZE);
		return -EINVAL;
	}

	if (atomic_read(&ipcm_ctrl->ipcm_ready) != IPCM_STATUS_READY) {
		XRISP_PR_ERROR("ipcm not ready\n");
		return -ENODEV;
	}

	id = xrisp_ipcm_acquire_channel();
	if (id < 0)
		return id;

	send_shm = xrisp_ipcm_get_send_shm_base(id);
	if (unlikely(!send_shm)) {
		xrisp_ipcm_release_channel(id);
		XRISP_PR_ERROR("failed to get ch%d send_shm ", id);
		return -EINVAL;
	}

	memset(&meta, 0, sizeof(meta));
	memset(&head, 0, sizeof(head));

	head.ch_id = id;
	head.flags = flags;
	head.payload_len = len + IPCM_META_SIZE;
	head.magic = O3_IPCC_MSG_MAGIC;

	meta.user_id = uid;
	meta.topic = topic;
	meta.seq_id = atomic_inc_return(&ipcm_ctrl->mbox[id].seq);
	meta.send_ts = send_ts;

	memcpy((uint8_t *)send_shm, &meta, IPCM_META_SIZE);
	memcpy((uint8_t *)send_shm + IPCM_META_SIZE, buff, len);

	ret = xr_rproc_send_sync(ipcm_ctrl->mbox[id].ch_id, (unsigned int *)(uintptr_t)&head, sizeof(head));
	xrisp_ipcm_release_channel(id);

	if (ret) {
		XRISP_PR_ERROR("send failed, ch[%d]-seq[%d]: uid=%d topic=%d msgid=%llu, ret=%d\n",
			       id, meta.seq_id, uid, topic,
			       (topic == IPCC_TOPIC_ISP_CDM ? xrisp_ipcm_get_msgid(buff) : 0), ret);
	} else {
		PR_IPCM_TRACE("send success, ch[%d]-seq[%d]: uid=%d topic=%d msgid=%llu\n", id,
			      meta.seq_id, uid, topic,
			      (topic == IPCC_TOPIC_ISP_CDM ? xrisp_ipcm_get_msgid(buff) : 0));
	}

	return ret;
}

int xrisp_ipcm_msg_send_from_drv(void *buff, size_t len, uint8_t flags, uint8_t topic)
{
	if (!buff || !len) {
		XRISP_PR_ERROR("input arg is invalid");
		return -EINVAL;
	}

	return xrisp_ipcm_msg_send_core(buff, len, flags, topic, IPCM_DRV_USER_ID);
}
EXPORT_SYMBOL(xrisp_ipcm_msg_send_from_drv);

static void *xrisp_ipcm_alloc_ipc_work(void)
{
	struct ipcm_ctrl_s *ipcm_ctrl = get_ipcm_ctrl();

	if (unlikely(!ipcm_ctrl))
		return NULL;

	return mempool_alloc(ipcm_ctrl->work_mempool, GFP_ATOMIC);
}

static void xrisp_ipcm_free_ipc_work(void *ptr)
{
	struct ipcm_ctrl_s *ipcm_ctrl = get_ipcm_ctrl();

	if (unlikely(!ipcm_ctrl))
		return;

	mempool_free(ptr, ipcm_ctrl->work_mempool);
}

static void xrisp_ipcm_handle_boot_stage_worker(struct work_struct *work)
{
	struct ipc_work_s *ipc_w = container_of(work, struct ipc_work_s, work);

	if (unlikely(!ipc_w)) {
		XRISP_PR_ERROR("ipc_w invalid, exit");
		return;
	}

	if (ipc_w->flags & IPCC_MSG_FLAG_ISP_BOOT)
		xrisp_rproc_boot_stage_complete(XRISP_BOOT_STAGE_ISP_BOOT_DONE);
	else if (ipc_w->flags & IPCC_MSG_FLAG_ISP_IPCM_READY)
		xrisp_rproc_boot_stage_complete(XRISP_BOOT_STAGE_ISP_IPCM_READY);
	else
		XRISP_PR_ERROR("unknown flags 0x%x, complete boot stage failed", ipc_w->flags);

	xrisp_ipcm_free_ipc_work(ipc_w);
}

static void xrisp_ipcm_queue_boot_stage_complete(uint8_t flags)
{
	struct ipc_work_s *ipc_w = xrisp_ipcm_alloc_ipc_work();

	if (unlikely(!ipc_w)) {
		XRISP_PR_ERROR("no free work, exit\n");
		return;
	}

	ipc_w->flags = flags;
	INIT_WORK(&ipc_w->work, xrisp_ipcm_handle_boot_stage_worker);
	schedule_work(&ipc_w->work);
}

static void xrisp_ipcm_async_log_worker(struct work_struct *work)
{
	struct ipc_work_s *log_w = container_of(work, struct ipc_work_s, work);

	if (unlikely(!log_w)) {
		XRISP_PR_ERROR("log_w invalid, exit\n");
		return;
	}

	if (log_w->log_level == IPCM_ASYNC_LOG_LEVEL_INFO)
		PR_IPCM_TRACE("%s\n", log_w->data);
	else if (log_w->log_level == IPCM_ASYNC_LOG_LEVEL_WARN)
		XRISP_PR_WARN("%s\n", log_w->data);
	else if (log_w->log_level == IPCM_ASYNC_LOG_LEVEL_ERROR)
		XRISP_PR_ERROR("%s\n", log_w->data);
	else
		XRISP_PR_ERROR("log_level invalid, log_level = %d\n", log_w->log_level);

	xrisp_ipcm_free_ipc_work(log_w);
}

static void xrisp_ipcm_log_async_print(uint8_t loglevel, const char *fmt, ...)
{
	struct ipc_work_s *log_w;
	struct timespec64 ts;
	va_list args;
	int n;

	log_w = (struct ipc_work_s *)xrisp_ipcm_alloc_ipc_work();
	if (unlikely(!log_w)) {
		XRISP_PR_ERROR("no free work, async print drop\n");
		return;
	}

	ktime_get_real_ts64(&ts);
	n = scnprintf(log_w->data, IPCM_PACKET_SIZE, "[%02lld.%06ld] ", (s64)(ts.tv_sec % 60),
		      ts.tv_nsec / 1000);

	va_start(args, fmt);
	log_w->len = vscnprintf(log_w->data + n, IPCM_PACKET_SIZE - n, fmt, args);
	va_end(args);

	log_w->log_level = loglevel;
	log_w->data[sizeof(log_w->data) - 1] = '\0';

	INIT_WORK(&log_w->work, xrisp_ipcm_async_log_worker);
	schedule_work(&log_w->work);
}

static struct msg_handle_s *xrisp_ipcm_get_msg_hdl(uint8_t topic)
{
	if (unlikely(topic >= IPCC_TOPIC_MAX || !msg_handle[topic].is_registered))
		return NULL;

	return &msg_handle[topic];
}

static void xrisp_ipcm_msg_worker(struct work_struct *work)
{
	struct ipc_work_s *ipc_w = container_of(work, struct ipc_work_s, work);
	struct ipcc_msg_meta meta;
	ktime_t sched_ts = xrisp_ipcm_get_ts_us();
	uint64_t sched_use, trans_use, cb_use;
	int ret;

	if (work == NULL) {
		XRISP_PR_ERROR("ipc msg invalid\n");
		return;
	}

	memcpy(&meta, ipc_w->data, sizeof(meta));

	//debug trace
	// PR_IPCM_TRACE("ch[%d]-seq[%d]: uid=%d len=%lu flag=%d topic=%u send_ts=%llu trans_ts=%llu\n",
	//	ipc_w->ch_id, meta.seq_id, meta.user_id, ipc_w->len - sizeof(meta),
	//	ipc_w->flags, meta.topic, meta.send_ts, meta.recv_ts - meta.send_ts);

	if (likely(ipc_w->cb)) {
		ret = ipc_w->cb(ipc_w->data + sizeof(meta), ipc_w->len - sizeof(meta));
		if (unlikely(ret)) {
			XRISP_PR_ERROR("msg cb run failed, uid=%d topic=%d seq=%d ret=%d\n",
				       meta.user_id, meta.topic, meta.seq_id, ret);
		}
	} else {
		XRISP_PR_ERROR("msg cb null, uid=%d, topic=%d\n", meta.user_id, meta.topic);
	}

	if (0) {
		trans_use = meta.recv_ts - meta.send_ts;
		sched_use = sched_ts - meta.recv_ts;
		cb_use = xrisp_ipcm_get_ts_us() - sched_ts;

		if (unlikely((trans_use + sched_use) > IPCM_USE_TIME_US_MAX)) {
			XRISP_PR_WARN(
				"ipc use long time, ch%d uid%d, topic=%d, seq=%d, trans=%lluus sched=%lluus",
				ipc_w->ch_id, meta.user_id, meta.topic, meta.seq_id, trans_use,
				sched_use);
		}

		if (unlikely(cb_use > IPCM_USE_TIME_US_MAX)) {
			XRISP_PR_WARN(
				"ipc cb use long time, ch%d uid%d, topic=%d, seq=%d, cb=%lluus",
				ipc_w->ch_id, meta.user_id, meta.topic, meta.seq_id, cb_use);
		}

		if (ipc_w->flags & IPCC_MSG_FLAG_CRITICAL) {
			XRISP_PR_INFO(
				"ipc print msg, ch%d uid%d, topic=%d, seq=%d, trans=%lluus, sched=%lluus, cb=%lluus",
				ipc_w->ch_id, meta.user_id, meta.topic, meta.seq_id, trans_use,
				sched_use, cb_use);
		}
	}

	xrisp_ipcm_free_ipc_work(ipc_w); //notice: UAF
}

static void xrisp_ipcm_recv_handle_bottom(void *data, int len, uint8_t ch, uint8_t flags)
{
	struct ipcm_ctrl_s *ipcm_ctrl = get_ipcm_ctrl();
	struct ipcc_msg_meta meta;
	struct msg_handle_s *msg_hdl;
	struct workqueue_struct *wq;
	struct ipc_work_s *ipc_w;

	memcpy(&meta, data, sizeof(struct ipcc_msg_meta));
	msg_hdl = xrisp_ipcm_get_msg_hdl(meta.topic);
	if (unlikely(!msg_hdl)) {
		xrisp_ipcm_log_async_print(IPCM_ASYNC_LOG_LEVEL_ERROR, "topic 0x%02x msg_hdl null",
					   meta.topic);
		return;
	}

	wq = (flags & IPCC_MSG_FLAG_ORDERED) ? ipcm_ctrl->order_wq : ipcm_ctrl->paral_wq;
	if (unlikely(!wq)) {
		XRISP_PR_ERROR("workqueue not found, topic 0x%02x\n", meta.topic);
		return;
	}

	ipc_w = (struct ipc_work_s *)xrisp_ipcm_alloc_ipc_work();
	if (unlikely(!ipc_w)) {
		xrisp_ipcm_log_async_print(IPCM_ASYNC_LOG_LEVEL_ERROR,
					   "no free ipc work, topic 0x%02x", meta.topic);
		return;
	}

	memcpy(ipc_w->data, data, len);
	ipc_w->ch_id = ch;
	ipc_w->len = len;
	ipc_w->cb = msg_hdl->cb;
	ipc_w->flags = flags;

	INIT_WORK(&ipc_w->work, xrisp_ipcm_msg_worker);
	if (unlikely(!queue_work(wq, &ipc_w->work))) {
		xrisp_ipcm_free_ipc_work(ipc_w);

		xrisp_ipcm_log_async_print(IPCM_ASYNC_LOG_LEVEL_ERROR,
					   "queue work failed, topic=0x%02x", meta.topic);
	}
}

static int xrisp_ipcm_msg_copy_to_usershm(void *data, int len, uint8_t uid)
{
	struct ipcc_msg_meta meta;
	uint32_t next_wptr;

	memcpy(&meta, data, sizeof(struct ipcc_msg_meta));
	if (unlikely(uid >= IPCM_SUPPORT_USER_MAX || !user_shm_ctx[uid].is_registered)) {
		xrisp_ipcm_log_async_print(IPCM_ASYNC_LOG_LEVEL_ERROR,
					   "user shm not registered, uid%d, topic=%d", uid,
					   meta.topic);
		return -EINVAL;
	}

	if (unlikely(!xrisp_ipcm_user_shm_get(uid))) {
		xrisp_ipcm_log_async_print(IPCM_ASYNC_LOG_LEVEL_INFO, "uid%d shm release", uid);
		return -EFAULT;
	}

	spin_lock(&user_shm_ctx[uid].lock);
	next_wptr = (user_shm_ctx[uid].shm->wptr + 1) % user_shm_ctx[uid].count;

	if (unlikely(next_wptr == user_shm_ctx[uid].shm->rptr)) {
		spin_unlock(&user_shm_ctx[uid].lock);
		xrisp_ipcm_user_shm_put(uid);
		xrisp_ipcm_log_async_print(IPCM_ASYNC_LOG_LEVEL_ERROR, "user %d shm full, topic=%d",
					   uid, meta.topic);
		return -ENOMEM;
	}

	memcpy(user_shm_ctx[uid].shm->buff + user_shm_ctx[uid].shm->wptr, data,
	       min((len), IPCM_PACKET_SIZE));

	smp_wmb(); // ensure copy complete before updating wptr

	user_shm_ctx[uid].shm->wptr = next_wptr;

	spin_unlock(&user_shm_ctx[uid].lock);
	xrisp_ipcm_user_shm_put(uid);

	if (xrisp_ipcm_debug_is_enable()) {
		xrisp_ipcm_log_async_print(IPCM_ASYNC_LOG_LEVEL_INFO,
					   "uid[%d] shm copy done, msgid=%llu wptr=%d rptr=%d", uid,
					   *(uint64_t *)(data + IPCC_MSG_META_SIZE),
					   user_shm_ctx[uid].shm->wptr,
					   user_shm_ctx[uid].shm->rptr);
	}

	//wake user poll
	wake_up_interruptible_all(&user_shm_ctx[uid].wq);

	return 0;
}

static void xrisp_ipcm_recv_handle_top(void *data, int len, uint8_t ch, uint8_t flags)
{
	struct ipcc_msg_meta meta = {0};
	uint64_t trans_use = meta.recv_ts - meta.send_ts;

	memcpy(&meta, data, sizeof(struct ipcc_msg_meta));
	xrisp_ipcm_msg_copy_to_usershm(data, len, meta.user_id);

	if (0) {
		if (unlikely(trans_use > IPCM_USE_TIME_US_MAX)) {
			xrisp_ipcm_log_async_print(
				IPCM_ASYNC_LOG_LEVEL_WARN,
				"ipc use long time, uid%d topic=%d seq=%d trans=%lluus",
				meta.user_id, meta.topic, meta.seq_id, trans_use);
		}

		if (flags & IPCC_MSG_FLAG_CRITICAL) {
			xrisp_ipcm_log_async_print(
				IPCM_ASYNC_LOG_LEVEL_INFO,
				"ipc print msg, uid%d topic=%d seq=%d trans=%lluus", meta.user_id,
				meta.topic, meta.seq_id, trans_use);
		}
	}
}

//recv irq isr
static void xrisp_ipcm_msg_recv(void *rx_buff, void *arg)
{
	struct ipcm_ctrl_s *ipcm_ctrl = arg;
	struct ipcc_msg_head *head = rx_buff;
	struct ipcc_msg_meta *meta;
	void *recv_shm;

	if (unlikely(!ipcm_ctrl || !rx_buff)) {
		XRISP_PR_ERROR("recv failed, err status");
		return;
	}

	if (unlikely(head->magic != O3_IPCC_MSG_MAGIC)) {
		xrisp_ipcm_log_async_print(IPCM_ASYNC_LOG_LEVEL_WARN, "unknown msg magic, drop");
		return;
	}

	if (unlikely(head->flags & (IPCC_MSG_FLAG_ISP_BOOT | IPCC_MSG_FLAG_ISP_IPCM_READY))) {
		xrisp_ipcm_queue_boot_stage_complete(head->flags);
		return;
	}

	if (atomic_read(&ipcm_ctrl->ipcm_ready) == IPCM_STATUS_NOT_READY) {
		xrisp_ipcm_log_async_print(IPCM_ASYNC_LOG_LEVEL_WARN, "ipcm not ready, drop");
		return;
	}

	if (unlikely(head->payload_len > IPCM_PACKET_SIZE)) {
		xrisp_ipcm_log_async_print(IPCM_ASYNC_LOG_LEVEL_ERROR,
					   "payload too large: len=%u > max=%u", head->payload_len,
					   IPCM_PACKET_SIZE);
		return;
	}

	recv_shm = xrisp_ipcm_get_recv_shm_base(head->ch_id);
	if (unlikely(!recv_shm)) {
		xrisp_ipcm_log_async_print(IPCM_ASYNC_LOG_LEVEL_ERROR,
					   "failed to get ch[%d] recv shm base, exit", head->ch_id);
		return;
	}

	meta = (struct ipcc_msg_meta *)(recv_shm);
	meta->send_ts -= ipcm_ctrl->time_offset;
	meta->recv_ts = xrisp_ipcm_get_ts_us() - ipcm_ctrl->time_offset;

	if (xrisp_ipcm_topic_need_top_handle(meta->topic, recv_shm + sizeof(meta))) {
		xrisp_ipcm_recv_handle_top(recv_shm, head->payload_len, head->ch_id,
					   head->flags); //irq top
	} else {
		xrisp_ipcm_recv_handle_bottom(recv_shm, head->payload_len, head->ch_id,
					      head->flags); //irq bottom
	}
}

int xrisp_ipcm_ioctl(void *arg, uint32_t uid)
{
	struct xrisp_control_arg *cmd = NULL;
	int ret = 0;

	if (!arg) {
		XRISP_PR_ERROR("input arg is invalid");
		return -EINVAL;
	}

	cmd = (struct xrisp_control_arg *)arg;

	switch (cmd->op_code) {
	case CAM_IPCM_IOC_CMD_MSG_SEND: {
		struct xrisp_msg_send msg;
		uint8_t buff[IPCM_PACKET_SIZE] = { 0 };

		ret = xrisp_copy_hdl_from_user(cmd, &msg, sizeof(msg));
		if (ret)
			break;

		if (msg.size >= IPCM_PACKET_SIZE) {
			XRISP_PR_ERROR("msg buf too large: %d", msg.size);
			ret = -EINVAL;
			break;
		}

		if (copy_from_user(buff, msg.buffer, msg.size)) {
			XRISP_PR_ERROR("copy msg buf failed");
			ret = -EFAULT;
			break;
		}

		ret = xrisp_ipcm_msg_send_core(buff, msg.size, msg.flags, msg.topic, uid);
	} break;

	case CAM_IPCM_IOC_CMD_USER_SHM_REGISTER: {
		struct xrisp_msg_buffer_register buf;

		ret = xrisp_copy_hdl_from_user(cmd, &buf, sizeof(buf));
		if (ret)
			return ret;

		if (buf.len < IPCM_USER_SHM_SIZE_MIN || buf.len > IPCM_USER_SHM_SIZE_MAX) {
			XRISP_PR_ERROR("Invalid shm size: %u bytes (valid range: %u ~ %u)", buf.len,
				       IPCM_USER_SHM_SIZE_MIN, IPCM_USER_SHM_SIZE_MAX);
			return -EINVAL;
		}

		buf.fd = xrisp_ipcm_user_shm_register(buf.len, uid);
		if (buf.fd < 0) {
			XRISP_PR_ERROR("register user shm failed");
			return -EINVAL;
		}

		ret = copy_to_user(u64_to_user_ptr((u64)cmd->handle), &buf, sizeof(buf));
		if (ret) {
			dma_buf_put(user_shm_ctx[uid].dmabuf);
			xrisp_ipcm_user_shm_unregister(uid);
			XRISP_PR_ERROR("copy user shm fd failed");
			return ret;
		}
	} break;

	case CAM_IPCM_IOC_CMD_USER_SHM_UNREGISTER: {
		ret = xrisp_ipcm_user_shm_unregister(uid);
		if (ret) {
			XRISP_PR_ERROR("unregister uid%d user shm failed", uid);
			return ret;
		}
	} break;

	case CAM_IPCM_IOC_CMD_RPC_SEND: {
		struct xrisp_rpc_send send = { 0 };

		ret = xrisp_copy_hdl_from_user(cmd, &send, sizeof(send));
		if (ret)
			return ret;

		ret = xrisp_rpc_client_send_request(&send, uid);
		if (ret) {
			XRISP_PR_ERROR("rpc request send failed %d", ret);
			return ret;
		}

		if (send.need_reply == true && send.sync_type == 0) {
			ret = copy_to_user(u64_to_user_ptr((u64)cmd->handle), &send, sizeof(send));
			if (ret) {
				XRISP_PR_ERROR("copy_to_user failed %d", ret);
				return ret;
			}
		}
	} break;

	default: {
		XRISP_PR_ERROR("invalid opcode: %d", cmd->op_code);
		ret = -EINVAL;
	} break;
	}

	return ret;
}

static int xrisp_ipcm_mbox_dt_parse(struct device_node *np, struct ipcm_ctrl_s *ipcm_ctrl)
{
	int count, i;
	int ret;

	if (!ipcm_ctrl)
		return -EINVAL;

	count = of_property_count_elems_of_size(np, "mbox_ch", sizeof(u32));
	if (count < 0) {
		XRISP_PR_ERROR("mbox_ch property not found\n");
		return count;
	}

	if (count > IPCM_MBOX_CH_MAX) {
		XRISP_PR_ERROR("mbox_ch count %d > max %d\n", count, IPCM_MBOX_CH_MAX);
		return -EINVAL;
	}

	for (i = 0; i < count; i++) {
		ret = of_property_read_u32_index(np, "mbox_ch", i, &ipcm_ctrl->mbox[i].ch_id);
		if (ret) {
			XRISP_PR_ERROR("mbox_ch idx:%d read failed: %d\n", i, ret);
			return ret;
		}
	}

	ipcm_ctrl->ch_num = count;
	XRISP_PR_DEBUG("mbox ch parse success, count = %d\n", count);

	return 0;
}

static int xrisp_ipcm_workpool_init(struct ipcm_ctrl_s *ipcm_ctrl)
{
	struct kmem_cache *cache;
	mempool_t *work_mempool;

	if (!ipcm_ctrl) {
		XRISP_PR_ERROR("ipcm invalid\n");
		return -EINVAL;
	}

	cache = kmem_cache_create("isp_ipc_workpool", sizeof(struct ipc_work_s), 0,
				  SLAB_HWCACHE_ALIGN, NULL);
	if (!cache) {
		XRISP_PR_ERROR("create kmem_cache failed");
		return -ENOMEM;
	}

	work_mempool = mempool_create_slab_pool(MEMPOOL_WORK_ENTITY_MAX, cache);
	if (!work_mempool) {
		kmem_cache_destroy(cache);
		XRISP_PR_ERROR("create memory pool failed");
		return -ENOMEM;
	}

	ipcm_ctrl->work_cache = cache;
	ipcm_ctrl->work_mempool = work_mempool;

	XRISP_PR_DEBUG("create work pool success");
	return 0;
}

static void xrisp_ipcm_workpool_exit(struct ipcm_ctrl_s *ipcm_ctrl)
{
	if (!ipcm_ctrl)
		return;

	mempool_destroy(ipcm_ctrl->work_mempool);
	ipcm_ctrl->work_mempool = NULL;

	kmem_cache_destroy(ipcm_ctrl->work_cache);
	ipcm_ctrl->work_cache = NULL;
}

static int xrisp_ipcm_alloc_workqueue(struct ipcm_ctrl_s *ipcm_ctrl)
{
	int ret = 0;

	if (!ipcm_ctrl) {
		XRISP_PR_ERROR("ipcm invalid\n");
		return -EINVAL;
	}

	ret = xrisp_ipcm_workpool_init(ipcm_ctrl);
	if (ret)
		return ret;

	ipcm_ctrl->order_wq =
		alloc_ordered_workqueue("isp_order_wq", WQ_HIGHPRI | WQ_MEM_RECLAIM | WQ_FREEZABLE);
	if (!ipcm_ctrl->order_wq) {
		XRISP_PR_ERROR("isp order_wq alloc failed\n");
		ret = -ENOMEM;
		goto exit_mempool;
	}

	ipcm_ctrl->paral_wq = alloc_workqueue(
		"isp_paral_wq", WQ_HIGHPRI | WQ_MEM_RECLAIM | WQ_FREEZABLE | WQ_UNBOUND, 0);
	if (!ipcm_ctrl->paral_wq) {
		XRISP_PR_ERROR("isp paral_wq alloc failed\n");
		ret = -ENOMEM;
		goto destroy_order_wq;
	}

	XRISP_PR_DEBUG("workqueue alloc success\n");
	return 0;

destroy_order_wq:
	destroy_workqueue(ipcm_ctrl->order_wq);
	ipcm_ctrl->order_wq = NULL;
exit_mempool:
	xrisp_ipcm_workpool_exit(ipcm_ctrl);
	return ret;
}

static void xrisp_ipcm_destroy_workqueue(struct ipcm_ctrl_s *ipcm_ctrl)
{
	if (!ipcm_ctrl)
		return;

	if (ipcm_ctrl->paral_wq) {
		destroy_workqueue(ipcm_ctrl->paral_wq);
		ipcm_ctrl->paral_wq = NULL;
	}

	if (ipcm_ctrl->order_wq) {
		destroy_workqueue(ipcm_ctrl->order_wq);
		ipcm_ctrl->order_wq = NULL;
	}

	xrisp_ipcm_workpool_exit(ipcm_ctrl);
}

static int xrisp_ipcm_mbox_register(struct ipcm_ctrl_s *ipcm_ctrl, fast_ack_callback_t cb)
{
	int i;
	int ret;

	if (!ipcm_ctrl) {
		XRISP_PR_ERROR("ipcm invalid\n");
		return -EINVAL;
	}

	if (!ipcm_ctrl->ch_num) {
		XRISP_PR_ERROR("ipc ch invalid\n");
		return -EINVAL;
	}

	for (i = 0; i < ipcm_ctrl->ch_num; i++) {
		ret = xr_rproc_fast_ack_recv_register(ipcm_ctrl->mbox[i].ch_id, cb, ipcm_ctrl);
		if (ret) {
			XRISP_PR_ERROR("ipc ch[%d] mbox register failed\n",
				       ipcm_ctrl->mbox[i].ch_id);
			goto unregister_mbox;
		}
	}
	ipcm_ctrl->mbox_registered = true;
	XRISP_PR_DEBUG("mbox register success\n");
	return 0;

unregister_mbox:
	for (i -= 1; i >= 0; i--)
		xr_rproc_fast_ack_recv_unregister(ipcm_ctrl->mbox[i].ch_id);
	return ret;
}

static void xrisp_ipcm_mbox_unregister(struct ipcm_ctrl_s *ipcm_ctrl)
{
	int i;

	if (!ipcm_ctrl) {
		XRISP_PR_ERROR("ipcm invalid\n");
		return;
	}

	if (!ipcm_ctrl->mbox_registered) {
		XRISP_PR_DEBUG("ipcm mbox not register\n");
		return;
	}

	for (i = 0; i < ipcm_ctrl->ch_num; i++)
		xr_rproc_fast_ack_recv_unregister(ipcm_ctrl->mbox[i].ch_id);

	ipcm_ctrl->mbox_registered = false;
	XRISP_PR_DEBUG("mbox unregister success\n");
}

static int xrisp_ipcm_subdev_start(void *priv)
{
	struct ipcm_ctrl_s *ipcm_ctrl = get_ipcm_ctrl();
	struct rproc_mem_entry *mem = priv;
	int i;

	if (!ipcm_ctrl || !mem) {
		XRISP_PR_ERROR("ipcm_ctrl or mem invalid\n");
		return -EINVAL;
	}

	if (!mem->va || !mem->da || !mem->len) {
		XRISP_PR_ERROR("ipcm shm not ready");
		return -ENOMEM;
	}

	/* VA remains valid after first mapping */
	ipcm_ctrl->shm.va = mem->va;
	ipcm_ctrl->shm.len = mem->len;
	ipcm_ctrl->shm.da = mem->da;
	ipcm_ctrl->shm.is_mapped = true;

	for (i = 0; i < ipcm_ctrl->ch_num; i++) {
		ipcm_ctrl->mbox[i].send_shm_base = ipcm_ctrl->shm.va + i * (IPCM_PACKET_SIZE);
		ipcm_ctrl->mbox[i].send_da = mem->da + i * (IPCM_PACKET_SIZE);

		ipcm_ctrl->mbox[i].recv_shm_base =
			ipcm_ctrl->shm.va + ipcm_ctrl->shm.len / 2 + i * (IPCM_PACKET_SIZE);
		ipcm_ctrl->mbox[i].recv_da =
			mem->da + ipcm_ctrl->shm.len / 2 + i * (IPCM_PACKET_SIZE);

		atomic_set(&ipcm_ctrl->mbox[i].seq, 0);

		XRISP_PR_DEBUG("ch[%d] send_shm=%p sda=%x, recv_shm=%p rda=%x\n", i,
			       ipcm_ctrl->mbox[i].send_shm_base, ipcm_ctrl->mbox[i].send_da,
			       ipcm_ctrl->mbox[i].recv_shm_base, ipcm_ctrl->mbox[i].recv_da);
	}

	init_waitqueue_head(&ipcm_ctrl->wait_queue);
	atomic_set(&ipcm_ctrl->ch_free_cnt, ipcm_ctrl->ch_num);
	bitmap_zero(ipcm_ctrl->ch_bitmap, ipcm_ctrl->ch_num);

	ipcm_ctrl->time_offset = xrisp_get_time_offset() / 1000;
	atomic_set(&ipcm_ctrl->ipcm_ready, IPCM_STATUS_READY);

	XRISP_PR_DEBUG("ipcm ready\n");
	return 0;
}

static void xrisp_ipcm_subdev_stop(void *priv, bool crashed)
{
	atomic_set(&ipcm_ctrl->ipcm_ready, IPCM_STATUS_NOT_READY);
	flush_workqueue(ipcm_ctrl->order_wq);
	flush_workqueue(ipcm_ctrl->paral_wq);

	ipcm_ctrl->shm.da = 0;

	XRISP_PR_DEBUG("ipcm stop\n");
}

int xrisp_ipcm_init(void)
{
	struct ipcm_ctrl_s *priv;
	struct device_node *np = NULL;
	int ret = 0;

	np = of_find_node_by_path("/soc/xrisp_ipcm");
	if (!np) {
		XRISP_PR_ERROR("xrisp_ipcm node not found\n");
		return -EINVAL;
	}

	priv = kzalloc(sizeof(struct ipcm_ctrl_s), GFP_KERNEL);
	if (!priv) {
		XRISP_PR_ERROR("ipcm_ctrl alloc failed\n");
		ret = -ENOMEM;
		goto put_node;
	}

	ret = xrisp_ipcm_mbox_dt_parse(np, priv);
	if (ret) {
		XRISP_PR_ERROR("mbox_ch parse failed\n");
		goto free_mem;
	}

	ret = xrisp_register_ipcm_ops(xrisp_ipcm_subdev_start, xrisp_ipcm_subdev_stop);
	if (ret) {
		XRISP_PR_ERROR("register ipcm subdev ops failed\n");
		goto free_mem;
	}

	ret = xrisp_ipcm_alloc_workqueue(priv);
	if (ret) {
		XRISP_PR_ERROR("workqueue alloc failed\n");
		goto unregister_ops;
	}

	ret = xrisp_ipcm_mbox_register(priv, xrisp_ipcm_msg_recv);
	if (ret) {
		XRISP_PR_ERROR("mbox register failed\n");
		goto destroy_wq;
	}

	priv->dma_heap = dma_heap_find("system-uncached");
	if (!priv->dma_heap) {
		XRISP_PR_ERROR("system uncached heap not found\n");
		goto unregister_mbox;
	}

	for (int i = 0; i < IPCM_SUPPORT_USER_MAX; i++) {
		init_waitqueue_head(&user_shm_ctx[i].wq);
		spin_lock_init(&user_shm_ctx[i].lock);
	}

	atomic_set(&priv->ipcm_ready, IPCM_STATUS_NOT_READY);

	ipcm_ctrl = priv;
	of_node_put(np);

	xrisp_ipcm_debugfs_init();

	XRISP_PR_INFO("ipcm init success\n");

	return 0;

unregister_mbox:
	xrisp_ipcm_mbox_unregister(priv);
destroy_wq:
	xrisp_ipcm_destroy_workqueue(priv);
unregister_ops:
	xrisp_unregister_ipcm_ops();
free_mem:
	kfree(priv);
	ipcm_ctrl = NULL;
put_node:
	of_node_put(np);

	return ret;
}

void xrisp_ipcm_exit(void)
{
	if (!ipcm_ctrl) {
		XRISP_PR_WARN("ipcm_ctrl not init, exit\n");
		return;
	}

	xrisp_ipcm_debugfs_exit();

	atomic_set(&ipcm_ctrl->ipcm_ready, IPCM_STATUS_NOT_READY);
	for (int i = 0; i < IPCM_SUPPORT_USER_MAX; i++)
		xrisp_ipcm_user_shm_unregister(i);

	if (ipcm_ctrl->dma_heap)
		dma_heap_put(ipcm_ctrl->dma_heap);

	xrisp_ipcm_mbox_unregister(ipcm_ctrl);
	xrisp_ipcm_destroy_workqueue(ipcm_ctrl);
	xrisp_unregister_ipcm_ops();

	kfree(ipcm_ctrl);
	ipcm_ctrl = NULL;

	XRISP_PR_INFO("ipcm exit success\n");
}

int xrisp_ipcm_topic_ops_register(uint8_t topic, msg_cb cb)
{
	if (topic >= IPCC_TOPIC_MAX) {
		XRISP_PR_ERROR("invalid topic %d", topic);
		return -EINVAL;
	}

	if (!cb) {
		XRISP_PR_ERROR("invalid cb");
		return -EINVAL;
	}

	mutex_lock(&ipcm_mtx);
	if (msg_handle[topic].is_registered) {
		mutex_unlock(&ipcm_mtx);
		XRISP_PR_ERROR("topic 0x%02x already registered", topic);
		return -EBUSY;
	}

	msg_handle[topic].cb = cb;
	msg_handle[topic].is_registered = true;
	mutex_unlock(&ipcm_mtx);

	XRISP_PR_DEBUG("topic 0x%02x ops register success", topic);
	return 0;
}
EXPORT_SYMBOL(xrisp_ipcm_topic_ops_register);

void xrisp_ipcm_topic_ops_unregister(uint8_t topic)
{
	if (topic >= IPCC_TOPIC_MAX) {
		XRISP_PR_ERROR("invalid topic %d", topic);
		return;
	}

	mutex_lock(&ipcm_mtx);
	msg_handle[topic].is_registered = false;
	msg_handle[topic].cb = NULL;
	mutex_unlock(&ipcm_mtx);
	XRISP_PR_INFO("topic 0x%02x ops unregister success", topic);
}
EXPORT_SYMBOL(xrisp_ipcm_topic_ops_unregister);
