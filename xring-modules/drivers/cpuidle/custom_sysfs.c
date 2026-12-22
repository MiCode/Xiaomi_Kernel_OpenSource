// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2022-2024 XiaoMi, Inc.
 */

#define pr_fmt(fmt)	KBUILD_MODNAME ": " fmt

#include <linux/cpu.h>
#include <linux/cpuidle.h>
#include <linux/kobject.h>
#include <linux/mutex.h>
#include <linux/slab.h>
#include <linux/topology.h>
#include <linux/arm-smccc.h>
#include <soc/xring/xr_cpuidle.h>
#include <soc/xring/securelib/securec.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>

#include "custom_sysfs.h"
#include "custom_util.h"

struct custom_kobj *root_kobj;

struct cpumask cluster_map[CLUSTER_MAX];
enum algo_id cluster_algo[CLUSTER_MAX];
static struct custom_kobj *cluster_dir_kobj[CLUSTER_MAX];

static DEFINE_MUTEX(lock);


/* ── sysfs show/store callbacks and ops ──────────────────────────────────── */

#define to_state_dev(k) container_of(k, struct custom_kobj, kobj)->dev
#define to_state_drv(k) container_of(k, struct custom_kobj, kobj)->drv
#define to_state_idx(k) container_of(k, struct custom_kobj, kobj)->idx
#define to_cattr(a) container_of(a, struct custom_idle_attr, attr)

static ssize_t show(struct kobject *kobj, struct attribute *attr, char *buf)
{
	struct cpuidle_device *dev = to_state_dev(kobj);
	struct cpuidle_driver *drv = to_state_drv(kobj);
	int idx = to_state_idx(kobj);
	struct custom_idle_attr *cattr = to_cattr(attr);
	ssize_t ret = -EIO;

	if (cattr->show)
		ret = cattr->show(drv, dev, idx, buf);

	return ret;
}

static ssize_t store(struct kobject *kobj, struct attribute *attr,
		     const char *buf, size_t count)
{
	struct cpuidle_device *dev = to_state_dev(kobj);
	struct cpuidle_driver *drv = to_state_drv(kobj);
	int idx = to_state_idx(kobj);
	struct custom_idle_attr *cattr = to_cattr(attr);
	ssize_t ret = -EIO;

	if (cattr->store)
		ret = cattr->store(drv, dev, idx, buf, count);

	return ret;
}

const struct sysfs_ops custom_sysfs_ops = {
	.show	= show,
	.store	= store,
};

static void custom_kobj_release(struct kobject *kobj)
{
	kfree(container_of(kobj, struct custom_kobj, kobj));
}

struct kobj_type ktype_custom = {
	.release	= custom_kobj_release,
	.sysfs_ops	= &custom_sysfs_ops,
};

/* ── per-CPU sysfs attr show/store ───────────────────────────────────────── */

/*
 * Format one row: selected → [actual states] (reasons).
 * Each call appends one line to buf and returns bytes written.
 */
static ssize_t show_stat_row(struct custom_device *device,
			     int selected, int state_count,
			     char *buf, ssize_t off)
{
	int actual, reason;

	off += scnprintf(buf + off, PAGE_SIZE - off, "%2u:", selected);
	for (actual = 0; actual < state_count; actual++)
		off += scnprintf(buf + off, PAGE_SIZE - off, " %10u",
			device->stat.state_map[selected][actual]);

	off += scnprintf(buf + off, PAGE_SIZE - off, " (");
	for (reason = 0; reason < REASON_MAX; reason++)
		off += scnprintf(buf + off, PAGE_SIZE - off, " %10u",
			device->stat.reason_cnt[selected][reason]);
	off += scnprintf(buf + off, PAGE_SIZE - off, ")\n");

	return off;
}

