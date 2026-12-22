// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 */
#include <linux/types.h>
#include <linux/delay.h>
#include "../xr_regulator_internal.h"

#define delay_us(time) udelay(time)
#define XR_REGL_LOG_ERR(fmt, ...)  pr_err(fmt, ##__VA_ARGS__)
#define XR_REGL_LOG_INFO(fmt, ...) pr_info(fmt, ##__VA_ARGS__)
#include <dt-bindings/xring/platform-specific/ip_regulator/ip_regulator_gpc_op.h>


int xr_regulator_gpc_init(struct device *dev, struct xring_regulator_ip *sreg)
{
	if (!sreg || !dev) {
		dev_err(dev, "[%s] is err!\n", __func__);
		return -EINVAL;
	}

	if (sreg->regulator_id >= RELULATOR_MAX_COUNT) {
		dev_err(dev, "[%s] id is err!\n", __func__);
		return -EINVAL;
	}

	return 0;
}

int xr_regulator_gpc_enable(struct device *dev, struct xring_regulator_ip *sreg)
{
	struct xr_regl_param param = {0, 0};
	int ret;

	if (!sreg || !dev) {
		dev_err(dev, "[%s] is err!\n", __func__);
		return -EINVAL;
	}

	if (sreg->regulator_id >= RELULATOR_MAX_COUNT) {
		dev_err(dev, "[%s] regulator id(%d) invalid!\n", __func__, sreg->regulator_id);
		return -EINVAL;
	}

	param.param0 = sreg->powerflow_param[0];
	param.param1 = sreg->powerflow_param[1];

	pr_debug("%s id=%d, gpc on, param={%u, %u}\n",
			sreg->name, sreg->regulator_id, param.param0, param.param1);
	ret = xr_regl_gpc_enable(sreg->regulator_id, 1, &param);
	if (ret)
		dev_err(dev, "%s id=%d, gpc on failed(%d)\n",
				sreg->name, sreg->regulator_id, ret);

	return ret;
}

int xr_regulator_gpc_disable(struct device *dev, struct xring_regulator_ip *sreg)
{
	struct xr_regl_param param = {0, 0};
	int ret;

	if (!sreg || !dev) {
		dev_err(dev, "[%s] is err!\n", __func__);
		return -EINVAL;
	}

	if (sreg->regulator_id >= RELULATOR_MAX_COUNT) {
		dev_err(dev, "[%s] regulator id(%d) invalid!\n", __func__, sreg->regulator_id);
		return -EINVAL;
	}

	param.param0 = sreg->powerflow_param[0];
	param.param1 = sreg->powerflow_param[1];

	pr_debug("%s id=%d, gpc off, param={%u, %u}\n",
			sreg->name, sreg->regulator_id, param.param0, param.param1);
	ret = xr_regl_gpc_enable(sreg->regulator_id, 0, &param);
	if (ret)
		dev_err(dev, "%s id=%d, gpc off failed(%d)\n",
				sreg->name, sreg->regulator_id, ret);

	return ret;
}

void xr_regulator_gpc_debug(struct device *dev, struct xring_regulator_ip *sreg)
{
	if (!sreg || !dev) {
		dev_err(dev, "[%s] is err!\n", __func__);
		return;
	}

	if (sreg->regulator_id >= RELULATOR_MAX_COUNT) {
		dev_err(dev, "[%s] regulator id(%d) invalid!\n",
				__func__, sreg->regulator_id);
		return;
	}
}
