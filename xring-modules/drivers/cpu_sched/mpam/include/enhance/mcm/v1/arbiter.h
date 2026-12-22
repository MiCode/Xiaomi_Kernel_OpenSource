/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#ifndef _ARBITER_H_
#define _ARBITER_H_

#include "mpam_base.h"

#define ARB_INVALID_VALUE 0xFFFFFFFF

enum arbiter_type {
	ARB_TYPE_CMIN = 0,
	ARB_TYPE_MAX
};

enum arbiter_source {
	ARB_SOURCE_SYSFS = 0,
	ARB_SOURCE_MONITOR,
	ARB_SOURCE_MAX
};

enum arbiter_priority {
	ARB_PRIO_SYSFS   = 10,
	ARB_PRIO_MONITOR = 0,
};

struct arbiter_partid_info {
	u32 source_values[ARB_SOURCE_MAX];
	int source_prio[ARB_SOURCE_MAX];
	u32 applied_value;
};

#if IS_ENABLED(CONFIG_XRING_MPAM_MCM_V1_TUNER)

typedef int (*arbiter_set_fn_t)(struct mpam_msc *msc, u32 partid, u32 value);
typedef int (*arbiter_get_fn_t)(struct mpam_msc *msc, u32 partid, u32 *value);

struct arbiter_vote_entry {
	struct arbiter_config *cfg;
	u32 partid;
	enum arbiter_type arb_type;
	enum arbiter_source source;
	int prio;
	u32 value;
};

struct arbiter_partid_data {
	struct arbiter_vote_entry *entries[ARB_SOURCE_MAX];
	spinlock_t lock;
};

struct arbiter_config {
	arbiter_set_fn_t set;
	arbiter_get_fn_t get;
	u32 *default_values;
	struct arbiter_partid_data *partid_data;
	struct mpam_msc *msc;
};

int arbiter_init(struct mpam_msc *msc);
int arbiter_register(enum arbiter_type type, arbiter_set_fn_t set,
		     arbiter_get_fn_t get, u32 default_value);
void arbiter_entry_init(struct arbiter_vote_entry *entry,
			enum arbiter_type type, u32 partid,
			enum arbiter_source source, enum arbiter_priority prio);
int arbiter_vote(struct arbiter_vote_entry *entry, u32 value);
int arbiter_get_info(enum arbiter_type type, u32 partid,
		     struct arbiter_partid_info *info);

#else /* !CONFIG_XRING_MPAM_MCM_V1_TUNER */

struct arbiter_vote_entry {
	u32 partid;
	enum arbiter_type arb_type;
};

static inline int arbiter_init(struct mpam_msc *msc)
{
	return 0;
}

static inline int arbiter_register(enum arbiter_type type,
				   void *set, void *get, u32 default_value)
{
	return 0;
}

static inline void arbiter_entry_init(struct arbiter_vote_entry *entry,
				      enum arbiter_type type, u32 partid,
				      enum arbiter_source source,
				      enum arbiter_priority prio)
{
}

static inline int arbiter_vote(struct arbiter_vote_entry *entry, u32 value)
{
	return 0;
}

static inline int arbiter_get_info(enum arbiter_type type, u32 partid,
				   struct arbiter_partid_info *info)
{
	return 0;
}

#endif /* CONFIG_XRING_MPAM_MCM_V1_TUNER */

#endif /* _ARBITER_H_ */
