// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023 XiaoMi, Inc.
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

#include <linux/slab.h>
#include <linux/types.h>
#include <linux/of.h>
#include <linux/debugfs.h>
#include <linux/string.h>
#include <linux/seq_file.h>
#include <linux/kstrtox.h>
#include <linux/version.h>
#include <drm/drm_crtc.h>
#include <drm/drm_mode.h>
#include <drm/drm_connector.h>

#include <soc/xring/flowctrl.h>
#include <soc/xring/ddr_devfreq.h>
#include <soc/xring/ddr_vote_dev.h>
#include <soc/xring/doze.h>
#include <soc/xring/xr-clk-provider.h>
#include <soc/xring/xr_tsens.h>
#include <ddr_dvfs_vote.h>
#include <dt-bindings/xring/platform-specific/pm/include/sys_doze_plat.h>
#include <dt-bindings/xring/common/pm/include/sys_doze.h>
#include <dt-bindings/xring/platform-specific/tsens/tsens_id.h>

#include "dpu_hw_common.h"
#include "dpu_core_perf.h"
#include "dpu_intr_core.h"
#include "dpu_res_mgr.h"
#include "dpu_power_mgr.h"
#include "dpu_crtc.h"
#include "dsi_power.h"
#include "dpu_trace.h"
#include "dpu_idle_helper.h"

static struct dpu_core_perf *g_core_perf;

static u32 g_veu_last_ddr_bandwidth;

#define CORE_PERF_EXCEPTION_RECOVERY_FRAME_NO 3

static int _do_dpu_core_perf_base_profile_update(struct dpu_core_perf *core_perf, u32 profile_id);

void dpu_debugfs_lp_ctrl_set(struct dpu_kms *kms, u64 value)
{
	struct dpu_core_perf *core_perf = kms->core_perf;

	DPU_INFO("set lp_ctrl: 0x%llx\n", value);
	dpu_core_perf_update_lp_ctrl(core_perf, value);
	dpu_idle_set_enable(value & DPU_LP_IDLE_CTRL_ENABLE);
}

void dpu_debugfs_lp_ctrl_get(struct dpu_kms *kms, u64 value)
{
	struct dpu_core_perf_ctrl *perf_ctrl;
	struct dpu_top_cg_mgr *top_cg_mgr;
	int ret;

	perf_ctrl = &kms->core_perf->perf_ctrl;

	if (!perf_ctrl->lp_ctrl) {
		DPU_INFO("all lowpower features are disabled\n");
		return;
	}

	DPU_INFO("current lp ctrl is: 0x%x\n", perf_ctrl->lp_ctrl);

	ret = copy_to_user(u64_to_user_ptr(value), &perf_ctrl->lp_ctrl, sizeof(perf_ctrl->lp_ctrl));
	if (ret)
		DPU_ERROR("fail to copy lp_ctrl value to user\n");

	top_cg_mgr = &kms->core_perf->top_cg_mgr;
	DPU_INFO("dpu_top_auto_cg status: %s\n",
			top_cg_mgr->status == DPU_AUTO_CG_ENABLED ?
			"enabled" : "disabled");
	DPU_INFO("vote_counter %d\n", top_cg_mgr->vote_counter);
}

#if defined(CONFIG_DEBUG_FS)
static ssize_t dpu_debugfs_power_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	u32 enable;
	u32 part_mask;
	u8 *buf;
	int ret;

	buf = memdup_user(ubuf, count);
	if (IS_ERR(buf))
		return -PTR_ERR(buf);

	ret = sscanf(buf, "%u %x", &enable, &part_mask);
	if (ret != 2) {
		CLK_ERROR("failed to parse params %d\n", ret);
		CLK_INFO("echo [enable] [part_mask] > power\n");
		ret = -EINVAL;
		goto error;
	}

	if (enable)
		dpu_power_get_helper(part_mask);
	else
		dpu_power_put_helper(part_mask);

	ret = count;
error:
	kfree(buf);
	return ret;
}

static int dpu_debugfs_power_show(struct seq_file *s, void *unused)
{
	struct dpu_kms *dpu_kms = s->private;
	struct dpu_power_ctrl *power_ctrl;
	struct dpu_power_mgr *power_mgr;
	int pipe;
	int i;

	power_mgr = dpu_kms->power_mgr;

	seq_puts(s, "power mgr status:\n");
	mutex_lock(&power_mgr->lock);
	for (i = 0; i < DPU_PARTITION_MAX_NUM; i++)
		seq_printf(s, "     part %d : power_count %d\n", i,
				power_mgr->power_count[i]);
	seq_printf(s, "suspend_block is %u\n", power_mgr->suspend_block);
	mutex_unlock(&power_mgr->lock);

	for (i = 0; i < MAX_PIPELINE_COUNT; i++) {
		power_ctrl = &dpu_kms->virt_pipeline[i].power_ctrl;
		mutex_lock(&power_ctrl->lock);
		pipe = drm_crtc_index(power_ctrl->crtc);
		if (power_ctrl->desired_power_mask) {
			seq_printf(s, "pipe %d:\n", pipe);
			seq_printf(s, "    lowpower_ctrl is 0x%x\n", power_ctrl->lowpower_ctrl);
			seq_printf(s, "    desired power mask 0x%x\n", power_ctrl->desired_power_mask);
			seq_printf(s, "    actual power mask 0x%x\n", power_ctrl->actual_power_mask);
			seq_printf(s, "    frame_ctrl_enabled %d\n", power_ctrl->frame_ctrl_enabled);
			seq_printf(s, "    frame power mask 0x%x\n", power_ctrl->frame_power_mask);
			seq_printf(s, "    current_refresh_rate %d\n", power_ctrl->current_refresh_rate);
			seq_printf(s, "    frame_ctrl_max_refresh_rate %d\n",
					power_ctrl->frame_power_max_refresh_rate);
		}
		mutex_unlock(&power_ctrl->lock);
	}

	return 0;
}

static int dpu_debugfs_power_open(struct inode *inode, struct file *file)
{
	return single_open(file, dpu_debugfs_power_show, inode->i_private);
}

const struct file_operations power_fops = {
	.open       = dpu_debugfs_power_open,
	.read       = seq_read,
	.write      = dpu_debugfs_power_write,
	.release    = single_release,
};

static void dpu_debugfs_core_perf_help(void)
{
	PERF_INFO("core_perf write guide:\n");
	PERF_INFO("echo [channel] [vote_on] [profile_id] > core_perf\n");
	PERF_INFO("@channel: 0-2 map to display[0-2], 3 default channel\n");
	PERF_INFO("@vote_on: 1 means vote on, 0 means vote off\n");
	PERF_INFO("@profile_id: 0 - 2 maps to 060 to 075\n");
}

static ssize_t dpu_debugfs_core_perf_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct seq_file *s = file->private_data;
	struct dpu_kms *dpu_kms = s->private;
	struct dpu_core_perf *core_perf;
	u32 profile_id;
	u32 channel;
	u32 vote_on;
	u8 *buf;
	int ret;

	core_perf = dpu_kms->core_perf;
	if (!core_perf) {
		PERF_ERROR("invalid parameters\n");
		return -1;
	}

	buf = memdup_user(ubuf, count);
	if (IS_ERR(buf))
		return -PTR_ERR(buf);

	ret = sscanf(buf, "%u %u %u", &channel, &vote_on, &profile_id);
	if (ret != 3) {
		PERF_ERROR("failed to parse core_perf params %d\n", ret);
		dpu_debugfs_core_perf_help();
		ret = -EINVAL;
		goto error;
	}

	if (profile_id >= core_perf->profile_num) {
		PERF_ERROR("invalid profile_id %u\n", profile_id);
		ret = -EINVAL;
		goto error;
	}

	if (channel >= DPU_CORE_PERF_CHANNEL_MAX_NUM) {
		PERF_ERROR("invalid channel %u\n", channel);
		ret = -EINVAL;
		goto error;
	}
	PERF_INFO("channel %u vote_on %u profile id %u\n", channel, vote_on, profile_id);

	dpu_power_get_helper(DPU_ALL_PARTITIONS);
	dpu_core_perf_update(dpu_kms->core_perf, channel, profile_id, !!vote_on, true);
	dpu_power_put_helper(DPU_ALL_PARTITIONS);

	ret = count;
