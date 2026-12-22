// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2022-2024 XiaoMi, Inc.
 */

#include "mape.h"
#include "mape_agent.h"
#include "mape_timer.h"
#include "custom.h"
#include "custom_util.h"
#include "domain.h"
#include "../../../kernel/sched/sched.h"
#include <trace/hooks/cpuidle.h>
#include <trace/hooks/sched.h>
#include "trace.h"


/*
 * Multi-Agent Prediction & Evaluation (MAPE) Governor
 *
 * Idle Prediction
 * ----------------
 * MAPE governor makes a great change to the traditional idle prediction
 * flow. Instead of choosing an idle state by a single algorithm, several
 * different algorithms are allowed to compete with each other. This is
 * called Multi-Agent. Each Agent oversees a specific aspect of the system
 * and gives its prediction on the next idle. An evaluation is then taken
 * to choose between the Agents.
 *
 * The evaluation algorithm is now simply counting the correct predictions
 * and gives a reward to each agent. The agent with the highest score wins
 * the election. But the target is to intergrate all the predictions with a
 * risk level, most similar to an expert system.
 *
 * Current agents are:
 * Agent Timer, which makes prediction on the next timer event, whose score
 * can never go above the reward point.
 *
 * Agent Idle, which makes prediction on the idle history, it implements a
 * new heuristic algorithm to classify the history accurately.
 *
 * Agent IRQ, which makes prediction on the IRQ history. Its history is
 * collected by tracing the IRQ entries. User can choose which IRQs to trace
 * for each CPU.
 *
 * Agent Sched, which makes prediction on the IPI history, as they represents
 * how the assistance from this CPU is needed by the others.
 *
 * Except Agent Timer and Agent Idle, the other agents could be turned off,
 * so they will not participate in the election.
 *
 *
 * CPU Preparation
 * ----------------
 * When Agent IRQ and/or Agent Sched are enabled, the governor will try to
 * predict the next arrival of such events. When a promising prediction is
 * made, a wakeup timer is set to prepare the CPU before the event really
 * happens. Note this will also affect the idle state as the wakeup timer
 * could be shorter than the residency of the state selected.
 *
 * If the active wakeup mask is set for the CPU, the wakeup timer is set to
 * the event arrival time whenever the Agent gives a prediction.
 *
 *
 * CPU Reservation
 * ----------------
 * Scheduler can request the Preparation of a CPU. The time duration set by
 * the scheduler is always considered correct and will be used to set the
 * wakeup timer and to select the idle state if it's earlier than the event
 * detected by the governor.
 *
 *
 * Shallow Sleeps
 * ----------------
 * Instead of using the tick, the governor depends on the timer to detect the
 * short sleeps, because idle history could be full of short sleeps (woken up
 * by the tick), making the Agent to predict the next coming tick.
 *
 * By the timer, the governor can
 * 1) find an shallow sleep earlier
 * 2) tell if the wakeup is due to the timer
 *
 */

DEFINE_PER_CPU(struct mape_cpu, mape_cpus);

int short_wakeup_us = 100;

struct agent_op agent_ops[] = {
	[AGENT_TIMER] = {ORIGIN, agent_timer_predict},
	[AGENT_IDLE] = {PREDICT, agent_idle_predict},
	[AGENT_IRQ] = {IRQ, agent_irq_predict},
	[AGENT_SCHED] = {SCHED, agent_sched_predict},
};

static void agent_evaluate(struct cpuidle_driver *drv, struct cpuidle_device *dev,
			   struct mape_cpu *cpu_data, unsigned int duration_us)
{
	int actual = custom_get_actual_state(drv, cpu_data->cfg, duration_us);
	struct agent *agent;

