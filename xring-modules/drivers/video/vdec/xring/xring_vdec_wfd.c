// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
 */

#include "xring_vdec_wfd.h"
#include "plat/include/xring_vdec_platform_wrapper.h"
#include "common/hantrovcmd_priv.h"
#include "xring/xring_vdec_log.h"
#include "xring/xring_vdec_trace.h"
#include "xring_memmap.h"

/* slice support st test
 ***************************************************************/
/* 0:disable 1:enable */
int vdec_slice_test;
/****************************************************************/

const u32 slice_text_table[4] = {0x01234567, 0x89abcdef, 0x76543210, 0xfedcba98};

static struct xring_vdec_wfd_mgr *xring_wfd_init(void)
{
	int i;
	int j;
	struct xring_vdec_wfd_mgr *wm = NULL;

	wm = kzalloc(sizeof(struct xring_vdec_wfd_mgr), GFP_KERNEL);
	if (!wm) {
		xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "wm kzalloc failed!\n");
		return NULL;
	}


	if (kfifo_alloc(&wm->send_slice_buffer_queue, SLOT_NUM_CMDBUF * sizeof(u16), GFP_DMA | GFP_KERNEL)) {
		/* kfifo alloc error, need free release the kfifo that has been applied */
		xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "wm init kfifo failed!\n");
		kfifo_free(&wm->send_slice_buffer_queue);
		goto err;
	}

	return wm;

err:
	kfree(wm);
	return NULL;
}

static void xring_wfd_send_slice_outbuf(struct xring_vdec_wfd_mgr *wm)
{
	u16 cmdbuf_id = 0;
	u32 *ptr = NULL;
	int i = 0;
	int ret = 0;

	if (!wm) {
		xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "Invalid parameters");
		return;
	}

	while (1) {
		ret = kfifo_out(&wm->send_slice_buffer_queue, &cmdbuf_id, sizeof(u16));
		if (cmdbuf_id >= SLOT_NUM_CMDBUF) {
			xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "invalid cmdbuf id\n");
			return;
		}
		if (ret != sizeof(u16))
			return;

		if (wm->slice_outbuf[cmdbuf_id].xring_slice_mode == 0) {
			xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "slice mode disable when slice_to_send triggered\n");
			return;
		}

		TRACE_VDEC_EVENT(FTRACEMASK_WFD, xring_wfd_send_slice_outbuf, "[dec] send output buffer", cmdbuf_id);
		xring_wfd_trace("send output buffer: cmdbuf[%d]\n", cmdbuf_id);

		if (vdec_slice_test) {
			ptr = wm->self_test.slice_addr;
			if (ptr == NULL) {
				xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "slice_addr is NULL ptr = %p\n", ptr);
				return;
			}
			for (i = 0; i < SLICE_TXTBUF_CNT; i++) {
				if (*(ptr + i) != slice_text_table[i]) {
					xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "cmdbuf[%d]: xring slice text is not match slice[0].text[%d] = 0x%x, text[%d] is 0x%x\n",
						cmdbuf_id, i, *(ptr + i), i, slice_text_table[i]);
					return;
				}
			}
			xring_vdec_wfd_klog(XRING_LOGLVL_INFO, "cmdbuf[%d]: xring slice text first is pass\n", cmdbuf_id);
		}
	}
}


static int xring_wfd_test_buffer_get(struct xring_vdec_wfd_mgr *wm, struct device *dev)
{
	u32 i = 0;

	if (!wm || !dev) {
		xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "Invalid parameters wm: %p, dev: %p\n", wm, dev);
		return -EINVAL;
	}

	wm->self_test.slice_addr = dma_alloc_attrs(
		dev, SLICE_TXTBUF_TOTAL_SIZE,
		&wm->self_test.slice_phys_addr, GFP_KERNEL, DMA_ATTR_FORCE_CONTIGUOUS);
	if (!wm->self_test.slice_addr || !wm->self_test.slice_phys_addr) {
		xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "dma_alloc_attrs slice memory failed\n");
		return -ENOMEM;
	}

	xring_vdec_wfd_klog(XRING_LOGLVL_INFO,
		"vdec alloc success, slice_addr = 0x%llx, slice_phys_addr = 0x%llx, size 0x%x\n",
		(unsigned long long)wm->self_test.slice_addr,
		(unsigned long long)wm->self_test.slice_phys_addr,
		SLICE_TXTBUF_TOTAL_SIZE);

	xring_vdec_wfd_klog(XRING_LOGLVL_INFO, "slice buffer dma_map_single_attrs\n");
	wm->xplayer_iova[0] = dma_map_single_attrs(dev,
		phys_to_virt(wm->self_test.slice_phys_addr), SLICE_TXTBUF_TOTAL_SIZE,
		DMA_BIDIRECTIONAL, DMA_ATTR_SKIP_CPU_SYNC);
	xring_vdec_wfd_klog(XRING_LOGLVL_INFO, "slice mode alloc slice buffer: slice buffer is 0x%llx\n",
		wm->xplayer_iova[0]);
	if (!(wm->xplayer_iova[0])) {
		xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "no slice_dma_addr, map failed, size= %d", SLICE_TXTBUF_TOTAL_SIZE);
		goto fail_map_slice_pg;
	}

	for (i = 0; i < SLICE_MAX_LINE_CNT; i++) {
		wm->xplayer_iova[i] = wm->xplayer_iova[0] + (SLICE_TXTBUF_SIZE * i);
		xring_vdec_wfd_klog(XRING_LOGLVL_INFO, "slice text iova %d = %llx\n", i, wm->xplayer_iova[i]);
	}

	return 0;
