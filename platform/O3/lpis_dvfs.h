/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
 */

#ifndef __INCLUDE_LPIS_DVFS_H__
#define __INCLUDE_LPIS_DVFS_H__

#include <comm/utils.h>

#define LPIS_VOLT0_MV	600
#define LPIS_VOLT1_MV	750
#define LPIS_VOLT2_MV	800

enum {
	LPIS_FREQ_LEVEL_0 = 0,
	LPIS_FREQ_LEVEL_1,
	LPIS_FREQ_LEVEL_2,
	LPIS_FREQ_LEVEL_3,
	LPIS_FREQ_LEVEL_MAX,
};

enum {
	LPIS_VOLT_LEVEL_0 = 0,
	LPIS_VOLT_LEVEL_1,
	LPIS_VOLT_LEVEL_2,
	LPIS_VOLT_LEVEL_MAX,
};

enum {
	LPIS_VOTER_LPCTRL = 0,
	LPIS_VOTER_SENSORHUB,
	LPIS_VOTER_AUDIO,
	LPIS_VOTER_TEMP,
	LPIS_VOTER_MAX,
};

#ifdef CONFIG_CHIPTEST_LPIS_DVFS
u32 *get_lpis_dvfs_voter_ptr(void);
s32 lpis_dvfs_get_volt(u16 *volt_mv);
#endif

#ifdef CONFIG_LPIS_DVFS
s32 lpis_dvfs_vote_volt(u32 voter_id, u32 volt_level);
u32 lpis_dvfs_get_cur_volt_level(void);
int lpis_dvfs_set_volt_level(u32 volt_level, bool is_cold_state);
s32 adsp_dvfs_get_normal_vote(void);
s32 adsp_dvfs_get_cold_vote(void);
int lpis_avs_set_volt(void);
u32 lpis_dvfs_get_lpctrl_freq(void);
u32 *get_lpis_dvfs_voter_data(void);
struct dvfs_time_stat *dvfs_time_stat_get(void);
void dvfs_time_stat_reset(void);
#else
static inline s32 lpis_dvfs_vote_volt(u32 voter_id, u32 volt_level) { return 0; }
#endif

#endif
