// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#include "mpam_partid_map_mgr.h"
#include "mpam_register.h"
#if IS_ENABLED(CONFIG_OS_CPU_QOS_INHERIT)
#include <linux/os-cpu/qos_inherit.h>
#else
#include "soc/xring/qos_inherit.h"
#endif
#include <linux/cpuidle.h>
#include <linux/cpumask.h>
#include <linux/mutex.h>
#include <trace/hooks/cgroup.h>
#include <trace/hooks/mpam.h>
#include <trace/hooks/sched.h>

#define CREATE_TRACE_POINTS
#include <mpam_trace.h>
#undef CREATE_TRACE_POINTS
#undef TRACE_INCLUDE_PATH

#define TAG "xring-mpam-mapmgr: "

const int mpam_subsys_id = cpuset_cgrp_id;
static u16 __read_mostly s_mpam_css_map[MPAM_CGROUP_SUBSYS_MAX] = { 0 };
static DEFINE_PER_CPU(u16, s_mpam_cpu_map);
static bool __read_mostly s_mpam_cpu_enable;
/* default value for high qos partid is the max_partid */
static u16 __read_mostly s_mpam_high_qos_partid;
static bool __read_mostly s_mpam_qos_enable;
static DEFINE_MUTEX(s_mpam_mgr_config_lock);

enum {
	MPAM_HIGH_QOS_UNSET = 0,
	MPAM_HIGH_QOS_SET
};

static inline u16 __get_cpu_partid(int cpuid)
{
	return per_cpu(s_mpam_cpu_map, cpuid);
}

static inline void __set_cpu_partid(int cpuid, u16 partid)
{
	per_cpu(s_mpam_cpu_map, cpuid) = partid;
}

static inline void __set_cgroup_partid(int css_id, u16 partid)
{
	s_mpam_css_map[css_id] = partid;
}

static inline u16 __read_cgroup_partid(int css_id)
{
	return s_mpam_css_map[css_id];
}

static inline void __set_task_partid(struct task_struct *p, u16 partid)
{
	TASK_PARTID_DATA(p) = partid;
}

static inline u16 __get_task_partid(struct task_struct *p)
{
	return TASK_PARTID_DATA(p);
}

/* Must Use RCU Lock to protect */
static inline u16 __get_cgroup_partid(struct task_struct *p)
{
	struct cgroup_subsys_state *css = NULL;
	u16 partid = 0;

	css = task_css(p, mpam_subsys_id);

	if (css->id < MPAM_CGROUP_SUBSYS_MAX && css->id >= 0)
		partid = __read_cgroup_partid(css->id);
	else
		partid = 0;

	return partid;
}

static inline u16 __get_current_cpu_partid(void)
{
	return this_cpu_read(s_mpam_cpu_map);
}
#if IS_ENABLED(CONFIG_XRING_MPAM_DEBUG)
static DEFINE_PER_CPU(u64, mpam0_current_debug);
static DEFINE_PER_CPU(u64, mpam1_current_debug);

static void mpam_get_current_sysreg(void *info)
{
	this_cpu_write(mpam0_current_debug, read_sysreg_s(SYS_MPAM0_EL1));
	this_cpu_write(mpam1_current_debug, read_sysreg_s(SYS_MPAM1_EL1));
}

static int __mpam_current_reg_dump(char *buf, size_t size)
{
	int ret = 0;
	int cpu = 0;

	on_each_cpu(mpam_get_current_sysreg, NULL, true);

	ret = sprintf_s(buf, size, "Current SYS MPAM Dump:\n");
	if (ret < 0 || ret >= size)
		return -1;

	for_each_possible_cpu(cpu) {
		int n = sprintf_s(buf + ret, size - ret, "Core%2d: 0x%012lX 0x%016lX\n",
				 cpu,
				 per_cpu(mpam0_current_debug, cpu),
				 per_cpu(mpam1_current_debug, cpu));
		if (n < 0)
			return -1;
		ret += n;
		if (ret >= size)
			return -1;
	}

	return ret;
}

