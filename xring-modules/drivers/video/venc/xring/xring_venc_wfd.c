// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
 */

#include "xring_venc_wfd.h"
#include "plat/include/xring_venc_platform_wrapper.h"
#include "xring/xring_venc_log.h"
#include "xring/xring_venc_trace.h"
#include "xring_memmap.h"

/* slice support st test
 ***************************************************************/
/* 0:disable 1:enable */
int venc_slice_test;
/****************************************************************/

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
MODULE_IMPORT_NS(DMA_BUF);
#else
MODULE_IMPORT_NS("DMA_BUF");
#endif

static struct xring_venc_wfd_mgr *xring_wfd_init(void)
{
	struct xring_venc_wfd_mgr *wm = NULL;

	wm = kzalloc(sizeof(struct xring_venc_wfd_mgr), GFP_KERNEL);
	if (!wm) {
		xring_venc_wfd_klog(XRING_LOGLVL_ERROR, "wm kzalloc failed!\n");
		return NULL;
	}

	if (kfifo_alloc(&wm->send_slice_info_queue, SLOT_NUM_CMDBUF * sizeof(u16), GFP_DMA | GFP_KERNEL)) {
		/* kfifo alloc error, need free release the kfifo that has been applied */
		xring_venc_wfd_klog(XRING_LOGLVL_ERROR, "wm init kfifo failed!\n");
			kfifo_free(&wm->send_slice_info_queue);
		goto err;
	}

	mutex_init(&wm->size_tbl_lock);

	return wm;

err:
	kfree(wm);
	return NULL;
}

static void xplayer_slice_enc_done_test(struct dma_buf *dma_buf, unsigned long offset,
			unsigned long length, int slice_index, u64 timestamp)
{
	xring_venc_wfd_klog(XRING_LOGLVL_INFO,
		"send slice: dma_buf = 0x%p, offset = %lu, slice idx = %u, slice len = %lu, timestmap = %llu\n",
		dma_buf, offset, slice_index, length, timestamp);
}


