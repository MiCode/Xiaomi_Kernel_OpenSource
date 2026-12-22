// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#include <linux/delay.h>
#include <linux/spinlock.h>
#include <linux/err.h>
#include <linux/node.h>
#include <linux/of.h>
#include <linux/slab.h>
#include <linux/regulator/consumer.h>
#include "xring/power_mgr/xring_vdec_power_base.h"

#include "common/hantroaxife.h"
#include "common/hantrovcmd_priv.h"
#include "common/hantrodec_priv.h"
#include "xring/xring_vdec_dev.h"
#include "plat/include/xring_vdec_platform_wrapper.h"
#include "xring/xring_vdec_trace.h"

static inline unsigned long xring_vdec_get_default_rate(
		struct xring_vdec_power_clock *clk_info)
{
	if (!clk_info) {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "invalid parameter clk_info\n");
		return 0;
	}

	return clk_info->default_rate;
}

static inline unsigned long xring_vdec_get_work_rate(
		struct xring_vdec_power_clock *clk_info)
{
	if (!clk_info) {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "invalid parameter clk_info\n");
		return 0;
	}

	return clk_info->work_rate;
}

static int xring_vdec_subsys_hw_init(struct xring_vdec_power_mgr *pm,
			enum xring_vdec_pd_type pd_type)
{
	struct xring_vdec_power_smmu *smmu = NULL;
	int ret;
	int i;

	if (!pm || !pm->dev) {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "pm or dev is NULL!\n");
		return -EINVAL;
	}
	if (!pm->smmu) {
		xring_vdec_pm_klog(XRING_LOGLVL_WARNING, "May not support smmu!\n");
		return -EINVAL;
	}
	smmu = pm->smmu;

	ret = xring_vdec_smmu_tcu_power_on(pm->dev);
	if (ret) {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "Failed enable smmu tcu: %d\n", ret);
		return ret;
	}

	ret = xring_vdec_smmu_sid_set(pm->dev, smmu);
	if (ret) {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "Failed to set vdec sid! ret %d\n", ret);
		goto err1;
	}

	if (pd_type == POWER_TYPE_VDEC_SUBSYS) {
		ret = xring_vdec_smmu_tbu_power_on(pm->dev, smmu->tbu_name);
		if (ret) {
			xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "Failed enable smmu tbu: %d\n", ret);
			goto err1;
		}
	}
	return ret;

err1:
	if (xring_vdec_smmu_tcu_power_off(pm->dev))
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "Failed to disable smmu tcu: %d\n", ret);
	return ret;
}

static void xring_vdec_subsys_hw_deinit(struct xring_vdec_power_mgr *pm,
			enum xring_vdec_pd_type pd_type)
{
	int ret = 0;

	if (!pm || !pm->dev) {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "pm or dev is NULL!\n");
		return;
	}
	if (!pm->smmu) {
		xring_vdec_pm_klog(XRING_LOGLVL_WARNING, "May not support smmu!\n");
		return;
	}

	if (pd_type == POWER_TYPE_VDEC_SUBSYS) {
		ret = xring_vdec_smmu_tbu_power_off(pm->dev, pm->smmu->tbu_name);
		if (ret) {
			xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "Failed to disable smmu tbu: %d\n", ret);
			return;
		}
	}

	ret = xring_vdec_smmu_tcu_power_off(pm->dev);
	if (ret)
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "Failed to disable smmu tcu: %d\n", ret);
}

static int xring_vdec_core_hw_init(struct xring_vdec_power_mgr *pm,
			enum xring_vdec_pd_type pd_type)
{
	int ret = 0;
	struct xring_vdec_dev *dec_dev;
	struct hantrovcmd_dev *vcmd_dev = NULL;
	struct SubsysMgr *subsys_mgr = NULL;
	vcmd_mgr_t *vcmd_mgr = NULL;
	unsigned long flag;
	int i;

	if (pd_type == POWER_TYPE_VDEC_SUBSYS && pm->smmu) {
		ret = xring_vdec_smmu_tbu_power_on(pm->dev, pm->smmu->tbu_name);
		if (ret) {
			xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "Failed enable smmu tbu: %d\n", ret);
			return ret;
		}
	}

	dec_dev = dev_get_drvdata(pm->dev);
	if (dec_dev && dec_dev->priv_data) {
		subsys_mgr = (struct SubsysMgr *)dec_dev->priv_data;
		if (!subsys_mgr) {
			xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "subsys_mgr is NULL\n");
			return -EINVAL;
		}

		vcmd_mgr = (vcmd_mgr_t *)subsys_mgr->vcmd_mgr;
		if (!vcmd_mgr) {
			xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "vcmd mgr is NULL\n");
			return -EINVAL;
		}

		xring_vdec_qos_cfg(&pm->qos);

