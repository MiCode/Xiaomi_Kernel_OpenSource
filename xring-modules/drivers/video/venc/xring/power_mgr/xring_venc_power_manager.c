// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#include <linux/types.h>
#include <linux/mutex.h>
#include <linux/err.h>
#include <linux/node.h>
#include <linux/of.h>
#include <linux/regulator/consumer.h>
#include <linux/slab.h>
#include <linux/clk.h>
#include <linux/pm_runtime.h>
#include <linux/string.h>
#include "xring/power_mgr/xring_venc_power_base.h"
#include "xring/power_mgr/xring_venc_power_manager.h"
#include "xring/xring_venc_dev.h"
#include "common/vcx_vcmd_priv.h"

#define VENC_DEFAULT_SUSPEND_DELAY_MS   (1)

static enum xring_venc_pd_type xring_venc_get_pd_type(char *pd_name)
{
	enum xring_venc_pd_type pd_type = POWER_TYPE_VENC_MAX;

	if (!strcmp(pd_name, "venc_core"))
		pd_type = POWER_TYPE_VENC_CORE;
	else if (!strcmp(pd_name, "venc_subsys"))
		pd_type = POWER_TYPE_VENC_SUBSYS;
	else if (!strcmp(pd_name, "media2_subsys"))
		pd_type = POWER_TYPE_VENC_MEDIA;
	return pd_type;
}

static int xring_venc_pm_dts_parse(struct xring_venc_power_mgr *pm)
{
	struct device_node *venc_node = NULL;
	const char *power_always_on = NULL;
	const char *power_runtime_enable = NULL;
	const char *str;
	int count = 0;
	int i;

	venc_node = of_find_compatible_node(NULL, NULL, "xring,vpu-enc");
	if (venc_node) {
		count = of_property_count_strings(venc_node, "power-levels-array");
		if (count <= 0 || count > PD_LEVEL_MAX) {
			xring_venc_init_klog(XRING_LOGLVL_ERROR, "No power-levels-array found, count %d\n", count);
			return -ENODATA;
		}

		for (i = 0; i < count; i++) {
			if (of_property_read_string_index(venc_node, "power-levels-array", i, &str)) {
				xring_venc_init_klog(XRING_LOGLVL_ERROR, "failed to get string power-levels-array\n");
				return -EINVAL;
			}
			strncpy(pm->power[i].rg_name, str, sizeof(pm->power[i].rg_name) - 1);
			pm->power[i].rg_name[sizeof(pm->power[i].rg_name) - 1] = '\0';
			pm->power[i].pd_type = xring_venc_get_pd_type((char *)str);
			pm->power[i].rg = devm_regulator_get(pm->dev, pm->power[i].rg_name);
			if (IS_ERR_OR_NULL(pm->power[i].rg)) {
				xring_venc_init_klog(XRING_LOGLVL_ERROR, "failed to get %s regulator!\n",
						pm->power[i].rg_name);
				return -EFAULT;
			}
			atomic_set(&pm->power[i].power_count, 0);
			xring_venc_init_klog(XRING_LOGLVL_INFO, "power[%d]: %s, type %d\n",
					i, pm->power[i].rg_name, pm->power[i].pd_type);
		}

		if (of_property_read_string(venc_node, "power-runtime-enable", &power_runtime_enable)) {
			xring_venc_init_klog(XRING_LOGLVL_ERROR, "failed to get string power-runtime-enable\n");
		} else {
			if (!strcmp(power_runtime_enable, "enable"))
				pm->runtime.enable = true;
			else if (!strcmp(power_runtime_enable, "disable"))
				pm->runtime.enable = false;
			else
				xring_venc_init_klog(XRING_LOGLVL_ERROR, "power_runtime_enable invalid!\n");
		}

		if (of_property_read_string(venc_node, "power-always-on", &power_always_on)) {
			xring_venc_init_klog(XRING_LOGLVL_ERROR, "failed to get string power-always-on\n");
		} else {
			if (!strcmp(power_always_on, "enable"))
				pm->always_on = 1;
			else if (!strcmp(power_always_on, "disable"))
				pm->always_on = 0;
			else
				xring_venc_init_klog(XRING_LOGLVL_ERROR, "power-always-on invalid!\n");
		}
	}	else {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "xring,vpu-enc node is invalid");
		return -EINVAL;
	}
	xring_venc_init_klog(XRING_LOGLVL_INFO, "probe always_on[%d]!\n", pm->always_on);
	return 0;
}