static int xring_wfd_process_slice_buffer(struct xring_venc_wfd_mgr *wm, u32 *cmd_va, u16 cmdbuf_id)
{
	int ret;
	int i;
	unsigned long iova_lsb = 0;
	unsigned long iova_msb = 0;

	if (!wm) {
		xring_venc_wfd_klog(XRING_LOGLVL_ERROR, "Invalid parameters");
		return -EINVAL;
	}

	/*Get dma_buf of output offer by iova in cmd_buf*/
	if (*(cmd_va + AFBC_CONFIG_CMD) == 0x08081c08) { // enable afbc
		iova_lsb = *(cmd_va + OUTPUT_BUFFER_BASE_LSB + AFBC_OFFSET);
		iova_msb = *(cmd_va + OUTPUT_BUFFER_BASE_MSB + AFBC_OFFSET);
	} else {
		iova_lsb = *(cmd_va + OUTPUT_BUFFER_BASE_LSB);
		iova_msb = *(cmd_va + OUTPUT_BUFFER_BASE_MSB);
	}
	wm->slice_info[cmdbuf_id].out_buf.iova = iova_lsb + (iova_msb << 32);
	ret = get_dma_buf_by_iova(wm->slice_info[cmdbuf_id].out_buf.iova, &wm->slice_info[cmdbuf_id].out_buf.offset,
		&wm->slice_info[cmdbuf_id].out_buf.dma_buf, false);
	if (ret) {
		xring_venc_wfd_klog(XRING_LOGLVL_ERROR, "fail to get sg_table of output buffer!!\n");
		goto err_wfd;
	}
	wm->slice_info[cmdbuf_id].slice_out_size = wm->slice_info[cmdbuf_id].out_buf.dma_buf->size;
	xring_venc_wfd_klog(XRING_LOGLVL_DEBUG, "out buf of cmdbuf[%d]: iova = 0x%lx, offset = 0x%lx, dma_buf = 0x%p, output size = %zu\n",
		cmdbuf_id, wm->slice_info[cmdbuf_id].out_buf.iova, wm->slice_info[cmdbuf_id].out_buf.offset,
		wm->slice_info[cmdbuf_id].out_buf.dma_buf, wm->slice_info[cmdbuf_id].slice_out_size);

	/*Map virtual address of sizeTbl offer by iova in cmd_buf*/
	if (*(cmd_va + AFBC_CONFIG_CMD) == 0x08081c08) { // enable afbc
		iova_lsb = *(cmd_va + SIZETBL_BUFFER_BASE_LSB + AFBC_OFFSET);
		iova_msb = *(cmd_va + SIZETBL_BUFFER_BASE_MSB + AFBC_OFFSET);
	} else {
		iova_lsb = *(cmd_va + SIZETBL_BUFFER_BASE_LSB);
		iova_msb = *(cmd_va + SIZETBL_BUFFER_BASE_MSB);
	}
	wm->slice_info[cmdbuf_id].sizeTbl_buf.iova = iova_lsb + (iova_msb << 32);
	mutex_lock(&wm->size_tbl_lock);
	/* need_get=true: must call dma_buf_put() later to release reference */
	ret = get_dma_buf_by_iova(wm->slice_info[cmdbuf_id].sizeTbl_buf.iova, &wm->slice_info[cmdbuf_id].sizeTbl_buf.offset,
		&wm->slice_info[cmdbuf_id].sizeTbl_buf.dma_buf, true);
	if (ret) {
		mutex_unlock(&wm->size_tbl_lock);
		xring_venc_wfd_klog(XRING_LOGLVL_ERROR, "fail to get sg_table of sizeTbl buffer!!\n");
		goto err_wfd;
	}
	if (dma_buf_vmap(wm->slice_info[cmdbuf_id].sizeTbl_buf.dma_buf, &wm->slice_info[cmdbuf_id].sizeTbl_buf.map)) {
		dma_buf_put(wm->slice_info[cmdbuf_id].sizeTbl_buf.dma_buf);
		wm->slice_info[cmdbuf_id].sizeTbl_buf.dma_buf = NULL;
		mutex_unlock(&wm->size_tbl_lock);
		xring_venc_wfd_klog(XRING_LOGLVL_ERROR, "fail to map sizeTbl buffer!!\n");
		goto err_wfd;
	}
	wm->slice_info[cmdbuf_id].sizeTbl_buf.va = (u32 *)(wm->slice_info[cmdbuf_id].sizeTbl_buf.map.vaddr + wm->slice_info[cmdbuf_id].sizeTbl_buf.offset);
	for (i = 0; i < MAX_SLICE_NUM; ++i) {
		*(wm->slice_info[cmdbuf_id].sizeTbl_buf.va + i) = 0;
		wm->slice_info[cmdbuf_id].slice_size[i] = 0;
	}
	mutex_unlock(&wm->size_tbl_lock);
	xring_venc_wfd_klog(XRING_LOGLVL_DEBUG, "sizeTbl buf of cmdbuf[%d]: iova = 0x%lx, offset = 0x%lx, dma_buf = 0x%p, va = 0x%p\n",
		cmdbuf_id, wm->slice_info[cmdbuf_id].sizeTbl_buf.iova, wm->slice_info[cmdbuf_id].sizeTbl_buf.offset,
		wm->slice_info[cmdbuf_id].sizeTbl_buf.dma_buf, wm->slice_info[cmdbuf_id].sizeTbl_buf.va);

	return 0;
err_wfd:
	wm->slice_info[cmdbuf_id].out_buf.dma_buf = NULL;
	wm->slice_info[cmdbuf_id].sizeTbl_buf.dma_buf = NULL;
	wm->slice_info[cmdbuf_id].sizeTbl_buf.va = NULL;
	wm->slice_info[cmdbuf_id].slice_mode = 0;
	wm->slice_info[cmdbuf_id].slice_out_size = 0;
	return -1;
}

/**
 * @brief read slice size in slice rdy irq and frame rdy irq.
 */
