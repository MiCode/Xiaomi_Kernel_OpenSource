// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */

#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/cpu.h>
#include <linux/cpufreq.h>
#include <linux/devfreq.h>
#include <linux/pm_qos.h>
#include <linux/slab.h>
#include <linux/suspend.h>
#include <linux/of.h>
#include <linux/workqueue.h>
#include <linux/notifier.h>
#include <linux/suspend.h>
#include <soc/xring/xr_pmic.h>
#include <soc/xring/xr-pmic-spmi.h>
#include <bcl/bcl_common.h>
#include "xr_bcl.h"
#include "bcl_internal.h"
#include "bcl_private.h"
#define CREATE_TRACE_POINTS
#include "bcl_trace.h"
#include "cpu_hotplug_vote.h"
#include "inc/mca/strategy/strategy_fg_class.h"

static struct devfreq *gpu_top_dev;
static struct devfreq *gpu_core_dev;
static struct devfreq *npu_dev;
static struct xr_gpuhp_bcl_ops *gpuhp_bcl_ops;
static struct bcl_drv *g_bcl;

static int bcl_pm_notify(struct notifier_block *nb,
			 unsigned long mode, void *_unused)
{
	struct bcl_drv *bcl = container_of(nb, struct bcl_drv, pm_notifier);

	switch (mode) {
	case PM_SUSPEND_PREPARE:
		cancel_delayed_work_sync(&bcl->work);
		break;
	case PM_POST_SUSPEND:
		schedule_delayed_work(&bcl->work, 0);
		break;
	default:
		break;
	}
	return NOTIFY_OK;
}

static int bcl_cpu_hotplug_vote(int cpu, bool online)
{
	int ret;

	ret = cpu_hotplug_vote(VOTER_BCL, cpu, online);
	if (ret)
		pr_err("CPU core_id %d bcl vote %u fail\n", cpu, online);

	return ret;
}

int xr_gpuhp_bcl_ops_register(struct xr_gpuhp_bcl_ops *ops)
{
	if (!ops) {
		pr_err("gpuhp bcl register:ops is null\n");
		return -ENOMEM;
	}

	gpuhp_bcl_ops = ops;

	return 0;
}
EXPORT_SYMBOL(xr_gpuhp_bcl_ops_register);

void xr_gpuhp_bcl_ops_unregister(void)
{
	gpuhp_bcl_ops = NULL;
	if (g_bcl)
		flush_delayed_work(&g_bcl->work);
}
EXPORT_SYMBOL(xr_gpuhp_bcl_ops_unregister);

static int bcl_gpu_hotplug_vote(unsigned int core_mask_index)
{
	int ret;
	struct xr_gpuhp_bcl_ops *gpu_ops;

	gpu_ops = gpuhp_bcl_ops;
	if (!gpu_ops) {
		pr_err("gpuhp bcl ops not init!\n");
		return -ENOMEM;
	}

	ret = gpu_ops->update_hotplug_coremask(gpu_ops->data, core_mask_index);
	if (ret)
		pr_err("gpuhp bcl update coremask fail %d!\n", ret);

	return ret;
}

/**
 * bcl_find_policy - Matching policy based on current power
 * @bcl: BCL struct
 * @power: Current power supply capacity (watts)
 *
 * Traverse the policy list and return the first policy whose power_limit >= power.
 * If no match is found, return NULL (no limit).
 */
static struct bcl_policy *bcl_find_policy(struct bcl_drv *bcl,
					  unsigned int power)
{
	struct bcl_policy *policy = NULL;
	struct bcl_policy *candidate = NULL;
	struct bcl_policy *current_policy = bcl->current_policy;

	list_for_each_entry(policy, &bcl->policies, node) {
		if (power <= policy->power_limit) {
			candidate = policy;
			break;
		}
	}

	/* If no matching strategy is available, return NULL (unrestricted) */
	if (!candidate)
		return NULL;

	/* On first run or if there is currently no policy, proceed directly to the candidate list */
	if (!current_policy)
		return candidate;

	if (candidate->power_limit > current_policy->power_limit) {
		/*
		 * Power increase: Switching will only occur if the current
		 * threshold plus the current hysteresis is exceeded
		 */
		if (power > current_policy->power_limit + current_policy->hysteresis)
			return candidate;
		else
			return current_policy;
	} else if (candidate->power_limit < current_policy->power_limit) {
		/* Power drop: Direct switching (no hysteresis) */
		return candidate;
	}

	/* If the thresholds are equal, maintain the current value */
	return current_policy;
}

