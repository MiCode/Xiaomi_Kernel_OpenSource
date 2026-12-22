// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#include <linux/version.h>
#include <linux/limits.h>
#include <dt-bindings/xring/platform-specific/xctrl_cpu_rpc/xctrlcpu_rpc_def.h>
#include <dt-bindings/xring/common/tsens/tsens_comm.h>
#include <soc/xring/dse.h>
#include "../xr_soc_tm.h"

/* lpc device attribute */
#define create_sysfs_lpc_var(_name, _var)						\
	static ssize_t									\
	_name##_show(struct device *dev, struct device_attribute *devattr, char *buf)	\
	{										\
		s32 val;								\
		int ret;								\
		uint32_t msg[THERMAL_VOTEMNG_MAX_WORD];					\
		struct xr_thermal_data *data;						\
											\
		data = to_xr_thermal_data(dev);						\
		if (!data || !data->votemng)						\
			return sprintf(buf, "NAN");					\
		msg[THERMAL_VOTEMNG_CMD_WORD] = THERMAL_VOTEMNG_CMD_GET_VAR;		\
		msg[THERMAL_VOTEMNG_P1_WORD] = _var;					\
		ret = vote_mng_msg_send(data->votemng,					\
			msg,								\
			THERMAL_VOTEMNG_MAX_WORD,					\
			VOTE_MNG_MSG_SYNC);						\
		if (ret) {								\
			dev_err(dev, "votemng msg send error");				\
			return 0;							\
		}									\
		val = msg[THERMAL_VOTEMNG_RET_WORD];					\
		return sprintf(buf, "%d\n", val);					\
	}										\
	static ssize_t									\
	_name##_store(struct device *dev, struct device_attribute *devattr,		\
		const char *buf, size_t count)						\
	{										\
		s32 val;								\
		int ret;								\
		uint32_t msg[THERMAL_VOTEMNG_MAX_WORD];					\
		struct xr_thermal_data *data;						\
											\
		if (kstrtos32(buf, 10, &val) != 0)					\
			return -EINVAL;							\
		data = to_xr_thermal_data(dev);						\
		if (data == NULL || data->votemng == NULL)				\
			return -EINVAL;							\
		msg[THERMAL_VOTEMNG_CMD_WORD] = THERMAL_VOTEMNG_CMD_SET_VAR;		\
		msg[THERMAL_VOTEMNG_P1_WORD] = _var;					\
		msg[THERMAL_VOTEMNG_P2_WORD] = val;					\
		ret = vote_mng_msg_send(data->votemng,					\
					msg,						\
					THERMAL_VOTEMNG_MAX_WORD,			\
					VOTE_MNG_MSG_SYNC);				\
		if (ret) {								\
			dev_err(dev, "votemng msg send error");				\
			return 0;							\
		}									\
		return count;								\
	}										\
	static DEVICE_ATTR(_name, 0644, _name##_show, _name##_store)

create_sysfs_lpc_var(throttle, THERMAL_VAR_THROTTOLE);
create_sysfs_lpc_var(polling_delay, THERMAL_VAR_POOLING_DELAY);
create_sysfs_lpc_var(zonethrottle, THERMAL_VAR_ZONETHROTTLE);
create_sysfs_lpc_var(zoneenable, THERMAL_VAR_ZONEENABLE);
create_sysfs_lpc_var(ddr_max_cstate, THERMAL_VAR_DDR_MAX_CSTATE);
create_sysfs_lpc_var(zonetstub, THERMAL_VAR_ZONETSTUB);

static struct attribute *lpc_device_attrs[] = {
	&dev_attr_polling_delay.attr,
	&dev_attr_throttle.attr,
	&dev_attr_zonethrottle.attr,
	&dev_attr_zoneenable.attr,
	&dev_attr_ddr_max_cstate.attr,
	&dev_attr_zonetstub.attr,
	NULL,
};

static const struct attribute_group lpc_device_attr_group = {
	.attrs = lpc_device_attrs,
};

static const struct attribute_group *lpc_device_attr_groups[] = {
	&lpc_device_attr_group,
	NULL,
};

int xr_thermal_lpc_sysfs_setup(struct xr_thermal_data *data)
{
	int ret;

	/* create lpc device*/
	ret = dev_set_name(&data->lpc_dev, "lpc");
	if (ret)
		return ret;

	data->lpc_dev.class = data->class;
	data->lpc_dev.groups = lpc_device_attr_groups;

	return device_register(&data->lpc_dev);
}

int xr_thermal_lpc_sysfs_teardown(struct xr_thermal_data *data)
{
	device_unregister(&data->lpc_dev);
	return 0;
}
