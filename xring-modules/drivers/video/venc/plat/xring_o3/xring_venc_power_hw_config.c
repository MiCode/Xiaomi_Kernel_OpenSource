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
#include <linux/delay.h>
#include <linux/string.h>
#include <soc/xring/xr-clk-provider.h>
#include <soc/xring/xring_smmu_wrapper.h>
#include "plat/include/xring_venc_platform_wrapper.h"
#include "xring/xring_venc_log.h"
#include "xring/xring_venc_trace.h"

#define VENC_SID_DRM 0
#define VENC_SSIDV 1

/*
 * current smmu interface is not complete yet and is currently used for debugging.
 * It will be read from dts later.
 */
#define VENC_SID_BASE 0xD5548000
#define VENC_SSID_BASE 0xD554C000
#define VENC_SSIDV_BASE 0xD554C010
#define VENC_SID_SIZE 12
#define VENC_SSID_SIZE 12
#define VENC_SSIDV_SIZE 12
#define MAX_RETRY_TIMES 3

struct xring_venc_power_clock *xring_venc_clk_dts_parse(struct device *dev)
{
	int ret = 0;
	u32 work_rate = 0;
	u32 default_rate = 0;
	const char *name = NULL;
	u32 low_temp_rate = 0;
	struct xring_venc_power_clock *clk_info = NULL;
	struct device_node *venc_node = NULL;

	clk_info = kzalloc(sizeof(struct xring_venc_power_clock), GFP_KERNEL);
	if (!clk_info) {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "clk_info kzalloc failed!\n");
		return NULL;
	}

	venc_node = of_find_compatible_node(NULL, NULL, "xring,vpu-enc");
	if (venc_node) {
		ret = of_property_read_string(venc_node, "clock-names", &name);
		if (!strlen(name)) {
			xring_venc_init_klog(XRING_LOGLVL_ERROR, "%s node's clock name is empty, %d\n",
						venc_node->name, ret);
			goto err;
		}
		ret = strscpy(clk_info->clk_name, name, strlen(name) + 1);
		if (ret < 0) {
			xring_venc_init_klog(XRING_LOGLVL_ERROR, "strscpy failed, ret: %d\n", ret);
			goto err;
		}

		ret = of_property_read_u32(venc_node, "work-rate", &work_rate);
		if (!work_rate) {
			xring_venc_init_klog(XRING_LOGLVL_ERROR, "%s node work_rate[%d] is empty, %d\n",
						venc_node->name, work_rate, ret);
			goto err;
		}
		ret = of_property_read_u32(venc_node, "default-rate", &default_rate);
		if (!default_rate) {
			xring_venc_init_klog(XRING_LOGLVL_ERROR, "%s node default_rate[%d] is empty, %d\n",
						venc_node->name, default_rate, ret);
			goto err;
		}
		ret = of_property_read_u32(venc_node, "low-temp-rate", &low_temp_rate);
		if (!low_temp_rate) {
			xring_venc_init_klog(XRING_LOGLVL_ERROR, "%s node low_temp_rate[%d] is empty, %d\n",
						venc_node->name, low_temp_rate, ret);
			goto err;
		}
	}

	clk_info->clk = devm_clk_get(dev, clk_info->clk_name);
	if (IS_ERR_OR_NULL(clk_info->clk)) {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "failed to get %s\n", clk_info->clk_name);
		goto err;
	}

	clk_info->work_rate = work_rate;
	clk_info->default_rate = default_rate;
	clk_info->low_temp_rate = low_temp_rate;

	xring_venc_init_klog(XRING_LOGLVL_DEBUG,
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

int xring_venc_clk_enable(struct clk *clk)
{
	int ret = 0;

	if (!clk) {
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "invalid parameter, clk is NULL!\n");
		return -EINVAL;
	}

	ret = clk_prepare_enable(clk);
	if (ret) {
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "Failed to enable clk! ret %d\n", ret);
		return ret;
	}
	xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "clk enable success\n");
	return ret;
}

void xring_venc_clk_disable(struct clk *clk)
{
	if (!clk) {
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "invalid parameter, clk is NULL!\n");
		return;
	}

	clk_disable_unprepare(clk);
	xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "disable clk\n");
}

void xring_venc_clk_rate_config(
		struct xring_venc_power_clock *clk_info, unsigned long rate)
{
	struct clk *clk = NULL;
	int ret = 0;
	unsigned long todo_rate = rate;

