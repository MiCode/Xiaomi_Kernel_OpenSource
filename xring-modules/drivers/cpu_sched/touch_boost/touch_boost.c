// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 */

#include <linux/module.h>
#include <linux/init.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/bitmap.h>
#include <linux/cpu.h>
#include <linux/hrtimer.h>
#include <linux/gpio.h>
#include <linux/of_gpio.h>
#include <linux/interrupt.h>
#include <trace/events/irq.h>
#include <soc/xring/xr_cpuidle.h>
#include <linux/topology.h>
#include <linux/version.h>

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
#include "../walt/walt.h"
#else
#include "walt.h"
#endif

#define CREATE_TRACE_POINTS
#include "touch_boost_trace.h"

#define GIC_V3_NAME "GICv3"
#define MODE_RW 0640
#define IRQ_ARG_NUM 4  /* irq_type, spi or irq, lim_ns, cpumask */

/* SPI is hwirq, IRQ is virq */
#define MIN_SPI 32
#define MAX_SPI 2047
#define MIN_IRQ 0
#define MAX_IRQ 1023

#define BOOST_CPUIDLE_DEPTH 0
#define UNBOOST_CPUIDLE_DEPTH 3

#define FRAME_INTERVAL_60FPS_NS 16670000LL  /* 60fps frame interval in nanoseconds */

enum irq_type_t {
	IRQ_TYPE_SPI,
	IRQ_TYPE_IRQ,
	IRQ_TYPE_NUM,
};


struct irq_config_t {
	int tag[IRQ_TYPE_NUM];
	u32 lim_ns;
	u32 freq_boost_cpumask;
};

struct idle_boost_handle_t {
	struct device *dev;
	int cpu;
	struct hrtimer timer;
	bool boosted;
	int trigger_irq;
};

struct freq_boost_handle_t {
	struct hrtimer timer;
	bool boosted;
	bool initialized;
	int id;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
	struct __call_single_data csd;
#else
	call_single_data_t csd;
#endif
};

static struct irq_chip *g_gic_chip;
static DEFINE_PER_CPU(struct idle_boost_handle_t, g_boost_handle);
static struct freq_boost_handle_t g_cluster_freq[MAX_CLUSTERS];
static DEFINE_PER_CPU(struct freq_boost_handle_t *, g_freq_boost_handle);
static DECLARE_BITMAP(g_spi_bitmap, MAX_SPI + 1);
static DECLARE_BITMAP(g_irq_bitmap, MAX_IRQ + 1);
static bool g_disable_spi_match = true;
static u32 g_irq_num_max;  /* decided by dts */
static struct irq_config_t *g_irq_config;
static u64 last_irq_time;

static DEFINE_MUTEX(config_mutex);

static struct irq_config_t *find_slot(enum irq_type_t irq_type, int tag_val)
{
	int i;

	for (i = 0; i < g_irq_num_max; ++i) {
		if (g_irq_config[i].tag[irq_type] == tag_val)
			return &g_irq_config[i];
	}

	return NULL;
}

static int update_slot(
	struct device *dev, enum irq_type_t irq_type, struct irq_config_t *new_slot)
{
	struct irq_config_t *empty_slot = NULL;
	int i;

	for (i = 0; i < g_irq_num_max; ++i) {
		/* record the first empty slot */
		if (!empty_slot && g_irq_config[i].lim_ns == 0)
			empty_slot = &g_irq_config[i];

		if (g_irq_config[i].tag[irq_type] == new_slot->tag[irq_type] && g_irq_config[i].lim_ns != 0) {
			/* slot found, update it */
			g_irq_config[i] = new_slot->lim_ns ? *new_slot : (struct irq_config_t){0};
			return 0;
		}
	}

	if (new_slot->lim_ns) {
		if (empty_slot == NULL) {
			dev_err(dev, "Cannot config more than %u irqs!\n", g_irq_num_max);
			return -ENOMEM;
		}
		/* insert to the empty slot */
		*empty_slot = *new_slot;
		return 0;
	}

	dev_err(dev, "Failed to find a slot to clear!\n");
	return -1;
}

