// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2012-2015, 2017, 2021, The Linux Foundation. All rights reserved.
 */
#include <linux/bitmap.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/version.h>
#include <dt-bindings/xring/platform-specific/mntn/mdr_public_if.h>
#include "spmi_common.h"

static int spmi_controller_wait_for_done(struct device *dev,
					struct spmi_controller_dev *ctrl_dev,
					void __iomem *base, u8 sid, u16 addr)
{
	u32 timeout = SPMI_CONTROLLER_TIMEOUT_US / SPMI_CONTROLLER_WAIT_DONE_US;
	u32 status, offset;

	offset = SPMI_CHANNEL_OFFSET * ctrl_dev->channel + SPMI_APB_SPMI_CMD_BASE_ADDR;
	do {
		status = readl(base + offset);

		if (!(status & SPMI_APB_TRANS_FAIL) && !(status & SPMI_APB_TRANS_DONE)) {
			udelay(SPMI_CONTROLLER_WAIT_DONE_US);
		} else if (!(status & SPMI_APB_TRANS_FAIL) && (status & SPMI_APB_TRANS_DONE)) {
			status = readl(base + offset);
			if ((status & SPMI_APB_TRANS_FAIL) && !(status & SPMI_APB_TRANS_DONE))
				break;
			else if (!(status & SPMI_APB_TRANS_FAIL) && !(status & SPMI_APB_TRANS_DONE))
				return 0;
		} else if ((status & SPMI_APB_TRANS_FAIL) && !(status & SPMI_APB_TRANS_DONE)) {
			status = readl(base + offset);
			break;
		} else if ((status & SPMI_APB_TRANS_FAIL) && (status & SPMI_APB_TRANS_DONE))
			break;

	} while (--timeout);
	if (timeout) {
		dev_err(dev, "%s: transaction failed (0x%x)\n", __func__, status);
		return -EIO;
	}
	dev_err(dev, "%s: timeout, status 0x%x\n", __func__, status);
	return -ETIMEDOUT;
}

void write_pmic_int_reg(struct irq_data *d, u16 reg, void *buf,
				size_t len)
{
	struct spmi_controller_dev *spmi_controller = irq_data_get_irq_chip_data(d);
	u8 sid = hwirq_to_sid(d->hwirq);

	if (spmi_write_cmd(spmi_controller->controller,
					 SPMI_CMD_EXT_WRITEL, sid, reg, buf, len))
		dev_err(&spmi_controller->controller->dev, "failed irqchip transaction on %x\n",
				    d->irq);
}

void read_pmic_int_reg(struct irq_data *d, u16 reg, void *buf, size_t len)
{
	struct spmi_controller_dev *spmi_controller = irq_data_get_irq_chip_data(d);
	u8 sid = hwirq_to_sid(d->hwirq);

	if (spmi_read_cmd(spmi_controller->controller,
					SPMI_CMD_EXT_READL, sid, reg, buf, len))
		dev_err(&spmi_controller->controller->dev, "failed irqchip transaction on %x\n",
				    d->irq);
}