#ifdef SUPPORT_AXIFE
		for (i = 0; i < pm->core_info.cores; i++)
			AXIFEEnable(pm->core_info.hwregs[i][HW_AXIFE]);
#endif

		vcmd_reset_asic(vcmd_mgr);
		for (i = 0; i < vcmd_mgr->subsys_num; i++) {
			vcmd_dev = &vcmd_mgr->dev_ctx[i];

			spin_lock_irqsave(vcmd_dev->spinlock, flag);
			vcmd_dev->state = VCMD_STATE_POWER_ON;
			spin_unlock_irqrestore(vcmd_dev->spinlock, flag);
		}
	}

	return ret;
}

static void xring_vdec_core_hw_deinit(struct xring_vdec_power_mgr *pm,
		enum xring_vdec_pd_type pd_type)
{
	int ret = 0;
	unsigned long flags;
	struct xring_vdec_dev *dec_dev =  NULL;
	vcmd_mgr_t *vcmd_mgr = NULL;
	struct SubsysMgr *subsys_mgr = NULL;
	struct hantrovcmd_dev *vcmd_dev = NULL;
	unsigned long flag;
	int i;

	WARN_ON(!pm->dev);
	dec_dev = dev_get_drvdata(pm->dev);
	if (!dec_dev) {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "dev_get_drvdata is NULL\n");
		return;
	}

	subsys_mgr = (struct SubsysMgr *)dec_dev->priv_data;
	if (subsys_mgr) {
		vcmd_mgr = (vcmd_mgr_t *)subsys_mgr->vcmd_mgr;
		if (vcmd_mgr) {
			for (i = 0; i < vcmd_mgr->subsys_num; i++) {
				vcmd_dev = &vcmd_mgr->dev_ctx[i];

				spin_lock_irqsave(vcmd_dev->spinlock, flag);
				vcmd_dev->state = VCMD_STATE_POWER_OFF;
				spin_unlock_irqrestore(vcmd_dev->spinlock, flag);
			}
		}
	}

	if (pd_type == POWER_TYPE_VDEC_SUBSYS && pm->smmu) {
		ret = xring_vdec_smmu_tbu_power_off(pm->dev, pm->smmu->tbu_name);
		if (ret)
			xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "Failed to power off smmu tbu: %d\n", ret);
	}
}

static inline int xring_power_on_state_check(struct xring_vdec_power_mgr *pm,
		enum xring_vdec_pd_level pd_level)
{
	if (!pm) {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "invalid parameter:pm NULL!\n");
		return -EINVAL;
	}

	if (pd_level >= PD_LEVEL_MAX) {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "pd level %d is invalid!\n", pd_level);
		return -EINVAL;
	}

	if (!pm->power[pd_level].rg) {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "%s regulator shouldn't be NULL\n",
				pm->power[pd_level].rg_name);
		return -EINVAL;
	}
	return 0;
}

static inline int xring_power_off_state_check(struct xring_vdec_power_mgr *pm,
		enum xring_vdec_pd_level pd_level)
{
	if (!pm) {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "invalid parameter:pm NULL!\n");
		return -EINVAL;
	}

	if (pd_level >= PD_LEVEL_MAX) {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "pd level %d is invalid!\n", pd_level);
		return -EINVAL;
	}

	if (!pm->power[pd_level].rg) {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "%s regulator shouldn't be NULL\n",
				pm->power[pd_level].rg_name);
		return -EINVAL;
	}

	if (!atomic_read(&pm->power[pd_level].power_count)) {
		xring_vdec_pm_klog(XRING_LOGLVL_INFO, "power_count is zero, no need do domain[%d] power off!\n",
				pd_level);
		return 1;
	}
	return 0;
}

static bool xring_vdec_domain_need_power_on(struct xring_vdec_power_mgr *pm,
			enum xring_vdec_pd_level pd_level)
{
	if (!atomic_read(&pm->power[pd_level].power_count) &&
		pm->sr_status != POWER_IS_SUSPENDED) {
		return true;
	} else
		return false;
}

