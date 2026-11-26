// MIUI ADD: Performance_TurboSched
#define pr_fmt(fmt) "mi-sched: " fmt

#include <linux/module.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/uaccess.h>
#include <linux/sched/signal.h>
#include <linux/mi_sched.h>
#include <linux/slab.h>
#include <linux/ktime.h>
#include <linux/hrtimer.h>
#include <linux/compat.h>

#undef TRACE_INCLUDE_PATH
#include "../../../kernel/sched/sched.h"
#include <trace/hooks/sched.h>
#include <linux/sched/cputime.h>
#include "pkg.h"
#include "../include/mi_module.h"
#ifdef CONFIG_MI_GROUP_ASSIST
#include <linux/mi_frame_load.h>
#include "group.h"
#endif

enum userlist_cmd {
	ADD_TASK,
	MOVE_TASK,
	DEL_TASK,
	CMD_NUMS,
};

struct mi_sched_work {
	struct work_struct work;
	enum userlist_cmd cmd;
	struct mi_task_struct *mi_task;
	struct mi_user_struct *mi_user;
	int uid;
};

static int curr_runtime_items;
static int uid_max_value;
static int runtime_window_size = 30;
static int runtime_enable;
static bool mi_task_has_init;
static u64 sys_update_time = 0xffffffff;
static struct work_struct mi_user_monitor_wk;
static enum cluster_type cpu_cluster_map[NR_CPUS+1];
static struct mi_user_struct zero_mi_user;
static struct user_struct user_zero = {
	.__count        = REFCOUNT_INIT(1),
	.__kabi_reserved1 = (unsigned long long)MI_USER_MAGIC_NUM,
	.__kabi_reserved2 = (unsigned long long)&zero_mi_user,
};
static struct runtime_info package_runtime_info[HISTORY_WINDOWS];
static struct kmem_cache *mi_task_struct_cachep;
static struct kmem_cache *mi_user_struct_cachep;
static struct workqueue_struct *sched_wq;
static struct sched_load_update_hooks SCHED_LOAD_UPDATE_HOOK[MI_SCHED_TYPE];
DECLARE_BITMAP(package_uid_bit, (TRACE_UID_MAX+1));
DECLARE_BITMAP(package_uid_32B, (TRACE_UID_MAX+1));

static struct mi_task_struct *__get_mi_task_struct(struct task_struct *tsk,
		bool force, int gfp_flag);
void init_package_runtime_info(struct user_struct *user);
void package_runtime_hook(u64 now);

get_interface(curr_runtime_items);
get_interface(uid_max_value);
get_interface(runtime_window_size);
get_interface(user_zero);

DEFINE_PER_CPU_SHARED_ALIGNED(struct mi_rq, mi_runqueues);
EXPORT_SYMBOL_GPL(mi_runqueues);

__read_mostly int num_sched_clusters = NUM_SCHED_CLUSTERS;
EXPORT_SYMBOL_GPL(num_sched_clusters);

static unsigned int mi_sched_debug = 0;

#define cpu_mi_rq(cpu)             (&per_cpu(mi_runqueues, (cpu)))
#define this_mi_rq()               this_cpu_ptr(&mi_runqueues)
#define task_mi_rq(p)              cpu_mi_rq(task_cpu(p))

void mi_cpu_coregroup_mask(int cpuid, struct cpumask *cpus)
{
	int cpu;
	struct cpu_topology *cpu_topo, *cpuid_topo = &cpu_topology[cpuid];

	if (cpuid_topo->cluster_id == -1)
		return;

	for_each_possible_cpu(cpu) {
		cpu_topo = &cpu_topology[cpu];

		if (cpuid_topo->cluster_id != cpu_topo->cluster_id)
			continue;
		cpumask_set_cpu(cpu, cpus);
	}
}

static void map_cpu_cluster(void)
{
	unsigned int i, j;
	struct cpumask cluster_cpus;
	struct cpumask cluster_online_cpus;
	enum cluster_type clustertype = LITTLE_CLUSTER;

	for_each_online_cpu(i) {
		cpumask_clear(&cluster_cpus);
		mi_cpu_coregroup_mask(i, &cluster_cpus);
		cpumask_and(&cluster_online_cpus, &cluster_cpus, cpu_online_mask);

		if (i != cpumask_first(&cluster_online_cpus))
			continue;

		for_each_cpu(j, &cluster_cpus)
			cpu_cluster_map[j] = clustertype;
		clustertype++;
	}
	if (!cpu_cluster_map[NR_CPUS])
		cpu_cluster_map[NR_CPUS] = 1;
}

