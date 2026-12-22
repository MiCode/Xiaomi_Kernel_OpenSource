/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
 */
#ifndef _XRING_VENC_WFD_H_
#define _XRING_VENC_WFD_H_

#include <linux/version.h>
#include <linux/dma-buf.h>
#include <linux/dma-heap.h>
#include <linux/kfifo.h>

#ifdef CONFIG_XRING_ENC_WFD_ENABLE
#include <display/xring_xplayer_uapi.h>
#include "../common/vcx_vcmd_priv.h"

/*---------------------------------------------------------------
 * Slice info
 ----------------------------------------------------------------
 */
#define SEND_SLICE_FRAME_READY 0
#define SEND_SLICE_SLICE_READY 1
#define MAX_SLICE_NUM    (4)
/*---------------------------------------------------------------
 * Slice trace
 ----------------------------------------------------------------
 */
#define xring_wfd_trace(fmt, ...) vcmd_klog(LOGLVL_DEBUG, "WFD_SLICE: " fmt, ##__VA_ARGS__)

struct buf_info {
	unsigned long iova;
	unsigned long offset;
	u32 *va;
	struct dma_buf *dma_buf;
#if KERNEL_VERSION(6, 6, 0) > LINUX_VERSION_CODE
	struct dma_buf_map map;
#else
	struct iosys_map map;
#endif
};

struct slice_info {
	u32 slice_rdy_num;
	u32 slice_send_num;
	u32 frame_rdy;
	u32 slice_mode;
	/* reference to EncGetSizeTblSize */
	u32 slice_size[MAX_SLICE_NUM];
	u32 slice_num;
	u64 timestamp;
	size_t slice_out_size;
	struct buf_info out_buf;
	struct buf_info sizeTbl_buf;
	u8 frame_error;
};

struct xring_venc_wfd_mgr {
	// a flag to indicate slice ready irq received
	u32 slice_to_send;
	//information that wfd need
	struct slice_info slice_info[SLOT_NUM_CMDBUF];
	//queue for sending sliceinfo
	struct kfifo send_slice_info_queue;
	struct mutex size_tbl_lock;
};

/* xplayer api
 ***************************************************************/
extern void xplayer_slice_enc_done(struct dma_buf *dma_buf, unsigned long offset,
			unsigned long length, int slice_index, u64 timestamp);

#else
struct xring_venc_wfd_mgr {};
#endif

struct xring_venc_wfd_ops {
	const char *name;
	struct xring_venc_wfd_mgr*(*wfd_init)(void);
	int (*process_slice_buffer)(struct xring_venc_wfd_mgr *wm, u32 *cmd_va, u16 cmdbuf_id);
	int (*process_slice_size)(struct xring_venc_wfd_mgr *wm, u16 cmdbuf_id, u32 stage, void *hwregs);
	void (*send_slice_msg)(struct xring_venc_wfd_mgr *wm);
	void (*release_slice_table)(struct xring_venc_wfd_mgr *wm, u16 cmdbuf_id);
	int (*wfd_deinit)(struct xring_venc_wfd_mgr *wm);
};

extern struct xring_venc_wfd_ops xring_venc_wfd_ops;

#endif /* _XRING_VENC_WFD_H_ */