struct xring_venc_power_mgr *xring_venc_power_mgr_init(struct platform_device *pdev)
{
	int ret = 0;
	struct xring_venc_power_mgr *pm = NULL;
	int i = 0;

	if (!pdev) {
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "dev is NULL, invalid para!\n");
		return NULL;
	}

	pm = kzalloc(sizeof(struct xring_venc_power_mgr), GFP_KERNEL);
	if (!pm) {
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "pm kzalloc failed!\n");
		return NULL;
	}

	// Initialize pm param info
	pm->dev = &pdev->dev;
	pm->sr_status = POWER_IS_NONSR;
	pm->always_on = 0;
	pm->runtime.enable = false;
	pm->in_abort = 0;

	ret = xring_venc_pm_dts_parse(pm);
	if (ret) {
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "venc pm dts parse failed:%d\n", ret);
		goto err;
	}

	pm->smmu = xring_venc_smmu_dts_parse();
	if (!pm->smmu) {
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "venc smmu dts parse failed!\n");
		goto err;
	}

	pm->clk_info = xring_venc_clk_dts_parse(pm->dev);
	if (!pm->clk_info) {
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "venc clk dts parse failed!\n");
		goto err;
	}

	if (pm->runtime.enable) {
		ret = xring_venc_pm_runtime_init(pdev, pm);
		if (ret) {
			xring_venc_pm_klog(XRING_LOGLVL_ERROR, "venc pm runtime init failed!\n");
			goto err;
		}
	}

	mutex_init(&pm->pm_lock);
	return pm;
err:
	kfree(pm);
	return NULL;
}

void xring_venc_power_mgr_deinit(struct xring_venc_power_mgr *pm)
{
	if (!pm) {
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "input para is NULL!\n");
		return;
	}

	/*
	 * must be poweroff after rmmod. process abnormal power state(on),
	 * force power off if power is on.
	 */
	mutex_lock(&pm->pm_lock);
	xring_venc_force_power_off(pm, PD_LEVEL_0);
	xring_venc_force_power_off(pm, PD_LEVEL_1);

	if (!pm->clk_info) {
		kfree(pm->clk_info);
		pm->clk_info = NULL;
	}
	if (!pm->smmu) {
		kfree(pm->smmu);
		pm->smmu = NULL;
	}
	pm->qos.axi_vaddr = NULL;
	mutex_unlock(&pm->pm_lock);

	mutex_destroy(&pm->pm_lock);
	mutex_destroy(&pm->runtime.rpm_lock);
	kfree(pm);
}