enum cluster_type get_cluster_type(int cpu)
{
	// The caller should ensure that this does not happen
	if (unlikely(cpu < 0 || cpu >= NR_CPUS))
		return 0;

	if (!cpu_cluster_map[NR_CPUS])
		map_cpu_cluster();

	return cpu_cluster_map[cpu] < num_sched_clusters ? cpu_cluster_map[cpu] : 0;
}
EXPORT_SYMBOL_GPL(get_cluster_type);

static void init_pkg_runtime_info(struct package_runtime_info *pkg)
{
	int i;

	for (i = 0; i < HISTORY_WINDOWS; i++)
		pkg->sup_cluster_runtime[i] =
			pkg->big_cluster_2_runtime[i] =
			pkg->big_cluster_1_runtime[i] =
			pkg->little_cluster_runtime[i] = 0;
}

static void update_pkg_runtime_info(struct package_runtime_info *pkg,
		int curr_items, u64 sup_rtime, u64 big_2_rtime, u64 big_1_rtime, u64 little_rtime)
{
	pkg->sup_cluster_runtime[curr_items] = sup_rtime;
	pkg->big_cluster_2_runtime[curr_items] = big_2_rtime;
	pkg->big_cluster_1_runtime[curr_items] = big_1_rtime;
	pkg->little_cluster_runtime[curr_items] = little_rtime;
}

static void init_mi_user_struct(struct mi_user_struct *mi_user,
		struct user_struct *user)
{
	mi_user->magic_num = MAGIC_INUSE_NUM;
	rwlock_init(&mi_user->lock);
	INIT_LIST_HEAD(&mi_user->list);
	mi_user->flag = MASK_MI_NORUSER;
	mi_user->user = user;
	refcount_inc(&user->__count);
	init_pkg_runtime_info(&mi_user->pkg);
#ifdef CONFIG_MI_GROUP_ASSIST
	mi_user->default_group = create_mi_default_group(user);
#endif
}

static inline struct mi_user_struct *alloc_mi_user_struct_node(int flag)
{
	return kmem_cache_alloc(mi_user_struct_cachep, flag);
}

static void destroy_mi_userlist(struct mi_user_struct *mi_user)
{
	struct mi_task_struct *mi_task;
	struct list_head *p, *next;

	list_for_each_safe(p, next, &mi_user->list) {
		mi_task = list_entry(p, struct mi_task_struct, list);
		list_del(&mi_task->list);
		mi_task->mi_user = NULL;
		mi_task->in_user_list = false;
	}
}

static void free_mi_user_struct(struct user_struct *user)
{
	struct mi_user_struct *mi_user;

	if (unlikely(mi_sched_debug)) 
		pr_info("User %d free mem\n",
			user->uid.val);

	if (user->__kabi_reserved1 != MI_USER_MAGIC_NUM)
		return;

	user->__kabi_reserved1 = 0;
	mi_user = (struct mi_user_struct *)user->__kabi_reserved2;

	if (mi_user->magic_num != MAGIC_INUSE_NUM)
		pr_err("Mi user struct has been destoryed\n");
#ifdef CONFIG_MI_GROUP_ASSIST
	free_mi_default_group(mi_user->default_group);
#endif
	mi_user->magic_num = 0;
	write_lock_irq(&mi_user->lock);
	if (!list_empty(&mi_user->list))
		destroy_mi_userlist(mi_user);
	write_unlock_irq(&mi_user->lock);
	kmem_cache_free(mi_user_struct_cachep, mi_user);
}

struct mi_user_struct *get_mi_user_struct(struct user_struct *user)
{
	if (user->__kabi_reserved1 == MI_USER_MAGIC_NUM)
		return (struct mi_user_struct *)user->__kabi_reserved2;
	return NULL;
}
EXPORT_SYMBOL_GPL(get_mi_user_struct);