static int update_config(struct device *dev, u32 args[IRQ_ARG_NUM])
{
	enum irq_type_t irq_type = args[0];
	u32 spi_or_irq = args[1];
	u32 lim_ns = args[2];
	u32 freq_boost_cpumask = args[3];

	struct irq_config_t new_slot = {0};
	u32 min_spi_or_irq, max_spi_or_irq;
	int ret;

	if (irq_type < 0 || irq_type >= IRQ_TYPE_NUM) {
		dev_err(dev, "Invalid irq type!\n");
		return -EINVAL;
	}

	if (irq_type == IRQ_TYPE_SPI) {
		min_spi_or_irq = MIN_SPI;
		max_spi_or_irq = MAX_SPI;
	} else {
		min_spi_or_irq = MIN_IRQ;
		max_spi_or_irq = MAX_IRQ;
	}

	if (spi_or_irq < min_spi_or_irq || spi_or_irq > max_spi_or_irq) {
		dev_err(dev, "%s must be in [%d ... %d]\n",
			irq_type == IRQ_TYPE_SPI ? "SPI" : "IRQ",
			min_spi_or_irq, max_spi_or_irq);
		return -EINVAL;
	}

	new_slot.tag[irq_type] = spi_or_irq;
	new_slot.lim_ns = lim_ns;
	new_slot.freq_boost_cpumask = freq_boost_cpumask;

	if (lim_ns) {
		ret = update_slot(dev, irq_type, &new_slot);
		if (ret)
			return ret;

		smp_wmb();  /* ensure slot updated, then set bit */

		if (irq_type == IRQ_TYPE_SPI)
			set_bit(spi_or_irq, g_spi_bitmap);
		else
			set_bit(spi_or_irq, g_irq_bitmap);
	} else {
		if (irq_type == IRQ_TYPE_SPI)
			clear_bit(spi_or_irq, g_spi_bitmap);
		else
			clear_bit(spi_or_irq, g_irq_bitmap);

		smp_wmb();  /* ensure bit cleared, then clear slot */

		ret = update_slot(dev, irq_type, &new_slot);
	}

	g_disable_spi_match = bitmap_empty(g_spi_bitmap, MAX_SPI);

	return ret;
}

static ssize_t config_show(
	struct device *dev, struct device_attribute __maybe_unused *attr, char *buf)
{
	char *buf_p = buf;
	int i, irq_type;

	mutex_lock(&config_mutex);
	for (i = 0; i < g_irq_num_max; ++i) {
		if (g_irq_config[i].lim_ns == 0)
			continue;

		irq_type = g_irq_config[i].tag[IRQ_TYPE_SPI] ? IRQ_TYPE_SPI : IRQ_TYPE_IRQ;
		buf_p += scnprintf(
			buf_p, PAGE_SIZE - (buf_p - buf),
			"%s %d lim_ns %u freq_boost_cpumask 0x%x\n",
			irq_type == IRQ_TYPE_SPI ? "SPI" : "IRQ",
			g_irq_config[i].tag[irq_type], g_irq_config[i].lim_ns,
			g_irq_config[i].freq_boost_cpumask);
	}
	mutex_unlock(&config_mutex);

	return strlen(buf);
}

static ssize_t config_store(
	struct device *dev, struct device_attribute __maybe_unused *attr,
	const char *buf, size_t count)
{
	char *tmp_buf = NULL;
	char *p = NULL;
	char *token = NULL;
	u32 arg[IRQ_ARG_NUM];
	int i;
	int ret = 0;

	tmp_buf = kstrdup(buf, GFP_KERNEL);
	if (!tmp_buf)
		return -ENOMEM;

	p = tmp_buf;

	for (i = 0; i < IRQ_ARG_NUM; ++i) {
		token = strsep(&p, " ");
		if (!token) {
			dev_err(dev, "Failed: no arg[%d]\n", i);
			goto end_free;
		}
		ret = kstrtou32(token, 0, &arg[i]);
		if (ret) {
			dev_err(dev, "Failed: arg[%d] is not u32\n", i);
			goto end_free;
		}
	}

	mutex_lock(&config_mutex);
	ret = update_config(dev, arg);
	mutex_unlock(&config_mutex);

end_free:
	kfree(tmp_buf);
	return count;
}
static DEVICE_ATTR(config, MODE_RW, config_show, config_store);