int xring_venc_runtime_power_get(struct xring_venc_power_mgr *pm)
{
	int ret = 0;
	struct device *dev = pm->dev;

	if (!pm->runtime.enable) {
		xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "Not support runtime power control\n");
		return ret;
	}

	mutex_lock(&pm->runtime.rpm_lock);
	xring_venc_pm_klog(XRING_LOGLVL_DEBUG,
			"[venc-rpm-get] start runtime_status %d, level-0 power_count %d, runtime idled %d\n",
			dev->power.runtime_status,
			atomic_read(&pm->power[PD_LEVEL_0].power_count),
			pm->runtime.idled);
	if (pm->runtime.idled) {
		ret = pm_runtime_get_sync(dev);
		if (ret < 0) {
			xring_venc_pm_klog(XRING_LOGLVL_ERROR,
					"ERROR, returned %d, usage_count %d, runtime_status %d, level-0 power_count %d\n",
					ret, atomic_read(&dev->power.usage_count),
					dev->power.runtime_status,
					atomic_read(&pm->power[PD_LEVEL_0].power_count));
			mutex_unlock(&pm->runtime.rpm_lock);
			return ret;
		}
		xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "returned %d, usage_count %d, runtime_status %d",
				ret, atomic_read(&dev->power.usage_count), dev->power.runtime_status);

		pm->runtime.idled = false;
	}

	xring_venc_pm_klog(XRING_LOGLVL_DEBUG,
			"[venc-rpm-get] end runtime_status %d, level-0 power_count %d, runtime idled %d\n",
			dev->power.runtime_status,
			atomic_read(&pm->power[PD_LEVEL_0].power_count),
			pm->runtime.idled);
	mutex_unlock(&pm->runtime.rpm_lock);
	return ret;
}

int xring_venc_runtime_power_get_noresume(struct xring_venc_power_mgr *pm)
{
	struct device *dev = pm->dev;

	if (!pm->runtime.enable) {
		xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "Not support runtime power control\n");
		return 0;
	}

	mutex_lock(&pm->runtime.rpm_lock);
	xring_venc_pm_klog(XRING_LOGLVL_DEBUG,
			"[venc-rpm-get-noresume] start runtime_status %d, level-0 power_count %d, runtime idled %d\n",
			dev->power.runtime_status,
			atomic_read(&pm->power[PD_LEVEL_0].power_count),
			pm->runtime.idled);

	if (pm->runtime.idled) {
		if (!atomic_read(&pm->power[PD_LEVEL_0].power_count)) {
			xring_venc_pm_klog(XRING_LOGLVL_ERROR,
					"ERROR, usage_count %d, runtime_status %d, level-0 power_count %d\n",
					atomic_read(&dev->power.usage_count),
					dev->power.runtime_status,
					atomic_read(&pm->power[PD_LEVEL_0].power_count));
			mutex_unlock(&pm->runtime.rpm_lock);
			return -EFAULT;
		}
		pm_runtime_get_noresume(dev);
		xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "usage_count %d, runtime_status %d",
				atomic_read(&dev->power.usage_count), dev->power.runtime_status);

		pm->runtime.idled = false;
	}

	xring_venc_pm_klog(XRING_LOGLVL_DEBUG,
			"[venc-rpm-get-noresume] end runtime_status %d, level-0 power_count %d, runtime idled %d\n",
			dev->power.runtime_status,
			atomic_read(&pm->power[PD_LEVEL_0].power_count),
			pm->runtime.idled);
	mutex_unlock(&pm->runtime.rpm_lock);
	return 0;
}

static inline struct xring_venc_power_mgr *xring_vcmd_get_powermgr(vcmd_mgr_t *vcmd_mgr)
{
	struct xring_venc_dev *enc_dev = NULL;

	if (!vcmd_mgr) {
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "vcmd_mgr is NULL!\n");
		return NULL;
	}

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (enc_dev == NULL) {
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return NULL;
	}
	return enc_dev->pm;
}

void xring_venc_runtime_power_put(vcmd_mgr_t *vcmd_mgr)
{
	int ret;
	struct xring_venc_pm_runtime *runtime = NULL;
	struct xring_venc_power_mgr *pm = NULL;

	if (!vcmd_mgr) {
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "invalid vcmd mgr:%p\n", vcmd_mgr);
		return;
	}

	pm = xring_vcmd_get_powermgr(vcmd_mgr);
	if (!pm) {
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "pm get is NULL\n");
		return;
	}
	if (!pm->runtime.enable) {
		xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "Not support runtime power control\n");
		return;
	}

	runtime = &pm->runtime;
	mutex_lock(&runtime->rpm_lock);
	xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "[venc-rpm-put] start, runtime->idled %d\n", runtime->idled);
	if (!runtime->idled && xring_venc_runtime_context_idled(vcmd_mgr)) {
		xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "runtime put, runtime_status %d, usage_count %d\n",
			pm->dev->power.runtime_status,
			atomic_read(&pm->dev->power.usage_count));

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
		pm_runtime_mark_last_busy(pm->dev);
