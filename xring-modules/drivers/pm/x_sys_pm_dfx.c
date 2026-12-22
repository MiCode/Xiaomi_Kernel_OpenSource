// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */
#include <linux/kernel.h>
#include <linux/irq.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/of.h>
#include <linux/suspend.h>
#include <linux/errno.h>
#include <linux/pm.h>
#include <linux/cpu_pm.h>
#include <linux/debugfs.h>
#include <linux/interrupt.h>
#include <linux/fs.h>
#include <asm/io.h>
#include <dt-bindings/xring/platform-specific/fcm_acpu_address_map.h>
#include <dt-bindings/xring/platform-specific/pm/include/sys_pm_plat.h>
#include <dt-bindings/xring/platform-specific/sys_ctrl.h>
#include <dt-bindings/xring/platform-specific/ipc_cmds_lpctrl_ap.h>
#include <dt-bindings/xring/platform-specific/ipc_tags_lpctrl_ap.h>
#include <dt-bindings/xring/platform-specific/ipc_resource.h>
#include <dt-bindings/xring/platform-specific/lpis_actrl.h>
#include <dt-bindings/xring/platform-specific/lms_crg.h>
#include <dt-bindings/xring/platform-specific/peri_crg.h>
#include <dt-bindings/xring/platform-specific/cpu_crg.h>
#include <dt-bindings/xring/platform-specific/npu_crg.h>
#include <dt-bindings/xring/platform-specific/gpu_subchip_crg.h>
#include <soc/xring/pm_comm.h>
#include <soc/xring/xr_timestamp.h>
#include <soc/xring/ipc/xr_ipc_prot.h>
#include <soc/xring/xr_timestamp.h>
#include "x_sys_pm_private.h"

#define CREATE_DBGFS_NODE(dir, name, perms, data, ops) do { \
	struct dentry *dbg_file = debugfs_create_file(name, perms, dir, data, &ops); \
	if (IS_ERR_OR_NULL(dbg_file)) { \
		pr_err("Failed to create %s: %ld\n", name, PTR_ERR(dbg_file)); \
	} \
} while (0)

#define RTC_CCVR (0x0)
#define RTC_CMR  (0x4)
#define RTC_CCR  (0xC)
#define RTC_EOI  (0x18)
#define RTC_MASK (BIT(1))
#define RTC_IE   (BIT(0))
#define RTC_FREQ (1)
#define SYS_PM_IPC_DEBUG (0)

#define SYS_PM_APSR_DISABLE 0

#define UINT16_MAX (0xFFFF)
#define SEC2COUNT(sec) ((u32)sec * RTC_FREQ)
#define NS_TO_US(ns) ((ns) / 1000)

#define PM_TIMER_THRESHOLD_DEFAULT_US    5000
#define PM_TIMER_THRESHOLD_MAX_US        10000000

static bool g_rtc_wakeup;
static void __iomem *g_rtc_base;
static u64 pm_timer_threshold_us = PM_TIMER_THRESHOLD_DEFAULT_US;

static const char *const g_state_label[SYS_STATE_MAX] = {
#define X(ENUM, STR) STR,
	SYS_STATES
#undef X
};

static const char *const g_voter_label[SYS_STATE_VOTER_MAX] = {
#define X(ENUM, STR) STR,
	SYS_STATE_VOTERS
#undef X
};

static const char *const g_funcs_label[SR_FUNC_MAX] = {
#define X(ENUM, STR) STR,
	SR_EXEC_FUNCS
#undef X
};

static const char *const g_sw_voter_label[SW_WAKEUP_VOTER_MAX] = {
#define X(ENUM, STR) STR,
	SW_WAKEUP_VOTERS
#undef X
};

static const char *const g_crit_event_label[CRIT_EVENT_MAX] = {
#define X(ENUM, STR) STR,
	CRITICAL_EVENTS
#undef X
};

#if IS_ENABLED(CONFIG_XRING_SYS_PM_DFX_F1_POWER)
static const char *const g_wakeup_state_label[WAKEUP_INDEX_MAX] = {
#define X(ENUM, STR) STR,
	WAKEUP_INDEXS
#undef X
};
#elif IS_ENABLED(CONFIG_XRING_SYS_PM_DFX_F3_POWER)
static const char *const g_wakeup_state_label[WAKEUP_STATES_MAX] = {
#define X(ENUM, STR) STR,
	WAKEUP_STATES
#undef X
};
#endif

static const char *const g_wakeup_master_label[WAKEUP_MASTER_MAX] = {
#define X(ENUM, STR) STR,
	WAKEUP_MASTERS
#undef X
};

static const char *const g_wakeup_source_label[WAKEUP_SRC_MAX] = {
#define X(ENUM, STR) STR,
	WAKEUP_SOURCES
#undef X
};

