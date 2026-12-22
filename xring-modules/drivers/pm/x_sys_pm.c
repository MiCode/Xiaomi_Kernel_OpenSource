// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/of.h>
#include <linux/kobject.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/platform_device.h>
#include <linux/module.h>
#include <linux/sysfs.h>
#include <linux/device.h>
#include <linux/slab.h>
#include <linux/suspend.h>
#include <linux/errno.h>
#include <linux/pm.h>
#include <linux/cpu_pm.h>
#include <linux/arm-smccc.h>
#include <linux/version.h>
#include <linux/syscore_ops.h>
#include <linux/irqchip.h>
#include <linux/interrupt.h>
#include <linux/mutex.h>
#include <asm/io.h>
#include <asm/suspend.h>
#include <dt-bindings/xring/platform-specific/fcm_acpu_address_map.h>
#include <dt-bindings/xring/platform-specific/dfx_memory_layout.h>
#include <dt-bindings/xring/common/pm/include/sys_pm_comm.h>
#include <dt-bindings/xring/platform-specific/pm/include/sys_pm_plat.h>
#include <dt-bindings/xring/platform-specific/mntn/mdr_public_if.h>
#include <soc/xring/trace_hook_set.h>
#include <soc/xring/pm_comm.h>
#include <soc/xring/power/x_sys_pm.h>
#include <linux/version.h>
#include "x_sys_pm_private.h"
#include <soc/xring/xr_timestamp.h>
#include <linux/irqchip/arm-gic-common.h>
#include <linux/irqchip/arm-gic-v3.h>
#include <linux/of_address.h>
#include <linux/notifier.h>
#include <trace/events/power.h>

#define SYS_PM_MARK(tick, keypoint) \
	do { \
		sys_pm_sctrl_tickmark(tick); \
		set_sr_keypoint(keypoint); \
	} while (0)

static bool g_is_in_suspend_resume;
u32 g_wksrc_stat;
static void __iomem *g_sctrl_base;
static void __iomem *g_sr_dfx_base;
static struct kobject *g_sleep_stats_kobject;

static const char * const g_subsys_lp_label[] = {
#define X(ENUM, STR) STR,
	SUBSYS_ID
#undef X
};

static ssize_t sys_pm_subsys_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf, enum subsys_id id)
{
	struct subsys_low_power *subsys_data = (struct subsys_low_power *)SR_DFX_LOW_PWR;
	struct subsys_low_power *subsys = NULL;
	uint64_t current_ns = xr_timestamp_gettime();
	ssize_t ret = 0;

	if (id >= SUBSYS_MAX || !g_subsys_lp_label[id])
		return -EINVAL;

	subsys = &subsys_data[id];

	/*
	 * If last_entry_time > last_exit_time, the subsystem is in low-power mode.
	 * The dwell time should include the period from the last entry to the current time
	 */
	if (subsys->last_entry_time > subsys->last_exit_time)
		subsys->total_duration += (current_ns - subsys->last_entry_time);

	ret = snprintf(buf, PAGE_SIZE, "%s:\nCount = %llu\nLast Entered At = %llu\nLast Exited At = %llu\nAccumulated Duration = %llu\n",
			g_subsys_lp_label[id],
			subsys->count,
			subsys->last_entry_time,
			subsys->last_exit_time,
			subsys->total_duration);
	return ret;
}

#define CREATE_READONLY_SYSFS_FILE(name, id) \
static ssize_t sys_pm_##name##_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf) \
{ \
	return sys_pm_subsys_show(kobj, attr, buf, id); \
} \
static struct kobj_attribute name##_attr = __ATTR(name, 0644, sys_pm_##name##_show, NULL)

CREATE_READONLY_SYSFS_FILE(xctrl_cpu, SUBSYS_XCTRL_CPU);
CREATE_READONLY_SYSFS_FILE(shub, SUBSYS_SHUB);
CREATE_READONLY_SYSFS_FILE(adsp, SUBSYS_ADSP);
CREATE_READONLY_SYSFS_FILE(lpcore, SUBSYS_LCORE);
CREATE_READONLY_SYSFS_FILE(xrse, SUBSYS_XRSE);