error:
	kfree(buf);
	return ret;
}

static int dpu_debugfs_core_perf_show(struct seq_file *seq, void *unused)
{
	struct dpu_kms *dpu_kms = seq->private;
	struct dpu_core_perf *core_perf;

	core_perf = dpu_kms->core_perf;

	if (!core_perf) {
		PERF_ERROR("invalid parameters\n");
		return -1;
	}

	dpu_core_perf_show(seq, core_perf);

	return 0;
}

static int dpu_debugfs_core_perf_open(struct inode *inode, struct file *file)
{
	return single_open(file, dpu_debugfs_core_perf_show, inode->i_private);
}

static const struct file_operations dpu_core_perf_fops = {
	.owner = THIS_MODULE,
	.open = dpu_debugfs_core_perf_open,
	.read = seq_read,
	.write = dpu_debugfs_core_perf_write,
};

static ssize_t dpu_debugfs_volt_reg_val_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct seq_file *s = file->private_data;
	struct dpu_kms *dpu_kms = s->private;
	struct dpu_core_perf *core_perf;
	struct dpu_hw_dvfs_mgr *dvfs_mgr;
	struct dpu_update_profile_table_info info = {0};
	u32 profile_id;
	u32 volt_reg_val;
	u32 lock;
	u8 *buf;
	int ret;

	core_perf = dpu_kms->core_perf;
	dvfs_mgr = &core_perf->hw_dvfs_mgr;

	buf = memdup_user(ubuf, count);
	if (IS_ERR(buf))
		return -PTR_ERR(buf);

	ret = sscanf(buf, "%u %u %u", &profile_id, &volt_reg_val, &lock);
	if (ret != 3) {
		PERF_ERROR("failed to parse volt_reg_val params %d\n", ret);
		ret = -EINVAL;
		goto error;
	}

	if (profile_id >= core_perf->profile_num) {
		PERF_ERROR("invalid profile_id %u\n", profile_id);
		ret = -EINVAL;
		goto error;
	}

	if (!lock) {
		if (dvfs_mgr->platform_ops && dvfs_mgr->platform_ops->set_lock_volt)
			dvfs_mgr->platform_ops->set_lock_volt(false);
		PERF_INFO("lock_volt cleared\n");
		kfree(buf);
		return count;
	}

	PERF_INFO("profile id: %d, voltage reg val: %d, lock: %d\n",
		  profile_id, volt_reg_val, lock);

	dpu_power_get_helper(DPU_ALL_PARTITIONS);
	mutex_lock(&core_perf->perf_mutex);
	dpu_hw_dvfs_disable(dvfs_mgr);
	if (dvfs_mgr->platform_ops && dvfs_mgr->platform_ops->profile_table_update) {
		info.update_mode_sel = DPU_PROFILE_TABLE_UPDATE_BY_VOLT_REG_VAL;
		info.profile_id = profile_id;
		info.volt_reg_val = volt_reg_val;
		if (dvfs_mgr->platform_ops->set_lock_volt)
			dvfs_mgr->platform_ops->set_lock_volt(true);
		dvfs_mgr->platform_ops->profile_table_update(&info);

		ret = _do_dpu_core_perf_base_profile_update(core_perf, core_perf->curr_profile);
		if (ret == 0)
			PERF_INFO("vote profile[%d] success\n", core_perf->curr_profile);
		else
			PERF_ERROR("vote profile[%d] fail\n", core_perf->curr_profile);
	}
	dpu_hw_dvfs_enable(dvfs_mgr);
	mutex_unlock(&core_perf->perf_mutex);
	dpu_power_put_helper(DPU_ALL_PARTITIONS);

	ret = count;
error:
	kfree(buf);
	return ret;
}

static int dpu_debugfs_volt_reg_val_show(struct seq_file *seq, void *unused)
{
	struct dpu_kms *dpu_kms = seq->private;
	struct dpu_core_perf *core_perf;
	struct dpu_hw_dvfs_mgr *dvfs_mgr;

	core_perf = dpu_kms->core_perf;
	dvfs_mgr = &core_perf->hw_dvfs_mgr;

	dvfs_mgr->platform_ops->show_profile_table();

	return 0;
}

static int dpu_debugfs_volt_reg_val_open(struct inode *inode, struct file *file)
{
	return single_open(file, dpu_debugfs_volt_reg_val_show, inode->i_private);
}

static const struct file_operations dpu_volt_reg_val_fops = {
	.owner = THIS_MODULE,
	.open = dpu_debugfs_volt_reg_val_open,
	.read = seq_read,
	.write = dpu_debugfs_volt_reg_val_write,
};

static ssize_t dpu_debugfs_ddr_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct seq_file *s = file->private_data;
	struct dpu_kms *dpu_kms = s->private;
	struct dpu_core_perf *core_perf;
	u32 ddr_bandwidth;
	u8 *buf;
	int ret;

	core_perf = dpu_kms->core_perf;

	buf = memdup_user(ubuf, count);
	if (IS_ERR(buf))
		return -PTR_ERR(buf);

	ret = kstrtouint(buf, 0, &ddr_bandwidth);
	if (ret != 0) {
		PERF_ERROR("failed to parse core_perf params %d\n", ret);
		ret = -EINVAL;
		goto error;
	}

	dpu_ddr_bandwidth_update(dpu_kms->core_perf, ddr_bandwidth, DPU_DDR_CHANNEL_DEBUG);
	ret = count;
error:
	kfree(buf);
	return ret;
}

static int dpu_debugfs_ddr_show(struct seq_file *s, void *unused)
{
	struct dpu_kms *dpu_kms = s->private;
	struct dpu_core_perf *core_perf;
	int i;

	core_perf = dpu_kms->core_perf;

	seq_printf(s, "curr_ddr: %d\n", core_perf->curr_bandwidth);

	seq_puts(s, "ddr vote status:\n");
	for (i = 0; i < DPU_CORE_PERF_CHANNEL_MAX_NUM; i++)
		seq_printf(s, "channel %d: ddr: %u\n",
				i, core_perf->ddr_bandwidth[i]);

	return 0;
}

static int dpu_debugfs_ddr_open(struct inode *inode, struct file *file)
{
	return single_open(file, dpu_debugfs_ddr_show, inode->i_private);
}

static const struct file_operations dpu_ddr_fops = {
	.owner = THIS_MODULE,
	.open = dpu_debugfs_ddr_open,
	.read = seq_read,
	.write = dpu_debugfs_ddr_write,
};

