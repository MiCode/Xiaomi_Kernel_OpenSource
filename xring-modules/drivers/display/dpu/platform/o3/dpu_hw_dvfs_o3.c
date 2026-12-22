// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2025 XiaoMi, Inc.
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

#include <linux/sched.h>
#include <linux/kernel.h>
#include <linux/export.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/debugfs.h>
#include <linux/seq_file.h>
#include <soc/xring/xr-clk-provider.h>
#include <linux/kthread.h>
#include "dpu_hw_media1_dvfs.h"
#include "dpu_hw_lpctrl.h"
#include "dpu_core_perf.h"
#include "dpu_res_mgr.h"
#include "dpu_intr_core.h"
#include "dsi_encoder.h"
#include "dpu_trace.h"

static struct dpu_hw_dvfs *g_hw_dvfs;

static void do_dpu_dvfs_intr_enable(struct dpu_hw_dvfs_mgr *dvfs_mgr)
{
	struct dpu_hw_lpctrl *hw_lpctrl;

	hw_lpctrl = dvfs_mgr->dpu_kms->virt_ctrl.hw_lpctrl;
	if (hw_lpctrl && hw_lpctrl->ops.dvfs_intr_enable)
		hw_lpctrl->ops.dvfs_intr_enable(&hw_lpctrl->hw);
}

static void do_dpu_dvfs_intr_disable(struct dpu_hw_dvfs_mgr *dvfs_mgr)
{
	struct dpu_hw_lpctrl *hw_lpctrl;

	hw_lpctrl = dvfs_mgr->dpu_kms->virt_ctrl.hw_lpctrl;
	if (hw_lpctrl && hw_lpctrl->ops.dvfs_intr_disable)
		hw_lpctrl->ops.dvfs_intr_disable(&hw_lpctrl->hw);
}

static void do_dpu_dvfs_init(int profile)
{
	if (g_hw_dvfs && g_hw_dvfs->ops.dvfs_init)
		g_hw_dvfs->ops.dvfs_init(profile, 0);
}

static void do_dpu_dvfs_deinit(void)
{
	if (g_hw_dvfs && g_hw_dvfs->ops.dvfs_deinit)
		g_hw_dvfs->ops.dvfs_deinit();
}

static void do_dpu_dvfs_enable(struct dpu_hw_dvfs_mgr *mgr)
{
	struct dpu_virt_pipeline *pipeline;
	struct dpu_hw_lpctrl *hw_lpctrl;
	struct dpu_core_perf *perf;
	int hw_tmg_id;
	int ret = 0;

	perf = mgr->dpu_kms->core_perf;

	if (g_hw_dvfs && g_hw_dvfs->ops.dvfs_enable)
		ret = g_hw_dvfs->ops.dvfs_enable();

	if (ret) {
		DPU_ERROR("media1 dpu dvfs enable fail\n");
		return;
	}

	if (mgr->owner_crtc == NULL) {
		DPU_ERROR("no owner crtc\n");
		return;
	}

	pipeline = &mgr->dpu_kms->virt_pipeline[drm_crtc_index(mgr->owner_crtc)];
	hw_tmg_id = pipeline->hw_tmg_id;
	hw_lpctrl = mgr->dpu_kms->virt_ctrl.hw_lpctrl;
	if (hw_lpctrl && hw_lpctrl->ops.dvfs_enable)
		ret = hw_lpctrl->ops.dvfs_enable(&hw_lpctrl->hw, hw_tmg_id);

	if (ret)
		DPU_ERROR("lpctrl dvfs enable fail\n");

	mgr->curr_profile = perf->curr_profile;
}