	/* count the performance of the agent that made a prediction */
	for (int i = 0; i < AGENT_LAST; i++) {
		agent = &cpu_data->agents[i];

		/*
		 * AGENT_TIMER is a hardware constraint reporter, not a learned
		 * predictor. It always returns next_timer_us verbatim and cannot
		 * improve from feedback — skip it in the evaluation loop entirely.
		 */
		if (i == AGENT_TIMER)
			continue;

		if (agent->predicted < 0)
			continue;

		if (actual == agent->predicted) {
			agent->score += SCORE_STEP;

			/* Correct prediction: clear credit debt, accelerating per consecutive run */
			if (agent->state0_credits > 0) {
				int earn = 1 + agent->correct_streak;

				agent->state0_credits = max(0, agent->state0_credits - earn);
				if (agent->state0_credits == 0)
					agent->shallow_miss_streak = 0;
			}
			agent->correct_streak++;

		} else if (agent->predicted - actual == 1) {
			/* Slightly too deep — half reward, no credit interaction */
			agent->score += SCORE_STEP / 2;
			agent->correct_streak = 0;

		} else if (actual > agent->predicted) {
			/*
			 * Behavioral agent predicted too shallow. Apply penalty to ALL
			 * such agents — not just the winner — so runner-up agents cannot
			 * win state-0 the next round after the winner is penalized.
			 *
			 * Credit cost:
			 *   credits == 0 (clean slate): +2 — strong initial signal
			 *   credits  > 0 (in debt):     +1 — already penalized, no compounding
			 *
			 * Alternating wrong-correct: each wrong resets correct_streak so
			 * earning is always 1 per correct, while cost is 2 first-time or 1
			 * repeat → net ≥ +1 per alternating cycle → credits accumulate.
			 */
			agent->score = 0;
			agent->state0_credits += (agent->state0_credits == 0) ? 2 : 1;
			agent->shallow_miss_streak++;
			agent->correct_streak = 0;
			/* Score already reset; decay is a no-op */

			trace_mape_shallow_miss(dev->cpu, i, agent->shallow_miss_streak,
						agent->state0_credits);
		} else {
			agent->correct_streak = 0;
		}

		agent->score -= agent->score / SCORE_DECAY;
		agent->predicted = -1;
		agent->found = false;
	}
}

/*
 * Linear scan from state 0 upward to find deepest state where
 * residency_us <= duration_us. timer_state is the ceiling (latency-filtered).
 */
static int find_deepest_state(struct cpuidle_driver *drv,
				    struct cpuidle_device *dev,
				    struct mape_cpu *cpu_data,
				    unsigned int duration_us)
{
	struct custom_config *cfg = cpu_data->cfg;
	int timer_state = cpu_data->timer_state;
	int best = 0;
	int i;

	for (i = 0; i <= timer_state; i++) {
		if (unlikely(dev->states_usage[i].disable))
			continue;
		if (duration_us >= cfg->state[i].residency_us)
			best = i;
	}

	return best;
}