#endif
		ret = pm_runtime_put_autosuspend(pm->dev);
		if (ret < 0) {
			if (ret == -EINPROGRESS) {
				xring_venc_pm_klog(XRING_LOGLVL_WARNING,
					"Currently suspending, no further processing is required, ret %d, usage_count %d, runtime_status %d\n",
					ret, atomic_read(&pm->dev->power.usage_count),
					pm->dev->power.runtime_status);
			} else {
				xring_venc_pm_klog(XRING_LOGLVL_ERROR,
						"ERROR: ret %d, usage_count %d, runtime_status %d\n",
						ret, atomic_read(&pm->dev->power.usage_count),
						pm->dev->power.runtime_status);
			}
		} else {
			xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "returned %d, usage_count %d, runtime_status %d",
				ret, atomic_read(&pm->dev->power.usage_count),
				pm->dev->power.runtime_status);
		}
		runtime->idled = true;
	}

	xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "[venc-rpm-put] end, runtime->idled %d\n", runtime->idled);
	mutex_unlock(&runtime->rpm_lock);
}

int xring_venc_inst_power_get(struct xring_venc_power_mgr *pm)
{
	int ret;
	unsigned long flags;
	enum xring_venc_pm_sr_status sr_status;

	if (!pm) {
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "invalid param:%p\n", pm);
		return -EINVAL;
	}

	mutex_lock(&pm->pm_lock);
	xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "[venc-inst-power-get] start\n");
	ret = xring_venc_power_on(pm, PD_LEVEL_1);
	if (ret)
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "Failed to power on for level-1: %d\n", ret);

	if (!pm->runtime.enable) {
		ret = xring_venc_power_on(pm, PD_LEVEL_0);
		if (ret)
			xring_venc_pm_klog(XRING_LOGLVL_ERROR, "Failed to power on for level-0: %d\n", ret);
	}
	xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "[venc-inst-power-get] end\n");
	mutex_unlock(&pm->pm_lock);
	return ret;
}

void xring_venc_inst_power_put(struct xring_venc_power_mgr *pm)
{
	if (!pm) {
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "invalid param:%p\n", pm);
		return;
	}

	mutex_lock(&pm->pm_lock);
	xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "[venc-inst-power-put] start\n");
	if (!pm->runtime.enable)
		xring_venc_power_off(pm, PD_LEVEL_0);

	xring_venc_power_off(pm, PD_LEVEL_1);
	xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "[venc-inst-power-put] end\n");
	mutex_unlock(&pm->pm_lock);
}

int xring_venc_probe_power_get(struct xring_venc_power_mgr *pm)
{
	int ret;

	if (!pm) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "invalid param:%p\n", pm);
		return -EINVAL;
	}

	mutex_lock(&pm->pm_lock);
	ret = xring_venc_power_on(pm, PD_LEVEL_1);
	if (ret) {
		mutex_unlock(&pm->pm_lock);
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "Failed to power on for level-1: %d\n", ret);
		return ret;
	}

	ret = xring_venc_power_on(pm, PD_LEVEL_0);
	if (ret) {
		mutex_unlock(&pm->pm_lock);
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "Failed to power on for level-0: %d\n", ret);
		return ret;
	}
	mutex_unlock(&pm->pm_lock);
	return ret;
}