static int do_dpu_dvfs_disable(struct dpu_hw_dvfs_mgr *mgr)
{
	struct dpu_hw_lpctrl *hw_lpctrl;
	int ret = 0;

	hw_lpctrl = mgr->dpu_kms->virt_ctrl.hw_lpctrl;
	if (hw_lpctrl && hw_lpctrl->ops.dvfs_disable)
		ret = hw_lpctrl->ops.dvfs_disable(&hw_lpctrl->hw);

	/* ensure that dpu_dvfs_ctrl FSM is in IDLE state */
	if (ret) {
		DPU_ERROR("lpctrl dvfs disable fail\n");
		return ret;
	}

	if (g_hw_dvfs && g_hw_dvfs->ops.dvfs_disable)
		ret = g_hw_dvfs->ops.dvfs_disable();

	if (ret)
		DPU_ERROR("media1 dpu dvfs disable fail\n");

	mgr->curr_profile = DPU_CORE_PERF_INVALID_PROFILE_ID;

	return ret;
}

static int do_dpu_dvfs_base_profile_update(u32 profile_id)
{
	int ret = 0;

	if (g_hw_dvfs && g_hw_dvfs->ops.base_profile_update)
		ret = g_hw_dvfs->ops.base_profile_update(profile_id);

	return ret;
}

static void do_dpu_dvfs_idle_profile_update(u32 profile_id)
{
	if (g_hw_dvfs && g_hw_dvfs->ops.idle_profile_update)
		g_hw_dvfs->ops.idle_profile_update(profile_id);
}

static void do_dpu_dvfs_status_dump(struct dpu_hw_dvfs_mgr *mgr, int cnt)
{
	struct dpu_hw_lpctrl *hw_lpctrl;

	hw_lpctrl = mgr->dpu_kms->virt_ctrl.hw_lpctrl;
	if (hw_lpctrl && hw_lpctrl->ops.dvfs_status_dump)
		hw_lpctrl->ops.dvfs_status_dump(&hw_lpctrl->hw);

	if (g_hw_dvfs && g_hw_dvfs->ops.volt_dump)
		g_hw_dvfs->ops.volt_dump(cnt);
}

static void hw_dvfs_work_handler(struct kthread_work *work)
{
	struct dpu_hw_dvfs_mgr *dvfs_mgr;
	struct dpu_hw_lpctrl *hw_lpctrl;

	dvfs_mgr = container_of(work, struct dpu_hw_dvfs_mgr, hw_dvfs_work);
	if (!dvfs_mgr) {
		PERF_ERROR("dvfs_mgr is NULL\n");
		return;
	}

	DPU_ISR_DEBUG("hw dvfs interrupt\n");
	PERF_ERROR("hw dvfs work failed, %llu\n", dvfs_mgr->fail_counter);
	DPU_POWER_PROTECT_BEGIN();

	do_dpu_dvfs_status_dump(dvfs_mgr, 1);

	dpu_hw_dvfs_disable(dvfs_mgr);

	if (g_hw_dvfs && g_hw_dvfs->ops.timeout_handler)
		g_hw_dvfs->ops.timeout_handler();

	hw_lpctrl = dvfs_mgr->dpu_kms->virt_ctrl.hw_lpctrl;
	if (hw_lpctrl && hw_lpctrl->ops.dvfs_intr_clr)
		hw_lpctrl->ops.dvfs_intr_clr(&hw_lpctrl->hw);

	dvfs_mgr->reenable_on_finish = true;

	DPU_POWER_PROTECT_END();
}

static void dpu_hw_dvfs_intr_handler(struct dpu_intr_pipe *intr_pipe,
		struct dpu_irq_handler *handler)
{
	struct dpu_hw_dvfs_mgr *dvfs_mgr = handler->data;
	struct dpu_virt_pipeline *virt_pipe;
	struct dpu_commit_ctx *commit_ctx;
	struct drm_crtc *crtc;

	crtc = READ_ONCE(dvfs_mgr->owner_crtc);
	if (!crtc) {
		PERF_ERROR("hw dvfs owner crtc is NULL\n");
		return;
	}

	virt_pipe = to_dpu_virt_pipe(crtc);
	commit_ctx = &virt_pipe->commit_ctx;

	kthread_queue_work(&commit_ctx->pipe_worker, &dvfs_mgr->hw_dvfs_work);
	dvfs_mgr->fail_counter++;
}