static const char *const g_subsys_lp_label[SUBSYS_MAX] = {
#define X(ENUM, STR) STR,
	SUBSYS_ID
#undef X
};

#define PD_INFO_REG(pd_name, pd_reg, pd_bit) \
{ \
	.name = pd_name,\
	.reg = pd_reg,\
	.bit = pd_bit,\
}

#define CLKST_INFO_REG(clk_name, clk_reg) \
{ \
	.name = clk_name,\
	.reg = clk_reg,\
	.show_reg = true,\
}

#if IS_ENABLED(CONFIG_XRING_SYS_PM_DFX_F1_POWER)
static struct power_info g_power_info[] = {
	PD_INFO_REG(PD1_NAME, PD1_REG, PD1_BIT),
	PD_INFO_REG(PD2_NAME, PD2_REG, PD2_BIT),
	PD_INFO_REG(PD3_NAME, PD3_REG, PD3_BIT),
	PD_INFO_REG(PD4_NAME, PD4_REG, PD4_BIT),
	PD_INFO_REG(PD5_NAME, PD5_REG, PD5_BIT),
	PD_INFO_REG(PD6_NAME, PD6_REG, PD6_BIT),
	PD_INFO_REG(PD7_NAME, PD7_REG, PD7_BIT),
	PD_INFO_REG(PD8_NAME, PD8_REG, PD8_BIT),
	PD_INFO_REG(PD9_NAME, PD9_REG, PD9_BIT),
	PD_INFO_REG(PD10_NAME, PD10_REG, PD10_BIT),
	PD_INFO_REG(PD11_NAME, PD11_REG, PD11_BIT),
	PD_INFO_REG(PD12_NAME, PD12_REG, PD12_BIT),
	PD_INFO_REG(PD13_NAME, PD13_REG, PD13_BIT),
	PD_INFO_REG(PD14_NAME, PD14_REG, PD14_BIT),
	PD_INFO_REG(PD15_NAME, PD15_REG, PD15_BIT),
	CLKST_INFO_REG(CLKST1_NAME, CLKST1_REG),
	CLKST_INFO_REG(CLKST2_NAME, CLKST2_REG),
	CLKST_INFO_REG(CLKST3_NAME, CLKST3_REG),
	CLKST_INFO_REG(CLKST4_NAME, CLKST4_REG),
	CLKST_INFO_REG(CLKST5_NAME, CLKST5_REG),
	CLKST_INFO_REG(CLKST6_NAME, CLKST6_REG),
	CLKST_INFO_REG(CLKST7_NAME, CLKST7_REG),
	CLKST_INFO_REG(CLKST8_NAME, CLKST8_REG),
	CLKST_INFO_REG(CLKST9_NAME, CLKST9_REG),
	CLKST_INFO_REG(CLKST10_NAME, CLKST10_REG),
	CLKST_INFO_REG(CLKST11_NAME, CLKST11_REG),
	CLKST_INFO_REG(CLKST12_NAME, CLKST12_REG),
	CLKST_INFO_REG(CLKST13_NAME, CLKST13_REG),
	CLKST_INFO_REG(CLKST14_NAME, CLKST14_REG),
	CLKST_INFO_REG(CLKST15_NAME, CLKST15_REG),
	CLKST_INFO_REG(CLKST16_NAME, CLKST16_REG),
	CLKST_INFO_REG(CLKST17_NAME, CLKST17_REG),
	CLKST_INFO_REG(CLKST18_NAME, CLKST18_REG),
	CLKST_INFO_REG(CLKST19_NAME, CLKST19_REG),
	CLKST_INFO_REG(CLKST20_NAME, CLKST20_REG),
	CLKST_INFO_REG(CLKST21_NAME, CLKST21_REG),
	CLKST_INFO_REG(CLKST22_NAME, CLKST22_REG),
};
#elif IS_ENABLED(CONFIG_XRING_SYS_PM_DFX_F3_POWER)
static struct power_info g_power_info[] = {

};
#else
static struct power_info g_power_info[] = {

};
#endif

static int aws_show(struct seq_file *s, void *unused)
{
#if IS_ENABLED(CONFIG_XRING_SYS_PM_DETAILED_PRINT)
	pm_print_active_wakeup_sources();
#endif
	return 0;
}
DEFINE_SHOW_ATTRIBUTE(aws);