static struct attribute *g_touch_boost_attrs[] = {
	&dev_attr_config.attr,
	NULL,
};

static struct attribute_group g_touch_boost_attr_group = {
	.attrs = g_touch_boost_attrs,
};

static struct irq_config_t *get_configured_global(int irq)
{
	if (!test_bit(irq, g_irq_bitmap))
		return NULL;
	/* do memory barrier */
	smp_rmb();
	return find_slot(IRQ_TYPE_IRQ, irq);
}

static struct irq_config_t *get_configured_spi(int irq)
{
	struct irq_data *data = irq_get_irq_data(irq);
	struct irq_chip *chip = irq_data_get_irq_chip(data);

	if (g_gic_chip) {
		if (g_gic_chip == chip)
			goto is_gic_v3;
		else
			return NULL;
	}

	if (!chip)
		return NULL;

	if (strcmp(chip->name, GIC_V3_NAME) == 0) {
		g_gic_chip = chip;
		goto is_gic_v3;
	}

	return NULL;

is_gic_v3:
	if (!test_bit(data->hwirq, g_spi_bitmap))
		return NULL;

	/* do memory barrier */
	smp_rmb();
	return find_slot(IRQ_TYPE_SPI, data->hwirq);
}

static void cpufreq_boost_set(int cpu, bool boost)
{
	struct rq *rq = cpu_rq(cpu);
	unsigned long flags;

	raw_spin_lock_irqsave(&rq->__lock, flags);
	xresgov_run_callback(cpu, boost ? WALT_IRQ_BOOST : WALT_IRQ_UNBOOST);
	raw_spin_unlock_irqrestore(&rq->__lock, flags);
}

static void unboost_idle_cpu(struct hrtimer *timer)
{
	struct idle_boost_handle_t *handle = container_of(
		timer, struct idle_boost_handle_t, timer);
	int cpu = handle->cpu;

	if (handle->boosted) {
		handle->boosted = false;
#if IS_ENABLED(CONFIG_XRING_CPUIDLE)
		cpuidle_set_allowed_depth(cpu, UNBOOST_CPUIDLE_DEPTH, IDLE_CLIENT_BOOST);
#endif
	} else {
		dev_err_ratelimited(
			handle->dev, "cpu%d not idle_boosted but timer active\n", cpu);
	}

	trace_idle_boost_end(cpu);
}

static void unboost_freq_cpu(struct freq_boost_handle_t *handle)
{
	int cpu = smp_processor_id();

	if (handle->boosted) {
		handle->boosted = false;
		cpufreq_boost_set(cpu, false);
	} else {
		dev_err_ratelimited(
			per_cpu(g_boost_handle, cpu).dev,
			"cluster%d not freq_boosted but timer active\n",
			handle->id);
	}

	trace_freq_boost_end(handle->id);
}

static enum hrtimer_restart idle_timer_callback(struct hrtimer *timer)
{
	unboost_idle_cpu(timer);
	return HRTIMER_NORESTART;
}

static enum hrtimer_restart freq_timer_callback(struct hrtimer *timer)
{
	struct freq_boost_handle_t *handle = container_of(
		timer, struct freq_boost_handle_t, timer);

	unboost_freq_cpu(handle);
	return HRTIMER_NORESTART;
}

static void boost_freq_cpu(void *info)
{
	struct irq_config_t *configured_irq = (struct irq_config_t *)info;
	int cpu = smp_processor_id();
	struct freq_boost_handle_t *handle = per_cpu(g_freq_boost_handle, cpu);
	ktime_t ktime = ktime_set(0, configured_irq->lim_ns);
	ktime_t remain = hrtimer_get_remaining(&handle->timer);

	if (ktime_compare(remain, ktime) >= 0)
		return;

	/* Cancel old timer if still running, to avoid double unboost */
	hrtimer_cancel(&handle->timer);

	if (!handle->boosted) {
		handle->boosted = true;
		cpufreq_boost_set(cpu, true);
	}

	trace_freq_boost_start(handle->id, cpu, configured_irq->lim_ns);

	/* Always (re)start the timer to extend the boost window */
	hrtimer_start(&handle->timer, ktime, HRTIMER_MODE_REL_PINNED);
}