fail_map_slice_pg:
	dma_free_attrs(dev, SLICE_TXTBUF_TOTAL_SIZE,
		wm->self_test.slice_addr, wm->self_test.slice_phys_addr, DMA_ATTR_FORCE_CONTIGUOUS);
	return -ENOMEM;
}

static void xring_wfd_text_prt(struct xring_vdec_wfd_mgr *wm, u16 cmdbuf_id)
{
	u32 *ptr = NULL;
	int i;
	int j;

	if (!wm) {
		xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "Invalid parameters");
		return;
	}

	if (cmdbuf_id >= SLOT_NUM_CMDBUF) {
		xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "Invalid cmdbuf_id: %d", cmdbuf_id);
		return;
	}

	ptr = wm->self_test.slice_addr;
	if (ptr == NULL) {
		xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "slice_addr is NULL ptr = %p\n", ptr);
		return;
	}
	for (i = 1; i < wm->self_test.slice_cnt[cmdbuf_id]; i++) {
		for (j = 0; j < SLICE_TXTBUF_CNT; j++) {
			if (*(ptr + j + (i * SLICE_TXTBUF_CNT)) != slice_text_table[j]) {
				xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "cmdbuf[%d]: xring slice text is not match slice[%d].text[%d] = 0x%x, text[%d] is 0x%x\n",
					cmdbuf_id, i, j, *(ptr + j + (i * SLICE_TXTBUF_CNT)), j, slice_text_table[j]);
				return;
			}
		}
	}
	xring_vdec_wfd_klog(XRING_LOGLVL_INFO, "cmdbuf[%d]: xring slice text all is pass\n", cmdbuf_id);
}


static void xring_wfd_release_slice_text_buf(struct xring_vdec_wfd_mgr *wm, struct device *dev)
{
	int i = 0;

	if (!wm || !dev) {
		xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "Invalid parameters wm: %p, dev: %p\n", wm, dev);
		return;
	}

	if (!wm->xplayer_iova[0]) {
		xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "Release wfd test buf fail, iova is 0\n");
		return;
	}

	if (vdec_slice_test) {
		xring_vdec_wfd_klog(XRING_LOGLVL_INFO, "slice mode release slice buffer: slice buffer is 0x%llx\n", wm->xplayer_iova[0]);
		if (wm->xplayer_iova[0] != 0) {
			dma_unmap_single_attrs(dev,
				(dma_addr_t)wm->xplayer_iova[0], SLICE_TXTBUF_TOTAL_SIZE,
				DMA_BIDIRECTIONAL, DMA_ATTR_SKIP_CPU_SYNC);
			dma_free_attrs(dev, SLICE_TXTBUF_TOTAL_SIZE,
				wm->self_test.slice_addr, wm->self_test.slice_phys_addr, DMA_ATTR_FORCE_CONTIGUOUS);
			for (i = 0; i < SLICE_MAX_LINE_CNT; i++)
				wm->xplayer_iova[i] = 0;
		}
	} else {
		for (i = 0; i < SLICE_MAX_LINE_CNT; i++) {
			xring_vdec_wfd_klog(XRING_LOGLVL_INFO, "slice mode unmap slice buffer[%d]: %llx\n",
				i, wm->xplayer_iova[i]);
			dma_unmap_single_attrs(dev,
				(dma_addr_t)wm->xplayer_iova[i],
				SLICE_TXTBUF_SIZE,
				DMA_BIDIRECTIONAL,
				DMA_ATTR_SKIP_CPU_SYNC);
			wm->xplayer_iova[i] = 0;
		}
	}
}

