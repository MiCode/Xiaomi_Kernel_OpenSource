// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
 */
#include <linux/miscdevice.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/cpufreq.h>
#include <linux/pm_qos.h>
#include <linux/cpumask.h>
#include <linux/of.h>
#include <linux/mutex.h>
#include <linux/slab.h>
#include <linux/suspend.h>
#include <linux/sched.h>
#include <uapi/linux/sched/types.h>
#include <linux/cpu.h>
#include <linux/device.h>
#include <linux/sysfs.h>
#include <linux/kobject.h>
#include <trace/hooks/power.h>
#include <linux/string.h>
#include <linux/plist.h>
#include <trace/hooks/cpufreq.h>
#include <linux/preempt.h>
#include <trace/events/workqueue.h>
#include <soc/xring/sched.h>

#define CREATE_TRACE_POINTS
#include "xr_trace.h"
#undef CREATE_TRACE_POINTS

#include "xr_cpufreq.h"

#define DEVICE_NAME         "xr_cpufreq_qos"
#define BOOT_LIMIT_CFG      "boot-limit-cfg"
#define BOOT_LIMIT          "boot-limit"
#define SUSPEND_LIMIT_CFG   "suspend-limit-cfg"
#define FREQ_DRV_LIMIT_CFG  "init_limit_cfg"
#define SUSPEND_SCHED_UTIL_MIN   "sched-util-min"
#define SUSPEND_SCHED_UTIL_MAX   "sched-util-max"
#define MAX_CPUS             NR_CPUS

#define QOS_INFO_DEVICE_NAME  "xr_cpufreq_qos_infos"

#define ADD_REQUEST       0
#define REMOVE_REQUEST    1

struct cluster_limit {
	struct cpumask mask;
	struct freq_qos_request qos_req;
	unsigned int freq;
	bool enabled;
};

static struct cluster_limit *cluster_map;
static struct cluster_limit *driver_cluster_map;
static struct cluster_limit *suspend_cluster_map;
static uint32_t limit_count;
static uint32_t driver_limit_count;
static uint32_t suspend_limit_count;
static struct mutex qos_mutex_lock;
static uint32_t suspend_sched_util_min;
static uint32_t suspend_sched_util_max;

/*cpufreq_limit node in sysfs  for performace profile*/

struct cpu_qos_data {
	struct freq_qos_request req_min;
	struct freq_qos_request req_max;
	struct kobject kobj;
	struct cpufreq_policy *policy;
};
static DEFINE_PER_CPU(struct cpu_qos_data, cpu_qos);

#define SHOW_FREQ(name) \
static ssize_t name##_freq_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf) \
{ \
	struct cpu_qos_data *data = container_of(kobj, struct cpu_qos_data, kobj); \
	s32 value; \
	\
	value = data->req_##name.pnode.prio; \
	return sprintf(buf, "%d\n", value); \
}