static struct mi_user_struct *__get_mi_user_struct(struct user_struct *user,
			int gfp_flag)
{
	struct mi_user_struct *mi_user;

	if (user->__kabi_reserved1 == MI_USER_MAGIC_NUM)
		return (struct mi_user_struct *)user->__kabi_reserved2;

	if (unlikely(in_interrupt()))
		return NULL;

	mi_user = alloc_mi_user_struct_node(gfp_flag);
	if (!mi_user)
		return NULL;

	init_mi_user_struct(mi_user, user);
	user->__kabi_reserved2 = (unsigned long)mi_user;
	user->__kabi_reserved1 = MI_USER_MAGIC_NUM;
	return mi_user;
}

static int mi_task_world_init(int *count)
{
	int failed = 0;
	int success = 0;
	struct task_struct *g, *t;

	struct mi_task_struct *mi_task;

	rcu_read_lock();
	for_each_process_thread(g, t) {
		get_task_struct(t);

		if (is_compat_thread(task_thread_info(t))) {
			if (task_uid(t).val < TRACE_UID_MAX)
				set_bit(task_uid(t).val, package_uid_32B);
		}
		mi_task = __get_mi_task_struct(t, true,
				GFP_ATOMIC);
		if (!mi_task) {
			pr_err("tsk %s %d alloc mi_task failed\n",
					t->comm,
					t->pid);
			failed ++;
		} else
			success ++;

		put_task_struct(t);
	}

	rcu_read_unlock();
	if (count)
		*count = success;

	return failed;
}

static void mi_user_roll_wk(struct work_struct *work)
{
	u64 walltime, timecost;
	struct user_struct *user;
	struct mi_user_struct *mi_user;
	struct package_runtime_info *user_pkg;

	int success_cnt, failed_cnt;
	kuid_t uid;
	int bit;

	if (unlikely(!mi_task_has_init)) {
		mi_task_has_init = true;
		walltime = ktime_to_us(ktime_get());
		failed_cnt = mi_task_world_init(&success_cnt);
		timecost = ktime_to_us(ktime_get()) - walltime;
		pr_info("Mi-task world init suc %d, fai %d tcost %llu\n",
				success_cnt,
				failed_cnt,
				timecost);
	}

	for_each_set_bit(bit, package_uid_bit,
			MIN(uid_max_value + 1, TRACE_UID_MAX - 1)) {
		uid.val = bit;
		user = find_user(uid);
		if (user) {
			mi_user = __get_mi_user_struct(user, GFP_KERNEL);
			if (!mi_user) {
				free_uid(user);
				goto check_refcount;
			}

			user_pkg = &mi_user->pkg;
			update_pkg_runtime_info(user_pkg, curr_runtime_items,
				user_pkg->sup_cluster_runtime[HISTORY_ITMES],
				user_pkg->big_cluster_2_runtime[HISTORY_ITMES],
				user_pkg->big_cluster_1_runtime[HISTORY_ITMES],
				user_pkg->little_cluster_runtime[HISTORY_ITMES]);
			free_uid(user);
		} else {
			mi_user = get_mi_user_struct(&user_zero);
			user_pkg = &mi_user->pkg;
			update_pkg_runtime_info(user_pkg, curr_runtime_items,
				user_pkg->sup_cluster_runtime[HISTORY_ITMES],
				user_pkg->big_cluster_2_runtime[HISTORY_ITMES],
				user_pkg->big_cluster_1_runtime[HISTORY_ITMES],
				user_pkg->little_cluster_runtime[HISTORY_ITMES]);
		}

check_refcount:
		if (user && refcount_read(&user->__count) == 1) {
			clear_bit(user->uid.val, package_uid_bit);
			free_mi_user_struct(user);
			free_uid(user);
		}
	}

	package_runtime_info[curr_runtime_items].update_time = sys_update_time;
	sys_update_time = get_jiffies_64();
	package_runtime_info[HISTORY_ITMES].update_time = sys_update_time;
	++curr_runtime_items;
	curr_runtime_items %= HISTORY_ITMES;
}

static struct user_struct *task_user(struct task_struct *tsk)
{
	struct user_struct *user;

	rcu_read_lock();
	user = task_cred_xxx(tsk, user);
	if (likely(user)) {
		user = get_uid(user);
		rcu_read_unlock();
		return user;
	}
	rcu_read_unlock();

	return &user_zero;
}

