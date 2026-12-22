/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#ifndef __XRING_SOC_THERMAL_H__
#define __XRING_SOC_THERMAL_H__

#include <linux/thermal.h>
#include <linux/string.h>
#include <linux/mutex.h>
#include <linux/platform_device.h>
#include <soc/xring/vote_mng.h>

#define BITS_MASK(bits)		((1UL << (bits)) - 1UL)

struct xr_thermal_data;
struct xr_thermal_tsensops;
struct xr_thermal_sensor;
struct thermal_passive_policy_data;

struct xr_thermal_tsens_ops {
	int (*read_temp)(struct xr_thermal_data *data, int id, int *temp);
	int (*probe)(struct xr_thermal_data *data);
};

struct xr_thermal_sensor {
	uint32_t id;
	struct xr_thermal_data *data;
	struct thermal_zone_device *tzd;
};

struct xr_thermal_data {
	void __iomem *regs;
	unsigned int ipc_id;
	unsigned int num_sensors;
	const struct xr_thermal_tsens_ops *ops;
	struct xr_thermal_sensor *sensor;
	struct platform_device *pdev;
	struct vote_mng *votemng;
	struct class *class;
#if IS_ENABLED(CONFIG_XRING_SOC_THERMAL_HOST_XCTRL)
	struct device xctrl_dev;
#else
	struct device lpc_dev;
#endif /* CONFIG_XRING_SOC_THERMAL_HOST_XCTRL*/

#if IS_ENABLED(CONFIG_XRING_SOC_THERMAL_BCL)
	struct vote_mng *votemng_bcl;
	struct mutex bcl_lock;
	struct device bcl_dev;
#endif /* CONFIG_XRING_SOC_THERMAL_BCL */

	struct thermal_passive_policy_data *policy_data;
};

/* sysfs */
#define to_xr_thermal_data(_dev) \
	container_of(_dev, struct xr_thermal_data, lpc_dev)

#define bcl_to_xr_thermal_data(_dev) \
	container_of(_dev, struct xr_thermal_data, bcl_dev)

#define xctrl_to_xr_thermal_data(_dev) \
	container_of(_dev, struct xr_thermal_data, xctrl_dev)

#if IS_ENABLED(CONFIG_XRING_SOC_THERMAL_BCL)
int xr_thermal_bcl_sysfs_setup(struct xr_thermal_data *data);
int xr_thermal_bcl_sysfs_teardown(struct xr_thermal_data *data);
#else
static inline int xr_thermal_bcl_sysfs_setup(struct xr_thermal_data *data)
{
	return 0;
}
static inline int xr_thermal_bcl_sysfs_teardown(struct xr_thermal_data *data)
{
	return 0;
}
#endif /* CONFIG_XRING_SOC_THERMAL_BCL */

#if IS_ENABLED(CONFIG_XRING_SOC_THERMAL_HOST_XCTRL)
int xr_thermal_xctrl_sysfs_setup(struct xr_thermal_data *data);
int xr_thermal_xctrl_sysfs_teardown(struct xr_thermal_data *data);
#else
static inline int xr_thermal_xctrl_sysfs_setup(struct xr_thermal_data *data)
{
	return 0;
}
static inline int xr_thermal_xctrl_sysfs_teardown(struct xr_thermal_data *data)
{
	return 0;
}
#endif /* CONFIG_XRING_SOC_THERMAL_HOST_XCTRL */

#if IS_ENABLED(CONFIG_XRING_SOC_THERMAL_HOST_LPC)
int xr_thermal_lpc_sysfs_setup(struct xr_thermal_data *data);
int xr_thermal_lpc_sysfs_teardown(struct xr_thermal_data *data);
#else
static inline int xr_thermal_lpc_sysfs_setup(struct xr_thermal_data *data)
{
	return 0;
}
static inline int xr_thermal_lpc_sysfs_teardown(struct xr_thermal_data *data)
{
	return 0;
}
#endif /* CONFIG_XRING_SOC_THERMAL_HOST_LPC */

int xr_thermal_sysfs_setup(struct xr_thermal_data *data);
int xr_thermal_sysfs_teardown(struct xr_thermal_data *data);

struct xr_thermal_data *get_xr_thermal_data(void);
struct thermal_zone_device *xr_get_thermal_zone_by_id(int id);

static inline int sign_extend(uint32_t val, uint32_t shift, uint32_t bits)
{
	uint32_t rval;
	uint32_t mask;

	mask = BITS_MASK(bits);
	rval = val >> shift;
	rval &= mask;
	if (rval & BIT(bits - 1UL))
		rval |= (~mask);
	return (int)rval;
}

extern struct xr_thermal_tsens_ops tsens_data;
#endif
