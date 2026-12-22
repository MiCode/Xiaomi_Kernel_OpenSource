/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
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

#ifndef __XR_GPIO_OPS_H__
#define __XR_GPIO_OPS_H__

#include "pinctrl-xr.h"

void _xr_gpio_set_direction(struct dwapb_gpio *dw_gc, unsigned int offset, unsigned int dir);
unsigned int _xr_gpio_get_direction(struct dwapb_gpio *dw_gc, unsigned int offset);
void _xr_gpio_set_val(struct dwapb_gpio *dw_gc, unsigned int offset, unsigned int value);
unsigned int _xr_gpio_get_input_val(struct dwapb_gpio *dw_gc, unsigned int offset);
unsigned int _xr_gpio_get_output_val(struct dwapb_gpio *dw_gc, unsigned int offset);
void _xr_gpio_irq_enable(struct dwapb_gpio *dw_gc, unsigned int offset);
void _xr_gpio_set_internal_mask(struct dwapb_gpio *dw_gc, unsigned int offset, unsigned int is_masked);
void _xr_gpio_set_debounce(struct dwapb_gpio *dw_gc, unsigned int offset, unsigned int debounce);
void _xr_gpio_irq_ack(struct dwapb_gpio *dw_gc, unsigned int offset);
void _xr_gpio_irq_set_type(struct dwapb_gpio *dw_gc, unsigned int offset, unsigned int type);
unsigned int _xr_gpio_get_interrupt_status(struct dwapb_gpio *dw_gc);

#endif
