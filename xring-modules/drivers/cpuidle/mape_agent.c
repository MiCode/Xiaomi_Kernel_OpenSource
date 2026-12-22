// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 */

#include "mape.h"
#include "mape_agent.h"
#include "custom.h"
#include "trace.h"

unsigned int hwirq_wakeup __read_mostly;
unsigned int hwirq_broadcast __read_mostly;


/* Agent Timer */
unsigned int agent_timer_predict(struct cpuidle_driver *drv, struct cpuidle_device *dev,
				 unsigned int next_timer_us)
{
	return next_timer_us;
}


/* Agent Idle */
/*
 * Heuristic Classification for the Idle History
 *
 * Find a typical interval by analyzing the sleep times and their
 * corresponding states. The state that contains the recent idle
 * and frequently hit in the history is considered most likely to
 * happen in the future, and the average interval for that state
 * is returned.
 *
 * This is achieved by classifying the history heuristically with
 * the state residency as the objective of the idle prediction is
 * to find an idle state.
 *
 * For the cases that a sleep time is close to another state's
 * residency, it is reclassified once during the process based on
 * its proximity to the average of each state.
 */
static unsigned int get_idle_interval(struct cpuidle_driver *drv,
				      struct cpuidle_device *dev,
				      struct mape_cpu *data,
				      struct history *hist)
{
	int cnt = 0;

	int state_hit[CPUIDLE_STATE_MAX] = {0};
	u64 state_avg[CPUIDLE_STATE_MAX] = {0};
	int adj_weight[CPUIDLE_STATE_MAX] = {0};
	u64 adj_avg[CPUIDLE_STATE_MAX] = {0};
	int adj_hit[CPUIDLE_STATE_MAX] = {0};
	int hit_thres = data->exec_us > long_exec_us ? 1 : NR_HIST_MAX / drv->state_count;
	int weights[NR_HIST_MAX] = {5, 3, 2, 1};
	int weight = 0;
	int high_state = -1;


	/*
	 * Going through the history of the selected state, and find out
	 * the number of sleep time shorter than the threshold
	 */
	for (int i = 0; i < NR_HIST_MAX; i++) {
		int actual = custom_get_actual_state(drv, data->cfg, hist->data[i]);

		/* Count the idle states hit in the history */
		state_avg[actual] += hist->data[i];
		state_hit[actual]++;

		cnt++;
	}

	/* calculate the average of each state */
	for (int i = 0; i < drv->state_count; i++) {
		if (state_hit[i]) {
			if (state_hit[i] == NR_HIST_MAX)
				state_avg[i] >>= NR_HIST_SHIFT;
			else
				do_div(state_avg[i], state_hit[i]);
		}
	}

	/* try to re-assign the data points by the closeness */
	for (int i = 0; i < NR_HIST_MAX; i++) {
		/* Starting from the recent history */
		int idx = ((hist->idx - i - 1) + NR_HIST_MAX) % NR_HIST_MAX;
		unsigned int diff;
		unsigned int best_diff = UINT_MAX;
		unsigned int best_state = 0;
		u64 value = hist->data[idx];

		for (int state = 0; state < drv->state_count; state++) {
			diff = state_avg[state] > value ?
				state_avg[state] - value :
				value - state_avg[state];
			if (diff < best_diff) {
				best_diff = diff;
				best_state = state;
			}
		}

		adj_weight[best_state] += weights[i];
		adj_avg[best_state] += value;
		adj_hit[best_state]++;
	}

	/*
	 * We've adjusted the hit status by the closeness, if one state is still
	 * hit more than the average and selected recently, we can assume that
	 * state is more likely to happen in the future
	 */
	for (int state = 0; state < drv->state_count; state++) {
		if (adj_weight[state] > 1 && adj_hit[state] >= hit_thres) {
			if (adj_hit[state] == NR_HIST_MAX)
				adj_avg[state] >>= NR_HIST_SHIFT;
			else
				do_div(adj_avg[state], adj_hit[state]);

			if (adj_weight[state] > weight) {
				weight = adj_weight[state];
				high_state = state;
			} else if (adj_weight[state] == weight) {
				if (adj_hit[state] > adj_hit[high_state])
					high_state = state;
			}
		}
	}