static ssize_t show_stat(struct cpuidle_driver *drv,
			 struct cpuidle_device *dev,
			 int idx, char *buf)
{
	struct custom_device *device = per_cpu_ptr(&custom_idle_device, dev->cpu);
	ssize_t count = 0;
	int selected;

	for (selected = 0; selected < drv->state_count; selected++)
		count = show_stat_row(device, selected, drv->state_count, buf, count);

	return count;
}

/* write-only: clears all per-CPU stats */
static ssize_t store_stat(struct cpuidle_driver *drv,
			  struct cpuidle_device *dev,
			  int idx, const char *buf, size_t count)
{
	custom_clear_stat(dev->cpu);

	return count;
}

static void __cpu_set_ret_mode(void *arg)
{
	struct custom_device *device = (struct custom_device *)arg;
	struct arm_smccc_res res = {0};

	arm_smccc_smc(FID_BL31_CPU_SET_RET_MODE,
		device->ret.vpu, device->ret.wfe, device->ret.wfi, 0, 0, 0, 0,
		&res);
	if (res.a0 != 0)
		pr_err("failed to set retention mode!\n");
}

static void __cpu_get_ret_mode(void *arg)
{
	struct custom_device *device = (struct custom_device *)arg;
	struct arm_smccc_res res = {0};

	arm_smccc_smc(FID_BL31_CPU_GET_RET_MODE, 0, 0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0)
		pr_err("failed to get retention mode!\n");

	device->ret.vpu = res.a1;
	device->ret.wfe = res.a2;
	device->ret.wfi = res.a3;
}

static ssize_t show_ret_mode(struct cpuidle_driver *drv,
			struct cpuidle_device *dev,
			int idx, char *buf)
{
	struct custom_device *device = per_cpu_ptr(&custom_idle_device, dev->cpu);

	smp_call_function_single(dev->cpu, __cpu_get_ret_mode, device, true);

	return scnprintf(buf, PAGE_SIZE, "%d %d %d\n",
			device->ret.vpu, device->ret.wfe, device->ret.wfi);
}

static ssize_t store_ret_mode(struct cpuidle_driver *drv,
			struct cpuidle_device *dev,
			int idx, const char *buf, size_t count)
{
	struct custom_device *device = per_cpu_ptr(&custom_idle_device, dev->cpu);
	unsigned int vpu, wfe, wfi;

	if (sscanf(buf, "%u %u %u\n", &vpu, &wfe, &wfi) != 3)
		return -EINVAL;

	device->ret.vpu = vpu;
	device->ret.wfe = wfe;
	device->ret.wfi = wfi;

	smp_call_function_single(dev->cpu, __cpu_set_ret_mode, device, true);

	return count;
}

static ssize_t store_allowed_depth(struct cpuidle_driver *drv,
					  struct cpuidle_device *dev,
					  int idx, const char *buf, size_t count)
{
	unsigned int val;

	if (sscanf(buf, "%u\n", &val) != 1)
		return -EINVAL;

	client_depth[dev->cpu][IDLE_CLIENT_USER] = val;

	return count;
}

static ssize_t show_allowed_depth(struct cpuidle_driver *drv,
					 struct cpuidle_device *dev,
					 int idx, char *buf)
{
	return sprintf(buf, "%u\n", allowed_depth[dev->cpu]);
}

custom_idle_attr_rw(stat);
custom_idle_attr_rw(ret_mode);
custom_idle_attr_rw(allowed_depth);

static struct attribute *custom_cpu_attrs[] = {
	&attr_custom_stat.attr,
	&attr_custom_ret_mode.attr,
	&attr_custom_allowed_depth.attr,
	NULL
};
ATTRIBUTE_GROUPS(custom_cpu);

/* ── per-CPU state attrs (residency, latency) ────────────────────────────── */

static ssize_t show_residency(struct cpuidle_driver *drv,
			      struct cpuidle_device *dev,
			      int idx, char *buf)
{
	struct custom_config *cfg = per_cpu_ptr(&custom_idle_config, dev->cpu);

	return sprintf(buf, "%u\n", cfg->state[idx].residency_us);
}