static void agent_predict(struct cpuidle_driver *drv, struct cpuidle_device *dev,
		       struct mape_cpu *cpu_data, unsigned int latency_us,
		       unsigned int next_timer_us)
{
	int highest = -1;
	unsigned int duration;
	unsigned int predicted;
	struct agent *agent;
	int latency_floor;

	/*
	 * AGENT_TIMER is a hardware constraint reporter: it always returns
	 * next_timer_us verbatim and cannot learn from feedback. It is used as
	 * the fallback when no behavioral agent is confident enough, not as an
	 * election participant. The election starts from AGENT_IDLE.
	 */
	cpu_data->timer_state = custom_find_deepest_state(drv, dev,
					next_timer_us, latency_us, &latency_floor);
	cpu_data->winning_agent = AGENT_TIMER;

	/* If the timer maps to state-0, no behavioral agent can do better */
	if (cpu_data->timer_state == 0) {
		custom_set_reason(ORIGIN);
		goto timer_fallback;
	}

	for (int id = AGENT_IDLE; id < AGENT_LAST; id++) {
		agent = &cpu_data->agents[id];

		/* Skip disabled agents */
		if (id == AGENT_IRQ && !agent_irq_enable)
			continue;
		if (id == AGENT_SCHED && !agent_sched_enable)
			continue;

#if IS_ENABLED(CONFIG_XRING_SCHED_WALT)
		if (id > AGENT_IDLE && cpu_halted(dev->cpu)) {
			custom_set_reason(HALTED);
			break;
		}
#endif
		/* Try to retrieve the next event from the history */
		duration = agent->op->pred_next_event(drv, dev, next_timer_us);

		/*
		 * A behavioral agent that returns a duration >= next_timer_us is
		 * not a useful prediction. Skipping rather than capping ensures
		 * agent scores reflect only genuine short-interval predictions,
		 * not agreement with the timer.
		 */
		if (duration >= next_timer_us)
			continue;

		predicted = find_deepest_state(drv, dev, cpu_data, duration);

		agent->predicted = predicted;
		agent->duration = duration;

		trace_mape_estimate(dev->cpu, id, predicted, duration, agent->score);

		/* Agents below the confidence bar never enter the election */
		if (agent->score < (int)agent_conf_thres)
			continue;

		/* Agent with a lower score cannot displace the current winner */
		if (agent->score <= highest)
			continue;

		cpu_data->winning_agent = id;
		highest = agent->score;

		if (predicted == 0 || predicted == latency_floor) {
			/*
			 * State-0 early-exit: An agent on probation keeps iterating so
			 * deeper-predicting agents still get a chance.
			 */
			if (agent->state0_credits == 0)
				break;
		} else if (duration < RESIDENCY_THRESHOLD) {
			break;		/* hardware constraint — unconditional */
		}
	}

	/*
	 * No qualifying behavioral agent: history is empty (cold start) or no
	 * agent reached agent_conf_thres. Fall back to the timer constraint.
	 */
	if (cpu_data->winning_agent == AGENT_TIMER) {
timer_fallback:
		cpu_data->agents[AGENT_TIMER].predicted = cpu_data->timer_state;
		cpu_data->agents[AGENT_TIMER].duration  = next_timer_us;
		custom_set_reason(ORIGIN);
		return;
	}

	agent = &cpu_data->agents[cpu_data->winning_agent];
	custom_set_reason(agent->op->reason);

	/*
	 * Idle-agent floor: prevent winner from going shallower than history
	 * shows is typical, but only when the winner has an active miss streak
	 * (guards against false triggers on workload transitions).
	 */
	if (idle_floor_enable) {
		struct agent *idle_a = &cpu_data->agents[AGENT_IDLE];

		if (idle_a->predicted >= 0 &&
		    idle_a->score >= (int)agent_conf_thres &&
		    idle_a->predicted > agent->predicted &&
		    agent->shallow_miss_streak >= (int)idle_floor_streak) {
			trace_mape_floor(dev->cpu, cpu_data->winning_agent, agent->predicted,
					 idle_a->predicted, agent->shallow_miss_streak);
			agent->predicted = idle_a->predicted;
			agent->duration  = idle_a->duration;
			custom_set_reason(PREDICT);
		}
	}
}

void mape_update_history(struct history *hist, unsigned int val, ktime_t now)
{
	hist->last_event = now;
	hist->data[hist->idx] = val;
	hist->idx++;
	if (hist->idx >= NR_HIST_MAX)
		hist->idx = 0;
}

static void mape_update(struct cpuidle_driver *drv, struct cpuidle_device *dev,
			struct mape_cpu *cpu_data)
{
	struct custom_config *cfg = cpu_data->cfg;
	unsigned int measured_us;
	unsigned int latency_us;

	if (cpu_data->last_state_idx < 0)
		return;

	/* Execution time after the wakeup */
	cpu_data->exec_us = ktime_to_us(ktime_sub(cpu_data->select_time, cpu_data->exit_time));

	measured_us = div_u64(dev->last_residency_ns, NSEC_PER_USEC);
	latency_us = cfg->state[cpu_data->last_state_idx].latency_us;
	if (measured_us > 2 * latency_us)
		measured_us -= latency_us;
	else
		measured_us = measured_us >> 1;

	/* Record the sleep time */
	custom_collect_stat(drv, dev, cpu_data->last_state_idx, measured_us);

	cpu_data->total_residency_us += measured_us;

	/*
	 * If the CPU did nothing after the timer gets triggered,
	 * it is either a short sleep or a false prediction, the
	 * real idle duration could be longer
	 */
	if (mape_timer_trapped()) {
		/*
		 * timeout_state == 0: state-0 was forced by prep_wait_time, not
		 * by any agent. The shallow monitor fired as scheduled — agents
		 * are not responsible for this short sleep, do not penalize them.
		 */
		if (cpu_data->timeout_state == 0)
			goto end;

		if (cpu_data->exec_us >= short_wakeup_us) {
			if (this_cpu_read(prep_timer_armed)) {
				cpu_data->prep_hit++;
				/*
				 * Event arrived — the prep window served its purpose.
				 * Clear prep_wait_time so the next cycle is free to
				 * select a deeper state rather than staying in state-0.
				 */
				this_cpu_write(prep_wait_time, 0);
			}
		} else {
			goto agent;
		}
	}

