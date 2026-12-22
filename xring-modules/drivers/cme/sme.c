// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#include <linux/cpu.h>
#include <linux/cgroup.h>
#include <asm/sysreg.h>
#include <trace/hooks/fpsimd.h>
#include "soc/xring/sched.h"
#include "sme.h"
#include "trace.h"

/* SMPRI */
#define MAX_PRIORITY		15
#define CGROUP_MAX		50
#define PATH_LEN		50

static int cpu_priority[NR_CPUS];
static int cpuset_priority[CGROUP_MAX];

#define TASK_SMPRI_DATA(p)                                                \
	(((struct xr_task_struct *)(p->android_vendor_data1))->smpri)

/* Reg Operations */
static void __read_smpri(void *arg)
{
	u64 *priority = (u64 *)arg;

	*priority = read_sysreg_s(SYS_SMPRI_EL1);
}

static void __write_smpri(void *arg)
{
	u32 *priority = (u32 *)arg;

	write_sysreg_s(*priority, SYS_SMPRI_EL1);
}

/* SME Priority */
static inline int sme_get_cpu_priority(int cpu)
{
	if (!cpu_possible(cpu))
		return -1;

	return cpu_priority[cpu] - 1;
}

static inline void sme_set_cpu_priority(int cpu, int priority)
{
	cpu_priority[cpu] = priority + 1;
}

static inline int sme_get_cpuset_priority(int cpuset)
{
	if (cpuset >= CGROUP_MAX)
		return -1;

	return cpuset_priority[cpuset] - 1;
}

static inline void sme_set_cpuset_priority(int cpuset, int priority)
{
	if (cpuset >= CGROUP_MAX)
		return;

	cpuset_priority[cpuset] = priority + 1;
}

static inline int sme_get_task_priority(struct task_struct *task)
{
	return TASK_SMPRI_DATA(task) - 1;
}

static inline void sme_set_task_priority(struct task_struct *task, int priority)
{
	TASK_SMPRI_DATA(task) = priority + 1;
}

static u32 sme_get_priority(struct task_struct *task)
{
	int priority;

	priority = sme_get_task_priority(task);
	if (priority >= 0)
		return priority;

	priority = sme_get_cpuset_priority(task_css(task, cpuset_cgrp_id)->id);
	if (priority >= 0)
		return priority;

	priority = sme_get_cpu_priority(smp_processor_id());
	if (priority >= 0)
		return priority;

	return 0;
}

static void sme_context_switch(void __always_unused *data,
				struct task_struct *prev,
				struct task_struct *next)
{
	u32 priority;

	priority = sme_get_priority(next);
	__write_smpri(&priority);

	trace_sme_context_switch(task_cpu(next),
		task_pid_nr(prev), task_pid_nr(next),
		sme_get_priority(prev), priority);
}

static int __sme_iter_cgrp_children(struct cgroup_subsys_state *css_root,
					const char *str, int *cgroup_id)
{
	struct cgroup_subsys_state *child = NULL;
	char buf[PATH_LEN] = { 0 };
	int indicator = -1;
	int path_length = 0;

	list_for_each_entry_rcu(child, &css_root->children, sibling) {
		if (!child || !child->cgroup)
			continue;

		path_length = cgroup_path(child->cgroup, buf, PATH_LEN);
		if (path_length < 0 || path_length >= PATH_LEN) {
			pr_err("cgroup get path error, errorcode = %d\n",
			       path_length);
			return path_length;
		}

		indicator = strncmp(buf + 1, str, path_length);
		if (indicator == 0) {
			*cgroup_id = child->id;
			return 0;
		}
	}

	pr_warn("%s not found cgroupid\n", str);
	return 0;
}