static ssize_t dpu_debugfs_lp_ctrl_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct seq_file *s = file->private_data;
	struct dpu_kms *dpu_kms = s->private;
	struct dpu_core_perf *core_perf;
	u32 lp_ctrl;
	u8 *buf;
	int ret;

	core_perf = dpu_kms->core_perf;

	buf = memdup_user(ubuf, count);
	if (IS_ERR(buf))
		return -PTR_ERR(buf);

	ret = kstrtou32(buf, 16, &lp_ctrl);
	if (ret) {
		PERF_ERROR("failed to get input params\n");
		PERF_INFO("please input: echo 0x1fff > lp_ctrl\n");
		goto error;
	}

	PERF_INFO("set lp_ctrl: 0x%x\n", lp_ctrl);

	dpu_core_perf_update_lp_ctrl(core_perf, lp_ctrl);
	dpu_idle_set_enable(lp_ctrl & DPU_LP_IDLE_CTRL_ENABLE);

	ret = count;
error:
	kfree(buf);
	return ret;
}

static int dpu_debugfs_lp_ctrl_show(struct seq_file *s, void *unused)
{
	struct dpu_kms *dpu_kms = s->private;
	struct dpu_core_perf_ctrl *perf_ctrl;
	struct dpu_top_cg_mgr *top_cg_mgr;
	struct dpu_sram_lp_mgr *sram_lp_mgr;

	perf_ctrl = &dpu_kms->core_perf->perf_ctrl;

	if (!perf_ctrl->lp_ctrl)
		seq_puts(s, "all lowpower features are disabled\n");
	else
		seq_printf(s, "current lp ctrl is: 0x%x\n", perf_ctrl->lp_ctrl);

	top_cg_mgr = &dpu_kms->core_perf->top_cg_mgr;
	seq_printf(s, "\ndpu_top_auto_cg status: %s\n",
			top_cg_mgr->status == DPU_AUTO_CG_ENABLED ?
			"enabled" : "disabled");
	seq_printf(s, "vote_counter %d\n", top_cg_mgr->vote_counter);

	seq_printf(s, "auto_cg_status: 0x%x\n", dpu_kms->core_perf->auto_cg_status);

	sram_lp_mgr = &dpu_kms->core_perf->sram_lp_mgr;
	seq_printf(s, "\nsram_lp status: %s\n",
			sram_lp_mgr->status == DPU_SRAM_LP_ENABLED ?
			"enabled" : "disabled");
	seq_printf(s, "vote_counter %d\n", sram_lp_mgr->vote_counter);
	seq_printf(s, "supporter_cnt: %d\n", sram_lp_mgr->supporter_cnt);

	seq_puts(s, "\nlp_ctrl write guide:\n");
	seq_puts(s, "echo [value] > lp_ctrl to ctrl lp features, bits info:\n");
	seq_puts(s, "     bit[0]  ctrl dpu_lp_top_auto_cg\n");
	seq_puts(s, "     bit[1]  ctrl dpu_lp_pclk_auto_cg\n");
	seq_puts(s, "     bit[2]  ctrl dpu_lp_auto_cg\n");
	seq_puts(s, "     bit[3]  ctrl dpu_lp_sram_lp\n");
	seq_puts(s, "     bit[4]  ctrl dpu_lp_hw_dvfs\n");
	seq_puts(s, "     bit[5]  ctrl dpu_lp_doze\n");
	seq_puts(s, "     bit[6]  ctrl dpu_lp_hw_ppll2\n");
	seq_puts(s, "     bit[7]  ctrl dpu_idle\n");
	seq_puts(s, "     bit[8]  ctrl dpu_lp_frame_power_ctrl\n");
	seq_puts(s, "     bit[9]  ctrl dpu_hw_ulps\n");
	seq_puts(s, "     bit[10] ctrl dsi_deeplp11\n");
	seq_puts(s, "           1: feature enable, 0: feature disable\n");
	seq_puts(s, "\n");
	seq_puts(s, "eg: echo 0x1ff > lp_ctrl , hex number\n");
	seq_puts(s, "Note: need do dpu power off -> on to make them works\n");

	return 0;
}

static int dpu_debugfs_lp_ctrl_open(struct inode *inode, struct file *file)
{
	return single_open(file, dpu_debugfs_lp_ctrl_show, inode->i_private);
}

static const struct file_operations dpu_lp_ctrl_fops = {
	.owner = THIS_MODULE,
	.open = dpu_debugfs_lp_ctrl_open,
	.read = seq_read,
	.write = dpu_debugfs_lp_ctrl_write,
};

void dpu_core_perf_debugfs_register(struct dpu_kms *kms,
		struct dentry *debug_root)
{
	debugfs_create_file("power", 0600, debug_root,
			kms, &power_fops);

	dpu_clk_debugfs_register(kms, debug_root);

	debugfs_create_file("core_perf", 0644, debug_root,
			kms, &dpu_core_perf_fops);

	debugfs_create_file("ddr", 0644, debug_root,
			kms, &dpu_ddr_fops);

	dpu_hw_dvfs_debugfs_register(kms, debug_root);

	debugfs_create_file("lp_ctrl", 0644, debug_root,
			kms, &dpu_lp_ctrl_fops);

	debugfs_create_file("volt_reg_val", 0644, debug_root,
			kms, &dpu_volt_reg_val_fops);
}
#endif

static int _do_dpu_core_perf_base_profile_update(struct dpu_core_perf *core_perf,
		u32 profile_id)
{
	int ret = 0;
#ifdef PERF_VOTE_PROFILE_EN
	if (core_perf->platform_ops && core_perf->platform_ops->base_profile_update)
		ret = core_perf->platform_ops->base_profile_update(core_perf, profile_id);
#endif
	return ret;
}

static void _do_dpu_core_perf_idle_profile_update(struct dpu_core_perf *core_perf,
		u32 frame_rate)
{
	if (core_perf->platform_ops && core_perf->platform_ops->idle_profile_update)
		core_perf->platform_ops->idle_profile_update(core_perf, frame_rate);
}

static void _do_dpu_core_perf_low_temp_profile_get(u32 *profile_id)
{
	if (g_core_perf->platform_ops && g_core_perf->platform_ops->low_temp_profile_get)
		g_core_perf->platform_ops->low_temp_profile_get(profile_id);
}

int dpu_core_perf_update(struct dpu_core_perf *core_perf, u32 channel_id,
		u32 profile_vote, bool vote_on, bool force)
{
	struct dpu_hw_dvfs_mgr *hw_dvfs_mgr;
	u32 profile = 0;
	int ret_lowtemp_fail = 0;
	int ret = 0;
	int i;

	if (!core_perf) {
		DPU_ERROR("invalid parameters\n");
		return -EINVAL;
	}

	if (channel_id >= DPU_CORE_PERF_CHANNEL_MAX_NUM) {
		DPU_ERROR("invalid channel id %d\n", channel_id);
		return -EINVAL;
	}

	if (profile_vote >= DPU_PROFILE_MAX_NUM) {
		DPU_WARN("invalid profile %u\n", profile_vote);
		return -EINVAL;
	}

	hw_dvfs_mgr = &core_perf->hw_dvfs_mgr;

	mutex_lock(&core_perf->perf_mutex);

	if (media_dvs_is_low_temperature()) {
		if (profile_vote == DPU_PROFILE_MAX_NUM - 1)
			ret_lowtemp_fail = 1;
		PERF_DEBUG("media_dvs_is_low_temperature\n");
		_do_dpu_core_perf_low_temp_profile_get(&profile_vote);
	}

	if (vote_on) {
		if (profile_vote != core_perf->vote_level[channel_id]) {
			core_perf->vote_level[channel_id] = profile_vote;

			PERF_DEBUG("update channel %d profile %u\n",
					channel_id, profile_vote);
		}
	} else {
		core_perf->vote_level[channel_id] = 0;
		PERF_DEBUG("channel %d vote_off\n", channel_id);
	}

	core_perf->vote_status[channel_id] = vote_on;

	for (i = DPU_CORE_PERF_CHANNEL_DEBUG + 1; i < DPU_CORE_PERF_CHANNEL_MAX_NUM; i++)
		if (core_perf->vote_status[i])
			profile = max(profile, core_perf->vote_level[i]);

	// always set channel default when enable
	if (core_perf->vote_status[DPU_CORE_PERF_CHANNEL_DEBUG])
		profile = core_perf->vote_level[DPU_CORE_PERF_CHANNEL_DEBUG];

	if ((core_perf->curr_profile != profile) || force) {
		PERF_DEBUG("%s switch profile [%d] -> [%d]\n", force ? "force" : "",
				core_perf->curr_profile, profile);

		dpu_hw_dvfs_disable(hw_dvfs_mgr);
		ret = _do_dpu_core_perf_base_profile_update(core_perf, profile);
		if (ret == 0) {
			core_perf->curr_profile = profile;
			PERF_DEBUG("vote profile[%d] success\n", profile);
		} else {
			PERF_ERROR("vote profile[%d] fail\n", profile);
		}
		dpu_hw_dvfs_enable(hw_dvfs_mgr);
	} else {
		PERF_DEBUG("vote same profile[%d]\n", profile);
	}
	mutex_unlock(&core_perf->perf_mutex);

	return ret_lowtemp_fail == 0 ? ret : -EFAULT;
}