static void init_mi_task_struct(struct mi_task_struct *mi_task,
		struct task_struct *tsk)
{
	mi_task->magic_num = MAGIC_INUSE_NUM;
#ifdef CONFIG_CFS_BANDWIDTH_MI
	mi_task->bd_data.magic_num = MI_TASK_BANDWIDTH_DATA_MAGIC_WRAPPER;
#endif
	mi_task->owner_uid = -1;
	mi_task->in_user_list = false;
	mi_task->in_work_wq = false;
	mi_task->mi_user = NULL;
	mi_task->owner = tsk;
	mi_task->flag  = 0;
	mi_task->double_cyc_sum = 0;
	cpumask_copy(&mi_task->cpus_allowed, &tsk->cpus_mask);
	init_pkg_runtime_info(&mi_task->pkg);
#ifdef CONFIG_MI_GROUP_ASSIST
	init_ravg_info(mi_task);
	mi_task->idle_flag = is_idle_task(tsk);
	mi_task->load_state = 0;
	mi_task->wake_grp = NULL;
	mi_task->wake_group_type = 0;
#endif
	/*init must be called in static*/
	init_gt_task(mi_task);

	RB_CLEAR_NODE(&mi_task->run_node);
	mi_task->on_pkg_tree = 0;
	mi_task->enqueue_from_wakeup = false;
	mi_task->enqueue_tm = 0;
	mi_task->boost_end_jif = 0;
	mi_task->old_cid = -1;
	mi_task->touch_jif = 0;
	mi_task->link_owner_pid = 0;
	mi_task->wakeup = 0;
	mi_task->cs_or_spin_time = 0;
	mi_task->task_state = 0;
	INIT_LIST_HEAD(&mi_task->lt_list);
	mi_task->rwsem = NULL;
	mi_task->mutex = NULL;
}

static inline struct mi_task_struct *alloc_mi_task_struct_node(int flag)
{
	return kmem_cache_alloc(mi_task_struct_cachep, flag);
}

static struct mi_task_struct *__get_mi_task_struct(struct task_struct *tsk,
		bool force, int gfp_flag)
{
	struct mi_task_struct *mi_task;

	if (tsk->android_oem_data1[0] == MI_TASK_MAGIC_NUM)
		return (struct mi_task_struct *)tsk->android_oem_data1[1];

	if (unlikely(in_interrupt()) || !force)
		return NULL;

	mi_task = alloc_mi_task_struct_node(gfp_flag);
	if (!mi_task)
		return NULL;

	init_mi_task_struct(mi_task, tsk);
	tsk->android_oem_data1[1] = (unsigned long long)mi_task;
	tsk->android_oem_data1[0] = MI_TASK_MAGIC_NUM;
	return mi_task;
}


bool mi_task_exiting(struct task_struct *p)
{
	if (unlikely(!p))
		return true;

	if (unlikely(p->exit_state))
		return true;

	if (unlikely(p->__state == TASK_DEAD))
		return true;

	return false;
}
EXPORT_SYMBOL_GPL(mi_task_exiting);

struct mi_task_struct *get_mi_task_struct(struct task_struct *tsk)
{
	if (unlikely(mi_task_exiting(tsk)))
		return NULL;

	if (tsk->android_oem_data1[0] == MI_TASK_MAGIC_NUM)
		 return (struct mi_task_struct *)tsk->android_oem_data1[1];

	return NULL;
}
EXPORT_SYMBOL_GPL(get_mi_task_struct);

struct mi_task_struct *get_mi_task_struct_unsafe(struct task_struct *tsk)
{
	if (tsk && tsk->android_oem_data1[0] == MI_TASK_MAGIC_NUM)
		 return (struct mi_task_struct *)tsk->android_oem_data1[1];

	return NULL;
}
EXPORT_SYMBOL_GPL(get_mi_task_struct_unsafe);

#if IS_ENABLED(CONFIG_MI_KERNEL_MONITOR)
struct mi_kernel_monitor *metis_get_mi_kernel_monitor(struct task_struct *p)
{
	struct mi_task_struct *mi_task = get_mi_task_struct(p);
	if (unlikely(!mi_task))
		return NULL;
	return &(mi_task->monitor);
}
EXPORT_SYMBOL_GPL(metis_get_mi_kernel_monitor);
#endif

bool is_32B_user(int uid)
{
	if (uid >= TRACE_UID_MAX)
		return true;

	return test_bit(uid, package_uid_32B);
}
EXPORT_SYMBOL_GPL(is_32B_user);

static void task_add_work(struct work_struct *data)

