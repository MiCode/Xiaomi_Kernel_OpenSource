/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */
#ifndef __NPU_LP_DEFINE_H__
#define __NPU_LP_DEFINE_H__

#include <fcm_acpu_address_map.h>
#include <vote_mng_lpcore.h>

#define NPU_THERMAL_VOTE_CH		0

#define NPU_PROF_CORE_FREQ_ADDR		SC_RSV_NS_BASE_10
#define NPU_PROF_VDSP_FREQ_ADDR		SC_RSV_NS_BASE_11
#define NPU_PROF_LOGIC_VOL_ADDR		SC_RSV_NS_BASE_12

#define NPU_FREQ_MASK			0xfff
#define NPU_LOGIC_MEM_MASK		0xfff

#define NPU_VOTEMNG_ACPU_ARB		(ACPU_LPCTRL_VOTEMNG + VOTE_MNG_LPCORE_M2_ARB1_CFG)

#endif
