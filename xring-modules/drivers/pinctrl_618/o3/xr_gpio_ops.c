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
#include "../pinctrl-xr.h"
#include "dt-bindings/xring/platform-specific/gpio_apbif.h"

#define BITMASK_DATABITS 16
#define BITMASK_OFFSET	 16

void _xr_gpio_set_direction(struct dwapb_gpio *dw_gc, unsigned int offset, unsigned int dir)
{
	unsigned int ddr_reg = GPIO_APBIF_GPIO_SWPORTA_DDR_L;
	unsigned int mask;

	if (offset >= BITMASK_DATABITS) {
		offset -= BITMASK_DATABITS;
		ddr_reg = GPIO_APBIF_GPIO_SWPORTA_DDR_H;
	}

	mask = BIT(offset) << BITMASK_DATABITS;
	xr_writel_gpio(mask | (dir << offset), dw_gc, ddr_reg);
}

unsigned int _xr_gpio_get_direction(struct dwapb_gpio *dw_gc, unsigned int offset)
{
	unsigned int ddr_reg = GPIO_APBIF_GPIO_SWPORTA_DDR_L;
	unsigned int val;

	if (offset >= BITMASK_DATABITS) {
		offset -= BITMASK_DATABITS;
		ddr_reg = GPIO_APBIF_GPIO_SWPORTA_DDR_H;
	}
	val = xr_readl_gpio(dw_gc, ddr_reg);
	return !!(val & BIT(offset));
}

void _xr_gpio_set_val(struct dwapb_gpio *dw_gc, unsigned int offset, unsigned int value)
{
	unsigned int dr_reg = GPIO_APBIF_GPIO_SWPORTA_DR_L;
	unsigned int mask;
	unsigned int val;

	if (offset >= BITMASK_DATABITS) {
		offset -= BITMASK_DATABITS;
		dr_reg = GPIO_APBIF_GPIO_SWPORTA_DR_H;
	}

	mask = BIT(offset) << BITMASK_DATABITS;
	val = (!!value) << offset;
	xr_writel_gpio(mask | val, dw_gc, dr_reg);
}

unsigned int _xr_gpio_get_input_val(struct dwapb_gpio *dw_gc, unsigned int offset)
{
	unsigned int val = xr_readl_gpio(dw_gc, GPIO_APBIF_GPIO_EXT_PORTA);

	return !!(val & BIT(offset));
}

unsigned int _xr_gpio_get_output_val(struct dwapb_gpio *dw_gc, unsigned int offset)
{
	unsigned int dr_reg = GPIO_APBIF_GPIO_SWPORTA_DR_L;
	unsigned int val;

	if (offset >= BITMASK_DATABITS) {
		offset -= BITMASK_DATABITS;
		dr_reg = GPIO_APBIF_GPIO_SWPORTA_DR_H;
	}

	val = xr_readl_gpio(dw_gc, dr_reg);
	return !!(val & BIT(offset));
}

void _xr_gpio_set_internal_mask(struct dwapb_gpio *dw_gc, unsigned int offset,
								unsigned int is_masked)
{
	unsigned int intmask_reg = GPIO_APBIF_GPIO_INTMASK_L;
	unsigned int val;
	unsigned int mask;

	if (offset >= BITMASK_DATABITS) {
		offset -= BITMASK_DATABITS;
		intmask_reg = GPIO_APBIF_GPIO_INTMASK_H;
	}

	mask = BIT(offset) << BITMASK_DATABITS;
	val = (!!is_masked) << offset;

	xr_writel_gpio(mask | val, dw_gc, intmask_reg);
}

