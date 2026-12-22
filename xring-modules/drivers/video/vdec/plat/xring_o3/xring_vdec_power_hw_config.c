// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#include <linux/err.h>
#include <linux/node.h>
#include <linux/of.h>
#include <linux/slab.h>
#include <linux/clk-provider.h>
#include <linux/clk.h>
#include <linux/string.h>
#include <soc/xring/xr-clk-provider.h>
#include <soc/xring/xring_smmu_wrapper.h>
#include "plat/include/xring_vdec_platform_wrapper.h"
#include "xring/xring_vdec_log.h"
#include "xring/xring_vdec_trace.h"

#define VDEC_SID_DRM 0
#define VDEC_SSIDV 1

/*
 * current smmu interface is not complete yet and is currently used for debugging.
 * It will be read from dts later.
 */
#define VDEC_SID_BASE 0xD1D04050
#define VDEC_SSID_BASE 0xD1D08000
#define VDEC_SSIDV_BASE 0xD1D08018
#define VDEC_SID_SIZE 48
#define VDEC_SSID_SIZE 24
#define VDEC_SSIDV_SIZE 24

struct xring_vdec_power_clock *xring_vdec_clk_dts_parse(struct device *dev)
{
	int ret = 0;
	u32 work_rate = 0;
	u32 default_rate = 0;
	u32 low_temp_rate = 0;
	const char *name = NULL;
	struct xring_vdec_power_clock *clk_info = NULL;
	struct device_node *vdec_node = NULL;

	clk_info = kzalloc(sizeof(struct xring_vdec_power_clock), GFP_KERNEL);
	if (!clk_info) {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "clk_info kzalloc failed!\n");
		return NULL;
	}

	vdec_node = of_find_compatible_node(NULL, NULL, "xring,vpu-dec");
	if (vdec_node) {
		ret = of_property_read_string(vdec_node, "clock-names", &name);
		if (!strlen(name)) {
			xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "%s node's clock name is empty, %d\n",
						vdec_node->name, ret);
			goto err;
		}
		ret = strscpy(clk_info->clk_name, name, strlen(name) + 1);
		if (ret < 0) {
			xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "strscpy failed, ret: %d\n", ret);
			goto err;
		}

		ret = of_property_read_u32(vdec_node, "work-rate", &work_rate);
		if (!work_rate) {
			xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "%s node work_rate[%d] is empty, %d\n",
						vdec_node->name, work_rate, ret);
			goto err;
		}
		ret = of_property_read_u32(vdec_node, "default-rate", &default_rate);
		if (!default_rate) {
			xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "%s node default_rate[%d] is empty, %d\n",
						vdec_node->name, default_rate, ret);
			goto err;
		}
		ret = of_property_read_u32(vdec_node, "low-temp-rate", &low_temp_rate);
		if (!low_temp_rate) {
			xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "%s node low_temp_rate[%d] is empty, %d\n",
						vdec_node->name, low_temp_rate, ret);
			goto err;
		}
	}

	clk_info->clk = devm_clk_get(dev, clk_info->clk_name);
	if (IS_ERR_OR_NULL(clk_info->clk)) {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "failed to get %s\n", clk_info->clk_name);
		goto err;
	}

	clk_info->work_rate = work_rate;
	clk_info->default_rate = default_rate;
	clk_info->low_temp_rate = low_temp_rate;

	xring_vdec_init_klog(XRING_LOGLVL_DEBUG,
		"name: %s, work-rate: %d, default-rate: %d, low_temp_rate %d\n",
		clk_info->clk_name,
		work_rate,
		default_rate,
		low_temp_rate);
	return clk_info;

err:
	kfree(clk_info);
	return NULL;
}

int xring_vdec_clk_enable(struct clk *clk)
{
	int ret = 0;

	if (!clk) {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "invalid parameter, clk is NULL!\n");
		return -EINVAL;
	}

	ret = clk_prepare_enable(clk);
	if (ret) {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "Failed to enable clk! ret %d\n", ret);
		return ret;
	}
	xring_vdec_pm_klog(XRING_LOGLVL_DEBUG, "clk enable success\n");
	return ret;
}

void xring_vdec_clk_disable(struct clk *clk)
{
	if (!clk) {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "invalid parameter, clk is NULL!\n");
		return;
	}

	clk_disable_unprepare(clk);
	xring_vdec_pm_klog(XRING_LOGLVL_DEBUG, "disable clk\n");
}