int spmi_read_cmd(struct spmi_controller *ctrl,
			 u8 opc, u8 slave_id, u16 slave_addr, u8 *__buf, size_t bc)
{
	struct spmi_controller_dev *spmi_controller = dev_get_drvdata(&ctrl->dev);
	u32 chnl_ofst = SPMI_CHANNEL_OFFSET * spmi_controller->channel;
	unsigned long flags;
	u8 *buf = __buf;
	u32 cmd, data;
	int rc;
	u8 op_code, i;

	if (spmi_controller->spmi_stub)
		return 0;

	if (bc > SPMI_CONTROLLER_MAX_TRANS_BYTES) {
		dev_err(&ctrl->dev,
			"spmi_controller supports 1..%d bytes per trans, but:%zu requested\n",
			SPMI_CONTROLLER_MAX_TRANS_BYTES, bc);
		return  -EINVAL;
	}

	if (opc == SPMI_CMD_EXT_READ || opc == SPMI_CMD_EXT_READL)
		op_code = opc | (bc - 1);
	else if (opc == SPMI_CMD_READ)
		op_code = opc | (slave_addr & 0x1F);
	else {
		dev_err(&ctrl->dev, "invalid read cmd 0x%x\n", opc);
		return -EINVAL;
	}

	cmd = SPMI_APB_SPMI_CMD_EN |
		 ((slave_id & 0xf) << SPMI_APB_SPMI_CMD_SLAVEID_OFFSET)	|
		 ((slave_addr & 0xffff)  << SPMI_APB_SPMI_CMD_SLAVE_ADDR_OFFSET) |
		 (op_code << SPMI_APB_SPMI_CMD_TYPE_OFFSET);


	spin_lock_irqsave(&spmi_controller->lock, flags);

	writel(cmd, spmi_controller->base + chnl_ofst + SPMI_APB_SPMI_CMD_BASE_ADDR);

	rc = spmi_controller_wait_for_done(&ctrl->dev, spmi_controller,
					   spmi_controller->base, slave_id, slave_addr);
	if (rc)
		goto done;

	for (i = 0; bc > i * SPMI_PER_DATAREG_BYTE; i++) {
		data = readl(spmi_controller->base + chnl_ofst +
			     SPMI_APB_SPMI_RDATA0_BASE_ADDR +
			     i * SPMI_PER_DATAREG_BYTE);

		if ((bc - i * SPMI_PER_DATAREG_BYTE) >> 2) { /* multi byte cnt */
			memcpy(buf, &data, sizeof(data));
			buf += sizeof(data);
		} else {
			memcpy(buf, &data, bc % SPMI_PER_DATAREG_BYTE);
			buf += (bc % SPMI_PER_DATAREG_BYTE);
		}
	}

done:
	spin_unlock_irqrestore(&spmi_controller->lock, flags);
	if (rc)
		dev_err(&ctrl->dev,
			"spmi read wait timeout op:0x%x slave_id:%d slave_addr:0x%x bc:%zu\n",
			opc, slave_id, slave_addr, bc);
	else
		dev_dbg(&ctrl->dev, "%s: id:%d slave_addr:0x%x, read value: %*ph\n",
			__func__, slave_id, slave_addr, (int)bc, __buf);

	return rc;
}