#ifdef PERF_VOTE_DDR_EN
static int dpu_common_ddr_bandwidth_update(u32 chn_id, u32 expect_ddr_bandwidth, bool block)
{
	static u32 g_dpu_last_ddr_bandwidth;
	unsigned long total_bandwidth = 0;
	unsigned long cur_bandwidth = 0;
	int ret_val = 0;
	int ret;

	if (chn_id == DPU_CH)
		total_bandwidth = expect_ddr_bandwidth + g_veu_last_ddr_bandwidth;
	else
		total_bandwidth = expect_ddr_bandwidth + g_dpu_last_ddr_bandwidth;
	ret = ddr_vote_dev_request(DDR_DVFS_HW_VOTE_DPU, VOTE_DMD_BANDWIDTH_MB_S,
			total_bandwidth);
	if (ret != 0) {
		DPU_DEBUG("ddr(MB/s) vote fail, total %lu, chn %u, last dpu %u, last veu %u\n",
			total_bandwidth, chn_id, g_dpu_last_ddr_bandwidth, g_veu_last_ddr_bandwidth);
		return -EINVAL;
	}

	if (block) {
		/* wait for 1000us timeout, poll current bandwidth per 100us */
		ret = read_poll_timeout(ddr_get_cur_bandwidth, ret_val,
			(ret_val == 0 && cur_bandwidth >= total_bandwidth),
			100, 1000, false, &cur_bandwidth);

		PERF_DEBUG("current ddr %lu MB/s\n", cur_bandwidth);

		if (ret != 0) {
			DPU_DEBUG("cur ddr(MB/s) %lu is lower than request %lu, chn %u, last dpu %u, last veu %u\n",
				cur_bandwidth, total_bandwidth, chn_id, g_dpu_last_ddr_bandwidth, g_veu_last_ddr_bandwidth);
			return -EINVAL;
		}
	}

	if (chn_id == DPU_CH)
		g_dpu_last_ddr_bandwidth = expect_ddr_bandwidth;
	else
		g_veu_last_ddr_bandwidth = expect_ddr_bandwidth;

	return 0;
}
#else
static int dpu_common_ddr_bandwidth_update(u32 chn_id, u32 expect_ddr_bandwidth, bool block)
{
	return 0;
}
#endif

int veu_ddr_bandwidth_update(u32 veu_expect_bandwidth)
{
	int ret = 0;

	PERF_DEBUG("vote ddr %u MB/s\n", veu_expect_bandwidth);

	if (g_veu_last_ddr_bandwidth == veu_expect_bandwidth) {
		PERF_DEBUG("same bandwidth\n");
		return 0;
	}

	ret = dpu_common_ddr_bandwidth_update(VEU_CH, veu_expect_bandwidth, true);
	if (ret != 0)
		return ret;

	return 0;
}
EXPORT_SYMBOL_GPL(veu_ddr_bandwidth_update);

int dpu_ddr_bandwidth_update(struct dpu_core_perf *core_perf, u32 bandwidth_cmd, u32 channel)
{
	u32 expect_bandwidth = 0;
	bool is_block = true;
	static bool force_vote;
	int ret = 0;

	if (!core_perf) {
		DPU_ERROR("invalid parameters\n");
		return -EINVAL;
	}

	if (channel >= DPU_DDR_CHANNEL_MAX_NUM) {
		PERF_ERROR("invalid channel id %d\n", channel);
		return -EINVAL;
	}

	expect_bandwidth = bandwidth_cmd & ~BIT(31);
	is_block = ((bandwidth_cmd >> 31) == 0);

	PERF_DEBUG("vote ddr %u MB/s, isblock %d\n", expect_bandwidth, is_block);

	mutex_lock(&core_perf->ddr_mutex);
	core_perf->ddr_bandwidth[channel] = expect_bandwidth;

	// always set channel debug when enable
	if (channel != DPU_DDR_CHANNEL_DEBUG &&
		core_perf->ddr_bandwidth[DPU_DDR_CHANNEL_DEBUG] > 0) {
		expect_bandwidth = core_perf->ddr_bandwidth[DPU_DDR_CHANNEL_DEBUG];
		is_block = true;
		PERF_DEBUG("vote ddr debug %u MB/s\n", expect_bandwidth);
	}

	if (core_perf->curr_bandwidth == expect_bandwidth && !force_vote) {
		PERF_DEBUG("same bandwidth\n");
		mutex_unlock(&core_perf->ddr_mutex);
		return 0;
	}

	ret = dpu_common_ddr_bandwidth_update(DPU_CH, expect_bandwidth, is_block);
	if (ret != 0) {
		force_vote = true;
		mutex_unlock(&core_perf->ddr_mutex);
		return ret;
	}

	core_perf->curr_bandwidth = expect_bandwidth;
	force_vote = false;
	mutex_unlock(&core_perf->ddr_mutex);

	return 0;
}

static void _do_dpu_doze_ctrl_cfg(bool enable)
{
	if (!g_core_perf) {
		PERF_ERROR("invalid parameter\n");
		return;
	}

	if (g_core_perf->platform_ops && g_core_perf->platform_ops->doze_ctrl_cfg)
		g_core_perf->platform_ops->doze_ctrl_cfg(g_core_perf, enable);
}

/*
 * Evaluate and drive doze hardware.
 * doze uses the veto-vote model (counter 0 -> -1 -> 0). Hardware is allowed to
 * run only when:
 *   1) doze_counter == 0          (no external veto in place)
 *   2) doze_supporter_cnt <= 1    (at most one supporter crtc active)
 * Caller must hold doze_lock.
 */
static void _recompute_doze_state(struct dpu_doze_ctrl *doze_ctrl)
{
	bool should_open = (doze_ctrl->doze_counter == 0) &&
			(doze_ctrl->doze_supporter_cnt <= 1);

	if (should_open && doze_ctrl->doze_status != DPU_DOZE_ENABLED) {
		_do_dpu_doze_ctrl_cfg(true);
		doze_ctrl->doze_status = DPU_DOZE_ENABLED;
	} else if (!should_open && doze_ctrl->doze_status == DPU_DOZE_ENABLED) {
		_do_dpu_doze_ctrl_cfg(false);
		doze_ctrl->doze_status = DPU_DOZE_DISABLED;
	}
}

