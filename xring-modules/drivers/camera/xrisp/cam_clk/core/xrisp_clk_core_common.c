// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "clk", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "clk", __func__, __LINE__

#include <linux/io.h>
#include <linux/device.h>
#include <linux/of.h>
#include <linux/clk.h>
#include <linux/of_device.h>
#include <linux/module.h>
#include <linux/err.h>
#include "xrisp_clk_core.h"
#include "xrisp_log.h"

void xrisp_clk_release_devs(struct xrisp_clk_data *priv)
{
	if (priv && priv->clk_info) {
		int i;

		for (i = 0; i < priv->clk_num; i++) {
			struct xrisp_clk_info_t *clk_info_p = &priv->clk_info[i];

			if (!IS_ERR(clk_info_p->clk_p) && clk_info_p->clk_p != NULL) {
				if (clk_info_p->clk_enable)
					clk_disable_unprepare(clk_info_p->clk_p);
				clk_info_p->clk_p = NULL;
			}
			XRISP_PR_INFO("%s disable, clk_name = %s", priv->name, clk_info_p->clk_name);
		}

		priv->clk_info = NULL;
	}
}

int xrisp_clk_enable(struct xrisp_clk_data *priv, uint64_t mask)
{
	int ret = 0;
	int i;

	for (i = 0; i < priv->clk_num && i < 64; i++) {
		if ((1LL << i) & mask) {
			struct xrisp_clk_info_t *clk_info_p = &priv->clk_info[i];

			if (clk_info_p->clk_p == NULL) {
				clk_info_p->clk_p = devm_clk_get(priv->dev, clk_info_p->clk_name);
				XRISP_PR_DEBUG("%s get clk_name = %s, ptr = %pK", priv->name, clk_info_p->clk_name, clk_info_p->clk_p);
			}
			if (IS_ERR(clk_info_p->clk_p) || clk_info_p->clk_p == NULL) {
				XRISP_PR_ERROR("%s get clk fail, clk_name = %s, clp_p = %p",
					priv->name, clk_info_p->clk_name, clk_info_p->clk_p);
				return -ENODEV;
			}

			if (clk_info_p->clk_enable == 0) {
				ret = clk_prepare_enable(clk_info_p->clk_p);
				if (ret) {
					XRISP_PR_ERROR("%s enable clk fail, clk_name = %s", priv->name,
						clk_info_p->clk_name);
					return ret;
				}
				XRISP_PR_DEBUG("%s enable clk, clk_name = %s", priv->name,
					clk_info_p->clk_name);
				clk_info_p->clk_enable = 1;
			}
		}
	}

	return ret;
}

void xrisp_clk_disable(struct xrisp_clk_data *priv, uint64_t mask)
{
	int i;

	for (i = priv->clk_num - 1; i >= 0; i--) {
		if ((1LL << i) & mask) {
			struct xrisp_clk_info_t *clk_info_p = &priv->clk_info[i];

			if (!IS_ERR(clk_info_p->clk_p) && clk_info_p->clk_p != NULL
				&& clk_info_p->clk_enable) {
				clk_disable_unprepare(clk_info_p->clk_p);
				XRISP_PR_DEBUG("%s disable clk, clk_name = %s", priv->name,
					clk_info_p->clk_name);
				clk_info_p->clk_enable = 0;
			}
		}
	}
}

uint64_t xrisp_clk_get_stats(struct xrisp_clk_data *priv)
{

	uint64_t ret = 0;
	int i;

	for (i = 0; i < priv->clk_num; i++) {
		struct xrisp_clk_info_t *clk_info_p = &priv->clk_info[i];

		if (!IS_ERR(clk_info_p->clk_p) && clk_info_p->clk_enable)
			ret |= 1LL << i;
	}

	XRISP_PR_INFO("%s status = %llu", priv->name, ret);

	return ret;
}

