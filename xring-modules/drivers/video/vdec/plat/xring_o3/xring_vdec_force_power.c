// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#include <linux/iommu.h>
#include <soc/xring/xring_smmu_wrapper.h>
#include <linux/regulator/consumer.h>
#include "plat/include/xring_vdec_platform_wrapper.h"
#include "xring/xring_vdec_log.h"

#define VDEC_VM_SEL    0
#define VDEC_SID       38
#define VDEC_SID_DRM   0
#define VDEC_SSID      38
#define VDEC_SSIDV     1

struct regulator *media1_rg;
struct regulator *vdec_rg;

static int xring_vdec_power_on_base(struct device *dev)
{
	int ret = 0;
	int retry_cnt = 3;

	media1_rg = devm_regulator_get(dev, "media1_subsys");
	if (IS_ERR(media1_rg)) {
		xring_vdec_klog(XRING_LOGLVL_ERROR, "Failed devm regulator get vdec: %ld\n", PTR_ERR(media1_rg));
		return -EINVAL;
	}
	vdec_rg = devm_regulator_get(dev, "vdec_subsys");
	if (IS_ERR(vdec_rg)) {
		xring_vdec_klog(XRING_LOGLVL_ERROR, "Failed devm regulator get vdec: %ld\n", PTR_ERR(vdec_rg));
		return -EINVAL;
	}
retry_media1_rg:
	ret = regulator_enable(media1_rg);
	if (ret) {
		xring_vdec_klog(XRING_LOGLVL_ERROR, "Failed regulator enable media2_subsys: %d\n", ret);
		if (retry_cnt--) {
			xring_vdec_klog(XRING_LOGLVL_ERROR, "Retry enable media1_subsys\n");
			goto retry_media1_rg;
		}
		BUG_ON(ret);
		return ret;
	}

	xring_vdec_smmu_per_sid_set(VDEC_VM_SEL, VDEC_SID, VDEC_SID_DRM, VDEC_SSID, VDEC_SSIDV);
	retry_cnt = 3;
retry_vdec_rg:
	ret = regulator_enable(vdec_rg);
	if (ret) {
		xring_vdec_klog(XRING_LOGLVL_ERROR, "Failed regulator enable vdec_subsys: %d\n", ret);
		if (retry_cnt--) {
			xring_vdec_klog(XRING_LOGLVL_ERROR, "Retry enable vdec_subsys\n");
			goto retry_vdec_rg;
		}
		BUG_ON(ret);
		return ret;
	}

#ifndef CONFIG_XRING_BYPASS_SMMU
	ret = xring_smmu_tbu_bypass(dev, "vdec_smmu_tbu_bypass", XRING_SMMU_TBU_BYPASS_DISABLE);
	if (ret) {
		xring_vdec_klog(XRING_LOGLVL_ERROR, "Failed disable smmu tbu bypass: %d\n", ret);
		goto TCU_FAIL;
	}

	ret = xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_ON);
	if (ret) {
		xring_vdec_klog(XRING_LOGLVL_ERROR, "Failed enable smmu tcu: %d\n", ret);
		WARN_ON(ret);
		goto TCU_FAIL;
	}

	ret = xring_smmu_tbu_ctrl(dev, "vdec_smmu_tbu", XRING_SMMU_TBU_POWER_ON);
	if (ret) {
		xring_vdec_klog(XRING_LOGLVL_ERROR, "Failed enable smmu tbu: %d\n", ret);
		WARN_ON(ret);
		goto TBU_FAIL;
	}
#else
	ret = xring_smmu_tbu_bypass(dev, "vdec_smmu_tbu_bypass", XRING_SMMU_TBU_BYPASS_ENABLE);
	if (ret) {
		xring_vdec_klog(XRING_LOGLVL_ERROR, "Failed enable smmu tbu bypass: %d\n", ret);
		WARN_ON(ret);
		return ret;
	}
#endif
	return 0;
TBU_FAIL:
	if (xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_OFF))
		xring_vdec_klog(XRING_LOGLVL_ERROR, "Failed disable smmu tcu\n");
TCU_FAIL:
	if (regulator_disable(vdec_rg))
		xring_vdec_klog(XRING_LOGLVL_ERROR, "Failed disable vdec_subsys\n");
	if (regulator_disable(media1_rg))
		xring_vdec_klog(XRING_LOGLVL_ERROR, "Failed disable media1_subsys\n");
	return ret;
}

static int xring_vdec_power_off_o3(struct device *dev)
{
	int ret;

#ifndef CONFIG_XRING_BYPASS_SMMU
	if (!regulator_is_enabled(vdec_rg)) {
		xring_vdec_klog(XRING_LOGLVL_ERROR, "vdec_rg regulator is not enabled\n");
		return -EFAULT;
	}

	ret = xring_smmu_tbu_ctrl(dev, "vdec_smmu_tbu", XRING_SMMU_TBU_POWER_OFF);
	if (ret) {
		xring_vdec_klog(XRING_LOGLVL_INFO, "Failed disable smmu tbu: %d\n", ret);
		WARN_ON(ret);
		return ret;
	}

	if (!regulator_is_enabled(media1_rg)) {
		xring_vdec_klog(XRING_LOGLVL_ERROR, "media1_rg regulator is not enabled\n");
		return -EFAULT;
	}

	ret = xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_OFF);
	if (ret) {
		xring_vdec_klog(XRING_LOGLVL_INFO, "Failed disable smmu tcu: %d\n", ret);
		WARN_ON(ret);
		return ret;
	}
#endif

	if (regulator_is_enabled(vdec_rg)) {
		xring_vdec_klog(XRING_LOGLVL_INFO, "regulator disable vdec_subsys\n");
		ret = regulator_disable(vdec_rg);
		if (ret) {
			xring_vdec_klog(XRING_LOGLVL_INFO, "Failed regulator disable vdec_subsys: %d\n", ret);
			WARN_ON(ret);
			return ret;
		}
	}

	if (regulator_is_enabled(media1_rg)) {
		xring_vdec_klog(XRING_LOGLVL_INFO, "regulator disable media1_subsys\n");
		ret = regulator_disable(media1_rg);
		if (ret) {
			xring_vdec_klog(XRING_LOGLVL_INFO, "Failed regulator disable media1_subsys: %d\n", ret);
			WARN_ON(ret);
			return ret;
		}
	}

	xring_vdec_klog(XRING_LOGLVL_INFO, "power off succ: %d\n", ret);
	return ret;
}

static int xring_vdec_power_on(struct device *dev)
{
	int ret = 0;

	if (!dev)
		return -EINVAL;

	ret = xring_vdec_power_on_base(dev);

	return ret;
}

static int xring_vdec_power_off(struct device *dev)
{
	int ret = 0;

	if (!dev)
		return -EINVAL;

	ret = xring_vdec_power_off_o3(dev);

	return ret;
}

struct xring_vdec_force_power_ops xring_vdec_force_power_ops = {
	.power_on = xring_vdec_power_on,
	.power_off = xring_vdec_power_off,
};
