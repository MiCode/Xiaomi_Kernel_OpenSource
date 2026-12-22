/* SPDX-License-Identifier: GPL-2.0-only */
/* Copyright (C) 2022-2023 XiaoMi, Inc.
 */
#ifndef __UFS_XRING_FPGA_H__
#define __UFS_XRING_FPGA_H__

#include <ufs/ufshcd.h>
#include "drivers/ufs/host/ufshcd-pltfrm.h"

#define ESI_NR_IRQS 96
#define ESI_IRQ_TYPE 6

#define UFS_HSS1_CRG_RESET_DERESET_VALUE 0x00100081

void ufs_xring_ufs_subsystem_clk_cfg_platform(struct ufs_hba *hba);
int ufs_xring_platform_ioremap(struct ufs_hba *hba);
int ufs_xring_subsys_reset(struct ufs_hba *hba);
int ufs_host_controller_init(struct ufs_hba *hba);
int ufs_xring_open_hss1_clk(struct ufs_hba *hba);
void ufs_xring_close_hss1_clk(struct ufs_hba *hba);
int ufs_xring_program_div_clk(struct ufs_hba *hba);
void ufs_xring_dump_dbg_regs(struct ufs_hba *hba);
int ufs_subsys_power_off(struct ufs_hba *hba);
int ufs_subsys_power_on(struct ufs_hba *hba);
int xring_ufs_platform_parse_clk(struct ufs_hba *hba);
void ufs_xring_enable_esi(struct ufs_hba *hba);
void ufs_xring_init_pwr_dev_param(struct ufs_xring_host *host,
	struct ufs_host_params *dev_param);
void ufs_set_hs_mode(u32 hs_mode);
void ufs_set_work_mode(u32 work_mode);
int ufs_xring_link_startup_notify(struct ufs_hba *hba,
					enum ufs_notify_change_status status);
static inline void ufs_xring_set_platform_caps(struct ufs_hba *hba) {}
static inline void ufs_pwr_change_ops_pre(struct ufs_hba *hba) {};
static inline void ufs_pwr_change_ops_post(struct ufs_hba *hba) {};
static inline int ufs_dts_config_parse_platform(struct ufs_hba *hba) { return 0; };
#endif