int xring_vdec_power_on(struct xring_vdec_power_mgr *pm, enum xring_vdec_pd_level pd_level)
{
	int ret = 0;
	struct xring_vdec_pd_level_info *pd_info = NULL;

	ret = xring_power_on_state_check(pm, pd_level);
	if (ret) {
		xring_vdec_pm_klog(XRING_LOGLVL_INFO, "xring_power_on_state_check fail, result: %d !\n", ret);
		return ret;
	}

	pd_info = &pm->power[pd_level];
	if (pd_level == PD_LEVEL_0) {
		if (xring_vdec_domain_need_power_on(pm, pd_level)) {
			if (!regulator_is_enabled(pd_info->rg)) {
				xring_vdec_pm_klog(XRING_LOGLVL_INFO, "level-0: %s power on\n", pd_info->rg_name);
				ret = xring_vdec_clk_enable(pm->clk_info->clk);
				if (ret) {
					xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "Failed to vdec clk enable: %d\n", ret);
					goto out;
				}
				ret = regulator_enable(pd_info->rg);
				if (ret) {
					xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "Failed to enable level-0 regulator: %d\n", ret);
					xring_vdec_clk_disable(pm->clk_info->clk);
					goto out;
				}
				xring_vdec_clk_rate_config(pm->clk_info, xring_vdec_get_work_rate(pm->clk_info));

				ret = xring_vdec_core_hw_init(pm, pd_info->pd_type);
				if (ret) {
					xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "Failed to init vdec_core hardware, %d\n", ret);
					goto out;
				}
				atomic_inc(&pm->power[PD_LEVEL_0].power_count);
				if (pm->runtime.enable)
					atomic_inc(&pm->power[PD_LEVEL_1].power_count);
			}
		} else {
			if (pm->runtime.enable) {
				/*
				 * After the system suspends, a power-on is required,
				 * and the power-on count needs to be increased,
				 * but the power-on action is not performed.
				 */
				if (!atomic_read(&pm->power[PD_LEVEL_0].power_count) &&
						pm->sr_status == POWER_IS_SUSPENDED) {
					atomic_inc(&pm->power[PD_LEVEL_0].power_count);
					atomic_inc(&pm->power[PD_LEVEL_1].power_count);
				}
			} else {
				// Runtime power manager is not enabled
				atomic_inc(&pm->power[PD_LEVEL_0].power_count);
			}
		}
	} else if (pd_level == PD_LEVEL_1) {
		if (xring_vdec_domain_need_power_on(pm, pd_level)) {
			xring_vdec_pm_klog(XRING_LOGLVL_INFO, "level-1: %s power on\n", pd_info->rg_name);
			ret = regulator_enable(pd_info->rg);
			if (ret) {
				xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "Failed to enable level-1 regulator: %d\n", ret);
				goto out;
			}
			ret = xring_vdec_subsys_hw_init(pm, pd_info->pd_type);
			if (ret) {
				xring_vdec_pm_klog(XRING_LOGLVL_ERROR,
						"Failed to init level-1 subsys resource, ret %d\n", ret);
				WARN_ON(regulator_disable(pd_info->rg));
				goto out;
			}
		}
		atomic_inc(&pm->power[PD_LEVEL_1].power_count);
	}
	TRACE_VDEC_POWER(FTRACEMASK_PM, vdec_power_on, "power on finished", atomic_read(&pm->power[PD_LEVEL_0].power_count), atomic_read(&pm->power[PD_LEVEL_1].power_count));
	xring_vdec_pm_klog(XRING_LOGLVL_INFO,
		"power on finished, level-0: count %d, rg_status %d. level-1: count %d, rg_status %d!\n",
		atomic_read(&pm->power[PD_LEVEL_0].power_count),
		regulator_is_enabled(pm->power[PD_LEVEL_0].rg),
		atomic_read(&pm->power[PD_LEVEL_1].power_count),
		regulator_is_enabled(pm->power[PD_LEVEL_1].rg));
out:
	return ret;
}

