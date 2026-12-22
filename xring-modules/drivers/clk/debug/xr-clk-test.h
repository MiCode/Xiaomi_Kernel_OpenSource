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

#ifndef __XR_CLK_TEST_H__
#define __XR_CLK_TEST_H__

#include <linux/clk-provider.h>

#define SHOW_CURRENT_SOURCE  0
#define SHOW_ALL_SOURCE      1

/* Clock Types */
#define CLOCK_FIXED          0
#define CLOCK_FIXED_FACTOR   1
#define CLOCK_PLL            2
#define CLOCK_MUX            3
#define CLOCK_DIV            4
#define CLOCK_GATE           5
#define CLOCK_SCGATE         6
#define CLOCK_PMU            7
#define CLOCK_DVFS           8
#define CLOCK_DVFS_GT        9
#define CLOCK_FASTDFS        10
#define MAX_CLOCK_TYPE       11

struct clk_type_info {
	const char *name;
	int type;
};

struct media_bus {
	char *clk_name;
	unsigned long rate[10];
};

struct clk_check {
	char *clk_name;
	unsigned long rate[10];
	unsigned long exp_rate[10];
	unsigned int rate_num;
};

struct dvfs_check {
	char *clk_name;
	unsigned long rate[10];
	unsigned long exp_rate[10];
	unsigned int exp_dvs_val[10];
	unsigned int exp_pmu_val[10];
	unsigned int dev_id;
	unsigned int dvs_cfg[10];
	unsigned int rate_num;
	unsigned int bus_num;
	struct media_bus *bus_cfg;
};

struct clk_traverse {
	unsigned int crg_id;
	struct clk_check *check_list;
	struct dvfs_check *dvfs_list;
	unsigned int check_num;
};

#if IS_ENABLED(CONFIG_XRING_CLK_DEBUG)
void xr_clock_type_record(const char *name, unsigned int clk_type);
int clk_find_path(struct clk_hw *hw, int show_source);
unsigned int xr_clk_traverse_test(void);
void xr_clock_type_free(void);
struct clk_type_info *clk_get_type(struct clk_hw *hw);
struct clk_traverse *get_clk_traverse_group(void);
unsigned int get_clk_traverse_group_num(void);
unsigned int xr_autotest_dvfs_test(void);
struct clk_traverse *get_clk_dvfs_group(void);
unsigned int get_clk_dvfs_group_num(void);
#else
static inline void xr_clock_type_record(const char *name, unsigned int clk_type) { return; }
static inline int clk_find_path(struct clk_hw *hw, int show_source) { return 0; }
static inline unsigned int xr_clk_traverse_test(void) { return 0; }
static inline void xr_clock_type_free(void) { return; }
static inline struct clk_type_info *clk_get_type(struct clk_hw *hw) { return NULL; }
static inline struct clk_traverse *get_clk_traverse_group(void) { return NULL; }
static inline unsigned int get_clk_traverse_group_num(void) { return 0; }
static inline unsigned int xr_autotest_dvfs_test(void) { return 0; }
static inline struct clk_traverse *get_clk_dvfs_group(void) { return NULL; }
static inline unsigned int get_clk_dvfs_group_num(void) { return 0; }
#endif

int dvs_vote_check(unsigned int dev_id, uint8_t data, uint8_t exp_val);
#endif /* __XR_CLK_TEST_H__ */