/**
 * bcl_apply_cpu_policy - Apply CPU frequency limiting/core hotplug policy
 * @bcl: BCL struct
 * @policy: The strategy to be applied (not empty)
 *
 * Operations are performed based on policy->cpu_ops and policy->cpu_freq_limits,
 * automatically handling core insertion (when switching from core removal state
 * to non-core removal state) and core removal,
 * and setting corresponding frequency limits.
 */
static int bcl_apply_cpu_policy(struct bcl_drv *bcl,
				 struct bcl_policy *policy)
{
	int cpu;
	int ret = 0;
	int fail_count = 0;
	unsigned int action, freq;

	for_each_possible_cpu(cpu) {
		if (cpu >= bcl->nr_cpu_cores)
			break;

		action = policy->cpu_ops[cpu];
		freq = policy->cpu_freq_limits[cpu];

		switch (action) {
		case CPU_ACTION_UNLIMITED:
			/* Cancel frequency limiting */
			ret = freq_qos_update_request(&bcl->cpu_qos_req[cpu],
				PM_QOS_MAX_FREQUENCY_DEFAULT_VALUE);
			if (ret < 0) {
				dev_err(bcl->dev, "cpu[%d] freq_qos_update_request %u fail, %d\n",
					cpu, PM_QOS_MAX_FREQUENCY_DEFAULT_VALUE, ret);
				fail_count++;
			}
			if (!bcl->cpu_vote_online[cpu]) {
				ret = bcl_cpu_hotplug_vote(cpu, VOTE_ONLINE);
				if (ret) {
					dev_err(bcl->dev, "cpu[%d] bcl_cpu_hotplug_vote %u fail, %d\n", cpu, VOTE_ONLINE, ret);
					fail_count++;
				} else {
					bcl->cpu_vote_online[cpu] = true;
				}
			}
			break;
		case CPU_ACTION_FREQ_LIMIT:
			/* Voting frequency limit */
			if (freq > 0) {
				ret = freq_qos_update_request(&bcl->cpu_qos_req[cpu], freq);
				if (ret < 0) {
					dev_err(bcl->dev, "cpu[%d] freq_qos_update_request %u fail, %d\n",
						cpu, freq, ret);
					fail_count++;
				}
			}
			/* Frequency limiting requires the CPU core to be online */
			if (!bcl->cpu_vote_online[cpu]) {
				ret = bcl_cpu_hotplug_vote(cpu, VOTE_ONLINE);
				if (ret) {
					dev_err(bcl->dev, "cpu[%d] bcl_cpu_hotplug_vote %u fail, %d\n", cpu, VOTE_ONLINE, ret);
					fail_count++;
				} else {
					bcl->cpu_vote_online[cpu] = true;
				}
			}
			break;
		case CPU_ACTION_HOTPLUG:
			/* Offline voting */
			if (bcl->cpu_vote_online[cpu]) {
				ret = bcl_cpu_hotplug_vote(cpu, VOTE_OFFLINE);
				if (ret) {
					dev_err(bcl->dev, "cpu[%d] bcl_cpu_hotplug_vote %u fail, %d\n", cpu, VOTE_OFFLINE, ret);
					fail_count++;
				} else {
					bcl->cpu_vote_online[cpu] = false;
				}
			}
			break;
		default:
			break;
		}
	}
	if (fail_count) {
		dev_err(bcl->dev, "%s fail count %d\n", __func__, fail_count);
		return -1;
	}

	return 0;
}

