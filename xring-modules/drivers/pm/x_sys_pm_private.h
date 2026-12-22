/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */
#ifndef __INCLUDE_X_SYS_PM_PRIVATE_H__
#define __INCLUDE_X_SYS_PM_PRIVATE_H__
#include <dt-bindings/xring/platform-specific/pm/include/sys_pm_plat.h>
#include <dt-bindings/xring/platform-specific/pm/include/sys_pm_comm_plat.h>
#undef pr_fmt
#define pr_fmt(fmt) "[SPM]:" fmt

#define x_sys_pm_print(s, fmt, args ...) \
	do { \
		if (s == NULL) \
			pr_info(fmt, ##args); \
		else \
			seq_printf(s, fmt, ##args); \
	} while (0)

struct power_info {
	char *name;
	unsigned int reg;
	unsigned int bit;
	bool show_reg;
};

void __iomem *sys_pm_get_dfx_base(void);

#define SR_DFX_PHY_BASE         (DFX_MEM_LPCTRL_ADDR + 0x14840)
#define SR_DFX_PHY_SIZE         (0x2800)
#define SR_DFX_VIR_BASE         (sys_pm_get_dfx_base())
#define SR_DFX_FUNC_EXEC        (SR_DFX_VIR_BASE + DDR_SR_FUNC_EXEC_OFFSET)
#define SR_DFX_LOW_PWR          (SR_DFX_VIR_BASE + DDR_SR_SUBSYS_LOW_POWER_OFFSET)
#define SR_DFX_CRIT_TS          (SR_DFX_VIR_BASE + DDR_SR_CRIT_TS_OFFSET)
#define SR_DFX_VOTE_INFO        (SR_DFX_VIR_BASE + DDR_SR_VOTE_INFO_OFFSET)
#define SR_DFX_SYS_STATE_CNT    (SR_DFX_VIR_BASE + DDR_SR_SYS_STATE_CNT_OFFSET)
#define SR_DFX_SW_WAKEUP_CNT    (SR_DFX_VIR_BASE + DDR_SR_SW_WAKEUP_COUNT_OFFSET)
#define SR_DFX_WAKEUP_CNT       (SR_DFX_VIR_BASE + DDR_SR_WAKEUP_COUNT_OFFSET)
#if IS_ENABLED(CONFIG_XRING_SYS_PM_STATE_DFX)
#define SR_DFX_STATE		(SR_DFX_VIR_BASE + DDR_SR_DFX_STATE_OFFSET)
#define SR_DFX_STATE_TIME	(SR_DFX_VIR_BASE + DDR_SR_DFX_STATE_TIME_OFFSET)
#endif

#if IS_ENABLED(CONFIG_XRING_SYS_PM_DFX)
ssize_t pm_show(struct device *dev, struct device_attribute *attr, char *buf);
ssize_t pm_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t count);
void sys_pm_timer_point_start(void *unused, struct device *dev, const char *pm_ops, int event);
void sys_pm_timer_point_end(void *unused, struct device *dev, int error);
#endif

void x_sys_pm_dfx_init(void);
void x_sys_pm_dfx_deinit(void);
void x_sys_pm_dfx_print(void);
u32 sys_pm_wksrc_stat_get(void);
void sys_pm_dfx_record_crit_ts(enum critical_event_e event);
void x_sys_pm_show_wakup_irqs(void);
void sys_pm_print_wakup_irqs(__maybe_unused struct seq_file *s);
void sys_pm_wksrc_set(u64 val);

#endif /* __INCLUDE_X_SYS_PM_PRIVATE_H__ */