/*
 * Writing residency or latency on any CPU silently propagates to all CPUs in
 * the same cluster.
 */
static ssize_t store_residency(struct cpuidle_driver *drv,
			       struct cpuidle_device *dev,
			       int idx, const char *buf, size_t count)
{
	int cluster = per_cpu_ptr(&custom_idle_device, dev->cpu)->cluster;
	unsigned int val;
	int cpu;

	if (idx < 0 || idx >= CPUIDLE_STATE_MAX)
		return -EINVAL;

	if (sscanf(buf, "%u\n", &val) != 1)
		return -EINVAL;

	mutex_lock(&lock);
	for_each_cpu(cpu, &cluster_map[cluster])
		per_cpu_ptr(&custom_idle_config, cpu)->state[idx].residency_us = val;
	mutex_unlock(&lock);

	return count;
}

static ssize_t show_latency(struct cpuidle_driver *drv,
			    struct cpuidle_device *dev,
			    int idx, char *buf)
{
	struct custom_config *cfg = per_cpu_ptr(&custom_idle_config, dev->cpu);

	return sprintf(buf, "%u\n", cfg->state[idx].latency_us);
}

static ssize_t store_latency(struct cpuidle_driver *drv,
			     struct cpuidle_device *dev,
			     int idx, const char *buf, size_t count)
{
	int cluster = per_cpu_ptr(&custom_idle_device, dev->cpu)->cluster;
	unsigned int val;
	int cpu;

	if (idx < 0 || idx >= CPUIDLE_STATE_MAX)
		return -EINVAL;

	if (sscanf(buf, "%u\n", &val) != 1)
		return -EINVAL;

	mutex_lock(&lock);
	for_each_cpu(cpu, &cluster_map[cluster])
		per_cpu_ptr(&custom_idle_config, cpu)->state[idx].latency_us = val;
	mutex_unlock(&lock);

	return count;
}

custom_idle_attr_rw(residency);
custom_idle_attr_rw(latency);

static struct attribute *custom_state_attrs[] = {
	&attr_custom_residency.attr,
	&attr_custom_latency.attr,
	NULL
};
ATTRIBUTE_GROUPS(custom_state);

/* ── cluster sysfs show/store ────────────────────────────────────────────── */

static ssize_t show_algorithm(struct cpuidle_driver *drv,
			      struct cpuidle_device *dev,
			      int cluster_id, char *buf)
{
	enum algo_id id = READ_ONCE(cluster_algo[cluster_id]);

	if (algo_ops[id])
		return scnprintf(buf, PAGE_SIZE, "%s\n", algo_ops[id]->name);

	return scnprintf(buf, PAGE_SIZE, "none\n");
}

static ssize_t store_algorithm(struct cpuidle_driver *drv,
			       struct cpuidle_device *dev,
			       int cluster_id, const char *buf, size_t count)
{
	enum algo_id new_algo;

	if (sysfs_streq(buf, "menu"))
		new_algo = ALGO_MENU;
	else if (sysfs_streq(buf, "mape"))
		new_algo = ALGO_MAPE;
	else
		return -EINVAL;

	if (!algo_ops[new_algo])
		return -EINVAL;

	mutex_lock(&lock);
	WRITE_ONCE(cluster_algo[cluster_id], new_algo);
	mutex_unlock(&lock);

	return count;
}

custom_idle_attr_rw(algorithm);

static struct attribute *cluster_attrs[] = {
	&attr_custom_algorithm.attr,
	NULL
};
ATTRIBUTE_GROUPS(cluster);

/* ── per-CPU kobject lifecycle ───────────────────────────────────────────── */

/**
 * custom_create_state_attr - create per-CPU and per-state sysfs directories
 * @drv: cpuidle driver
 * @dev: cpuidle device
 *
 * Creates /sys/devices/system/cpu/cpu{N}/cpu_idle/ with per-state subdirs.
 */
