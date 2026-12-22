/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef __XRING_CPUFREQ_HW_H__
#define __XRING_CPUFREQ_HW_H__

#if IS_ENABLED(CONFIG_XRING_CPUFREQ_DRV)
bool xr_cpufreq_get_vote_maxfreq(unsigned int cpu, uint32_t *max_freq);
#else
static inline bool xr_cpufreq_get_vote_maxfreq(unsigned int cpu, uint32_t *max_freq) { return false; };
#endif

#endif