static int xring_wfd_process_slice_size(struct xring_venc_wfd_mgr *wm, u16 cmdbuf_id, u32 stage, void *hwregs)
{
	u32 slice_rdy_num;
	int slice_idx = 0;

	if (!wm || !hwregs) {
		xring_venc_wfd_klog(XRING_LOGLVL_ERROR, "Invalid parameters, wm is %p, hwregs is %p\n", wm, hwregs);
		return -EINVAL;
	}

	if (wm->slice_info[cmdbuf_id].slice_mode == 0)
		return -EINVAL;

	if (stage == SEND_SLICE_FRAME_READY) {
		wm->slice_info[cmdbuf_id].frame_rdy = 1;
		slice_rdy_num = wm->slice_info[cmdbuf_id].slice_num;
	} else {
		/*slice ready number stored in vc9000e swreg7 bit 17 - bit 24*/
		slice_rdy_num = (u32)ioread32((void __iomem *)(hwregs + 0x1C));
		slice_rdy_num = (slice_rdy_num >> 17) & 0xFF;
		if (slice_rdy_num > 4) {
			xring_venc_wfd_klog(XRING_LOGLVL_ERROR, "slice ready num > 4, only 4 slice will be send\n");
			slice_rdy_num = 4;
		}
	}
	if (stage == SEND_SLICE_FRAME_READY) {
		mutex_lock(&wm->size_tbl_lock);
		if (wm->slice_info[cmdbuf_id].sizeTbl_buf.va) {
			for (slice_idx = wm->slice_info[cmdbuf_id].slice_send_num; slice_idx < slice_rdy_num; ++slice_idx)
				wm->slice_info[cmdbuf_id].slice_size[slice_idx] = *(wm->slice_info[cmdbuf_id].sizeTbl_buf.va + slice_idx);
		}
		mutex_unlock(&wm->size_tbl_lock);
	}

	wm->slice_info[cmdbuf_id].slice_rdy_num = slice_rdy_num;
	kfifo_in(&wm->send_slice_info_queue, &cmdbuf_id, sizeof(u16));
	wm->slice_to_send = 1;

	xring_wfd_trace("finish frame(success): cmdbuf[%u]\n", cmdbuf_id);
	return 0;
}

/**
 * @brief send dma_buf of output buffer, slice offset, slice length, slice index to xplayer
 */
