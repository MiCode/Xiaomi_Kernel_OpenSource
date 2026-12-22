// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023 XiaoMi, Inc.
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

#define pr_fmt(fmt)            "[shub_firq]:" fmt

#include <linux/bitops.h>
#include <linux/clk.h>
#include <linux/debugfs.h>
#include <linux/delay.h>
#include <linux/err.h>
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/pm.h>
#include <linux/version.h>
#include <linux/workqueue.h>
#include <linux/devm-helpers.h>
#include <asm/io.h>
#include "firq_private.h"
#include <soc/xring/sensorhub/shub_boot_prepare.h>

void __iomem *shem_base;
static struct firq_dev_s *g_firq_dev_s;

static irqreturn_t firq_recv_data_isr(int irq, void *devid)
{
	struct firq_chan_s *firq_recv_channel = (struct firq_chan_s *)devid;
	bool ret;

	struct firq_shmem_block_s *firq_shm = firq_recv_channel->firq_shmem_block;

	if (firq_shm->write_seq_num != firq_shm->read_seq_num + 1)
		pr_warn("data loss! read_seq_num = %d, write_seq_num = %d",
				firq_shm->read_seq_num, firq_shm->write_seq_num);

	firq_shm->read_seq_num += 1;
	firq_recv_channel->data_len = firq_shm->data_len;
	firq_recv_channel->data_addr = firq_shm->data_addr;

	firq_intr_clear(g_firq_dev_s->base, g_firq_dev_s->firq_trigger_reg, firq_recv_channel->channel);

	if (firq_recv_channel->irq_callback != NULL)
		firq_recv_channel->irq_callback(firq_recv_channel->data_addr, firq_recv_channel->data_len);

	if (firq_recv_channel->recv_callback != NULL) {
		ret = queue_work(g_firq_dev_s->wq, &firq_recv_channel->work);
		if (ret == false)
			pr_debug("work was already on a queue\n");
	}
	pr_debug("firq wakeup irq=%d call!\n", irq);
	return IRQ_HANDLED;
}

static int firq_dev_chans_init(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct device_node *node = dev->of_node;
	int ret;

	g_firq_dev_s = devm_kzalloc(dev, sizeof(*g_firq_dev_s), GFP_KERNEL);
	if (!g_firq_dev_s)
		return -ENOMEM;

	ret = of_property_read_u32(node, "firq_channel", &g_firq_dev_s->channel_num);
	if (ret) {
		pr_err("unable to get firq_channel\n");
		return ret;
	}

	ret = of_property_read_u32(node, "reg_trigger", &g_firq_dev_s->firq_trigger_reg);
	if (ret) {
		pr_err("unable to find reg_trigger\n");
		return ret;
	}

	g_firq_dev_s->base = devm_platform_ioremap_resource(pdev, 0);
	if (IS_ERR(g_firq_dev_s->base))
		return PTR_ERR(g_firq_dev_s->base);

	g_firq_dev_s->wq = create_workqueue("firq_rx_wq");
	if (!g_firq_dev_s->wq) {
		pr_err("create firq_rx_wq failed\n");
		return -ENOMEM;
	}

	g_firq_dev_s->devs = NULL;
	return 0;
}

static void firq_wakeup_disable(struct platform_device *pdev)
{
	int irq;

	for (int chan = 0; chan < g_firq_dev_s->channel_num; chan++) {
		irq = platform_get_irq_optional(pdev, chan);
		if (irq > 0)
			disable_irq_wake(irq);
	}
}

static int firq_dev_init(struct platform_device *pdev)
{
	int ret = 0;
	int irq;
	struct device *dev = &pdev->dev;
	struct device_node *node = dev->of_node;
	u32 recv_shmem_addr;
	u32 recv_shmem_size;
	struct firq_chan_s *firq_recv_channel;

	firq_recv_channel = devm_kcalloc(dev, g_firq_dev_s->channel_num, sizeof(*firq_recv_channel), GFP_KERNEL);
	if (!firq_recv_channel)
		return -ENOMEM;

	ret = of_property_read_u32(node, "recv_shmem_addr", &recv_shmem_addr);
	if (ret) {
		pr_err("unable to get recv_shmem_addr\n");
		return ret;
	}

	ret = of_property_read_u32(node, "recv_shmem_size", &recv_shmem_size);
	if (ret) {
		pr_err("unable to get recv_shmem_size\n");
		return ret;
	}

	shem_base = devm_ioremap(dev, recv_shmem_addr, recv_shmem_size);
	if (IS_ERR(shem_base)) {
		pr_err("unable to ioremap recv_shmem_addr\n");
		return -EINVAL;
	}

	g_firq_dev_s->devs = firq_recv_channel;

	int num_succ = 0;

	for (int chan = 0; chan < g_firq_dev_s->channel_num; chan++) {
		firq_recv_channel[chan].channel = chan;
		firq_recv_channel[chan].firq_shmem_block = (struct firq_shmem_block_s *)(shem_base + FIRQ_SHMEM_SIZE * chan);
		firq_recv_channel[chan].firq_shmem_block->read_seq_num = 0;
		irq = platform_get_irq_optional(pdev, chan);
		if (irq > 0) {
			ret = devm_request_irq(dev, irq, firq_recv_data_isr,
				0, "firq_isr", &firq_recv_channel[chan]);
			if (ret) {
				pr_err("request irq[%d] err:%d chan:%d\n", irq, ret, chan);
				continue;
			}

			ret = enable_irq_wake(irq);
			if (ret) {
				pr_err("set wake irq[%d] err:%d chan:%d\n", irq, ret, chan);
				continue;
			}

			INIT_WORK(&firq_recv_channel[chan].work, firq_recv_message_worker);
			num_succ++;
		} else {
			pr_err("platform get irq:%d err chan:%d\n", irq, chan);
			continue;
		}
	}
	pr_warn("firq wakeup irq init ok num=%d max_num=%d!\n", num_succ, g_firq_dev_s->channel_num);
	if (num_succ == 0 && (g_firq_dev_s->channel_num > 0))
		ret = -EFAULT;
	else
		ret = 0;

	return ret;
}

