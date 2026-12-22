// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2012-2015, 2017, 2021, The Linux Foundation. All rights reserved.
 */
#include "../spmi_common.h"


void cleanup_irq(struct spmi_controller_dev *spmi_controller,
				u8 first_irq_id, u8 second_irq_id)
{

	u16 raw_reg = PMIC_LEVEL2_INT_RAW_ADDR(first_irq_id);
	u8 data;

	data = BIT(second_irq_id);
	if (spmi_write_cmd(spmi_controller->controller,
			 SPMI_CMD_EXT_WRITEL, SPMI_SLAVEID, raw_reg, &data, 1))
		dev_err(&spmi_controller->controller->dev,
			"failed to clear irq, first_irq_id = %x,second_irq_id = %x\n",
			first_irq_id, second_irq_id);
}

void periph_interrupt(struct spmi_controller_dev *spmi_controller,
				 u8 first_irq_id, u8 status)
{
	unsigned int irq;
	u8 second_irq_id;
	u8 temp;

	while (status) {
		if ((status & POWER_KEY_RISING_FALLING_EDGE) ==
				POWER_KEY_RISING_FALLING_EDGE)
			status &= ~POWER_KEY_RISING_EDGE;
		second_irq_id = ffs(status) - 1;
		status &= ~BIT(second_irq_id);
		cleanup_irq(spmi_controller, first_irq_id, second_irq_id);
		if (spmi_read_cmd(spmi_controller->controller, SPMI_CMD_EXT_READL,
				SPMI_SLAVEID, PMIC_INTERRUPT_BASE_ADDR, &temp, 1))
			dev_err(&spmi_controller->controller->dev,
				"failed to read level1 int status\n");
		irq = irq_find_mapping(spmi_controller->domain,
					spec_to_hwirq(SPMI_SLAVEID, first_irq_id, second_irq_id));
		if (!irq) {
			dev_err(&spmi_controller->controller->dev, "unmapped irq %d\n", irq);
			continue;
		}
		generic_handle_irq(irq);
	}
}

void pmic_chained_irq(struct irq_desc *desc)
{
	struct spmi_controller_dev *spmi_controller = irq_desc_get_handler_data(desc);
	struct irq_chip *chip = irq_desc_get_chip(desc);
	u8 level1_int_status, level2_int_status, first_irq_id;
	u16 reg;
	int i;

	chained_irq_enter(chip, desc);

	for (i = 0; i < PMIC_LEVEL1_INT_COUNT; i++) {
		reg = PMIC_LEVEL1_INT_STATUS_ADDR(i);
		level1_int_status = 0;
		if (spmi_read_cmd(spmi_controller->controller, SPMI_CMD_EXT_READL,
						SPMI_SLAVEID, reg, &level1_int_status, 1))
			dev_err(&spmi_controller->controller->dev,
					"failed to read level1_int_status,reg = %x\n", reg);
		while (level1_int_status) {
			first_irq_id = ffs(level1_int_status) - 1;
			level1_int_status &= ~BIT(first_irq_id);
			first_irq_id += i * 8;
			reg = PMIC_LEVEL2_INT_STATUS_ADDR(first_irq_id);
			level2_int_status = 0;
			if (spmi_read_cmd(spmi_controller->controller, SPMI_CMD_EXT_READL,
						SPMI_SLAVEID, reg, &level2_int_status, 1))
				dev_err(&spmi_controller->controller->dev,
					"failed to read level2_int_status, reg = %x\n", reg);
			if (level2_int_status)
				periph_interrupt(spmi_controller, first_irq_id, level2_int_status);
		}
	}

	chained_irq_exit(chip, desc);
}

void xr_irq_mask(struct irq_data *d)
{
	struct spmi_controller_dev *spmi_controller = irq_data_get_irq_chip_data(d);
	u8  first_irq_id = hwirq_to_first_irq(d->hwirq);
	u8  second_irq_id = hwirq_to_second_irq(d->hwirq);
	u16 reg;
	u8  data;
	unsigned long flags;

	reg = PMIC_LEVEL2_INT_MASK_ADDR(first_irq_id);
	spin_lock_irqsave(&spmi_controller->irq_lock, flags);
	read_pmic_int_reg(d, reg, &data, 1);
	data |= BIT(second_irq_id);
	write_pmic_int_reg(d, reg, &data, 1);
	spin_unlock_irqrestore(&spmi_controller->irq_lock, flags);
}

void xr_irq_unmask(struct irq_data *d)
{
	struct spmi_controller_dev *spmi_controller = irq_data_get_irq_chip_data(d);
	u8  first_irq_id = hwirq_to_first_irq(d->hwirq);
	u8  second_irq_id = hwirq_to_second_irq(d->hwirq);
	u16 reg;
	u8  data;
	unsigned long flags;

	reg = PMIC_LEVEL2_INT_MASK_ADDR(first_irq_id);
	spin_lock_irqsave(&spmi_controller->irq_lock, flags);
	read_pmic_int_reg(d, reg, &data, 1);
	data &= ~BIT(second_irq_id);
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

	dev_dbg(&spmi_controller->controller->dev, "intspec[0] 0x%x intspec[1] 0x%x intspec[2] 0x%x\n",
		intspec[0], intspec[1], intspec[2]);

	if (irq_domain_get_of_node(d) != spmi_controller->controller->dev.of_node)
		return -EINVAL;
	if (fwspec->param_count != 4)
		return -EINVAL;
	if (intspec[0] > 0xF || intspec[1] > 0xF || intspec[2] > 0x7)
		return -EINVAL;

	*out_hwirq = spec_to_hwirq(intspec[0], intspec[1], intspec[2]);
	*out_type  = intspec[3] & IRQ_TYPE_SENSE_MASK;

	dev_dbg(&spmi_controller->controller->dev, "out_hwirq = %lu\n", *out_hwirq);

	return 0;
}

void pmic_int_init(struct spmi_controller_dev *spmi_controller)
{
	u8 data;
	u16 reg;
	int i;

	for (i = 0; i < PMIC_LEVEL1_INT_COUNT; i++) {
		reg = PMIC_LEVEL1_INT_MASK_ADDR(i);
		data = 0;

		if (spmi_write_cmd(spmi_controller->controller, SPMI_CMD_EXT_WRITEL,
						SPMI_SLAVEID, reg, &data, 1))
			dev_err(&spmi_controller->controller->dev,
				"failed to enable level1_int_mask,reg = %x\n", reg);
	}
}
