/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#ifndef _XRING_VENC_CLK_MANAGER_H_
#define _XRING_VENC_CLK_MANAGER_H_

#include <linux/clk.h>
#include <linux/hashtable.h>
#include <linux/of.h>
#include <linux/types.h>
#include "xring/power_mgr/xring_venc_power_base.h"
#include <dt-bindings/xring/platform-specific/vpu/venc/xring_enc_dvfs.h>

#define OWNER_HASH_BITS 6

enum xring_venc_clk_rate_type {
	XRING_VENC_CLK_RATE_PROFILE_0,
	XRING_VENC_CLK_RATE_PROFILE_1,
	XRING_VENC_CLK_RATE_PROFILE_2,
	XRING_VENC_CLK_RATE_PROFILE_3,
	XRING_VENC_CLK_RATE_MAX_NUM
};

enum clk_mgr_update_mode {
	CLK_MGR_PUSH,
	CLK_MGR_POP
};

struct cmdbuf_clk_rate_mgr {
	u32 rate;
	u32 ref_count;
};

struct xring_venc_clk_mgr {
	struct clk *clk;
	u16 count;
	struct cmdbuf_clk_rate_mgr clk_rate[XRING_VENC_CLK_RATE_MAX_NUM];
	u32 pixel_level[XRING_VENC_CLK_RATE_MAX_NUM];
	DECLARE_HASHTABLE(owner_ht, OWNER_HASH_BITS);
	spinlock_t spin_lock;
	u32 cur_rate;
	u32 user_clk_rate;
	u32 print_clk;
};

struct xring_venc_owner_data {
	void *owner;
	u64 key;
	struct XRingEncFreq freq;
	bool idle;
	u64 task_time;
	struct hlist_node node;
};

struct xring_venc_clk_ops {
	const char *name;
	struct xring_venc_clk_mgr* (*clk_mgr_init)(void *clk);
	int (*clk_mgr_deinit)(struct xring_venc_clk_mgr *cm);
	void (*clk_mgr_update)(void *dev, void *obj, enum clk_mgr_update_mode mode);
	int (*clk_rate_config)(void *obj, void *dev);

	u32 (*clk_mgr_update_owner)(void *vcmd_mgr, void *owner, struct XRingEncFreq *dec_freq);
	int (*clk_mgr_remove_owner)(void *vcmd_mgr, void *owner);
};

extern struct xring_venc_clk_ops xring_venc_clk_ops;
#endif