int firq_sh_recv_cb_register(int chan, firq_recv_callback_t recv_callback)
{
	int ret;

	ret = firq_cb_register(g_firq_dev_s, chan, recv_callback);
	if (ret) {
		pr_err("firq register failed!\n");
		return ret;
	}

	return 0;
}
EXPORT_SYMBOL(firq_sh_recv_cb_register);

int firq_sh_recv_cb_unregister(int chan)
{
	int ret;

	ret = firq_cb_unregister(g_firq_dev_s, chan);
	if (ret) {
		pr_err("firq unregister failed!\n");
		return ret;
	}

	return 0;
}
EXPORT_SYMBOL(firq_sh_recv_cb_unregister);

int firq_sh_irq_cb_register(int chan, firq_irq_callback_t irq_callback)
{
	if (chan < 0 || chan >= g_firq_dev_s->channel_num) {
		pr_err("chan number[%d] is invalid\n", chan);
		return -ERANGE;
	}

	if (irq_callback == NULL) {
		pr_err("irq_callback is null\n");
		return -EINVAL;
	}

	if (g_firq_dev_s->devs[chan].irq_callback != NULL)
		pr_info("This channel[%d] has already registered irq callback function\n", chan);

	g_firq_dev_s->devs[chan].irq_callback = irq_callback;

	return 0;

}
EXPORT_SYMBOL(firq_sh_irq_cb_register);

int firq_sh_irq_cb_unregister(int chan)
{
	if (chan < 0 || chan >= g_firq_dev_s->channel_num) {
		pr_err("chan number[%d] is invalid\n", chan);
		return -ERANGE;
	}

	g_firq_dev_s->devs[chan].irq_callback = NULL;
	return 0;
}
EXPORT_SYMBOL(firq_sh_irq_cb_unregister);

static int firq_drv_probe(struct platform_device *pdev)
{
	int ret;

	if (!is_shub_dts_enable()) {
		pr_err("firq: sensorhub dts not okay\n");
		return -EOPNOTSUPP;
	}

	ret = firq_dev_chans_init(pdev);
	if (ret) {
		pr_err("firq_dev_chans_init failed!\n");
		return ret;
	}

	ret = firq_dev_init(pdev);
	if (ret) {
		pr_err("firq_dev_init failed!\n");
		goto err_out;
	}

	pr_info("firq probe done!\n");
	return 0;

err_out:
	destroy_workqueue(g_firq_dev_s->wq);
	pr_err("firq probe failed!\n");
	return ret;
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
static int firq_drv_remove(struct platform_device *pdev)
#else
static void firq_drv_remove(struct platform_device *pdev)
#endif
{
	firq_wakeup_disable(pdev);
	destroy_workqueue(g_firq_dev_s->wq);
	g_firq_dev_s = NULL;
	pr_info("firq removed!\n");
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
	return 0;
#endif
}

static const struct of_device_id firq_of_match[] = {
	{ .compatible = "xring,firq_sh2ap" },
	{ },
};
MODULE_DEVICE_TABLE(of, firq_of_match);

static struct platform_driver firq_sh_driver = {
	.probe = firq_drv_probe,
	.remove = firq_drv_remove,
	.driver = {
		.name = "firq_sh",
		.of_match_table =
		of_match_ptr(firq_of_match),
	},
};
module_platform_driver(firq_sh_driver);

MODULE_DESCRIPTION("FIRQ sh to ap driver");
MODULE_AUTHOR("X-Ring technologies Inc");
MODULE_LICENSE("GPL v2");
