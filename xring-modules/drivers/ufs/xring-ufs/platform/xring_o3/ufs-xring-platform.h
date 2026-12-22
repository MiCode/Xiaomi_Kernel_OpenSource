/* SPDX-License-Identifier: GPL-2.0-only */
/* Copyright (C) 2024-2025 XiaoMi, Inc.
 */
#ifndef __UFS_XRING_F3_PLATFORM_H__
#define __UFS_XRING_F3_PLATFORM_H__

#include <ufs_sys_ctrl.h>
#include "drivers/ufs/host/ufshcd-pltfrm.h"

#define ESI_NR_IRQS 192
#define ESI_IRQ_TYPE 6

#define UFS_SYS_CTRL_UFS_FPGA_FPGA_BLOCK_SEL_OVRD_EN_SHIFT                  4
#define UFS_SYS_CTRL_UFS_FPGA_FPGA_BLOCK_SEL_OVRD_EN_MASK                   0x00000010 /* RW, 1 bit */
#define UFS_SYS_CTRL_UFS_FPGA_FPGA_BLOCK_SEL_SHIFT                          5
#define UFS_SYS_CTRL_UFS_FPGA_FPGA_BLOCK_SEL_MASK                           0x000000e0 /* RW, 3 bit */

#define F3_UFS_CLK_DIV_READY (HSS1_CRG_CLKST3_DIV_DONE_CLK_HSS1_NOC_CFG_MASK |\
			   HSS1_CRG_CLKST3_DIV_DONE_CLK_UFS_CORE_MASK |\
			   HSS1_CRG_CLKST3_DIV_DONE_CLK_UFS_MPHY_CFG_MASK)

#define F3_UFS_MEM_SD_READY_MASK (SYS_CTRL_MEM_LPSTATUS_USEC_UFS_MEM_SD_ACK_MASK |\
			   SYS_CTRL_MEM_LPSTATUS_USEC_UFS_MEM_DS_ACK_MASK |\
			   SYS_CTRL_MEM_LPSTATUS_USEC_UFS_MPHY_CMU_MEM_DS_ACK_MASK)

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
void ufs_xring_set_platform_caps(struct ufs_hba *hba);
int ufs_xring_clk_scale_notify(struct ufs_hba *hba, bool scale_up,
		unsigned long target_freq, enum ufs_notify_change_status status);
void ufs_xring_init_pwr_dev_param(struct ufs_xring_host *host,
	struct ufs_host_params *dev_param);
void ufs_set_hs_mode(u32 hs_mode);
void ufs_set_work_mode(u32 work_mode);
int ufs_xring_link_startup_notify(struct ufs_hba *hba,
					enum ufs_notify_change_status status);
void ufs_pwr_change_ops_pre(struct ufs_hba *hba);
void ufs_pwr_change_ops_post(struct ufs_hba *hba);
int ufs_dts_config_parse_platform(struct ufs_hba *hba);
void ufs_xring_event_notify(struct ufs_hba *hba,
				 enum ufs_event_type evt, void *data);
#if IS_ENABLED(CONFIG_DEVFREQ_GOV_SIMPLE_ONDEMAND)
void ufs_xring_config_scaling_param(struct ufs_hba *hba,
				struct devfreq_dev_profile *p,
				struct devfreq_simple_ondemand_data *d);
#else
static inline void ufs_xring_config_scaling_param(struct ufs_hba *hba,
				struct devfreq_dev_profile *p,
				struct devfreq_simple_ondemand_data *d)
{
}
#endif
#endif
