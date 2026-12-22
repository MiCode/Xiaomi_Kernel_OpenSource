/* SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#ifndef __NOC_PLAT_H__
#define __NOC_PLAT_H__

#include "noc.h"
#include "dt-bindings/xring/platform-specific/mntn/mdr_public_if.h"

struct noc_bus_info {
	u32 *info_size;
	struct init_info_s *init_info;
	struct target_info_s *target_info;
	struct sub_info_s *sub_info;
	const struct bus_info_s **bus_info;
	u32 max_info_size;
};

struct noc_platform_data {
	const struct noc_bus_info *plat_bus_info;
	int (*dt_parse_plat)(struct noc_dev *dev);
	bool (*is_bus_idle)(struct noc_dev *dev, u32 num);
	u32 (*parse_mid)(struct noc_dev *dev, u32 num, u32 errlog5);
	void (*get_errlog_regs)(struct noc_dev *dev, struct noc_errlog *errlog, u32 num);
	u32 (*parse_cpuid)(u32 num, u32 errlog5);
	int (*set_irq_mask)(struct noc_dev *dev);
	void (*err_clr)(struct noc_dev *dev, u32 num);
};

struct noc_mid_corid_info {
	u32 mid;
	enum CORE_LIST coreid;
};

#if IS_ENABLED(CONFIG_XRING_NOC_EXCEPTION_PROCESS)
u64 get_exception_coreid(u32 mid);
#else
static inline u64 get_exception_coreid(u32 mid)
{
	return 0;
}
#endif

#if IS_ENABLED(CONFIG_XRING_NOC_EXCEPTION_COMMON)
bool is_bypass_exception(u32 mid);
#else
static inline bool is_bypass_exception(u32 mid)
{
	return false;
}
#endif

#if IS_ENABLED(CONFIG_XRING_NOC_O1)
extern struct noc_platform_data g_noc_data_o1;
#define SET_XR_NOC_O1_DATA() .data = &g_noc_data_o1,
#else
#define SET_XR_NOC_O1_DATA()
#endif

#if IS_ENABLED(CONFIG_XRING_NOC_O3)
extern struct noc_platform_data g_noc_data_o3;
#define SET_XR_NOC_O3_DATA() .data = &g_noc_data_o3,
#else
#define SET_XR_NOC_O3_DATA()
#endif

static inline int noc_dev_is_valid(struct noc_dev *dev)
{
	if (!dev)
		return -ENODEV;

	if (!dev->pdata)
		return -EINVAL;

	return 0;
}

static inline const struct noc_bus_info *get_bus_info(const struct noc_platform_data *pdata)
{
	if (!pdata) {
		pr_err("[xr_dfx][noc]:%s: invalid pdata\n", __func__);
		return NULL;
	}

	return pdata->plat_bus_info;
}

/* parse dts of different platforms */
static inline int noc_dt_parse_plat(struct noc_dev *dev)
{
	int ret;

	ret = noc_dev_is_valid(dev);
	if (ret < 0) {
		pr_err("[xr_dfx][noc]:%s: invalid noc dev ,ret %d\n", __func__, ret);
		return ret;
	}

	if (!dev->pdata->dt_parse_plat) {
		pr_err("[xr_dfx][noc]:%s: dt parse plat not registered\n", __func__);
		return 0;
	}

	return dev->pdata->dt_parse_plat(dev);
}

static inline bool is_noc_bus_idle(struct noc_dev *dev, u32 num)
{
	int ret;

	ret = noc_dev_is_valid(dev);
	if (ret < 0) {
		pr_err("[xr_dfx][noc]:%s: invalid noc dev ,ret %d\n", __func__, ret);
		return false;
	}

	if (!dev->pdata->is_bus_idle) {
		pr_err("[xr_dfx][noc]:%s: bus idle not registered\n", __func__);
		return false;
	}

	return dev->pdata->is_bus_idle(dev, num);
}

static inline u32 noc_parse_mid(struct noc_dev *dev, u32 num, u32 errlog5)
{
	int ret;

	ret = noc_dev_is_valid(dev);
	if (ret < 0) {
		pr_err("[xr_dfx][noc]:%s: invalid noc dev ,ret %d\n", __func__, ret);
		/* 0 for N/A */
		return 0;
	}

	if (!dev->pdata->parse_mid) {
		pr_err("[xr_dfx][noc]:%s: parsing_mid not registered\n", __func__);
		return 0;
	}

	return dev->pdata->parse_mid(dev, num, errlog5);
}

static inline void get_noc_errlog_regs(struct noc_dev *dev,
					struct noc_errlog *errlog, u32 num)
{
	int ret;

	ret = noc_dev_is_valid(dev);
	if (ret < 0) {
		pr_err("[xr_dfx][noc]:%s: invalid noc dev ,ret %d\n", __func__, ret);
		return;
	}

	if (!dev->pdata->get_errlog_regs) {
		pr_err("[xr_dfx][noc]:%s: get errlog regs not registered\n", __func__);
		return;
	}

	return dev->pdata->get_errlog_regs(dev, errlog, num);
}

static inline u32 noc_parse_cpuid(struct noc_dev *dev,
					u32 num, u32 errlog5)
{
	int ret;

	ret = noc_dev_is_valid(dev);
	if (ret < 0) {
		pr_err("[xr_dfx][noc]:%s: invalid noc dev ,ret %d\n", __func__, ret);
		return 0;
	}

	if (!dev->pdata->parse_cpuid) {
		pr_err("[xr_dfx][noc]:%s: parse cpuid not registered\n", __func__);
		return 0;
	}

	return dev->pdata->parse_cpuid(num, errlog5);
}

static inline int set_noc_irq_mask(struct noc_dev *dev)
{
	int ret;

	ret = noc_dev_is_valid(dev);
	if (ret < 0) {
		pr_err("[xr_dfx][noc]:%s: invalid noc dev ,ret %d\n", __func__, ret);
		return ret;
	}

	if (!dev->pdata->set_irq_mask) {
		pr_err("[xr_dfx][noc]:%s: set irq mask not registered\n", __func__);
		return -ENODEV;
	}

	return dev->pdata->set_irq_mask(dev);
}

static inline void noc_err_clr(struct noc_dev *dev, u32 num)
{
	int ret;

	ret = noc_dev_is_valid(dev);
	if (ret < 0) {
		pr_err("[xr_dfx][noc]:%s: invalid noc dev ,ret %d\n", __func__, ret);
		return;
	}

	if (!dev->pdata->err_clr) {
		pr_err("[xr_dfx][noc]:%s: set irq mask not registered\n", __func__);
		return;
	}

	dev->pdata->err_clr(dev, num);
};

#endif
