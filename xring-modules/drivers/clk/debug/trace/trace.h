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
#include <linux/clk-provider.h>

#if IS_ENABLED(CONFIG_XRING_CLK_TRACE)
void clk_trace_init(void);
int clk_rate_trace_register(struct clk *clk, struct notifier_block *cnb);
void clk_rate_trace_unregister(struct clk *clk, struct notifier_block *cnb);
int clk_disable_trace_record(struct clk_hw *hw);
int clk_enable_trace_record(struct clk_hw *hw);
#else
static inline void clk_trace_init(void) { return; }
static inline int clk_rate_trace_register(struct clk *clk, struct notifier_block *cnb) { return 0; }
static inline void clk_rate_trace_unregister(struct clk *clk, struct notifier_block *cnb) { return; }
static inline int clk_disable_trace_record(struct clk_hw *hw) { return 0; }
static inline int clk_enable_trace_record(struct clk_hw *hw) { return 0; }
#endif

#if IS_ENABLED(CONFIG_XRING_DVFS_TRACE)
void trace_record_dvfs_done(const char *voter_name,
					  bool is_low_temp, u32 cur_volt, u32 target_volt,
					  int16_t dvs_offset, u32 dvs_state);
#else
static inline void trace_record_dvfs_done(const char *voter_name,
					  bool is_low_temp, u32 cur_volt, u32 target_volt,
					  int16_t dvs_offset, u32 dvs_state) { return; }
#endif