	/*
	 * Prep window active (timeout_state == 0) and no timer trap: real event
	 * arrived during the prep window before the shallow monitor fired — late hit.
	 */
	if (cpu_data->timeout_state == 0 && cpu_data->exec_us >= short_wakeup_us)
		cpu_data->shallow_prep_hit++;

	/* Update history of the predicted state */
	mape_update_history(&cpu_data->idle_hist, cpu_data->total_residency_us,
			    cpu_data->select_time);
	cpu_data->total_residency_us = 0;

	/*
	 * States are selected explicitly by the known events, they are handled
	 * properly already. No need to predict these events
	 */
	if (custom_forced_state())
		goto end;

agent:
	/*
	 * For the tripped shallow timers, it's the fault of
	 * the prediction. Let the agents know about it
	 */
	agent_evaluate(drv, dev, cpu_data, measured_us);

end:
	cpu_data->last_state_idx = -1;
}

static int mape_select(struct cpuidle_driver *drv, struct cpuidle_device *dev,
		       bool *stop_tick)
{
	int cpu = dev->cpu;
	struct mape_cpu *cpu_data = per_cpu_ptr(&mape_cpus, cpu);
	s64 latency_us;
	s64 next_timer_us;
	ktime_t delta_tick;
	int max_depth;
	unsigned int predicted_us;
	unsigned int predicted_idx;

	cpu_data->select_time = ktime_get();

	mape_update(drv, dev, cpu_data);

#if IS_ENABLED(CONFIG_XRING_SCHED_WALT)
	if (cpu_halted(cpu)) {
		custom_set_reason(HALTED);
		return drv->state_count - 1;
	}
#endif

	max_depth = custom_get_allowed_depth(drv, cpu);
	if (max_depth == 0) {
		*stop_tick = !(drv->states[0].flags & CPUIDLE_FLAG_POLLING);
		custom_set_reason(LIMITED);
		return 0;
	}

	latency_us = div_s64(cpuidle_governor_latency_req(cpu), NSEC_PER_USEC);
	if (latency_us < 0)
		latency_us = 0;

	next_timer_us = ktime_to_us(tick_nohz_get_sleep_length(&delta_tick));
	if (next_timer_us < 0) {
		next_timer_us = 0;
		delta_tick = 0;
	}

	agent_predict(drv, dev, cpu_data, latency_us, next_timer_us);

	predicted_idx = cpu_data->agents[cpu_data->winning_agent].predicted;
	predicted_us = cpu_data->agents[cpu_data->winning_agent].duration;

	/*
	 * Start a timer for the shallow predictions or the known events.
	 * If the prepration timer has started, take one more step to find
	 * a state meets the timeout.
	 */
	mape_start_timer(drv, dev, cpu_data, next_timer_us);
	if (cpu_data->timeout_state >= 0) {
		predicted_idx = cpu_data->timeout_state;
		custom_set_reason(PREP);
	}

	/* Limit the state selected under the max depth allowed */
	if (predicted_idx > max_depth) {
		custom_set_reason(LIMITED);

		for (predicted_idx = max_depth; predicted_idx > 0; predicted_idx--) {
			if (dev->states_usage[predicted_idx].disable)
				continue;

			break;
		}
	}

#if IS_ENABLED(CONFIG_XRING_CPUIDLE_DOMAIN_GOVERNOR)
	this_cpu_write(domain_cpu_predict, ktime_get() + predicted_us * NSEC_PER_USEC);
#endif

	*stop_tick = !(drv->states[predicted_idx].flags & CPUIDLE_FLAG_POLLING);

	trace_mape_select(cpu, predicted_idx, cpu_data->timeout_state,
		ktime_to_us(delta_tick), latency_us, next_timer_us, predicted_us);


	return predicted_idx;
}

static void mape_reflect(struct cpuidle_device *dev, int state)
{
	struct mape_cpu *cpu_data = per_cpu_ptr(&mape_cpus, dev->cpu);

	cpu_data->exit_time = ktime_get();
	cpu_data->freq_found = false;
	cpu_data->last_state_idx = state;

	mape_stop_timer(dev->cpu);
}

