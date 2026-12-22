// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2012-2015, 2017, 2021, The Linux Foundation. All rights reserved.
 */
#include "spmi_controller.h"
#include "../spmi_common.h"

static struct pmic_lvl3_irq_map lvl3_irq_map[] = {
	{.lvl2_num = OTP_LVL2_NUM,    .lvl2_status_reg = NO_LVL2_INT_STATUS_ADDR,    .lvl1_base = OTP_LVL1_INT_BASE_ADDR},
	{.lvl2_num = AUXADC_LVL2_NUM, .lvl2_status_reg = NO_LVL2_INT_STATUS_ADDR,    .lvl1_base = AUXADC_LVL1_INT_BASE_ADDR},
	{.lvl2_num = COUL1_LVL2_NUM,  .lvl2_status_reg = NO_LVL2_INT_STATUS_ADDR,    .lvl1_base = COUL1_LVL1_INT_BASE_ADDR},
	{.lvl2_num = COUL2_LVL2_NUM,  .lvl2_status_reg = NO_LVL2_INT_STATUS_ADDR,    .lvl1_base = COUL2_LVL1_INT_BASE_ADDR},
	{.lvl2_num = VR_LVL2_NUM,     .lvl2_status_reg = VR_LVL2_INT_STATUS_ADDR,    .lvl1_base = VR_LVL1_INT_BASE_ADDR},
	{.lvl2_num = PCTRL_LVL2_NUM,  .lvl2_status_reg = PCTRL_LVL2_INT_STATUS_ADDR, .lvl1_base = PCTRL_LVL1_INT_BASE_ADDR},
	{.lvl2_num = RTC_LVL2_NUM,    .lvl2_status_reg = NO_LVL2_INT_STATUS_ADDR,    .lvl1_base = RTC_LVL1_INT_BASE_ADDR},
	{.lvl2_num = SPMI_LVL2_NUM,   .lvl2_status_reg = SPMI_LVL2_INT_STATUS_ADDR,  .lvl1_base = SPMI_LVL1_INT_BASE_ADDR},
};

static void handle_lvl1_irq(struct spmi_controller_dev *spmi_dev,
		u8 lvl3_irq_id, u8 lvl2_irq_id)
{
	struct spmi_controller *spmi_controller = spmi_dev->controller;
	struct device *dev = &spmi_controller->dev;
	unsigned int virq;
	irq_hw_number_t hwirq;
	u16 lvl1_reg_base;
	u16 lvl1_status_reg;
	u16 lvl1_raw_reg;
	u32 lvl1_status_val;
	u8 lvl1_irq_id;
	u32 reg_val;
	u32 rdback_raw_stat;
	int ret;

	/* get first_irq_id */
	lvl1_reg_base = lvl3_irq_map[lvl3_irq_id].lvl1_base;
	lvl1_status_reg = MPMIC_LVL1_INT_STATUS(lvl1_reg_base, lvl2_irq_id);
	lvl1_raw_reg = MPMIC_LVL1_INT_RAW(lvl1_reg_base, lvl2_irq_id);
	lvl1_status_val = 0;

	ret = spmi_read_cmd(spmi_controller, SPMI_CMD_EXT_READL, SPMI_SLAVEID,
			lvl1_status_reg, (u8 *)&lvl1_status_val, 1);
	if (ret) {
		dev_err(dev, "read lvl1 status reg:0x%x failed(%d)\n",
				lvl1_status_reg, ret);
		return;
	}

	/* handle lvl1 irq */
	while (lvl1_status_val) {
		lvl1_irq_id = ffs(lvl1_status_val) - 1;
		lvl1_status_val &= ~BIT(lvl1_irq_id);

		/* clean irq */
		reg_val = BIT(lvl1_irq_id);
		ret = spmi_write_cmd(spmi_controller, SPMI_CMD_EXT_WRITEL,
				SPMI_SLAVEID, lvl1_raw_reg, (u8 *)&reg_val, 1);
		if (ret) {
			dev_err(dev, "clear irq[%d:%d:%d] reg=0x%x failed(%d)\n",
					lvl3_irq_id, lvl2_irq_id, lvl1_irq_id, lvl1_raw_reg, ret);
			continue;
		}
		/* read any reg, wait intr cleared */
		ret = spmi_read_cmd(spmi_controller, SPMI_CMD_EXT_READL, SPMI_SLAVEID,
				lvl1_raw_reg, (u8 *)&rdback_raw_stat, 1);
		if (ret)
			dev_err(dev, "failed to read level1 int raw status\n");

		/* find virq */
		hwirq = spec_to_hwirq(SPMI_SLAVEID, lvl1_irq_id, lvl2_irq_id, lvl3_irq_id);
		virq = irq_find_mapping(spmi_dev->domain, hwirq);
		if (!virq) {
			dev_err(dev, "unmapped virq:%d, hwirq[%d:%d:%d]\n",
					virq, lvl3_irq_id, lvl2_irq_id, lvl1_irq_id);
			continue;
		}

		dev_dbg(dev, "handle virq:%d, hwirq[%d:%d:%d], int_raw_stat=0x%x\n",
				virq, lvl3_irq_id, lvl2_irq_id, lvl1_irq_id, rdback_raw_stat);

		/* handle virq */
		generic_handle_irq(virq);
	}
}

