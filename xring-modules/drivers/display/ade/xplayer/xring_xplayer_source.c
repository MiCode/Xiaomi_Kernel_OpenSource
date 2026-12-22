// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023-2026 XiaoMi, Inc.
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

#include "xring_xplayer_source.h"
#include "xring_xplayer_utils.h"

#define WFD_SOURCE_FIFO_SIZE 16

struct xplayer_source {
	struct xplayer_base base;
};

#define to_xplayer_source(arg) container_of(arg, struct xplayer_source, base)

static struct xplayer_source *g_source;

static void xplayer_source_notify_event(enum xplayer_event ev)
{
	struct xplayer_info_work *info_work;
	struct xplayer_source_data tmp;
	size_t ret;

	XPLAYER_DBG("!");

	xplayer_check(!g_source, "source is not opened");
	xplayer_check(atomic_read(&g_source->base.stopped), "source stopped");

	atomic_inc(&g_source->base.wr_count);

	info_work = g_source->base.info_work;
	if (kfifo_is_full(&info_work->data)) {
		XPLAYER_INFO("kfifo is full");
		goto out;
	}

	tmp.info.type = (enum xplayer_info_type)ev;
	ret = kfifo_in_locked(&info_work->data, &tmp, sizeof(tmp), &info_work->lock);
	if (ret != sizeof(tmp))
		XPLAYER_INFO("kfifo in failed");
	else
		wake_up_interruptible(&info_work->wq);

out:
	atomic_dec(&g_source->base.wr_count);
}

int xplayer_source_read(struct file *filp, char __user *buf, size_t len)
{
	struct xplayer_base *base = filp->private_data;
	struct xplayer_source_data tmp;
	size_t fifo_ret;
	int fd, ret;

	if (len != sizeof(struct xplayer_info)) {
		XPLAYER_ERR("invalid len %zu", len);
		return -EINVAL;
	}

	fifo_ret = kfifo_out_locked(&base->info_work->data, &tmp, sizeof(tmp),
			&base->info_work->lock);
	if (fifo_ret != sizeof(tmp))
		return -ENOMEM;

	if (tmp.info.type == XPLAYER_INFO_ENC_SLICE) {
		/* get fd for buf */
		fd = dma_buf_fd(tmp.buf, O_CLOEXEC);
		if (fd < 0) {
			dma_buf_put(tmp.buf);
			XPLAYER_ERR("couldn't get fd from dma_buf");
			return -ENOEXEC;
		}

		tmp.info.slice_info.fd = fd;

		XPLAYER_DBG("dma_buf: %p, fd: %d, offset: %d, length: %d, slice_index: %d\n",
				tmp.buf, tmp.info.slice_info.fd, tmp.info.slice_info.offset,
				tmp.info.slice_info.length, tmp.info.slice_info.slice_index);
	}

	ret = copy_to_user((struct xplayer_info __user *)buf, &tmp.info, len);
	if (ret) {
		XPLAYER_ERR("copy to user failed ret:%d", ret);
		return -ENOMEM;
	}

	return len;
}

void xplayer_source_put_dma_buf(struct kfifo *data)
{
	struct xplayer_source_data tmp;

	while (kfifo_out(data, &tmp, sizeof(tmp)) == sizeof(tmp)) {
		if (tmp.buf)
			dma_buf_put(tmp.buf);
	}
}

int xplayer_source_init(struct xplayer_base **xbase_out, uint32_t flags)
{
	struct xplayer_source *source;
	int ret = 0;

	source = kzalloc(sizeof(*source), GFP_KERNEL);
	if (!source) {
		XPLAYER_ERR("fail to allocate memory for xplayer_source\n");
		return -ENOMEM;
	}

	source->base.info_work = kzalloc(sizeof(*source->base.info_work), GFP_KERNEL);
	if (!source->base.info_work) {
		XPLAYER_ERR("fail to allocate memory for xplayer_source info work\n");
		ret = -ENOMEM;
		goto info_work_alloc_fail;
	}

	ret = kfifo_alloc(&source->base.info_work->data, sizeof(struct xplayer_source_data) *
			WFD_SOURCE_FIFO_SIZE, GFP_KERNEL);
	if (ret) {
		XPLAYER_ERR("kfifo alloc fail ret is %d\n", ret);
		goto fifo_alloc_fail;
	}

	if (flags & XPLAYER_FLAG_EVENT)
		dpu_wfd_event_register(xplayer_source_notify_event, true);

	init_waitqueue_head(&source->base.info_work->wq);
	spin_lock_init(&source->base.info_work->lock);
	*xbase_out = &source->base;
	g_source = source;

	return 0;

fifo_alloc_fail:
	kfree(source->base.info_work);
info_work_alloc_fail:
	kfree(source);

	return ret;
}

int xplayer_source_deinit(struct xplayer_base *xbase)
{
	struct xplayer_source *source;

	if (!xbase) {
		XPLAYER_ERR("xplayer_source is NULL\n");
		return -EINVAL;
	}

	source = to_xplayer_source(xbase);

	dpu_wfd_event_unregister(true);

	g_source = NULL;
	kfree(source);

	return 0;
}

void xplayer_source_set_data(struct xplayer_source_data *data)
{
	struct xplayer_info_work *info_work;
	int ret;

	xplayer_check(!g_source, "no source opened");
	xplayer_check(atomic_read(&g_source->base.stopped), "source stopped");

	atomic_inc(&g_source->base.wr_count);

	info_work = g_source->base.info_work;
	if (kfifo_is_full(&info_work->data)) {
		XPLAYER_ERR("kfifo is full");
		goto out;
	}

	ret = kfifo_in_locked(&info_work->data, data, sizeof(*data), &info_work->lock);
	if (ret != sizeof(*data)) {
		XPLAYER_ERR("kfifo in error");
	} else {
		get_dma_buf(data->buf);
		wake_up_interruptible(&info_work->wq);
	}

out:
	atomic_dec(&g_source->base.wr_count);
}