#define STORE_FREQ(name) \
static ssize_t name##_freq_store(struct kobject *kobj, struct kobj_attribute *attr, \
	const char *buf, size_t count) \
{ \
	struct cpu_qos_data *data = container_of(kobj, struct cpu_qos_data, kobj); \
	u32 value; \
	int ret; \
	\
	if (kstrtou32(buf, 0, &value)) \
		return -EINVAL; \
	\
	ret = freq_qos_update_request(&data->req_##name, value); \
	if (ret < 0) \
		return -EINVAL; \
	\
	return count; \
}

SHOW_FREQ(min)
STORE_FREQ(min)
SHOW_FREQ(max)
STORE_FREQ(max)

static struct kobj_attribute min_freq_attr = __ATTR_RW(min_freq);
static struct kobj_attribute max_freq_attr = __ATTR_RW(max_freq);

static struct attribute *qos_attrs[] = {
	&min_freq_attr.attr,
	&max_freq_attr.attr,
	NULL
};

ATTRIBUTE_GROUPS(qos);

static struct kobj_type qos_ktype = {
	.sysfs_ops = &kobj_sysfs_ops,
	.default_groups = qos_groups,
	.release = NULL,
};

static int qos_cpu_init(int cpu)
{
	struct cpu_qos_data *data = &per_cpu(cpu_qos, cpu);
	struct device *cpu_dev = get_cpu_device(cpu);
	int ret;
	struct cpufreq_policy *policy = 0;

	if (!cpu_dev)
		return -ENODEV;

	ret = kobject_init_and_add(&data->kobj, &qos_ktype, &cpu_dev->kobj, "qos");
	if (ret)
		goto error;

	policy = cpufreq_cpu_get(cpu);
	if (policy) {
		data->policy = policy;
		ret = freq_qos_add_request(&policy->constraints,
						&data->req_max, FREQ_QOS_MAX,
						U32_MAX);
		if (ret < 0)
			goto remove_min_qos;

		ret = freq_qos_add_request(&policy->constraints,
						&data->req_min, FREQ_QOS_MIN,
						0);
		if (ret < 0)
			goto remove_max_qos;

		cpufreq_cpu_put(policy);
	}

	return 0;

remove_max_qos:
	freq_qos_remove_request(&data->req_max);

remove_min_qos:
	freq_qos_remove_request(&data->req_min);

error:
	kobject_put(&data->kobj);
	return ret;
}

static void qos_cpu_exit(int cpu)
{
	struct cpu_qos_data *data = &per_cpu(cpu_qos, cpu);

	freq_qos_remove_request(&data->req_max);
	freq_qos_remove_request(&data->req_min);

	kobject_put(&data->kobj);
}

static int cpu_qos_exit(void)
{
	int cpu = -1;

	for_each_possible_cpu(cpu) {
		qos_cpu_exit(cpu);
	}

	return 0;
}

static int cpu_qos_init(void)
{
	int ret = 0;
	int cpu = -1;

	for_each_possible_cpu(cpu) {
		ret = qos_cpu_init(cpu);
		if (ret)
			goto unwind;
	}

	return 0;

unwind:
	cpu_qos_exit();
	return ret;
}
static void add_qos_limit(uint32_t limit_cnt,
	struct cluster_limit *limit_map, const char *name, unsigned int op_type)
{
	uint32_t index;
	int cpu = -1;
	struct cpufreq_policy *policy = 0;
	ssize_t ret = 0;

	if (op_type != FREQ_QOS_MIN && op_type != FREQ_QOS_MAX)
		return;

	if (!limit_map)
		return;

	for (index = 0; index < limit_cnt; ++index) {
		if (limit_map[index].enabled)
			continue;

		for_each_cpu_and(cpu, cpu_possible_mask, &limit_map[index].mask) {
			policy = cpufreq_cpu_get(cpu);
			if (policy == NULL)
				continue;

			ret = freq_qos_add_request(&policy->constraints,
					&limit_map[index].qos_req, op_type,
					limit_map[index].freq);
			if (ret < 0) {
				pr_warn("%s policy:%u type:%u freq:%u falied.\n",
				   name, policy->cpu, op_type, limit_map[index].freq);
			} else {
				pr_info("%s policy:%u type:%u freq:%u success.\n",
				   name, policy->cpu, op_type, limit_map[index].freq);
				limit_map[index].enabled = true;
			}

			cpufreq_cpu_put(policy);
			break;
		}
	}

};

static void remove_qos_limit(uint32_t limit_cnt, struct cluster_limit *limit_map, const char *name)
{
	uint32_t index = 0;

	if (!limit_map)
		return;

	for (index = 0; index < limit_cnt; ++index) {
		if (limit_map[index].enabled) {
			freq_qos_remove_request(&limit_map[index].qos_req);
			limit_map[index].enabled = false;
			pr_info("%u %s", index, name);
		}
	}

};

static void limit_request(uint32_t type)
{
	mutex_lock(&qos_mutex_lock);

	if (type == REMOVE_REQUEST)
		remove_qos_limit(limit_count, cluster_map, "remove_limit_req");
	else if (type == ADD_REQUEST)
		add_qos_limit(limit_count, cluster_map, "add_limit_req", FREQ_QOS_MAX);

	mutex_unlock(&qos_mutex_lock);
}

static ssize_t xr_cpufreq_qos_write(struct file *file, const char __user *buf,
				size_t count, loff_t *ppos)
{
	unsigned int value = 0;

	if (kstrtouint_from_user(buf, count, 10, &value))
		return -EINVAL;

	limit_request(value ? ADD_REQUEST : REMOVE_REQUEST);

	return count;
}

#if IS_ENABLED(CONFIG_XRING_CPUFREQ_QOS_INFOS)

struct cpufreq_qos_infos cpufreq_qos_infos;

struct worker_hook_infos {
	struct work_struct *works[WORKER_HOOK_SIZE];
	u32 pid[WORKER_HOOK_SIZE];
	int count;
	spinlock_t lock;
};

static struct worker_hook_infos worker_infos = {
	.works = {NULL},
	.pid = {0},
	.count = -1,
};

static void worker_enter_handler(void *unused, struct work_struct *work)
{
	unsigned long flags = 0;
	int index = 0;


	spin_lock_irqsave(&worker_infos.lock, flags);
	if (worker_infos.count >= WORKER_HOOK_SIZE)
		goto out;

	for (index = 0; index < WORKER_HOOK_SIZE; ++index) {
		if (worker_infos.works[index] == NULL) {
			worker_infos.works[index] = work;
			worker_infos.pid[index] = (u32)current->pid;
			worker_infos.count += 1;
		}
	}

out:
	spin_unlock_irqrestore(&worker_infos.lock, flags);

}


static void worker_exit_handler(void *unused, struct work_struct *work, work_func_t function)
{
	unsigned long flags = 0;
	int index = 0;

	spin_lock_irqsave(&worker_infos.lock, flags);

	if (worker_infos.count < 0)
		goto out;

	for (index = 0; index < WORKER_HOOK_SIZE; ++index) {
		if (worker_infos.works[index] == work) {
			worker_infos.works[index] = NULL;
			worker_infos.pid[index] = 0;
			worker_infos.count -= 1;
		}
	}

out:
	spin_unlock_irqrestore(&worker_infos.lock, flags);
}

static bool set_kthread_comm_name(u32 pid, char *comm_buffer)
{
	int index;
	unsigned long flags = 0;

	spin_lock_irqsave(&worker_infos.lock, flags);
	for (index = 0; index < WORKER_HOOK_SIZE; ++index) {
		if (worker_infos.pid[index] == pid && worker_infos.works[index]) {
			snprintf(comm_buffer, MAX_COMM_LEN, "kworker_%pS",
						 worker_infos.works[index]->func);
			spin_unlock_irqrestore(&worker_infos.lock, flags);
			return true;
		}
	}

	spin_unlock_irqrestore(&worker_infos.lock, flags);
	return false;
}

static int qos_info_purge_table(struct cpufreq_qos_request_info *qos_info,
				struct freq_qos_request *req)
{
	int i, removed = 0;

	for (i = 0; i < CPUFREQ_QOS_REQUEST_MAX; i++) {
		if (qos_info[i].req == req) {
			qos_info[i].req = NULL;
			qos_info[i].policy = NULL;
			qos_info[i].comm[0] = '\0';
			removed++;
		}
	}
	return removed;
}

static inline void purge_qos_info(struct cpufreq_qos_request_info *info,
					int *count, struct freq_qos_request *req)
{
	int removed = qos_info_purge_table(info, req);

	if (removed > *count + 1)
		removed = *count + 1;
	*count -= removed;
}

static int cpufreq_qos_info_update(struct freq_qos_request *req,
				 struct cpufreq_policy *policy, int opt_type)
{
	int i = 0;
	struct cpufreq_qos_request_info *qos_info;
	int *count;
	unsigned long flags = 0;
	int ret = 0;
	struct task_struct *task = current;

	spin_lock_irqsave(&cpufreq_qos_infos.lock, flags);

	if (opt_type == CPUFREQ_QOS_OPT_REMOVE) {
		purge_qos_info(cpufreq_qos_infos.max_req_info,
				&cpufreq_qos_infos.max_count, req);
		purge_qos_info(cpufreq_qos_infos.min_req_info,
				&cpufreq_qos_infos.min_count, req);

		goto out_lock;
	}

	if (req->type == FREQ_QOS_MIN) {
		qos_info = cpufreq_qos_infos.min_req_info;
		count = &cpufreq_qos_infos.min_count;
	} else if (req->type == FREQ_QOS_MAX) {
		qos_info = cpufreq_qos_infos.max_req_info;
		count = &cpufreq_qos_infos.max_count;
	} else {
		pr_debug("%s %d: invalid type\n", __func__, opt_type);
		ret = -EINVAL;
		goto out_lock;
	}

	if (opt_type == CPUFREQ_QOS_OPT_UPDATE) {
		for (i = 0; i < CPUFREQ_QOS_REQUEST_MAX; i++) {
			if (qos_info[i].req == req) {
				qos_info[i].policy = policy;
				if (!set_kthread_comm_name((u32)current->pid, qos_info[i].comm))
					strscpy(qos_info[i].comm, task->comm, TASK_COMM_LEN);
				goto out_lock;
			}
		}
		ret = -ENODEV;
	}

	if (opt_type == CPUFREQ_QOS_OPT_ADD) {

		if (*count >= CPUFREQ_QOS_REQUEST_MAX - 1) {
			ret = -ENOMEM;
			goto out_lock;
		}

		for (i = 0; i < CPUFREQ_QOS_REQUEST_MAX; i++) {
			if (qos_info[i].req == NULL) {
				qos_info[i].req = req;
				qos_info[i].policy = policy;
				if (!set_kthread_comm_name((u32)current->pid, qos_info[i].comm))
					strscpy(qos_info[i].comm, task->comm, TASK_COMM_LEN);
				*count = *count + 1;
				goto out_lock;
			}
		}
	}

out_lock:
	spin_unlock_irqrestore(&cpufreq_qos_infos.lock, flags);
	return ret;
}
#else
static inline int cpufreq_qos_info_update(struct freq_qos_request *req,
				 struct cpufreq_policy *policy, int opt_type)
{
	return 0;
}

#endif /* XRING_CPUFREQ_QOS_INFOS */

static const char *const freq_qos_opt_strings[] = {
	[CPUFREQ_QOS_OPT_ADD]    = "add",
	[CPUFREQ_QOS_OPT_UPDATE] = "update",
	[CPUFREQ_QOS_OPT_REMOVE] = "remove",
};

#define opt_type_to_str(type) \
	(((type) >= 0 && (type) < ARRAY_SIZE(freq_qos_opt_strings)) ? \
	freq_qos_opt_strings[(type)] : "unknown")

/*
 * Safely resolve a freq_qos_request to its owning cpufreq_policy.
 *
 * Walk the per-cpu cpu_qos cache — each entry holds a policy pointer
 * that was obtained via cpufreq_cpu_get() at init time.  If req->qos
 * matches that policy's constraints we have a hit.
 *
 * Returns the policy pointer on success, NULL if req->qos does not
 * belong to any cpufreq_policy (e.g. a standalone freq_constraints).
 */
static struct cpufreq_policy *find_policy_by_qos(struct freq_qos_request *req)
{
	int cpu;
	struct cpu_qos_data *data;

	for_each_possible_cpu(cpu) {
		data = &per_cpu(cpu_qos, cpu);
		if (data->policy && &data->policy->constraints == req->qos)
			return data->policy;
	}

	return NULL;
}

static void handle_qos_request(struct freq_qos_request *req, int opt_type, int value)
{
	const char *type_str = NULL;
	struct task_struct *task = current;
	struct cpufreq_policy *policy;

	type_str = (req->type == FREQ_QOS_MAX) ? "max" : "min";

	if (!req->qos)
		return;

	policy = find_policy_by_qos(req);
	if (!policy)
		return;

	if (opt_type == CPUFREQ_QOS_OPT_REMOVE) {
		cpufreq_qos_info_update(req, policy, CPUFREQ_QOS_OPT_REMOVE);
	} else {
		if (cpufreq_qos_info_update(req, policy, opt_type) &&
					 opt_type == CPUFREQ_QOS_OPT_UPDATE)
			cpufreq_qos_info_update(req, policy, CPUFREQ_QOS_OPT_ADD);
	}

	trace_freq_qos_update(value, task->pid, task->comm,
			       policy->cpu, type_str, opt_type_to_str(opt_type));
}


static void android_vh_freq_qos_update_request(void *unsed,
				struct freq_qos_request *req, int value)
{
	if (req == NULL)
		return;

	handle_qos_request(req, CPUFREQ_QOS_OPT_UPDATE, value);

}

static void android_vh_freq_qos_add_request(void *unsed, struct freq_constraints *qos,
		 struct freq_qos_request *req, enum freq_qos_req_type type, int value, int ret)
{

	if (req == NULL || req->qos == NULL || ret < 0)
		return;

	handle_qos_request(req, CPUFREQ_QOS_OPT_ADD, value);

}

static void android_vh_freq_qos_remove_request(void *unsed, struct freq_qos_request *req)
{

	if (req == NULL)
		return;

	handle_qos_request(req, CPUFREQ_QOS_OPT_REMOVE, req->pnode.prio);
}

static int cpufreq_qos_infos_init(void)
{
#if IS_ENABLED(CONFIG_XRING_CPUFREQ_QOS_INFOS)
	int ret;

	spin_lock_init(&cpufreq_qos_infos.lock);
	spin_lock_init(&worker_infos.lock);
	cpufreq_qos_infos.max_count = -1;
	cpufreq_qos_infos.min_count = -1;

	ret = register_trace_workqueue_execute_start(worker_enter_handler, NULL);
	if (ret)
		pr_err("register_trace_workqueue_execute_start failed(ret = %d)\n", ret);

	ret = register_trace_workqueue_execute_end(worker_exit_handler, NULL);
	if (ret)
		pr_err("register_trace_workqueue_execute_end failed(ret = %d)\n", ret);
#endif

	register_trace_android_vh_freq_qos_update_request(
					android_vh_freq_qos_update_request, NULL);
	register_trace_android_vh_freq_qos_add_request(
					android_vh_freq_qos_add_request, NULL);
	register_trace_android_vh_freq_qos_remove_request(
				android_vh_freq_qos_remove_request, NULL);

	return 0;
}

static int cpufreq_qos_infos_remove(void)
{
	unregister_trace_android_vh_freq_qos_update_request(
				android_vh_freq_qos_update_request, NULL);
	unregister_trace_android_vh_freq_qos_add_request(
				android_vh_freq_qos_add_request, NULL);
	unregister_trace_android_vh_freq_qos_remove_request(
				android_vh_freq_qos_remove_request, NULL);

	return 0;
}

#if IS_ENABLED(CONFIG_XRING_CPUFREQ_QOS_INFOS)
static bool check_req_is_working(struct cpufreq_qos_request_info *info,
					 struct cpufreq_policy *policy)
{
	if (policy == NULL)
		return false;

	if (info->req->type == FREQ_QOS_MAX &&
		 info->req->pnode.prio <= policy->max)
		return true;

	if (info->req->type == FREQ_QOS_MIN &&
		 info->req->pnode.prio >= policy->min)
		return true;

	return false;
}

static bool qos_info_is_valid(struct cpufreq_qos_request_info *info,
			      struct cpufreq_policy *policy)
{
	struct freq_qos_request *req = info->req;

	if (req == NULL || info->policy != policy)
		return false;

	if (req->qos != &policy->constraints)
		return false;

	return true;
}

static void xr_cpufreq_qos_policy_show(struct seq_file *file,
			     struct cpufreq_policy *policy,
			     struct cpufreq_qos_request_info *infos)
{
	int i = 0;

	for (i = 0; i < CPUFREQ_QOS_REQUEST_MAX; i++) {
		if (!qos_info_is_valid(&infos[i], policy))
			continue;

		if (check_req_is_working(&infos[i], policy))
			seq_puts(file, "*");
		else
			seq_puts(file, " ");

		if (infos[i].req->type == FREQ_QOS_MAX)
			seq_printf(file, "%-7s", "max");
		else
			seq_printf(file, "%-7s", "min");

		seq_printf(file, " | %-6u | %-10u | %-32s\n",
			infos[i].policy->cpu, infos[i].req->pnode.prio, infos[i].comm);
		}

}

static int xr_cpufreq_qos_info_seq_show(struct seq_file *file, void *v)
{
	int i = 0;
	int ret = 0;
	unsigned long flags = 0;
	struct cpufreq_policy *policy = NULL, *cur_policy = NULL;
	struct cpumask cpus = *cpu_online_mask;

	spin_lock_irqsave(&cpufreq_qos_infos.lock, flags);

	for_each_cpu(i, &cpus) {
		policy = cpufreq_cpu_get(i);
		if (policy == NULL)
			continue;

		if (cur_policy == policy) {
			cpufreq_cpu_put(policy);
			continue;
		}
		cur_policy = policy;

		seq_puts(file, "*************************");
		seq_printf(file, "cpufreq_qos_info policy%u", policy->cpu);
		seq_puts(file, "*************************\n");

		seq_printf(file, "%-8s | %-6s | %-10s | %-32s\n",
				"req_type", "policy", "freq(khz)", "tid_name");
		seq_puts(file, "------------------------------------");
		seq_puts(file, "------------------------------------\n");
		xr_cpufreq_qos_policy_show(file, policy, cpufreq_qos_infos.max_req_info);
		seq_puts(file, "------------------------------------");
		seq_puts(file, "------------------------------------\n");
		xr_cpufreq_qos_policy_show(file, policy, cpufreq_qos_infos.min_req_info);
		seq_puts(file, "\n");
		cpufreq_cpu_put(policy);
	}

	spin_unlock_irqrestore(&cpufreq_qos_infos.lock, flags);

	return ret;
}

static int xr_cpufreq_qos_seq_open(struct inode *inode, struct file *file)
{
	file->private_data = NULL;
	return single_open(file, xr_cpufreq_qos_info_seq_show, inode->i_private);
}

static const struct file_operations xr_cpufreq_qos_infos_fops = {
	.owner = THIS_MODULE,
	.open = xr_cpufreq_qos_seq_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = single_release,
};

static struct miscdevice xr_cpufreq_qos_infos = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = QOS_INFO_DEVICE_NAME,
	.fops = &xr_cpufreq_qos_infos_fops,
	.mode = 0444,
};
#endif