int xring_vdec_power_off(struct xring_vdec_power_mgr *pm, enum xring_vdec_pd_level pd_level)
{
	int ret;
	struct xring_vdec_pd_level_info *pd_info = NULL;

	ret = xring_power_off_state_check(pm, pd_level);
	if (ret)
		return ret;

	pd_info = &pm->power[pd_level];
	if (pd_level == PD_LEVEL_0) {
		if (pm->runtime.enable) {
			if (regulator_is_enabled(pd_info->rg)) {
				xring_vdec_pm_klog(XRING_LOGLVL_INFO, "level-0: %s power off. flags=%#x\n",
					pd_info->rg_name, current->flags);
				xring_vdec_core_hw_deinit(pm, pd_info->pd_type);
				xring_vdec_clk_rate_config(pm->clk_info, xring_vdec_get_default_rate(pm->clk_info));
				WARN_ON(regulator_disable(pd_info->rg));
				xring_vdec_clk_disable(pm->clk_info->clk);
				atomic_dec(&pm->power[PD_LEVEL_0].power_count);
				atomic_dec(&pm->power[PD_LEVEL_1].power_count);
			} else {
				/*
				 * After the system is suspended, it needs to be powered off,
				 * and if power count is greater than 0,
				 * a vote is performed to reduce the power count by one.
				 */
				if (pm->sr_status == POWER_IS_SUSPENDED) {
					atomic_dec(&pm->power[PD_LEVEL_0].power_count);
					atomic_dec(&pm->power[PD_LEVEL_1].power_count);
				}
			}
		} else {
			// Runtime power manager is not enabled
			if (atomic_read(&pm->power[PD_LEVEL_0].power_count) == 1) {
				if (regulator_is_enabled(pd_info->rg)) {
					xring_vdec_pm_klog(XRING_LOGLVL_INFO, "level-0: %s power off. flags=%#x\n",
						pd_info->rg_name, current->flags);
					xring_vdec_core_hw_deinit(pm, pd_info->pd_type);
					xring_vdec_clk_rate_config(pm->clk_info, xring_vdec_get_default_rate(pm->clk_info));
					WARN_ON(regulator_disable(pd_info->rg));
					xring_vdec_clk_disable(pm->clk_info->clk);
				} else {
					xring_vdec_pm_klog(XRING_LOGLVL_ERROR,
						"power count of level 0 is 1, and regulator status should not be disabled.\n");
				}
			}
			atomic_dec(&pm->power[PD_LEVEL_0].power_count);
		}
	} else if (pd_level == PD_LEVEL_1)
		atomic_dec(&pm->power[PD_LEVEL_1].power_count);

	if (atomic_read(&pm->power[PD_LEVEL_1].power_count) == 0) {
		if (regulator_is_enabled(pm->power[PD_LEVEL_1].rg)) {
			xring_vdec_pm_klog(XRING_LOGLVL_INFO, "level-1: %s power off\n",
					pm->power[PD_LEVEL_1].rg_name);
			xring_vdec_subsys_hw_deinit(pm, pm->power[PD_LEVEL_1].pd_type);
			WARN_ON(regulator_disable(pm->power[PD_LEVEL_1].rg));
		}
		xring_vdec_pm_klog(XRING_LOGLVL_INFO,
			"All power off, level-0: count %d, rg_status %d. level-1: count %d, rg_status %d. flags=%#x\n",
			atomic_read(&pm->power[PD_LEVEL_0].power_count),
			regulator_is_enabled(pm->power[PD_LEVEL_0].rg),
			atomic_read(&pm->power[PD_LEVEL_1].power_count),
			regulator_is_enabled(pm->power[PD_LEVEL_1].rg),
			current->flags);
	}
	TRACE_VDEC_POWER(FTRACEMASK_PM, vdec_power_off, "power off finished", atomic_read(&pm->power[PD_LEVEL_0].power_count), atomic_read(&pm->power[PD_LEVEL_1].power_count));
	xring_vdec_pm_klog(XRING_LOGLVL_INFO,
		"power off finished, level-0: count %d, rg_status %d. level-1: count %d, rg_status %d!\n",
		atomic_read(&pm->power[PD_LEVEL_0].power_count),
		regulator_is_enabled(pm->power[PD_LEVEL_0].rg),
		atomic_read(&pm->power[PD_LEVEL_1].power_count),
		regulator_is_enabled(pm->power[PD_LEVEL_1].rg));
	return 0;
}