int spmi_write_cmd(struct spmi_controller *ctrl,
			  u8 opc, u8 slave_id, u16 slave_addr, const u8 *__buf, size_t bc)
{
	struct spmi_controller_dev *spmi_controller = dev_get_drvdata(&ctrl->dev);
	u32 chnl_ofst = SPMI_CHANNEL_OFFSET * spmi_controller->channel;
	const u8 *buf = __buf;
	unsigned long flags;
	u32 cmd, data;
	int rc;
	u8 op_code, i;

	if (spmi_controller->spmi_stub)
		return 0;

	if (bc > SPMI_CONTROLLER_MAX_TRANS_BYTES) {
		dev_err(&ctrl->dev,
			"spmi_controller supports 1..%d bytes per trans, but:%zu requested\n",
			SPMI_CONTROLLER_MAX_TRANS_BYTES, bc);
		return  -EINVAL;
	}

	if (opc == SPMI_CMD_EXT_WRITE || opc == SPMI_CMD_EXT_WRITEL)
		op_code = opc | (bc - 1);
	else if (opc == SPMI_CMD_WRITE)
		op_code = opc | (slave_addr & 0x1F);
	else if (opc == SPMI_CMD_ZERO_WRITE)
		op_code = opc | (buf[0] & 0x7F);
	else {
		dev_err(&ctrl->dev, "invalid write cmd 0x%x\n", opc);
		return -EINVAL;
	}

	cmd = SPMI_APB_SPMI_CMD_EN |
		 ((slave_id & 0xf) << SPMI_APB_SPMI_CMD_SLAVEID_OFFSET)	|
		 ((slave_addr & 0xffff)  << SPMI_APB_SPMI_CMD_SLAVE_ADDR_OFFSET) |
		 (op_code << SPMI_APB_SPMI_CMD_TYPE_OFFSET);

	if (slave_addr == PMIC_REBOOT_REASON_ADDR && bc > 0 && __buf[0] == 0) {
		dev_warn(&ctrl->dev,
			"WARNING: Write 0 to PMIC_REBOOT_REASON_ADDR(0x%x), slave_id:%d\n",
			slave_addr, slave_id);
		dump_stack();
	}

	/* Write data to FIFOs */
	spin_lock_irqsave(&spmi_controller->lock, flags);

	for (i = 0; bc > i * SPMI_PER_DATAREG_BYTE; i++) {
		data = 0;
		if ((bc - i * SPMI_PER_DATAREG_BYTE) >> 2) { /* multi byte cnt */
			memcpy(&data, buf, sizeof(data));
			buf += sizeof(data);
		} else {
			memcpy(&data, buf, bc % SPMI_PER_DATAREG_BYTE);
			buf += (bc % SPMI_PER_DATAREG_BYTE);
		}

		writel(data,
		       spmi_controller->base + chnl_ofst +
		       SPMI_APB_SPMI_WDATA0_BASE_ADDR +
		       SPMI_PER_DATAREG_BYTE * i);
	}

	/* Start the transaction */
	writel(cmd, spmi_controller->base + chnl_ofst + SPMI_APB_SPMI_CMD_BASE_ADDR);

	rc = spmi_controller_wait_for_done(&ctrl->dev, spmi_controller,
					   spmi_controller->base, slave_id,
					   slave_addr);
	spin_unlock_irqrestore(&spmi_controller->lock, flags);

	if (rc)
		dev_err(&ctrl->dev, "spmi write wait timeout op:0x%x slave_id:%d slave_addr:0x%x bc:%zu\n",
			opc, slave_id, slave_addr, bc);
	else
		dev_dbg(&ctrl->dev, "%s: id:%d slave_addr:0x%x, wrote value: %*ph\n",
			__func__, slave_id, slave_addr, (int)bc, __buf);

	return rc;
}


static struct irq_chip pmic_irqchip = {
	.name		= "xr_pmic_spmi",
	.irq_mask	= xr_irq_mask,
	.irq_unmask	= xr_irq_unmask,
	.irq_disable = xr_irq_mask,
	.irq_enable  = xr_irq_unmask,
	.flags       = IRQCHIP_SKIP_SET_WAKE,
};


static void xr_irq_domain_map(struct spmi_controller_dev *spmi_controller,
				   struct irq_domain *domain, unsigned int virq,
				   irq_hw_number_t hwirq, unsigned int type)
{
	irq_flow_handler_t handler;

	dev_dbg(&spmi_controller->controller->dev, "virq = %u, hwirq = %lu, type = %u\n",
		virq, hwirq, type);

	handler = handle_level_irq;

	irq_domain_set_info(domain, virq, hwirq, &pmic_irqchip, spmi_controller,
			    handler, NULL, NULL);
}

static int xr_irq_domain_alloc(struct irq_domain *domain,
				    unsigned int virq, unsigned int nr_irqs,
				    void *data)
{
	struct spmi_controller_dev *spmi_controller = domain->host_data;
	struct irq_fwspec *fwspec = data;
	irq_hw_number_t hwirq;
	unsigned int type;
	int ret, i;

	ret = xr_irq_domain_translate(domain, fwspec, &hwirq, &type);
	if (ret)
		return ret;

	for (i = 0; i < nr_irqs; i++)
		xr_irq_domain_map(spmi_controller, domain, virq + i, hwirq + i,
				       type);

	return 0;
}

static const struct irq_domain_ops pmic_irq_domain_ops = {
	.alloc = xr_irq_domain_alloc,
	.free = irq_domain_free_irqs_common,
	.translate = xr_irq_domain_translate,
};