static void xr_cpufreq_add_init_request(void)
{
	add_qos_limit(driver_limit_count, driver_cluster_map, "add_init_req", FREQ_QOS_MAX);
}

void xr_cpufreq_remove_init_limit(void)
{
	remove_qos_limit(driver_limit_count, driver_cluster_map, "remove_init_req");
}
EXPORT_SYMBOL(xr_cpufreq_remove_init_limit);

static const struct file_operations xr_cpufreq_qos_fops = {
	.owner = THIS_MODULE,
	.write = xr_cpufreq_qos_write,
};

static struct miscdevice xr_cpufreq_qos = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = DEVICE_NAME,
	.fops = &xr_cpufreq_qos_fops,
};

static struct sched_attr xr_cpufreq_pm_attr = {
	.size = sizeof(struct sched_attr),
	.sched_policy = -1,
	.sched_priority = 0,
	.sched_flags = SCHED_FLAG_UTIL_CLAMP_MIN | SCHED_FLAG_KEEP_PARAMS,
	.sched_util_min = 0,
};

static int xr_cpufreq_pm_notifier(struct notifier_block *notify_block,
	unsigned long mode, void *_unused)
{
	int ret = 0;

	if (mode == PM_SUSPEND_PREPARE) {
		xr_cpufreq_pm_attr.sched_util_min = suspend_sched_util_min;
		xr_cpufreq_pm_attr.sched_util_max = suspend_sched_util_max;
	} else if (mode == PM_POST_SUSPEND) {
		xr_cpufreq_pm_attr.sched_util_min = 0;
		xr_cpufreq_pm_attr.sched_util_max = 0;
	}

	/*
	 * When handling RT tasks, sched_priority is assigned a value,
	 * but this affects the next CFS setting
	 * However, Non-RT tasks use default priority 0 to ensure correct scheduling attributes are set
	 */
	if (task_has_rt_policy(current))
		xr_cpufreq_pm_attr.sched_priority = current->rt_priority;
	else
		xr_cpufreq_pm_attr.sched_priority = 0;

	ret = sched_setattr_nocheck(current, &xr_cpufreq_pm_attr);
	if (ret)
		pr_err("sched_setattr_nocheck ret: %d\n", ret);

	if (mode == PM_SUSPEND_PREPARE)
		add_qos_limit(suspend_limit_count, suspend_cluster_map, "sr_add_req", FREQ_QOS_MIN);
	else if (mode == PM_POST_SUSPEND)
		remove_qos_limit(suspend_limit_count, suspend_cluster_map, "sr_remove_req");

	return 0;
}