static int pm_wakeup_info_show(struct seq_file *s, void *unused)
{
	int state;
	uint32_t *sys_state_cnt  = (uint32_t *)SR_DFX_SYS_STATE_CNT;

	sys_pm_print_wakup_irqs(s);
	for (state = 0; state < SYS_STATE_MAX; state++)
#if IS_ENABLED(CONFIG_XRING_SYS_PM_DETAILED_PRINT)
		x_sys_pm_print(s, "%s enter cnt: %u\n", g_state_label[state], sys_state_cnt[state]);
#else
		x_sys_pm_print(s, "%d enter cnt: %u\n", state, sys_state_cnt[state]);
#endif
#if IS_ENABLED(CONFIG_XRING_SYS_PM_DETAILED_PRINT)
	x_sys_pm_print(s, "apsr cnt: %u\n", sys_state_cnt[SYS_STATE_NORMAL]);
#else
	x_sys_pm_print(s, "0 cnt: %u\n", sys_state_cnt[SYS_STATE_NORMAL]);
#endif
	return 0;
}
DEFINE_SHOW_ATTRIBUTE(pm_wakeup_info);

#if IS_ENABLED(CONFIG_XRING_SYS_PM_DFX)
static bool pm_getbit(unsigned int val, unsigned int bit)
{
	return val &= (1 << bit);
}

ssize_t pm_show(struct device *dev,
		struct device_attribute *attr,
		char *buf)
{
	uint64_t value;
	int index;
	bool stat;
	struct power_info *info;
	size_t offset = 0;

	for (index = 0; index < (int)ARRAY_SIZE(g_power_info); index++) {
		info = &g_power_info[index];
		value = sys_state_reg_read((unsigned long)info->reg);
		if (info->show_reg) {
			snprintf(buf + offset, PAGE_SIZE, "%s %#x: %#x\n", info->name,
				info->reg, (unsigned int)value);
		} else {
			stat = pm_getbit((unsigned int)value, info->bit);
			snprintf(buf + offset, PAGE_SIZE, "%s stat %u\n", info->name, stat);
		}
		offset = strlen(buf);
	}
	return offset;
}

ssize_t pm_store(struct device *dev,
		struct device_attribute *attr,
		const char *buf, size_t count)
{
	return count;
}
#endif

#ifdef CONFIG_DEBUG_FS
#define DISABLE_WKSRC 0
#define ENABLE_WKSRC 1

static struct wakeup_source *g_x_sys_pm_wksrc;
static struct dentry *g_pm_debug_dir;

static int pm_wksrc_init(void)
{
	g_x_sys_pm_wksrc = wakeup_source_register(NULL, "x_sys_pm_wksrc");
	if (g_x_sys_pm_wksrc == NULL) {
		pr_err("%s:%d x_sys_pm_wksrc create err!\n", __func__, __LINE__);
		return -ENOMEM;
	}
#ifdef CONFIG_XRING_SYS_PM_WKSRC_ACTIVE
	if (sys_pm_wksrc_stat_get() == SYS_PM_APSR_DISABLE)
		/* apsr disable, enable wakelock */
		__pm_stay_awake(g_x_sys_pm_wksrc);
#endif
	return 0;
}

static bool is_wksrc_active(void)
{
	if ((g_x_sys_pm_wksrc != NULL) && (g_x_sys_pm_wksrc->active))
		return true;

	return false;
}

static int wksrc_get(void *data, u64 *val)
{
	if (is_wksrc_active())
		*val = ENABLE_WKSRC;
	else
		*val = DISABLE_WKSRC;

	return 0;
}

static int wksrc_set(void *data, u64 val)
{
	if (val == DISABLE_WKSRC)
		__pm_relax(g_x_sys_pm_wksrc);
	else if (val == ENABLE_WKSRC)
		__pm_stay_awake(g_x_sys_pm_wksrc);
	else
		pr_err("%s:%d Invalid value, only 0(enable), 1(disable) are allowend\n",
			__func__, __LINE__);

	return 0;
}
DEFINE_DEBUGFS_ATTRIBUTE(wksrc_fops, wksrc_get, wksrc_set, "%llu\n");

void sys_pm_wksrc_set(u64 val)
{
	if (val == DISABLE_WKSRC)
		__pm_relax(g_x_sys_pm_wksrc);
	else if (val == ENABLE_WKSRC)
		__pm_stay_awake(g_x_sys_pm_wksrc);
	else
		pr_err("%s:%d Invalid value, only 0(enable), 1(disable) are allowend\n",
			__func__, __LINE__);
}
EXPORT_SYMBOL(sys_pm_wksrc_set);

#if SYS_PM_IPC_DEBUG
static int ap_vote_get(void *data, u64 *val)
{
	x_sys_pm_print(NULL, "echo value > ap_vote\n");
	return 0;
}

static int ap_vote_set(void *data, u64 val)
{
	int ret = 0;
	uint32_t vote_info = (uint32_t)val;

	ret = ap_ipc_send_sync(IPC_VC_PERI_NS_AP_LP_COMMON_1,
				TAG_LP_AP_DFX_VOTE,
				CMD_LP_DFX_AP_VOTE,
				(void *)&vote_info, sizeof(vote_info));
	if (ret < 0)
		pr_err("ap->lpctrl ipc failed, ret:%d\n", ret);

	return ret;
}
DEFINE_DEBUGFS_ATTRIBUTE(ap_vote_fops, ap_vote_get, ap_vote_set, "%llu\n");
#endif