int xring_vdec_force_power_on(struct xring_vdec_power_mgr *pm, enum xring_vdec_pd_level pd_level)
{
	int ret = 0;
	struct xring_vdec_pd_level_info *pd_info = NULL;

	ret = xring_power_on_state_check(pm, pd_level);
	if (ret) {
		xring_vdec_pm_klog(XRING_LOGLVL_INFO, "xring_power_on_state_check fail, result: %d !\n", ret);
		return ret;
	}

	pd_info = &pm->power[pd_level];
	if (pd_level == PD_LEVEL_0) {
		if (!regulator_is_enabled(pd_info->rg)) {
			xring_vdec_pm_klog(XRING_LOGLVL_INFO, "force level-0: %s power on\n", pd_info->rg_name);
			ret = xring_vdec_clk_enable(pm->clk_info->clk);
			if (ret) {
				xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "Failed to vdec clk enable: %d\n", ret);
				goto out;
			}
			ret = regulator_enable(pd_info->rg);
			if (ret) {
				xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "Failed to enable level-0 regulator: %d\n", ret);
				xring_vdec_clk_disable(pm->clk_info->clk);
				goto out;
			}
			xring_vdec_clk_rate_config(pm->clk_info, xring_vdec_get_work_rate(pm->clk_info));

			ret = xring_vdec_core_hw_init(pm, pd_info->pd_type);
			if (ret) {
				xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "Failed to init vdec core hw:%d\n", ret);
				goto out;
			}
		}
	} else if (pd_level == PD_LEVEL_1) {
		xring_vdec_pm_klog(XRING_LOGLVL_INFO, "force level-1: %s power on, regulator status %d\n",
				pd_info->rg_name, regulator_is_enabled(pd_info->rg));
		ret = regulator_enable(pd_info->rg);
		if (ret) {
			xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "Failed to enable power level-1 regulator: %d\n", ret);
			goto out;
		}
		ret = xring_vdec_subsys_hw_init(pm, pd_info->pd_type);
		if (ret) {
			xring_vdec_pm_klog(XRING_LOGLVL_ERROR,
					"Failed to init level-1 subsys resource, ret %d\n", ret);
			WARN_ON(regulator_disable(pd_info->rg));
			goto out;
		}
	}

	xring_vdec_pm_klog(XRING_LOGLVL_INFO,
		"power on finished, level-0: count %d, rg_status %d. level-1: count %d, rg_status %d!\n",
		atomic_read(&pm->power[PD_LEVEL_0].power_count),
		regulator_is_enabled(pm->power[PD_LEVEL_0].rg),
		atomic_read(&pm->power[PD_LEVEL_1].power_count),
		regulator_is_enabled(pm->power[PD_LEVEL_1].rg));

out:
	return ret;
}

void xring_vdec_force_power_off(struct xring_vdec_power_mgr *pm, enum xring_vdec_pd_level pd_level)
{
	int ret;
	struct xring_vdec_pd_level_info *pd_info = NULL;

	ret = xring_power_off_state_check(pm, pd_level);
	if (ret)
		return;

	pd_info = &pm->power[pd_level];
	if (pd_level == PD_LEVEL_0) {
		if (regulator_is_enabled(pd_info->rg)) {
			xring_vdec_pm_klog(XRING_LOGLVL_INFO, "force level-0: %s power off\n", pd_info->rg_name);
			xring_vdec_core_hw_deinit(pm, pd_info->pd_type);
			xring_vdec_clk_rate_config(pm->clk_info, xring_vdec_get_default_rate(pm->clk_info));
			WARN_ON(regulator_disable(pd_info->rg));
			xring_vdec_clk_disable(pm->clk_info->clk);
		}
	} else if (pd_level == PD_LEVEL_1) {
		if (regulator_is_enabled(pd_info->rg)) {
			xring_vdec_pm_klog(XRING_LOGLVL_INFO, "force level-1: %s power on\n", pd_info->rg_name);
			xring_vdec_subsys_hw_deinit(pm, pd_info->pd_type);
			WARN_ON(regulator_disable(pd_info->rg));
		}
		xring_vdec_pm_klog(XRING_LOGLVL_DEBUG, "force vdec_subsys/core rg enable status:%d/%d\n",
			regulator_is_enabled(pd_info->rg), regulator_is_enabled(pd_info->rg));
	}

	xring_vdec_pm_klog(XRING_LOGLVL_INFO,
		"force power off finished, level-0: count %d, rg_status %d. level-1: count %d, rg_status %d!\n",
		atomic_read(&pm->power[PD_LEVEL_0].power_count),
		regulator_is_enabled(pm->power[PD_LEVEL_0].rg),
		atomic_read(&pm->power[PD_LEVEL_1].power_count),
		regulator_is_enabled(pm->power[PD_LEVEL_1].rg));
}