	trace_mape_get_interval(dev->cpu, high_state, adj_avg[0], adj_avg[1], adj_avg[2],
		adj_hit[0], adj_hit[1], adj_hit[2]);

	if (high_state >= 0)
		return adj_avg[high_state];

	return UINT_MAX;
}

unsigned int agent_idle_predict(struct cpuidle_driver *drv, struct cpuidle_device *dev,
				unsigned int next_timer_us)
{
	struct mape_cpu *cpu_data = per_cpu_ptr(&mape_cpus, dev->cpu);
	struct history *hist = &cpu_data->idle_hist;
	unsigned int duration;

	trace_mape_idle_history(dev->cpu, cpu_data->exec_us,
			hist->data[0], hist->data[1], hist->data[2], hist->data[3],
			hist->data[4], hist->data[5], hist->data[6], hist->data[7], 0);

	duration = get_idle_interval(drv, dev, cpu_data, hist);
	return duration;
}


/* Agent IRQ */
void mape_trace_irq_entry(void *data, int irq, struct irqaction *action)
{
	struct custom_device *cdev = this_cpu_ptr(&custom_idle_device);
	ktime_t this_irq, interval;
	struct mape_cpu *cpu_data;
	struct irq_data *irq_data;
	struct history *hist;
	int hwirq;

	if (cdev->active_algo != ALGO_MAPE || !agent_irq_enable)
		return;

	irq_data = irq_get_irq_data(irq);
	if (irq_data == NULL)
		return;

	hwirq = irq_data->hwirq;
	if (hwirq < IPI_MAX)
		return;

	if ((hwirq == hwirq_wakeup || hwirq == hwirq_broadcast))
		return;

	cpu_data = this_cpu_ptr(&mape_cpus);
	if (cpu_data->target_irq > 0 && hwirq != cpu_data->target_irq)
		return;

	this_irq = ktime_get();
	hist = &cpu_data->irq_hist;

	interval = ktime_sub(this_irq, hist->last_event);
	mape_update_history(hist, ktime_to_us(interval), this_irq);
}

static unsigned int get_typical_interval(struct history *hist)
{
	s64 value, min_thresh = -1, max_thresh = UINT_MAX;
	unsigned int max, min, divisor;
	u64 avg, variance, avg_sq;
	int i;

again:
	/* Compute the average and variance of past intervals. */
	max = 0;
	min = UINT_MAX;
	avg = 0;
	variance = 0;
	divisor = 0;
	for (i = 0; i < NR_HIST_MAX; i++) {
		value = hist->data[i];
		/*
		 * Discard the samples outside the interval between the min and
		 * max thresholds.
		 */
		if (value <= min_thresh || value >= max_thresh)
			continue;

		divisor++;

		avg += value;
		variance += value * value;

		if (value > max)
			max = value;

		if (value < min)
			min = value;
	}

	if (!max)
		return UINT_MAX;

	if (divisor == NR_HIST_MAX) {
		avg = avg >> NR_HIST_SHIFT;
		variance = variance >> NR_HIST_SHIFT;
	} else {
		do_div(avg, divisor);
		do_div(variance, divisor);
	}

	avg_sq = avg * avg;
	variance -= avg_sq;

	/*
	 * The typical interval is obtained when standard deviation is
	 * small (stddev <= 20 us, variance <= 400 us^2) or standard
	 * deviation is small compared to the average interval (avg >
	 * 6*stddev, avg^2 > 36*variance). The average is smaller than
	 * UINT_MAX aka U32_MAX, so computing its square does not
	 * overflow a u64. We simply reject this candidate average if
	 * the standard deviation is greater than 715 s (which is
	 * rather unlikely).
	 *
	 * Use this result only if there is no timer to wake us up sooner.
	 */
	if (likely(variance <= U64_MAX/36)) {
		if ((avg_sq > variance * 36 && divisor * 4 >= NR_HIST_MAX * 3) ||
		    variance <= 400)
			return avg;
	}

	if (divisor * 4 <= NR_HIST_MAX * 3) {
		if (divisor * 2 > NR_HIST_MAX)
			return max;

		return UINT_MAX;
	}

	/* Update the thresholds for the next round. */
	if (avg - min > max - avg)
		min_thresh = min;
	else
		max_thresh = max;

	goto again;
}