static int x_sys_pm_set_alarm(u32 seconds)
{
	u32 cur_cnt;

	if (IS_ERR_OR_NULL(g_rtc_base)) {
		pr_err("%s:%d g_rtc_base is NULL\n", __func__, __LINE__);
		return -ENOMEM;
	}

	cur_cnt = readl(g_rtc_base + RTC_CCVR);
	writel(cur_cnt + SEC2COUNT(seconds), g_rtc_base + RTC_CMR);

	return 0;
}

static int x_sys_pm_enable_alarm(bool enable)
{
	u32 ccr;

	if (IS_ERR_OR_NULL(g_rtc_base)) {
		pr_err("%s:%d g_rtc_base is NULL\n", __func__, __LINE__);
		return -ENOMEM;
	}

	ccr = readl(g_rtc_base + RTC_CCR);
	ccr &= ~RTC_MASK;
	ccr |= RTC_IE;
	writel(ccr, g_rtc_base + RTC_CCR);

	return 0;
}

static int x_sys_pm_clear_alarm(void)
{
	if (IS_ERR_OR_NULL(g_rtc_base)) {
		pr_err("%s:%d g_rtc_base is NULL\n", __func__, __LINE__);
		return -ENOMEM;
	}

	readl(g_rtc_base + RTC_EOI);
	g_rtc_wakeup = false;

	return 0;
}

static int x_sys_pm_alarm_set(void *data, u64 val)
{
	int ret;

	ret = x_sys_pm_set_alarm((u32)val);
	if (ret) {
		pr_err("%s:%d: Setting alarm failed, ret:%d\n", __func__, __LINE__, ret);
		return ret;
	}

	ret = x_sys_pm_enable_alarm(true);
	if (ret) {
		pr_err("%s:%d: Enabling alarm failed, ret:%d\n", __func__, __LINE__, ret);
		return ret;
	}

	g_rtc_wakeup = true;

	return ret;
}
DEFINE_DEBUGFS_ATTRIBUTE(rtc_alarm_fops, NULL, x_sys_pm_alarm_set, "%llu\n");

static bool g_print_non_wakeup_irqs;
static bool g_print_non_no_suspend_flag_irqs;

static int set_non_wakeup(void *data, u64 val)
{
	g_print_non_wakeup_irqs = val ? true : false;

	return 0;
}

static int get_non_wakeup(void *data, u64 *val)
{
	*val = g_print_non_wakeup_irqs;

	return 0;
}

DEFINE_DEBUGFS_ATTRIBUTE(print_non_wakeup_fops, get_non_wakeup, set_non_wakeup, "%llu\n");

static int set_no_suspend(void *data, u64 val)
{
	g_print_non_no_suspend_flag_irqs = val ? true : false;

	return 0;
}

static int get_no_suspend(void *data, u64 *val)
{
	*val = g_print_non_no_suspend_flag_irqs;

	return 0;
}
DEFINE_DEBUGFS_ATTRIBUTE(print_non_no_suspend_flag_fops, get_no_suspend, set_no_suspend, "%llu\n");

static void sys_pm_print_timestamp_range(struct timestamp_range *range,
					 const char *const label[], size_t count, struct seq_file *s)
{
	int i;
	uint64_t delta_ns;

	if (!range || !label || count == 0)
		return;

	for (i = 0; i < count; i++) {
		if (range[i].timestamp_out <= range[i].timestamp_in)
			continue;

		delta_ns = xr_timestamp_count2ns(range[i].timestamp_out - range[i].timestamp_in);
#if IS_ENABLED(CONFIG_XRING_SYS_PM_DETAILED_PRINT)
		x_sys_pm_print(s, "%s took %llu us\n", label[i], NS_TO_US(delta_ns));
#else
		x_sys_pm_print(s, "%d took %llu us\n", i, NS_TO_US(delta_ns));
#endif
	}
}

/* func exec */
static void sys_pm_dfx_print_exec_time(struct seq_file *s, struct timestamp_range *funcs_timing)
{
	sys_pm_print_timestamp_range(funcs_timing, g_funcs_label, ARRAY_SIZE(g_funcs_label), s);
}

/* duration */
static void sys_pm_dfx_print_lp_info(struct seq_file *s, enum time_stat_id time_id,
					struct subsys_low_power *subsys)
{
	int i;
	int size;
	const char *const *label;

	if (time_id == STATE) {
		size = SYS_STATE_MAX;
		label = g_state_label;
	} else if (time_id == SUBSYS) {
		size = SUBSYS_MAX;
		label = g_subsys_lp_label;
	} else
		return;

