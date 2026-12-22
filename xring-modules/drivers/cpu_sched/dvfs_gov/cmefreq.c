// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt) "cmefreq: " fmt

#include <linux/device.h>
#include <linux/kstrtox.h>
#include <linux/limits.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/platform_device.h>
#include <linux/types.h>
#include <linux/of_platform.h>

#include "dvfs_gov.h"

#define INTVAL_MIN		2000 /* us */
#define INTVAL_MAX		12000 /* us */
#define ENABLE_MAX		1
#define RATIO_MAX		U16_MAX

enum {
	ENABLE,
	RATIO,
	INTVAL,
	PARA_TYPE_NUM,
};

enum cmefreq_type {
	CMEFREQ_DEV,
	CMEFREQ_MON,
};

struct cmefreq_spec {
	enum cmefreq_type type;
};

struct cmefreq_mon {
	u8 cluster_id;
	u16 paras[PARA_TYPE_NUM];
};

struct cmefreq {
	struct mutex mutex;
	struct cmefreq_mon *mon;
	u16 interval_us;
	u8 inited;
};

static struct cmefreq g_cmefreq;

static ssize_t interval_store(struct device *dev,
			      struct device_attribute *attr,
			      const char *buf,
			      size_t count)
{
	struct vote_msg msg = {0};
	unsigned long interval_us;
	int ret = 0;

	if (kstrtoul(buf, 0, &interval_us)) {
		dev_err(dev, "parse interval failed\n");
		return -EINVAL;
	}
	if (interval_us > INTVAL_MAX || interval_us < INTVAL_MIN) {
		dev_err(dev, "invalid value[%lu] for interval sys node\n",
			interval_us);
		return -EINVAL;
	}
	mutex_lock(&g_cmefreq.mutex);
	if (g_cmefreq.interval_us != interval_us) {
		msg.dev_type = CMEFREQ;
		msg.value = interval_us;
		msg.para_type = INTVAL;
		msg.msg_type = SET_TYPE;
		ret = dvfs_gov_msg_trans((struct vote_msg *)&msg);
		if (ret < 0)
			dev_err(dev, "dvfs gov msg send failed, err:%d\n", ret);
		else
			g_cmefreq.interval_us = interval_us;
	}
	mutex_unlock(&g_cmefreq.mutex);

	return ret < 0 ? ret : count;
}

static ssize_t interval_show(struct device *dev,
			     struct device_attribute *attr,
			     char *buf)
{
	struct vote_msg msg = {0};
	u32 interval_us = 0U;
	int ret;

	mutex_lock(&g_cmefreq.mutex);
	if (g_cmefreq.interval_us == 0) {
		msg.dev_type = CMEFREQ;
		msg.para_type = INTVAL;
		msg.msg_type = GET_TYPE;
		ret = dvfs_gov_msg_trans((struct vote_msg *)&msg);
		if (ret < 0) {
			dev_err(dev, "vote mng msg send failed, err:%d\n", ret);
			mutex_unlock(&g_cmefreq.mutex);
			return ret;
		}
		g_cmefreq.interval_us = msg.value;
	}
	interval_us = g_cmefreq.interval_us;
	mutex_unlock(&g_cmefreq.mutex);

	return snprintf(buf, PAGE_SIZE, "%s:%dus\n", "interval", interval_us);
}

static inline int cmefreq_vote_msg_func(u8 para_type, u8 msg_type, u16 value,
				       struct cmefreq_mon *mon,
				       struct vote_msg *msg)
{
	msg->dev_type = CMEFREQ;
	msg->para_type = para_type;
	msg->msg_type = msg_type;
	msg->cluster_id = mon->cluster_id;

	if (msg_type == SET_TYPE)
		msg->value = value;

	return dvfs_gov_msg_trans((struct vote_msg *)msg);
}