static void handle_lvl2_irq(struct spmi_controller_dev *spmi_dev, u8 lvl3_irq_id)
{
	struct spmi_controller *spmi_controller = spmi_dev->controller;
	u16 lvl2_num;
	u16 lvl2_status_reg;
	u32 lvl2_status_read = 0;
	u16 lvl2_status_val = 0;
	u8 lvl2_reg_len = 1;
	u8 lvl2_irq_id;
	int ret;

	lvl2_status_reg = lvl3_irq_map[lvl3_irq_id].lvl2_status_reg;
	if (lvl2_status_reg == NO_LVL2_INT_STATUS_ADDR) {
		/* no lvl2 status reg, process lv1 irq */
		handle_lvl1_irq(spmi_dev, lvl3_irq_id, 0);
	} else {
		lvl2_num = lvl3_irq_map[lvl3_irq_id].lvl2_num;
		if (lvl2_num > 8)
			lvl2_reg_len = 2;

		ret = spmi_read_cmd(spmi_controller, SPMI_CMD_EXT_READL, SPMI_SLAVEID,
				lvl2_status_reg, (u8 *)&lvl2_status_read, lvl2_reg_len);
		if (ret) {
			dev_err(&spmi_controller->dev,
					"read lvl2 irq stat reg:0x%x failed(%d)\n",
					lvl2_status_reg, ret);
			return;
		}
		lvl2_status_val = (u16)lvl2_status_read;
		for (lvl2_irq_id = 0; lvl2_irq_id < lvl2_num; lvl2_irq_id++) {
			if (lvl2_status_val & BIT(lvl2_irq_id))
				handle_lvl1_irq(spmi_dev, lvl3_irq_id, lvl2_irq_id);
		}
	}
}

void pmic_chained_irq(struct irq_desc *desc)
{
	struct spmi_controller_dev *spmi_dev = irq_desc_get_handler_data(desc);
	struct spmi_controller *spmi_controller = spmi_dev->controller;
	struct irq_chip *chip = irq_desc_get_chip(desc);
	u32 level3_int_status = 0;
	u8 lvl3_irq_id;
	int ret;

	chained_irq_enter(chip, desc);
	ret = spmi_read_cmd(spmi_controller, SPMI_CMD_EXT_READL, SPMI_SLAVEID,
			PMIC_LVL3_INT_STATUS, (u8 *)&level3_int_status, 1);
	if (ret) {
		dev_err(&spmi_controller->dev, "read lvl3 irq stat failed(%d)\n", ret);
		goto out;
	}

	for (lvl3_irq_id = 0; lvl3_irq_id < 8; lvl3_irq_id++) {
		if (level3_int_status & BIT(lvl3_irq_id))
			handle_lvl2_irq(spmi_dev, lvl3_irq_id);
	}

out:
	chained_irq_exit(chip, desc);
}

void xr_irq_mask(struct irq_data *d)
{
	struct spmi_controller_dev *spmi_controller = irq_data_get_irq_chip_data(d);
	u32 hwirq = d->hwirq;
	u16 reg;
	u16 lvl1_reg;
	u32 data = 0;
	unsigned long flags;
	u8  first_irq_id = hwirq_to_first_irq(hwirq);
	u8  second_irq_id = hwirq_to_second_irq(hwirq);
	u8  third_irq_id = hwirq_to_third_irq(hwirq);

	lvl1_reg = lvl3_irq_map[third_irq_id].lvl1_base;
	reg = MPMIC_LVL1_INT_MASK(lvl1_reg, second_irq_id);

	spin_lock_irqsave(&spmi_controller->irq_lock, flags);
	read_pmic_int_reg(d, reg, &data, 1);
	data |= BIT(first_irq_id);
	write_pmic_int_reg(d, reg, &data, 1);
	spin_unlock_irqrestore(&spmi_controller->irq_lock, flags);
}

void xr_irq_unmask(struct irq_data *d)
{
	struct spmi_controller_dev *spmi_controller = irq_data_get_irq_chip_data(d);
	u16 reg;
	u16 lvl1_reg;
	u32 data = 0;
	unsigned long flags;
	u32 hwirq = d->hwirq;
	u8  first_irq_id = hwirq_to_first_irq(hwirq);
	u8  second_irq_id = hwirq_to_second_irq(hwirq);
	u8  third_irq_id = hwirq_to_third_irq(hwirq);

	lvl1_reg = lvl3_irq_map[third_irq_id].lvl1_base;
	reg = MPMIC_LVL1_INT_MASK(lvl1_reg, second_irq_id);
	spin_lock_irqsave(&spmi_controller->irq_lock, flags);
	read_pmic_int_reg(d, reg, &data, 1);
	data &= ~BIT(first_irq_id);
	write_pmic_int_reg(d, reg, &data, 1);
	spin_unlock_irqrestore(&spmi_controller->irq_lock, flags);
}

int xr_irq_domain_translate(struct irq_domain *d,
	struct irq_fwspec *fwspec,
	unsigned long *out_hwirq,
	unsigned int *out_type)
{
	struct spmi_controller_dev *spmi_controller = d->host_data;
	u32 *intspec = fwspec->param;

	dev_dbg(&spmi_controller->controller->dev, "intspec[0] 0x%x intspec[1] 0x%x intspec[2] 0x%x intspec[3] 0x%x\n",
	intspec[0], intspec[1], intspec[2], intspec[3]);

	if (irq_domain_get_of_node(d) != spmi_controller->controller->dev.of_node)
		return -EINVAL;

	if (fwspec->param_count != 5)
		return -EINVAL;

	if (intspec[0] > 0xF || intspec[1] > 0xF || intspec[2] > 0xF || intspec[3] > 0x7)
		return -EINVAL;

	*out_hwirq = spec_to_hwirq(intspec[0], intspec[1], intspec[2], intspec[3]);
	*out_type  = intspec[4] & IRQ_TYPE_SENSE_MASK;

	dev_dbg(&spmi_controller->controller->dev, "out_hwirq = %lu\n", *out_hwirq);

	return 0;
}


void pmic_int_init(struct spmi_controller_dev *spmi_controller)
{

}