static void xring_wfd_send_slice_msg(struct xring_venc_wfd_mgr *wm)
{
	u16 cmdbuf_id = 0;
	unsigned int ret = 0;
	u32 slice_idx = 0;
	u32 start_idx = 0;
	u32 end_idx = 0;
	u32 offset = 0;
	unsigned long flags = 0;

	if (!wm) {
		xring_venc_wfd_klog(XRING_LOGLVL_ERROR, "Invalid parameters, wm is NULL\n");
		return;
	}

	while (1) {
		ret = kfifo_out(&wm->send_slice_info_queue, &cmdbuf_id, sizeof(u16));
		if (cmdbuf_id >= SLOT_NUM_CMDBUF) {
			xring_venc_wfd_klog(XRING_LOGLVL_ERROR, "invalid cmdbuf id\n");
			return;
		}
		if (ret != sizeof(u16))
			return;

		if (wm->slice_info[cmdbuf_id].slice_mode == 0) {
			xring_venc_wfd_klog(XRING_LOGLVL_ERROR, "slice mode disable when slice_to_send triggered\n");
			return;
		}

		start_idx = wm->slice_info[cmdbuf_id].slice_send_num;
		end_idx = wm->slice_info[cmdbuf_id].slice_rdy_num;
		wm->slice_info[cmdbuf_id].slice_send_num = wm->slice_info[cmdbuf_id].slice_rdy_num;

		offset = wm->slice_info[cmdbuf_id].out_buf.offset;

		for (slice_idx = 0; slice_idx < end_idx; slice_idx++) {
			if (slice_idx >= start_idx && wm->slice_info[cmdbuf_id].frame_error == 0) {
				TRACE_VENC_EVENT(FTRACEMASK_WFD, xring_wfd_send_slice_msg, "[enc] send slice", cmdbuf_id);
				xring_wfd_trace("send slice: cmdbuf[%d], slice[%u], timesamp %llu\n",
					cmdbuf_id, slice_idx, wm->slice_info[cmdbuf_id].timestamp);
				mutex_lock(&wm->size_tbl_lock);
				if (wm->slice_info[cmdbuf_id].slice_size[slice_idx] == 0 &&
					wm->slice_info[cmdbuf_id].sizeTbl_buf.va)
					wm->slice_info[cmdbuf_id].slice_size[slice_idx] = *(wm->slice_info[cmdbuf_id].sizeTbl_buf.va + slice_idx);
				mutex_unlock(&wm->size_tbl_lock);
				if (offset + wm->slice_info[cmdbuf_id].slice_size[slice_idx] >
					wm->slice_info[cmdbuf_id].slice_out_size) {
					xring_venc_wfd_klog(XRING_LOGLVL_ERROR, "slice size out of range of output buffer\n");
					break;
				}
				if (slice_idx == 0 && offset > 0) {
					if (venc_slice_test) {
						xplayer_slice_enc_done_test(wm->slice_info[cmdbuf_id].out_buf.dma_buf,
							0, offset, -1, -1);
					} else {
						xring_venc_wfd_klog(XRING_LOGLVL_INFO,
								"send slice: dma_buf = 0x%p, offset = %d, slice idx = %d, slice len = %u\n",
								wm->slice_info[cmdbuf_id].out_buf.dma_buf, 0, -1, offset);
						xplayer_slice_enc_done(wm->slice_info[cmdbuf_id].out_buf.dma_buf,
							0, offset, -1, -1);
					}
				}
				if (venc_slice_test) {
					xplayer_slice_enc_done_test(wm->slice_info[cmdbuf_id].out_buf.dma_buf,
					offset, wm->slice_info[cmdbuf_id].slice_size[slice_idx],
					slice_idx, wm->slice_info[cmdbuf_id].timestamp);
				} else {
					xring_venc_wfd_klog(XRING_LOGLVL_INFO,
						"send slice: dma_buf = 0x%p, offset = %u, slice idx = %u, slice len = %u\n",
						wm->slice_info[cmdbuf_id].out_buf.dma_buf, offset, slice_idx, wm->slice_info[cmdbuf_id].slice_size[slice_idx]);

					xplayer_slice_enc_done(wm->slice_info[cmdbuf_id].out_buf.dma_buf, offset,
					wm->slice_info[cmdbuf_id].slice_size[slice_idx],
					slice_idx, wm->slice_info[cmdbuf_id].timestamp);
				}
			}
			offset += wm->slice_info[cmdbuf_id].slice_size[slice_idx];
		}
	}
}

static void xring_release_slice_table(struct xring_venc_wfd_mgr *wm, u16 cmdbuf_id)
{
	unsigned long flags;

	if (!wm) {
		xring_venc_wfd_klog(XRING_LOGLVL_ERROR, "Invalid parameters, wm is NULL\n");
		return;
	}
	mutex_lock(&wm->size_tbl_lock);
	if (wm->slice_info[cmdbuf_id].sizeTbl_buf.va) {
		dma_buf_vunmap(wm->slice_info[cmdbuf_id].sizeTbl_buf.dma_buf,
						&wm->slice_info[cmdbuf_id].sizeTbl_buf.map);
		dma_buf_put(wm->slice_info[cmdbuf_id].sizeTbl_buf.dma_buf);
		wm->slice_info[cmdbuf_id].sizeTbl_buf.dma_buf = NULL;
		wm->slice_info[cmdbuf_id].sizeTbl_buf.va = NULL;
	}
	mutex_unlock(&wm->size_tbl_lock);
}

static int xring_wfd_deinit(struct xring_venc_wfd_mgr *wm)
{
	if (!wm) {
		xring_venc_wfd_klog(XRING_LOGLVL_ERROR, "Invalid parameters");
		return -EINVAL;
	}

	mutex_destroy(&wm->size_tbl_lock);
	kfifo_free(&wm->send_slice_info_queue);
	kfree(wm);

	return 0;
}

struct xring_venc_wfd_ops xring_venc_wfd_ops = {
	.name = "xring_venc_wfd_ops",
	.wfd_init = xring_wfd_init,
	.process_slice_buffer = xring_wfd_process_slice_buffer,
	.process_slice_size = xring_wfd_process_slice_size,
	.send_slice_msg = xring_wfd_send_slice_msg,
	.release_slice_table = xring_release_slice_table,
	.wfd_deinit = xring_wfd_deinit,
};