static int sme_get_cgroup_id(const char *path_str, int *cgroup_id)
{
	struct cgroup_subsys_state *css = NULL;
	struct cgroup *cgroup = NULL;
	int ret = 0;

	if (IS_ERR_OR_NULL(path_str) || IS_ERR_OR_NULL(cgroup_id)) {
		pr_err("Input ptr Error\n");
		return -EINVAL;
	}

	rcu_read_lock();
	/*
	 * cgroup_get_from_path() would be much cleaner, but that seems to be v2
	 * only. Getting current's cgroup is only a means to get a cgroup handle,
	 * use that to get to the root. Clearly doesn't work if several roots
	 * are involved.
	 */
	cgroup = task_cgroup(current, cpuset_cgrp_id);
	if (IS_ERR_OR_NULL(cgroup)) {
		ret = PTR_ERR(cgroup);
		goto out_unlock;
	}

	cgroup = &cgroup->root->cgrp;
	css = rcu_dereference(cgroup->subsys[cpuset_cgrp_id]);
	if (IS_ERR_OR_NULL(css)) {
		ret = -ENOENT;
		goto out_unlock;
	}

	ret = __sme_iter_cgrp_children(css, path_str, cgroup_id);

out_unlock:
	if (ret < 0)
		pr_err("get cgroup id Error, errorcode = %d\n", ret);
	rcu_read_unlock();

	return ret;
}

static int sme_get_cgroup_path(char *path, int size, int cgroup_id)
{
	struct cgroup_subsys_state *css = NULL;
	struct cgroup_subsys_state *child = NULL;
	struct cgroup *cgroup = NULL;
	int ret = 0;

	if (IS_ERR_OR_NULL(path)) {
		pr_err("Input ptr Error\n");
		return -EINVAL;
	}

	rcu_read_lock();
	/*
	 * cgroup_get_from_path() would be much cleaner, but that seems to be v2
	 * only. Getting current's cgroup is only a means to get a cgroup handle,
	 * use that to get to the root. Clearly doesn't work if several roots
	 * are involved.
	 */
	cgroup = task_cgroup(current, cpuset_cgrp_id);
	if (IS_ERR_OR_NULL(cgroup)) {
		ret = PTR_ERR(cgroup);
		goto out_unlock;
	}

	cgroup = &cgroup->root->cgrp;
	css = rcu_dereference(cgroup->subsys[cpuset_cgrp_id]);
	if (IS_ERR_OR_NULL(css)) {
		ret = -ENOENT;
		goto out_unlock;
	}

	ret = -ENOENT;
	list_for_each_entry_rcu(child, &css->children, sibling) {
		if (!child || !child->cgroup)
			continue;

		if (child->id == cgroup_id) {
			cgroup_path(child->cgroup, path, size);
			ret = 0;
			break;
		}
	}

out_unlock:
	rcu_read_unlock();

	return ret;
}

static ssize_t show_cpu_priority(struct device *dev,
			struct device_attribute *attr,
			char *buf)
{
	int cpu;
	ssize_t count = 0;
	u64 priority;

	for_each_online_cpu(cpu) {
		smp_call_function_single(cpu, __read_smpri, &priority, true);
		count += scnprintf(buf + count, PAGE_SIZE - count, "cpu%d: %llu\n", cpu, priority);
	}

	return count;
}

static ssize_t store_cpu_priority(struct device *dev,
				struct device_attribute *attr,
				const char *buf,
				size_t count)
{
	int cpu;
	u64 priority;

	if (sscanf(buf, "%d %llu\n", &cpu, &priority) != 2)
		return -EINVAL;

	if (priority > MAX_PRIORITY || !cpu_possible(cpu))
		return -EINVAL;

	sme_set_cpu_priority(cpu, priority);

	return count;
}

static ssize_t store_cpuset_priority(struct device *dev,
				struct device_attribute *attr,
				const char *buf,
				size_t count)
{
	int err;
	int cgrp_id;
	char path[PATH_LEN] = {0};
	u32 priority;

	if (sscanf(buf, "%49s %u\n", path, &priority) != 2)
		return -EINVAL;

	if (priority > MAX_PRIORITY)
		return -EINVAL;

	err = sme_get_cgroup_id(path, &cgrp_id);
	if (err)
		return err;

	if (cgrp_id > CGROUP_MAX)
		return -EINVAL;

	sme_set_cpuset_priority(cgrp_id, priority);

	return count;
}

static ssize_t store_task_priority(struct device *dev,
			   struct device_attribute *attr,
			   const char *buf,
			   size_t count)
{
	int pid;
	u32 priority;
	struct task_struct *task;

	if (sscanf(buf, "%d %u\n", &pid, &priority) != 2)
		return -EINVAL;

	if (priority > MAX_PRIORITY)
		return -EINVAL;

	rcu_read_lock();
	task = find_task_by_vpid((pid_t)pid);
	if (IS_ERR_OR_NULL(task)) {
		rcu_read_unlock();
		pr_err("pid not found\n");
		return -EINVAL;
	}

	get_task_struct(task);
	rcu_read_unlock();

	sme_set_task_priority(task, priority);

	put_task_struct(task);

	return count;
}