/**
 * bcl_apply_gpu_policy - Apply GPU frequency limiting/core hotplug policy
 * @bcl: BCL struct
 * @policy: The policy to be applied (can be NULL, indicating no restrictions)
 *
 * Both frequency limiting and core hotplug are handled independently.
 */
static int bcl_apply_gpu_policy(struct bcl_drv *bcl,
				 struct bcl_policy *policy)
{
	unsigned int target_online;
	int ret_freq, ret_hp;
	int fail_count = 0;

	/* Frequency limiting */
	if (policy && policy->gpu_freq_limit > 0) {
		ret_freq = dev_pm_qos_update_request(&bcl->gpu_top_qos_req, policy->gpu_freq_limit);
		if (ret_freq < 0) {
			dev_err(bcl->dev, "gpu top dev_pm_qos_update_request %u fail, %d\n",
				policy->gpu_freq_limit, ret_freq);
			fail_count++;
		}
		ret_freq = dev_pm_qos_update_request(&bcl->gpu_core_qos_req, policy->gpu_freq_limit);
		if (ret_freq < 0) {
			dev_err(bcl->dev, "gpu core dev_pm_qos_update_request %u fail, %d\n",
				policy->gpu_freq_limit, ret_freq);
			fail_count++;
		}
	} else {
		ret_freq = dev_pm_qos_update_request(&bcl->gpu_top_qos_req, PM_QOS_MAX_FREQUENCY_DEFAULT_VALUE);
		if (ret_freq < 0) {
			dev_err(bcl->dev, "gpu top dev_pm_qos_update_request %u fail, %d\n",
				PM_QOS_MAX_FREQUENCY_DEFAULT_VALUE, ret_freq);
			fail_count++;
		}

		ret_freq = dev_pm_qos_update_request(&bcl->gpu_core_qos_req, PM_QOS_MAX_FREQUENCY_DEFAULT_VALUE);
		if (ret_freq < 0) {
			dev_err(bcl->dev, "gpu core dev_pm_qos_update_request %u fail, %d\n",
				PM_QOS_MAX_FREQUENCY_DEFAULT_VALUE, ret_freq);
			fail_count++;
		}
	}

	/* core hotplug */
	if (policy && policy->gpu_core_reserved > 0 &&
	    policy->gpu_core_reserved <= bcl->nr_gpu_cores)
		target_online = policy->gpu_core_reserved;
	else
		target_online = bcl->nr_gpu_cores;

	if (target_online == bcl->gpu_cores_online)
		return fail_count ? -1 : 0;

	ret_hp = bcl_gpu_hotplug_vote(target_online);
	if (ret_hp)
		dev_err(bcl->dev, "bcl_gpu_hotplug_vote %u fail, %d\n", target_online, ret_hp);
	else
		bcl->gpu_cores_online = target_online;

	if (fail_count || ret_hp)
		return -1;

	return 0;
}

/**
 * bcl_apply_npu_policy - Apply the npu policy
 * @bcl: BCL struct
 * @policy: The policy to be applied (can be NULL, indicating no restrictions)
 */
static int bcl_apply_npu_policy(struct bcl_drv *bcl,
				 struct bcl_policy *policy)
{
	int ret;
	int fail_count = 0;

	if (policy && policy->npu_freq_limit > 0) {
		ret = dev_pm_qos_update_request(&bcl->npu_qos_req, policy->npu_freq_limit);
		if (ret < 0) {
			dev_err(bcl->dev, "Failed to update NPU max freq: %d\n", ret);
			fail_count++;
		}
	} else {
		ret = dev_pm_qos_update_request(&bcl->npu_qos_req, PM_QOS_MAX_FREQUENCY_DEFAULT_VALUE);
		if (ret < 0) {
			dev_err(bcl->dev, "Failed to update NPU unlimit freq\n");
			fail_count++;
		}
	}

	return fail_count ? -1 : 0;
}

