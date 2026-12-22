/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef __SHUB_BOOT_PREPARE_H__
#define __SHUB_BOOT_PREPARE_H__

#include <dt-bindings/xring/platform-specific/sensorhub_dts.h>
#include <linux/debugfs.h>
#include <linux/notifier.h>

#define SH_REGS_NAME_SH_NMI       ("sh_soft_nmi")
#define SH_REGS_NAME_DFX_DOT      ("sh_dfx_dot")
#define SH_REGS_NAME_AOC_ON       ("sh_aoc_on")
#define SH_REGS_NAME_DFX_DUMP     ("sh_dfx_dump")
#define SH_REGS_NAME_SH_STATUS    ("sh_status")
#define SH_REGS_NAME_SH_WD        ("sh_wd_reg")

enum sh_chip_index {
	SHUB_CHIP_INDEX_NONE = 0,
	SHUB_CHIP_INDEX_O1 = 1,
	SHUB_CHIP_INDEX_O3 = 2
};

struct sh_bsp_dts *shub_get_bsp_dts(void);
struct sh_app_dts *shub_get_app_dts(void);
bool is_shub_boot_done(void);
bool is_shub_dts_enable(void);
uint32_t get_shub_regs_addr(const char *propname);
enum sh_chip_index shub_get_chip_index(void);
int sh_boot_state_notifier_register(struct notifier_block *nb);
int sh_boot_state_notifier_unregister(struct notifier_block *nb);
int sh_boot_state_notifier_call_chain(unsigned long value);
struct device_node *get_dsi_panel_node(void);
#endif /* __SHUB_BOOT_PREPARE_H__ */
