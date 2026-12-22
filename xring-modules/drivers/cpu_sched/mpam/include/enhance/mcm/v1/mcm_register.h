/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#ifndef __MCMREGS_H__
#define __MCMREGS_H__

#include "linux/types.h"

#define MCM_BMRW_SHIFT			16
#define MCM_MAX_MON_ID			15
#define MCM_MAX_AVG_ALLOC_MON_ID	5

#define MCM_UTIL_REG_MCM_GEAR0		0x1500
#define MCM_UTIL_REG_MCM_GEAR1		0x1508
#define MCM_UTIL_REG_MCM_CFG0		0x1510
#define MCM_UTIL_REG_MCM_CFG1		0x1518
#define MCM_UTIL_REG_MCM_MONCFG(id)	(0x1520 + (id) * 8)
#define MCM_UTIL_REG_MCM_QOSMAP		0x1560
#define MCM_UTIL_REG_MCM_GRP(id)	(0x1600 + (id) * 8)

union mcm_gear0 {
	u32 val;
	struct {
		u32 cmin	: 16;
		u32 cmax	: 16;
	} field;
};
#define MCM_CMIN_MASK			0x00ffU
#define MCM_MAX_MASK			0xff00U

union mcm_gear1 {
	u32 val;
	struct {
		u32 softcmax		: 16;
		u32 cache_properity	: 2;
		u32 softcmax_limit	: 1;
	} field;
};

#define MCM_GEAR1_CACHE_PROPERITY_MAX	2

union mcm_cfg0 {
	u32 val;
	struct {
		u32 partid_alloc_mask	: 8;
		u32 partid_select	: 3;
		u32 reverse0		: 1;
		u32 qos_enable		: 1;
		u32 reverse1		: 3;
		u32 bit_mask		: 16;
	} field;
};

#define MCM_CFG0_ALLOC_MASK_MASK	0x00ff
#define MCM_CFG0_PARTID_SELECT_MASK	0x0700
#define MCM_CFG0_QOS_ENABLE_MASK	0x1000

union mcm_cfg1 {
	u32 val;
	struct {
		u32 tlb_remap_mask	: 8;
		u32 cache_properity0	: 2;
		u32 cache_properity1	: 2;
		u32 cache_properity2	: 2;
		u32 tlb_remap_mode	: 2;
		u32 bit_mask		: 16;
	} field;
};

#define MCM_CFG1_CACHE_PROPERITY_MAX	3
#define MCM_TLB_REMAP_MODE_MAX		3

#define MCM_CFG1_TLB_REMAP_MASK_MASK	0x00ff
#define MCM_CFG1_CACHE_PROPERITY0_MASK	0x0300
#define MCM_CFG1_CACHE_PROPERITY1_MASK	0x0c00
#define MCM_CFG1_CACHE_PROPERITY2_MASK	0x3000
#define MCM_CFG1_TLB_REMAP_MODE_MASK	0xc000

#define MCM_QOSMAP_MASK			0x7777777U

union mcm_event_timer_cfg {
	u8 val;
	struct {
		u8 event_select		: 4;
		u8 partid_select	: 3;
		u8 enable		: 1;
	} field;
};

#define MCM_EVENT_TIMER_CFG_EVENT_SELECT_MASK	0x0f
#define MCM_EVENT_TIMER_CFG_PARTID_SELECT_MASK	0x70
#define MCM_EVENT_TIMER_CFG_ENABLE_MASK		0x80

union mcm_event_timer_cfg_reg {
	u32 val;
	struct {
		union mcm_event_timer_cfg timer[2];
		u32 bit_mask		: 16;
	} field;
};

#define MCM_EVENT_TIMER_CFG_SHIFT(i, mask)	((mask) << ((i) * 8))
#define MCM_EVENT_TIMER_CFG_MASK(i)		(0x00ff << ((i) * 8))

union mcm_event_counter {
	u32 val;
	struct {
		u32 counter		: 25;
		u32 reserved		: 5;
		u32 overflow		: 1;
		u32 valid		: 1;
	} field;
};

union mcm_avg_alloc_counter {
	u32 val;
	struct {
		u32 counter		: 23;
		u32 depth		: 7;
		u32 overflow		: 1;
		u32 valid		: 1;
	} field;
};

#define MCM_APB_ALLOC_CNT_OFFSET(id)		(0U + (id) * 4)
#define MCM_APB_AVG_ALLOC_CNT_OFFSET(id)	(0x20 + (id) * 4)
#define MCM_APB_MON_ENABLE_SHIFT		3
#define MCM_APB_MON_PARTID_SHIFT		0
#define MCM_APB_MON_ENABLE_MASK			(0x1U << MCM_APB_MON_ENABLE_SHIFT)
#define MCM_APB_MON_PARTID_MASK			(0x7U << MCM_APB_MON_PARTID_SHIFT)
#define MCM_APB_MON_CFG				0x0034

#define MCM_APB_MON_CFG_DEPTH_MAX		0x3fU
#define MCM_APB_MON_CFG_SCALE_MAX		0xffffU

#endif  // __MCMREGS_H__
