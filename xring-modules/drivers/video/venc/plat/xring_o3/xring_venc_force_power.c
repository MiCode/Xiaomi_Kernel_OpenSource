// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#include <linux/iommu.h>
#include <soc/xring/xring_smmu_wrapper.h>
#include <linux/regulator/consumer.h>
#include "plat/include/xring_venc_platform_wrapper.h"
#include "xring/xring_venc_log.h"

struct regulator *media2_rg;
struct regulator *venc_rg;

static int xring_venc_power_on(struct device *dev)
{
	int ret = 0;

	media2_rg = devm_regulator_get(dev, "media2_subsys");
	if (IS_ERR(media2_rg)) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "Failed devm regulator get meida2: %ld\n", PTR_ERR(media2_rg));
		return -1;
	}
	venc_rg = devm_regulator_get(dev, "venc_subsys");
	if (IS_ERR(venc_rg)) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "Failed devm regulator get venc: %ld\n", PTR_ERR(venc_rg));
		return -1;
	}
	ret = regulator_enable(media2_rg);
	if (ret) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "Failed regulator enable media2_subsys: %d\n", ret);
		WARN_ON(ret);
		return ret;
	}

	xring_venc_smmu_per_sid_set(0, 5, 0, 5, 1);

	ret = regulator_enable(venc_rg);
	if (ret) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "Failed regulator enable venc_subsys: %d\n", ret);
		WARN_ON(ret);
		return ret;
	}

	ret = xring_smmu_tbu_bypass(dev, "venc_smmu_tbu_bypass", XRING_SMMU_TBU_BYPASS_DISABLE);
	if (ret) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "Failed disable smmu tbu bypass: %d\n", ret);
		WARN_ON(ret);
		return ret;
	}

	ret = xring_venc_smmu_tcu_power_on(dev);
	if (ret) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "Failed enable smmu tcu: %d\n", ret);
		WARN_ON(ret);
		return ret;
	}

	ret = xring_venc_smmu_tbu_power_on(dev, "venc_smmu_tbu");

	if (ret) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "[%s]%d Failed disable smmu tbu: %d\n",
			__func__, __LINE__, ret);
		WARN_ON(ret);
		return ret;
	}

	return ret;
}

static int xring_venc_power_off(struct device *dev)
{
	int ret = 0;

	ret = xring_venc_smmu_tbu_power_off(dev, "venc_smmu_tbu");
	if (ret) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "[%s]%d Failed disable smmu tbu: %d\n",
			__func__, __LINE__, ret);
		WARN_ON(ret);
		return ret;
	}

	ret = xring_venc_smmu_tcu_power_off(dev);
	if (ret) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "Failed disable smmu tcu: %d\n", ret);
		WARN_ON(ret);
		return ret;
	}

	if (regulator_is_enabled(venc_rg)) {
		xring_venc_klog(XRING_LOGLVL_INFO, "power off venc_rg\n");
		ret = regulator_disable(venc_rg);
		if (ret) {
			xring_venc_klog(XRING_LOGLVL_ERROR, "Failed regulator disable venc_subsys: %d\n", ret);
			WARN_ON(ret);
			return ret;
		}
	}

	if (regulator_is_enabled(media2_rg)) {
		xring_venc_klog(XRING_LOGLVL_INFO, "power off media2_subsys\n");
		ret = regulator_disable(media2_rg);
		if (ret) {
			xring_venc_klog(XRING_LOGLVL_ERROR, "Failed regulator disable media2_subsys: %d\n", ret);
			WARN_ON(ret);
			return ret;
		}
	}

	xring_venc_klog(XRING_LOGLVL_INFO, "power off succ: %d\n", ret);
	return ret;
}

struct xring_venc_force_power_ops xring_venc_force_power_ops = {
	.power_on = xring_venc_power_on,
	.power_off = xring_venc_power_off,
};
