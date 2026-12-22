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
#include <linux/of_address.h>
#include <linux/of_irq.h>
#include <linux/of_device.h>
#include <linux/module.h>
#include <linux/mailbox_controller.h>
#include <linux/cpumask.h>
#include <linux/interrupt.h>
#include <linux/device.h>
#include <linux/err.h>
#include <linux/io.h>
#include <linux/gfp.h>
#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/platform_device.h>

/* Register Bit Definition */

#define IPCM_SR(n)             (0x00 + (n)*0x40)
#define IPCM_DEST(n)           (0x04 + (n)*0x40)
#define IPCM_DCLR(n)           (0x08 + (n)*0x40)
#define IPCM_DSTATUS(n)        (0x0C + (n)*0x40)
#define IPCM_MODE(n)           (0x10 + (n)*0x40)
#define IPCM_MSET(n)           (0x14 + (n)*0x40)
#define IPCM_MCLR(n)           (0x18 + (n)*0x40)
#define IPCM_MSTATUS(n)        (0x1C + (n)*0x40)
#define IPCM_SEND(n)           (0x20 + (n)*0x40)
#define IPCM_DAT(n, i)         (0x24 + (n)*0x40 + (i)*0x4)
#define IPCM_MIS(n)            (0x800 + (n)*0x8)
#define IPCM_RIS(n)            (0x804 + (n)*0x8)
#define IPCM_NDAT(n, i)        (0xA00 + (n)*0x20 + (i)*0x4)
#define IPCM_DATA_NUM(n)       (0xF10 + (n)*0x04)           /* IPCM DATA register number */
#define IPCM_SRC_MID(n)        (0xE00 + (n)*0x04)           /* IPCM source mid register, RO */
#define IPCM_DEST_MID(n)       (0xE80 + (n)*0x04)           /* IPCM destination mid register */
#define IPCM_CFG_STATUS()       0x900                       /* IPCM hardware configuration register, RO */
#define IPCM_SEC_BYPASS_LOW()   0x904                       /* IPCM security enhancement bypass register */
#define IPCM_SEC_BYPASS_HIGH()  0x908                       /* IPCM security enhancement bypass register */
#define IPCM_MID_CFG()          0x90C                       /* IPCM bypass mid cfg 0-3 register */
#define IPCM_SEC_BEST()         0x910                       /* IPCM the best sec mid register */