static struct attribute *xring_sleep_stats_attrs[] = {
	&xctrl_cpu_attr.attr,
	&shub_attr.attr,
	&adsp_attr.attr,
	&lpcore_attr.attr,
	&xrse_attr.attr,
	NULL,
};

static struct attribute_group attr_group = {
	.attrs = xring_sleep_stats_attrs,
};

void __iomem *sys_pm_get_dfx_base(void)
{
	return g_sr_dfx_base;
}

u32 sys_pm_wksrc_stat_get(void)
{
	return g_wksrc_stat;
}

void sys_pm_sctrl_tickmark(enum sys_pm_sctrl_tick tick)
{
	if (!IS_ERR_OR_NULL(g_sctrl_base))
		writel(SCTRL_TICK(tick), g_sctrl_base + SCTRL_TICKMARK_REG);
}

bool is_system_in_suspend_resume(void)
{
	return g_is_in_suspend_resume;
}
EXPORT_SYMBOL(is_system_in_suspend_resume);

static inline bool is_x_sys_pm_suspend(void)
{
	return system_state == SYSTEM_SUSPEND;
}

static int cpu_pm_notifier_cb(struct notifier_block *nb, unsigned long action, void *data)
{
	switch (action) {
	case CPU_CLUSTER_PM_ENTER:
		if (is_x_sys_pm_suspend())
			x_sys_pm_print(NULL, "%s: CPU_CLUSTER_PM_ENTER", __func__);
#ifdef CONFIG_XRING_SYS_PM_DFX
		x_sys_pm_show_wakup_irqs();
#endif
		break;
	default:
		return NOTIFY_DONE;
	}

	return NOTIFY_OK;
}

static struct notifier_block g_cpu_pm_notifier_nb = {
	.notifier_call = cpu_pm_notifier_cb,
	.priority = PRIO_NOTIFIER_SYS_PM
};

#if IS_ENABLED(CONFIG_XRING_SYS_PM_DFX_F3_POWER)
static void pm_info_print(struct seq_file *s)
{
	unsigned long cnt;

	pr_err("-----suspend info-----\n");
	cnt = sys_state_reg_read(ACPU_SYS_CTRL_BASE + SUS_CNT_REG);
	pr_err("suspend enter cnt: 0x%lx!\n", cnt);
	cnt = sys_state_reg_read(ACPU_SYS_CTRL_BASE + SUSULP_CNT_REG);
	pr_err("susulp enter cnt: 0x%lx!\n", cnt);
}
#endif

#if IS_ENABLED(CONFIG_XRING_SYS_PM_GIC_DFX)
#define REGISTER_SIZE 4
#define PM_AP_IRQS_RECORD_MAX 5
#define PM_AP_IRQ_NAME_SIZE 200
#define GIC_EACH_GROUP_BITS 32

struct pm_ap_irq_record {
	int irq;
	int hwirq;
	char name[PM_AP_IRQ_NAME_SIZE];
};

static u32 g_ap_irqs_num;
static struct pm_ap_irq_record g_ap_irqs[PM_AP_IRQS_RECORD_MAX];
static void __iomem *g_dist_base;
static struct irq_domain *g_irq_domain;

void sys_pm_print_wakup_irqs(__maybe_unused struct seq_file *s)
{
	u32 i;

	for (i = 0; i < g_ap_irqs_num; i++)
		x_sys_pm_print(s, "wakeup ap hwirq: %d, irq: %d, name: %s\n",
			g_ap_irqs[i].hwirq, g_ap_irqs[i].irq, g_ap_irqs[i].name);
}

static inline void sys_pm_clean_irqs(void)
{
	g_ap_irqs_num = 0;
	(void)memset(g_ap_irqs, 0,
		sizeof(struct pm_ap_irq_record) * PM_AP_IRQS_RECORD_MAX);
}

static void sys_pm_record_irq(int hwirq, int irq, const char *name)
{
	if (g_ap_irqs_num >= PM_AP_IRQS_RECORD_MAX)
		return;

	g_ap_irqs[g_ap_irqs_num].hwirq = hwirq;
	g_ap_irqs[g_ap_irqs_num].irq = irq;
	(void)strncpy(g_ap_irqs[g_ap_irqs_num].name, name, PM_AP_IRQ_NAME_SIZE - 1);
	g_ap_irqs_num++;
}