{
	struct mi_sched_work *sched_work = container_of(data,
			struct mi_sched_work, work);
	struct mi_task_struct *mi_task = sched_work->mi_task;
	struct mi_user_struct *mi_user = sched_work->mi_user;
	struct mi_user_struct *old_user = NULL;
	int uid = sched_work->uid;
#ifdef CONFIG_MI_GROUP_ASSIST
	unsigned int i;
#endif

	switch (sched_work->cmd) {
	case ADD_TASK:
		write_lock_irq(&mi_user->lock);
		if (mi_task->in_work_wq && !mi_task->in_user_list) {
			list_add(&mi_task->list, &mi_user->list);
			mi_task->in_work_wq = false;
			mi_task->in_user_list = true;
		}
		mi_task->mi_user = mi_user;
		mi_task->owner_uid = uid;
		write_unlock_irq(&mi_user->lock);
#ifdef CONFIG_MI_GROUP_ASSIST
		if (!mi_task->mi_grp) { //new
			if (unlikely(!mi_user))
				pr_info("ADD TASK mi-user is NULL!!!");
			mi_task->mi_grp = find_add_mi_group_by_user(mi_user);
		}
#endif
		break;

	case DEL_TASK:
		old_user = mi_task->mi_user;
		if (old_user) {
			write_lock_irq(&old_user->lock);
			if (mi_task->in_work_wq && mi_task->in_user_list) {
				list_del(&mi_task->list);
				mi_task->in_work_wq = false;
				mi_task->in_user_list = false;
			}
			mi_task->mi_user = NULL;
			mi_task->owner_uid = -1;
			write_unlock_irq(&old_user->lock);
		}
		mi_task->mi_user = NULL;
		mi_task->owner_uid = -1;
#ifdef CONFIG_MI_GROUP_ASSIST
		if (mi_task->mi_grp &&
				!(mi_task->mi_grp->group_type & PERIOD_GROUP)) {
			for (i = 0; i < NUM_SCHED_CLUSTERS; i++) {
				atomic_cmpxchg(&mi_task->mi_grp->cluster_token_pid[i],
					mi_task->owner->pid, 0);
			}
			mi_group_ref_dec(mi_task->mi_grp, mi_task);
			mi_task->mi_grp = NULL;
		}
#endif
		break;

	case MOVE_TASK:
		old_user = mi_task->mi_user;
		if (old_user) {
			write_lock_irq(&old_user->lock);
			if (mi_task->in_user_list) {
				list_del(&mi_task->list);
				mi_task->in_user_list = false;
			}
			mi_task->mi_user = NULL;
			mi_task->owner_uid = -1;
			write_unlock_irq(&old_user->lock);
		}
		write_lock_irq(&mi_user->lock);
		if (mi_task->in_work_wq && !mi_task->in_user_list) {
			list_add(&mi_task->list, &mi_user->list);
			mi_task->in_work_wq = false;
			mi_task->in_user_list = true;
		}
		mi_task->mi_user = mi_user;
		mi_task->owner_uid = uid;
		write_unlock_irq(&mi_user->lock);
#ifdef CONFIG_MI_GROUP_ASSIST
		if (mi_task->mi_grp
			&& !(mi_task->mi_grp->group_type & PERIOD_GROUP)) {
			for (i = 0; i < NUM_SCHED_CLUSTERS; i++) {
				atomic_cmpxchg(&mi_task->mi_grp->cluster_token_pid[i],
					mi_task->owner->pid, 0);
			}
			mi_group_ref_dec(mi_task->mi_grp, mi_task);
			if (unlikely(!mi_user))
				pr_info("MOVE TASK1 mi-user is NULL!!!");
			mi_task->mi_grp = find_add_mi_group_by_user(mi_user);
		//need update load, but may deadlock, so select no-update
		} else if (!mi_task->mi_grp) {
			if (unlikely(!mi_user))
				pr_info("MOVE TASK2 mi-user is NULL!!!");
			mi_task->mi_grp = find_add_mi_group_by_user(mi_user);
		}

#endif
		break;
	default: 
		break;
	}

	mi_task->in_work_wq = false;

	put_task_struct(mi_task->owner);
	free_uid(mi_user->user);
	kfree(sched_work);
}

static void task_add_to_userlist(struct mi_task_struct *mi_task,
		struct mi_user_struct *mi_user, int uid, enum userlist_cmd cmd)
{
	struct mi_sched_work *work;