static void dpu_core_perf_doze_disable(void)
{
	struct dpu_doze_ctrl *doze_ctrl;

	if (!g_core_perf)
		return;

	if (!is_dpu_lp_enabled(DPU_LP_DOZE_ENABLE))
		return;

	doze_ctrl = &g_core_perf->doze_ctrl;

	spin_lock(&doze_ctrl->doze_lock);
	doze_ctrl->doze_counter--;
	_recompute_doze_state(doze_ctrl);
	spin_unlock(&doze_ctrl->doze_lock);
}

static void dpu_core_perf_doze_enable(void)
{
	struct dpu_doze_ctrl *doze_ctrl;

	if (!g_core_perf)
		return;

	if (!is_dpu_lp_enabled(DPU_LP_DOZE_ENABLE))
		return;

	doze_ctrl = &g_core_perf->doze_ctrl;

	spin_lock(&doze_ctrl->doze_lock);
	doze_ctrl->doze_counter++;
	_recompute_doze_state(doze_ctrl);
	spin_unlock(&doze_ctrl->doze_lock);
}

void dpu_core_perf_doze_supporter_enter(void)
{
	struct dpu_doze_ctrl *doze_ctrl;

	if (!g_core_perf)
		return;

	if (!is_dpu_lp_enabled(DPU_LP_DOZE_ENABLE))
		return;

	doze_ctrl = &g_core_perf->doze_ctrl;

	spin_lock(&doze_ctrl->doze_lock);
	doze_ctrl->doze_supporter_cnt++;
	_recompute_doze_state(doze_ctrl);
	spin_unlock(&doze_ctrl->doze_lock);
}

void dpu_core_perf_doze_supporter_exit(void)
{
	struct dpu_doze_ctrl *doze_ctrl;

	if (!g_core_perf)
		return;

	if (!is_dpu_lp_enabled(DPU_LP_DOZE_ENABLE))
		return;

	doze_ctrl = &g_core_perf->doze_ctrl;

	spin_lock(&doze_ctrl->doze_lock);
	doze_ctrl->doze_supporter_cnt--;
	_recompute_doze_state(doze_ctrl);
	spin_unlock(&doze_ctrl->doze_lock);
}

void dpu_core_perf_sram_lp_cfg(struct dpu_kms_module_param *param)
{
	struct dpu_core_perf *core_perf = param->virt_pipe->dpu_kms->core_perf;

	if (!core_perf) {
		PERF_ERROR("invalid parameter\n");
		return;
	}

	if (!is_dpu_lp_enabled(DPU_LP_SRAM_LP_ENABLE))
		return;

	if (core_perf->platform_ops && core_perf->platform_ops->sram_lp_cfg)
		core_perf->platform_ops->sram_lp_cfg(param);
}

void dpu_core_perf_sram_lp_enable(struct dpu_core_perf *core_perf)
{
	if (!core_perf) {
		PERF_ERROR("invalid parameter\n");
		return;
	}

	if (!is_dpu_lp_enabled(DPU_LP_SRAM_LP_ENABLE))
		return;

	if (core_perf->platform_ops && core_perf->platform_ops->sram_lp_enable)
		core_perf->platform_ops->sram_lp_enable(core_perf);
}

void dpu_core_perf_sram_lp_disable(struct dpu_core_perf *core_perf)
{
	if (!core_perf) {
		PERF_ERROR("invalid parameter\n");
		return;
	}

	if (!is_dpu_lp_enabled(DPU_LP_SRAM_LP_ENABLE))
		return;

	if (core_perf->platform_ops && core_perf->platform_ops->sram_lp_disable)
		core_perf->platform_ops->sram_lp_disable(core_perf);
}

void dpu_core_perf_sram_lp_supporter_enter(struct dpu_core_perf *core_perf)
{
	if (!core_perf)
		return;

	if (!is_dpu_lp_enabled(DPU_LP_SRAM_LP_ENABLE))
		return;

	if (core_perf->platform_ops && core_perf->platform_ops->sram_lp_supporter_enter)
		core_perf->platform_ops->sram_lp_supporter_enter(core_perf);
}

void dpu_core_perf_sram_lp_supporter_exit(struct dpu_core_perf *core_perf)
{
	if (!core_perf)
		return;

	if (!is_dpu_lp_enabled(DPU_LP_SRAM_LP_ENABLE))
		return;

	if (core_perf->platform_ops && core_perf->platform_ops->sram_lp_supporter_exit)
		core_perf->platform_ops->sram_lp_supporter_exit(core_perf);
}

static void dpu_core_perf_low_temp_prepare(struct dpu_core_perf *core_perf)
{
	if (!core_perf) {
		PERF_ERROR("invalid parameter\n");
		return;
	}

	mutex_lock(&core_perf->perf_mutex);

	if ((core_perf->is_low_temp == false) && media_dvs_is_low_temperature()) {
		core_perf->is_low_temp = true;
		dpu_hw_dvfs_disable(&core_perf->hw_dvfs_mgr);
		PERF_INFO("enter low temperature status\n");
	}

	mutex_unlock(&core_perf->perf_mutex);
}

static void dpu_core_perf_low_temp_finish(struct dpu_core_perf *core_perf)
{
	if (!core_perf) {
		PERF_ERROR("invalid parameter\n");
		return;
	}

	mutex_lock(&core_perf->perf_mutex);

	if ((core_perf->is_low_temp == true) && !media_dvs_is_low_temperature()) {
		core_perf->is_low_temp = false;
		dpu_hw_dvfs_enable(&core_perf->hw_dvfs_mgr);
		PERF_INFO("exit low temperature status\n");
	}

	mutex_unlock(&core_perf->perf_mutex);
}

static void dpu_low_temp_event(struct drm_crtc *crtc)
{
	struct dpu_drm_event_notify event;
	static int last_low_temp_status = LOW_TEMP_STATUS_NORMAL;
	int cur_low_temp_status;
	int temp;
	int ret;

	ret = xr_tsens_read_temp(TSENS_ID_MIN, &temp);
	if (ret != 0) {
		PERF_ERROR("get temperature fail, ret %d\n", ret);
		return;
	}
	PERF_DEBUG("last_low_temp_status %d, temp %d\n", last_low_temp_status, temp);

	cur_low_temp_status = (temp < 10 * 1000) ? LOW_TEMP_STATUS_LOW_TEMP : LOW_TEMP_STATUS_NORMAL;

	if (cur_low_temp_status != last_low_temp_status) {
		last_low_temp_status = cur_low_temp_status;

		event.type = DRM_PRIVATE_EVENT_LOW_TEMP;
		event.length = sizeof(cur_low_temp_status);
		event.object_id = crtc->base.id;
		event.object_type = DRM_MODE_OBJECT_CRTC;

		PERF_INFO("send low temp event, status %d\n", cur_low_temp_status);
		if (cur_low_temp_status == LOW_TEMP_STATUS_LOW_TEMP)
			dpu_drm_event_notify(crtc->dev, &event, (u8 *)(&cur_low_temp_status));
	}
}

void dpu_core_perf_exception_prepare(struct dpu_core_perf *core_perf,
		struct drm_crtc_state *crtc_state)
{
	struct dpu_crtc_state *dpu_state;
	u32 index;

	if (!core_perf || !crtc_state) {
		PERF_ERROR("invalid parameter %pK %pK\n", core_perf, crtc_state);
		return;
	}

	index = drm_crtc_index(crtc_state->crtc);
	dpu_state = to_dpu_crtc_state(crtc_state);

	PERF_INFO("frame no %lld\n", dpu_state->frame_no);

	/* already in exception state */
	if (core_perf->in_exception_state[index])
		return;