static void mape_activate(struct cpuidle_device *dev)
{
	struct mape_cpu *cpu_data = per_cpu_ptr(&mape_cpus, dev->cpu);
	int i;

	/* Reset prediction state; leave hrtimer infra and prep_time intact */
	memset(&cpu_data->idle_hist,  0, sizeof(cpu_data->idle_hist));
	memset(&cpu_data->sched_hist, 0, sizeof(cpu_data->sched_hist));
	memset(&cpu_data->irq_hist,   0, sizeof(cpu_data->irq_hist));

	for (i = 0; i < AGENT_LAST; i++) {
		cpu_data->agents[i].score               = 0;
		cpu_data->agents[i].predicted           = -1;
		cpu_data->agents[i].found               = false;
		cpu_data->agents[i].duration            = 0;
		cpu_data->agents[i].shallow_miss_streak = 0;
		cpu_data->agents[i].correct_streak      = 0;
		cpu_data->agents[i].state0_credits      = 0;
	}

	cpu_data->winning_agent      = 0;
	cpu_data->last_state_idx     = -1;
	cpu_data->timeout_state      = -1;
	cpu_data->total_residency_us = 0;
	cpu_data->freq_found         = 0;
	cpu_data->prep_armed         = 0;
	cpu_data->prep_hit           = 0;
	cpu_data->shallow_armed      = 0;
	cpu_data->shallow_prep_wait  = 0;
	cpu_data->shallow_prep_hit   = 0;
	cpu_data->shallow_underest   = 0;
}

static void mape_deactivate(struct cpuidle_device *dev)
{
	mape_stop_timer(dev->cpu);
	mape_reset_timer_state(dev->cpu);
}

static int mape_enable_device(struct cpuidle_driver *drv, struct cpuidle_device *dev)
{
	struct mape_cpu *cpu_data = per_cpu_ptr(&mape_cpus, dev->cpu);
	int i = 0;
	int ret;

	if (WARN_ON_ONCE(drv->state_count > CPUIDLE_STATE_MAX))
		return -EINVAL;

	memset(cpu_data, 0, sizeof(*cpu_data));
	cpu_data->last_state_idx = -1;

	ret = mape_timer_init(drv, dev);
	if (ret)
		return ret;

	ret = mape_sysfs_enable(drv, dev);
	if (ret)
		return ret;

	custom_clear_stat(dev->cpu);

	/* Agent init */
	for (i = 0; i < AGENT_LAST; i++)
		cpu_data->agents[i].op = &agent_ops[i];

	cpu_data->cfg = per_cpu_ptr(&custom_idle_config, dev->cpu);
	cpu_data->dev = per_cpu_ptr(&custom_idle_device, dev->cpu);

	/*
	 * Set the prepration time to half the total latency, because
	 * the scheduler is tracking the CPU sleep time, it will try to
	 * avoid the short sleep CPUs. Also the value is configurable.
	 */
	for (i = 0; i < drv->state_count; i++)
		cpu_data->state[i].prep_time_us = drv->states[i].exit_latency / 2;

	return 0;
}

static void mape_disable_device(struct cpuidle_driver *drv, struct cpuidle_device *dev)
{
	mape_sysfs_disable(drv, dev);
	mape_timer_deinit(drv, dev);
}

struct algo_ops mape_algo_ops = {
	.name       = "mape",
	.enable     = mape_enable_device,
	.disable    = mape_disable_device,
	.activate   = mape_activate,
	.deactivate = mape_deactivate,
	.select     = mape_select,
	.reflect    = mape_reflect,
};

int mape_init(void)
{
	int ret;

	ret = agent_init();
	if (ret)
		return ret;

	ret = mape_sysfs_init();
	if (ret)
		return ret;

	ret = register_trace_irq_handler_entry(mape_trace_irq_entry, NULL);
	if (ret) {
		pr_warn("mape: failed to register irq handler trace\n");
		mape_sysfs_exit();
		return ret;
	}

	ret = register_trace_ipi_raise(mape_trace_ipi_event, NULL);
	if (ret) {
		pr_warn("mape: failed to register ipi raise trace\n");
		unregister_trace_irq_handler_entry(mape_trace_irq_entry, NULL);
		mape_sysfs_exit();
		return ret;
	}

	return 0;
}

void mape_exit(void)
{
	unregister_trace_irq_handler_entry(mape_trace_irq_entry, NULL);
	unregister_trace_ipi_raise(mape_trace_ipi_event, NULL);
	mape_sysfs_exit();
}
