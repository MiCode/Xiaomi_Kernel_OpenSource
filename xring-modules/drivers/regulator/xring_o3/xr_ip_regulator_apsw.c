// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 * regulator driver for acpu software control
 */
#include <linux/types.h>
#include <linux/delay.h>
#include "../xr_regulator_internal.h"

#define delay_us(time) udelay(time)
#define XR_REGL_LOG_ERR(fmt, ...)  pr_err(fmt, ##__VA_ARGS__)
#define XR_REGL_LOG_INFO(fmt, ...) pr_info(fmt, ##__VA_ARGS__)
#include <dt-bindings/xring/platform-specific/ip_regulator/ip_regulator_apsw_op.h>

int xr_regulator_apsw_enable(struct device *dev, struct xring_regulator_ip *sreg)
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

	ret = xr_regl_apsw_enable(sreg->regulator_id, 1, &param);
	if (ret)
		dev_err(dev, "%s id=%d, apsw on failed(%d)\n",
				sreg->name, sreg->regulator_id, ret);

	return ret;
}

int xr_regulator_apsw_disable(struct device *dev, struct xring_regulator_ip *sreg)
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

	ret = xr_regl_apsw_enable(sreg->regulator_id, 0, &param);
	if (ret)
		dev_err(dev, "%s id=%d, apsw off failed(%d)\n",
				sreg->name, sreg->regulator_id, ret);

	return ret;
}