static void do_dpu_dvfs_intr_register(struct dpu_hw_dvfs_mgr *dvfs_mgr)
{
	struct dpu_intr_context *intr_ctx;

	intr_ctx = dvfs_mgr->dpu_kms->virt_ctrl.intr_ctx;

	dvfs_mgr->hw_dvfs_irq = dpu_interrupt_register(intr_ctx, "dvfs_irq",
			dpu_hw_dvfs_intr_handler, dvfs_mgr);
}

static void do_dpu_dvfs_intr_handler_enable(struct dpu_hw_dvfs_mgr *dvfs_mgr, bool enable)
{
	struct drm_crtc *crtc;
	enum dpu_intr_type intr_type;
	int ret;

	if (enable) {
		crtc = dvfs_mgr->owner_crtc;
		if (!crtc) {
			PERF_ERROR("hw dvfs owner crtc is NULL\n");
			return;
		}

		ret = dpu_intr_type_get(crtc, &intr_type);
		if (ret) {
			DPU_ERROR("failed to get intr type, ret %d\n", ret);
			return;
		}

		dpu_interrupt_enable(dvfs_mgr->hw_dvfs_irq, intr_type);
		do_dpu_dvfs_intr_enable(dvfs_mgr);
	} else {
		do_dpu_dvfs_intr_disable(dvfs_mgr);
		dpu_interrupt_disable(dvfs_mgr->hw_dvfs_irq);
	}
}

static void do_dpu_dvfs_profile_table_update(struct dpu_update_profile_table_info *update_profile_table_info)
{
	if (g_hw_dvfs && g_hw_dvfs->ops.profile_table_update)
		g_hw_dvfs->ops.profile_table_update(update_profile_table_info);
}

static void do_dpu_dvfs_avs_val_get(struct avs_val_info *avs_val_info)
{
	if (g_hw_dvfs && g_hw_dvfs->ops.get_avs_val)
		g_hw_dvfs->ops.get_avs_val(avs_val_info);
}

static void do_dpu_dvfs_get_volt_info(uint32_t profile, uint32_t *volt_val, uint32_t *reg_val)
{
	if (g_hw_dvfs && g_hw_dvfs->ops.get_volt_info)
		g_hw_dvfs->ops.get_volt_info(profile, volt_val, reg_val);
}

static void do_dpu_dvfs_show_profile_table(void)
{
	if (g_hw_dvfs && g_hw_dvfs->ops.show_profile_table)
		g_hw_dvfs->ops.show_profile_table();
}

static void do_dpu_dvfs_set_lock_volt(bool lock)
{
	if (g_hw_dvfs && g_hw_dvfs->ops.set_lock_volt)
		g_hw_dvfs->ops.set_lock_volt(lock);
}

#if defined(CONFIG_DEBUG_FS)
static ssize_t dpu_debugfs_hw_dvfs_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct seq_file *s = file->private_data;
	struct dpu_kms *dpu_kms = s->private;
	struct dpu_hw_dvfs_mgr *dvfs_mgr;
	int ret;
	u32 cnt;
	u32 op;
	u8 *buf;

	dvfs_mgr = &dpu_kms->core_perf->hw_dvfs_mgr;

	buf = memdup_user(ubuf, count);
	if (IS_ERR(buf))
		return -PTR_ERR(buf);

	ret = sscanf(buf, "%u %u", &op, &cnt);
	if (ret != 2) {
		PERF_ERROR("failed to parse hw dvfs params %d\n", ret);
		ret = -EINVAL;
		goto error;
	}

	PERF_INFO("op %u, cnt %u\n", op, cnt);

	dpu_power_get_helper(DPU_ALL_PARTITIONS);
	switch (op) {
	case 0:
		dpu_hw_dvfs_disable(dvfs_mgr);
		break;
	case 1:
		dpu_hw_dvfs_enable(dvfs_mgr);
		break;
	default:
		do_dpu_dvfs_status_dump(dvfs_mgr, cnt);
		break;
	}
	dpu_power_put_helper(DPU_ALL_PARTITIONS);

	ret = count;
