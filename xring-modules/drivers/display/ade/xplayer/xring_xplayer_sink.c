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

#include <linux/dma-buf.h>

#include "xring_xplayer_sink.h"
#include "xring_xplayer_utils.h"

#define WFD_SINK_FIFO_SIZE 16

struct xplayer_sink_work {
	struct work_struct work;

	struct dma_buf *buf;
	int tlb_index;
	struct xplayer_iommu_format_info iommu_info;
};

struct xplayer_sink {
	struct xplayer_base base;

	struct workqueue_struct *wq;
	struct xplayer_sink_work *curr_work;
	spinlock_t work_lock;
};

#define to_xplayer_sink(arg) container_of(arg, struct xplayer_sink, base)

static struct xplayer_sink *g_sink;

static void xplayer_sink_notify_event(enum xplayer_event ev)
{
	struct xplayer_info_work *info_work;
	size_t ret;

	XPLAYER_DBG("!");

	xplayer_check(!g_sink, "sink is not opened");
	xplayer_check(atomic_read(&g_sink->base.stopped), "sink stopped");

	atomic_inc(&g_sink->base.wr_count);

	info_work = g_sink->base.info_work;
	if (kfifo_is_full(&info_work->data)) {
		XPLAYER_INFO("kfifo is full");
		goto out;
	}

	ret = kfifo_in_locked(&info_work->data, &ev, sizeof(ev), &info_work->lock);
	if (ret != sizeof(ev))
		XPLAYER_INFO("kfifo in failed");
	else
		wake_up_interruptible(&info_work->wq);

out:
	atomic_dec(&g_sink->base.wr_count);
}

static void xplayer_sink_worker(struct work_struct *arg)
{
	struct xplayer_sink_work *work = container_of(arg, struct xplayer_sink_work, work);
	struct dma_buf_attachment *attach;
	struct xplayer_data *priv;
	struct sg_table *sgt;
	bool not_curr;


	spin_lock(&g_sink->work_lock);
	not_curr = (work != g_sink->curr_work);
	spin_unlock(&g_sink->work_lock);

	if (not_curr) {
		XPLAYER_INFO("work is not current work");
		goto out;
	}

	priv = platform_get_drvdata(xplayer_get_device());
	attach = dma_buf_attach(work->buf, &priv->pdev->dev);
	if (IS_ERR(attach)) {
		XPLAYER_ERR("fail to attach dma-buf");
		goto out;
	}

	sgt = dma_buf_map_attachment(attach, DMA_BIDIRECTIONAL);
	if (IS_ERR(sgt)) {
		XPLAYER_ERR("fail to map dma-buf to get sgt, errno %ld", PTR_ERR(sgt));
		dma_buf_detach(work->buf, attach);
		goto out;
	}

	dpu_wfd_sink_set_sg_table(work->buf, sgt, work->tlb_index,
			&work->iommu_info);

	dma_buf_unmap_attachment(attach, sgt, DMA_BIDIRECTIONAL);
	dma_buf_detach(work->buf, attach);

out:
	dma_buf_put(work->buf);
	kfree(work);
}

int xplayer_sink_read(struct file *filp, char __user *buf, size_t len)
{
	struct xplayer_base *base = filp->private_data;
	enum xplayer_info_type info_type;
	size_t fifo_ret;
	int ret;

	if (len != sizeof(enum xplayer_info_type)) {
		XPLAYER_ERR("invalid len %zu", len);
		return -EINVAL;
	}

	fifo_ret = kfifo_out_locked(&base->info_work->data, &info_type, len,
			&base->info_work->lock);
	if (fifo_ret != len)
		return -ENOMEM;

	ret = copy_to_user((struct xplayer_info __user *)buf, &info_type, len);
	if (ret) {
		XPLAYER_ERR("copy to user failed ret:%d", ret);
		return -ENOMEM;
	}

	return len;
}

int xplayer_sink_init(struct xplayer_base **xbase_out, uint32_t flags)
{
	struct xplayer_sink *sink;
	int ret;

	sink = kzalloc(sizeof(*sink), GFP_KERNEL);
	if (!sink) {
		XPLAYER_ERR("fail to allocate memory for xplayer_sink\n");
		return -ENOMEM;
	}

	sink->wq = create_workqueue("xplayer_wq");
	if (!sink->wq) {
		XPLAYER_ERR("fail to create workqueue");
		ret = -ENOMEM;
		goto wq_create_fail;
	}

	if (flags & XPLAYER_FLAG_EVENT) {
		sink->base.info_work = kzalloc(sizeof(*sink->base.info_work), GFP_KERNEL);
		if (!sink->base.info_work) {
			XPLAYER_ERR("fail to allocate memory for xplayer_sink info work\n");
			ret = -ENOMEM;
			goto info_work_alloc_fail;
		}

		ret = kfifo_alloc(&sink->base.info_work->data,
				sizeof(enum xplayer_event) *
				WFD_SINK_FIFO_SIZE, GFP_KERNEL);
		if (ret) {
			XPLAYER_ERR("kfifo alloc fail ret is %d\n", ret);
			goto fifo_alloc_fail;
		}

		init_waitqueue_head(&sink->base.info_work->wq);
		spin_lock_init(&sink->base.info_work->lock);
		dpu_wfd_event_register(xplayer_sink_notify_event, false);
	}

	spin_lock_init(&sink->work_lock);

	dpu_wfd_sink_init();
	*xbase_out = &sink->base;
	g_sink = sink;

	return 0;

fifo_alloc_fail:
	kfree(sink->base.info_work);
info_work_alloc_fail:
	destroy_workqueue(sink->wq);
wq_create_fail:
	kfree(sink);

	return ret;
}

int xplayer_sink_deinit(struct xplayer_base *xbase)
{
	struct xplayer_sink *sink;

	if (!xbase) {
		XPLAYER_ERR("xplayer_sink is NULL\n");
		return -EINVAL;
	}

	sink = to_xplayer_sink(xbase);

	dpu_wfd_event_unregister(false);
	dpu_wfd_sink_deinit();

	flush_workqueue(sink->wq);
	destroy_workqueue(sink->wq);

	g_sink = NULL;
	kfree(sink);

	return 0;
}

void xplayer_sink_set_buf(struct dma_buf *buf, int tlb_index,
		struct xplayer_iommu_format_info *iommu_info)
{
	struct xplayer_sink_work *work;

	xplayer_check(!g_sink, "no sink opened");
	xplayer_check(atomic_read(&g_sink->base.stopped), "sink stopped");

	work = kzalloc(sizeof(*work), GFP_KERNEL);
	if (!work) {
		XPLAYER_ERR("fail to allocate memory for xplayer_sink work\n");
		return;
	}

	INIT_WORK(&work->work, xplayer_sink_worker);
	work->buf = buf;
	work->tlb_index = tlb_index;
	memcpy(&work->iommu_info, iommu_info, sizeof(*iommu_info));

	spin_lock(&g_sink->work_lock);
	g_sink->curr_work = work;
	spin_unlock(&g_sink->work_lock);

	get_dma_buf(buf);
	queue_work(g_sink->wq, &work->work);
}