static void sys_pm_scan_for_wakup_irqs(void)
{
	uint32_t irq_enable, irq_pending;
	unsigned long wakup_irqs;
	uint32_t hwirq;
	uint32_t irq = 0;
	uint8_t group;
	int bit;
	struct irq_desc *desc = NULL;
	const char *irq_name = "unnamed";
	u32 gicd_typer, gic_line_nr, gic_group_num;

	sys_pm_clean_irqs();

	if (g_dist_base == NULL || g_irq_domain == NULL) {
		pr_err("failed to get gic wakeup info");
		return;
	}

	gicd_typer = readl_relaxed(g_dist_base + GICD_TYPER);
	gic_line_nr = min(GICD_TYPER_SPIS(gicd_typer), 1020U);
	gic_group_num = ((gic_line_nr + GIC_EACH_GROUP_BITS - 1) / GIC_EACH_GROUP_BITS);

	for (group = 0; group < gic_group_num; group++) {
		irq_enable = readl_relaxed(g_dist_base + group * REGISTER_SIZE + GICD_ICENABLER);
		irq_pending = readl_relaxed(g_dist_base + group * REGISTER_SIZE + GICD_ISPENDR);
		wakup_irqs = irq_enable & irq_pending;
		if (wakup_irqs) {
			for_each_set_bit(bit, (const unsigned long *)&wakup_irqs, sizeof(wakup_irqs) * 8) {
				hwirq = group * GIC_EACH_GROUP_BITS + bit;
				irq = irq_find_mapping(g_irq_domain, hwirq);
				desc = irq_to_desc(irq);
				if (desc && desc->action && desc->action->name)
					irq_name = desc->action->name;
				sys_pm_record_irq(hwirq, irq, irq_name);
			}
		}
	}
}

static void sys_pm_syscore_resume(void)
{
	sys_pm_scan_for_wakup_irqs();
}

static struct syscore_ops sys_pm_syscore_ops = {
	.resume = sys_pm_syscore_resume,
};

#else
void sys_pm_print_wakup_irqs(__maybe_unused struct seq_file *s)
{
}
#endif


static int pm_notifier_cb(struct notifier_block *nb,
					unsigned long mode, void *_unused)
{
	int ret = 0;

	switch (mode) {
	case PM_SUSPEND_PREPARE:
		g_is_in_suspend_resume = true;
		set_sr_keypoint(SR_KEYPOINT_SUSPEND_START);
#ifdef CONFIG_XRING_SYS_PM_DFX
		sys_pm_dfx_record_crit_ts(CRIT_EVENT_ACPU_SUSPEND);
#endif
		ret = cpu_pm_register_notifier(&g_cpu_pm_notifier_nb);
		if (ret == -EEXIST) {
			x_sys_pm_print(NULL, "%s: Already registered, continuing\n", __func__);
		} else if (ret) {
			x_sys_pm_print(NULL, "%s:%d Failed to register PM notifier, ret:%d!\n",
				__func__, __LINE__, ret);
			return NOTIFY_BAD;
		}

		break;

	case PM_POST_SUSPEND:
#ifdef CONFIG_XRING_SYS_PM_DFX
		sys_pm_dfx_record_crit_ts(CRIT_EVENT_ACPU_RESUME);
#endif
		cpu_pm_unregister_notifier(&g_cpu_pm_notifier_nb);
#if IS_ENABLED(CONFIG_XRING_SYS_PM_DFX)
		x_sys_pm_dfx_print();
#endif
#if IS_ENABLED(CONFIG_XRING_SYS_PM_DFX_F3_POWER)
		pm_info_print(NULL);
#endif
		g_is_in_suspend_resume = false;
		set_sr_keypoint(SR_KEYPOINT_RESUME_END);
		break;

	default:
		break;
	}

	return NOTIFY_OK;
}

static struct notifier_block g_pm_notifier_nb = {
	.notifier_call = pm_notifier_cb,
};

#if IS_ENABLED(CONFIG_XRING_SYS_PM_DFX)
static struct device_attribute pm_attr = {
	.attr = {
		.name = "pm",
		.mode = 0644
	},
	.show = pm_show,
	.store = pm_store,
};
#endif