#define SYS_STORE(name, sys_type) \
static ssize_t name##_store(struct device *dev,\
			    struct device_attribute *attr,\
			    const char *buf,\
			    size_t count)\
{\
	struct cmefreq_mon *mon = NULL;\
	struct vote_msg msg = {0};\
	unsigned long value;\
	int ret = 0;\
	if (kstrtoul(buf, 0, &value) != 0) { \
		dev_err(dev, "parse %s failed\n", #name);\
		return -EINVAL;\
	} \
	if (value > sys_type##_MAX) {\
		dev_err(dev, "invalid value[%lu] for %s\n", value, #name);\
		return -EINVAL;\
	} \
	mon = dev_get_drvdata(dev);\
	mutex_lock(&g_cmefreq.mutex);\
	if (mon->paras[sys_type] != value) { \
		ret = cmefreq_vote_msg_func(sys_type, SET_TYPE, value,\
					   mon, &msg);\
		if (ret < 0)\
			dev_err(dev, "vote msg func failed, err:%d\n", ret);\
		else\
			mon->paras[sys_type] = value;\
	} \
	mutex_unlock(&g_cmefreq.mutex);\
	return ret < 0 ? ret : count;\
}

#define SYS_SHOW(name, sys_type) \
static ssize_t name##_show(struct device *dev,\
			   struct device_attribute *attr,\
			   char *buf)\
{\
	struct cmefreq_mon *mon = NULL;\
	struct vote_msg msg = {0};\
	u32 value;\
	int ret;\
	mon = dev_get_drvdata(dev);\
	mutex_lock(&g_cmefreq.mutex);\
	if (mon->paras[sys_type] == 0 && sys_type != ENABLE) { \
		ret = cmefreq_vote_msg_func(sys_type, GET_TYPE, 0, mon, &msg);\
		if (ret < 0) { \
			dev_err(dev, "vote mng query failed, err:%d\n", ret);\
			mutex_unlock(&g_cmefreq.mutex);\
			return ret;\
		} \
		mon->paras[sys_type] = msg.value;\
	} \
	value = mon->paras[sys_type];\
	mutex_unlock(&g_cmefreq.mutex);\
	return snprintf(buf, PAGE_SIZE, "%s:%d\n", #name, value);\
}

SYS_STORE(enable, ENABLE)
SYS_SHOW(enable, ENABLE)
SYS_STORE(ratio, RATIO)
SYS_SHOW(ratio, RATIO)

static DEVICE_ATTR(interval, NODE_MODE_RW,
		   interval_show, interval_store);
static DEVICE_ATTR(enable, NODE_MODE_RW,
		   enable_show, enable_store);
static DEVICE_ATTR(ratio, NODE_MODE_RW,
		   ratio_show, ratio_store);

static struct attribute *cmefreq_attrs[] = {
	&dev_attr_enable.attr,
	&dev_attr_ratio.attr,
	NULL,
};

static struct attribute_group cmefreq_attr_group = {
	.attrs = cmefreq_attrs,
};

static int cmefreq_mon_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct cmefreq_mon *mon = NULL;
	u32 cluster_id;

	mon = dev_get_drvdata(dev->parent);
	if (mon == NULL) {
		dev_err(dev, "cmefreq mon is not inited\n");
		return -EINVAL;
	}
	if (of_property_read_u32(dev->of_node, "cluster_id", &cluster_id)) {
		dev_err(dev, "cluster_id is misssing\n");
		return -EINVAL;
	}
	if (cluster_id >= get_cluster_num()) {
		dev_err(dev, "invalid cluster id[%u]\n", cluster_id);
		return -EINVAL;
	}
	mon[cluster_id].cluster_id = cluster_id;
	platform_set_drvdata(pdev, &mon[cluster_id]);
	(void)sysfs_create_group(&dev->kobj, &cmefreq_attr_group);

	return 0;
}

static int cmefreq_dev_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	u32 count;

	if (g_cmefreq.inited) {
		dev_err(dev, "only one cmefreq device allowed\n");
		return -ENODEV;
	}
	g_cmefreq.inited = 1U;
	mutex_init(&g_cmefreq.mutex);
	count = of_get_available_child_count(dev->of_node);
	if (count != get_cluster_num()) {
		dev_err(dev, "Invalid cmefreq mon count[%d]\n", count);
		return -EINVAL;
	}
	g_cmefreq.mon = devm_kzalloc(dev, sizeof(struct cmefreq_mon) * count, GFP_KERNEL);
	if (g_cmefreq.mon == NULL) {
		dev_err(dev, "alloc cmefreq mon failed\n");
		return -ENOMEM;
	}
	(void)sysfs_create_file(&dev->kobj, &dev_attr_interval.attr);
	platform_set_drvdata(pdev, g_cmefreq.mon);
	of_platform_populate(dev->of_node, NULL, NULL, dev);

	return 0;
}

static int cmefreq_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	const struct cmefreq_spec *spec = of_device_get_match_data(dev);
	int ret = 0;

	if (spec == NULL) {
		dev_err(dev, "cmefreq spec is empty\n");
		return -EINVAL;
	}

	switch (spec->type) {
	case CMEFREQ_DEV:
		ret = cmefreq_dev_probe(pdev);
		break;
	case CMEFREQ_MON:
		ret = cmefreq_mon_probe(pdev);
		break;
	default:
		dev_err(dev, "Invalid cmefreq spec type:%u\n", spec->type);
		ret = -EINVAL;
		break;
	}

	return ret;
}

static const struct cmefreq_spec spec[] = {
	[0] = { CMEFREQ_DEV },
	[1] = { CMEFREQ_MON },
};

static const struct of_device_id g_cmefreq_match_table[] = {
	{
		.compatible = "xring,cmefreq",
		.data = &spec[0],
	},
	{
		.compatible = "xring,cmefreq-mon",
		.data = &spec[1],
	},
	{
	},
};

static struct platform_driver g_cmefreq_driver = {
	.probe = cmefreq_probe,
	.driver = {
		.name = "cmefreq",
		.owner = THIS_MODULE,
		.of_match_table = g_cmefreq_match_table,
	},
};

int cmefreq_init(void)
{
	return platform_driver_register(&g_cmefreq_driver);
}

MODULE_AUTHOR("Deyuan Liu <liudeyuan@xiaomi.com>");
MODULE_DESCRIPTION("XRing Cmefreq Driver");
MODULE_LICENSE("GPL v2");