	PERF_INFO("disable low power features\n");
	core_perf->in_exception_state[index] = true;

	dpu_core_perf_sram_lp_disable(core_perf);
	dpu_hw_dvfs_disable(&core_perf->hw_dvfs_mgr);
	dpu_core_perf_top_cg_disable();
}

static void dpu_core_perf_exception_finish(struct dpu_kms_module_param *param)
{
	struct dpu_core_perf *core_perf = param->virt_pipe->dpu_kms->core_perf;
	struct drm_crtc *crtc = param->crtc;
	struct dpu_crtc_state *dpu_state;
	struct dpu_crtc *dpu_crtc;
	u32 index;

	index = drm_crtc_index(crtc);
	dpu_crtc = to_dpu_crtc(crtc);
	dpu_state = to_dpu_crtc_state(param->new_state);

	if (core_perf->in_exception_state[index] && ((dpu_crtc->underflow_frame_no > 0 &&
			dpu_state->frame_no - dpu_crtc->underflow_frame_no >=
			CORE_PERF_EXCEPTION_RECOVERY_FRAME_NO) ||
			need_disable_crtc(param->new_state))) {
		PERF_INFO("frame no %lld, enable low power features\n", dpu_state->frame_no);
		core_perf->in_exception_state[index] = false;
		dpu_core_perf_sram_lp_enable(core_perf);
		dpu_hw_dvfs_enable(&core_perf->hw_dvfs_mgr);
		dpu_core_perf_top_cg_enable();
	}
}

void dpu_core_perf_prepare(struct dpu_kms_module_param *param)
{
	struct dpu_core_perf *perf = param->virt_pipe->dpu_kms->core_perf;
	struct drm_crtc *crtc = param->crtc;
	struct drm_crtc_state *new_state = param->new_state;
	struct dpu_virt_pipeline *pipeline = param->virt_pipe;
	struct dpu_sram_lp_mgr *sram_lp_mgr;
	u32 new_frame_rate;
	u32 lowpower_ctrl;
	int index;

	if (!perf) {
		PERF_ERROR("invalid parameter\n");
		return;
	}

	if (!is_dpu_powered_on())
		return;

	index = drm_crtc_index(crtc);
	lowpower_ctrl = pipeline->power_ctrl.lowpower_ctrl;
	sram_lp_mgr = &perf->sram_lp_mgr;
	new_frame_rate = drm_mode_vrefresh(&new_state->mode);

	dpu_low_temp_event(crtc);

	dpu_core_perf_clk_active();

	dpu_core_perf_low_temp_prepare(perf);

	if (pipeline->is_dsi_display)
		_do_dpu_core_perf_idle_profile_update(perf, new_frame_rate);

	if (pipeline->is_offline) {
		PERF_DEBUG("is offline %d\n", pipeline->is_offline);
		dpu_hw_dvfs_disable(&perf->hw_dvfs_mgr);
		dpu_core_perf_doze_disable();
		dpu_core_perf_sram_lp_disable(perf);
		return;
	}

	if (need_enable_crtc(new_state)) {
		PERF_DEBUG("crtc %d on, lowpower_ctrl is 0x%x\n", index, lowpower_ctrl);
		/*
		 * HW DVFS / SRAM LP / DOZE adopt the dual-gate model:
		 *   - supporter crtc joins by bumping supporter_cnt here (PREPARE,
		 *     the crtc has not started working yet, so hardware can close
		 *     early if multi-screen emerges).
		 *   - non-supporter crtc casts a veto vote via *_disable(),
		 *     matched by *_enable() in FINISH/need_disable path.
		 */
		if (lowpower_ctrl & DPU_LP_HW_DVFS_ENABLE)
			dpu_hw_dvfs_supporter_register(&perf->hw_dvfs_mgr, crtc);
		else
			dpu_hw_dvfs_disable(&perf->hw_dvfs_mgr);

		if (lowpower_ctrl & DPU_LP_DOZE_ENABLE) {
			dpu_core_perf_doze_supporter_enter();
		} else {
			dpu_core_perf_doze_disable();
			PERF_DEBUG("disable doze\n");
		}

		if (lowpower_ctrl & DPU_LP_SRAM_LP_ENABLE) {
			dpu_core_perf_sram_lp_supporter_enter(perf);
		} else {
			dpu_core_perf_sram_lp_disable(perf);
			PERF_DEBUG("disable sram lp\n");
		}
	}

	if (need_disable_crtc(new_state)) {
		PERF_DEBUG("crtc %d off, lowpower_ctrl is 0x%x\n", index, lowpower_ctrl);
		/*
		 * Supporter crtc withdraws its enable vote early in PREPARE
		 * (still working, must not enable hw elsewhere), the supporter
		 * slot is released later in FINISH.
		 */
		if (lowpower_ctrl & DPU_LP_HW_DVFS_ENABLE)
			dpu_hw_dvfs_disable(&perf->hw_dvfs_mgr);

		if (lowpower_ctrl & DPU_LP_SRAM_LP_ENABLE)
			dpu_core_perf_sram_lp_disable(perf);
	}
}

static bool _need_enable_encoder_tmg_doze(struct dpu_virt_pipeline *virt_pipeline,
		struct drm_crtc_state *new_state)
{
	if (virt_pipeline->sw_start_flag && !virt_pipeline->delay_mount_connector)
		return true;

	if (is_cont_display_enabled() && need_enable_crtc(new_state))
		return true;

	return false;
}

static bool dpu_avs_need_update(struct avs_val_info *avs_info, struct dpu_core_perf *core_perf)
{
	struct avs_val_info *avs_info_tmp = &core_perf->update_profile_table_info.avs_val_info;

	if (avs_info->avs_actrl0_val != avs_info_tmp->avs_actrl0_val
		|| avs_info->avs_actrl1_val != avs_info_tmp->avs_actrl1_val)
		return true;

	return false;
}

void dpu_core_perf_commit(struct dpu_kms_module_param *param)
{
	struct dpu_hw_dvfs_mgr *dvfs_mgr;
	struct dpu_core_perf *core_perf;
	struct dpu_virt_pipeline *pipeline = param->virt_pipe;
	struct dpu_update_profile_table_info info = {0};
	bool avs_status = false;
	int ret;

	if (pipeline->is_dsi_display)
		dpu_core_perf_sram_lp_cfg(param);

	core_perf = pipeline->dpu_kms->core_perf;
	dvfs_mgr = &core_perf->hw_dvfs_mgr;

	mutex_lock(&core_perf->perf_mutex);
	if (dvfs_mgr->platform_ops && dvfs_mgr->platform_ops->get_avs_val)
		dvfs_mgr->platform_ops->get_avs_val(&info.avs_val_info);

	avs_status = dpu_avs_need_update(&info.avs_val_info, core_perf);
	if (avs_status) {
		dpu_hw_dvfs_disable(dvfs_mgr);
		if (dvfs_mgr->platform_ops && dvfs_mgr->platform_ops->profile_table_update) {
			info.update_mode_sel = DPU_PROFILE_TABLE_UPDATE_BY_AVS;
			dvfs_mgr->platform_ops->profile_table_update(&info);
			core_perf->update_profile_table_info.avs_val_info = info.avs_val_info;
			if (core_perf->curr_profile >= 0) {
				ret = _do_dpu_core_perf_base_profile_update(core_perf, core_perf->curr_profile);
				if (ret != 0)
					PERF_ERROR("vote profile[%d] fail\n", core_perf->curr_profile);
			}
		}
		dpu_hw_dvfs_enable(dvfs_mgr);
	}
	mutex_unlock(&core_perf->perf_mutex);
}