static void bcl_dfx_record(struct bcl_drv *bcl)
{
	int volt, ret;
	unsigned int reg_a, reg_b;

	ret = strategy_class_fg_ops_get_voltage(&volt);
	if (ret) {
		pr_err("Failed to get bcl battery voltage %d!\n", ret);
		return;
	}

	if (bcl->battery_volt == volt)
		return;

	volt /= 10;
	reg_a = volt & 0xFF;
	reg_b = (volt >> 8) & 0xF;

	ret += xr_pmic_reg_write(BCL_BAT_VOLT1_MPMIC_ADDR1, reg_a);
	ret += xr_pmic_reg_write(BCL_BAT_VOLT2_MPMIC_ADDR2, reg_b);
	if (ret) {
		pr_err("Failed to set mpmic bcl volt %d\n", ret);
		return;
	}

	bcl->battery_volt = volt;
}

int bcl_dfx_read(void)
{
	int ret = 0;
	unsigned int reg_a, reg_b;

	ret += xr_pmic_reg_read(BCL_BAT_VOLT1_MPMIC_ADDR1, &reg_a);
	ret += xr_pmic_reg_read(BCL_BAT_VOLT2_MPMIC_ADDR2, &reg_b);
	if (ret) {
		pr_err("Failed to get mpmic bcl volt %d\n", ret);
		return 0;
	}
	reg_a &= 0xFF;
	reg_b &= 0xF;
	return (reg_b << 8) | reg_a;
}

/**
 * bcl_apply_policy - Apply the whole policy
 * @bcl: BCL struct
 * @policy: The policy to be applied (can be NULL, indicating no restrictions)
 *
 * When policy is NULL, all CPUs/GPUs/NPUs are set to an unrestricted state.
 */
int bcl_apply_policy(struct bcl_drv *bcl, struct bcl_policy *policy)
{
	int ret = 0;

	if (!bcl)
		return -EINVAL;

	/* Prevent concurrent requests from the sysfs force_policy node */
	if (bcl->current_policy == policy)
		return 0;

	if (policy) {
		ret += bcl_apply_cpu_policy(bcl, policy);
		ret += bcl_apply_gpu_policy(bcl, policy);
		ret += bcl_apply_npu_policy(bcl, policy);
		trace_bcl_policy_applied(policy->power_limit);
	} else {
		/* No match policy: Restore default settings (unrestricted) */
		int cpu;

		/* Online All CPUs and cancel frequency-limite */
		for_each_possible_cpu(cpu) {
			if (cpu >= bcl->nr_cpu_cores)
				break;
			freq_qos_update_request(&bcl->cpu_qos_req[cpu],
				PM_QOS_MAX_FREQUENCY_DEFAULT_VALUE);
			if (!bcl->cpu_vote_online[cpu]) {
				bcl_cpu_hotplug_vote(cpu, true);
				bcl->cpu_vote_online[cpu] = true;
			}
		}
		/* Online GPUs and cancel frequency-limite */
		bcl_apply_gpu_policy(bcl, NULL);
		/* Cancel NPU frequency-limite  */
		bcl_apply_npu_policy(bcl, NULL);
		trace_bcl_policy_applied(0);
	}

	bcl_dfx_record(bcl);

	if (ret == 0) {
		bcl->current_policy = policy;
		dev_info(bcl->dev, "soc:%d tp:%d cl:%d vl:%d powern:%d powerl:%d ad:%d dp:%d cm:%d\n",
			bcl->battery_soc, bcl->battery_temp, bcl->battery_cycles,
			bcl->battery_volt, bcl->power_now, policy ? policy->power_limit : 0,
			bcl->audio_power, bcl->display_power, bcl->camera_power);
	}

	return ret;
}

