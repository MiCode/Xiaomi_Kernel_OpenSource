/* SPDX-License-Identifier: GPL-2.0-only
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

#ifndef XRING_XPLAYER_SINK_H
#define XRING_XPLAYER_SINK_H

#include <linux/fs.h>
#include <linux/types.h>
#include <display/xring_xplayer_uapi.h>

#include "xring_xplayer_drv.h"

/**
 * xplayer_sink_read - read data from xplayer sink
 * @filp: file pointer
 * @buf: user buffer
 * @len: length of data
 */
int xplayer_sink_read(struct file *filp, char __user *buf, size_t len);

/**
 * xplayer_sink_init - init xplayer sink
 * @xbase_out: output xplayer base pointer
 * @flags: flags for xplayer sink
 */
int xplayer_sink_init(struct xplayer_base **xbase_out, uint32_t flags);

/**
 * xplayer_sink_deinit - deinit xplayer sink
 * @xbase: xplayer base pointer
 */
int xplayer_sink_deinit(struct xplayer_base *xbase);

/**
 * xplayer_sink_set_buf - set dma buffer for xplayer sink
 * @buf: dma buffer
 * @tlb_index: tlb index
 * @iommu_info: iommu info
 */
void xplayer_sink_set_buf(struct dma_buf *buf, int tlb_index,
		struct xplayer_iommu_format_info *iommu_info);

#endif
