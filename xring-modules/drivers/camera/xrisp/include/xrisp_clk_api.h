/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef XRISP_CLK_API_H
#define XRISP_CLK_API_H

int xrisp_crg_clk_enable_init_rate(int rate_index);
int xrisp_crg_clk_set_rate(int rate_index);
void xrisp_crg_clk_disable(void);
void xrisp_crg_clk_deinit(void);
int xrisp_mcu_clk_enable_init_rate(int rate_index);
int xrisp_mcu_clk_set_rate(int rate_index);
void xrisp_mcu_clk_disable(void);
void xrisp_mcu_clk_deinit(void);
int xrisp_peri_clk_enable_init_rate(int clk_id);
void xrisp_peri_clk_disable(int clk_id);

#endif