static int x_sys_pm_create_sysfs(struct platform_device *dev)
{
	g_sleep_stats_kobject = kobject_create_and_add("xring_stats", &dev->dev.kobj);

	if (IS_ERR_OR_NULL(g_sleep_stats_kobject))
		return -ENOMEM;

	if (sysfs_create_group(g_sleep_stats_kobject, &attr_group)) {
		kobject_put(g_sleep_stats_kobject);
		return -ENOMEM;
	}

	return 0;
}

static int x_sys_pm_ioremap(void)
{
	g_sctrl_base = ioremap(ACPU_LMS_SYS_CTRL, ACPU_LMS_SYS_CTRL_SIZE);

	if (IS_ERR_OR_NULL(g_sctrl_base))
		return -ENOMEM;

	g_sr_dfx_base = ioremap(SR_DFX_PHY_BASE, SR_DFX_PHY_SIZE);
	if (IS_ERR_OR_NULL(g_sr_dfx_base)) {
		iounmap(g_sctrl_base);
		return -ENOMEM;
	}

	return 0;
}

static void x_sys_pm_iounmap(void)
{
	if (!IS_ERR_OR_NULL(g_sctrl_base)) {
		iounmap(g_sctrl_base);
		g_sctrl_base = NULL;
	}

	if (!IS_ERR_OR_NULL(g_sr_dfx_base)) {
		iounmap(g_sr_dfx_base);
		g_sr_dfx_base = NULL;
	}
}

static int x_sys_pm_prepare(struct device *dev)
{
	SYS_PM_MARK(SYS_TICK_ACPU_SUSPEND_BEGIN, SR_KEYPOINT_SUSPEND_PREPARE);
	pr_debug("%s %d\n", __func__, __LINE__);

	return 0;
}

static int x_sys_pm_suspend(struct device *dev)
{
	SYS_PM_MARK(SYS_TICK_ACPU_SUSPEND, SR_KEYPOINT_SUSPEND);
	pr_debug("%s %d\n", __func__, __LINE__);

	return 0;
}

static int x_sys_pm_suspend_late(struct device *dev)
{
	SYS_PM_MARK(SYS_TICK_ACPU_SUSPEND_LATE, SR_KEYPOINT_SUSPEND_LATE);
	pr_debug("%s %d\n", __func__, __LINE__);

	return 0;
}

static int x_sys_pm_suspend_noirq(struct device *dev)
{
	SYS_PM_MARK(SYS_TICK_ACPU_SUSPEND_NOIRQ, SR_KEYPOINT_SUSPEND_NOIRQ);
	pr_debug("%s %d\n", __func__, __LINE__);

	return 0;
}

static int x_sys_pm_resume_noirq(struct device *dev)
{
	SYS_PM_MARK(SYS_TICK_ACPU_RESUME_NOIRQ, SR_KEYPOINT_RESUME_NOIRQ);
	pr_debug("%s %d\n", __func__, __LINE__);

	return 0;
}

static int x_sys_pm_resume_early(struct device *dev)
{
	SYS_PM_MARK(SYS_TICK_ACPU_RESUME_EARLY, SR_KEYPOINT_RESUME_EARLY);
	pr_debug("%s %d\n", __func__, __LINE__);

	return 0;
}

static int x_sys_pm_resume(struct device *dev)
{
	SYS_PM_MARK(SYS_TICK_ACPU_RESUME, SR_KEYPOINT_RESUME);
	pr_debug("%s %d\n", __func__, __LINE__);

	return 0;
}

static void x_sys_pm_complete(struct device *dev)
{
	SYS_PM_MARK(SYS_TICK_ACPU_RESUME_FINISH, SR_KEYPOINT_RESUME_COMPLETE);

	pr_debug("%s %d\n", __func__, __LINE__);
}

static const struct dev_pm_ops x_sys_pm_ops = {
	.prepare = x_sys_pm_prepare,
	.complete = x_sys_pm_complete,
	.suspend = x_sys_pm_suspend,
	.suspend_late = x_sys_pm_suspend_late,
	.resume = x_sys_pm_resume,
	.resume_early = x_sys_pm_resume_early,
	.suspend_noirq = x_sys_pm_suspend_noirq,
	.resume_noirq = x_sys_pm_resume_noirq,
};