int look_pid;

static ssize_t show_look_priority(struct device *dev,
			struct device_attribute *attr,
			char *buf)
{
	int priority;
	char path[PATH_LEN];
	ssize_t offset;
	struct task_struct *task;

	rcu_read_lock();
	task = find_task_by_vpid((pid_t)look_pid);
	if (IS_ERR_OR_NULL(task)) {
		rcu_read_unlock();
		pr_err("pid not found\n");
		return -EINVAL;
	}

	get_task_struct(task);
	rcu_read_unlock();

	priority = sme_get_task_priority(task);
	offset = scnprintf(buf, PAGE_SIZE, "task %s: %d\n", task->comm, priority);

	cgroup_path(task_cgroup(task, cpuset_cgrp_id), path, PATH_LEN);
	priority = sme_get_cpuset_priority(task_css(task, cpuset_cgrp_id)->id);
	offset += scnprintf(buf + offset, PAGE_SIZE - offset, "cgroup %s: %d\n", path, priority);

	priority = sme_get_cpu_priority(task_cpu(task));
	offset += scnprintf(buf + offset, PAGE_SIZE - offset, "cpu%u: %d\n", task_cpu(task), priority);

	put_task_struct(task);

	return offset;
}

static ssize_t store_look_priority(struct device *dev,
				struct device_attribute *attr,
				const char *buf,
				size_t count)
{
	if (kstrtoint(buf, 0, &look_pid) != 0)
		return -EINVAL;

	return count;
}

static ssize_t show_dump_config(struct device *dev,
				struct device_attribute *attr,
				char *buf)
{
	int ret;
	ssize_t offset = 0;
	int priority;
	int cpu;
	char path[PATH_LEN];

	for_each_possible_cpu(cpu) {
		priority = sme_get_cpu_priority(cpu);
		if (priority < 0)
			continue;

		offset += scnprintf(buf + offset, PAGE_SIZE - offset, "cpu%u: %d\n", cpu, priority);
	}

	for (int grp_id = 0; grp_id < CGROUP_MAX; grp_id++) {
		priority = sme_get_cpuset_priority(grp_id);
		if (priority < 0)
			continue;

		ret = sme_get_cgroup_path(path, PATH_LEN, grp_id);
		if (ret)
			continue;

		offset += scnprintf(buf + offset, PAGE_SIZE - offset, "cgroup %s: %d\n", path, priority);
	}

	return offset;
}

#define sme_attr_ro(_name) \
	DEVICE_ATTR(_name, 0644, show_##_name, NULL)
#define sme_attr_wo(_name) \
	DEVICE_ATTR(_name, 0644, NULL, store_##_name)
#define sme_attr_rw(_name) \
	DEVICE_ATTR(_name, 0644, show_##_name, store_##_name)

sme_attr_rw(cpu_priority);
sme_attr_wo(cpuset_priority);
sme_attr_wo(task_priority);
sme_attr_rw(look_priority);
sme_attr_ro(dump_config);

static struct attribute *cpu_attrs[] = {
	&dev_attr_cpu_priority.attr,
	&dev_attr_cpuset_priority.attr,
	&dev_attr_task_priority.attr,
	&dev_attr_look_priority.attr,
	&dev_attr_dump_config.attr,
	NULL,
};

static const struct attribute_group cpu_group = {
	.attrs = cpu_attrs,
	.name = "sme"
};

int sme_init(void)
{
	int ret;
	struct device *root;

	root = bus_get_dev_root(&cpu_subsys);
	if (!root)
		return -ENODEV;

	ret = sysfs_create_group(&root->kobj, &cpu_group);
	if (ret) {
		pr_err("failed to create sme group!\n");
		return ret;
	}

	put_device(root);

	ret = register_trace_android_vh_is_fpsimd_save(sme_context_switch, NULL);
	if (ret) {
		pr_err("failed to register sme_context_switch!\n");
		sysfs_remove_group(&root->kobj, &cpu_group);
		return ret;
	}

	return 0;
}