	if (!clk_info) {
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "invalid parameter, clk_info is NULL!\n");
		return;
	}

	clk = clk_info->clk;
	if (clk && __clk_is_enabled(clk)) {
		ret = clk_set_rate(clk, todo_rate);
		if (ret < 0) {
			xring_venc_pm_klog(XRING_LOGLVL_ERROR, "failed to set clk %s to %lu, err:%d!\n",
					clk_info->clk_name, todo_rate, ret);
		} else {
			// Change the work frequency for the next power-on.
			if (todo_rate != clk_info->default_rate)
				clk_info->work_rate = todo_rate;
			xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "set rate: %lu Hz\n", todo_rate);
		}
		TRACE_VENC_CLK(FTRACEMASK_CM, venc_clk_config_rate, "[enc_o3] clk manager config", clk_get_rate(clk));
		xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "clk_get_rate: %lu Hz\n", clk_get_rate(clk));
	}
};

int xring_venc_qos_dts_parse(struct xring_venc_power_qos *qos)
{
	struct device_node *venc_node = NULL;
	u32 tpc_base_vaddr, tpc_size;
	int ret;

	venc_node = of_find_compatible_node(NULL, NULL, "xring,vpu-enc");
	if (!venc_node) {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "venc node is NULL!\n");
		return -EINVAL;
	}
	ret = of_property_read_u32(venc_node, "tpc-base", &tpc_base_vaddr);
	if (ret) {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "tpc-base failed, ret: %d\n", ret);
		return -EINVAL;
	}
	ret = of_property_read_u32(venc_node, "tpc-size", &tpc_size);
	if (ret) {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "tpc-size failed, ret: %d\n", ret);
		return -EINVAL;
	}

	qos->tpc_base_vaddr = ioremap(tpc_base_vaddr, tpc_size);
	if (!qos->tpc_base_vaddr) {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "tpc_base_vaddr ioremap failed\n");
		return -EINVAL;
	}

	return 0;
}

void xring_venc_qos_cfg(struct xring_venc_power_qos *qos)
{
	int try_cnt = 0;
	unsigned long val;

	if (!qos) {
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "invalid parameter, qos is NULL!\n");
		return;
	}

	if (!qos->tpc_base_vaddr) {
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "venc qos_tcp_parse get failed\n");
		return;
	}
	/* Check whether bit_3 is the default value(0) */
	val = readl(qos->tpc_base_vaddr + TPC_CONSTRAINT_OFFSET);
	if (test_bit(3, &val))
		xring_venc_pm_klog(XRING_LOGLVL_WARNING, "venc qos bit_3 is not default value\n");
	/* Set tpc ost bit_2 to TPC_OST_VALUE */
	writel(TPC_OST_VALUE, qos->tpc_base_vaddr + TPC_OST_OFFSET);

	/*
	 * If the second bit of the offset address of 0xa0 of tpc is 0,
	 * then set it to 1. If it is not 0, first set it to 0 and then set it to 1
	 */
	val = readl(qos->tpc_base_vaddr + TPC_CONSTRAINT_OFFSET);
	if (!test_bit(2, &val)) {
		set_bit(2, &val);
		writel(val, qos->tpc_base_vaddr + TPC_CONSTRAINT_OFFSET);
	} else {
		xring_venc_pm_klog(XRING_LOGLVL_WARNING, "venc qos bit_2 is 1\n");
		clear_bit(2, &val);
		writel(val, qos->tpc_base_vaddr + TPC_CONSTRAINT_OFFSET);
		set_bit(2, &val);
		writel(val, qos->tpc_base_vaddr + TPC_CONSTRAINT_OFFSET);
	}
	/* Check three times whether the configuration is successful */
retry:
	val = readl(qos->tpc_base_vaddr + TPC_CONSTRAINT_OFFSET);
	if (!test_bit(3, &val)) {
		try_cnt++;
		if (try_cnt < MAX_RETRY_TIMES) {
			udelay(1);
			goto retry;
		}
		xring_venc_pm_klog(XRING_LOGLVL_WARNING, "venc qos config failed\n");
	}
	clear_bit(2, &val);
	writel(val, qos->tpc_base_vaddr + TPC_CONSTRAINT_OFFSET);
}

void xring_venc_qos_remove(struct xring_venc_power_qos *qos)
{
	if (qos->tpc_base_vaddr) {
		iounmap(qos->tpc_base_vaddr);
		qos->tpc_base_vaddr = NULL;
	}
}

struct xring_venc_power_smmu *xring_venc_smmu_dts_parse(void)
{
	const char *tbu_name = NULL;
	struct device_node *venc_node = NULL;
	struct xring_venc_power_smmu *smmu = NULL;
	u32 iommus_data[3];
	int ret;
	int i;