static struct notifier_block cpufreq_pm_notifier_nb = {
	.notifier_call = xr_cpufreq_pm_notifier,
};

static int xr_cpufreq_qos_limit_cfg_init(struct device_node *node, uint32_t *limit_cnt,
					 struct cluster_limit **map, const char *propname)
{
	int ret;
	uint32_t cnt;
	int index = 0;
	uint32_t uint_mask = 0;

	if (!node)
		return -EINVAL;

	cnt = of_property_count_u32_elems(node, propname);
	if (cnt > MAX_CPUS || (cnt % 2))
		return -EINVAL;

	*limit_cnt = cnt / 2;
	*map = kcalloc(*limit_cnt, sizeof(**map), GFP_KERNEL);
	if (!(*map))
		return -ENOMEM;

	for (index = 0; index < *limit_cnt; ++index) {
		ret = of_property_read_u32_index(node, propname, 2 * index, &uint_mask);
		if (ret < 0)
			goto err;

		*cpumask_bits(&((*map)[index].mask)) = uint_mask;
		ret = of_property_read_u32_index(node, propname,
						 2 * index + 1, &((*map)[index].freq));
		if (ret < 0)
			goto err;
	}
	return 0;
err:
	kfree(*map);
	*map = NULL;
	return ret;
}

int xr_cpufreq_qos_init(struct device_node *xr_node)
{
	int ret;
	uint32_t battery_state = 0;

	if (!xr_node)
		return -EINVAL;


	ret = cpufreq_qos_infos_init();
	if (ret) {
		pr_err("cpufreq_qos_request_infos_init failed\n");
		goto err_register_pm_notifier;
	}


	mutex_init(&qos_mutex_lock);

	ret = of_property_read_u32(xr_node, BOOT_LIMIT, &battery_state);
	if (ret < 0)
		return ret;

	ret = of_property_read_u32(xr_node, SUSPEND_SCHED_UTIL_MIN, &suspend_sched_util_min);
	if (ret < 0)
		return ret;

	ret = of_property_read_u32(xr_node, SUSPEND_SCHED_UTIL_MAX, &suspend_sched_util_max);
	if (ret < 0)
		return ret;

	ret = xr_cpufreq_qos_limit_cfg_init(xr_node, &limit_count, &cluster_map, BOOT_LIMIT_CFG);
	if (ret) {
		pr_err("soc_limit_cfg_init failed: %d\n", ret);
		return ret;
	}

	ret = xr_cpufreq_qos_limit_cfg_init(xr_node, &suspend_limit_count,
					    &suspend_cluster_map, SUSPEND_LIMIT_CFG);
	if (ret) {
		pr_err("suspend_qos_limit_cfg_init failed: %d\n", ret);
		goto err_suspend_limit_cfg;
	}

	ret = xr_cpufreq_qos_limit_cfg_init(xr_node, &driver_limit_count,
					    &driver_cluster_map, FREQ_DRV_LIMIT_CFG);
	if (ret) {
		pr_err("driver_limit_cfg_init failed: %d\n", ret);
		goto err_dri_limit_cfg;
	}

	ret = register_pm_notifier(&cpufreq_pm_notifier_nb);
	if (ret) {
		pr_err("register_pm_notifier failed: %d\n", ret);
		goto err_register_pm_notifier;
	}

#if IS_ENABLED(CONFIG_XRING_CPUFREQ_QOS_INFOS)
	ret = misc_register(&xr_cpufreq_qos_infos);
	if (ret) {
		pr_err("xr_cpufreq_qos_infos failed to register misc device\n");
		goto err_misc_register;
	}
#endif

	ret = misc_register(&xr_cpufreq_qos);
	if (ret) {
		pr_err("failed to register misc device\n");
		goto err_misc_register;
	}

	ret = cpu_qos_init();
	if (ret)
		pr_err("cpu_qos_init failed\n");

	if (battery_state)
		limit_request(ADD_REQUEST);

	xr_cpufreq_add_init_request();

	pr_info("misc device registered\n");

	return 0;

err_misc_register:
	unregister_pm_notifier(&cpufreq_pm_notifier_nb);
err_register_pm_notifier:
	kfree(driver_cluster_map);
	driver_cluster_map = NULL;
err_dri_limit_cfg:
	kfree(suspend_cluster_map);
	suspend_cluster_map = NULL;
err_suspend_limit_cfg:
	kfree(cluster_map);
	cluster_map = NULL;

	pr_err("qos init failed\n");
	return ret;
}

void xr_cpufreq_qos_exit(void)
{
	cpu_qos_exit();
	limit_request(REMOVE_REQUEST);
	xr_cpufreq_remove_init_limit();
	unregister_pm_notifier(&cpufreq_pm_notifier_nb);
	misc_deregister(&xr_cpufreq_qos);
#if IS_ENABLED(CONFIG_XRING_CPUFREQ_QOS_INFOS)
	misc_deregister(&xr_cpufreq_qos_infos);
#endif

	cpufreq_qos_infos_remove();
	pr_info("misc device unregistered\n");
	mutex_destroy(&qos_mutex_lock);
	kfree(cluster_map);
	kfree(suspend_cluster_map);
	kfree(driver_cluster_map);
}
