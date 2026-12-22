// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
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

#include <linux/dma-buf.h>
#include <linux/errno.h>
#include <linux/dma-resv.h>
#include <linux/version.h>

#include "xring_xplayer_utils.h"
#include "xring_xplayer_drv.h"
#include "xring_xplayer_sink.h"
#include "xring_xplayer_source.h"

int g_xplayer_msg_level = 2;

void xplayer_slice_enc_done(struct dma_buf *buf, int offset,
		int length, int slice_index, u64 timestamp)
{
	struct xplayer_source_data tmp;
	struct xplayer_data *priv;

	priv = platform_get_drvdata(xplayer_get_device());
	xplayer_check(!atomic_read(&priv->source_opened), "not init by source");
	xplayer_check(!buf, "dma_buf is NULL");

	XPLAYER_DBG("buf: %p, offset: %d, length: %d, slice_index: %d",
			buf, offset, length, slice_index);
	tmp.buf = buf;
	tmp.info.type = XPLAYER_INFO_ENC_SLICE;
	tmp.info.slice_info.offset = offset;
	tmp.info.slice_info.length = length;
	tmp.info.slice_info.slice_index = slice_index;
	tmp.info.slice_info.pts = timestamp;

	xplayer_source_set_data(&tmp);
}
EXPORT_SYMBOL(xplayer_slice_enc_done);

void xplayer_set_display_dma_buf(struct dma_buf *buf,
		struct xplayer_cmdlist_config *config,
		struct xplayer_iommu_format_info *iommu_info)
{
	struct xplayer_data *priv;
	int tlb_index;

	priv = platform_get_drvdata(xplayer_get_device());
	xplayer_check(!atomic_read(&priv->sink_opened), "not init by sink");
	xplayer_check(!iommu_info, "iommu_info is NULL");

	dpu_wfd_sink_get_cmdlist_config(config->write_value, &tlb_index);
	xplayer_sink_set_buf(buf, tlb_index, iommu_info);

	XPLAYER_DBG("buf: %p, tlb index: %d", buf, tlb_index);
}
EXPORT_SYMBOL(xplayer_set_display_dma_buf);

void xplayer_get_cmdlist(struct xplayer_cmdlist_addr *info)
{
	struct xplayer_data *priv;

	priv = platform_get_drvdata(xplayer_get_device());
	xplayer_check(!atomic_read(&priv->sink_opened), "not init by sink");

	dpu_wfd_sink_get_cmdlist_addr(info->phy_addr);
	XPLAYER_DBG("info->phy_addr: 0x%llx, 0x%llx, 0x%llx, 0x%llx", info->phy_addr[0],
			info->phy_addr[1], info->phy_addr[2], info->phy_addr[3]);
}
EXPORT_SYMBOL(xplayer_get_cmdlist);

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
MODULE_IMPORT_NS(DMA_BUF);
#else
MODULE_IMPORT_NS("DMA_BUF");
#endif