static int __mpam_cgroup_subsys_dump(struct cgroup_subsys_state *css, char *buf,
				     size_t length)
{
	struct cgroup_subsys_state *child = NULL;
	char path_buf[MPAM_STRING_MAX] = { 0 };
	int path_length = 0;
	int ret = 0;

	list_for_each_entry_rcu(child, &css->children, sibling) {
		if (!child || !child->cgroup)
			continue;
		path_length =
			cgroup_path(child->cgroup, path_buf, MPAM_STRING_MAX);
		if (path_length < 0 || path_length >= MPAM_STRING_MAX) {
			path_buf[MPAM_STRING_MAX - 1] = '\0';
			pr_err(TAG "cgroup %s get path error, errorcode = %d\n",
			       path_buf + 1, path_length);
			continue;
		}
		if (child->id >= MPAM_CGROUP_SUBSYS_MAX) {
			pr_err(TAG
			       "Cgroup %s, id=%d, id is too large, max id = %d\n",
			       path_buf + 1, child->id,
			       MPAM_CGROUP_SUBSYS_MAX - 1);
			continue;
		}
		ret += sprintf_s(buf + ret, length - ret,
				 "id=%2d:%2u,name=%s\n", child->id,
				 s_mpam_css_map[child->id], path_buf + 1);
	}
	return ret;
}

static int __mpam_cgroup_map_dump(char *buf, size_t length)
{
	int ret = 0;
	struct cgroup_subsys_state *css = NULL;
	struct cgroup *cgroup = NULL;

	ret = sprintf_s(buf, length, "Cgroup Map Dump:\n");
	rcu_read_lock();
	/*
	 * cgroup_get_from_path() would be much cleaner, but that seems to be v2
	 * only. Getting current's cgroup is only a means to get a cgroup handle,
	 * use that to get to the root. Clearly doesn't work if several roots
	 * are involved.
	 */
	cgroup = task_cgroup(current, mpam_subsys_id);
	if (IS_ERR(cgroup)) {
		ret = PTR_ERR(cgroup);
		goto out_unlock;
	}

	cgroup = &cgroup->root->cgrp;
	css = rcu_dereference(cgroup->subsys[mpam_subsys_id]);
	if (IS_ERR_OR_NULL(css)) {
		ret = -ENOENT;
		goto out_unlock;
	}

	ret += __mpam_cgroup_subsys_dump(css, buf + ret, length - ret);
	if (ret < 0)
		pr_err(TAG "Error, errorcode = %d\n", ret);

out_unlock:
	rcu_read_unlock();
	return ret;
}

static int __mpam_cpu_map_dump(char *buf, size_t length)
{
	int ret = 0;
	int cpu = 0;

	ret = sprintf_s(buf, length, "CPU Map Dump:\n");
	if (ret < 0 || ret >= length)
		return -1;
	for_each_possible_cpu(cpu) {
		int n = sprintf_s(buf + ret, length - ret,
				 "CPU ID=%2d, PartID=%2u\n", cpu,
				 __get_cpu_partid(cpu));
		if (n < 0)
			return -1;
		ret += n;
		if (ret >= length)
			return -1;
	}
	return ret;
}

static int __mpam_qos_info_dump(char *buf, size_t length)
{
	int ret = 0;

	ret = sprintf_s(buf, length, "Qos Info Dump:\n");
	if (ret < 0 || ret >= length)
		return -1;
	int n = sprintf_s(buf + ret, length - ret, "Qos %s, high qos partid: %u\n",
		s_mpam_qos_enable ? "Enable" : "Disable", s_mpam_high_qos_partid);
	if (n < 0)
		return -1;
	ret += n;
	if (ret >= length)
		return -1;

	return ret;
}

int mpam_map_mgr_dump(char *buf, size_t length)
{
	int pos = 0;
	int ret;

	if (IS_ERR_OR_NULL(buf)) {
		pr_err(TAG "Input ptr Error\n");
		return -EINVAL;
	}
	mutex_lock(&s_mpam_mgr_config_lock);
	ret = __mpam_current_reg_dump(buf, length);
	if (ret < 0)
		goto unlock_out;
	pos += ret;

	ret = __mpam_cgroup_map_dump(buf + pos, length - pos);
	if (ret < 0)
		goto unlock_out;
	pos += ret;

	ret = __mpam_cpu_map_dump(buf + pos, length - pos);
	if (ret < 0)
		goto unlock_out;
	pos += ret;

	ret = __mpam_qos_info_dump(buf + pos, length - pos);
	if (ret < 0)
		goto unlock_out;
	pos += ret;

unlock_out:
	mutex_unlock(&s_mpam_mgr_config_lock);

	if (ret < 0) {
		pr_err(TAG "mpam_map_mgr_dump failed at pos=%d, ret=%d\n", pos, ret);
		return ret;
	}

	if ((size_t)pos >= length) {
		pr_err(TAG "cgroup dump too large, length=%zu\n", length);
		return pos;
	}
	return pos;
}