// map xplayer iova
static int xring_wfd_map_slice_textbuf(struct xring_vdec_wfd_mgr *wm, struct device *dev)
{
	int i;
	int ret;

	if (!wm || !dev) {
		xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "Invalid parameters wm: %p, dev: %p\n", wm, dev);
		return -EINVAL;
	}

	for (i = 0; i < SLICE_MAX_LINE_CNT; i++) {
		wm->xplayer_iova[i] = dma_map_single_attrs(dev,
			phys_to_virt(wm->xplayer_info.phy_addr[i]),
				SLICE_TXTBUF_SIZE, DMA_BIDIRECTIONAL,
				DMA_ATTR_SKIP_CPU_SYNC);
		if (!(wm->xplayer_iova[i])) {
			xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "slice mode buf map slice buffe fail, size= %d",
				  SLICE_TXTBUF_SIZE);
			return -EINVAL;
		}
	}

	return 0;
}

static void xring_wfd_set_slice_info(struct xring_vdec_wfd_mgr *wm, u32 *cmd_va, u16 cmdbuf_id)
{
	u32 i = 0;
	u32 j = 0;
	u64 pp0_c_base_msb;
	u64 pp0_c_base_lsb;
	u64 pp0_c_base;
	struct xplayer_cmdlist_config cmdlist_config;
	struct xplayer_iommu_format_info iommu_info;

	if (!wm || !cmd_va) {
		xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "Invalid parameters");
		return;
	}

	if (cmdbuf_id >= SLOT_NUM_CMDBUF) {
		xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "Invalid cmdbuf_id: %d", cmdbuf_id);
		return;
	}

	pp0_c_base_msb = *(cmd_va + VCMD_PP0_OUTPUT_BUFFER_PLAN2_MSB);
	pp0_c_base_lsb = *(cmd_va + VCMD_PP0_OUTPUT_BUFFER_PLAN2_LSB);
	pp0_c_base = (pp0_c_base_msb << 32) + pp0_c_base_lsb;

	memset(&iommu_info, 0, sizeof(struct xplayer_iommu_format_info));

	/* only pp0 is supported, so rgb is not supported for wfd now */
	if (*(cmd_va + VCMD_PP0_OUTPUT_AFBC_ENABLE) & (1 << 26)) {
		iommu_info.is_afbc = 1;
	} else {
		iommu_info.is_afbc = 0;
		iommu_info.offsets[0] = (u32)(wm->slice_outbuf[cmdbuf_id].offset);
		iommu_info.offsets[1] = pp0_c_base > wm->slice_outbuf[cmdbuf_id].iova ? (u32)(pp0_c_base - wm->slice_outbuf[cmdbuf_id].iova) : 0;
		iommu_info.offsets[1] += iommu_info.offsets[0];
		/* only two planers for pp0 */
	}
	/* pp1 (rgb) todo ... */
	xplayer_set_display_dma_buf(wm->slice_outbuf[cmdbuf_id].dma_buf, &cmdlist_config, &iommu_info);
	/* slice info circular assignment, each slice interval is 7 */
	for (i = 0; i < SLICE_MAX_LINE_CNT; i++) {
		/* only bit 31 - bit 16 is slice addr msb, bit 15 - bit 0 is slice line count */
		if ((*(cmd_va + VCMD_SLICE0_ADDR_MSB + (SLICE_INTERVAL * i)) & VCMD_REG_LSB_MASK)) {
			*(cmd_va + VCMD_SLICE0_ADDR_MSB + (SLICE_INTERVAL * i)) +=
				(u32)((wm->xplayer_iova[i] >> 16) & (VCMD_REG_MSB_MASK));
			*(cmd_va + VCMD_SLICE0_ADDR_LSB + (SLICE_INTERVAL * i)) =
				(u32)(wm->xplayer_iova[i]);
			for (j = 0; j < SLICE_TXTBUF_CNT; j++) {
				*(cmd_va + VCMD_SLICE0_TEXT0 + (SLICE_INTERVAL * i) + j) =
					vdec_slice_test ? slice_text_table[j] : cmdlist_config.write_value[j];
			}
			wm->self_test.slice_cnt[cmdbuf_id]++;
		}
	}
}

