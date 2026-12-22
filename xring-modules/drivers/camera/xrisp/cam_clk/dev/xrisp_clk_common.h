/* SPDX-License-Identifier: GPL-2.0 */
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

#ifndef XR_CLK_COMON
#define XR_CLK_COMON

#include <linux/io.h>
#include <linux/platform_device.h>

// #define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "xrisp_clk", __func__, __LINE__

#define xrisp_clkerr(fmt, ...)                                                       \
	pr_err("[XRISP_DRV][%14s] %s(%d): " fmt, "xrisp_clk", __func__, __LINE__, ##__VA_ARGS__)

#define xrisp_clkwarn(fmt, ...)                                                      \
	pr_warn("[XRISP_DRV][%14s] %s(%d): " fmt, "xrisp_clk", __func__, __LINE__, ##__VA_ARGS__)

#define xrisp_clkinfo(fmt, ...)                                                      \
	pr_info("[XRISP_DRV][%14s] %s(%d): " fmt, "xrisp_clk", __func__, __LINE__, ##__VA_ARGS__)

#ifdef XRISP_CLK_R_W_DEBUG
static inline uint32_t xrisp_clkread(void __iomem *addr)
{
	uint32_t ret = readl(addr);

	xrisp_clkerr("R: addr 0x%x  data 0x%x\n", addr, ret);
	return ret;
}

static inline void xrisp_clkwrite(uint32_t data, void __iomem *addr)
{
	xrisp_clkerr("W: addr 0x%x  data 0x%x\n", addr, data);
	writel(data, addr);
}
#else
static inline uint32_t xrisp_clkread(void __iomem *addr)
{
	return readl(addr);
}

static inline void xrisp_clkwrite(uint32_t data, void __iomem *addr)
{
	writel(data, addr);
}
#endif

spinlock_t *get_xrisp_clk_lock(void);

struct clk_hw_onecell_data **xrisp_clk_hw_data_get(void);
struct clk_hw *xrisp_clk_hw_get(unsigned int clk_id);
void xrisp_unregister_hw_clocks(struct clk_hw *hws[], unsigned int count);


void __iomem *get_xrisp_clk_base(unsigned int id);
int xrisp_crg_base_address_init(struct platform_device *pdev, unsigned long type);

#endif /* XR_CLK_COMON */