void dpu_core_perf_finish(struct dpu_kms_module_param *param)
{
	struct dpu_core_perf *perf = param->virt_pipe->dpu_kms->core_perf;
	struct drm_crtc *crtc = param->crtc;
	struct drm_crtc_state *new_state = param->new_state;
	struct dsi_connector *dsi_connector;
	struct dpu_sram_lp_mgr *sram_lp_mgr;
	struct dpu_virt_pipeline *pipeline;
	struct dsi_encoder *dsi_encoder;
	struct drm_connector *connector;
	u32 lowpower_ctrl;
	int index;
	u32 mask;

	if (!perf) {
		PERF_ERROR("invalid parameter\n");
		return;
	}
	if (!is_dpu_powered_on())
		return;

	index = drm_crtc_index(crtc);
	pipeline = &perf->dpu_kms->virt_pipeline[index];
	lowpower_ctrl = pipeline->power_ctrl.lowpower_ctrl;
	sram_lp_mgr = &perf->sram_lp_mgr;

	dpu_core_perf_exception_finish(param);

	dpu_core_perf_low_temp_finish(perf);

	if (pipeline->is_offline) {
		PERF_DEBUG("is offline %d", pipeline->is_offline);
		dpu_hw_dvfs_enable(&perf->hw_dvfs_mgr);
		dpu_core_perf_doze_enable();
		dpu_core_perf_sram_lp_enable(perf);
		dpu_core_perf_clk_deactive();
		return;
	}

	if (need_enable_crtc(new_state)) {
		PERF_DEBUG("crtc %d on, lowpower_ctrl is 0x%x\n", index, lowpower_ctrl);
		/*
		 * Supporter crtc casts its enable vote here (FINISH, crtc has
		 * just started working). supporter_cnt was bumped earlier in
		 * PREPARE; recompute may now drive the hardware on if
		 * supporter_cnt == 1 and no veto is in place.
		 */
		if (lowpower_ctrl & DPU_LP_HW_DVFS_ENABLE)
			dpu_hw_dvfs_enable(&perf->hw_dvfs_mgr);

		if (lowpower_ctrl & DPU_LP_SRAM_LP_ENABLE)
			dpu_core_perf_sram_lp_enable(perf);
	}

	if (need_disable_crtc(new_state)) {
		PERF_DEBUG("crtc %d off, lowpower_ctrl is 0x%x\n", index, lowpower_ctrl);
		/*
		 * Supporter crtc releases its slot here (FINISH, crtc has
		 * stopped working). For HW DVFS also consume any pending
		 * reenable_on_finish from timeout recovery.
		 * Non-supporter crtc withdraws its veto vote.
		 */
		if (lowpower_ctrl & DPU_LP_HW_DVFS_ENABLE) {
			dpu_hw_dvfs_supporter_unregister(&perf->hw_dvfs_mgr, crtc);
			dpu_hw_dvfs_reenable_if_needed(&perf->hw_dvfs_mgr);
		} else {
			dpu_hw_dvfs_enable(&perf->hw_dvfs_mgr);
		}

		if (lowpower_ctrl & DPU_LP_DOZE_ENABLE) {
			dpu_core_perf_doze_supporter_exit();
		} else {
			dpu_core_perf_doze_enable();
			PERF_DEBUG("enable doze\n");
		}

		if (lowpower_ctrl & DPU_LP_SRAM_LP_ENABLE) {
			dpu_core_perf_sram_lp_supporter_exit(perf);
		} else {
			dpu_core_perf_sram_lp_enable(perf);
			PERF_DEBUG("enable sram lp\n");
		}
	}

	if (_need_enable_encoder_tmg_doze(pipeline, new_state)) {
		for_each_connector_per_crtc(connector, new_state, mask) {
			if (connector && connector->connector_type == DRM_MODE_CONNECTOR_DSI) {
				dsi_connector = to_dsi_connector(connector);
				dsi_encoder = to_dsi_encoder(dsi_connector->encoder);

				dpu_core_perf_clk_active();
				dsi_encoder_tmg_doze_enable(dsi_encoder);
				dpu_core_perf_clk_deactive();

				PERF_DEBUG("enable tmg doze\n");
			}
		}
	}

	dpu_core_perf_clk_deactive();
}

void get_dsi_dsc_info(struct drm_device *drm_dev,
		struct dsi_display_info **info)
{
	struct drm_connector_list_iter conn_iter;
	struct drm_connector *connector;

	drm_connector_list_iter_begin(drm_dev, &conn_iter);
	drm_for_each_connector_iter(connector, &conn_iter) {
		if (connector->connector_type == DRM_MODE_CONNECTOR_DSI) {
			PERF_DEBUG("get dsi dsc info\n");
			*info = dsi_display_info_get(connector);
			break;
		}
	}
	drm_connector_list_iter_end(&conn_iter);
}

void dpu_core_perf_clk_init(struct dpu_core_perf *core_perf)
{
	if (!core_perf) {
		PERF_ERROR("invalid parameter\n");
		return;
	}

	if (core_perf->platform_ops && core_perf->platform_ops->clk_init)
		core_perf->platform_ops->clk_init(core_perf);
}

void dpu_core_perf_clk_deinit(struct dpu_core_perf *core_perf)
{
	if (!core_perf) {
		PERF_ERROR("invalid parameter\n");
		return;
	}

	if (core_perf->platform_ops && core_perf->platform_ops->clk_deinit)
		core_perf->platform_ops->clk_deinit(core_perf);
}

void dpu_core_perf_update_lp_ctrl(struct dpu_core_perf *perf,
		u32 lp_ctrl)
{
	if (perf->perf_ctrl.lp_ctrl != lp_ctrl) {
		PERF_INFO("old lp_ctrl 0x%x, new lp_ctrl 0x%x\n",
				perf->perf_ctrl.lp_ctrl, lp_ctrl);
		PERF_INFO("need do dpu power off -> on to make them works\n");

		perf->perf_ctrl.lp_ctrl = lp_ctrl;
	}
}

bool is_dpu_lp_enabled(u32 feature)
{
	struct dpu_core_perf *perf = g_core_perf;
	bool ret = false;

	if (!perf)
		return false;

	if (perf->platform_ops && perf->platform_ops->lpctrl_enabled)
		ret = perf->platform_ops->lpctrl_enabled(perf, feature);

	return ret;
}

static void dpu_core_perf_lp_ctrl_init(struct dpu_core_perf *perf)
{
	if (perf->platform_ops && perf->platform_ops->lpctrl_init)
		perf->platform_ops->lpctrl_init(perf);
	else
		PERF_ERROR("lpctrl_init is NULL\n");
}

void dpu_core_perf_sw_reset(struct dpu_core_perf *core_perf)
{
	int i;

	if (!core_perf) {
		PERF_ERROR("invalid parameter\n");
		return;
	}

	core_perf->curr_bandwidth = 0;
	core_perf->curr_profile = DPU_CORE_PERF_INVALID_PROFILE_ID;
	memset(&core_perf->vote_perf, 0, sizeof(struct dpu_core_perf_params));
	memset(&core_perf->curr_perf, 0, sizeof(struct dpu_core_perf_params));
	core_perf->auto_cg_status = 0;

	for (int i = 0; i < DPU_DDR_CHANNEL_MAX_NUM; i++)
		core_perf->ddr_bandwidth[i] = 0;

	for (i = 0; i < DPU_CORE_PERF_CHANNEL_MAX_NUM; i++) {
		core_perf->vote_level[i] = 0;
		core_perf->vote_status[i] = false;
	}
}