static int gpu_npu_devfreq_available(struct bcl_drv *bcl)
{
	int ret = 0;

	if (!gpu_top_dev) {
		gpu_top_dev = devfreq_get_devfreq_by_phandle(bcl->dev, "gpu_top", 0);
		if (IS_ERR(gpu_top_dev)) {
			gpu_top_dev = NULL;
			dev_warn(bcl->dev, "GPU top devfreq still unavailable\n");
			return -EAGAIN;
		}

		ret = dev_pm_qos_add_request(gpu_top_dev->dev.parent, &bcl->gpu_top_qos_req,
				DEV_PM_QOS_MAX_FREQUENCY, PM_QOS_MAX_FREQUENCY_DEFAULT_VALUE);
		if (ret < 0) {
			pr_err("bcl gpu top pm qos add request fail %d\n", ret);
			gpu_top_dev = NULL;
			return -EAGAIN;
		}
	}

	if (!gpu_core_dev) {
		gpu_core_dev = devfreq_get_devfreq_by_phandle(bcl->dev, "gpu_core", 0);
		if (IS_ERR(gpu_core_dev)) {
			gpu_core_dev = NULL;
			dev_warn(bcl->dev, "GPU core devfreq still unavailable\n");
			return -EAGAIN;
		}

		ret = dev_pm_qos_add_request(gpu_core_dev->dev.parent, &bcl->gpu_core_qos_req,
				DEV_PM_QOS_MAX_FREQUENCY, PM_QOS_MAX_FREQUENCY_DEFAULT_VALUE);
		if (ret < 0) {
			pr_err("bcl gpu core pm qos add request fail %d\n", ret);
			gpu_core_dev = NULL;
			return -EAGAIN;
		}
	}

	if (!npu_dev) {
		npu_dev = devfreq_get_devfreq_by_phandle(bcl->dev, "npu", 0);
		if (IS_ERR(npu_dev)) {
			npu_dev = NULL;
			dev_warn(bcl->dev, "NPU devfreq still unavailable\n");
			return -EAGAIN;
		}

		ret = dev_pm_qos_add_request(npu_dev->dev.parent, &bcl->npu_qos_req,
				DEV_PM_QOS_MAX_FREQUENCY, PM_QOS_MAX_FREQUENCY_DEFAULT_VALUE);
		if (ret < 0) {
			pr_err("bcl npu pm qos add request fail %d\n", ret);
			npu_dev = NULL;
		}
	}

	return ret;
}

#define RETRY_DELAY_MS 1000
#define BCL_APPLY_RETRY_MS 500

static void update_soc_pcd_threshold(struct bcl_drv *bcl, unsigned int cap_mw)
{
	int i;

	if (!bcl->soc_pcd_capacities || !bcl->soc_pcd_thresholds)
		return;

	for (i = 0; i < bcl->soc_pcd_num_pairs; i++) {
		if (cap_mw <= bcl->soc_pcd_capacities[i]) {
			bcl->current_soc_pcd_th = bcl->soc_pcd_thresholds[i];
			break;
		}
	}

	if (i == bcl->soc_pcd_num_pairs)
		bcl->current_soc_pcd_th = bcl->soc_pcd_thresholds[bcl->soc_pcd_num_pairs - 1];

	pmodel_set_dpm_soc_pcd_cfg(0, 0, bcl->current_soc_pcd_th);
}


static struct xr_pmic_threshold_param g_vbd_threshold;
static void update_soc_vbd_threshold(struct bcl_drv *bcl)
{
	struct bcl_vbd_soc_table *vbl = &bcl->vbd_soc_table;
	int battery_temp = bcl->battery_temp;
	unsigned int *vbd_enter_t = vbl->vbd_enter_t;
	unsigned int *vbd_exit_t = vbl->vbd_exit_t;
	int *temp_c = vbl->temp_c;
	int num_t = vbl->num_temps;
	unsigned int l1_enter_voltage = 0;
	unsigned int l1_exit_voltage = 0;
	struct xr_pmic_threshold_param threshold = {0};
	int i, ret;

	for (i = num_t; i > 0; i--) {
		if (battery_temp > temp_c[i - 1]) {
			l1_enter_voltage = vbd_enter_t[i];
			l1_exit_voltage = vbd_exit_t[i];
			break;
		}
	}

	if (l1_enter_voltage == 0) {
		l1_enter_voltage = vbd_enter_t[0];
		l1_exit_voltage = vbd_exit_t[0];
	}

	if (l1_enter_voltage == g_vbd_threshold.l1_enter_voltage &&
		l1_exit_voltage == g_vbd_threshold.l1_exit_voltage)
		return;

	threshold.l1_enter_voltage = l1_enter_voltage;
	threshold.l1_exit_voltage = l1_exit_voltage;
	ret = xr_pmic_set_vbd_threshold(&threshold);
	if (ret) {
		dev_err(bcl->dev, "update pmic vbd threshold fail %d\n", ret);
		return;
	}
	g_vbd_threshold.l1_enter_voltage = l1_enter_voltage;
	g_vbd_threshold.l1_exit_voltage = l1_exit_voltage;
}

