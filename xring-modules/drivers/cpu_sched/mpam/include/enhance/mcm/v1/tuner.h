/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#ifndef _TUNER_H_
#define _TUNER_H_

#include "mpam_base.h"
#include "enhance/mcm/v1/arbiter.h"

/*
 * L3 event types for MCM event counters.
 * Values are used as both event_select identifiers and bitmask flags.
 */
#define TUNER_EVT_L3_MISS	BIT(0)	/* 0x1 */
#define TUNER_EVT_L3_HIT	BIT(1)	/* 0x2 */
#define TUNER_EVT_L3_REPLACE	BIT(2)	/* 0x4 */

#define TUNER_EVT_COUNT		3
#define TUNER_EVT_ALL_READY	(TUNER_EVT_L3_MISS | TUNER_EVT_L3_HIT | \
				 TUNER_EVT_L3_REPLACE)

/* Default: process every 10 scheduler ticks (~10ms at HZ=1000) */
#define TUNER_TICK_INTERVAL	10

#define TUNER_MAX_MONITORS	8
#define TUNER_MAX_PARTID	64

/* Default tuner limits */
#define CMIN_UP_LIMIT_DEFAULT	0x2000
#define CMIN_DOWN_LIMIT_DEFAULT	0
#define TUNER_RATIO_SCALE		100	/* target_ratio percentage base */
#define TUNER_TARGET_RATIO_DEFAULT	5	/* 5% */

struct tuner_monitor;

/* Per-partid monitoring state for one monitor type (e.g. cmin or cmax) */
struct tuner_partid_state {
	u16 partid;
	u32 evt_val[TUNER_EVT_COUNT]; /* cached counter values: [miss, hit, replace] */
	u8 evt_ready; /* bitmask of which events are configured */
	/* tuner sysfs per-partid params */
	u32 up_limit;
	u32 down_limit;
	u32 target_ratio; /* x100, e.g. 500 = 5.0 */
};

/*
 * Calculate the target value based on event counters.
 * Return ARB_INVALID_VALUE to abstain from voting.
 */
typedef u32 (*tuner_calc_fn_t)(struct tuner_monitor *mon,
				struct tuner_partid_state *state);

/*
 * A tuner monitor tracks one MPAM parameter (cmin, cmax, etc.)
 * across all partids. Each monitor has its own arbiter config for voting.
 */
struct tuner_monitor {
	const char *name;

	/* arbiter type for this monitor */
	enum arbiter_type arb_type;

	/* per-partid data, allocated at register time */
	struct tuner_partid_state *states;
	struct arbiter_vote_entry *vote_entries;

	u16 partid_count;

	/* callback function */
	tuner_calc_fn_t calc_fn;

	/* sysfs kobject for this monitor (tuner/cmin or tuner/cmax) */
	struct kobject kobj;
};

#if IS_ENABLED(CONFIG_XRING_MPAM_MCM_V1_TUNER)
extern struct arbiter_vote_entry *sysfs_vote_cmin;

int tuner_init(struct mpam_msc *msc);
int tuner_register_monitor(struct mpam_msc *msc, const char *name,
			   enum arbiter_type type, tuner_calc_fn_t calc_fn);
int tuner_sysfs_init(struct mpam_msc *msc);
int tuner_set_enabled(bool enable);

u32 tuner_calc_cmin(struct tuner_monitor *mon,
		    struct tuner_partid_state *state);
#else
static inline int tuner_init(struct mpam_msc *msc)
{
	return 0;
}
static inline int tuner_register_monitor(struct mpam_msc *msc, const char *name,
					 enum arbiter_type type,
					 tuner_calc_fn_t calc_fn)
{
	return 0;
}
#endif

#endif /* _TUNER_H_ */