static int xr_spmi_probe(struct platform_device *pdev)
{
	struct spmi_controller_dev *spmi_controller;
	struct spmi_controller *ctrl;
	struct resource *res;
	int ret;

	ctrl = spmi_controller_alloc(&pdev->dev, sizeof(*spmi_controller));
	if (!ctrl) {
		dev_err(&pdev->dev, "can not allocate spmi_controller data\n");
		return -ENOMEM;
	}
	spmi_controller = spmi_controller_get_drvdata(ctrl);
	spmi_controller->controller = ctrl;

	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (!res) {
		dev_err(&pdev->dev, "can not get resource!\n");
		ret = -EINVAL;
		goto err_put_ctrl;
	}
	spmi_controller->base = devm_ioremap(&pdev->dev, res->start,
					     resource_size(res));
	if (!spmi_controller->base) {
		dev_err(&pdev->dev, "can not remap base addr!\n");
		ret = -EADDRNOTAVAIL;
		goto err_put_ctrl;
	}

	spmi_controller->irq = platform_get_irq(pdev, 0);
	if (spmi_controller->irq < 0) {
		ret = spmi_controller->irq;
		goto err_put_ctrl;
	}

	ret = of_property_read_u32(pdev->dev.of_node, "spmi-channel", &spmi_controller->channel);
	if (ret) {
		dev_err(&pdev->dev, "can not get channel\n");
		ret = -ENODEV;
		goto err_put_ctrl;
	}
	spmi_controller->spmi_stub = of_property_read_bool(pdev->dev.of_node, "xr_spmi_stub");
	dev_err(&pdev->dev, "spmi_stub=%d\n", spmi_controller->spmi_stub);

	platform_set_drvdata(pdev, ctrl);
	spin_lock_init(&spmi_controller->lock);
	spin_lock_init(&spmi_controller->irq_lock);
	ctrl->read_cmd = spmi_read_cmd;
	ctrl->write_cmd = spmi_write_cmd;

	spmi_controller->domain = irq_domain_add_tree(pdev->dev.of_node,
					 &pmic_irq_domain_ops, spmi_controller);
	if (!spmi_controller->domain) {
		dev_err(&pdev->dev, "unable to create irq_domain\n");
		ret = -ENOMEM;
		goto err_put_ctrl;
	}

	irq_set_chained_handler_and_data(spmi_controller->irq, pmic_chained_irq,
					spmi_controller);
	ret = spmi_controller_add(ctrl);
	if (ret)
		goto err_domain_remove;

	pmic_int_init(spmi_controller);

	return 0;

err_domain_remove:
	irq_set_chained_handler_and_data(spmi_controller->irq, NULL, NULL);
	irq_domain_remove(spmi_controller->domain);
err_put_ctrl:
	spmi_controller_put(ctrl);
	return ret;
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
static int xr_spmi_remove(struct platform_device *pdev)
#else
static void xr_spmi_remove(struct platform_device *pdev)
#endif
{
	struct spmi_controller *ctrl = platform_get_drvdata(pdev);
	struct spmi_controller_dev *spmi_controller = spmi_controller_get_drvdata(ctrl);

	spmi_controller_remove(ctrl);
	irq_set_chained_handler_and_data(spmi_controller->irq, NULL, NULL);
	irq_domain_remove(spmi_controller->domain);
	spmi_controller_put(ctrl);
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
	return 0;
#endif
}

static const struct of_device_id xr_spmi_controller_match_table[] = {
	{ .compatible = "xring,spmi-controller", },
	{},
};
MODULE_DEVICE_TABLE(of, xr_spmi_controller_match_table);

static struct platform_driver xr_spmi_controller_driver = {
	.probe		= xr_spmi_probe,
	.remove		= xr_spmi_remove,
	.driver		= {
		.name	= "xr_spmi_controller",
		.of_match_table = xr_spmi_controller_match_table,
	},
};
module_platform_driver(xr_spmi_controller_driver);

MODULE_LICENSE("GPL v2");
MODULE_ALIAS("platform:spmi_controller");