void bcl_work_func(struct work_struct *work)
{
	struct bcl_drv *bcl = container_of(work, struct bcl_drv,
					   work.work);
	unsigned int power, poll_interval;
	struct bcl_policy *policy;
	int ret;

	poll_interval = bcl->poll_interval;
	ret = gpu_npu_devfreq_available(bcl);
	if (ret) {
		poll_interval = RETRY_DELAY_MS;
		goto resched;
	}

	ret = bcl_get_battery_power(bcl, &power);
	if (ret) {
		poll_interval = RETRY_DELAY_MS;
		goto resched;
	}

	bcl->power_last = bcl->power_now;
	bcl->power_now = power;

	if (bcl->power_now != bcl->power_last)
		update_soc_pcd_threshold(bcl, bcl->power_now);

	update_soc_vbd_threshold(bcl);
	policy = bcl_find_policy(bcl, power);
	ret = bcl_apply_policy(bcl, policy);
	if (ret)
		poll_interval = BCL_APPLY_RETRY_MS;

	trace_bcl_power_state(power, policy ? policy->power_limit : 0);
resched:
	schedule_delayed_work(&bcl->work, msecs_to_jiffies(poll_interval));
}

/*
 * bcl_start - enable BCL protection on demand (late-boot handoff).
 *
 * BCL no longer auto-starts in probe. During boot the low-battery guard is
 * provided by the UEFI freq limit (big cores stay online so Android can read
 * CPU topology). After boot_completed, init.rc writes the BCL 'enable' node
 * which lands here BEFORE releasing the UEFI limit, so the big-core cap is
 * handed over to BCL with no unguarded window.
 *
 * Runs synchronously in the writer (init) context: on return the BCL qos vote
 * is already applied and periodic polling is armed.
 *
 * Return: 0 if BCL is started (or already running); -ENODEV if not probed.
 */
int bcl_start(void)
{
	if (!g_bcl) {
		pr_err("g_bcl not init, cannot start bcl\n");
		return -ENODEV;
	}

	schedule_delayed_work(&g_bcl->work, 0);
	return 0;
}

int bcl_qos_init(struct bcl_drv *bcl)
{
	int cpu, ret = 0;
	struct cpufreq_policy *policy;
	int added_cpus = 0;

	bcl->cpu_qos_req = kcalloc(bcl->nr_cpu_cores,
				   sizeof(struct freq_qos_request),
				   GFP_KERNEL);
	if (!bcl->cpu_qos_req)
		return -ENOMEM;

	for_each_possible_cpu(cpu) {
		if (cpu >= bcl->nr_cpu_cores)
			break;

		policy = cpufreq_cpu_get(cpu);
		if (!policy) {
			dev_err(bcl->dev, "cpufreq policy not found for CPU%d\n", cpu);
			ret = -ENODEV;
			goto err_cpu;
		}

		ret = freq_qos_add_request(&policy->constraints, &bcl->cpu_qos_req[cpu],
					FREQ_QOS_MAX, PM_QOS_MAX_FREQUENCY_DEFAULT_VALUE);
		cpufreq_cpu_put(policy);
		if (ret < 0) {
			dev_err(bcl->dev, "Failed to add freq QoS for CPU%d: %d\n", cpu, ret);
			goto err_cpu;
		}
		added_cpus++;
	}

	return 0;

err_cpu:
	for (cpu = 0; cpu < added_cpus; cpu++) {
		if (cpu >= bcl->nr_cpu_cores)
			continue;
		freq_qos_remove_request(&bcl->cpu_qos_req[cpu]);
	}
	kfree(bcl->cpu_qos_req);
	return ret;
}