unsigned int agent_irq_predict(struct cpuidle_driver *drv, struct cpuidle_device *dev,
			       unsigned int next_timer_us)
{
	struct mape_cpu *cpu_data = per_cpu_ptr(&mape_cpus, dev->cpu);
	struct history *hist = &cpu_data->irq_hist;
	ktime_t now = cpu_data->select_time;
	ktime_t elapsed;
	unsigned int interval;
	unsigned int duration;

	elapsed = ktime_to_us(ktime_sub(now, hist->last_event));
	if (elapsed > lookback_window_us + cpu_data->exec_us)
		return UINT_MAX;

	trace_mape_idle_history(dev->cpu, cpu_data->exec_us,
			hist->data[0], hist->data[1], hist->data[2], hist->data[3],
			hist->data[4], hist->data[5], hist->data[6], hist->data[7], 0);

	interval = get_typical_interval(hist);
	if (interval == UINT_MAX)
		return UINT_MAX;

	duration = interval > elapsed ? interval - elapsed : 0;

	if (prep_target_freq > 0 && abs(interval - prep_target_freq) < prep_freq_thres) {
		cpu_data->agents[AGENT_IRQ].found = true;
		cpu_data->freq_found = true;
	}

	return duration;
}

/* Agent Sched */
void mape_trace_ipi_event(void *ignore, const struct cpumask *mask, const char *unused)
{
	struct custom_device *cdev = this_cpu_ptr(&custom_idle_device);
	int cpu;
	ktime_t this_event, interval;
	struct mape_cpu *cpu_data;
	struct history *hist;

	if (cdev->active_algo != ALGO_MAPE || !agent_sched_enable)
		return;

	this_event = ktime_get();

	/* for the events waking up idle CPUs */
	for_each_cpu_and(cpu, mask, cpu_possible_mask) {
		cpu_data = per_cpu_ptr(&mape_cpus, cpu);
		hist = &cpu_data->sched_hist;

		interval = ktime_sub(this_event, hist->last_event);
		mape_update_history(hist, ktime_to_us(interval), this_event);
	}
}

unsigned int agent_sched_predict(struct cpuidle_driver *drv, struct cpuidle_device *dev,
				 unsigned int next_timer_us)
{
	struct mape_cpu *cpu_data = per_cpu_ptr(&mape_cpus, dev->cpu);
	struct history *cross_hist = &cpu_data->sched_hist;
	ktime_t now = cpu_data->select_time;
	ktime_t elapsed;
	unsigned int interval;
	unsigned int duration;

	elapsed = ktime_to_us(ktime_sub(now, cross_hist->last_event));
	if (elapsed > lookback_window_us + cpu_data->exec_us)
		return UINT_MAX;

	trace_mape_idle_history(dev->cpu, cpu_data->exec_us,
			cross_hist->data[0], cross_hist->data[1], cross_hist->data[2],
			cross_hist->data[3], cross_hist->data[4], cross_hist->data[5],
			cross_hist->data[6], cross_hist->data[7], 0);

	interval = get_typical_interval(cross_hist);
	if (interval == UINT_MAX)
		return UINT_MAX;

	duration = interval > elapsed ? interval - elapsed : 0;

	if (prep_target_freq > 0 && abs(interval - prep_target_freq) < prep_freq_thres) {
		cpu_data->agents[AGENT_SCHED].found = true;
		cpu_data->freq_found = true;
	}

	return duration;
}

int agent_init(void)
{
	int ret;

	struct device_node *cn __free(device_node) =
		of_find_node_by_path("/cpus");
	if (!cn) {
		pr_err("No CPU information found in DT\n");
		return 0;
	}

	struct device_node *intr __free(device_node) =
		of_get_child_by_name(cn, "agent-irq");

	if (!intr) {
		pr_err("Agent IRQ not configured\n");
		return 0;
	}

	ret = of_property_read_u32(intr, "wakeup", &hwirq_wakeup);
	if (ret)
		return ret;

	ret = of_property_read_u32(intr, "broadcast", &hwirq_broadcast);
	if (ret)
		return ret;

	return 0;
}
