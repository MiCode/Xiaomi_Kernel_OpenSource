// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 */

#include <linux/version.h>
#include "mape.h"
#include "mape_agent.h"
#include "mape_timer.h"
#include "custom.h"
#include "custom_util.h"
#include "trace.h"

enum timer_status {
	TIMER_STOPPED,
	TIMER_START,
	TIMER_TRAPPED,
};

static DEFINE_PER_CPU(struct hrtimer, mape_hrtimer);
static DEFINE_PER_CPU(int, mape_hrtimer_status);
DEFINE_PER_CPU(ktime_t, prep_wait_time);
DEFINE_PER_CPU(bool, prep_timer_armed);


static enum hrtimer_restart mape_hrtimer_handler(struct hrtimer *timer)
{
	if (!timer)
		return HRTIMER_NORESTART;

	this_cpu_write(mape_hrtimer_status, TIMER_TRAPPED);

	/*
	 * Keep the CPU wating for a period of time, when it's
	 * woke up by the event prepration timer
	 */
	struct mape_cpu *cpu_data = this_cpu_ptr(&mape_cpus);
	unsigned int prep_us = 0;

	if (this_cpu_read(prep_timer_armed)) {
		if (prep_report_wakeup) {
			prep_us = prep_period_us;
			this_cpu_write(prep_wait_time, ktime_add(ktime_get(), prep_us * NSEC_PER_USEC));
		}
	} else {
		cpu_data->shallow_underest++;
	}

	trace_mape_timer(smp_processor_id(), -1, -1, prep_us, 0, 0, 0, 0);

	return HRTIMER_NORESTART;
}

void mape_stop_timer(int cpu)
{
	struct hrtimer *timer = per_cpu_ptr(&mape_hrtimer, cpu);

	if (per_cpu(mape_hrtimer_status, cpu) == TIMER_START) {
		hrtimer_cancel(timer);
		per_cpu(mape_hrtimer_status, cpu) = TIMER_STOPPED;
	}
}

void mape_start_timer(struct cpuidle_driver *drv, struct cpuidle_device *dev,
		      struct mape_cpu *cpu_data, unsigned int next_timer_us)
{
	int cpu = dev->cpu;
	struct custom_config *cfg = cpu_data->cfg;
	struct hrtimer *timer = per_cpu_ptr(&mape_hrtimer, cpu);
	int origin = cpu_data->timer_state;
	struct agent *winner = &cpu_data->agents[cpu_data->winning_agent];
	int predicted = winner->predicted;
	ktime_t now = cpu_data->select_time;
	int timeout = 0;
	unsigned int task_timeout = 0;
	unsigned int raw_timeout = 0;

	/* CPU Preparation Wakeup Timer */
	cpu_data->timeout_state = -1;
	this_cpu_write(prep_timer_armed, false);

	ktime_t wait_remaining = ktime_sub(this_cpu_read(prep_wait_time), now);

	if (wait_remaining > 0) {
		predicted = 0;
		cpu_data->timeout_state = 0;
		trace_mape_timer(cpu, predicted, origin, ktime_to_us(wait_remaining), 0, 0, 0, 0);
		goto shallow_timer;
	}

#if IS_ENABLED(CONFIG_XRING_SCHED_WALT)
	ktime_t task_arrival = walt_get_next_arrival_cpu(cpu, now);

	if (prep_report_wakeup && task_arrival > now) {
		task_timeout = ktime_to_us(ktime_sub(task_arrival, now));
		walt_cpu_waking_up(cpu, task_timeout + prep_period_us);
	}
#endif

