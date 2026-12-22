/* SPDX-License-Identifier: GPL-2.0-or-later */

#ifndef __LP_MNT_PLAT_H__
#define __LP_MNT_PLAT_H__

#include <pcsm.h>

#define CLK_SET_ADDR		PCSM_CLKGT_SET
#define CLK_CLR_ADDR		PCSM_CLKGT_CLR
#define LP_MODE_SEL_ADDR(x)	(PCSM_CNT0_POWER_MODE_SEL + (x) * 4)
#define CNT_EN_ADDR		PCSM_CNT_ENABLE
#define CNT_CLR_ADDR		PCSM_CNT_CLR
#define CNT_MODE_SEL_ADDR	PCSM_CNT_MODE_SEL
#define CNT_ADDR(x)		(PCSM_PCSMPSTATE_CNT0_L + (x) * 8)
#define SCALE_THR_ADDR		PCSM_SCALE_THR

#define CNT_NUM 12
#define CNT_MASK ((1 << CNT_NUM) - 1)
#define CNT_VAL_MAX ((2ULL << 48) - 1)
#define LP_MODE_MAX 0b1001110
#define SCALE_MAX ((1 << 8) - 1)
#define CLK_CPU_PERIPH_KHZ 245760

#define CPU_NUM 10
#define CME_NUM 2
#define OP_MODE_NUM 9
#define CPU_PWR_MODE_NUM 3
#define CME_PWR_MODE_NUM 2
#define L3_PWR_MODE_NUM 5

#define LP_MODE_STRLEN_MAX 7
static const char *lp_mode_str_list[LP_MODE_MAX + 1] = {
	"cpu0 ON", "cpu0 FL", "cpu0 OF",
	"cpu1 ON", "cpu1 FL", "cpu1 OF",
	"cpu2 ON", "cpu2 FL", "cpu2 OF",
	"cpu3 ON", "cpu3 FL", "cpu3 OF",
	"cpu4 ON", "cpu4 FL", "cpu4 OF",
	"cpu5 ON", "cpu5 FL", "cpu5 OF",
	"cpu6 ON", "cpu6 FL", "cpu6 OF",
	"cpu7 ON", "cpu7 FL", "cpu7 OF",
	"cpu8 ON", "cpu8 FL", "cpu8 OF",
	"cpu9 ON", "cpu9 FL", "cpu9 OF",
	"cme0 ON", "cme0 OF", "cme1 ON", "cme1 OF",
	"ASFR ON", "ASFR FC", "ASFR FL", "ASFR MM", "ASFR OF",
	"ASHR ON", "ASHR FC", "ASHR FL", "ASHR MM", "ASHR OF",
	"ASSO ON", "ASSO FC", "ASSO FL", "ASSO MM", "ASSO OF",
	"OSFR ON", "OSFR FC", "OSFR FL", "OSFR MM", "OSFR OF",
	"OSHR ON", "OSHR FC", "OSHR FL", "OSHR MM", "OSHR OF",
	"OSSO ON", "OSSO FC", "OSSO FL", "OSSO MM", "OSSO OF",
	"HSFR ON", "HSFR FC", "HSFR FL", "HSFR MM", "HSFR OF",
	"HSHR ON", "HSHR FC", "HSHR FL", "HSHR MM", "HSHR OF",
	"HSSO ON", "HSSO FC", "HSSO FL", "HSSO MM", "HSSO OF",
};
static const char * const pwr_mode_str_list[] = {"ON", "FUNCRET", "FULLRET", "MEMRET", "OFF", "ERROR"};

static inline u32 cpu_id_to_lp_mode(u32 cpu_id)
{
	return cpu_id * CPU_PWR_MODE_NUM;
}
static inline u32 complex_to_lp_mode(void)
{
	return CPU_NUM * CPU_PWR_MODE_NUM;
}
static inline u32 op_mode_to_lp_mode(u32 op_mode)
{
	return CPU_NUM * CPU_PWR_MODE_NUM + CME_NUM * CME_PWR_MODE_NUM
		+ op_mode * L3_PWR_MODE_NUM;
}

#endif
