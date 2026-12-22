/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
 */
#ifndef _XRING_VDEC_WFD_H_
#define _XRING_VDEC_WFD_H_

#include <linux/version.h>
#include <linux/dma-buf.h>
#include <linux/kfifo.h>

#ifdef CONFIG_XRING_DEC_WFD_ENABLE
#include <display/xring_xplayer_uapi.h>
#include <dt-bindings/xring/platform-specific/vpu/vdec/hantrovcmd.h>

/*---------------------------------------------------------------
 * Slice info
 ----------------------------------------------------------------
 */
#define VCMD_SLICE_ENABLE_MASK              (0x80010000)
#define VCMD_REG_MSB_MASK                   (0xFFFF0000)
#define VCMD_REG_LSB_MASK                   (0x0000FFFF)
#define XRING_SLICE_IDENTIFIER              (0xFFFFFFFF)
#define SLICE_MAX_LINE_CNT                  (4)
#define SLICE_TXTBUF_CNT                    (4)
/* one slice text buffer use 4 bytes */
#define SLICE_TXTBUF_SIZE                   (4 * SLICE_TXTBUF_CNT)
#define SLICE_TXTBUF_TOTAL_SIZE             (SLICE_TXTBUF_SIZE * SLICE_MAX_LINE_CNT)
#define SLICE_INTERVAL                      (7)
/*---------------------------------------------------------------
 * Slice trace
 ----------------------------------------------------------------
 */
#define xring_wfd_trace(fmt, ...) vcmd_klog(LOGLVL_DEBUG, "WFD_SLICE: " fmt, ##__VA_ARGS__)

struct xring_wfd_map_info {
	u32 xring_slice_mode;
	unsigned long iova;
	unsigned long offset;
	u32 *va;
	int len;
	struct dma_buf *dma_buf;
#if KERNEL_VERSION(6, 6, 0) > LINUX_VERSION_CODE
	struct dma_buf_map map;
#else
	struct iosys_map map;
#endif
};

struct xring_wfd_self_test {
	u32 *slice_addr;
	phys_addr_t slice_phys_addr;
	u32 slice_cnt[SLOT_NUM_CMDBUF];
};

struct xring_vdec_wfd_mgr {
	u32 xring_wfd_get_slice_info_flags;
	u32 xring_wfd_send_outbuf_flag;
	dma_addr_t xplayer_iova[4];
	struct kfifo send_slice_buffer_queue;
	struct xplayer_cmdlist_addr xplayer_info;
	struct xring_wfd_map_info slice_outbuf[SLOT_NUM_CMDBUF];

	struct xring_wfd_self_test self_test;

	void *wfd_owner;
};

/* xplayer api
 ***************************************************************/
extern void xplayer_set_display_dma_buf(struct dma_buf *buf,
		struct xplayer_cmdlist_config *config,
		struct xplayer_iommu_format_info *iommu_info);
extern void xplayer_get_cmdlist(struct xplayer_cmdlist_addr *info);
#else
struct xring_vdec_wfd_mgr {};
#endif /* CONFIG_XRING_DEC_WFD_ENABLE */

struct xring_vdec_wfd_ops {
	const char *name;
	struct xring_vdec_wfd_mgr*(*wfd_init)(void);
	void (*send_slice_outbuf)(struct xring_vdec_wfd_mgr *wm);
	int (*map_slice_textbuf)(struct xring_vdec_wfd_mgr *wm, struct device *dev);
	void (*text_prt)(struct xring_vdec_wfd_mgr *wm, u16 cmdbuf_id);
	void (*release_slice_text_buf)(struct xring_vdec_wfd_mgr *wm, struct device *dev);
	int (*set_slice_param)(struct xring_vdec_wfd_mgr *wm, struct device *dev, u32 *cmd_va, u16 cmdbuf_id, void *owner);
	int (*process_slice_outbuf)(struct xring_vdec_wfd_mgr *wm, u16 cmdbuf_id);
	int (*wfd_deinit)(struct xring_vdec_wfd_mgr *wm);
};

extern struct xring_vdec_wfd_ops xring_vdec_wfd_ops;

#endif /* _XRING_VDEC_WFD_H_ */
