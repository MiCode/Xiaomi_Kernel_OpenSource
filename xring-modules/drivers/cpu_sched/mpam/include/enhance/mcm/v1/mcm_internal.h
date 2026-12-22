/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

 #ifndef _MCM_INTERNAL_H_
 #define _MCM_INTERNAL_H_

#include "mpam_base.h"

struct hw_timer_config {
	u8 enable;
	u16 depth;
	u16 scale;
};

struct mcm_event_counter_info {
	u8 enable;
	u8 event_select;
	u16 partid_select;
	u32 val;
	u64 overflow;
	u64 miss;
	spinlock_t config_lock;
};

struct mcm_avg_counter_info {
	u8 enable;
	u16 partid_select;
	u32 val;
	u64 overflow;
	u64 miss;
};

struct mcm_dev {
	void __iomem *utility_base;
	void __iomem **slice_base;
	u32 slice_cnt;
	u32 event_cnt;
	u32 avg_alloc_cnt;
	u32 cache_config_max;
	struct mcm_event_counter_info *event_cnt_info;
	struct mcm_avg_counter_info *avg_alloc_cnt_info;
	struct hw_timer_config timer_config;
};

/* Only Positive value is valid, -1 is invalid */
struct mcm_cache_params {
	s64 cmin;
	s64 cmax;
	s64 softcmax;
	s64 cache_properity;
	s64 softcmax_limit;
};

#define MPAM_MCM_CONFIG_INVALID		(-1)

int cache_alloc_policy_config(struct mpam_msc *msc,
			      u32 partid,
			      int cmin,
			      int cmax,
			      int softcmax,
			      int cache_properity,
			      int softcmax_limit);
void get_alloc_policy_config(struct mpam_msc *msc,
			     u32 partid,
			     u32 *cmin,
			     u32 *cmax,
			     u32 *softcmax,
			     u32 *cache_properity,
			     u8 *softcmax_limit);

int mcm_qos_enable_set(struct mpam_msc *msc, u32 qos_enable);
int mcm_qos_enable_get(struct mpam_msc *msc, u32 *qos_enable);
int mcm_qosmap_set(struct mpam_msc *msc, u32 qosmap);
int mcm_qosmap_get(struct mpam_msc *msc, u32 *qosmap);

int mcm_partid_alloc_enable_set(struct mpam_msc *msc, u32 partid, u32 alloc_enable);
int mcm_partid_alloc_enable_get(struct mpam_msc *msc, u32 partid, u32 *alloc_enable);
int mcm_partid_table_walk_enable_set(struct mpam_msc *msc, u32 partid, u32 table_walk_enable);
int mcm_partid_table_walk_enable_get(struct mpam_msc *msc, u32 partid, u32 *table_walk_enable);

int mcm_partid_cmin_set(struct mpam_msc *msc, u32 partid, u32 cmin);
int mcm_partid_cmin_get(struct mpam_msc *msc, u32 partid, u32 *cmin);
int mcm_partid_cmax_set(struct mpam_msc *msc, u32 partid, u32 cmax);
int mcm_partid_cmax_get(struct mpam_msc *msc, u32 partid, u32 *cmax);
int mcm_partid_softcmax_set(struct mpam_msc *msc, u32 partid, u32 softcmax);
int mcm_partid_softcmax_get(struct mpam_msc *msc, u32 partid, u32 *softcmax);
int mcm_partid_cache_properity_set(struct mpam_msc *msc, u32 partid, u32 cache_properity);
int mcm_partid_cache_properity_get(struct mpam_msc *msc, u32 partid, u32 *cache_properity);
int mcm_partid_softcmax_limit_set(struct mpam_msc *msc, u32 partid, u32 softcmax_limit);
int mcm_partid_softcmax_limit_get(struct mpam_msc *msc, u32 partid, u32 *softcmax_limit);

int mcm_cache_properity_cmin_set(struct mpam_msc *msc, u32 cache_properity);
int mcm_cache_properity_cmin_get(struct mpam_msc *msc, u32 *cache_properity);
int mcm_cache_properity_cmax_set(struct mpam_msc *msc, u32 cache_properity);
int mcm_cache_properity_cmax_get(struct mpam_msc *msc, u32 *cache_properity);
int mcm_cache_properity_softcmax_set(struct mpam_msc *msc, u32 cache_properity);
int mcm_cache_properity_softcmax_get(struct mpam_msc *msc, u32 *cache_properity);

int mcm_tlb_remap_mode_set(struct mpam_msc *msc, u32 tlb_remap_mode);
int mcm_tlb_remap_mode_get(struct mpam_msc *msc, u32 *tlb_remap_mode);

int mcm_evt_cnt_enable_set(struct mpam_msc *msc, u32 counter_id, u32 enable);
int mcm_evt_cnt_enable_get(struct mpam_msc *msc, u32 counter_id, u32 *enable);
int mcm_evt_cnt_partid_select_set(struct mpam_msc *msc, u32 counter_id, u32 partid_select);
int mcm_evt_cnt_partid_select_get(struct mpam_msc *msc, u32 counter_id, u32 *partid_select);
int mcm_evt_cnt_event_select_set(struct mpam_msc *msc, u32 counter_id, u32 event_select);
int mcm_evt_cnt_event_select_get(struct mpam_msc *msc, u32 counter_id, u32 *event_select);
int mcm_evt_cnt_cnt_get(struct mpam_msc *msc, u32 counter_id, u32 *val);

int mcm_alloc_cnt_get(struct mpam_msc *msc, u32 slice_id, u32 partid, u32 *val);
int mcm_avg_alloc_cnt_enable_set(struct mpam_msc *msc, u32 counter_id, u32 enable);
int mcm_avg_alloc_cnt_enable_get(struct mpam_msc *msc, u32 counter_id, u32 *enable);
int mcm_avg_alloc_cnt_partid_select_set(struct mpam_msc *msc, u32 counter_id, u32 partid_select);
int mcm_avg_alloc_cnt_partid_select_get(struct mpam_msc *msc, u32 counter_id, u32 *partid_select);

int mcm_avg_alloc_cnt_get(struct mpam_msc *msc, u32 counter_id, u32 *val);

int mcm_pmg_bypass_set(struct mpam_msc *msc, u32 cpumask);
int mcm_mon_enable_set(struct mpam_msc *msc, u32 enable);
int mcm_mon_enable_get(struct mpam_msc *msc, u32 *enable);
int mcm_mon_depth_set(struct mpam_msc *msc, u32 depth);
int mcm_mon_depth_get(struct mpam_msc *msc, u32 *depth);
int mcm_mon_scale_set(struct mpam_msc *msc, u32 scale);
int mcm_mon_scale_get(struct mpam_msc *msc, u32 *scale);

#if IS_ENABLED(CONFIG_XRING_MPAM_DEBUG)
ssize_t mcm_config_info_dump(struct mpam_msc *msc, char *buf, size_t length);
#endif /* CONFIG_XRING_MPAM_DEBUG */
#endif /* _MCM_INTERNAL_H_ */