	if (unlikely(!mi_task->owner))
		return;

	work = (struct mi_sched_work *)kmalloc(sizeof(struct mi_sched_work),
			GFP_ATOMIC);
	if (!work)
		return;

	mi_task->in_work_wq = true;
	get_task_struct(mi_task->owner);
	get_uid(mi_user->user);

	work->cmd = cmd;
	work->mi_task = mi_task;
	work->mi_user = mi_user;
	work->uid = uid;
	INIT_WORK(&work->work, task_add_work);
	queue_work(sched_wq, &work->work);
}

static void check_userlist(struct rq *rq, struct task_struct *tsk)
{

	struct user_struct *user;
	struct mi_user_struct *mi_user;
	struct mi_task_struct *mi_task;
	int uid;

	if (is_idle_task(tsk))
		return;

	user = task_user(tsk);
	/* No processes for this user,assign it as user_zero */
	if (unlikely(!user))
		return;

	uid = user->uid.val;
	mi_user = get_mi_user_struct(user);
	if (unlikely(!mi_user))
		goto free_user;

	if (unlikely(refcount_read(&tsk->usage) == 0))
		goto free_user;

	get_task_struct(tsk);
	mi_task = get_mi_task_struct(tsk);
	if (unlikely(!mi_task)) {
		put_task_struct(tsk);
		goto free_user;
	}

	/* task move from one userlist to another*/
	if (unlikely(mi_task->in_user_list && mi_task->owner_uid != uid
			&& !mi_task->in_work_wq))
		task_add_to_userlist(mi_task, mi_user, uid, MOVE_TASK);

	/*new task bind to userlist*/
	if (unlikely(!mi_task->in_user_list && !mi_task->in_work_wq))
		task_add_to_userlist(mi_task, mi_user, uid, ADD_TASK);

	put_task_struct(tsk);
free_user:
	if (likely(user != &user_zero))
		free_uid(user);
}

static void update_task_runtime_info(struct task_struct *tsk, u64 delta, int cpu)
{
	enum cluster_type clustertype = get_cluster_type(cpu);
	struct user_struct *user;
	struct mi_user_struct *mi_user;
	struct package_runtime_info *user_pkg;
	struct mi_task_struct *mi_task;
	struct package_runtime_info *task_pkg;
	int uid, curr_items = (curr_runtime_items % HISTORY_ITMES);

	if (!runtime_enable || pause_mode)
		return;

	if (is_idle_task(tsk))
		return;

	user = task_user(tsk);
	/* No processes for this user,assign it as user_zero */
	if (!user)
		user = &user_zero;

	uid = user->uid.val;
	if (uid < 0)
		return;
	if (is_compat_thread(task_thread_info(tsk))) {
		if (uid < TRACE_UID_MAX)
			set_bit(uid, package_uid_32B);
	}

	mi_user = get_mi_user_struct(user);
	if (!mi_user) {
		if (uid > TRACE_UID_MAX-1)
			uid = TRACE_UID_MAX-1;

		if (!test_and_set_bit(uid, package_uid_bit)) {
			refcount_inc(&user->__count);
			if (uid > uid_max_value)
				uid_max_value = uid;
		}
		goto free_user_struct;
	}

	user_pkg = &mi_user->pkg;
	mi_task = get_mi_task_struct(tsk);
	if (!mi_task)
		goto free_user_struct;

	task_pkg = &mi_task->pkg;

	switch (clustertype) {
	case BIG_CLUSTER:
		task_pkg->sup_cluster_runtime[HISTORY_ITMES] += delta;
		user_pkg->sup_cluster_runtime[HISTORY_ITMES] += delta;
		break;

#if NUM_SCHED_CLUSTERS > 3
	case MID_CLUSTER_2:
		task_pkg->big_cluster_2_runtime[HISTORY_ITMES] += delta;
		user_pkg->big_cluster_2_runtime[HISTORY_ITMES] += delta;
		break;
#endif
#if NUM_SCHED_CLUSTERS > 2
	case MID_CLUSTER_1:
		task_pkg->big_cluster_1_runtime[HISTORY_ITMES] += delta;
		user_pkg->big_cluster_1_runtime[HISTORY_ITMES] += delta;
		break;
#endif

	case LITTLE_CLUSTER:
		task_pkg->little_cluster_runtime[HISTORY_ITMES] += delta;
		user_pkg->little_cluster_runtime[HISTORY_ITMES] += delta;
		break;
	default:
		break;
	}

	update_pkg_runtime_info(task_pkg, curr_items,
			task_pkg->sup_cluster_runtime[HISTORY_ITMES],
			task_pkg->big_cluster_2_runtime[HISTORY_ITMES],
			task_pkg->big_cluster_1_runtime[HISTORY_ITMES],
			task_pkg->little_cluster_runtime[HISTORY_ITMES]);

free_user_struct:
	if (likely(user != &user_zero))
		free_uid(user);
}