	smmu = kzalloc(sizeof(struct xring_venc_power_smmu), GFP_KERNEL);
	if (!smmu) {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "smmu info kzalloc failed!\n");
		return NULL;
	}

	for (i = 0; i < TBU_SID_NAME_LEN; i++) {
		smmu->tbu_name[i] = '\0';
		smmu->sid_name[i] = '\0';
	}
	smmu->sid = SMMU_SID_INVALID;
	smmu->ssid = SMMU_SSID_INVALID;

	venc_node = of_find_compatible_node(NULL, NULL, "xring,vpu-enc");
	if (venc_node) {
		ret = of_property_read_string(venc_node, "tbu", &tbu_name);
		if (!strlen(tbu_name)) {
			xring_venc_init_klog(XRING_LOGLVL_ERROR, "%s node's tbu name is empty, %d\n",
					venc_node->name, ret);
			goto err;
		}
		xring_venc_init_klog(XRING_LOGLVL_INFO, "tbu name is %s\n", tbu_name);
		ret = strscpy(smmu->tbu_name, tbu_name, strlen(tbu_name) + 1);
		if (ret < 0) {
			xring_venc_init_klog(XRING_LOGLVL_ERROR, "strscpy failed, ret: %d\n", ret);
			goto err;
		}

		/**
		 * O3 currently only supports Android non-DRM SID configuration,
		 * other SID configurations are yet to be implemented
		 */
		ret = of_property_read_u32_array(venc_node, "iommus", iommus_data, ARRAY_SIZE(iommus_data));
		if (ret) {
			xring_venc_init_klog(XRING_LOGLVL_ERROR,
					"%s node's iommus read failed, %d\n", venc_node->name, ret);
			goto err;
		}
		xring_venc_init_klog(XRING_LOGLVL_INFO,
			"iommus[0]: %u, iommus[1]/sid: %u, iommu[2]/ssid: %u\n",
			iommus_data[0], iommus_data[1], iommus_data[2]);

		smmu->sid = iommus_data[1];
		smmu->ssid = iommus_data[2];
	} else {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "xring,vpu-enc node is invalid");
		goto err;
	}

	return smmu;
err:
	kfree(smmu);
	return NULL;
}

int xring_venc_smmu_tcu_power_on(struct device *dev)
{
	return xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_ON);
}

int xring_venc_smmu_tcu_power_off(struct device *dev)
{
	return xring_smmu_tcu_ctrl(dev, XRING_SMMU_TCU_POWER_OFF);
}

int xring_venc_smmu_tbu_power_on(struct device *dev, char *tbu_name)
{
return xring_smmu_tbu_ctrl(dev, tbu_name, XRING_SMMU_TBU_POWER_ON);
}

int xring_venc_smmu_tbu_power_off(struct device *dev, char *tbu_name)
{
	return xring_smmu_tbu_ctrl(dev, tbu_name, XRING_SMMU_TBU_POWER_OFF);
}

void xring_venc_smmu_per_sid_set(u32 vm_sel, u32 sid, u32 sid_drm, u32 ssid, u32 ssidv)
{
	u32 __iomem *sid_base = NULL;
	u32 __iomem *ssid_base = NULL;
	u32 __iomem *ssidv_base = NULL;
	u32 reg0, reg1, reg2;

	sid_base   = (u32 *)ioremap(VENC_SID_BASE, VENC_SID_SIZE);
	if (!sid_base)
		return;
	ssid_base  = (u32 *)ioremap(VENC_SSID_BASE, VENC_SSID_SIZE);
	if (!ssid_base)
		goto ERR1;
	ssidv_base = (u32 *)ioremap(VENC_SSIDV_BASE, VENC_SSIDV_SIZE);
	if (!ssidv_base)
		goto ERR2;

	reg0 = sid + (sid << 8) + (sid_drm << 24);
	reg1 = ssid + (ssid << 8);
	reg2 = ssidv + (ssidv << 1);

	writel(reg0, sid_base + vm_sel);
	writel(reg1, ssid_base + vm_sel);
	writel(reg2, ssidv_base + vm_sel);

	iounmap(ssidv_base);
ERR2:
	iounmap(ssid_base);
ERR1:
	iounmap(sid_base);

}

int xring_venc_smmu_sid_set(struct device *dev, struct xring_venc_power_smmu *smmu)
{
	if (!smmu) {
		xring_venc_pm_klog(XRING_LOGLVL_ERROR, "smmu is NULL!\n");
		return -EINVAL;
	}

	xring_venc_pm_klog(XRING_LOGLVL_DEBUG, "smmu info: sid %d, ssid %d!\n", smmu->sid, smmu->ssid);

	/* Android mode non-drm sid configuration */
	xring_venc_smmu_per_sid_set(VENC_SEL_ANDROID, smmu->sid, VENC_SID_DRM, smmu->ssid, VENC_SSIDV);

	/**
	 * O3 currently only supports Android non-DRM SID configuration,
	 * other SID configurations are yet to be implemented
	 */
	return 0;
}
