// SPDX-License-Identifier: GPL-2.0-or-later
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
#include <linux/err.h>
#include <linux/kernel.h>
#include <linux/of_address.h>
#include <linux/of_irq.h>
#include <linux/of_device.h>
#include <linux/module.h>
#include <linux/mm.h>
#include <linux/firmware.h>
#include <linux/dma-mapping.h>
#include <linux/dma-heap.h>
#include "asm/memory.h"
#include "hpc_internal.h"
#include "soc/xring/xr_hpc_boot_interface.h"

struct hpc_event_notify_manager {
	struct list_head head;
	uint32_t init;
	struct workqueue_struct *wq;
	struct hpc_device *hdev;
	struct mutex mbox_hw_lock;
};
struct hpc_notifer_block {
	uint32_t event;
	void *arg;
	hpc_notifier_cb cb;
	struct list_head node;
};
struct recv_data {
	struct work_struct work;
	uint32_t data[15];
};

static struct hpc_event_notify_manager g_event_manager;

static void event_cb_work_handler(struct work_struct *work)
{
	struct recv_data *recv;
	struct list_head *head = &g_event_manager.head;
	struct hpc_event_msg *em;
	struct hpc_notifer_block *nb = NULL, *tmp = NULL;
	int ret;

	recv = container_of(work, struct recv_data, work);
	em = (struct hpc_event_msg *)recv->data;

	list_for_each_entry_safe(nb, tmp, head, node) {
		if (nb->event != em->type)
			continue;

		if (!nb->cb) {
			hpcerr("event cb is NULL\n");
			goto out;
		}

		ret = nb->cb(nb->arg, (void *)&em->msg);
		if (ret != 0)
			hpcerr("event cb process failed: %d\n", ret);

		goto out;
	}

out:
	kfree(recv);
}

static void hpc_event_mbox_rx_callback(struct mbox_client *cl, void *msg)
{
	struct recv_data *recv;

	recv = kmalloc(sizeof(*recv), GFP_ATOMIC);
	if (!recv) {
		hpcerr("malloc struct recv_data failed\n");
		return;
	}

	memcpy(recv->data, msg, sizeof(recv->data));
	INIT_WORK(&recv->work, event_cb_work_handler);
	queue_work(g_event_manager.wq, &recv->work);
}

static int event_mbox_init(struct hpc_device *hdev)
{
	struct device *dev = &hdev->pdev->dev;
	struct mbox_client *cl;
	struct hpc_mbox *mbox = &hdev->event_mbox;

	if (!of_get_property(dev->of_node, "mbox-names", NULL))
		return -EFAULT;

	cl = &mbox->cl;
	cl->dev = dev;
	cl->tx_block = true;
	cl->tx_tout = 1200;
	cl->knows_txdone = false;
	cl->rx_callback = hpc_event_mbox_rx_callback;

	mbox->tx_ch = mbox_request_channel_byname(cl, "event_tx");
	if (IS_ERR(mbox->tx_ch)) {
		hpcerr("event mailbox tx channel request failed\n");
		return PTR_ERR(mbox->tx_ch);
	}

	mbox->rx_ch = mbox_request_channel_byname(cl, "event_rx");
	if (IS_ERR(mbox->rx_ch)) {
		hpcerr("event mailbox rx channel request failed\n");
		mbox_free_channel(mbox->tx_ch);
		return PTR_ERR(mbox->rx_ch);
	}
	return 0;
}

static void event_mbox_deinit(struct hpc_device *hdev)
{
	struct hpc_mbox *mbox = &hdev->event_mbox;

	if (mbox->tx_ch)
		mbox_free_channel(mbox->tx_ch);
	if (mbox->rx_ch)
		mbox_free_channel(mbox->rx_ch);
	mbox->tx_ch = NULL;
	mbox->rx_ch = NULL;
}

static int register_event_notifier(struct hpc_device *hdev, u32 event,
		void *arg, hpc_notifier_cb cb)
{
	struct hpc_notifer_block *nb = NULL, *tmp = NULL;
	struct list_head *head = &g_event_manager.head;

	list_for_each_entry_safe(nb, tmp, head, node) {
		if (nb->event == event) {
			hpcerr("event has been registered\n");
			return -EINVAL;
		}
	}

	nb = devm_kzalloc(&hdev->pdev->dev, sizeof(*nb), GFP_KERNEL);
	if (!nb) {
		hpcerr("alloc hpc notifier block memory failed\n");
		return -ENOMEM;
	}

	nb->arg = arg;
	nb->event = event;
	nb->cb = cb;
	list_add_tail(&nb->node, head);

	return 0;
}