static int dpu_core_perf_doze_ctrl_init(struct dpu_core_perf *core_perf,
		struct dpu_kms *dpu_kms)
{
	struct dpu_doze_ctrl *doze_ctrl = &core_perf->doze_ctrl;

	spin_lock_init(&doze_ctrl->ppll2_lock);
	spin_lock_init(&doze_ctrl->doze_lock);
	doze_ctrl->ppll2_status = DPU_DOZE_UNKNOWN;
	doze_ctrl->doze_status = DPU_DOZE_UNKNOWN;

	return 0;
}

static void dpu_core_perf_doze_ctrl_deinit(struct dpu_core_perf *core_perf)
{

}

static void _dpu_top_cg_disable(struct dpu_core_perf *core_perf)
{
	if (!core_perf) {
		PERF_ERROR("core_perf is NULL\n");
		return;
	}

	if (core_perf->platform_ops && core_perf->platform_ops->top_cg_disable)
		core_perf->platform_ops->top_cg_disable(core_perf);
}

void dpu_core_perf_top_cg_disable(void)
{
	if (!g_core_perf) {
		PERF_ERROR("g_core_perf is NULL\n");
		return;
	}

	if (!is_dpu_lp_enabled(DPU_LP_TOP_AUTO_CG_ENABLE))
		return;

	_dpu_top_cg_disable(g_core_perf);
}

static void _dpu_top_cg_enable(struct dpu_core_perf *core_perf)
{
	if (!core_perf) {
		PERF_ERROR("core_perf is NULL\n");
		return;
	}

	if (core_perf->platform_ops && core_perf->platform_ops->top_cg_enable)
		core_perf->platform_ops->top_cg_enable(core_perf);
}

void dpu_core_perf_top_cg_enable(void)
{
	if (!g_core_perf) {
		PERF_ERROR("g_core_perf is NULL\n");
		return;
	}

	if (!is_dpu_lp_enabled(DPU_LP_TOP_AUTO_CG_ENABLE))
		return;

	_dpu_top_cg_enable(g_core_perf);
}

void dpu_core_perf_clk_active(void)
{
	if (!g_core_perf) {
		PERF_ERROR("g_core_perf is NULL\n");
		return;
	}

	if (g_core_perf->platform_ops && g_core_perf->platform_ops->clk_active)
		g_core_perf->platform_ops->clk_active();
}

void dpu_core_perf_clk_deactive(void)
{
	if (!g_core_perf) {
		PERF_ERROR("g_core_perf is NULL\n");
		return;
	}

	if (g_core_perf->platform_ops && g_core_perf->platform_ops->clk_deactive)
		g_core_perf->platform_ops->clk_deactive();
}

static int dpu_top_cg_ctrl_init(struct dpu_core_perf *core_perf)
{
	int ret = 0;

	if (!core_perf) {
		PERF_ERROR("core_perf is NULL\n");
		return -EINVAL;
	}

	if (core_perf->platform_ops && core_perf->platform_ops->top_cg_ctrl_init)
		ret =  core_perf->platform_ops->top_cg_ctrl_init(core_perf);

	return ret;
}

static void dpu_top_cg_ctrl_deinit(struct dpu_core_perf *core_perf)
{
	if (!core_perf) {
		PERF_ERROR("core_perf is NULL\n");
		return;
	}

	if (core_perf->platform_ops && core_perf->platform_ops->top_cg_ctrl_deinit)
		core_perf->platform_ops->top_cg_ctrl_deinit(core_perf);
}

static int dpu_sram_lp_mgr_init(struct dpu_core_perf *core_perf)
{
	struct dpu_sram_lp_mgr *sram_lp_mgr;

	if (!core_perf) {
		PERF_ERROR("core_perf is NULL\n");
		return -EINVAL;
	}

	sram_lp_mgr = &core_perf->sram_lp_mgr;
	spin_lock_init(&sram_lp_mgr->lock);

	sram_lp_mgr->vote_counter = 0;
	sram_lp_mgr->status = DPU_SRAM_LP_UNKNOWN;

	return 0;
}

static void dpu_sram_lp_mgr_deinit(void)
{
}

void dpu_core_perf_register_irqs(struct dpu_core_perf *core_perf)
{
	if (!core_perf) {
		PERF_ERROR("core_perf is NULL\n");
		return;
	}

	if (core_perf->platform_ops && core_perf->platform_ops->register_irqs)
		core_perf->platform_ops->register_irqs(core_perf);
}

void dpu_core_perf_enable_irqs(struct dpu_core_perf *core_perf,
		enum dpu_intr_type intr_type, bool enable)
{
	if (!core_perf) {
		PERF_ERROR("core_perf is NULL\n");
		return;
	}

	if (core_perf->platform_ops && core_perf->platform_ops->enable_irqs)
		core_perf->platform_ops->enable_irqs(core_perf, intr_type, enable);
}

int dpu_core_perf_init(struct dpu_core_perf **core_perf, struct dpu_kms *dpu_kms)
{
	struct dpu_core_perf *perf = NULL;
	int ret;

	if (!dpu_kms) {
		PERF_ERROR("invalid parameter %pK\n", dpu_kms);
		return -EINVAL;
	}

	perf = kzalloc(sizeof(*perf), GFP_KERNEL);
	if (!perf)
		return -ENOMEM;

	perf->dpu_kms = dpu_kms;
	perf->power_mgr = dpu_kms->power_mgr;
	mutex_init(&perf->perf_mutex);
	mutex_init(&perf->ddr_mutex);

	ret = dpu_core_perf_platform_ops_init(perf);
	if (ret) {
		PERF_ERROR("failed to do platform ops init\n");
		goto err;
	}

	dpu_core_perf_lp_ctrl_init(perf);
	ret = dpu_hw_dvfs_mgr_init(&perf->hw_dvfs_mgr, dpu_kms);
	if (ret) {
		PERF_ERROR("failed to do hw dvfs mgr init\n");
		goto err;
	}

	ret = dpu_top_cg_ctrl_init(perf);
	if (ret) {
		PERF_ERROR("failed to do top cg init\n");
		goto err_top_cg;
	}

	ret = dpu_sram_lp_mgr_init(perf);
	if (ret) {
		PERF_ERROR("failed to do sram lp mgr init\n");
		goto err_sram_lp_mgr;
	}

	ret = dpu_core_perf_doze_ctrl_init(perf, dpu_kms);
	if (ret) {
		PERF_ERROR("failed to do doze ctrl init\n");
		goto err_doze_ctrl;
	}

	dpu_core_perf_sw_reset(perf);

	dpu_core_perf_register_irqs(perf);

	*core_perf = perf;
	g_core_perf = perf;

	return 0;

err_doze_ctrl:
	dpu_sram_lp_mgr_deinit();
err_sram_lp_mgr:
	dpu_top_cg_ctrl_deinit(perf);
err_top_cg:
	dpu_hw_dvfs_mgr_deinit(&perf->hw_dvfs_mgr);
err:
	kfree(perf);
	return ret;
}

void dpu_core_perf_deinit(struct dpu_core_perf *core_perf)
{
	if (!core_perf) {
		PERF_ERROR("invalid parameter\n");
		return;
	}
	g_core_perf = NULL;
	dpu_core_perf_doze_ctrl_deinit(core_perf);
	dpu_top_cg_ctrl_deinit(core_perf);
	dpu_hw_dvfs_mgr_deinit(&core_perf->hw_dvfs_mgr);
	mutex_destroy(&core_perf->perf_mutex);
	mutex_destroy(&core_perf->ddr_mutex);

	dpu_core_perf_platform_ops_deinit(core_perf);

	kfree(core_perf);
}