void bcl_qos_exit(struct bcl_drv *bcl)
{
	int cpu;

	if (gpu_top_dev) {
		dev_pm_qos_remove_request(&bcl->gpu_top_qos_req);
		gpu_top_dev = NULL;
	}
	if (gpu_core_dev) {
		dev_pm_qos_remove_request(&bcl->gpu_core_qos_req);
		gpu_core_dev = NULL;
	}
	if (npu_dev) {
		dev_pm_qos_remove_request(&bcl->npu_qos_req);
		npu_dev = NULL;
	}

	for_each_possible_cpu(cpu) {
		if (cpu >= bcl->nr_cpu_cores)
			break;
		freq_qos_remove_request(&bcl->cpu_qos_req[cpu]);
	}
	kfree(bcl->cpu_qos_req);
}

static void bcl_free_policies(struct bcl_drv *bcl)
{
	struct bcl_policy *policy, *tmp;

	if (!bcl)
		return;

	list_for_each_entry_safe(policy, tmp, &bcl->policies, node) {
		list_del(&policy->node);
		kfree(policy->cpu_ops);
		kfree(policy->cpu_freq_limits);
		kfree(policy);
	}
	INIT_LIST_HEAD(&bcl->policies);
	bcl->current_policy = NULL;
}

static unsigned int bcl_get_cpu_core_count(void)
{
	return num_possible_cpus();
}

static unsigned int bcl_get_gpu_core_count(struct device_node *np)
{
	u32 cores;

	if (of_property_read_u32(np, "gpu-core-count", &cores))
		return BCL_GPU_MAX_CORES;

	return cores;
}

#define BCL_POLLING_INTERVAL_DEVAULT 1000
static unsigned int bcl_get_polling_interval(struct device_node *np)
{
	u32 poll_interval;

	if (of_property_read_u32(np, "polling-interval-ms", &poll_interval))
		return BCL_POLLING_INTERVAL_DEVAULT;

	return poll_interval;
}

static int bcl_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct device_node *np = dev->of_node;
	struct class *bcl_class;
	int ret, i;

	g_bcl = devm_kzalloc(dev, sizeof(*g_bcl), GFP_KERNEL);
	if (!g_bcl)
		return -ENOMEM;

	g_bcl->dev = dev;
	g_bcl->nr_cpu_cores = bcl_get_cpu_core_count();
	g_bcl->nr_gpu_cores = bcl_get_gpu_core_count(np);
	g_bcl->poll_interval = bcl_get_polling_interval(np);
	g_bcl->current_policy = NULL;
	spin_lock_init(&g_bcl->lock);
	INIT_DELAYED_WORK(&g_bcl->work, bcl_work_func);

	ret = bcl_parse_dt(g_bcl, np);
	if (ret)
		return ret;

	ret = bcl_qos_init(g_bcl);
	if (ret)
		goto err_free_policies;

	g_bcl->cpu_vote_online = devm_kcalloc(dev, g_bcl->nr_cpu_cores,
					    sizeof(bool), GFP_KERNEL);
	if (!g_bcl->cpu_vote_online) {
		ret = -ENOMEM;
		goto err_qos_exit;
	}

	for (i = 0; i < g_bcl->nr_cpu_cores; i++)
		g_bcl->cpu_vote_online[i] = true;
	g_bcl->gpu_cores_online = g_bcl->nr_gpu_cores;
	g_bcl->battery_temp = BCL_MAGIC_FAULT_VAL;
	g_bcl->battery_soc = -1;
	g_bcl->battery_cycles = -1;
	g_bcl->battery_volt = 0;
	g_bcl->power_now = 0;
	g_bcl->audio_power = 0;
	g_bcl->display_power = 0;
	g_bcl->camera_power = 0;

	if (g_bcl->soc_pcd_capacities && g_bcl->soc_pcd_thresholds)
		update_soc_pcd_threshold(g_bcl, g_bcl->power_now);

	ret = bcl_sysfs_init(g_bcl);
	if (ret)
		goto err_qos_exit;

	bcl_class = bcl_get_class();
	if (bcl_class) {
		/* main class device for bcl policies */
		g_bcl->class_dev = device_create(bcl_class, &pdev->dev, MKDEV(0, 1), g_bcl, "xr_bcl");
		if (IS_ERR(g_bcl->class_dev)) {
			dev_err(&pdev->dev, "Failed to create class device xr_bcl\n");
			g_bcl->class_dev = NULL;
		}
		/* create a 'peripheral' sub device under /sys/class/bcl */
		g_bcl->peripheral_dev = device_create(bcl_class, &pdev->dev, MKDEV(0, 4), g_bcl, "peripherals");
		if (IS_ERR(g_bcl->peripheral_dev)) {
			dev_err(&pdev->dev, "Failed to create class device peripheral\n");
			g_bcl->peripheral_dev = NULL;
		}
	} else {
		dev_warn(&pdev->dev, "bcl_class not available, skip creating link\n");
	}

	g_bcl->pm_notifier.notifier_call = bcl_pm_notify;
	register_pm_notifier(&g_bcl->pm_notifier);

	/* create class-level sysfs nodes for aux power inputs */
	bcl_sysfs_init_class(g_bcl);

	platform_set_drvdata(pdev, g_bcl);

	ret = xr_pmic_get_vbd_threshold(&g_vbd_threshold);
	if (ret)
		dev_warn(&pdev->dev, "pmic get vbd threshod fail %d\n", ret);

	dev_info(dev, "BCL driver probed, %u cpu cores, %u gpu cores\n",
		 g_bcl->nr_cpu_cores, g_bcl->nr_gpu_cores);
	return 0;