void _xr_gpio_irq_enable(struct dwapb_gpio *dw_gc, unsigned int offset)
{
	unsigned int inten_reg = GPIO_APBIF_GPIO_INTEN_L;
	unsigned int ls_sync_val = BIT(GPIO_APBIF_GPIO_LS_SYNC_GPIO_LS_SYNC_SHIFT);
	unsigned int ls_sync_mask = BIT(GPIO_APBIF_GPIO_LS_SYNC_GPIO_LS_SYNC_SHIFT) << BITMASK_OFFSET;
	unsigned int val;
	unsigned int mask;

	if (offset >= BITMASK_DATABITS) {
		offset -= BITMASK_DATABITS;
		inten_reg = GPIO_APBIF_GPIO_INTEN_H;
	}

	mask = BIT(offset) << BITMASK_DATABITS;
	val = BIT(offset);

	// Enable LS_SYNC first. Level-sensitive interrupt will be synchronied to pclk_intr.
	xr_writel_gpio(ls_sync_mask | ls_sync_val, dw_gc, GPIO_APBIF_GPIO_LS_SYNC);
	xr_writel_gpio(mask | val, dw_gc, inten_reg);
}

void _xr_gpio_set_debounce(struct dwapb_gpio *dw_gc, unsigned int offset, unsigned int debounce)
{
	unsigned int db_reg = GPIO_APBIF_GPIO_DEBOUNCE_L;
	unsigned int mask;
	unsigned int val;

	if (offset >= BITMASK_DATABITS) {
		offset -= BITMASK_DATABITS;
		db_reg = GPIO_APBIF_GPIO_DEBOUNCE_H;
	}

	mask = BIT(offset) << BITMASK_DATABITS;
	val = (!!debounce) << offset;

	xr_writel_gpio(mask | val, dw_gc, db_reg);
}

void _xr_gpio_irq_ack(struct dwapb_gpio *dw_gc, unsigned int offset)
{
	xr_writel_gpio(BIT(offset), dw_gc, GPIO_APBIF_GPIO_PORTA_EOI);
}

void _xr_gpio_irq_set_type(struct dwapb_gpio *dw_gc, unsigned int offset, unsigned int type)
{
	unsigned int inttype_reg = GPIO_APBIF_GPIO_INTTYPE_LEVEL_L;
	unsigned int polarity_reg = GPIO_APBIF_GPIO_INT_POLARITY_L;
	unsigned int bothedge_reg = GPIO_APBIF_GPIO_INT_BOTHEDGE_L;
	unsigned int inttype_val;
	unsigned int polarity_val;
	unsigned int bothedge_val;
	unsigned int mask;

	if (offset >= BITMASK_DATABITS) {
		offset -= BITMASK_DATABITS;
		inttype_reg = GPIO_APBIF_GPIO_INTTYPE_LEVEL_H;
		polarity_reg = GPIO_APBIF_GPIO_INT_POLARITY_H;
		bothedge_reg = GPIO_APBIF_GPIO_INT_BOTHEDGE_H;
	}

	mask = BIT(offset) << BITMASK_DATABITS;

	switch (type) {
	case IRQ_TYPE_EDGE_BOTH:
		/* set int_bothedge will ignore level and polarity register */
		bothedge_val = BIT(offset);
		break;
	case IRQ_TYPE_EDGE_RISING:
		inttype_val = BIT(offset);
		polarity_val = BIT(offset);
		break;
	case IRQ_TYPE_EDGE_FALLING:
		inttype_val = BIT(offset);
		polarity_val = 0;
		break;
	case IRQ_TYPE_LEVEL_HIGH:
		inttype_val = 0;
		polarity_val = BIT(offset);
		break;
	case IRQ_TYPE_LEVEL_LOW:
		inttype_val = 0;
		polarity_val = 0;
		break;
	}

	if (type != IRQ_TYPE_EDGE_BOTH) {
		xr_writel_gpio(mask | inttype_val, dw_gc, inttype_reg);
		xr_writel_gpio(mask | polarity_val, dw_gc, polarity_reg);
		/* disable bothedge to enable the normal interrupt */
		xr_writel_gpio(mask, dw_gc, bothedge_reg);
	} else {
		xr_writel_gpio(mask | bothedge_val, dw_gc, bothedge_reg);
	}
}

unsigned int _xr_gpio_get_interrupt_status(struct dwapb_gpio *dw_gc)
{
	return readl(dw_gc->intstat_reg);
}