static void boost_idle_cpu(void *info)
{
	struct irq_config_t *configured_irq = (struct irq_config_t *)info;
	int cpu = smp_processor_id();
	struct idle_boost_handle_t *handle = &per_cpu(g_boost_handle, cpu);
	ktime_t ktime;

	ktime = ktime_set(0, configured_irq->lim_ns);
	hrtimer_start(&handle->timer, ktime, HRTIMER_MODE_REL_PINNED);

	if (!handle->boosted) {
		handle->boosted = true;
#if IS_ENABLED(CONFIG_XRING_CPUIDLE)
		cpuidle_set_allowed_depth(cpu, BOOST_CPUIDLE_DEPTH, IDLE_CLIENT_BOOST);
#endif
	}

	if (!trace_idle_boost_start_enabled())
		return;

	trace_idle_boost_start(
		configured_irq->tag[IRQ_TYPE_SPI], handle->trigger_irq, configured_irq->lim_ns,
		cpu);
}

static void trace_irqentry_callback(void *data, int irq, struct irqaction *action)
{
	struct irq_config_t *configured_irq = NULL;
	struct idle_boost_handle_t *idle_handle = NULL;
	struct freq_boost_handle_t *freq_handle;
	int cpu = smp_processor_id();
	u64 now;
	u64 delta_ns;

	configured_irq = get_configured_global(irq);
	if (unlikely(!configured_irq && !g_disable_spi_match))
		configured_irq = get_configured_spi(irq);
	if (!configured_irq)
		return;

	/* Filter out interrupts with interval > frame interval */
	now = ktime_get_ns();
	delta_ns = now - last_irq_time;
	last_irq_time = now;
	if (delta_ns > FRAME_INTERVAL_60FPS_NS)
		return;

	idle_handle = &per_cpu(g_boost_handle, cpu);
	idle_handle->trigger_irq = irq;

	/* always idle boost current cpu */
	boost_idle_cpu(configured_irq);

	/* freq boost: per-cluster shared timer */
	if (!configured_irq->freq_boost_cpumask) {
		/* freq boost current cpu's cluster */
		boost_freq_cpu(configured_irq);
		return;
	}

	/* freq boost by freq_boost_cpumask */
	for_each_possible_cpu(cpu) {
		if (((1 << cpu) & configured_irq->freq_boost_cpumask)) {
			freq_handle = per_cpu(g_freq_boost_handle, cpu);
			freq_handle->csd.func = boost_freq_cpu;
			freq_handle->csd.info = configured_irq;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
			smp_call_function_single_async(cpu, &freq_handle->csd);
#else
			smp_call_function_single_async(cpu, (call_single_data_t *)&freq_handle->csd);
#endif
		}
	}
}

static int parse_dts_config(struct device *dev)
{
	struct device_node *np = dev->of_node;
	u32 *arg_array = NULL;
	u32 i;
	int arg_num, ret;

	ret = of_property_read_u32(np, "irq_num_max", &g_irq_num_max);
	if (ret) {
		dev_err(dev, "Failed to get irq_num_max in dts!\n");
		return ret;
	}

	if (g_irq_num_max == 0) {
		dev_err(dev, "irq_num_max in dts cannot be 0!\n");
		return -EINVAL;
	}

	g_irq_config = devm_kzalloc(dev, g_irq_num_max * sizeof(struct irq_config_t), GFP_KERNEL);
	if (!g_irq_config)
		return -ENOMEM;

	arg_num = of_property_count_u32_elems(np, "irq_config");
	if (arg_num < 0 || arg_num % IRQ_ARG_NUM) {
		dev_err(dev, "Bad irq_config in dts!\n");
		return -EINVAL;
	}

	if (arg_num == 0)
		return 0;

	arg_array = kcalloc(arg_num, sizeof(u32), GFP_KERNEL);
	if (!arg_array)
		return -ENOMEM;

	ret = of_property_read_u32_array(np, "irq_config", arg_array, arg_num);
	if (ret) {
		dev_err(dev, "Failed to get u32 array irq_config in dts!\n");
		goto free_array;
	}

	for (i = 0; i < arg_num; i += IRQ_ARG_NUM) {
		if (arg_array[i] == IRQ_TYPE_IRQ) {
			ret = of_get_named_gpio(np, "boost-gpio", arg_array[i+1]);
			if (ret < 0)
				continue;

			arg_array[i+1] = gpio_to_irq(ret);
		}

		update_config(dev, arg_array + i);
	}

	ret = 0;

free_array:
	kfree(arg_array);
	return ret;
}