err_qos_exit:
	bcl_qos_exit(g_bcl);
err_free_policies:
	bcl_free_policies(g_bcl);
	return ret;
}

static void bcl_remove(struct platform_device *pdev)
{
	struct bcl_drv *bcl = platform_get_drvdata(pdev);
	struct class *bcl_class = bcl_get_class();

	cancel_delayed_work_sync(&bcl->work);
	unregister_pm_notifier(&bcl->pm_notifier);
	if (bcl->peripheral_dev && bcl_class)
		device_destroy(bcl_class, MKDEV(0, 4));
	if (bcl->class_dev && bcl_class)
		device_destroy(bcl_class, MKDEV(0, 1));
	bcl_sysfs_exit_class(bcl);
	bcl_sysfs_exit(bcl);
	bcl_qos_exit(bcl);
	bcl_free_policies(bcl);

	if (bcl->soc_pcd_capacities) {
		devm_kfree(bcl->dev, bcl->soc_pcd_capacities);
		bcl->soc_pcd_capacities = NULL;
	}

	if (bcl->soc_pcd_thresholds) {
		devm_kfree(bcl->dev, bcl->soc_pcd_thresholds);
		bcl->soc_pcd_thresholds = NULL;
	}
}

static const struct of_device_id bcl_of_match[] = {
	{ .compatible = "xring,xring-bcl" },
	{ },
};
MODULE_DEVICE_TABLE(of, bcl_of_match);

static struct platform_driver bcl_driver = {
	.probe	= bcl_probe,
	.remove	= bcl_remove,
	.driver	= {
		.name	= "bcl",
		.of_match_table = bcl_of_match,
	},
};

module_platform_driver(bcl_driver);

MODULE_SOFTDEP("pre: xr_cpufreq");
MODULE_SOFTDEP("pre: xr_gpufreq");
MODULE_SOFTDEP("pre: npu_freq_qos");
MODULE_SOFTDEP("pre: npu_freq_drv");
MODULE_SOFTDEP("pre: mca_strategy_fg_comp");
MODULE_SOFTDEP("pre: bq27z561");
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Shaobo Zheng <zhengshaobo1@xiaomi.com>");
MODULE_DESCRIPTION("Battery Current Limit Driver");
