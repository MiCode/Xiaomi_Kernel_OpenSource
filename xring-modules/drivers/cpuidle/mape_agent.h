/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 */

#ifndef __CPUIDLE_MAPE_AGENT_H__
#define __CPUIDLE_MAPE_AGENT_H__

#include <linux/cpuidle.h>
#include <trace/events/irq.h>
#include <trace/events/ipi.h>


unsigned int agent_timer_predict(struct cpuidle_driver *drv, struct cpuidle_device *dev,
				 unsigned int next_timer_us);
unsigned int agent_idle_predict(struct cpuidle_driver *drv, struct cpuidle_device *dev,
				unsigned int next_timer_us);
unsigned int agent_irq_predict(struct cpuidle_driver *drv, struct cpuidle_device *dev,
			       unsigned int next_timer_us);
unsigned int agent_sched_predict(struct cpuidle_driver *drv, struct cpuidle_device *dev,
				 unsigned int next_timer_us);


void mape_trace_irq_entry(void *data, int irq, struct irqaction *action);
void mape_trace_ipi_event(void *ignore, const struct cpumask *mask, const char *unused);

int agent_init(void);

#endif
