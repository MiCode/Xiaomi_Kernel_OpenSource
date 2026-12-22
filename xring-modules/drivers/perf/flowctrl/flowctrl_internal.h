/* SPDX-License-Identifier: GPL-2.0-only
 *
 * Copyright (C) 2025 XiaoMi, Inc.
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
#ifndef __XRING_SYS_FLOWCTRL_INTERVAL__
#define __XRING_SYS_FLOWCTRL_INTERVAL__

#include <linux/io.h>
#include <linux/kernel.h>
// general operate reg api
// cal bit mask
#define BITS_MASK(start_bit, end_bit)       \
	(((BIT((end_bit - start_bit + 1))) - 1) << (start_bit))
#define FLOWCTRL_REG_WRITE(base_addr, offset, val)  flowctrl_reg_write(base_addr, offset, val)
#define FLOWCTRL_REG_READ(base_add, offset)  flowctrl_reg_read(base_add, offset)
#define FLOWCTRL_REG_BIT_WRITE(base_addr, offset, val, start_bit, end_bit) \
	flowctrl_reg_bit_write(base_addr, offset, val, start_bit, end_bit)

void xr_flowctrl_init(struct platform_device *pdev);
void xr_flowctrl_uninit(void);
void xring_flowctrl_center_cfg(void);

static inline void flowctrl_reg_write(const void *base_addr, const u32 offset, const u32 val)
{
	void *addr = NULL;

	addr = (void *)base_addr + offset;
	writel(val, addr);
}


static inline u32 flowctrl_reg_read(const void *base_addr, const u32 offset)
{
	u32 val = 0;

	val = readl(base_addr + offset);
	return val;
}


static inline void flowctrl_reg_bit_write(const void *base_addr, u32 offset, u32 val, u32 start_bit, u32 end_bit)
{
	u32 mask = BITS_MASK(start_bit, end_bit);
	u32 new_cfg_val = (val << start_bit) & mask;
	u32 reg_val = 0;

	reg_val = readl(base_addr + offset);

	reg_val &= ~mask;
	// set new val
	reg_val |= new_cfg_val;
	writel(reg_val, (void *)base_addr + offset);
}

#endif