int mpam_map_mgr_task_dump(char *buf, size_t length)
{
	uint32_t partid = 0;
	int pos = 0;
	struct task_struct *p = NULL;
	struct task_struct *t = NULL;

	pos = sprintf_s(buf, length, "PID   COMM             PARTID\n");

	read_lock(&tasklist_lock);
	for_each_process_thread(p, t) {
		partid = __get_task_partid(t);
		if (partid != MPAM_PARTID_RESET) {
			pos += sprintf_s(buf + pos, length - pos,
				"%5d %-16s %d\n", t->pid, t->comm, partid);
		}
		if (pos >= length) {
			buf[length - 1] = '\0';
			/* because of for_each_process_thread is a double loop */
			goto loop_out;
		}
	}
loop_out:
	read_unlock(&tasklist_lock);

	return pos;
}

int mpam_map_mgr_high_qos_dump(char *buf, size_t length)
{
	int pos = 0;
	struct task_struct *p = NULL;
	struct task_struct *t = NULL;

	pos = sprintf_s(buf, length, "PID   COMM\n");

	read_lock(&tasklist_lock);
	for_each_process_thread(p, t) {
		if (TASK_MPAM_QI_ENABLE(t)) {
			pos += snprintf(buf + pos, length - pos, "%d %s\n",
				t->pid, t->comm);

			if (pos >= length) {
				buf[length - 1] = '\0';
				/* because of for_each_process_thread is a double loop */
				goto loop_out;
			}
		}
	}
loop_out:
	read_unlock(&tasklist_lock);

	return pos;
}
#endif

static u16 mpam_get_partid_mapped(struct task_struct *p)
{
	u16 partid = 0;

	partid = __get_task_partid(p);

	if (!partid) {
		partid = __get_cgroup_partid(p);
		if (!partid)
			partid = __get_current_cpu_partid();
	}

	return partid;
}

static inline void mpam_sync_task(struct task_struct *p, bool do_recover)
{
	u16 partid = mpam_get_partid_mapped(p);

	mpam_write_core_partid(partid, partid, do_recover);
}
/*
 * if input is not NULL:
 *   mean Initialization synchronization process, just do recover
 * if input not NULL, normal sync,
 *   sync current task partid, only current not idle
 */
static void mpam_map_sync(void *data)
{
	if (data != NULL)
		mpam_sync_task(current, true);
	else if (!is_idle_task(current))
		mpam_sync_task(current, false);
}

static inline void mpam_partid_update_sync(void *task)
{
	if (task == current)
		mpam_map_sync(NULL);
}

static void mpam_task_fresh(struct task_struct *p)
{
	struct task_struct *task_cpu_current;

	/* Get The Task Current Running CPU: Core A
	 * Then, Get the Core A Current Task
	 * if the task is running on the Core A
	 * Do smp call, sync partid
	 */
	task_cpu_current = cpu_curr(task_cpu(p));

	if (task_cpu_current == p) {
		smp_call_function_single(task_cpu(p), mpam_partid_update_sync,
					(void *)p, true);
	}
}

int mpam_set_task_partid(int pid, u16 partid)
{
	struct task_struct *task = NULL;
	u16 task_last_partid = 0;

	if (!mpam_partid_check(partid)) {
		pr_err(TAG "Input partid %u Error\n", partid);
		return -EINVAL;
	}

	rcu_read_lock();
	task = find_task_by_vpid((pid_t)pid);
	if (IS_ERR_OR_NULL(task)) {
		rcu_read_unlock();
		pr_err(TAG "pid not find\n");
		return -EINVAL;
	}

	get_task_struct(task);
	task_last_partid = __get_task_partid(task);
	rcu_read_unlock();

	if (trace_mpam_set_task_enabled()) {
		int css_id = 0;

		rcu_read_lock();
		css_id = task_css(task, mpam_subsys_id)->id;
		rcu_read_unlock();
		trace_mpam_set_task(task, css_id, task_last_partid, partid);
	}

	/* If current partid of task != new partid set, update now*/
	if (task_last_partid != partid) {
		__set_task_partid(task, partid);
		if (s_mpam_cpu_enable)
			mpam_task_fresh(task);
	}

	put_task_struct(task);
	return 0;
}