static int touch_boost_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct idle_boost_handle_t *idle_handle = NULL;
	struct freq_boost_handle_t *freq_handle = NULL;
	int cpu, cluster_id;
	int ret = 0;

	ret = parse_dts_config(dev);
	if (ret) {
		dev_err(dev, "parse dts config failed\n");
		return ret;
	}

	/* Init per-CPU idle boost timers */
	for_each_possible_cpu(cpu) {
		idle_handle = &per_cpu(g_boost_handle, cpu);
		idle_handle->dev = dev;
		idle_handle->cpu = cpu;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
		hrtimer_init(
			&idle_handle->timer,
			CLOCK_MONOTONIC, HRTIMER_MODE_REL_PINNED);
		idle_handle->timer.function = idle_timer_callback;
#else
		hrtimer_setup(
			&idle_handle->timer, idle_timer_callback,
			CLOCK_MONOTONIC, HRTIMER_MODE_REL_PINNED);
#endif
	}

	/* Init per-cluster freq boost timers using cpu_topology */
	for_each_possible_cpu(cpu) {
		cluster_id = topology_cluster_id(cpu);
		if (cluster_id < 0 || cluster_id >= MAX_CLUSTERS) {
			dev_err(dev, "Invalid cluster_id %d for cpu%d\n",
				cluster_id, cpu);
			continue;
		}

		/* Only init cluster once (when first cpu of cluster arrives) */
		if (g_cluster_freq[cluster_id].initialized) {
			per_cpu(g_freq_boost_handle, cpu) = &g_cluster_freq[cluster_id];
			continue;
		}

		freq_handle = &g_cluster_freq[cluster_id];
		freq_handle->initialized = true;
		freq_handle->id = cluster_id;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
		hrtimer_init(
			&freq_handle->timer,
			CLOCK_MONOTONIC, HRTIMER_MODE_REL_PINNED);
		freq_handle->timer.function = freq_timer_callback;
#else
		hrtimer_setup(
			&freq_handle->timer, freq_timer_callback,
			CLOCK_MONOTONIC, HRTIMER_MODE_REL_PINNED);
#endif

		per_cpu(g_freq_boost_handle, cpu) = &g_cluster_freq[cluster_id];
	}

	ret = register_trace_irq_handler_entry(trace_irqentry_callback, NULL);
	if (ret) {
		dev_err(dev, "Failed to register irq handler entry!\n");
		return ret;
	}

	ret = sysfs_create_group(&dev->kobj, &g_touch_boost_attr_group);
	if (ret) {
		dev_err(dev, "Failed to create sysfs group!\n");
		unregister_trace_irq_handler_entry(trace_irqentry_callback, NULL);
		return ret;
	}

	return 0;
}

static const struct of_device_id g_touch_boost_of_match[] = {
	{
		.compatible = "xring,touch_boost",
	},
	{},
};
MODULE_DEVICE_TABLE(of, g_touch_boost_of_match);

static struct platform_driver g_touch_boost_driver = {
	.probe = touch_boost_probe,
	.driver = {
		.name = "touch_boost",
		.owner = THIS_MODULE,
		.of_match_table = of_match_ptr(g_touch_boost_of_match),
	},
};

static int __init touch_boost_init(void)
{
	return platform_driver_register(&g_touch_boost_driver);
}
module_init(touch_boost_init);

MODULE_AUTHOR("Aoyang Yan <yanaoyang@xiaomi.com>");
MODULE_DESCRIPTION("XRing L3 Touch Boost Driver");
MODULE_LICENSE("GPL v2");