u32 xring_vdec_clk_adjust_rate(struct XRingDecFreq *freq, u32 cur_rate, u32 max_rate)
{
	return cur_rate;
}

void xring_vdec_clk_rate_config(
		struct xring_vdec_power_clock *clk_info, unsigned long rate)
{
	struct clk *clk = NULL;
	int ret = 0;
#if IS_ENABLED(CONFIG_XRING_CLK_MEDIADVFS)
	int low_temp_state = media_dvs_is_low_temperature();
#else
	int low_temp_state = 0;
#endif
	unsigned long todo_rate = rate;

	if (!clk_info) {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "invalid parameter, clk_info is NULL!\n");
		return;
	}

	clk = clk_info->clk;
	if (clk && __clk_is_enabled(clk)) {
		if (low_temp_state && rate > clk_info->low_temp_rate) {
			todo_rate = clk_info->low_temp_rate;
			xring_vdec_pm_klog(XRING_LOGLVL_DEBUG, "clk low temp protection!");
		}
		ret = clk_set_rate(clk, todo_rate);
		if (ret < 0) {
			xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "failed to set clk %s to %lu, err:%d!\n",
					clk_info->clk_name, todo_rate, ret);
		} else {
			// Change the work frequency for the next power-on.
			if (todo_rate != clk_info->default_rate)
				clk_info->work_rate = todo_rate;
			xring_vdec_pm_klog(XRING_LOGLVL_DEBUG, "set rate: %lu Hz\n", todo_rate);
		}
		TRACE_VDEC_CLK(FTRACEMASK_CM, vdec_clk_config_rate, "[dec_o3] clk manager config", clk_get_rate(clk));
		xring_vdec_pm_klog(XRING_LOGLVL_DEBUG, "clk_get_rate: %lu Hz\n", clk_get_rate(clk));
	}
};

void xring_vdec_qos_cfg(struct xring_vdec_power_qos *qos)
{
	/*
	 * After powering on again,
	 * the default values of the vdec flow control-related registers are the correct values,
	 * and the software does not need to configure.
	 */
}

struct xring_vdec_power_smmu *xring_vdec_smmu_dts_parse(void)
{
	const char *tbu_name = NULL;
	struct device_node *vdec_node = NULL;
	struct device_node *vpu_drm_node = NULL;
	struct xring_vdec_power_smmu *smmu = NULL;
	u32 iommus_data[3], iommus_drm_data[3];
	int ret;
	int i;

	smmu = kzalloc(sizeof(struct xring_vdec_power_smmu), GFP_KERNEL);
	if (!smmu) {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "smmu info kzalloc failed!\n");
		return NULL;
	}

	for (i = 0; i < TBU_SID_NAME_LEN; i++) {
		smmu->tbu_name[i] = '\0';
		smmu->sid_name[i] = '\0';
	}
	smmu->sid = SMMU_SID_INVALID;
	smmu->ssid = SMMU_SSID_INVALID;
	smmu->drm_sid = SMMU_DRM_SID_INVALID;
	smmu->drm_ssid = SMMU_DRM_SSID_INVALID;

	vdec_node = of_find_compatible_node(NULL, NULL, "xring,vpu-dec");
	if (vdec_node) {
		ret = of_property_read_string(vdec_node, "tbu", &tbu_name);
		if (!strlen(tbu_name)) {
			xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "%s node's tbu name is empty, %d\n",
					vdec_node->name, ret);
			goto err;
		}
		xring_vdec_pm_klog(XRING_LOGLVL_INFO, "tbu name is %s\n", tbu_name);
		ret = strscpy(smmu->tbu_name, tbu_name, strlen(tbu_name) + 1);
		if (ret < 0) {
			xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "strscpy failed, ret: %d\n", ret);
			goto err;
		}

		/**
		 * O3 currently only supports Android non-DRM SID configuration,
		 * other SID configurations are yet to be implemented
		 */
		ret = of_property_read_u32_array(vdec_node, "iommus", iommus_data, ARRAY_SIZE(iommus_data));
		if (ret) {
			xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "%s node's iommus read failed, %d\n", vdec_node->name, ret);
			goto err;
		}
		xring_vdec_pm_klog(XRING_LOGLVL_INFO, "iommus[0]: %u, iommus[1]/sid: %u, iommu[2]/ssid: %u\n",
			iommus_data[0], iommus_data[1], iommus_data[2]);

		smmu->sid = iommus_data[1];
		smmu->ssid = iommus_data[2];
	} else {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "xring,vpu-dec node is invalid");
		goto err;
	}

	vpu_drm_node = of_find_compatible_node(NULL, NULL, "xring,vpu-drm");
	if (vpu_drm_node) {
		ret = of_property_read_u32_array(vpu_drm_node, "iommus", iommus_drm_data, ARRAY_SIZE(iommus_drm_data));
		if (ret) {
			xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "%s node's iommus read failed, %d\n", vdec_node->name, ret);
			goto err;
		}
		xring_vdec_pm_klog(XRING_LOGLVL_INFO, "iommus_drm_data[0]: %u, iommus_drm_data[1]/sid: %u, iommus_drm_data[2]/ssid: %u\n",
			iommus_drm_data[0], iommus_drm_data[1], iommus_drm_data[2]);

		smmu->drm_sid = iommus_drm_data[1];
		smmu->drm_ssid = iommus_drm_data[2];
	} else {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "xring,vpu-drm node is invalid");
		goto err;
	}

	return smmu;
