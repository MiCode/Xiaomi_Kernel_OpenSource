// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2022-2024 XiaoMi, Inc.
 */

#define pr_fmt(fmt)	KBUILD_MODNAME ": " fmt

#include <linux/cpuidle.h>
#include <linux/module.h>
#include <soc/xring/xr_cpuidle.h>

#include "custom_util.h"
#include "custom_sysfs.h"
#include "trace.h"

int client_depth[NR_CPUS][IDLE_CLIENT_MAX];
unsigned int allowed_depth[NR_CPUS];

DEFINE_PER_CPU(struct custom_config, custom_idle_config);
DEFINE_PER_CPU(struct custom_device, custom_idle_device);


int custom_get_allowed_depth(struct cpuidle_driver *drv, int cpu)
{
	int depth = drv->state_count;

	for (int i = 0; i < IDLE_CLIENT_MAX; i++)
		depth = min(depth, client_depth[cpu][i]);

	allowed_depth[cpu] = depth;

	return depth;
}

int custom_get_allowed_depth_cluster(struct cpuidle_driver *drv, int this_cpu)
{
	struct custom_device *device = per_cpu_ptr(&custom_idle_device, this_cpu);
	int depth = drv->state_count;
	int cpu;

	for_each_cpu(cpu, &cluster_map[device->cluster])
		depth = min(depth, custom_get_allowed_depth(drv, cpu));

	return depth;
}

void cpuidle_set_allowed_depth(unsigned int cpu, unsigned int depth, int client)
{
	if (unlikely(client >= IDLE_CLIENT_MAX)) {
		pr_err("invalid client %d\n", client);
		return;
	}

	if (cpu < num_possible_cpus())
		client_depth[cpu][client] = depth;
}
EXPORT_SYMBOL_GPL(cpuidle_set_allowed_depth);

/**
 * custom_find_shallower_state - Find a shallower idle state that matches the
 * given duration and exit latency.
 *
 * @drv: cpuidle driver
 * @dev: Target CPU
 * @state_idx: Index of the capping idle state
 * @duration_us: Idle duration value to match
 */
int custom_find_shallower_state(struct cpuidle_driver *drv,
				struct cpuidle_device *dev,
				int state_idx, unsigned int duration_us)
{
	struct custom_config *cfg = per_cpu_ptr(&custom_idle_config, dev->cpu);
	int limit = min_t(int, state_idx, CPUIDLE_STATE_MAX - 1);
	int i;
	int first_enabled = -1;
	int idx = -1;

	// find a shallower state that meets the sleep duration
	for (i = limit; i >= 0; i--) {
		if (dev->states_usage[i].disable)
			continue;

		if (first_enabled < 0)
			first_enabled = i;

		if (cfg->state[i].residency_us <= duration_us) {
			idx = i;
			break;
		}
	}

	if (idx < 0)
		idx = first_enabled > 0 ? first_enabled : 0;

	return idx;
}

/**
 * custom_find_deepest_state - Find the deepest idle state matching the duration.
 * Also reports if there're shallower states.
 *
 * @drv: cpuidle driver
 * @dev: Target CPU
 * @duration_us: Idle duration value to match
 * @lowest: the lowest state enabled
 */
int custom_find_deepest_state(struct cpuidle_driver *drv,
			      struct cpuidle_device *dev,
			      unsigned int duration_us,
			      unsigned int latency_us,
			      int *lowest)
{
	struct custom_config *cfg = per_cpu_ptr(&custom_idle_config, dev->cpu);
	int count = min_t(int, drv->state_count, CPUIDLE_STATE_MAX);
	int i = 0;
	int first_enabled = -1;
	int idx = -1;

	for (i = 0; i < count; i++) {
		if (dev->states_usage[i].disable)
			continue;

		if (first_enabled < 0)
			first_enabled = i;

		if (cfg->state[i].latency_us > latency_us) {
			custom_set_reason(LATENCY);
			break;
		}

		if (cfg->state[i].residency_us > duration_us)
			break;

		idx = i;
	}

	if (idx < 0)
		idx = first_enabled > 0 ? first_enabled : 0;

	if (lowest)
		*lowest = first_enabled > 0 ? first_enabled : 0;

	return idx;
}

/**
 * custom_collect_stat - collect the idle statistics
 * @drv: cpuidle driver
 * @dev: cpuidle device
 * @selected: the idle state selected
 * @duration_us: the actual idle length in micro seconds
 */
void custom_collect_stat(struct cpuidle_driver *drv,
			 struct cpuidle_device *dev,
			 int selected, int duration_us)
{
	struct custom_device *device = per_cpu_ptr(&custom_idle_device, dev->cpu);
	struct custom_config *config = per_cpu_ptr(&custom_idle_config, dev->cpu);
	int actual = custom_get_actual_state(drv, config, duration_us);

	/* record */
	if (selected < drv->state_count &&
	    selected < CPUIDLE_STATE_MAX &&
	    actual < CPUIDLE_STATE_MAX) {
		device->stat.state_map[selected][actual]++;
		if (device->reason < REASON_MAX)
			device->stat.reason_cnt[selected][device->reason]++;
	}

	trace_idle_stat(dev->cpu, selected, actual, device->reason);
}

/**
 * custom_clear_stat - clear the idle statistics of a given cpu
 * @cpu: cpu id
 */
void custom_clear_stat(int cpu)
{
	struct custom_device *device = per_cpu_ptr(&custom_idle_device, cpu);

	memset(&device->stat, 0, sizeof(device->stat));
}

/**
 * custom_forced_state - check if the last idle state selected is determined
 * by the constraints.
 */
bool custom_forced_state(void)
{
	struct custom_device *device = this_cpu_ptr(&custom_idle_device);
	bool forced = false;

	/**
	 * interrupts can still wake up CPU even if it's halted,
	 * governor need to find the interrupt pattern as the normal cases
	 */
	if (device->reason == LATENCY ||
	    device->reason == LIMITED)
		forced = true;

	return forced;
}

/**
 * custom_set_reason - sets the reason to select the idle state. governor can
 * later check the value to tell if the last idle state is still its own
 * decision.
 * @reason: reason to select the idle state
 */
void custom_set_reason(enum reason reason)
{
	struct custom_device *device = this_cpu_ptr(&custom_idle_device);

	device->reason = reason;
}