void xring_venc_probe_power_put(struct xring_venc_power_mgr *pm)
{
	int ret = 0;

	if (!pm) {
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "invalid param:%p\n", pm);
		return;
	}
	if (pm->always_on) {
		xring_venc_pm_klog(XRING_LOGLVL_INFO, "venc power always on\n");
		return;
	}

	mutex_lock(&pm->pm_lock);
	while (atomic_read(&pm->power[PD_LEVEL_0].power_count) > 0) {
		ret = xring_venc_power_off(pm, PD_LEVEL_0);
		if (ret < 0) {
			xring_venc_pm_klog(XRING_LOGLVL_ERROR, "Fail to power off for level-0, ret %d!\n", ret);
			break;
		}
	}
	while (atomic_read(&pm->power[PD_LEVEL_1].power_count) > 0) {
		ret = xring_venc_power_off(pm, PD_LEVEL_1);
		if (ret < 0) {
			xring_venc_pm_klog(XRING_LOGLVL_ERROR, "Fail to power off for level-1, ret %d!\n", ret);
			break;
		}
	}
	mutex_unlock(&pm->pm_lock);
}

int xring_venc_pm_runtime_init(struct platform_device *pdev, struct xring_venc_power_mgr *pm)
{
	int ret = 0;

	pm_runtime_set_autosuspend_delay(&pdev->dev, VENC_DEFAULT_SUSPEND_DELAY_MS); // 1 ms
	pm_runtime_use_autosuspend(&pdev->dev);
	pm_runtime_enable(&pdev->dev);
	pm->runtime.idled = true;
	mutex_init(&pm->runtime.rpm_lock);

	if (!pm_runtime_enabled(&pdev->dev)) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "pm_runtime not enabled\n");
		ret = -EINVAL;
	} else if (atomic_read(&pdev->dev.power.usage_count)) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "venc runtime usage count unexpectedly non zero %d\n",
				atomic_read(&pdev->dev.power.usage_count));
		ret = -EINVAL;
	}
	return ret;
}

void xring_venc_pm_runtime_deinit(struct platform_device *pdev)
{
	if (atomic_read(&pdev->dev.power.usage_count)) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "venc runtime usage count unexpectedly non zero %d\n",
				atomic_read(&pdev->dev.power.usage_count));
		/* Ensure that runtime usage count is 0 before rpm disable */
		pm_runtime_put_sync_suspend(&pdev->dev);
	}

	pm_runtime_disable(&pdev->dev);
}

int xring_venc_pm_system_suspend(struct device *dev)
{
	int ret = 0, i;
	unsigned long flags;
	struct xring_venc_dev *enc_dev = NULL;
	struct xring_venc_power_mgr *pm = NULL;

	enc_dev = dev_get_drvdata(dev);
	if (!enc_dev) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "invalid enc_dev:%p\n", enc_dev);
		return -EINVAL;
	}
	pm = enc_dev->pm;
	xring_venc_pm_klog(XRING_LOGLVL_WARNING, "system suspend enter!\n");

	mutex_lock(&pm->pm_lock);
	pm->sr_status = POWER_IS_SUSPENDING;
	mutex_unlock(&pm->pm_lock);

	ret = vcmd_pm_suspend(enc_dev->priv_data);

	mutex_lock(&pm->pm_lock);
	if (atomic_read(&pm->power[PD_LEVEL_0].power_count))
		xring_venc_force_power_off(pm, PD_LEVEL_0);

	if (atomic_read(&pm->power[PD_LEVEL_1].power_count))
		xring_venc_force_power_off(pm, PD_LEVEL_1);

	pm->sr_status = POWER_IS_SUSPENDED;
	mutex_unlock(&pm->pm_lock);

	xring_venc_pm_klog(XRING_LOGLVL_WARNING, "system suspend done!\n");
	return ret;
}