	for (i = 0; i < size; i++) {
#if IS_ENABLED(CONFIG_XRING_SYS_PM_DETAILED_PRINT)
		x_sys_pm_print(s, "%s\n", label[i]);
#else
		if (time_id == SUBSYS)
			x_sys_pm_print(s, "[subsys %d]\n", i);
		else
			x_sys_pm_print(s, "%d\n", i);
#endif
		if (time_id == SUBSYS) {
			x_sys_pm_print(s, "[subsys %d]Count:%llu\n", i, subsys[i].count);
			x_sys_pm_print(s, "[subsys %d]last_entry_time:%llu\n", i, subsys[i].last_entry_time);
			x_sys_pm_print(s, "[subsys %d]last_exit_time:%llu\n", i, subsys[i].last_exit_time);
			x_sys_pm_print(s, "[subsys %d]total_duration:%llu\n", i, subsys[i].total_duration);

		} else {
			x_sys_pm_print(s, "Count:%llu\n", subsys[i].count);
			x_sys_pm_print(s, "last_entry_time:%llu\n", subsys[i].last_entry_time);
			x_sys_pm_print(s, "last_exit_time:%llu\n", subsys[i].last_exit_time);
			x_sys_pm_print(s, "total_duration:%llu\n", subsys[i].total_duration);
		}
	}
}

/* sw wakeup count */
static void sys_pm_dfx_print_sw_wakeup_info(struct seq_file *s, count_t *wakup_cnt)
{
	int i;

	if (!wakup_cnt)
		return;

	for (i = 0; i < ARRAY_SIZE(g_sw_voter_label); i++) {
		if (wakup_cnt[i] > 0 && g_sw_voter_label[i] != NULL)
#if IS_ENABLED(CONFIG_XRING_SYS_PM_DETAILED_PRINT)
			x_sys_pm_print(s, "%s wakeup normal %d times\n", g_sw_voter_label[i], wakup_cnt[i]);
#else
			x_sys_pm_print(s, "sw_wksrc:%d wakeup normal %d times\n", i, wakup_cnt[i]);
#endif
	}
}

/* crit timetable */

void sys_pm_dfx_record_crit_ts(enum critical_event_e event)
{
	uint64_t *crit_ts = (uint64_t *)SR_DFX_CRIT_TS;

	crit_ts[event] = xr_timestamp_getcount();

	pr_debug("%s:%d %s at %llu\n", __func__, __LINE__, g_crit_event_label[event], crit_ts[event]);
}

static void sys_pm_dfx_print_crit_ts(struct seq_file *s, uint64_t *crit_ts)
{
	int i;

	if (!crit_ts)
		return;

	for (i = 0; i < ARRAY_SIZE(g_crit_event_label); i++) {
		if (crit_ts[i] > 0 && g_crit_event_label[i] != NULL)
#if IS_ENABLED(CONFIG_XRING_SYS_PM_DETAILED_PRINT)
			x_sys_pm_print(s, "%s at %llu\n", g_crit_event_label[i], crit_ts[i]);
#else
			x_sys_pm_print(s, "%d at %llu\n", i, crit_ts[i]);
#endif
	}
}

/* wakeup count */
static void sys_pm_dfx_print_general_info(struct wakeup_info *info, size_t size,
					const char *const labels[], size_t labels_sz,
					struct seq_file *s)
{
	if (info == NULL || labels == NULL || size > labels_sz)
		return;

	for (size_t i = 0; i < size; i++) {
		if (labels[i] != NULL)
#if IS_ENABLED(CONFIG_XRING_SYS_PM_DETAILED_PRINT)
			x_sys_pm_print(s, "%s:\n", labels[i]);
#else
			x_sys_pm_print(s, "sys_st:%zu:\n", i);
#endif
		for (int src = WAKEUP_SRC_RTC0; src < WAKEUP_SRC_MAX; src++) {
			if (info[i].sources[src].count <= 0 ||
				!g_wakeup_source_label[src])
				continue;

			if (src == info[i].last_wakeup_source)
#if IS_ENABLED(CONFIG_XRING_SYS_PM_DETAILED_PRINT)
				x_sys_pm_print(s, "[%s](%d)\n",
					g_wakeup_source_label[src], info[i].sources[src].count);
#else
				x_sys_pm_print(s, "cur wksrc:[%d](%d)\n",
					src, info[i].sources[src].count);
#endif
			else
#if IS_ENABLED(CONFIG_XRING_SYS_PM_DETAILED_PRINT)
				x_sys_pm_print(s, "%s(%d)\n",
					g_wakeup_source_label[src], info[i].sources[src].count);
#else
				x_sys_pm_print(s, "wksrc:%d(%d)\n", src, info[i].sources[src].count);
#endif
		}
	}
}

