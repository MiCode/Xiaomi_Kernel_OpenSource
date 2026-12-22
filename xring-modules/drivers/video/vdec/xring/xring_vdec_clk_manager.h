/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#ifndef _XRING_VDEC_CLK_MANAGER_H_
#define _XRING_VDEC_CLK_MANAGER_H_

#include <linux/clk.h>
#include <linux/hashtable.h>
#include <linux/types.h>
#include <linux/of.h>
#include <dt-bindings/xring/platform-specific/vpu/vdec/xring_dec_dvfs.h>

#define OWNER_HASH_BITS 6

enum clk_mgr_update_mode {
	CLK_MGR_PUSH,
	CLK_MGR_POP
};

enum xring_vdec_clk_rate_type {
	XRING_VDEC_CLK_RATE_PROFILE_0,
	XRING_VDEC_CLK_RATE_PROFILE_1,
	XRING_VDEC_CLK_RATE_PROFILE_2,
	XRING_VDEC_CLK_RATE_PROFILE_3,
	XRING_VDEC_CLK_RATE_MAX_NUM
};

struct cmdbuf_clk_rate_mgr {
	u32 rate;
	u32 ref_count;
};

struct xring_vdec_clk_mgr {
	struct clk *clk;
	u16 count;
	struct cmdbuf_clk_rate_mgr clk_rate[XRING_VDEC_CLK_RATE_MAX_NUM];
	u32 pixel_level[XRING_VDEC_CLK_RATE_MAX_NUM];
	u32 sec_pixel_level[XRING_VDEC_CLK_RATE_MAX_NUM];
	DECLARE_HASHTABLE(owner_ht, OWNER_HASH_BITS);
	u32 secure_count;
	spinlock_t spin_lock;
	u32 cur_rate;
	u32 cur_pixel_freq;
	u32 cur_bitrate_freq;
	u32 max_bitrate[DEC_FORMAT_MAX];
	u32 sec_max_bitrate[DEC_FORMAT_MAX];
	u32 user_clk_rate;
	u32 print_clk;
};

struct xring_vdec_owner_data {
	void *owner;
	u64 key;
	struct XRingDecFreq freq;
	bool idle;
	u64 task_time;
	struct hlist_node node;
	u32 calc_pixel;
	u32 normalized_bitrate;
};


struct xring_vdec_clk_ops {
	const char *name;
	struct xring_vdec_clk_mgr *(*clk_mgr_init)(void *clk);
	int (*clk_mgr_deinit)(struct xring_vdec_clk_mgr *cm);
	void (*clk_mgr_update)(void *vcmd_mgr, void *obj, enum clk_mgr_update_mode mode);
	int (*clk_rate_config)(void *dev, void *vcmd_mgr, void *obj);

	u32 (*clk_mgr_update_owner)(void *vcmd_mgr, void *owner, struct XRingDecFreq *dec_freq);
	int (*clk_mgr_remove_owner)(void *vcmd_mgr, void *owner);
};

extern struct xring_vdec_clk_ops xring_vdec_clk_ops;
#endif /* _VDEC_CLK_MANAGER_H_ */