void update_pkg_load(struct task_struct *tsk, int cpu, int flag,
		u64 wallclock, u64 delta)
{
	int mod;

	update_task_runtime_info(tsk, delta, cpu);
	for (mod = 0; mod < MI_SCHED_TYPE; mod++) {
		if (SCHED_LOAD_UPDATE_HOOK[mod].f)
			SCHED_LOAD_UPDATE_HOOK[mod].f(tsk, cpu, flag,
					wallclock, delta);
	}
}
EXPORT_SYMBOL_GPL(update_pkg_load);

void register_sched_load_update_hook(int mod, update_task_load_hook f)
{
	if (mod >= MI_SCHED_TYPE) {
		pr_err("invalid mod register\n");
		return;
	}

	pr_info("mod %d %s now\n", mod, __FUNCTION__);
	SCHED_LOAD_UPDATE_HOOK[mod].f = f;
}
EXPORT_SYMBOL(register_sched_load_update_hook);

void unregister_sched_load_update_hook(int mod)
{
	if (mod >= MI_SCHED_TYPE) {
		pr_err("invalid mod unregister\n");
		return;
	}

	pr_info("mod %d %s now\n", mod, __FUNCTION__);
	SCHED_LOAD_UPDATE_HOOK[mod].f = NULL;
}
EXPORT_SYMBOL(unregister_sched_load_update_hook);


bool pkg_enable(void)
{
	return !pause_mode;
}
EXPORT_SYMBOL_GPL(pkg_enable);

void mi_sched_tick(void *nouse, struct rq *rq)/*should run in timer interrupt*/
{
	u64 now = jiffies_64;

	if (!runtime_enable || pause_mode)
		return;

	check_userlist(rq, rq->curr);
	if ((now - sys_update_time) < runtime_window_size * HZ)
		return;

	queue_work_on(0, system_long_wq, &mi_user_monitor_wk);
}
EXPORT_SYMBOL(mi_sched_tick);

void mi_task_fork(void *nouse, struct task_struct *tsk)
{
	struct mi_task_struct *mi_task;

	if (tsk) {
		tsk->android_oem_data1[1] = 0;
		tsk->android_oem_data1[0] = 0;
		mi_task = __get_mi_task_struct(tsk, true,
				GFP_KERNEL);
		if (!mi_task)
			pr_err("tsk %s %d alloc mi_task failed\n",
					tsk->comm,
					tsk->pid);
	}
}
EXPORT_SYMBOL(mi_task_fork);

static void init_user_zero(struct user_struct *user)
{
	struct mi_user_struct *mi_user;

	mi_user = get_mi_user_struct(user);
	if (!mi_user)
		return;

	init_mi_user_struct(mi_user, user);
	user->uid.val = 0;
	set_bit(0, package_uid_bit);
	if (0 > uid_max_value)
		uid_max_value = 0;
	refcount_inc(&user->__count);
}