int xring_venc_pm_system_resume(struct device *dev)
{
	struct xring_venc_dev *enc_dev = NULL;
	struct xring_venc_power_mgr *pm = NULL;
	int ret = 0;
	unsigned long flags;

	enc_dev = dev_get_drvdata(dev);
	if (!enc_dev) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "invalid enc_dev:%p\n", enc_dev);
		return -EINVAL;
	}
	pm = enc_dev->pm;
	xring_venc_pm_klog(XRING_LOGLVL_WARNING, "system resume enter!\n");

	/* SR resume power up */
	mutex_lock(&pm->pm_lock);
	/* if power count is non-zero before pm_suspend, then force power on to recover state */
	if (atomic_read(&pm->power[PD_LEVEL_1].power_count) > 0) {
		ret = xring_venc_force_power_on(pm, PD_LEVEL_1);
		if (ret) {
			mutex_unlock(&pm->pm_lock);
			xring_venc_pm_klog(XRING_LOGLVL_ERROR, "SR resume level-1 power on failed!\n");
			return ret;
		}
	}
	if (atomic_read(&pm->power[PD_LEVEL_0].power_count) > 0) {
		ret = xring_venc_force_power_on(pm, PD_LEVEL_0);
		if (ret) {
			mutex_unlock(&pm->pm_lock);
			xring_venc_pm_klog(XRING_LOGLVL_ERROR, "SR resume level-0 power on failed!\n");
			return ret;
		}
	}

	pm->sr_status = POWER_IS_NONSR;
	mutex_unlock(&pm->pm_lock);

	ret = vcmd_pm_resume(enc_dev->priv_data);
	if (ret)
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "Failed to resume vcmd, ret %d!\n", ret);

	xring_venc_pm_klog(XRING_LOGLVL_WARNING, "system resume done!\n");
	return ret;
}

int xring_venc_pm_runtime_suspend(struct device *dev)
{
	struct xring_venc_power_mgr *pm = NULL;
	struct xring_venc_dev *enc_dev = NULL;

	enc_dev = dev_get_drvdata(dev);
	if (!enc_dev) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "invalid enc_dev:%p\n", enc_dev);
		return -EINVAL;
	}
	pm = enc_dev->pm;

	xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "venc runtime suspend start!\n");

	mutex_lock(&pm->pm_lock);
	if (pm->always_on) {
		xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "Always on enable, keep powered on\n");
		mutex_unlock(&pm->pm_lock);
		return 0;
	}

	if (atomic_read(&dev->power.usage_count) > 0 ||
			dev->power.runtime_status != RPM_SUSPENDING ||
			pm->in_abort) {
		xring_venc_pm_klog(XRING_LOGLVL_INFO,
				"abort suspending! usage_count %d, runtime_status %d, in_abort %d\n",
				atomic_read(&dev->power.usage_count),
				dev->power.runtime_status,
				pm->in_abort);
		mutex_unlock(&pm->pm_lock);
		return -EBUSY;
	}
	xring_venc_power_off(pm, PD_LEVEL_0);
	mutex_unlock(&pm->pm_lock);
	xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "venc runtime suspend done!\n");
	return 0;
}

int xring_venc_pm_runtime_resume(struct device *dev)
{
	int ret = 0;
	struct xring_venc_power_mgr *pm = NULL;
	struct xring_venc_dev *enc_dev = NULL;

	enc_dev = dev_get_drvdata(dev);
	if (!enc_dev) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "invalid enc_dev:%p\n", enc_dev);
		return -EINVAL;
	}

	xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "venc runtime resume start!\n");

	pm = enc_dev->pm;
	mutex_lock(&pm->pm_lock);
	if (pm->always_on && atomic_read(&pm->power[PD_LEVEL_0].power_count)) {
		xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "Always on enable, keep powered on\n");
		mutex_unlock(&pm->pm_lock);
		return 0;
	}

	if (atomic_read(&pm->power[PD_LEVEL_0].power_count) != 0 ||
			atomic_read(&pm->power[PD_LEVEL_1].power_count) <= 0) {
		xring_venc_pm_klog(XRING_LOGLVL_INFO,
				"abort resuming! usage_count %d, runtime_status %d, LEVEL_0 power_count %d, LEVEL_1 power_count %d\n",
				atomic_read(&dev->power.usage_count), dev->power.runtime_status,
				atomic_read(&pm->power[PD_LEVEL_0].power_count),
				atomic_read(&pm->power[PD_LEVEL_1].power_count));
		mutex_unlock(&pm->pm_lock);
		return 0;
	}

	ret = xring_venc_power_on(pm, PD_LEVEL_0);
	if (ret) {
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "level-0 power_on failed: %d!\n", ret);
		mutex_unlock(&pm->pm_lock);
		return ret;
	}
	mutex_unlock(&pm->pm_lock);
	xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "venc runtime resume done!\n");
	return 0;
}