int custom_create_state_attr(struct cpuidle_driver *drv, struct cpuidle_device *dev)
{
	int cpu = dev->cpu;
	struct custom_config *config = per_cpu_ptr(&custom_idle_config, cpu);
	struct custom_kobj *st_kobj;
	int ret;
	int i;

	if (WARN_ON_ONCE(drv->state_count > CPUIDLE_STATE_MAX))
		return -EINVAL;

	if (!root_kobj)
		return -EINVAL;

	/* cpu attributes */
	config->cpu_kobj = kzalloc(sizeof(struct custom_kobj), GFP_KERNEL);
	if (!config->cpu_kobj)
		return -ENOMEM;

	config->cpu_kobj->dev = dev;
	config->cpu_kobj->drv = drv;

	ret = kobject_init_and_add(&config->cpu_kobj->kobj, &ktype_custom,
				   &root_kobj->kobj, "cpu%u", cpu);
	if (ret)
		goto cpu_release;

	ret = sysfs_create_groups(&config->cpu_kobj->kobj, custom_cpu_groups);
	if (ret)
		goto cpu_release;

	/* state attributes */
	allowed_depth[cpu] = drv->state_count;
	for (i = 0; i < IDLE_CLIENT_MAX; i++)
		client_depth[cpu][i] = drv->state_count;

	for (i = 0; i < drv->state_count; i++) {
		st_kobj = kzalloc(sizeof(struct custom_kobj), GFP_KERNEL);
		if (!st_kobj) {
			ret = -ENOMEM;
			goto state_release;
		}

		st_kobj->idx = i;
		st_kobj->dev = dev;
		st_kobj->drv = drv;

		ret = kobject_init_and_add(&st_kobj->kobj, &ktype_custom,
					   &config->cpu_kobj->kobj, "state%u", i);
		if (ret) {
			kobject_put(&st_kobj->kobj);
			goto state_release;
		}

		/* reset state residency and latency to the default */
		config->state[i].residency_us = drv->states[i].target_residency;
		config->state[i].latency_us = drv->states[i].exit_latency;
		config->st_kobj[i] = st_kobj;

		ret = sysfs_create_groups(&st_kobj->kobj, custom_state_groups);
		if (ret) {
			kobject_put(&st_kobj->kobj);
			config->st_kobj[i] = NULL;
			goto state_release;
		}
	}

	return 0;

state_release:
	for (i = i - 1; i >= 0; i--) {
		kobject_put(&config->st_kobj[i]->kobj);
		config->st_kobj[i] = NULL;
	}
	sysfs_remove_groups(&config->cpu_kobj->kobj, custom_cpu_groups);
cpu_release:
	kobject_put(&config->cpu_kobj->kobj);
	config->cpu_kobj = NULL;

	return ret;
}

/**
 * custom_remove_state_attr - remove per-CPU and per-state sysfs directories
 * @drv: cpuidle driver (unused, for signature symmetry with create)
 * @dev: cpuidle device
 */
void custom_remove_state_attr(struct cpuidle_driver *drv, struct cpuidle_device *dev)
{
	int cpu = dev->cpu;
	struct custom_config *config = per_cpu_ptr(&custom_idle_config, cpu);
	int count = min_t(int, drv->state_count, CPUIDLE_STATE_MAX);
	int i;

	for (i = 0; i < count; i++) {
		if (config->st_kobj[i]) {
			sysfs_remove_groups(&config->st_kobj[i]->kobj, custom_state_groups);
			kobject_put(&config->st_kobj[i]->kobj);
			config->st_kobj[i] = NULL;
		}
	}

	if (config->cpu_kobj) {
		sysfs_remove_groups(&config->cpu_kobj->kobj, custom_cpu_groups);
		kobject_put(&config->cpu_kobj->kobj);
		config->cpu_kobj = NULL;
	}
}

/* ── module-level sysfs init/exit ────────────────────────────────────────── */

