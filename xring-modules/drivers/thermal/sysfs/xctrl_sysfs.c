// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#include <linux/version.h>
#include <linux/limits.h>
#include <linux/miscdevice.h>
#include <linux/kobject.h>
#include <linux/cpumask.h>
#include <linux/spinlock.h>
#include <dt-bindings/xring/common/tsens/tsens_comm.h>
#include "../xr_soc_tm.h"


struct xctrl_zone {
	const char *name;
	uint32_t zone_id;
	uint32_t wr_only;
	struct kobject kobj;
	struct xr_thermal_data *data;
};

struct xctrl_zone_attr {
	struct attribute attr;
	ssize_t (*show)(struct xctrl_zone *zone, char *buf);
	ssize_t (*store)(struct xctrl_zone *zone, const char *buf, size_t count);
};

#define to_xctrl_zone_data(val)		container_of(val, struct xctrl_zone, kobj)
#define to_xctrl_zone_attr(val)		container_of(val, struct xctrl_zone_attr, attr)

#define XCTRL_ZONE_ATTR(_name, ops)										\
	static ssize_t _name##_show(struct xctrl_zone *zone, char *buf)						\
	{													\
		int ret;											\
		struct xr_thermal_data *data = zone->data;							\
		uint32_t msg[THERMAL_VOTEMNG_MAX_WORD];								\
														\
		if (!data || !data->votemng || zone->wr_only)							\
			return sprintf(buf, "NAN");								\
		msg[THERMAL_VOTEMNG_CMD_WORD] = THERMAL_VOTEMNG_CMD_GET_VAR;					\
		msg[THERMAL_VOTEMNG_P1_WORD] = zone->zone_id;							\
		msg[THERMAL_VOTEMNG_P2_WORD] = ops;								\
		ret = vote_mng_msg_send(data->votemng, msg, THERMAL_VOTEMNG_MAX_WORD, VOTE_MNG_MSG_SYNC);	\
		if (ret)											\
			return sprintf(buf, "ERR");;								\
		return sprintf(buf, "%d\n", msg[THERMAL_VOTEMNG_RET_WORD]);					\
	}													\
	static ssize_t _name##_store(struct xctrl_zone *zone, const char *buf, size_t count)			\
	{													\
		int ret;											\
		int val;											\
		struct xr_thermal_data *data = zone->data;							\
		uint32_t msg[THERMAL_VOTEMNG_MAX_WORD];								\
														\
		if (!data || !data->votemng)									\
			return -EINVAL;										\
		if (kstrtos32(buf, 10, &val) != 0)								\
			return -EINVAL;										\
		msg[THERMAL_VOTEMNG_CMD_WORD] = THERMAL_VOTEMNG_CMD_SET_VAR;					\
		msg[THERMAL_VOTEMNG_P1_WORD] = zone->zone_id;							\
		msg[THERMAL_VOTEMNG_P2_WORD] = ops;								\
		msg[THERMAL_VOTEMNG_P3_WORD] = (uint32_t)val;							\
		ret = vote_mng_msg_send(data->votemng, msg, THERMAL_VOTEMNG_MAX_WORD, VOTE_MNG_MSG_SYNC);	\
		if (ret)											\
			return ret;										\
		return count;											\
	}													\
	static struct xctrl_zone_attr ctrl_attr_##_name = __ATTR(_name, 0644, _name##_show, _name##_store)	\

XCTRL_ZONE_ATTR(enable, THERMAL_PROTO_ZONE_ACTIVE);
XCTRL_ZONE_ATTR(stub, THERMAL_PROTO_ZONE_STUB);
XCTRL_ZONE_ATTR(stub_temp, THERMAL_PROTO_ZONE_STUB_TEMP);
XCTRL_ZONE_ATTR(active_poll_us, THERMAL_PROTO_ZONE_ACTIVE_POLLING);
XCTRL_ZONE_ATTR(passive_poll_us, THERMAL_PROTO_ZONE_PASSIVE_POLLING);
XCTRL_ZONE_ATTR(active_temp, THERMAL_PROTO_ZONE_TRIP_UPTHRES);
XCTRL_ZONE_ATTR(passive_temp, THERMAL_PROTO_ZONE_TRIP_DNTHRES);
XCTRL_ZONE_ATTR(tar_temp, THERMAL_PROTO_ZONE_TRIP_TAR);


static struct xctrl_zone zones[] = {
	{.name = "hot", .zone_id = THERMAL_ZONE_ID_HOT,},
	{.name = "cold", .zone_id = THERMAL_ZONE_ID_COLD,},
	{.name = "cpub", .zone_id = THERMAL_ZONE_ID_CPUB,},
	{.name = "cme", .zone_id = THERMAL_ZONE_ID_CME,},
	{.name = "cpum", .zone_id = THERMAL_ZONE_ID_CPUM,},
	{.name = "gpu", .zone_id = THERMAL_ZONE_ID_GPU,},
	{.name = "npu", .zone_id = THERMAL_ZONE_ID_NPU,},
	{.name = "sys", .zone_id = THERMAL_ZONE_ID_SYS,},
	{.name = "all", .wr_only = 1, .zone_id = THERMAL_ZONE_ALL,},
};

