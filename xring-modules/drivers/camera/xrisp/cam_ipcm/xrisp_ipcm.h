/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef XRISP_IPCM_H
#define XRISP_IPCM_H
#include <linux/types.h>
#include <linux/mutex.h>
#include <linux/atomic.h>
#include <linux/mempool.h>
#include <linux/workqueue.h>
#include <linux/spinlock.h>
#include <linux/wait.h>
#include <dt-bindings/xring/platform-specific/xrisp_ipcc_top.h>

#include "xrisp_ipcm_api.h"

/* ================= Debug Macros ================= */
bool xrisp_ipcm_debug_is_enable(void);

#define PR_IPCM_TRACE(fmt, ...)                            \
	do {                                               \
		if (xrisp_ipcm_debug_is_enable())          \
			pr_debug(fmt "\n", ##__VA_ARGS__); \
	} while (0)

#define IPCM_USE_TIME_US_MAX (2000) //2ms

/* ================= Const Macros ================= */
#define IPCM_DRV_USER_ID (0)

#define IPCM_STATUS_READY     (1)
#define IPCM_STATUS_NOT_READY (0)

#define USER_SHM_STATUS_ACTIVE  (1)
#define USER_SHM_STATUS_RELEASE (0)

#define IPCM_PACKET_SIZE         (512)
#define IPCM_USER_SHM_SIZE_MIN   (100 * IPCM_PACKET_SIZE)      //512K
#define IPCM_USER_SHM_SIZE_MAX   (8 * 1024 * IPCM_PACKET_SIZE) //4M
#define IPCM_META_SIZE           (sizeof(struct ipcc_msg_meta))
#define IPCM_PACKET_PAYLOAD_SIZE (IPCM_PACKET_SIZE - IPCM_META_SIZE)

#define IPCM_MBOX_CH_MAX           (8)
#define IPCM_SUPPORT_USER_MAX      (32)
#define MEMPOOL_WORK_ENTITY_MAX    (256)
#define IPCM_CH_TRY_MAX            (5)
#define USER_SHM_RELEASE_RETRY_CNT (5)

enum IPCM_ASYNC_LOG_LEVEL {
	IPCM_ASYNC_LOG_LEVEL_ERROR = 0,
	IPCM_ASYNC_LOG_LEVEL_WARN,
	IPCM_ASYNC_LOG_LEVEL_INFO,

};

typedef int (*msg_cb)(void *data, unsigned int len);

/* Message ops */
struct msg_handle_s {
	bool is_registered;
	msg_cb cb;
};

/* SHM ring buffer for user */
struct ipcm_buf {
	uint8_t data[IPCM_PACKET_SIZE];
};

struct shm_area {
	uint32_t rptr ____cacheline_aligned;
	uint32_t wptr ____cacheline_aligned;
	struct ipcm_buf buff[];
};

struct ipcm_user_ctx_s {
	bool is_registered;
	pid_t pid;
	uint32_t count;

	struct dma_buf *dmabuf;
	uintptr_t kva;
	uint32_t len;
	int fd;
	struct shm_area *shm;

	atomic_t ref_cnt;
	wait_queue_head_t wq;
	spinlock_t lock;
};

/* ipcm worker item */
struct ipc_work_s {
	struct work_struct work;
	unsigned char data[IPCM_PACKET_SIZE];
	uint8_t ch_id;
	uint32_t len;
	msg_cb cb;
	union {
		uint8_t log_level;
		uint8_t flags;
	};
};

struct ipcm_mbox_s {
	void *send_shm_base;
	void *recv_shm_base;
	uint32_t send_da;
	uint32_t recv_da;
	uint32_t ch_id;
	atomic_t seq;
};

struct ipcm_frame_shm_s {
	uint32_t da;
	void *va;
	size_t len;
	bool is_mapped;
};

/* IPCM control */
struct ipcm_ctrl_s {
	wait_queue_head_t wait_queue;
	struct ipcm_mbox_s mbox[IPCM_MBOX_CH_MAX];
	unsigned long ch_bitmap[1]; //mbox channel bitmap
	atomic_t ch_free_cnt;       //ipc free channel count
	uint32_t ch_num;            //ipc channel number
	bool mbox_registered;

	struct kmem_cache *work_cache;
	mempool_t *work_mempool;
	struct workqueue_struct *order_wq;
	struct workqueue_struct *paral_wq;

	struct ipcm_frame_shm_s shm;
	atomic_t ipcm_ready;
	struct dma_heap *dma_heap;

	ktime_t time_offset;
};

/* ================= API ================= */
int xrisp_ipcm_debugfs_init(void);
void xrisp_ipcm_debugfs_exit(void);

int xrisp_ipcm_msg_send_core(void *buff, size_t len, uint8_t flags, uint8_t topic, uint8_t uid);

int xrisp_ipcm_init(void);
void xrisp_ipcm_exit(void);

// ipcm register rproc subdev ops
int xrisp_register_ipcm_ops(int (*ipcm_start)(void *priv),
			    void (*ipcm_stop)(void *priv, bool crashed));
int xrisp_unregister_ipcm_ops(void);

int xrisp_rpc_client_send_request(struct xrisp_rpc_send *rpc_arg, uint32_t uid);

#endif /* XRISP_IPCM_H */