/**
 * custom_sysfs_init - create root and cluster kobjects, build cluster_map.
 * Called once from custom_init() in xring_gov.c.
 * On failure, cleans up its own partial state.
 */
int custom_sysfs_init(void)
{
	int cpu;
	int cluster;
	int c;
	struct custom_device *dev;
	struct custom_config *cfg;
	struct device *root;
	int ret;

	root = bus_get_dev_root(&cpu_subsys);
	if (!root)
		return -ENODEV;

	root_kobj = kzalloc(sizeof(*root_kobj), GFP_KERNEL);
	if (!root_kobj) {
		put_device(root);
		return -ENOMEM;
	}

	ret = kobject_init_and_add(&root_kobj->kobj, &ktype_custom,
				   &root->kobj, "xring_idle");
	put_device(root);		/* always drop the bus ref */
	if (ret) {
		kobject_put(&root_kobj->kobj);	/* drop the init ref */
		root_kobj = NULL;
		return ret;
	}

	for_each_possible_cpu(cpu) {
		dev = per_cpu_ptr(&custom_idle_device, cpu);
		cfg = per_cpu_ptr(&custom_idle_config, cpu);

		memset(dev, 0, sizeof(struct custom_device));
		memset(cfg, 0, sizeof(struct custom_config));

		cluster = cpu_topology[cpu].cluster_id;
		if (cluster < 0) {
			ret = -EINVAL;
			goto err_root;
		}

		if (cluster < CLUSTER_MAX) {
			cpumask_set_cpu(cpu, &cluster_map[cluster]);
			dev->cluster = cluster;
		}
	}

	for (c = 0; c < CLUSTER_MAX; c++) {
		if (cpumask_empty(&cluster_map[c]))
			continue;

		cluster_dir_kobj[c] = kzalloc(sizeof(*cluster_dir_kobj[c]), GFP_KERNEL);
		if (!cluster_dir_kobj[c]) {
			ret = -ENOMEM;
			goto err_cluster;
		}

		cluster_dir_kobj[c]->idx = c;
		cluster_dir_kobj[c]->dev = NULL;
		cluster_dir_kobj[c]->drv = NULL;

		ret = kobject_init_and_add(&cluster_dir_kobj[c]->kobj,
					   &ktype_custom,
					   &root_kobj->kobj, "cluster%d", c);
		if (ret) {
			kobject_put(&cluster_dir_kobj[c]->kobj);
			cluster_dir_kobj[c] = NULL;
			goto err_cluster;
		}

		ret = sysfs_create_groups(&cluster_dir_kobj[c]->kobj, cluster_groups);
		if (ret) {
			kobject_put(&cluster_dir_kobj[c]->kobj);
			cluster_dir_kobj[c] = NULL;
			goto err_cluster;
		}

#if IS_ENABLED(CONFIG_XRING_CPUIDLE_MENU_GOVERNOR)
		cluster_algo[c] = ALGO_MENU;
#else
		cluster_algo[c] = ALGO_MAPE;
#endif
	}

	return 0;

err_cluster:
	while (--c >= 0) {
		if (!cpumask_empty(&cluster_map[c])) {
			kobject_put(&cluster_dir_kobj[c]->kobj);
			cluster_dir_kobj[c] = NULL;
		}
	}
err_root:
	kobject_put(&root_kobj->kobj);
	root_kobj = NULL;
	return ret;
}

/**
 * custom_sysfs_exit - tear down cluster and root kobjects.
 * Called from custom_exit() in xring_gov.c.
 */
void custom_sysfs_exit(void)
{
	int c;

	for (c = 0; c < CLUSTER_MAX; c++) {
		if (!cpumask_empty(&cluster_map[c])) {
			kobject_put(&cluster_dir_kobj[c]->kobj);
			cluster_dir_kobj[c] = NULL;
		}
	}

	if (root_kobj) {
		kobject_put(&root_kobj->kobj);
		root_kobj = NULL;
	}
}
