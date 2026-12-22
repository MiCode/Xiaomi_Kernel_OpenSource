// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#include <linux/clk.h>
#include <linux/clk-provider.h>
#include <linux/io.h>
#include <linux/notifier.h>
#include "dt-bindings/xring/platform-specific/lpis_actrl.h"
#include "dt-bindings/xring/platform-specific/fcm_acpu_address_map.h"
#include "dt-bindings/xring/xr-clock-base.h"
#include <soc/xring/hook_ringbuffer_api.h>
#include <soc/xring/securelib/securec.h>
#include <soc/xring/trace_hook_set.h>
#include <soc/xring/xr_timestamp.h>

#include "trace.h"
#include "../../xr-clk-common.h"

#define DVFS_VOTE_ERR_VALUE 0xE0F

#if IS_ENABLED(CONFIG_XRING_CLK_O1)
#define PERI_DVFS_ACTRL_VOTE_OFFSET	LPIS_ACTRL_SC_RSV_NS_3
#define MEDIA_DVFS_ACTRL_VOTE_OFFSET	LPIS_ACTRL_SC_RSV_NS_4
#else
#define PERI_DVFS_ACTRL_VOTE_OFFSET	SC_RSV_NS_BASE_3
#define MEDIA_DVFS_ACTRL_VOTE_OFFSET	SC_RSV_NS_BASE_4
#endif

enum clk_ops_type {
	TRACK_CLK_DISABLE = 0,
	TRACK_CLK_ENABLE,
	TRACK_CLK_SET_RATE,
	TRACK_TYPE_MAX,
};

static void __iomem *lpisactrl_base;

static int clk_trace_record_info_get(struct clk_hook_info *info, struct clk *clk,
		unsigned long old_rate, unsigned long new_rate, unsigned short ops_type)
{
	const char *clk_name = NULL;
	int ret = 0;

	if (IS_ERR_OR_NULL(info)) {
		pr_err("Error struct clk_hook_info\n");
		return -EINVAL;
	}

	if (ops_type >= TRACK_TYPE_MAX) {
		pr_err("trace type [%d] is invalid\n", ops_type);
		return -EINVAL;
	}

	info->ops_type = ops_type;
	info->cpu_id = smp_processor_id();
	info->local_time = xr_timestamp_gettime();

	/* copy clk name to recording buffer */
	clk_name = __clk_get_name(clk);
	if (!clk_name) {
		pr_err("clk get name failed!\n");
		return -EINVAL;
	}
	ret = memset_s(info->clk_name, CLK_NAME_LEN_MAX, 0, sizeof(info->clk_name));
	if (ret != 0) {
		pr_err("memset_s clk_name failed %d!\n", ret);
		return ret;
	}
	ret = strncpy_s(info->clk_name, CLK_NAME_LEN_MAX, clk_name, strlen(clk_name));
	if (ret != 0) {
		pr_err("strncpy_s clk_name %s failed %d!\n", clk_name, ret);
		return ret;
	}

	info->enable_state = __clk_is_enabled(clk);
	info->old_rate = old_rate;
	info->new_rate = new_rate;

	if (IS_ERR_OR_NULL(lpisactrl_base))
		lpisactrl_base = get_xr_clk_base(XR_CLK_LPISACTRLCRG);

	if (IS_ERR_OR_NULL(lpisactrl_base)) {
		info->peri_dvfs_vote = DVFS_VOTE_ERR_VALUE;
		info->media_dvfs_vote = DVFS_VOTE_ERR_VALUE;
	} else {
		info->peri_dvfs_vote = readl(lpisactrl_base + PERI_DVFS_ACTRL_VOTE_OFFSET);
		info->media_dvfs_vote = readl(lpisactrl_base + MEDIA_DVFS_ACTRL_VOTE_OFFSET);
	}

	return ret;
}

static int clk_en_dis_trace_record(struct clk_hw *hw, unsigned int ops_type)
{
	struct clk_hook_info info;
	struct trace_hook_root *hook_root = trace_hook_root_get();
	int ret = 0;
	unsigned long rate;

	rate = clk_hw_get_rate(hw);

	ret = clk_trace_record_info_get(&info, hw->clk,
				rate, rate, ops_type);
	if (ret) {
		pr_err("get clock trace record info failed!\n");
		return ret;
	}

	ringbuffer_write((struct hook_ringbuffer *)hook_root->hook_buffer_addr[HOOK_CLK],
				(u8 *)&info);
	return 0;
}

int clk_enable_trace_record(struct clk_hw *hw)
{
	return  clk_en_dis_trace_record(hw, TRACK_CLK_ENABLE);
}
EXPORT_SYMBOL_GPL(clk_enable_trace_record);

int clk_disable_trace_record(struct clk_hw *hw)
{
	return  clk_en_dis_trace_record(hw, TRACK_CLK_DISABLE);
}
EXPORT_SYMBOL_GPL(clk_disable_trace_record);

static int clk_rate_notifier_call(struct notifier_block *nb,
		unsigned long event, void *data)
{
	struct clk_notifier_data *cnd = data;
	int ret;
	struct clk_hook_info info;
	struct trace_hook_root *hook_root = trace_hook_root_get();

	if (IS_ERR_OR_NULL(hook_root)) {
		pr_err("get hook root failed!\n");
		goto out;
	}

	if (event != POST_RATE_CHANGE)
		goto out;

	ret = clk_trace_record_info_get(&info, cnd->clk,
				cnd->old_rate, cnd->new_rate, TRACK_CLK_SET_RATE);
	if (ret) {
		pr_err("get clock trace record info failed!\n");
		goto out;
	}

	ringbuffer_write((struct hook_ringbuffer *)hook_root->hook_buffer_addr[HOOK_CLK],
				(u8 *)&info);

out:
	return NOTIFY_DONE;
}

int clk_rate_trace_register(struct clk *clk, struct notifier_block *cnb)
{
	int ret;

	cnb = kzalloc(sizeof(*cnb), GFP_KERNEL);
	if (!cnb)
		return -ENOMEM;

	cnb->notifier_call = clk_rate_notifier_call;
	ret = clk_notifier_register(clk, cnb);

	return ret;
}
EXPORT_SYMBOL_GPL(clk_rate_trace_register);

void clk_rate_trace_unregister(struct clk *clk, struct notifier_block *cnb)
{
	clk_notifier_unregister(clk, cnb);
	kfree(cnb);
}
EXPORT_SYMBOL_GPL(clk_rate_trace_unregister);

void clk_trace_init(void)
{
	lpisactrl_base = get_xr_clk_base(XR_CLK_LPISACTRLCRG);
}
EXPORT_SYMBOL_GPL(clk_trace_init);
