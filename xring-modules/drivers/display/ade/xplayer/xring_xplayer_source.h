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

#ifndef XRING_XPLAYER_SOURCE_H
#define XRING_XPLAYER_SOURCE_H

#include <linux/fs.h>
#include <linux/types.h>
#include <display/xring_xplayer_uapi.h>

#include "xring_xplayer_drv.h"

/**
 * @struct xplayer_source_data - data for xplayer source
 * @info: info for xplayer source
 * @buf: dma buffer for xplayer source
 */
struct xplayer_source_data {
	struct xplayer_info info;
	struct dma_buf *buf;
};

/**
 * xplayer_source_read - read data from xplayer source
 * @filp: file pointer
 * @buf: user buffer
 * @len: length of data
 */
int xplayer_source_read(struct file *filp, char __user *buf, size_t len);

/**
 * xplayer_source_put_dma_buf - release dma_buf
 * @data: fifo data
 */
void xplayer_source_put_dma_buf(struct kfifo *data);

/**
 * xplayer_source_init - init xplayer source
 * @xbase_out: output xplayer base pointer
 * @flags: flags for xplayer source
 */
int xplayer_source_init(struct xplayer_base **xbase_out, uint32_t flags);

/**
 * xplayer_source_deinit - deinit xplayer source
 * @xbase: xplayer base pointer
 */
int xplayer_source_deinit(struct xplayer_base *xbase);

/**
 * xplayer_source_set_data - set data for xplayer source
 * @data: data for xplayer source
 */
void xplayer_source_set_data(struct xplayer_source_data *data);

#endif