int xrisp_clk_set_rate(struct xrisp_clk_data *priv, int ch, unsigned int rate)
{
	int ret = 0;
	struct xrisp_clk_info_t *clk_info_p = NULL;

	if (ch < 0 || ch >= priv->clk_num) {
		ret = -ECHRNG;
		return ret;
	}
	clk_info_p = &priv->clk_info[ch];

	if (clk_info_p->clk_p == NULL) {
		clk_info_p->clk_p = devm_clk_get(priv->dev, clk_info_p->clk_name);
		XRISP_PR_DEBUG("%s get clk_name = %s, ptr = %pK", priv->name, clk_info_p->clk_name, clk_info_p->clk_p);
	}
	if (IS_ERR(clk_info_p->clk_p) || clk_info_p->clk_p == NULL) {
		ret = -ENODEV;
		XRISP_PR_ERROR("%s clk ptr is error, clk_name = %s", priv->name, clk_info_p->clk_name);
		return ret;
	}
	ret = clk_set_rate(clk_info_p->clk_p, rate);
	if (ret) {
		XRISP_PR_ERROR("%s set clk rate fail, clk_name = %s", priv->name, clk_info_p->clk_name);
	} else {
		clk_info_p->clk_rate = clk_get_rate(clk_info_p->clk_p);
		XRISP_PR_DEBUG("%s set clk name = %s, clk rate = %u", priv->name, clk_info_p->clk_name,
				clk_info_p->clk_rate);
	}
	return ret;
}

unsigned int xrisp_clk_get_rate(struct xrisp_clk_data *priv, int ch)
{
	struct xrisp_clk_info_t *clk_info_p = NULL;

	if (ch < 0 || ch >= priv->clk_num)
		return 0;
	clk_info_p = &priv->clk_info[ch];
	if (clk_info_p->clk_p == NULL) {
		clk_info_p->clk_p = devm_clk_get(priv->dev, clk_info_p->clk_name);
		XRISP_PR_DEBUG("%s get clk_name = %s, ptr = %pK", priv->name, clk_info_p->clk_name, clk_info_p->clk_p);
	}
	if (IS_ERR(clk_info_p->clk_p)) {
		XRISP_PR_ERROR("%s ptr is null, clk_name = %s", priv->name, clk_info_p->clk_name);
		return 0;
	}
	clk_info_p->clk_rate = clk_get_rate(clk_info_p->clk_p);
	return clk_info_p->clk_rate;
}

void xrisp_clk_deinit_clk(struct xrisp_clk_data *priv, int ch, unsigned int rate)
{
	struct xrisp_clk_info_t *clk_info_p = NULL;

	if (ch < 0 || ch >= priv->clk_num)
		return;
	clk_info_p = &priv->clk_info[ch];

	if (clk_info_p->clk_p == NULL) {
		clk_info_p->clk_p = devm_clk_get(priv->dev, clk_info_p->clk_name);
		XRISP_PR_DEBUG("%s get clk_name = %s, ptr = %pK", priv->name, clk_info_p->clk_name, clk_info_p->clk_p);
	}

	if (IS_ERR(clk_info_p->clk_p)) {
		XRISP_PR_ERROR("%s get clk fail, clk_name = %s, clp_p = %p",
			priv->name, clk_info_p->clk_name, clk_info_p->clk_p);
		return;
	}

	if (clk_set_rate(clk_info_p->clk_p, rate)) {
		XRISP_PR_ERROR("%s set clk rate fail, clk_name = %s", priv->name,
				clk_info_p->clk_name);
		return;
	}
	clk_info_p->clk_rate = clk_get_rate(clk_info_p->clk_p);
	XRISP_PR_DEBUG("%s set clk name = %s, clk rate = %u", priv->name, clk_info_p->clk_name,
		clk_info_p->clk_rate);
}

int xrisp_clk_init_priv_data(struct xrisp_clk_data *priv, struct device *dev, int clk_num,
			const char *type_name, const char **clk_name_arr)
{
	int i;
	struct xrisp_clk_info_t *clk_info;

	if (priv == NULL) {
		XRISP_PR_ERROR("xrisp clk priv_date ptr is NULL!!!");
		return -EINVAL;
	}

	clk_info = devm_kzalloc(dev, sizeof(struct xrisp_clk_info_t) * clk_num, GFP_KERNEL);
	if (clk_info == NULL)
		return -ENOMEM;

	for (i = 0; i < clk_num; i++)
		clk_info[i].clk_name = clk_name_arr[i];

	priv->name = type_name;
	priv->clk_num = clk_num;
	priv->dev = dev;
	priv->clk_info = clk_info;

	return 0;
}
