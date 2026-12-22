// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */

#include <linux/printk.h>
#include "bcl_internal.h"

static const char *cpu_action_str(unsigned int action)
{
	switch (action) {
	case CPU_ACTION_UNLIMITED:
		return "UNLIMITED";
	case CPU_ACTION_FREQ_LIMIT:
		return "FREQ_LIMIT";
	case CPU_ACTION_HOTPLUG:
		return "HOTPLUG";
	default:
		return "UNKNOWN";
	}
}

int bcl_format_status(char *buf, int size, struct bcl_drv *bcl)
{
	int len = 0;
	int cpu;

	if (!bcl || !buf)
		return 0;

	len += scnprintf(buf + len, size - len,
		"========== BCL Driver Status ==========\n");
	len += scnprintf(buf + len, size - len,
		"  power_now          = %u mW\n", bcl->power_now);
#ifdef CONFIG_XRING_BCL_DEBUG
	len += scnprintf(buf + len, size - len,
		"  power_sim_enabled  = %s\n",
		bcl->power_sim_enabled ? "yes" : "no");
	len += scnprintf(buf + len, size - len,
		"  power_sim_val      = %u mW\n", bcl->power_sim_val);
	len += scnprintf(buf + len, size - len,
		"  temp_sim_enabled   = %s\n",
		bcl->temp_sim_enabled ? "yes" : "no");
	len += scnprintf(buf + len, size - len,
		"  battery_sim_temp   = %d\n", bcl->battery_sim_temp);
	len += scnprintf(buf + len, size - len,
		"  soc_sim_enabled    = %s\n",
		bcl->soc_sim_enabled ? "yes" : "no");
	len += scnprintf(buf + len, size - len,
		"  battery_sim_soc    = %u\n", bcl->battery_sim_soc);
	len += scnprintf(buf + len, size - len,
		"  cycles_sim_enabled = %s\n",
		bcl->cycles_sim_enabled ? "yes" : "no");
	len += scnprintf(buf + len, size - len,
		"  battery_sim_cycles = %u\n", bcl->battery_sim_cycles);
#endif
	len += scnprintf(buf + len, size - len,
		"  nr_cpu_cores       = %u\n", bcl->nr_cpu_cores);
	len += scnprintf(buf + len, size - len,
		"  nr_gpu_cores       = %u\n", bcl->nr_gpu_cores);
	len += scnprintf(buf + len, size - len,
		"  gpu_cores_online   = %u (managed by BCL)\n",
		bcl->gpu_cores_online);
	len += scnprintf(buf + len, size - len,
		"  mpmic volt record  = %u\n", bcl_dfx_read());
	if (bcl->current_policy) {
		len += snprintf(buf + len, size - len,
			"  Current policy: power_limit=%u mW (hysteresis=%u mW)\n",
			bcl->current_policy->power_limit,
			bcl->current_policy->hysteresis);
	}

	len += scnprintf(buf + len, size - len,
		"  CPU vote online status:\n");
	for_each_possible_cpu(cpu) {
		if (cpu >= bcl->nr_cpu_cores)
			break;
		len += scnprintf(buf + len, size - len,
			"    CPU%u: %s\n",
			cpu, bcl->cpu_vote_online[cpu] ? "online" : "offline");
	}

	if (bcl->current_policy) {
		struct bcl_policy *policy = bcl->current_policy;

		len += scnprintf(buf + len, size - len,
			"  Current policy: power_limit = %u mW\n",
			policy->power_limit);
		len += scnprintf(buf + len, size - len,
			"  --- Current policy details ---\n");
		len += scnprintf(buf + len, size - len,
			"    CPU (nr=%u):\n", bcl->nr_cpu_cores);

		if (policy->cpu_ops && policy->cpu_freq_limits) {
			for_each_possible_cpu(cpu) {
				if (cpu >= bcl->nr_cpu_cores)
					break;
				len += scnprintf(buf + len, size - len,
					"      CPU%u: action=%s, freq_limit=%u kHz\n",
					cpu,
					cpu_action_str(policy->cpu_ops[cpu]),
					policy->cpu_freq_limits[cpu]);
		}
		} else {
			len += scnprintf(buf + len, size - len,
				"      CPU policy not available\n");
		}

		len += scnprintf(buf + len, size - len,
			"    GPU: freq_limit=%u kHz, core_reserved=%u\n",
			policy->gpu_freq_limit,
			policy->gpu_core_reserved > 0 ?
				policy->gpu_core_reserved : bcl->nr_gpu_cores);
		len += scnprintf(buf + len, size - len,
			"    NPU: freq_limit=%u kHz\n",
			policy->npu_freq_limit);
	} else {
		len += scnprintf(buf + len, size - len,
			"  Current policy: none (unlimited)\n");
	}
	len += scnprintf(buf + len, size - len,
		"=======================================\n");

	return len;
}

int bcl_format_policies(char *buf, int size, struct bcl_drv *bcl)
{
	struct bcl_policy *policy;
	int len = 0;
	int cpu;

	if (!bcl || !buf)
		return 0;

	if (list_empty(&bcl->policies)) {
		len += scnprintf(buf + len, size - len,
		"BCL: No policies defined\n");
		return len;
	}

	len += scnprintf(buf + len, size - len,
		"BCL Policy Dump (total policies: %zu)\n",
		list_count_nodes(&bcl->policies));

	list_for_each_entry(policy, &bcl->policies, node) {
		len += scnprintf(buf + len, size - len,
			"----------------------------------------\n");
		len += scnprintf(buf + len, size - len,
			"Policy: power_limit = %u mW\n", policy->power_limit);

		/* CPU policy */
		len += scnprintf(buf + len, size - len,
			"  CPU (nr=%u):\n", bcl->nr_cpu_cores);
		if (policy->cpu_ops && policy->cpu_freq_limits) {
			for_each_possible_cpu(cpu) {
				if (cpu >= bcl->nr_cpu_cores)
					break;
				len += scnprintf(buf + len, size - len,
					"    CPU%u: action=%s, freq_limit=%u kHz\n",
					cpu,
					cpu_action_str(policy->cpu_ops[cpu]),
					policy->cpu_freq_limits[cpu]);
			}
		} else {
			len += scnprintf(buf + len, size - len,
				"    CPU policy not available\n");
		}

		/* GPU policy */
		len += scnprintf(buf + len, size - len, "  GPU:\n");
		if (policy->gpu_freq_limit > 0)
			len += scnprintf(buf + len, size - len,
				"    freq_limit = %u kHz\n", policy->gpu_freq_limit);
		else
			len += scnprintf(buf + len, size - len,
				"    freq_limit = UNLIMITED\n");

		if (policy->gpu_core_reserved > 0 &&
			policy->gpu_core_reserved <= bcl->nr_gpu_cores)
			len += scnprintf(buf + len, size - len,
				"    core_reserved = %u (total %u cores)\n",
				policy->gpu_core_reserved, bcl->nr_gpu_cores);
		else
			len += scnprintf(buf + len, size - len,
				"    core_reserved = ALL (%u cores)\n",
				bcl->nr_gpu_cores);

		/* NPU policy */
		len += scnprintf(buf + len, size - len, "  NPU:\n");
		if (policy->npu_freq_limit > 0)
			len += scnprintf(buf + len, size - len,
				"    freq_limit = %u kHz\n", policy->npu_freq_limit);
		else
			len += scnprintf(buf + len, size - len,
				"    freq_limit = UNLIMITED\n");
	}
	len += scnprintf(buf + len, size - len,
		"----------------------------------------\n");

	return len;
}
