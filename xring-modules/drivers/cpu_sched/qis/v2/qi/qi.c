// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#define pr_fmt(fmt) "qi: " fmt

#include <linux/compiler.h>
#include <linux/kobject.h>
#include <linux/module.h>
#include <linux/notifier.h>
#include <linux/printk.h>
#include <linux/types.h>
#include <soc/xring/perf_actuator.h>

#include "../../qi_internal.h"

int register_qievent_notifier(struct notifier_block *nb)
{
	return 0;
}
EXPORT_SYMBOL_GPL(register_qievent_notifier);

int unregister_qievent_notifier(struct notifier_block *nb)
{
	return 0;
}
EXPORT_SYMBOL_GPL(unregister_qievent_notifier);

void update_static_prio(struct task_struct *task, int prio, int vip_prio)
{
	return;
}
EXPORT_SYMBOL_GPL(update_static_prio);

u32 get_static_qos_lvl(struct task_struct *task)
{
	return 0;
}
EXPORT_SYMBOL_GPL(get_static_qos_lvl);

int get_task_prio(struct task_struct *task)
{
	return 0;
}
EXPORT_SYMBOL_GPL(get_task_prio);

u32 get_qos_lvl(struct task_struct *task)
{
	return 0;
}
EXPORT_SYMBOL_GPL(get_qos_lvl);

bool is_qos_task(struct task_struct *task)
{
	return false;
}
EXPORT_SYMBOL_GPL(is_qos_task);

int get_proc_static_qos_lvl(struct task_struct *task)
{
	return 0;
}
EXPORT_SYMBOL_GPL(get_proc_static_qos_lvl);

static int qi_set_qos(void __user *uarg)
{
	return 0;
}

static int qi_get_qos_by_tid(void __user *uarg)
{
	return 0;
}

static int qi_get_qos_by_pid(void __user *uarg)
{
	return 0;
}

static int qi_set_async_binder(void __user *uarg)
{
	return 0;
}

static ssize_t inherit_enable_store(struct kobject *kobj,
				    struct kobj_attribute *attr,
				    const char *buf, size_t count)
{
	return count;
}

static ssize_t inherit_enable_show(struct kobject *kobj,
				   struct kobj_attribute *attr, char *buf)
{
	return 0;
}

#define SYS_MODE	0640
static struct kobj_attribute inherit_enable_attr = __ATTR(inherit_enable,
							  SYS_MODE,
							  inherit_enable_show,
							  inherit_enable_store);

static struct attribute *qi_attrs[] = {
	&inherit_enable_attr.attr,
	NULL,
};

static struct attribute_group qi_attr_group = {
	.attrs = qi_attrs,
};

#define CMD_SET_TID_QOS XR_FBT_W_CMD(SET_TID_QOS_EXT, struct task_conf_t)
#define CMD_GET_PID_QOS XR_FBT_RW_CMD(GET_PID_QOS_EXT, struct task_conf_t)
#define CMD_GET_TID_QOS XR_FBT_RW_CMD(GET_TID_QOS_EXT, struct task_conf_t)
#define CMD_SET_ASYNC_BINDER XR_FBT_W_CMD(SET_ASYNC_BINDER, struct task_conf_t)

static int __init qi_init(void)
{
	int err, ret = 0;
	u8 idx;
	struct kobject *qi_kobj = NULL;

	qi_kobj = kobject_create_and_add("qos_inherit", kernel_kobj);
	if (!qi_kobj)
		return -ENOMEM;

	ret = sysfs_create_group(qi_kobj, &qi_attr_group);
	if (ret) {
		pr_err("qi init: failed to create sys node\n");
		kobject_put(qi_kobj);
		return ret;
	}

	if (ret < 0) {
		sysfs_remove_group(qi_kobj, &qi_attr_group);
		kobject_put(qi_kobj);
	} else {
		register_xr_fbt(CMD_SET_TID_QOS, qi_set_qos);
		register_xr_fbt(CMD_GET_PID_QOS, qi_get_qos_by_pid);
		register_xr_fbt(CMD_GET_TID_QOS, qi_get_qos_by_tid);
		register_xr_fbt(CMD_SET_ASYNC_BINDER, qi_set_async_binder);
	}

	return ret;
}

module_init(qi_init);

MODULE_AUTHOR("Shaohua Fan <fanshaohua@xiaomi.com>");
MODULE_DESCRIPTION("XRing QOS inherit Driver");
MODULE_LICENSE("GPL v2");
MODULE_SOFTDEP("pre: perf-actuator sched-walt");