static struct attribute *ctrl_attrs[] = {
	&ctrl_attr_enable.attr,
	&ctrl_attr_stub.attr,
	&ctrl_attr_stub_temp.attr,
	&ctrl_attr_active_poll_us.attr,
	&ctrl_attr_passive_poll_us.attr,
	&ctrl_attr_active_temp.attr,
	&ctrl_attr_passive_temp.attr,
	&ctrl_attr_tar_temp.attr,
	NULL,
};
ATTRIBUTE_GROUPS(ctrl);


static ssize_t xctrl_zone_show(struct kobject *kobj, struct attribute *attr, char *buf)
{
	struct xctrl_zone *zone = to_xctrl_zone_data(kobj);
	struct xctrl_zone_attr *ctrl_attr = to_xctrl_zone_attr(attr);
	ssize_t ret = -EIO;

	if (ctrl_attr->show)
		ret = ctrl_attr->show(zone, buf);

	return ret;
}

static ssize_t xctrl_zone_store(struct kobject *kobj, struct attribute *attr, const char *buf, size_t count)
{
	struct xctrl_zone *zone = to_xctrl_zone_data(kobj);
	struct xctrl_zone_attr *ctrl_attr = to_xctrl_zone_attr(attr);
	ssize_t ret = -EIO;

	if (ctrl_attr->store)
		ret = ctrl_attr->store(zone, buf, count);

	return ret;
}

/* xctrl device attribute */
#define create_sysfs_xctrl_var(_name, _id, _ops)					\
	static ssize_t									\
	_name##_show(struct device *dev, struct device_attribute *devattr, char *buf)	\
	{										\
		s32 val;								\
		int ret;								\
		uint32_t msg[THERMAL_VOTEMNG_MAX_WORD];					\
		struct xr_thermal_data *data;						\
											\
		data = xctrl_to_xr_thermal_data(dev);					\
		if (!data || !data->votemng)						\
			return sprintf(buf, "NAN");					\
		msg[THERMAL_VOTEMNG_CMD_WORD] = THERMAL_VOTEMNG_CMD_GET_VAR;		\
		msg[THERMAL_VOTEMNG_P1_WORD] = _id;					\
		msg[THERMAL_VOTEMNG_P2_WORD] = _ops;					\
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
		data = xctrl_to_xr_thermal_data(dev);					\
		if (data == NULL || data->votemng == NULL)				\
			return -EINVAL;							\
		msg[THERMAL_VOTEMNG_CMD_WORD] = THERMAL_VOTEMNG_CMD_SET_VAR;		\
		msg[THERMAL_VOTEMNG_P1_WORD] = _id;					\
		msg[THERMAL_VOTEMNG_P2_WORD] = _ops;					\
		msg[THERMAL_VOTEMNG_P3_WORD] = (uint32_t)val;				\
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

create_sysfs_xctrl_var(ddr_max_cstate, THERMAL_ZONE_ID_SYS, THERMAL_PROTO_DDR_MAX_STATE);

static struct attribute *xctrl_device_attrs[] = {
	&dev_attr_ddr_max_cstate.attr,
	NULL,
};

static const struct attribute_group xctrl_device_attr_group = {
	.attrs = xctrl_device_attrs,
};

static const struct attribute_group *xctrl_device_attr_groups[] = {
	&xctrl_device_attr_group,
	NULL,
};

static const struct sysfs_ops xctrl_zone_sysfs_ops = {
	.show	= xctrl_zone_show,
	.store	= xctrl_zone_store,
};

static struct kobj_type xctrl_zone_ktype = {
	.sysfs_ops = &xctrl_zone_sysfs_ops,
	.default_groups = ctrl_groups,
};

static void xctrl_zone_set_data(struct xctrl_zone *zone, struct xr_thermal_data *data)
{
	zone->data = data;
}


/* ------------------------------------------------------------------ */

int xr_thermal_xctrl_sysfs_setup(struct xr_thermal_data *data)
{
	int ret, i;

	/* create xctrl device*/
	ret = dev_set_name(&data->xctrl_dev, "xctrl");
	if (ret)
		return ret;

	data->xctrl_dev.class = data->class;
	data->xctrl_dev.groups = xctrl_device_attr_groups;
	ret = device_register(&data->xctrl_dev);
	if (ret)
		return ret;

	for (i = 0; i < ARRAY_SIZE(zones); i++) {
		xctrl_zone_set_data(&zones[i], data);
		if (kobject_init_and_add(&zones[i].kobj, &xctrl_zone_ktype, &data->xctrl_dev.kobj, zones[i].name))
			dev_err(&data->xctrl_dev, "failed to create xctrl zone %s\n", zones[i].name);
	}

	return 0;
}

int xr_thermal_xctrl_sysfs_teardown(struct xr_thermal_data *data)
{
	device_unregister(&data->xctrl_dev);
	return 0;
}