static int __mpam_get_cgrproot_children(struct cgroup_subsys_state *css_root,
					const char *str, int *cgroup_id)
{
	struct cgroup_subsys_state *child = NULL;
	char buf[MPAM_STRING_MAX] = { 0 };
	int indicator = -1;
	int path_length = 0;

	list_for_each_entry_rcu(child, &css_root->children, sibling) {
		if (!child || !child->cgroup)
			continue;

		path_length = cgroup_path(child->cgroup, buf, MPAM_STRING_MAX);
		if (path_length < 0 || path_length >= MPAM_STRING_MAX) {
			pr_err(TAG "cgroup get path error, errorcode = %d\n",
			       path_length);
			return path_length;
		}

		indicator = strncmp(buf + 1, str, path_length);
		if (indicator == 0) {
			*cgroup_id = child->id;
			return 0;
		}
	}

	pr_warn(TAG "%s not found cgroupid\n", str);
	return 0;
}

int mpam_get_cgroup_subsys_id(const char *path_str, int *cgroup_id)
{
	struct cgroup_subsys_state *css = NULL;
	struct cgroup *cgroup = NULL;
	int ret = 0;

	if (IS_ERR_OR_NULL(path_str) || IS_ERR_OR_NULL(cgroup_id)) {
		pr_err(TAG "Input ptr Error\n");
		return -EINVAL;
	}

	rcu_read_lock();
	/*
	 * cgroup_get_from_path() would be much cleaner, but that seems to be v2
	 * only. Getting current's cgroup is only a means to get a cgroup handle,
	 * use that to get to the root. Clearly doesn't work if several roots
	 * are involved.
	 */
	cgroup = task_cgroup(current, mpam_subsys_id);
	if (IS_ERR_OR_NULL(cgroup)) {
		ret = PTR_ERR(cgroup);
		goto out_unlock;
	}

	cgroup = &cgroup->root->cgrp;
	css = rcu_dereference(cgroup->subsys[mpam_subsys_id]);
	if (IS_ERR_OR_NULL(css)) {
		ret = -ENOENT;
		goto out_unlock;
	}

	ret = __mpam_get_cgrproot_children(css, path_str, cgroup_id);

out_unlock:
	if (ret < 0)
		pr_err(TAG "get cgroup id Error, errorcode = %d\n", ret);
	rcu_read_unlock();

	return ret;
}

int mpam_set_cgroup_partid(int cgroup_id, u16 partid)
{
	u16 last_partid = 0;

	if (cgroup_id <= 0 || cgroup_id >= MPAM_CGROUP_SUBSYS_MAX) {
		pr_err(TAG "input cgroupid Error, cgroup_id = %d\n", cgroup_id);
		return -EINVAL;
	}

	if (!mpam_partid_check(partid)) {
		pr_err(TAG "Input partid %u Error\n", partid);
		return -EINVAL;
	}

	mutex_lock(&s_mpam_mgr_config_lock);

	last_partid = __read_cgroup_partid(cgroup_id);

	trace_mpam_set_group(cgroup_id, last_partid, partid);
	if (last_partid != partid) {
		__set_cgroup_partid(cgroup_id, partid);
		if (s_mpam_cpu_enable)
			on_each_cpu(mpam_map_sync, NULL, true);
	}

	mutex_unlock(&s_mpam_mgr_config_lock);

	return 0;
}

int mpam_set_cpu_partid(int cpu_id, u16 partid)
{
	u32 last_partid = 0;
	int err = 0;

	if (cpu_id < 0 || !cpumask_test_cpu(cpu_id, cpu_possible_mask)) {
		pr_err(TAG "mpam cpu set out of range, input cpuid = %d\n",
		       cpu_id);
		return -EINVAL;
	}

	if (!mpam_partid_check(partid)) {
		pr_err(TAG "Input partid %u Error\n", partid);
		return -EINVAL;
	}

	mutex_lock(&s_mpam_mgr_config_lock);

	last_partid = __get_cpu_partid(cpu_id);

	trace_mpam_set_cpu(cpu_id, last_partid, partid);

	if (last_partid != partid) {
		__set_cpu_partid(cpu_id, partid);

		/*
		 * if core not online
		 * smp fail is ok
		 */
		if (s_mpam_cpu_enable)
			smp_call_function_single(cpu_id, mpam_map_sync, NULL, true);
	}

	mutex_unlock(&s_mpam_mgr_config_lock);

	return err;
}