static void sys_pm_dfx_print_gpio_info(struct comb_counter *comb, struct seq_file *s)
{
	if ((comb->last_gpio_wakeup.index) > 0 &&
		(comb->last_gpio_wakeup.index < UINT16_MAX) &&
		g_wakeup_master_label[comb->last_gpio_wakeup.wakeup_master])
		x_sys_pm_print(s, "[gpio%d] wakeup %s\n", comb->last_gpio_wakeup.index,
			g_wakeup_master_label[comb->last_gpio_wakeup.wakeup_master]);

	x_sys_pm_print(s, "gpio wakeup cnt:\n");
	for (int i = 0; i < GPIO_WAKEUP_NUM; i++) {
		if (comb->gpio_wakeup_counts[i] > 0)
			x_sys_pm_print(s, "gpio%d(%d)\n", i, comb->gpio_wakeup_counts[i]);
	}
}

static void sys_pm_dfx_print_ipc_info(struct comb_counter *comb, struct seq_file *s)
{
	if ((comb->last_ipc_wakeup.index > 0) &&
		(comb->last_ipc_wakeup.index < UINT16_MAX) &&
		g_wakeup_master_label[comb->last_ipc_wakeup.wakeup_master])
		x_sys_pm_print(s, "[ipc%d] wakeup %s\n", comb->last_ipc_wakeup.index,
			g_wakeup_master_label[comb->last_ipc_wakeup.wakeup_master]);

	x_sys_pm_print(s, "ipc wakeup cnt:\n");
	for (int i = 0; i < IPC_WAKEUP_CH_NUM; i++) {
		if (comb->ipc_wakeup_counts[i] > 0)
			x_sys_pm_print(s, "ipc%d(%d)\n", i, comb->ipc_wakeup_counts[i]);
	}
}

static void sys_pm_dfx_print_wakeup_info(struct seq_file *s, struct wakeup_tracker *tracker)
{
	if (!tracker) {
		pr_err("tracker is NULL\n");
		return;
	}

#if IS_ENABLED(CONFIG_XRING_SYS_PM_DFX_F1_POWER)
	sys_pm_dfx_print_general_info(tracker->states, WAKEUP_INDEX_MAX,
				g_wakeup_state_label, ARRAY_SIZE(g_wakeup_state_label), s);
#elif IS_ENABLED(CONFIG_XRING_SYS_PM_DFX_F3_POWER)
	sys_pm_dfx_print_general_info(tracker->states, WAKEUP_STATES_MAX,
				g_wakeup_state_label, ARRAY_SIZE(g_wakeup_state_label), s);
#endif
	sys_pm_dfx_print_general_info(tracker->masters, WAKEUP_MASTER_MAX,
				g_wakeup_master_label, ARRAY_SIZE(g_wakeup_master_label), s);
	sys_pm_dfx_print_gpio_info(&tracker->comb, s);
	sys_pm_dfx_print_ipc_info(&tracker->comb, s);
}

static void sys_pm_dfx_print_vote_info(struct seq_file *s, uint32_t *vote_info)
{
	int state;
	int voter;

	if (!vote_info)
		return;

	for (state = SYS_STATE_NORMAL; state < SYS_STATE_MAX; state++) {
		if (vote_info[state])
#if IS_ENABLED(CONFIG_XRING_SYS_PM_DETAILED_PRINT)
			x_sys_pm_print(s, "sys state: %s, vote bit: %#x\n",
				g_state_label[state], vote_info[state]);
#else
			x_sys_pm_print(s, "sys_st: %d, vote bit: %#x\n", state, vote_info[state]);
#endif
		for (voter = VOTER_LPCTRL; voter < SYS_STATE_VOTER_MAX; voter++)
			if ((vote_info[state] & (1 << voter)) && g_voter_label[voter])
#if IS_ENABLED(CONFIG_XRING_SYS_PM_DETAILED_PRINT)
				x_sys_pm_print(s, " -(bit%d) %s\n", voter, g_voter_label[voter]);
#else
				x_sys_pm_print(s, " -(bit%d) voter:%d\n", voter, voter);
#endif
	}
}

#if IS_ENABLED(CONFIG_XRING_SYS_PM_STATE_DFX)
static void sys_pm_dfx_print_state(struct seq_file *s, uint32_t *state_info)
{
	x_sys_pm_print(s, "sysctrl state: %#x\n", *state_info);
}
#endif

