/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */
#ifndef __INCLUDE_DOZE_PRIVATE_H__
#define __INCLUDE_DOZE_PRIVATE_H__

#undef pr_fmt
#define pr_fmt(fmt)	"[DOZE]:%s:%d " fmt, __func__, __LINE__
#define xr_doze_print(s, fmt, args ...) \
	do { \
		if (s == NULL) \
			pr_info(fmt, ##args); \
		else \
			seq_printf(s, fmt, ##args); \
	} while (0)

#define MAX_ARGS_LEN		50
#define ALL_HARD_MASK 0xFFFFFFFF
#define ALL_BIT_MASK 0xFFFF
#define DOZE_USEC_SEL 0x1
#define SPM_SHMEM_ADDR DOZE_DDR_ADDR_AP
#define SPM_SHMEM_SIZE LPCTRL_DDR_DOZE_SIZE
#define TIMESTAMP_FREQ 2730375
#define SYS_CTRL_CLK_FREQ 49147000

extern struct doze_ap_vote_info g_doze_ap_vote_info;
extern const char *g_sys_doze_hw_voter_label[DOZE_VOTER_MAX];
extern const char *g_sys_doze_lp_voter_label[VOTER_DOZLP_LPCORE_MAX];
extern const char *g_sys_doze_xc_voter_label[VOTER_DOZXC_XCTRL_MAX];
extern const char *g_sys_doze_ap_voter_label[VOTER_DOZAP_AP_MAX];

bool doze_voter_check(unsigned int voter_id);
bool is_doze_soft_vote(unsigned int voter_bit);
bool is_valid_voter(unsigned int voter);

#if IS_ENABLED(CONFIG_XRING_DOZE_DEBUG)
void doze_vote_debugfs_init(void);
void doze_vote_debugfs_deinit(void);
#endif

#endif /* __INCLUDE_DOZE_PRIVATE_H__ */