static inline void mpam_context_switch(void __always_unused *data,
				       struct task_struct *prev,
				       struct task_struct *next)
{
	if (trace_mpam_context_cpu_enabled()) {
		int prev_cgrp_id = 0;
		int next_cgrp_id = 0;
		u32 prev_cgrp_partid = 0;
		u32 next_cgrp_partid = 0;

		rcu_read_lock();
		next_cgrp_id = task_css(next, mpam_subsys_id)->id;
		next_cgrp_partid = s_mpam_css_map[next_cgrp_id];
		if (prev != NULL) {
			prev_cgrp_id = task_css(prev, mpam_subsys_id)->id;
			prev_cgrp_partid = s_mpam_css_map[prev_cgrp_id];
		}
		rcu_read_unlock();

		trace_mpam_context_cpu(smp_processor_id(), prev, next,
				       prev == NULL ? 0 : mpam_get_partid_mapped(prev),
				       mpam_get_partid_mapped(next),
				       prev_cgrp_id, next_cgrp_id,
				       prev_cgrp_partid, next_cgrp_partid,
				       this_cpu_read(s_mpam_cpu_map),
				       read_sysreg_s(SYS_MPAM0_EL1));
	}
	mpam_sync_task(next, is_idle_task(prev));
}

int mpam_set_cpu_enable(int enable)
{
	int ret = 0;

	mutex_lock(&s_mpam_mgr_config_lock);

	if (enable && !s_mpam_cpu_enable) {
		/* Make sure cpu not into idle when register context vendorhook */
#if IS_ENABLED(CONFIG_XRING_MPAM_DEBUG)
		cpuidle_pause_and_lock();
#endif
		on_each_cpu(mpam_map_sync, (void *)true, true);
		ret = register_trace_android_vh_mpam_set(mpam_context_switch,
							 NULL);
#if IS_ENABLED(CONFIG_XRING_MPAM_DEBUG)
		cpuidle_resume_and_unlock();
#endif
		if (ret) {
			pr_err(TAG "Context Switch register Error\n");
		} else {
			s_mpam_cpu_enable = true;
			pr_info(TAG "MPAM CPU Enabled\n");
		}
	} else if (!enable && s_mpam_cpu_enable) {
		unregister_trace_android_vh_mpam_set(mpam_context_switch, NULL);
		on_each_cpu(mpam_reset_partid, NULL, true);
		s_mpam_cpu_enable = false;
		pr_info(TAG "MPAM CPU Disabled\n");
	}

	mutex_unlock(&s_mpam_mgr_config_lock);

	return ret;
}

int mpam_get_cpu_enable_status(void)
{
	return s_mpam_cpu_enable;
}

static inline void mpam_partid_map_task_init(void __always_unused *data,
					     struct task_struct *p)
{
	__set_task_partid(p, MPAM_PARTID_RESET);
	TASK_MPAM_QI_ENABLE(p) = MPAM_HIGH_QOS_UNSET;
}

static inline void __mpam_map_reset(void)
{
	int cpu_id = 0;
	int i = 0;
	struct task_struct *p = NULL;
	struct task_struct *t = NULL;

	for_each_possible_cpu(cpu_id)
		__set_cpu_partid(cpu_id, MPAM_PARTID_RESET);

	for (i = 0; i < ARRAY_SIZE(s_mpam_css_map); ++i)
		__set_cgroup_partid(i, MPAM_PARTID_RESET);

	read_lock(&tasklist_lock);
	for_each_process_thread(p, t) {
		__set_task_partid(t, MPAM_PARTID_RESET);
	}
	read_unlock(&tasklist_lock);
}

static inline int mpam_android_vendor_hooks_init(void)
{
	int ret = 0;

	ret = register_trace_android_rvh_sched_fork_init(mpam_partid_map_task_init, NULL);
	if (ret)
		pr_err(TAG
		       "register vendor hook failed, errorcode = %d\n",
		       ret);

	return ret;
}

int mpam_map_mgr_init(void)
{
	int ret = 0;

	s_mpam_cpu_enable = false;

	/* default high qos partid is the max partid */
	s_mpam_high_qos_partid = mpam_get_max_partid();
	s_mpam_qos_enable = false;
	mutex_init(&s_mpam_mgr_config_lock);

	ret = mpam_android_vendor_hooks_init();
	if (ret)
		return ret;

	__mpam_map_reset();

	return 0;
}