static void sys_pm_shmem_info_print(struct seq_file *s)
{
	count_t *sw_wakeup_cnt = (count_t *)SR_DFX_SW_WAKEUP_CNT;
	uint32_t *vote_info = (uint32_t *)SR_DFX_VOTE_INFO;
	uint64_t *crit_ts = (uint64_t *)SR_DFX_CRIT_TS;
#if IS_ENABLED(CONFIG_XRING_SYS_PM_STATE_DFX)
	uint32_t *state_info = (uint32_t *)SR_DFX_STATE;
	struct subsys_low_power *states_time_info = (struct subsys_low_power *)SR_DFX_STATE_TIME;
#endif
	struct timestamp_range *funcs_timing = (struct timestamp_range *)SR_DFX_FUNC_EXEC;
	struct subsys_low_power *subsys_info = (struct subsys_low_power *)SR_DFX_LOW_PWR;
	struct wakeup_tracker *tracker = (struct wakeup_tracker *)SR_DFX_WAKEUP_CNT;

	/* wakeup count */
	sys_pm_dfx_print_wakeup_info(s, tracker);

	/* sw wakeup count */
	sys_pm_dfx_print_sw_wakeup_info(s, sw_wakeup_cnt);

	/* vote info*/
	sys_pm_dfx_print_vote_info(s, vote_info);

	/* crit timetable */
	sys_pm_dfx_print_crit_ts(s, crit_ts);

	/* func exec */
	sys_pm_dfx_print_exec_time(s, funcs_timing);

	/* subsys low power */
	sys_pm_dfx_print_lp_info(s, SUBSYS, subsys_info);
#if IS_ENABLED(CONFIG_XRING_SYS_PM_STATE_DFX)
	sys_pm_dfx_print_state(s, state_info);
	sys_pm_dfx_print_lp_info(s, STATE, states_time_info);
#endif
}

static int shmem_show(struct seq_file *s, void *unused)
{
	seq_puts(s, "===============sys pm info===============\n");
	sys_state_votemng_lpctrl_shmem(PM_SR);
	pm_wakeup_info_show(s, NULL);
	sys_pm_shmem_info_print(s);
	return 0;
}
DEFINE_SHOW_ATTRIBUTE(shmem);

static ssize_t threshold_read(struct file *file, char __user *user_buf, size_t count, loff_t *ppos)
{
	char buf[32];
	int len;
	u64 threshold;

	threshold = READ_ONCE(pm_timer_threshold_us);
	len = snprintf(buf, sizeof(buf), "%llu\n", threshold);
	return simple_read_from_buffer(user_buf, count, ppos, buf, len);
}

static ssize_t threshold_write(struct file *file, const char __user *user_buf, size_t count, loff_t *ppos)
{
	unsigned long val;

	if (kstrtoul_from_user(user_buf, count, 10, &val) < 0)
		return -EINVAL;

	if (val == 0) {
		pr_err("Invalid threshold: cannot be zero\n");
		return -EINVAL;
	}

	if (val > PM_TIMER_THRESHOLD_MAX_US) {
		pr_warn("Threshold too large (%lu us), capped to 10s\n", val);
		val = PM_TIMER_THRESHOLD_MAX_US;
	}

	WRITE_ONCE(pm_timer_threshold_us, val);
	pr_info("PM timer threshold updated to %lu us (default: 5ms)\n", val);
	return count;
}

static const struct file_operations threshold_fops = {
	.owner   = THIS_MODULE,
	.read    = threshold_read,
	.write   = threshold_write,
	.llseek  = default_llseek,
};

struct pm_timer_stats {
	ktime_t start_time;
	const char *dev_name;
	const char *pm_ops;
	bool valid;
};

static DEFINE_PER_CPU(struct pm_timer_stats, pm_timer_stats);
void sys_pm_timer_point_start(void *unused, struct device *dev, const char *pm_ops, int event)
{
	struct pm_timer_stats *stats = this_cpu_ptr(&pm_timer_stats);

	if (!dev || !dev->kobj.name || !pm_ops)
		return;

	if (unlikely(!dev->kobj.name[0]))
		return;

	stats->start_time = ktime_get();
	stats->dev_name = dev->kobj.name;
	stats->pm_ops = pm_ops;
	stats->valid = true;
}

void sys_pm_timer_point_end(void *unused, struct device *dev, int error)
{
	struct pm_timer_stats *stats = this_cpu_ptr(&pm_timer_stats);
	ktime_t end_time;
	s64 delta;

	if (!stats->valid || !stats->dev_name ||
			!stats->pm_ops || !dev)
		return;

	end_time = ktime_get();

	// set timeout
	delta = ktime_us_delta(end_time, stats->start_time);
	if (delta > READ_ONCE(pm_timer_threshold_us))
		dev_info(dev, "SPM timer too long:took %lld us, dev:%s\n",
				delta, stats->dev_name);

	stats->valid = false;
}