#ifdef CONFIG_XRING_SYS_PM_ULTRA_LOW_POWER
static bool g_ultra_low_power_state;
static unsigned int g_ultra_low_power_fea_en;
static DEFINE_MUTEX(wr_mtx);

ssize_t ultra_low_power_show(struct device *dev,
		struct device_attribute *attr,
		char *buf)
{
	(void)buf;
	x_sys_pm_print(NULL, "ultra low_power: %d\n", g_ultra_low_power_state);

	return 0;
}

ssize_t ultra_low_power_store(struct device *dev,
		struct device_attribute *attr,
		const char *buf,
		size_t count)
{
	bool tmp;
	unsigned int val;
	int ret;

	if (IS_ERR_OR_NULL(g_sctrl_base)) {
		pr_err("sctrl base not map!\n");
		return -ENOMEM;
	}

	ret = kstrtobool(buf, &tmp);
	if (ret < 0)
		return ret;

	mutex_lock(&wr_mtx);
	if (g_ultra_low_power_state != tmp) {
		val = readl_relaxed(g_sctrl_base + SYS_CTRL_SC_REG_USEC6);

		val |= BIT(SCTRL_SC_REG_ULTRA_LOW_POWER_MODE_BIT);
		if (tmp)
			val |= BIT(SCTRL_SC_REG_ULTRA_LOW_POWER_BIT);
		else
			val &= ~BIT(SCTRL_SC_REG_ULTRA_LOW_POWER_BIT);

		writel(val, g_sctrl_base + SYS_CTRL_SC_REG_USEC6);
		g_ultra_low_power_state = tmp;
	}

	mutex_unlock(&wr_mtx);
	return count;
}

static struct device_attribute ultra_low_power_attr = {
	.show = ultra_low_power_show,
	.store = ultra_low_power_store,
	.attr.mode = 0640,
	.attr.name = "ultra_low_power",
};
#endif

