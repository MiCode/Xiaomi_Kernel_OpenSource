/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 */

#ifndef __CPUIDLE_MAPE_TIMER_H__
#define __CPUIDLE_MAPE_TIMER_H__


DECLARE_PER_CPU(ktime_t, prep_wait_time);
DECLARE_PER_CPU(bool, prep_timer_armed);

int mape_timer_init(struct cpuidle_driver *drv, struct cpuidle_device *dev);
void mape_timer_deinit(struct cpuidle_driver *drv, struct cpuidle_device *dev);
void mape_start_timer(struct cpuidle_driver *drv, struct cpuidle_device *dev,
		      struct mape_cpu *cpu_data, unsigned int next_timer_us);
void mape_stop_timer(int cpu);
bool mape_timer_trapped(void);
void mape_reset_timer_state(int cpu);

#endif
