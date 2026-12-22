/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */
#ifndef __SYS_DOZE_H__
#define __SYS_DOZE_H__

#if defined(__KERNEL__) && !defined(__NuttX__)
#include <dt-bindings/xring/platform-specific/pm/include/sys_doze_plat.h>
#else
#include "pm/include/sys_doze_plat.h"
#endif

struct doze_lpctrl_vote_info {

	unsigned int vote_cnt[VOTER_DOZLP_LPCORE_MAX + 1];

	unsigned long long vote_time[VOTER_DOZLP_LPCORE_MAX][SYS_DOZE_SAVE_CNT];
	unsigned long long last_vote_doze_time[VOTER_DOZLP_LPCORE_MAX + 1];
	unsigned long long doze_dur[VOTER_DOZLP_LPCORE_MAX + 1];

	unsigned int hw_state[SYS_DOZE_SAVE_CNT];
	unsigned int soft_state[SYS_DOZE_SAVE_CNT];

	unsigned int enter_cnt[SYS_DOZE_SAVE_CNT];

	unsigned char cur_voter[VOTER_DOZLP_LPCORE_MAX];

	unsigned char lpctrl_vote;
};

struct doze_xctrl_vote_info {

	unsigned int vote_cnt[VOTER_DOZXC_XCTRL_MAX + 1];

	unsigned long long vote_time[VOTER_DOZXC_XCTRL_MAX][SYS_DOZE_SAVE_CNT];
	unsigned long long last_vote_doze_time[VOTER_DOZXC_XCTRL_MAX + 1];
	unsigned long long doze_dur[VOTER_DOZXC_XCTRL_MAX + 1];

	unsigned int hw_state[SYS_DOZE_SAVE_CNT];
	unsigned int soft_state[SYS_DOZE_SAVE_CNT];

	unsigned int enter_cnt[SYS_DOZE_SAVE_CNT];

	unsigned char cur_voter[VOTER_DOZXC_XCTRL_MAX];

	unsigned char xctrl_vote;
};

struct doze_ap_vote_info {

	unsigned int vote_cnt[VOTER_DOZAP_AP_MAX + 1];

	unsigned long long vote_time[VOTER_DOZAP_AP_MAX][SYS_DOZE_SAVE_CNT];
	unsigned long long last_vote_doze_time[VOTER_DOZAP_AP_MAX + 1];
	unsigned long long doze_dur[VOTER_DOZAP_AP_MAX + 1];

	unsigned int hw_state[SYS_DOZE_SAVE_CNT];
	unsigned int soft_state[SYS_DOZE_SAVE_CNT];

	unsigned int enter_cnt[SYS_DOZE_SAVE_CNT];

	unsigned char cur_voter[VOTER_DOZAP_AP_MAX];

	unsigned char ap_vote;
};
#endif