	/* The state predicted is going to introduce a great latency */
	if (predicted > 0 && prep_enable) {
		if (cpu_data->exec_us > long_exec_us || cpu_data->freq_found || task_timeout > 0) {
			/*
			 * CPU was busy running or an event is detected in the
			 * history, make the CPU ready for the comming event
			 */
			timeout = task_timeout > 0 ? min(next_timer_us, task_timeout) : next_timer_us;

			if (cpu_data->freq_found && winner->found)
				timeout = min((unsigned int)timeout, winner->duration);

		} else if (cpumask_test_cpu(cpu, &prep_active_mask)) {
			/*
			 * This is the eager approach to wait for the comming event.
			 * Regardless of the state selected so far, the wakeup timer
			 * would be set whenever an event interval is found
			 */
			unsigned int duration = next_timer_us;

			for (int i = AGENT_IRQ; i < AGENT_LAST; i++) {
				if (cpu_data->agents[i].found)
					duration = min(duration, cpu_data->agents[i].duration);
			}

			timeout = task_timeout > 0 ? min(duration, task_timeout) : duration;
		}

		/* Start the timer if it's not happened yet */
		raw_timeout = timeout;
		timeout = timeout - cpu_data->state[predicted].prep_time_us;
		if (timeout > 0) {
			cpu_data->prep_armed++;
			this_cpu_write(prep_timer_armed, true);
			hrtimer_start(timer, ns_to_ktime(timeout * NSEC_PER_USEC), HRTIMER_MODE_REL_PINNED);
			this_cpu_write(mape_hrtimer_status, TIMER_START);

			trace_mape_timer(cpu, predicted, origin, raw_timeout, timeout,
					 cpu_data->exec_us > long_exec_us,
					 cpu_data->freq_found, task_timeout);
			return;
		}
	}

shallow_timer:
	/* Shallow Sleep Monitor Timer */
	if (predicted < origin && predicted < shallow_wakeup_thres) {
		timeout = cfg->state[predicted + 1].residency_us + max(100, cfg->state[predicted].latency_us);

		/*
		 * wait_remaining > 0: a prep_wait_time was still active when we
		 * entered this idle cycle — the CPU was already committed to waking
		 * at that time. Use it as the shallow timer so idle selection is
		 * re-triggered when the prep window closes. If the window already
		 * closed (scheduling delay), fall back to the normal shallow timer.
		 */
		if (ktime_to_us(wait_remaining) > 0) {
			cpu_data->shallow_prep_wait++;
			timeout = ktime_to_us(wait_remaining);
		} else {
			cpu_data->shallow_armed++;
		}

		hrtimer_start(timer, ns_to_ktime(timeout * NSEC_PER_USEC), HRTIMER_MODE_REL_PINNED);
		this_cpu_write(mape_hrtimer_status, TIMER_START);

		trace_mape_timer(cpu, predicted, origin, timeout, timeout, 0, 0, 0);
	}
}

bool mape_timer_trapped(void)
{
	if (this_cpu_read(mape_hrtimer_status) == TIMER_TRAPPED) {
		this_cpu_write(mape_hrtimer_status, TIMER_STOPPED);

		return true;
	}

	return false;
}

/**
 * mape_reset_timer_state - reset timer tracking state for this CPU.
 * Called from mape_deactivate, which runs on the owning CPU inside
 * xring_select, so there is no cross-CPU access.
 */
void mape_reset_timer_state(int cpu)
{
	per_cpu(mape_hrtimer_status, cpu) = TIMER_STOPPED;
	per_cpu(prep_wait_time, cpu) = 0;
}

int mape_timer_init(struct cpuidle_driver *drv, struct cpuidle_device *dev)
{
	struct hrtimer *timer = per_cpu_ptr(&mape_hrtimer, dev->cpu);

	mape_reset_timer_state(dev->cpu);

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	hrtimer_init(timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
	timer->function = mape_hrtimer_handler;
#else
	hrtimer_setup(timer, mape_hrtimer_handler, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
#endif

	return 0;
}

void mape_timer_deinit(struct cpuidle_driver *drv, struct cpuidle_device *dev)
{
	struct hrtimer *timer = per_cpu_ptr(&mape_hrtimer, dev->cpu);

	hrtimer_cancel(timer);
	mape_reset_timer_state(dev->cpu);
}