err:
	kfree(smmu);
	return NULL;
}

int xring_vdec_smmu_tcu_power_on(struct device *dev)
{
	return xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_ON);
}

int xring_vdec_smmu_tcu_power_off(struct device *dev)
{
	return xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_OFF);
}

int xring_vdec_smmu_tbu_power_on(struct device *dev, char *tbu_name)
{
return xring_smmu_tbu_ctrl(dev, tbu_name, XRING_SMMU_TBU_POWER_ON);
}

int xring_vdec_smmu_tbu_power_off(struct device *dev, char *tbu_name)
{
	return xring_smmu_tbu_ctrl(dev, tbu_name, XRING_SMMU_TBU_POWER_OFF);
}

void xring_vdec_smmu_per_sid_set(u32 vm_sel, u32 sid, u32 sid_drm, u32 ssid, u32 ssidv)
{
	u32 __iomem *sid_base = NULL;
	u32 __iomem *ssid_base = NULL;
	u32 __iomem *ssidv_base = NULL;

	sid_base   = (u32 *)ioremap(VDEC_SID_BASE, VDEC_SID_SIZE);
	if (!sid_base)
		return;
	ssid_base  = (u32 *)ioremap(VDEC_SSID_BASE, VDEC_SSID_SIZE);
	if (!ssid_base)
		goto ERR1;
	ssidv_base = (u32 *)ioremap(VDEC_SSIDV_BASE, VDEC_SSIDV_SIZE);
	if (!ssidv_base)
		goto ERR2;

	writel(sid, sid_base + vm_sel * 4);
	writel(sid, sid_base + vm_sel * 4 + 1);
	writel(sid_drm, sid_base + vm_sel * 4 + 3);
	writel(ssid, ssid_base + vm_sel * 2);
	writel(ssid, ssid_base + vm_sel * 2 + 1);
	writel(ssidv, ssidv_base + vm_sel * 2);
	writel(ssidv, ssidv_base + vm_sel * 2 + 1);

	iounmap(ssidv_base);
ERR2:
	iounmap(ssid_base);
ERR1:
	iounmap(sid_base);
}

int xring_vdec_smmu_sid_set(struct device *dev, struct xring_vdec_power_smmu *smmu)
{
	if (!smmu) {
		xring_vdec_pm_klog(XRING_LOGLVL_ERROR, "smmu is NULL!\n");
		return -EINVAL;
	}

	xring_vdec_pm_klog(XRING_LOGLVL_DEBUG, "smmu info: sid %d, ssid: %d, drm_sid: %d, drm_ssid: %d!\n", smmu->sid, smmu->ssid, smmu->drm_sid, smmu->drm_ssid);

	/* Android mode non-drm sid configuration */
	xring_vdec_smmu_per_sid_set(VDEC_SEL_ANDROID, smmu->sid, smmu->drm_sid, smmu->ssid, VDEC_SSIDV);


	/**
	 * O3 currently only supports Android non-DRM SID configuration,
	 * other SID configurations are yet to be implemented
	 */
	return 0;
}