#define mbox_e(dev, fmt, ...)        \
	dev_err(dev, "[%s][E]: " fmt, __func__, ##__VA_ARGS__)

#define mbox_w(dev, fmt, ...)        \
	dev_warn(dev, "[%s][W]: " fmt, __func__, ##__VA_ARGS__)

#define mbox_i(dev, fmt, ...)        \
	dev_info(dev, "[%s][I]: " fmt, __func__, ##__VA_ARGS__)

#define mbox_d(dev, fmt, ...)        \
	dev_dbg(dev, "[%s][D]: " fmt, __func__, ##__VA_ARGS__)

/* _mch is a pointer of struct hpc_mbox_chan */
#define is_mchan_unused(_mch) \
	(_mch->dst_core_id == 0 && _mch->src_core_id == 0 && _mch->mbox_id == 0)

struct hpc_mbox_chan {
	uint32_t src_core_id;
	uint32_t dst_core_id;
	uint32_t dst_mid;
	uint32_t mbox_id;
	struct hpc_mbox *parent;
};

/* irq descriptor */
struct hpc_mbox_irq_desc {
	int      irq;
	uint32_t irq_hw;    /* each irq correspond a dest core id */
	uint32_t dest;
};

struct hpc_mbox {
	struct platform_device *pdev;
	struct device *dev;

	void __iomem *base;
	struct resource *reg;

	uint32_t chan_num;
	struct hpc_mbox_chan *mchan;
	struct mbox_chan *chan;
	struct mbox_controller controller;

	uint32_t irq_num;
	struct hpc_mbox_irq_desc *irq_desc;
};

static void hpc_read_msg(uint32_t *message, struct hpc_mbox *mbox, int mbox_id)
{
	uint32_t len;
	uint32_t i;
	uint32_t pos = 0;

	len = readl_relaxed(mbox->base + IPCM_DATA_NUM(mbox_id));
	if (len <= 7) {
		for (i = 0; i < len; i++)
			message[pos++] = readl_relaxed(mbox->base + IPCM_DAT(mbox_id, i));

		return;
	}

	for (i = 0; i < 7; i++)
		message[pos++] = readl_relaxed(mbox->base + IPCM_DAT(mbox_id, i));

	for (i = 0; i < len - 7; i++)
		message[pos++] = readl_relaxed(mbox->base + IPCM_NDAT(mbox_id, i));
}

static irqreturn_t hpm_mbox_interrupt(int irq, void *pdev)
{
	struct hpc_mbox *hmbox = pdev;
	struct hpc_mbox_chan *mchan;
	struct mbox_chan *chan;
	uint32_t msg[15];
	uint32_t state;
	uint8_t mbox_id;
	struct hpc_mbox_irq_desc *irq_des = NULL;

	for (int i = 0; i < hmbox->irq_num; i++) {
		if (irq == hmbox->irq_desc[i].irq) {
			irq_des = &hmbox->irq_desc[i];
			break;
		}
	}

	if (irq_des == NULL) {
		mbox_e(hmbox->dev, "internal error, mbox interrupt(%d) is not match\n", irq);
		return IRQ_HANDLED;
	}

	state = readl_relaxed(hmbox->base + IPCM_RIS(irq_des->dest));
	if (!state) {
		mbox_e(hmbox->dev, "interrupt (%d hw %u) isr read a blank state\n", irq, irq_des->irq_hw);
		return IRQ_HANDLED;
	}

	while (state) {
		mbox_id = __ffs(state);
		state &= ~(1 << mbox_id);

		mchan = &hmbox->mchan[mbox_id];
		chan = &hmbox->chan[mbox_id];

		if (is_mchan_unused(mchan)) {
			writel_relaxed(BIT(irq_des->dest), hmbox->base + IPCM_DCLR(mbox_id));
			writel_relaxed(0, hmbox->base + IPCM_SEND(mbox_id));
			mbox_w(hmbox->dev, "unexpected irq(%d hw %u) by mbox %u is cleared", irq, irq_des->irq_hw, mbox_id);
			continue;
		}

		BUG_ON(mchan->mbox_id != mbox_id);

		if (mchan->src_core_id == irq_des->dest) {
			// tx
			writel_relaxed(BIT(mchan->dst_core_id), hmbox->base + IPCM_MCLR(mbox_id));
			writel_relaxed(0, hmbox->base + IPCM_SEND(mbox_id));
			writel_relaxed(0, hmbox->base + IPCM_SR(mbox_id));

			mbox_chan_txdone(chan, 0);
		} else if (mchan->dst_core_id == irq_des->dest) {
			// rx
			hpc_read_msg(msg, hmbox, mbox_id);
			mbox_chan_received_data(chan, (void *)msg);

			writel_relaxed(BIT(irq_des->dest), hmbox->base + IPCM_DCLR(mbox_id));
			writel_relaxed(2, hmbox->base + IPCM_SEND(mbox_id));
		} else {
			mbox_e(hmbox->dev, "internal error, invalid mchan[%u] cfg, xlate or shutdown is unexpected", mbox_id);
		}
	}

	return IRQ_HANDLED;
}

static void mbox_ch_data_cfg(void __iomem *base, uint32_t mbox_id, uint32_t *msg, uint32_t len)
{
	uint32_t i;
	uint32_t *cur = msg;

	writel_relaxed(len, base + IPCM_DATA_NUM(mbox_id));

	if (len <= 7) {
		for (i = 0; i < len; i++)
			writel_relaxed(*cur++, base + IPCM_DAT(mbox_id, i));

		return;
	}

	for (i = 0; i < 7; i++)
		writel_relaxed(*cur++, base + IPCM_DAT(mbox_id, i));

	for (i = 0; i < len - 7; i++)
		writel_relaxed(*cur++, base + IPCM_NDAT(mbox_id, i));
}

static int hpc_mbox_send_data(struct mbox_chan *chan, void *msg)
{
	struct hpc_mbox_chan *mchan;
	struct hpc_mbox *mbox;
	uint32_t *buf = msg;
	uint32_t len = *buf;

	if (len > 15) {
		mbox_e(chan->mbox->dev, "send data num(%u) is invalid\n", len);
		return -EINVAL;
	}

	mchan = chan->con_priv;
	if (mchan == NULL) {
		mbox_e(chan->mbox->dev, "mchan is NULL\n");
		return -EINVAL;
	}
	mbox = mchan->parent;
	if (mbox == NULL) {
		mbox_e(chan->mbox->dev, "mchan->parent is NULL\n");
		return -EINVAL;
	}

	writel_relaxed(BIT(mchan->src_core_id), mbox->base + IPCM_SR(mchan->mbox_id));
	writel_relaxed(mchan->dst_mid, mbox->base + IPCM_DEST_MID(mchan->mbox_id));
	writel_relaxed(BIT(mchan->src_core_id) | BIT(mchan->dst_core_id), mbox->base + IPCM_MSET(mchan->mbox_id));
	writel_relaxed(BIT(mchan->dst_core_id), mbox->base + IPCM_DEST(mchan->mbox_id));
	mbox_ch_data_cfg(mbox->base, mchan->mbox_id, buf + 1, len);
	writel_relaxed(1, mbox->base + IPCM_SEND(mchan->mbox_id));

	return 0;
}

static int hpc_mbox_startup(struct mbox_chan *chan)
{
	return 0;
}

static void hpc_mbox_shutdown(struct mbox_chan *chan)
{
	struct hpc_mbox_chan *mchan = chan->con_priv;

	if (mchan == NULL) {
		mbox_e(chan->mbox->dev, "mchan is NULL\n");
		return;
	}

	mchan->dst_core_id = 0;
	mchan->src_core_id = 0;
	mchan->mbox_id = 0;

	if (mchan->parent)
		mchan->parent = NULL;

	chan->con_priv = NULL;
}

static const struct mbox_chan_ops hpc_mbox_ops = {
	.send_data = hpc_mbox_send_data,
	.startup = hpc_mbox_startup,
	.shutdown = hpc_mbox_shutdown,
};

static struct mbox_chan *hpc_mbox_xlate(
	struct mbox_controller *controller,
	const struct of_phandle_args *spec)
{
	struct hpc_mbox *hmbox = dev_get_drvdata(controller->dev);
	struct hpc_mbox_chan *mchan;
	struct mbox_chan *chan;
	uint32_t mbox_id, dst, src, dst_mid;

	mbox_id  = spec->args[0];
	src      = spec->args[1];
	dst      = spec->args[2];
	dst_mid  = spec->args[3];

	if (mbox_id >= hmbox->chan_num || dst >= hmbox->chan_num || src >= hmbox->chan_num) {
		mbox_e(controller->dev, "Invalid channel idx %d dst core %d src core %d\n", mbox_id, dst, src);
		return ERR_PTR(-EINVAL);
	}

	chan = &hmbox->chan[mbox_id];
	mchan = &hmbox->mchan[mbox_id];

	if (is_mchan_unused(mchan)) {
		mchan->dst_core_id = dst;
		mchan->src_core_id = src;
		mchan->mbox_id = mbox_id;
		mchan->dst_mid = dst_mid;

		mchan->parent = hmbox;
		chan->con_priv = mchan;

		mbox_d(controller->dev, "hpc mbox xlate, mbox %u src core %u dst core %u, dst_mid 0x%X\n",
					mbox_id, src, dst, dst_mid);
		return chan;
	}

	mbox_w(controller->dev, "hpc mbox %u is already used, need shutdown/free\n", mbox_id);
	return ERR_PTR(-EBUSY);
}

static int hpc_mbox_irq_parse(struct device *dev, struct device_node *node, struct hpc_mbox *hmbox)
{
	struct hpc_mbox_irq_desc *irq_desc;
	uint32_t irq_hw, dest;
	int irq, ret;

	ret = of_property_read_u32(node, "irq-num", &hmbox->irq_num);
	if (ret != 0) {
		mbox_e(dev, "irq parse, get irq-num property failed, ret %d\n", ret);
		return ret;
	}
	mbox_i(dev, "parse irq-num %u\n", hmbox->irq_num);

	irq_desc = devm_kcalloc(dev, hmbox->irq_num, sizeof(struct hpc_mbox_irq_desc), GFP_KERNEL);
	if (!irq_desc) {
		mbox_e(dev, "irq parse kcalloc failed\n");
		return -ENOMEM;
	}

	for (int i = 0; i < hmbox->irq_num; i++) {
		/* get the irq number from dtsi */
		irq = platform_get_irq(hmbox->pdev, i);
		if (irq <= 0) {
			mbox_e(dev, "get mbox interrupts failed\n");
			return -EINVAL;
		}

		ret = devm_request_threaded_irq(dev, irq,
				hpm_mbox_interrupt, NULL, 0, dev_name(dev), hmbox);
		if (ret) {
			mbox_e(dev, "Failed to register a mailbox IRQ handler: %d\n", ret);
			return -ENODEV;
		}

		ret = of_property_read_u32_index(node, "irq-dests", i * 2, &irq_hw);
		if (ret) {
			mbox_e(dev, "failed to read hw irq from irq-dests at index %u\n", i);
			return ret;
		}

		ret = of_property_read_u32_index(node, "irq-dests", i * 2 + 1, &dest);
		if (ret) {
			mbox_e(dev, "failed to read dest_core_id from irq-dests at index %u\n", i);
			return ret;
		}

		mbox_i(dev, "register irq %d(hw irq %u), dest_core_id %u", irq, irq_hw, dest);

		irq_set_affinity(irq, cpumask_of(1));

		irq_desc[i].irq = irq;
		irq_desc[i].irq_hw = irq_hw;
		irq_desc[i].dest = dest;
	}

	hmbox->irq_desc = irq_desc;
	return 0;
}

static int hpc_mbox_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct hpc_mbox *hmbox = NULL;
	struct device_node *node = dev->of_node;
	int err;

	mbox_i(dev, "hpc mbox probe!\n");
	hmbox = devm_kzalloc(&pdev->dev, sizeof(*hmbox), GFP_KERNEL);
	if (!hmbox) {
		mbox_e(dev, "hpc mbox zalloc failed\n");
		return -ENOMEM;
	}

	hmbox->dev = dev;
	hmbox->pdev = pdev;
	hmbox->chan_num = 32;
	hmbox->mchan = devm_kcalloc(dev, hmbox->chan_num, sizeof(*hmbox->mchan), GFP_KERNEL);
	if (!hmbox->mchan)
		return -ENOMEM;

	hmbox->chan = devm_kcalloc(dev, hmbox->chan_num, sizeof(*hmbox->chan), GFP_KERNEL);
	if (!hmbox->chan)
		return -ENOMEM;

	hmbox->reg = platform_get_resource(hmbox->pdev, IORESOURCE_MEM, 0);
	if (hmbox->reg == NULL)
		return -EINVAL;

	hmbox->base = devm_ioremap_resource(dev, hmbox->reg);

	err = hpc_mbox_irq_parse(&pdev->dev, node, hmbox);
	if (err) {
		mbox_e(dev, "Failed to parse irq info, %d\n", err);
		return err;
	}

	hmbox->controller.dev = dev;
	hmbox->controller.chans = hmbox->chan;
	hmbox->controller.num_chans = hmbox->chan_num;
	hmbox->controller.ops = &hpc_mbox_ops;
	hmbox->controller.of_xlate = hpc_mbox_xlate;
	hmbox->controller.txdone_irq = true;
	hmbox->controller.txdone_poll = false;

	err = devm_mbox_controller_register(dev, &hmbox->controller);
	if (err) {
		mbox_e(dev, "Failed to register mailbox %d\n", err);
		return err;
	}

	platform_set_drvdata(pdev, hmbox);
	mbox_i(dev, "end\n");

	return 0;
}

#if KERNEL_VERSION(6, 12, 0) > LINUX_VERSION_CODE
static int hpc_mbox_remove(struct platform_device *pdev)
#else
static void hpc_mbox_remove(struct platform_device *pdev)
#endif
{
	mbox_i(&pdev->dev, "hpc mbox remove\n");
	mbox_i(&pdev->dev, "end\n");

#if KERNEL_VERSION(6, 12, 0) > LINUX_VERSION_CODE
	return 0;
#endif
}

static const struct of_device_id hpc_mbox_id_table[] = {
	{ .compatible = "xring,hpc-mbox" },
	{ /* Sentinel */ },
};
MODULE_DEVICE_TABLE(of, hpc_mbox_id_table);

static struct platform_driver hpc_mbox_driver = {
	.probe = hpc_mbox_probe,
	.remove = hpc_mbox_remove,
	.driver = {
		.name = "hpc-mbox",
		.of_match_table = of_match_ptr(hpc_mbox_id_table),
	},
};
module_platform_driver(hpc_mbox_driver);

MODULE_AUTHOR("High Performance Computing Group");
MODULE_DESCRIPTION("HPC Mailbox Driver");
MODULE_LICENSE("GPL v2");