error:
	kfree(buf);
	return ret;
}

static int dpu_debugfs_hw_dvfs_show(struct seq_file *s, void *unused)
{
	struct dpu_kms *dpu_kms = s->private;
	struct dpu_hw_dvfs_mgr *dvfs_mgr;

	dvfs_mgr = &dpu_kms->core_perf->hw_dvfs_mgr;

	seq_printf(s, "current dvfs status: %s\n",
			dvfs_mgr->status == DPU_HW_DVFS_ENABLED ? "Enabled" : "Disabled");
	seq_printf(s, "vote_count %d, fail_counter %llu\n",
			dvfs_mgr->vote_counter, dvfs_mgr->fail_counter);
	seq_printf(s, "supporter_cnt: %d\n", dvfs_mgr->supporter_cnt);
	seq_printf(s, "curr_profile: %d\n", dvfs_mgr->curr_profile);

	seq_puts(s, "\nhw_dvfs write guide\n:");
	seq_puts(s, "echo [op] [cnt] > hw_dvfs\n");
	seq_puts(s, "@op: 0: disable hw_dvfs\n");
	seq_puts(s, "     1: enable hw_dvfs\n");
	seq_puts(s, "     2: dump dvfs status\n");
	seq_puts(s, "@cnt: only valid with op == 2 case\n");
	seq_puts(s, "      counter for polling dvfs state reg\n");

	return 0;
}

static int dpu_debugfs_hw_dvfs_open(struct inode *inode, struct file *file)
{
	return single_open(file, dpu_debugfs_hw_dvfs_show, inode->i_private);
}

static const struct file_operations dpu_hw_dvfs_fops = {
	.owner = THIS_MODULE,
	.open = dpu_debugfs_hw_dvfs_open,
	.read = seq_read,
	.write = dpu_debugfs_hw_dvfs_write,
};

void dpu_hw_dvfs_debugfs_register(struct dpu_kms *kms,
		struct dentry *debug_root)
{
	debugfs_create_file("hw_dvfs", 0644, debug_root,
			kms, &dpu_hw_dvfs_fops);
}
#endif

static struct dpu_hw_dvfs_platform_ops default_dvfs_platform_ops = {
	.init = do_dpu_dvfs_init,
	.deinit = do_dpu_dvfs_deinit,
	.enable = do_dpu_dvfs_enable,
	.disable = do_dpu_dvfs_disable,
	.base_profile_update = do_dpu_dvfs_base_profile_update,
	.idle_profile_update = do_dpu_dvfs_idle_profile_update,
	.intr_register = do_dpu_dvfs_intr_register,
	.intr_enable = do_dpu_dvfs_intr_handler_enable,
	.profile_table_update = do_dpu_dvfs_profile_table_update,
	.get_avs_val = do_dpu_dvfs_avs_val_get,
	.get_volt_info = do_dpu_dvfs_get_volt_info,
	.show_profile_table = do_dpu_dvfs_show_profile_table,
	.set_lock_volt = do_dpu_dvfs_set_lock_volt,
	.dvfs_status_dump = do_dpu_dvfs_status_dump,
};

int dpu_hw_dvfs_platform_ops_init(struct dpu_hw_dvfs_mgr *mgr)
{
	if (!mgr) {
		POWER_ERROR("invalid parameters: %pK\n", mgr);
		return -EINVAL;
	}

	mgr->platform_ops = &default_dvfs_platform_ops;

	g_hw_dvfs = dpu_hw_dvfs_init();

	kthread_init_work(&mgr->hw_dvfs_work, hw_dvfs_work_handler);

	return 0;
}

void dpu_hw_dvfs_platform_ops_deinit(struct dpu_hw_dvfs_mgr *mgr)
{
	dpu_hw_dvfs_deinit(g_hw_dvfs);

	g_hw_dvfs = NULL;
}
