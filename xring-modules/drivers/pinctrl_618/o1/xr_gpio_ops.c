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

#include "../xr_gpio_ops.h"
#include <linux/gpio/driver.h>
#include "dt-bindings/xring/platform-specific/DW_apb_gpio_header.h"
#include "../pinctrl-xr.h"

#define BITMASK_DATABITS 16
#define BITMASK_OFFSET	 16
#define GPIO_INPUT	 0
#define GPIO_OUTPUT	 1

void _xr_gpio_set_direction(struct dwapb_gpio *dw_gc, unsigned int offset, unsigned int dir)
{
	unsigned int val;

	val = xr_readl_gpio(dw_gc, GPIO_SWPORTA_DDR);
	if (dir == GPIO_INPUT)
		val &= ~BIT(offset);
	else
		val |= BIT(offset);
	xr_writel_gpio(val, dw_gc, GPIO_SWPORTA_DDR);
}

unsigned int _xr_gpio_get_direction(struct dwapb_gpio *dw_gc, unsigned int offset)
{
	unsigned int val;

	val = xr_readl_gpio(dw_gc, GPIO_SWPORTA_DDR);
	return !!(val & BIT(offset));
}

void _xr_gpio_set_val(struct dwapb_gpio *dw_gc, unsigned int offset, unsigned int value)
{
	unsigned int dr_reg = GPIO_SWPORTA_DR0;
	unsigned int mask;
	unsigned int val;

	if (offset >= BITMASK_DATABITS) {
		offset -= BITMASK_DATABITS;
		dr_reg = GPIO_SWPORTA_DR1;
	}

	mask = BIT(offset) << BITMASK_DATABITS;
	val = (!!value) << offset;
	xr_writel_gpio(mask | val, dw_gc, dr_reg);
}

unsigned int _xr_gpio_get_input_val(struct dwapb_gpio *dw_gc, unsigned int offset)
{
	unsigned int val = xr_readl_gpio(dw_gc, GPIO_EXT_PORTA);

	return !!(val & BIT(offset));
}

unsigned int _xr_gpio_get_output_val(struct dwapb_gpio *dw_gc, unsigned int offset)
{
	unsigned int dr_reg = GPIO_SWPORTA_DR0;
	unsigned int val;

	if (offset >= BITMASK_DATABITS) {
		offset -= BITMASK_DATABITS;
		dr_reg = GPIO_SWPORTA_DR1;
	}

	val = xr_readl_gpio(dw_gc, dr_reg);
	return !!(val & BIT(offset));
}

void _xr_gpio_irq_enable(struct dwapb_gpio *dw_gc, unsigned int offset)
{
	unsigned int val;

	val = xr_readl_gpio(dw_gc, GPIO_INTEN);
	val |= BIT(offset);
	xr_writel_gpio(val, dw_gc, GPIO_INTEN);
}

void _xr_gpio_set_internal_mask(struct dwapb_gpio *dw_gc, unsigned int offset,
								unsigned int is_masked)
{
	unsigned int val;

	val = xr_readl_gpio(dw_gc, GPIO_INTMASK);
	if (is_masked)
		val |= BIT(offset);
	else
		val &= ~BIT(offset);
	xr_writel_gpio(val, dw_gc, GPIO_INTMASK);
}

void _xr_gpio_set_debounce(struct dwapb_gpio *dw_gc, unsigned int offset, unsigned int debounce)
{
	unsigned int val_deb;
	unsigned int mask;

	mask = BIT(offset);
	val_deb = xr_readl_gpio(dw_gc, GPIO_DEBOUNCE);
	if (debounce)
		val_deb |= mask;
	else
		val_deb &= ~mask;
	xr_writel_gpio(val_deb, dw_gc, GPIO_DEBOUNCE);
}

void _xr_gpio_irq_ack(struct dwapb_gpio *dw_gc, unsigned int offset)
{
	xr_writel_gpio(BIT(offset), dw_gc, GPIO_PORTA_EOI);
}

void _xr_gpio_irq_set_type(struct dwapb_gpio *dw_gc, unsigned int offset, unsigned int type)
{
	unsigned int inttype_val;
	unsigned int polarity_val;
	unsigned int bothedge_val;

	inttype_val = xr_readl_gpio(dw_gc, GPIO_INTTYPE_LEVEL);
	polarity_val = xr_readl_gpio(dw_gc, GPIO_INT_POLARITY);

	switch (type) {
	case IRQ_TYPE_EDGE_BOTH:
		/* set int_bothedge will ignore level and polarity register */
		bothedge_val = xr_readl_gpio(dw_gc, GPIO_INT_BOTHEDGE);
		break;
	case IRQ_TYPE_EDGE_RISING:
		inttype_val |= BIT(offset);
		polarity_val |= BIT(offset);
		break;
	case IRQ_TYPE_EDGE_FALLING:
		inttype_val |= BIT(offset);
		polarity_val &= ~BIT(offset);
		break;
	case IRQ_TYPE_LEVEL_HIGH:
		inttype_val &= ~BIT(offset);
		polarity_val |= BIT(offset);
		break;
	case IRQ_TYPE_LEVEL_LOW:
		inttype_val &= ~BIT(offset);
		polarity_val &= ~BIT(offset);
		break;
	}

	if (type != IRQ_TYPE_EDGE_BOTH) {
		xr_writel_gpio(inttype_val, dw_gc, GPIO_INTTYPE_LEVEL);
		xr_writel_gpio(polarity_val, dw_gc, GPIO_INT_POLARITY);
		/* disable bothedge to enable the normal interrupt */
		bothedge_val = xr_readl_gpio(dw_gc, GPIO_INT_BOTHEDGE);
		bothedge_val &= ~BIT(offset);
		xr_writel_gpio(bothedge_val, dw_gc, GPIO_INT_BOTHEDGE);
	} else {
		xr_writel_gpio(bothedge_val | BIT(offset), dw_gc, GPIO_INT_BOTHEDGE);
	}
}

unsigned int _xr_gpio_get_interrupt_status(struct dwapb_gpio *dw_gc)
{
	u32 extmask;
	u32 intstat;

	extmask = (readl(dw_gc->extmask_reg) & 0xFFFF);
	extmask |= (readl(dw_gc->extmask_reg + sizeof(u32)) & 0xFFFF) << BITMASK_DATABITS;
	intstat = xr_readl_gpio(dw_gc, GPIO_INTSTATUS);

	return intstat & (~extmask);
}