static int x_sys_pm_probe(struct platform_device *dev)
{
	int ret;
#if IS_ENABLED(CONFIG_XRING_SYS_PM_GIC_DFX)
	struct device_node *target_np;
#endif

	ret = x_sys_pm_create_sysfs(dev);
	if (ret) {
		pr_err("create sysfs failed:%d\n", ret);
		return ret;
	}

	ret = x_sys_pm_ioremap();
	if (ret) {
		pr_err("ioremap failed:%d\n", ret);
		goto err_sysfs;
	}

	ret = of_property_read_u32(dev->dev.of_node, "xring,wksrc", &g_wksrc_stat);
	if (ret)
		goto err_unmap;

#ifdef CONFIG_XRING_SYS_PM_ULTRA_LOW_POWER
	unsigned int val = 0;

	ret = of_property_read_u32(dev->dev.of_node, "xring,ultra_low_power", &val);
	if (!ret && val) {
		g_ultra_low_power_fea_en = val;
		ret = sysfs_create_file(&dev->dev.kobj, &ultra_low_power_attr.attr);
		if (ret) {
			pr_err("ultra low_power sysfs create fail!\n");
			goto err_unmap;
		}
	}
#endif
	ret = register_pm_notifier(&g_pm_notifier_nb);
	if (ret)
		goto err_ulp;

#if IS_ENABLED(CONFIG_XRING_SYS_PM_DFX)
	x_sys_pm_dfx_init();

	ret = sysfs_create_file(&dev->dev.kobj, &pm_attr.attr);
	if (ret)
		goto err_notifier;

#if IS_ENABLED(CONFIG_XRING_SYS_PM_GIC_DFX)
	register_syscore_ops(&sys_pm_syscore_ops);
	target_np = of_parse_phandle(dev->dev.of_node, "reg-ref", 0);
	if (!target_np) {
		pr_err("Missing gic-ref property\n");
		goto err_notifier;
	}

	g_irq_domain = irq_find_host(target_np);
	if (!g_irq_domain) {
		pr_err("No IRQ domain found\n");
		goto err_notifier;
	}

	g_dist_base = of_iomap(target_np, 0);
	if (!g_dist_base) {
		pr_err("Failed to of_iomap!\n");
		iounmap(g_dist_base);
		g_dist_base = NULL;
		goto err_notifier;
	}
#endif

	ret = register_trace_device_pm_callback_start(sys_pm_timer_point_start, NULL);
	if (ret)
		pr_err("sys pm register start trace fail!\n");

	ret = register_trace_device_pm_callback_end(sys_pm_timer_point_end, NULL);
	if (ret) {
		pr_err("sys pm register end trace fail!\n");
		unregister_trace_device_pm_callback_start(sys_pm_timer_point_start, NULL);
	}

	return 0;

err_notifier:
	unregister_pm_notifier(&g_pm_notifier_nb);
#else
	return 0;
#endif
err_ulp:
#ifdef CONFIG_XRING_SYS_PM_ULTRA_LOW_POWER
	if (g_ultra_low_power_fea_en)
		sysfs_remove_file(&dev->dev.kobj, &(ultra_low_power_attr.attr));
#endif
err_unmap:
	x_sys_pm_iounmap();
err_sysfs:
	kobject_put(g_sleep_stats_kobject);

	return ret;
}
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
static int x_sys_pm_remove(struct platform_device *dev)
#else
static void x_sys_pm_remove(struct platform_device *dev)
#endif
{
	unregister_pm_notifier(&g_pm_notifier_nb);
#ifdef CONFIG_XRING_SYS_PM_ULTRA_LOW_POWER
	if (g_ultra_low_power_fea_en)
		sysfs_remove_file(&dev->dev.kobj, &(ultra_low_power_attr.attr));
#endif
	x_sys_pm_iounmap();

#if IS_ENABLED(CONFIG_XRING_SYS_PM_DFX)
	x_sys_pm_dfx_deinit();
	sysfs_remove_file(&dev->dev.kobj, &(pm_attr.attr));
#endif

	kobject_put(g_sleep_stats_kobject);

#if IS_ENABLED(CONFIG_XRING_SYS_PM_GIC_DFX)
	if (g_dist_base) {
		iounmap(g_dist_base);
		g_dist_base = NULL;
	}
#endif

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
	return 0;
#endif
}

#if IS_ENABLED(CONFIG_XRING_SYS_PM_S2IDLE)
static int its_pm_suspend(void)
{
	its_save_disable();
	return 0;
}

static void its_pm_resume(void)
{
	its_restore_enable();
}

static struct x_s2idle_ops its_pm_s2idle_ops = {
	.suspend = its_pm_suspend,
	.resume = its_pm_resume,
};
#endif

static const struct of_device_id x_sys_pm_match_table[] = {
	{ .compatible = "xring,x_sys_pm" },
	{},
};

static struct platform_driver x_sys_pm_driver = {
	.driver = {
		.name = "x_sys_pm",
		.of_match_table = x_sys_pm_match_table,
		.pm = &x_sys_pm_ops,
	},
	.probe = x_sys_pm_probe,
	.remove = x_sys_pm_remove,
};

static int __init x_sys_pm_init(void)
{
	int ret;

	ret = platform_driver_register(&x_sys_pm_driver);
	if (ret) {
		x_sys_pm_print(NULL, "platdrv register failed, %d\n", ret);
		return ret;
	}

#if IS_ENABLED(CONFIG_XRING_SYS_PM_S2IDLE)
	register_s2idle_ops(&its_pm_s2idle_ops);
#endif

	pr_info("init success\n");
	return 0;
}

static void __exit x_sys_pm_exit(void)
{
#if IS_ENABLED(CONFIG_XRING_SYS_PM_S2IDLE)
	unregister_s2idle_ops(&its_pm_s2idle_ops);
#endif

	platform_driver_unregister(&x_sys_pm_driver);
}

module_init(x_sys_pm_init);
module_exit(x_sys_pm_exit);

MODULE_AUTHOR("Xu Peng <xupeng9@xiaomi.com>");
MODULE_DESCRIPTION("xring sys pm driver");
MODULE_LICENSE("GPL");
MODULE_SOFTDEP("pre: xr_doze");