static int unregister_hpc_event_notifier(struct hpc_device *hdev, u32 event)
{
	struct list_head *head = &g_event_manager.head;
	struct hpc_notifer_block *nb = NULL, *tmp = NULL;

	list_for_each_entry_safe(nb, tmp, head, node) {
		if (nb->event == event) {
			list_del(&nb->node);
			devm_kfree(&hdev->pdev->dev, nb);
			return 0;
		}
	}

	hpcerr("hpc notifier block not find\n");
	return -ENODEV;
}

int hpc_event_mbox_init(struct hpc_device *hdev)
{
	return event_mbox_init(hdev);
}

void hpc_event_mbox_deinit(struct hpc_device *hdev)
{
	event_mbox_deinit(hdev);
}

void hpc_event_notify_init(struct hpc_device *hdev)
{
	struct hpc_event_notify_manager *mngr = &g_event_manager;

	INIT_LIST_HEAD(&mngr->head);

	mutex_init(&mngr->mbox_hw_lock);

	mngr->wq = alloc_workqueue("hpc_event_work", WQ_HIGHPRI | WQ_UNBOUND | WQ_MEM_RECLAIM, 0);
	if (!mngr->wq)
		hpcerr("Failed to create hpc event workqueue\n");

	mngr->hdev = hdev;
}

void hpc_event_notify_deinit(struct hpc_device *hdev)
{
	struct hpc_event_notify_manager *mngr = &g_event_manager;

	if (mngr->wq) {
		destroy_workqueue(mngr->wq);
		mngr->wq = NULL;
	}

	mngr->hdev = NULL;
	mutex_destroy(&mngr->mbox_hw_lock);
}

int hpc_event_notifier_register(struct hpc_device *hdev, u32 event,
		void *arg, hpc_notifier_cb cb)
{
	return register_event_notifier(hdev, event, arg, cb);
}
EXPORT_SYMBOL_GPL(hpc_event_notifier_register);

int hpc_event_notifier_unregister(struct hpc_device *hdev, u32 event)
{
	return unregister_hpc_event_notifier(hdev, event);
}
EXPORT_SYMBOL_GPL(hpc_event_notifier_unregister);

int hpc_send_event(struct hpc_device *hdev, struct notifier_send_msg *msg)
{
	struct hpc_mbox *mbox = &hdev->event_mbox;
	int ret;

	if (!g_event_manager.hdev) {
		hpcerr("hpc event notify not initialized\n");
		return -ENODEV;
	}

	if (!msg || !hdev) {
		hpcerr("input argument invalid\n");
		ret = -EFAULT;
		goto out;
	}

	if (!mbox->tx_ch) {
		hpcerr("event mbox tx channel not initialized\n");
		ret = -ENODEV;
		goto out;
	}

	msg->len = sizeof(struct hpc_event_msg) / sizeof(u32);
	mutex_lock(&g_event_manager.mbox_hw_lock);
	ret = mbox_send_message(mbox->tx_ch, (void *)msg);
	mutex_unlock(&g_event_manager.mbox_hw_lock);
	if (ret < 0) {
		hpcerr("send msg failed: %d\n", ret);
		ret = -EFAULT;
		goto out;
	}

	return 0;
out:
	return ret;
}
EXPORT_SYMBOL_GPL(hpc_send_event);

int hpc_send_cancel_event(uint32_t pid)
{
	struct notifier_send_msg msg;
	struct hpc_device *hdev = g_event_manager.hdev;
	int ret;

	if (!hdev) {
		hpcerr("hpc event notify not initialized\n");
		return -ENODEV;
	}

	hdev->cancel_all_flag = false;
	msg.event_msg.type = HE_CANCEL_PID;
	msg.event_msg.msg.cancel.pid = pid;
	ret = hpc_send_event(hdev, &msg);
	if (ret < 0) {
		hpcerr("hpc send event failed: %d\n", ret);
		return ret;
	}

	if (wait_event_timeout(hdev->cancel_all_wait,
							hdev->cancel_all_flag,
							msecs_to_jiffies(5000)) == 0) {
		hpcerr("wait cancel all ack timeout\n");
		return -ETIMEDOUT;
	}

	return 0;
}

int xr_hpc_cancel_pid(uint32_t pid)
{
	return hpc_send_cancel_event(pid);
}
EXPORT_SYMBOL_GPL(xr_hpc_cancel_pid);