/**
 * @brief reset for xring venc
 */
int xring_venc_reset(struct device *dev)
{
	int ret = 0;
	struct xring_venc_power_mgr *pm = NULL;
	struct xring_venc_dev *enc_dev = NULL;

	enc_dev = dev_get_drvdata(dev);
	if (!enc_dev) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "invalid enc_dev:%p\n", enc_dev);
		return -EINVAL;
	}
	xring_venc_klog(XRING_LOGLVL_WARNING, "venc reset start\n");

	pm = enc_dev->pm;
	if (xring_venc_power_is_desired(pm)) {
		xring_venc_force_power_off(enc_dev->pm, PD_LEVEL_0);
		xring_venc_force_power_off(enc_dev->pm, PD_LEVEL_1);

		ret = xring_venc_force_power_on(pm, PD_LEVEL_1);
		if (ret) {
			xring_venc_pm_klog(XRING_LOGLVL_ERROR, "Failed to power on for level-1, ret %d\n", ret);
			return ret;
		}

		ret = xring_venc_force_power_on(pm, PD_LEVEL_0);
		if (ret) {
			xring_venc_pm_klog(XRING_LOGLVL_ERROR, "Failed to power on for level-0, ret %d\n", ret);
			return ret;
		}
		xring_venc_klog(XRING_LOGLVL_WARNING,
			"venc reset finish, level-1 power count: %d, level-0 power count: %d\n",
			atomic_read(&pm->power[PD_LEVEL_1].power_count),
			atomic_read(&pm->power[PD_LEVEL_0].power_count));
	} else
		xring_venc_klog(XRING_LOGLVL_WARNING, "level-0 has been powered off, no need to reset\n");

	return ret;
}

const struct dev_pm_ops xring_venc_dev_pm_ops = {
	SET_RUNTIME_PM_OPS(xring_venc_pm_runtime_suspend, xring_venc_pm_runtime_resume, NULL)
	SET_SYSTEM_SLEEP_PM_OPS(xring_venc_pm_system_suspend, xring_venc_pm_system_resume)
};

struct xring_venc_pm_ops xring_venc_helper_pm_ops = {
	.pm_init = xring_venc_power_mgr_init,
	.pm_deinit = xring_venc_power_mgr_deinit,
	.pm_inst_get = xring_venc_inst_power_get,
	.pm_inst_put = xring_venc_inst_power_put,
	.pm_probe_get = xring_venc_probe_power_get,
	.pm_probe_put = xring_venc_probe_power_put,
	.pm_runtime_init = xring_venc_pm_runtime_init,
	.pm_runtime_deinit = xring_venc_pm_runtime_deinit,
	.pm_runtime_get = xring_venc_runtime_power_get,
	.pm_runtime_get_noresume = xring_venc_runtime_power_get_noresume,
	.pm_runtime_put = xring_venc_runtime_power_put,
	.pm_hw_reset = xring_venc_reset,
	.power_is_desired = xring_venc_power_is_desired,
	.power_is_suspending = xring_venc_power_is_suspending,
};