static int xring_wfd_set_slice_param(struct xring_vdec_wfd_mgr *wm, struct device *dev, u32 *cmd_va, u16 cmdbuf_id, void *owner)
{
	int ret;
	unsigned long iova_lsb = 0;
	unsigned long iova_msb = 0;
	int i;

	if (!wm || !dev || !cmd_va) {
		xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "Invalid parameters");
		return -EINVAL;
	}

	if (cmdbuf_id >= SLOT_NUM_CMDBUF) {
		xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "Invalid cmdbuf_id: %d", cmdbuf_id);
		return -EINVAL;
	}

	if ((*(cmd_va + VCMD_SLICE_LINE_CNT_CTRL) & VCMD_SLICE_ENABLE_MASK) !=
		VCMD_SLICE_ENABLE_MASK)
		return 0;

	if (*(cmd_va + VCMD_SLICE0_ADDR_LSB) != XRING_SLICE_IDENTIFIER)
		return 0;

	xring_vdec_wfd_klog(XRING_LOGLVL_INFO, "slice mode cmdbuf[%d] is xring slice vcmd\n", cmdbuf_id);

	if (!(wm->xring_wfd_get_slice_info_flags)) {
		xring_vdec_wfd_klog(XRING_LOGLVL_INFO, "slice mode get xplayer slice buffer!!\n");
		if (vdec_slice_test) {
			ret = xring_wfd_test_buffer_get(wm, dev);
			if (ret) {
				xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "ERROR get slice test phy addr, ret = %d", ret);
				return ret;
			}
		} else {
			xplayer_get_cmdlist(&wm->xplayer_info);
			if (xring_wfd_map_slice_textbuf(wm, dev) == -EINVAL) {
				xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "ERROR map xplayer phy addr");
				return -EINVAL;
			}
		}
		wm->xring_wfd_get_slice_info_flags = 1;
	}
	if (wm->xplayer_iova[0] == 0) {
		/* should not happen */
		xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "ERROR slice buffer is NULL");
		return -EINVAL;
	}

	iova_lsb = *(cmd_va + VCMD_PP0_OUTPUT_BUFFER_LSB);
	iova_msb = *(cmd_va + VCMD_PP0_OUTPUT_BUFFER_MSB);
	wm->slice_outbuf[cmdbuf_id].iova = (iova_msb << 32) + iova_lsb;
	ret = get_dma_buf_by_iova(wm->slice_outbuf[cmdbuf_id].iova,
		&wm->slice_outbuf[cmdbuf_id].offset, &wm->slice_outbuf[cmdbuf_id].dma_buf, false);
	if (ret) {
		xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "get output dma buffer fail!");
		return ret;
	}
	xring_wfd_set_slice_info(wm, cmd_va, cmdbuf_id);
	wm->slice_outbuf[cmdbuf_id].xring_slice_mode = 1;
	wm->wfd_owner = owner;

	return 0;
}

static int xring_wfd_process_slice_outbuf(struct xring_vdec_wfd_mgr *wm, u16 cmdbuf_id)
{
	if (!wm) {
		xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "Invalid parameters");
		return -EINVAL;
	}

	if (cmdbuf_id >= SLOT_NUM_CMDBUF) {
		xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "Invalid cmdbuf_id: %d", cmdbuf_id);
		return -EINVAL;
	}

	if (wm->slice_outbuf[cmdbuf_id].xring_slice_mode == 0)
		return 1;

	xring_wfd_trace("line-counter interrupt: cmdbuf[%d]\n", cmdbuf_id);
	xring_vdec_wfd_klog(XRING_LOGLVL_DEBUG, "slice mode get slice irq and wakeup thread");
	wm->xring_wfd_send_outbuf_flag = 1;
	kfifo_in(&wm->send_slice_buffer_queue, &cmdbuf_id, sizeof(u16));
	return 0;
}

static int xring_wfd_deinit(struct xring_vdec_wfd_mgr *wm)
{
	if (!wm) {
		xring_vdec_wfd_klog(XRING_LOGLVL_ERROR, "Invalid parameters");
		return -EINVAL;
	}

	kfifo_free(&wm->send_slice_buffer_queue);
	kfree(wm);

	return 0;
}

struct xring_vdec_wfd_ops xring_vdec_wfd_ops = {
	.name = "xring_vdec_wfd_ops",
	.wfd_init = xring_wfd_init,
	.send_slice_outbuf = xring_wfd_send_slice_outbuf,
	.map_slice_textbuf = xring_wfd_map_slice_textbuf,
	.text_prt = xring_wfd_text_prt,
	.release_slice_text_buf = xring_wfd_release_slice_text_buf,
	.set_slice_param = xring_wfd_set_slice_param,
	.process_slice_outbuf = xring_wfd_process_slice_outbuf,
	.wfd_deinit = xring_wfd_deinit,
};