static void x_sys_pm_debugfs_init(void)
{
	g_pm_debug_dir = debugfs_create_dir("x_sys_pm", NULL);
	if (IS_ERR_OR_NULL(g_pm_debug_dir)) {
		pr_err("x_sys_pm debug dir create failed %ld\n", PTR_ERR(g_pm_debug_dir));
		return;
	}

	CREATE_DBGFS_NODE(g_pm_debug_dir, "active_wakeup_sources", 0444, NULL, aws_fops);
	CREATE_DBGFS_NODE(g_pm_debug_dir, "wakeup_info", 0644, NULL, pm_wakeup_info_fops);
	CREATE_DBGFS_NODE(g_pm_debug_dir, "wksrc", 0444, NULL, wksrc_fops);
	CREATE_DBGFS_NODE(g_pm_debug_dir, "shmem", 0444, NULL, shmem_fops);
#if SYS_PM_IPC_DEBUG
	CREATE_DBGFS_NODE(g_pm_debug_dir, "ap_vote", 0644, NULL, ap_vote_fops);
#endif
	CREATE_DBGFS_NODE(g_pm_debug_dir, "alarm", 0644, NULL, rtc_alarm_fops);
	CREATE_DBGFS_NODE(g_pm_debug_dir, "print_non_wakeup_irqs", 0644, NULL, print_non_wakeup_fops);
	CREATE_DBGFS_NODE(g_pm_debug_dir, "print_non_no_suspend_flag_irqs", 0644, NULL, print_non_no_suspend_flag_fops);
	CREATE_DBGFS_NODE(g_pm_debug_dir, "threshold_us", 0644, NULL, threshold_fops);
}

static void pm_wksrc_deinit(void)
{
	if (g_x_sys_pm_wksrc == NULL)
		return;

	wakeup_source_unregister(g_x_sys_pm_wksrc);
}

static void x_sys_pm_debugfs_deinit(void)
{
	debugfs_remove_recursive(g_pm_debug_dir);
}
#else
static void x_sys_pm_debugfs_init(void)
{

}

static void x_sys_pm_debugfs_deinit(void)
{

}

static void pm_wksrc_init(void)
{

}

static void pm_wksrc_deinit(void)
{

}

static int x_sys_pm_clear_alarm(void)
{
	return 0;
}

#endif /* CONFIG_DEBUG_FS */

void x_sys_pm_show_wakup_irqs(void)
{
	unsigned int irq;
	struct irq_desc *desc;

	for_each_irq_desc(irq, desc) {
		if (!desc || irqd_irq_disabled(&desc->irq_data))
			continue;

		raw_spin_lock_irq(&desc->lock);
		if (g_print_non_wakeup_irqs && !irqd_is_wakeup_set(&desc->irq_data)) {
			if (g_print_non_no_suspend_flag_irqs &&
				desc->action && !(desc->action->flags & IRQF_NO_SUSPEND))
				x_sys_pm_print(NULL, "IRQ %u %s: non wakeable and no_suspend flag\n",
					irq, desc->action->name);
			else
				x_sys_pm_print(NULL, "IRQ %u %s: non wakeable\n",
					irq, desc->action ? desc->action->name : "unknown");
		}
		raw_spin_unlock_irq(&desc->lock);
	}
}

void x_sys_pm_dfx_print(void)
{
	int ret;

	sys_state_votemng_lpctrl_shmem(PM_SR);
	pm_wakeup_info_show(NULL, NULL);
	sys_pm_shmem_info_print(NULL);
	ret = x_sys_pm_clear_alarm();
	if (ret != 0) {
		pr_err("%s:%d clear alarm failed, ret:%d\n", __func__, __LINE__, ret);
		return;
	}
}
EXPORT_SYMBOL(x_sys_pm_dfx_print);

void x_sys_pm_dfx_deinit(void)
{
	iounmap(g_rtc_base);
	g_rtc_base = NULL;

	x_sys_pm_debugfs_deinit();
	pm_wksrc_deinit();
}
EXPORT_SYMBOL(x_sys_pm_dfx_deinit);

void x_sys_pm_dfx_init(void)
{
	int ret;

	ret = pm_wksrc_init();
	if (ret != 0) {
		pr_err("%s:%d wksrc init failed, ret: %d!\n", __func__, __LINE__, ret);
		return;
	}

	x_sys_pm_debugfs_init();

	g_rtc_base = ioremap(ACPU_LMS_RTC1, ACPU_LMS_RTC1_SIZE);
	if (IS_ERR_OR_NULL(g_rtc_base)) {
		pr_err("%s:%d g_rtc_base ioremap failed\n", __func__, __LINE__);
		return;
	}
}
EXPORT_SYMBOL(x_sys_pm_dfx_init);

MODULE_AUTHOR("qiqiang <qiqiang@xiaomi.com>");
MODULE_DESCRIPTION("xring sys pm dfx driver");
MODULE_LICENSE("GPL");