void free_mi_task_struct(void *nouse, struct task_struct *tsk)
{
	struct mi_task_struct *mi_task;
	struct mi_user_struct *mi_user;
	struct mi_rq *rq;
#ifdef CONFIG_MI_GROUP_ASSIST
	struct ls_group *ls_grp;
	struct mi_group *mi_grp;
	unsigned int i;
#endif

	if (tsk->android_oem_data1[0] == MI_TASK_MAGIC_NUM) {
		tsk->android_oem_data1[0] = 0;
		mi_task = (struct mi_task_struct *)tsk->android_oem_data1[1];
		if (mi_task->magic_num == MAGIC_INUSE_NUM) {
			unsigned long irqflag;
			rq = task_mi_rq(tsk);
			mi_task->magic_num = 0;
			if (mi_task->in_user_list && mi_task->mi_user) {
				mi_user = mi_task->mi_user;
				write_lock_irq(&mi_user->lock);
				mi_task->mi_user = NULL;
				if (likely(mi_task->in_user_list))
					list_del(&mi_task->list);
				write_unlock_irq(&mi_user->lock);
			}

			if (mi_task->on_pkg_tree == MI_TASK_ON_PKG_TREE) {
				mi_task->on_pkg_tree = 0;
				if (!RB_EMPTY_NODE(&mi_task->run_node)) {
					rb_erase_cached(&mi_task->run_node, &rq->vip_tasks);
					RB_CLEAR_NODE(&mi_task->run_node);
				}
			}
			spin_lock_irqsave(&rq->low_lt_lock, irqflag);
			if (!list_empty(&mi_task->lt_list)) {
				list_del_init(&mi_task->lt_list);
			}
			spin_unlock_irqrestore(&rq->low_lt_lock, irqflag);

#ifdef CONFIG_MI_GROUP_ASSIST
			ls_grp = mi_task->ls_grp;
			if (ls_grp) {
				if (ls_grp->create_pid == tsk->pid)
					destory_ls_group(ls_grp);
				else
					mi_ls_group_dec(ls_grp);
			}

			mi_grp = mi_task->mi_grp;
			if (mi_grp) {
				for (i = 0; i < NUM_SCHED_CLUSTERS; i++)
					atomic_cmpxchg(&mi_grp->cluster_token_pid[i], tsk->pid, 0);
				mi_group_ref_dec(mi_grp, NULL);
			}
			for (i = 0; i < MAX_FREE_TEMP_NUMS; i++) {
				mi_grp = mi_task->need_free_grp[i];
				if (mi_grp) {
					kfree(mi_grp);
				}
			}
#endif
			kmem_cache_free(mi_task_struct_cachep, mi_task);
		}
	}

}
EXPORT_SYMBOL(free_mi_task_struct);

struct runtime_info *get_package_runtime_info(void)
{
	return package_runtime_info;
}

void oem_update_num_sched_clusters(int clusters)
{
	num_sched_clusters = clusters;
}
EXPORT_SYMBOL_GPL(oem_update_num_sched_clusters);

static int __init mi_sched_init(void)
{
	int i;

	printk(KERN_ERR "in %s\n", __func__);
	mi_task_struct_cachep = kmem_cache_create("mi_task_struct",
			sizeof(struct mi_task_struct), 0,
			SLAB_HWCACHE_ALIGN|SLAB_PANIC|SLAB_ACCOUNT,
			NULL);

	mi_user_struct_cachep = kmem_cache_create("mi_user_struct",
			sizeof(struct mi_user_struct), 0,
			SLAB_HWCACHE_ALIGN|SLAB_PANIC|SLAB_ACCOUNT,
			NULL);


	sched_wq = alloc_workqueue("mi_sched", WQ_UNBOUND, 0);
	if (!sched_wq)
		goto err;

	create_runtime_proc();
	for (i = 0; i < HISTORY_WINDOWS; i++)
		package_runtime_info[i].update_time = 0;

	init_user_zero(&user_zero);
	INIT_WORK(&mi_user_monitor_wk, mi_user_roll_wk);
	sys_update_time = get_jiffies_64();
	package_runtime_info[HISTORY_ITMES].update_time = sys_update_time;
	package_runtime_info[HISTORY_ITMES + 1].update_time = sys_update_time;
	register_trace_android_vh_free_task(free_mi_task_struct, NULL);
	//register_trace_android_rvh_sched_fork_init(mi_task_fork, NULL);
	register_trace_android_vh_scheduler_tick(mi_sched_tick, NULL);
#ifdef CONFIG_MI_GROUP_ASSIST
	init_mi_group();
#endif
	runtime_enable = 1;
	return 0;

err:
	kmem_cache_destroy(mi_task_struct_cachep);
	kmem_cache_destroy(mi_user_struct_cachep);
	return 0;
}

static void __exit mi_sched_exit(void)
{
	printk(KERN_ERR "in %s\n", __func__);
#ifdef CONFIG_MI_GROUP_ASSIST
	exit_mi_group();
#endif
	delete_runtimeproc();
	kmem_cache_destroy(mi_task_struct_cachep);
	kmem_cache_destroy(mi_user_struct_cachep);
}

module_init(mi_sched_init);
module_exit(mi_sched_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("pkg runtime info calc by David");
// END Performance_TurboSched
