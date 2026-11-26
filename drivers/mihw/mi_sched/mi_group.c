// MIUI ADD: Performance_TurboSched
#define pr_fmt(fmt) "mi_group: " fmt
#include <linux/kernel.h>
#include <linux/sched.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/mi_sched.h>
#include <linux/list.h>
#include <linux/cpu.h>
#include <linux/mi_frame_load.h>
#include "../include/mi_module.h"
#include "group.h"

#define MAX_LIST_QUEUE_NUM      6
#define MAX_LS_CREATOR		8

enum GROUP_CMD {
	APP_CHANGE_STATUS,
	CREATE_LATENCY_GROUP,
	DESTORY_LATENCY_GROUP,
	CHANGE_LS_GROUP,
	APP_CHANGE_FPS,
	TASK_CHANGE_FPS,
	CHANGE_GRP_PREFER_CID,
	CHANGE_DISPLAY,
	GROUP_CMD_TYPES,
};

struct mi_group_data {
	enum MI_APP_TYPE type;
	int id;
	unsigned int fps;
	unsigned int ls_type;
};

struct fore_uid_list {
	struct list_head list;
	int uid;
	enum MI_APP_TYPE type;
};

static LIST_HEAD(active_mi_groups);
static DEFINE_RWLOCK(active_group_lock);
static LIST_HEAD(active_ls_groups);
static DEFINE_RWLOCK(active_ls_group_lock);

static LIST_HEAD(fore_uid_list_head);
static DEFINE_SPINLOCK(fore_uid_list_head_lock);
DEFINE_SPINLOCK(period_freq_list_lock);
EXPORT_SYMBOL_GPL(period_freq_list_lock);
static unsigned int deafult_id;
static unsigned int ls_id;
static unsigned int mi_id;
static struct mi_group *mi_grp_system;
static struct mi_group *mi_grp_background;
static struct mi_group *mi_grp_display;
static struct mi_group *mi_grp_kernel;
static int ls_grp_prefer_cid = -1;
module_param(ls_grp_prefer_cid, int, 0644);
static unsigned int group_debug;
module_param(group_debug, uint, 0644);
unsigned int target_makeup_ns = 0; //NSEC_PER_MSEC

extern enum cluster_type get_cluster_type(int cpu);
extern struct mi_task_struct *get_mi_task_struct_unsafe(struct task_struct *tsk);


task_group_change_update_f task_group_change_update_hook;
void register_task_group_change_update_f(task_group_change_update_f f)
{
	task_group_change_update_hook = f;
}
EXPORT_SYMBOL_GPL(register_task_group_change_update_f);
void unregister_task_group_change_update_f(void)
{
	task_group_change_update_hook = NULL;
}
EXPORT_SYMBOL_GPL(unregister_task_group_change_update_f);
mi_update_global_period_f mi_update_global_period;
void register_mi_update_global_period_f(mi_update_global_period_f f)
{
	mi_update_global_period = f;
}
EXPORT_SYMBOL_GPL(register_mi_update_global_period_f);
void unregister_mi_update_global_period_f(void)
{
	mi_update_global_period = NULL;
}
EXPORT_SYMBOL_GPL(unregister_mi_update_global_period_f);

struct mi_group *get_mi_system_group(void)
{
	return mi_grp_system;
}
EXPORT_SYMBOL_GPL(get_mi_system_group);
struct mi_group *get_mi_back_group(void)
{
	return mi_grp_background;
}
EXPORT_SYMBOL_GPL(get_mi_back_group);
struct mi_group *get_mi_kern_group(void)
{
	return mi_grp_kernel;
}
EXPORT_SYMBOL_GPL(get_mi_kern_group);


static inline bool system_process(int uid)
{
	return (uid == 0 || uid == 1000);
}

struct list_head *get_active_mi_groups(void)
{
	return &active_mi_groups;
}
EXPORT_SYMBOL_GPL(get_active_mi_groups);

u64 get_pred_target_period(unsigned int fps)
{
	return (MSEC_PER_SEC / (fps) * NSEC_PER_MSEC - target_makeup_ns);
}
EXPORT_SYMBOL_GPL(get_pred_target_period);


static int set_target_makeup_ns(const char *buf, const struct kernel_param *kp)
{
	const char *cp = buf;
	struct list_head *grp_list, *next;
	struct mi_group *mi_grp;
	unsigned int fps, max_fps = 0;

	if (sscanf(cp, "%u", &target_makeup_ns) != 1)
		return -EINVAL;

	list_for_each_safe(grp_list, next, &active_mi_groups) {
		mi_grp = list_entry(grp_list, struct mi_group, head);
		if (!mi_grp || (mi_grp->group_type & MASK_NON_DEL_TYPE))
			continue;

		fps = mi_grp->fps;
		mi_grp->pred_target_period = get_pred_target_period(fps);
		if (max_fps < fps)
			max_fps = fps;
	}

	if (mi_update_global_period)
		mi_update_global_period(max_fps);

	return 0;
}
static int get_target_makeup_ns(char *buf, const struct kernel_param *kp)
{
	return sprintf(buf, "target_makeup_ns:%d\n", target_makeup_ns);
}

static const struct kernel_param_ops param_ops_target_makeup_ns = {
	.set = set_target_makeup_ns,
	.get = get_target_makeup_ns,
};
module_param_cb(target_makeup_ns, &param_ops_target_makeup_ns, NULL, 0644);

void init_ravg_info(struct mi_task_struct *mi_tsk)
{
	int i;
	struct mi_task_ravg *load = &mi_tsk->load;

	mi_tsk->ls_grp = NULL;
	mi_tsk->mi_grp = NULL;
	mi_tsk->free_index = 0;
	for (i = 0; i < MAX_FREE_TEMP_NUMS; i++) {
		mi_tsk->need_free_grp[i] = NULL;
	}
	mi_tsk->curr_window_cpu = 0;
	mi_tsk->prev_window_cpu = 0;
	memset(mi_tsk->curr_window_cpus, 0,
			sizeof(u64) * CPU_NUMS);
	memset(mi_tsk->prev_window_cpus, 0,
			sizeof(u64) * CPU_NUMS);
	mi_tsk->grp_curr_window_cpu = 0;
	mi_tsk->grp_prev_window_cpu = 0;
	memset(mi_tsk-> grp_prev_window_cpus, 0,
			sizeof(u64) * CPU_NUMS);
	memset(mi_tsk->grp_curr_window_cpus, 0,
			sizeof(u64) * CPU_NUMS);

	load->running_exec = 0;
	load->runnable_exec = 0;
	load->sleep_exec = 0;
	load->io_exec = 0;
	load->memstall_exec = 0;

	load->demand = 0;
	load->demand_scaled = 0;
	load->coloc_demand = 0;

	for (i = 0; i < MAX_HIST_NUMS; i++) {
		load->running_hist[i] = 0;
		load->runnable_hist[i] = 0;
		load->sum_hist[i] = 0;
		load->sum_hist_util[i] = 0;
	}

}

/*****mi_group******/
static inline void mi_group_ref_add(struct mi_group *grp)
{
	if (!grp)
		return;

	refcount_inc(&grp->usage);
}

void free_mi_group(struct mi_group *grp, struct mi_task_struct *mi_tsk)
{
	unsigned long irqflag;

	if (!grp) {
		pr_info("group has been free\n");
		return;
	}

	grp->in_period_freq_list = true;
	if (grp->group_type & MASK_NON_DEL_TYPE)
		return;

	if (unlikely(group_debug == 5))
		pr_info("free mi group %d", grp->id);

	write_lock(&active_group_lock);
	if (!list_empty(&grp->head)) {
		list_del_init(&grp->head);
		refcount_dec(&grp->usage);
	}
	write_unlock(&active_group_lock);

	spin_lock_irqsave(&period_freq_list_lock, irqflag);
	if (!list_empty(&grp->freq_head))
		list_del_init(&grp->freq_head);
	spin_unlock_irqrestore(&period_freq_list_lock, irqflag);

	if (refcount_dec_and_test(&grp->usage)) {
		if (!mi_tsk) {
			kfree(grp);
		} else {
			mi_tsk->need_free_grp[mi_tsk->free_index] = grp;
			mi_tsk->free_index++;
			mi_tsk->free_index %= MAX_FREE_TEMP_NUMS;
		}
	}
	grp = NULL;
}

void mi_group_ref_dec(struct mi_group *grp, struct mi_task_struct *mi_tsk)
{
	if (!grp)
		return;

	refcount_dec(&grp->usage);
	if (refcount_read(&grp->usage) == 2) //并发竞争
		free_mi_group(grp, mi_tsk);
}
EXPORT_SYMBOL_GPL(mi_group_ref_dec);
static void init_group_frame_ravg(struct group_frame_ravg *ravg)
{
	ravg->running_sum_exec_runtime = 0;
	ravg->runnable_sum_exec_runtime = 0;
	ravg->sleep_sum_exec_runtime = 0;
	ravg->sum_exec_runtime = 0;
}

static struct mi_group *alloc_add_mi_group(enum MI_APP_TYPE type)
{
	struct mi_group *grp = NULL;
	unsigned int i;

	grp = kzalloc(sizeof(*grp), GFP_NOWAIT);
	if (!grp) {
		return NULL;
	}

	INIT_LIST_HEAD(&(grp->freq_head));
	grp->in_period_freq_list = false;

	grp->id = mi_id++;
	grp->group_type |= 1 << type;

	grp->nr_running = 0;
	grp->window_start = 0;
	grp->window_period = 0;
	grp->target_period = 0;
	grp->mark_start = 0;


	grp->cal_cid = -1;
	grp->prefer_cluster = -1;
	atomic_set(&grp->caling_flag, 0);
	init_group_frame_ravg(&(grp->prev_frame));
	init_group_frame_ravg(&(grp->curr_frame));

	for (i = 0; i < CPU_NUMS; i++) {
		atomic_set(&grp->cpu_nr_running[i], 0);
		raw_spin_lock_init(&grp->cpu_lock[i]);
		init_group_frame_ravg(&(grp->cpu_prev_frame[i]));
		init_group_frame_ravg(&(grp->cpu_curr_frame[i]));
	}

	for(i = 0; i < NUM_SCHED_CLUSTERS; i++) {
		init_group_frame_ravg(&(grp->cluster_prev_frame[i]));
		init_group_frame_ravg(&(grp->cluster_curr_frame[i]));
		grp->cluster_mark_start[i] = 0;
		atomic_set(&grp->cluster_token_pid[i], 0);
		grp->wait_wake_flag[i] = 0;
		grp->up_pred_util[i] = false;
		grp->down_pred_util[i] = false;
	}

	refcount_set(&grp->usage, 1); //mi-grp 1

	raw_spin_lock_init(&grp->lock);
	INIT_LIST_HEAD(&grp->head);
	write_lock(&active_group_lock);
	list_add(&grp->head, &active_mi_groups);
	mi_group_ref_add(grp); //active_mi_groups mi-grp 2
	write_unlock(&active_group_lock);


	if (unlikely(group_debug == 3))
		pr_info("alloc mi group id%d[type%d]", grp->id, type);
	return grp;
}

struct mi_group *find_add_mi_group_id(int grp_id, enum MI_APP_TYPE type)
{
	struct list_head *g, *next;
	struct mi_group *grp;

	switch (grp_id) {
	case GROUP_SYSTEM:
		grp = mi_grp_system;
		break;
	case GROUP_BACKGROUND:
		grp = mi_grp_background;
		break;
	case GROUP_KERNEL:
		grp = mi_grp_kernel;
		break;
	case GROUP_DISPLAY:
		grp = mi_grp_display;
		break;
create:
	case GROUP_CREATE:
		grp = alloc_add_mi_group(type);
		break;
	default:
		if (grp_id >= mi_id)
			goto create;
		list_for_each_safe(g, next, &active_mi_groups) {
			grp = list_entry(g, struct mi_group, head);
			if (!grp)
				continue;

			if (grp->id == grp_id)
				goto ref_add;
		}
		if (grp_id >= mi_id)
			goto create;
		break;
	}
ref_add:
	if (grp)
		mi_group_ref_add(grp);

	if (unlikely(group_debug == 5))
		pr_info("find_add_mi_group_id-type%d", type);

	return grp;
}
EXPORT_SYMBOL_GPL(find_add_mi_group_id);

struct mi_group *find_mi_group_id(int grp_id, enum MI_APP_TYPE type)
{
	struct mi_group *grp = NULL;

	switch (grp_id) {
	case GROUP_SYSTEM:
		grp = mi_grp_system;
		break;
	case GROUP_BACKGROUND:
		grp = mi_grp_background;
		break;
	case GROUP_KERNEL:
		grp = mi_grp_kernel;
		break;
	case GROUP_DISPLAY:
		grp = mi_grp_display;
		break;
	default:
		break;
	}
	return grp;
}
EXPORT_SYMBOL_GPL(find_mi_group_id);

struct mi_group *find_mi_group_by_user(struct mi_user_struct *user)
{
	struct mi_group *grp;

	if (!user) {
		if (unlikely(group_debug == 2))
			pr_info("err:user is NULL in %s!!", __FUNCTION__);
		return NULL;
	}

	if (!user->default_group) {
		if (unlikely(group_debug == 2))
			pr_info("err:user->group is NULL in %s!!", __FUNCTION__);
		return NULL;
	}

	grp = user->default_group->mi_grp;
	return grp;
}
EXPORT_SYMBOL_GPL(find_mi_group_by_user);

struct mi_group *find_add_mi_group_by_user(struct mi_user_struct *user)
{
	struct mi_group *grp;


	if (!user) {
		if (unlikely(group_debug == 2))
			pr_info("err:mi-user is NULL in %s!!", __FUNCTION__);

		return NULL;
	}

	grp = find_mi_group_by_user(user);
	if (grp)
		mi_group_ref_add(grp);

	if (unlikely(group_debug == 2))
		pr_info("find by user grp%d", grp ? grp->id : -1);

	return grp;
}
EXPORT_SYMBOL_GPL(find_add_mi_group_by_user);
struct ls_group *find_ls_grp_by_task(struct mi_task_struct *mi_tsk);
struct mi_group *find_mi_group_by_task(struct task_struct *tsk, struct mi_task_struct *p)
{
	struct mi_group *grp, *user_grp;
	int i;

	if (is_idle_task(tsk))
		return NULL;

	if (!p) {
		return NULL;
	}

	grp = p->mi_grp;

	if (!grp) {
		if (unlikely(group_debug == 2 && !p->mi_user))
			pr_info("1-pid%d uid%d mi_user is NULL",
					tsk->pid, task_uid(tsk).val);

		if (tsk->flags & PF_KTHREAD) {
			p->mi_grp = find_add_mi_group_id(GROUP_KERNEL,
						KERRNEL);
			return p->mi_grp;
		}

		p->mi_grp = find_add_mi_group_by_user(p->mi_user);
		if (!p->mi_grp && system_process(MI_TASK_UID(p))) {
			p->mi_grp = find_add_mi_group_id(GROUP_SYSTEM,
						SYSTEM);
		}
		return p->mi_grp;
	}

	if (grp->group_type & GROUP_NEED_DECEL) {
		mi_group_ref_dec(grp, p);
		p->mi_grp = NULL;
		grp = NULL;
	}

	if (!grp) {
		if (unlikely(group_debug == 2 && !p->mi_user))
			pr_info("2-pid%d uid%d mi_user is NULL",
					tsk->pid, task_uid(tsk).val);
		p->mi_grp = find_add_mi_group_by_user(p->mi_user);
		if (!p->mi_grp && system_process(MI_TASK_UID(p))) {
			p->mi_grp = find_add_mi_group_id(GROUP_SYSTEM,
						SYSTEM);
		}
		return p->mi_grp;
	}

	if (!(grp->group_type & PERIOD_GROUP)) {
		if (grp->group_type & (SYSTEM_DISPLAY | APP_SYSTEM | KERNEL_GROUP))
			return p->mi_grp;

		user_grp = find_mi_group_by_user(p->mi_user);
		if (!user_grp) {
			if (unlikely(group_debug == 2))
				pr_info("err:uid%dpid%d user_grp is NULL in %s!!",
					p->owner_uid, tsk->pid, __FUNCTION__);
			return p->mi_grp;
		}

		if (grp != user_grp) { // app change status & mi group
			for (i = 0; i < NUM_SCHED_CLUSTERS; i++) {
				atomic_cmpxchg(&grp->cluster_token_pid[i], tsk->pid, 0);
			}
			mi_group_ref_dec(grp, p);
			p->mi_grp = user_grp;
			mi_group_ref_add(p->mi_grp);
		}
	}

	return p->mi_grp;
}
EXPORT_SYMBOL_GPL(find_mi_group_by_task);

/******ls_group*****/
static void free_ls_grp(struct ls_group *grp)
{
	if (!grp) {
		pr_info("ls group has been free\n");
		return;
	}

	if (unlikely(group_debug == 5))
		pr_info("free ls grp id%d", grp->id);

	write_lock(&active_ls_group_lock);
	if (!list_empty(&grp->list))
		list_del_init(&grp->list);
	write_unlock(&active_ls_group_lock);

	if (grp->mi_grp) {
		grp->mi_grp->group_type |= GROUP_NEED_DECEL;
		mi_group_ref_dec(grp->mi_grp, NULL);
		grp->mi_grp = NULL;
	}

	kfree(grp);
	grp = NULL;
}

void mi_ls_group_dec(struct ls_group *grp)
{
	if (!grp)
		return;

	refcount_dec(&(grp->usage));

	if (unlikely(group_debug == 3))
		pr_info("dec ls grp id%d[%d]",
				grp->id, refcount_read(&grp->usage));

	if (refcount_read(&grp->usage) == 2)
		free_ls_grp(grp);
}

void destory_ls_group(struct ls_group *grp)
{
	if (!grp)
		return;

	grp->flag |= GROUP_NEED_DECEL;
	grp->mi_grp->group_type |= GROUP_NEED_DECEL;

	if (unlikely(group_debug == 3))
		pr_info("destort ls grp id%d[%d]",
				grp->id, refcount_read(&grp->usage));

	mi_ls_group_dec(grp);
}

void mi_ls_group_add(struct ls_group *grp)
{
	if (!grp)
		return;

	 refcount_inc(&grp->usage);
}

struct ls_group *alloc_ls_group(enum MI_APP_TYPE type, unsigned int fps,
				unsigned int ls_type)
{
	struct ls_group *grp = NULL;

	grp = kzalloc(sizeof(*grp), GFP_NOWAIT);
	if (!grp) {
		pr_err("BUG alloc ls group failed!!!");
		return NULL;
	}

	refcount_set(&grp->usage, 1);
	grp->id = ls_id++;
	ls_id %= MAX_LS_CREATOR;

	grp->flag |= (1 << type);
	//grp->flag |= ls_type;
	grp->mi_grp = find_add_mi_group_id(GROUP_CREATE, LATENCY_SENSITIVE);
	grp->mi_grp->target_period = TARGET_PERIOD_NS(fps);


	INIT_LIST_HEAD(&grp->list);
	write_lock(&active_ls_group_lock);
	list_add(&grp->list, &active_ls_groups);
	write_unlock(&active_ls_group_lock);
	mi_ls_group_add(grp);

	return grp;
}

struct ls_group *create_ls_group(int id, enum MI_APP_TYPE type,
			unsigned int fps, unsigned int ls_type)
{
	struct task_struct *p;
	struct mi_task_struct *mi_tsk;
	struct mi_group *mi_grp;
	unsigned long irqflag;
	unsigned int i;

	if (id < 1)
		return NULL;

	p = get_pid_task(find_vpid(id), PIDTYPE_PID);
	if (unlikely(!p))
		return NULL;

	mi_tsk = get_mi_task_struct(p);
	if (unlikely(!mi_tsk)) {
		put_task_struct(p);
		return NULL;
	}

	mi_tsk->ls_grp = alloc_ls_group(type, fps, ls_type);
	if (!mi_tsk->ls_grp) {
		put_task_struct(p);
		return NULL;
	}
	mi_ls_group_add(mi_tsk->ls_grp);

	mi_tsk->ls_grp->create_pid = id;

	mi_tsk->group_flag &= ~MASK_CLEAR_JOIN_TYPE;
	mi_tsk->group_flag |= JOIN_EXPLICIT_CREATOR;

	//change old mi-task
	mi_grp = find_mi_group_by_task(p, mi_tsk);
	if (mi_grp) {
		for (i = 0; i < NUM_SCHED_CLUSTERS; i++) {
				atomic_cmpxchg(&mi_grp->cluster_token_pid[i], p->pid, 0);
		}
		mi_group_ref_dec(mi_grp, NULL);
		mi_tsk->mi_grp = NULL;
	}

	mi_tsk->mi_grp = mi_tsk->ls_grp->mi_grp;
	raw_spin_lock_irqsave(&mi_tsk->mi_grp->lock, irqflag);
	if (mi_tsk->mi_grp) {
		mi_group_ref_add(mi_tsk->mi_grp);
		if (p->on_cpu)
			mi_tsk->mi_grp->nr_running++;
	}
	raw_spin_unlock_irqrestore(&mi_tsk->mi_grp->lock, irqflag);

	if (unlikely(group_debug == 3))
		pr_info("%d create ls grp %d[usage%d] nr-running%d",
				id, mi_tsk->ls_grp->id,
				refcount_read(&mi_tsk->ls_grp->usage),
				mi_tsk->mi_grp->nr_running);

	put_task_struct(p);
	return mi_tsk->ls_grp;
}
EXPORT_SYMBOL_GPL(create_ls_group);

struct ls_group *find_ls_grp_by_task(struct mi_task_struct *mi_tsk)
{
	struct ls_group *grp = NULL;

	if (!mi_tsk)
		return NULL;

	grp = mi_tsk->ls_grp;

	if (grp && (grp->flag & GROUP_NEED_DECEL)) {
		mi_ls_group_dec(grp);
		mi_tsk->ls_grp = NULL;
		return NULL;
	}

	return grp;
}

void APP_destory_ls_group(int id)
{
	struct task_struct *p;
	struct  mi_task_struct *mi_tsk;

	if (id < 1)
		return;

	p = get_pid_task(find_vpid(id), PIDTYPE_PID);
	if (!p)
		return;

	mi_tsk = get_mi_task_struct_unsafe(p);
	if (!mi_tsk) {
		put_task_struct(p);
		return;
	}

	destory_ls_group(find_ls_grp_by_task(mi_tsk));
	mi_tsk->ls_grp = NULL;

	if (unlikely(group_debug == 3))
		pr_info("APP pid%d destory ls group", id);

	put_task_struct(p);
}

/*
static struct ls_group *find_ls_group_by_id(unsigned int id)
{
	struct ls_group *grp;
	struct list_head *g, *next;

	read_lock(&active_ls_group_lock);
	list_for_each_safe(g, next, &active_ls_groups) {
		grp = list_entry(g, struct ls_group, list);

		if (!grp)
			continue;

		if (grp->id == id) {
			read_unlock(&active_ls_group_lock);
			if (unlikely(group_debug))
				pr_info("find ls grp by id%d", id);
			return grp;
		}
	}
	read_unlock(&active_ls_group_lock);

	return NULL;
}
*/

static struct ls_group *find_ls_group_by_pid(int pid)
{
	struct task_struct *p;
	struct  mi_task_struct *mi_tsk;
	struct ls_group *grp;

	if (pid < 1)
		return NULL;

	p = get_pid_task(find_vpid(pid), PIDTYPE_PID);
	if (unlikely(!p))
		return NULL;

	mi_tsk = get_mi_task_struct(p);
	if (!mi_tsk) {
		put_task_struct(p);
		return NULL;
	}

	grp = find_ls_grp_by_task(mi_tsk);
	put_task_struct(p);
	return grp;
}

static int change_lsgroup(struct task_struct *p,
			struct ls_group *grp, unsigned int type)
{
	struct mi_task_struct *mi_tsk = get_mi_task_struct_unsafe(p);
	struct ls_group *ls_grp;
	struct mi_group *mi_grp;
	unsigned int old_ls = 0;
	unsigned long irqflag;
	int i;

	if (!mi_tsk)
		return -1;

	if (!grp && !(mi_tsk->group_flag & MASK_CLEAR_JOIN_TYPE))
		return -1;

	ls_grp = find_ls_grp_by_task(mi_tsk);
	if (ls_grp) {
		if (ls_grp == grp) {
			pr_info("err in change_lsgroup[ls_grp == grp]");
			return -1;
		}
		mi_ls_group_dec(ls_grp);
		mi_tsk->ls_grp = NULL;
		old_ls = 1;
	} else if (!grp)
		return -1;


	if (!grp) { //back2default

		if (mi_tsk->group_flag & type) {
			mi_grp = find_mi_group_by_task(p, mi_tsk);
			if (mi_grp) {
				raw_spin_lock_irqsave(&mi_grp->lock, irqflag);
				if (old_ls && p->on_cpu)
					mi_grp->nr_running--;

				if (mi_grp->nr_running < 0) {
					WARN_ON(1);
					pr_info("grp->nr_running < 0!!");
					mi_grp->nr_running = 0;
				}

				raw_spin_unlock_irqrestore(&mi_grp->lock, irqflag);
				for (i = 0; i < NUM_SCHED_CLUSTERS; i++) {
					atomic_cmpxchg(&mi_grp->cluster_token_pid[i], p->pid, 0);
				}
				mi_group_ref_dec(mi_grp, NULL);
				mi_tsk->mi_grp = NULL;
			}

			mi_tsk->group_flag &= ~MASK_CLEAR_JOIN_TYPE;
			mi_tsk->mi_grp
				= find_add_mi_group_by_user(mi_tsk->mi_user);

			if (unlikely(group_debug == 2))
				pr_info("3-pid%d uid%d",
						p->pid, task_uid(p).val);
			if (unlikely(group_debug))
				pr_info("task%d[%d==%d] back2default",
						p->pid, mi_tsk->group_flag, type);
			return 0;//back2default
		}

	} else {

		mi_tsk->ls_grp = grp;
		mi_ls_group_add(grp);

		mi_tsk->group_flag &= ~MASK_CLEAR_JOIN_TYPE;
		mi_tsk->group_flag |= type;

		mi_grp = find_mi_group_by_task(p, mi_tsk);
		if (mi_grp) {
			raw_spin_lock_irqsave(&mi_grp->lock, irqflag);
			if (old_ls && p->on_cpu)
				mi_grp->nr_running--;

			if (mi_grp->nr_running < 0) {
				WARN_ON(1);
				pr_info("grp->nr_running < 0!!");
				mi_grp->nr_running = 0;
			}
			raw_spin_unlock_irqrestore(&mi_grp->lock, irqflag);
			for (i = 0; i < NUM_SCHED_CLUSTERS; i++) {
				atomic_cmpxchg(&mi_grp->cluster_token_pid[i], p->pid, 0);
			}
			mi_group_ref_dec(mi_grp, NULL);
			mi_tsk->mi_grp = NULL;
		}

		mi_tsk->mi_grp = grp->mi_grp;
		if (mi_tsk->mi_grp) {
			mi_group_ref_add(mi_tsk->mi_grp);
			raw_spin_lock_irqsave(&mi_tsk->mi_grp->lock, irqflag);
			if (p->on_cpu)
				mi_tsk->mi_grp->nr_running++;
			raw_spin_unlock_irqrestore(&mi_tsk->mi_grp->lock, irqflag);
		}
		if (unlikely(group_debug == 3))
			pr_info("task%d[%d] change to ls grp%d[%d], nr-running%d",
					p->pid, mi_tsk->group_flag,
					grp->id, refcount_read(&grp->usage),
					mi_tsk->mi_grp->nr_running);
		return 1; //change ls grp
	}

	return -1;
}

int thread_change_ls_group_auto(struct task_struct *tsk)
{
	struct ls_group *grp = NULL;
	struct mi_task_struct *mi_tsk;

	if (unlikely(group_debug == 3))
		pr_info("tsk auto%d", tsk->pid);

	if (!tsk)
		return -1;

	if (tsk == current)
		goto change;//dequeue

	mi_tsk = get_mi_task_struct(current);
	if (!mi_tsk)
		return -1;

	grp = find_ls_grp_by_task(mi_tsk);
	if (!grp)
		return -1;
change:
	if (unlikely(group_debug == 3))
		pr_info("tsk%d auto grp%d",
				tsk->pid, grp ? grp->id : -1);

	return change_lsgroup(tsk, grp, JOIN_AUTO);
}
EXPORT_SYMBOL_GPL(thread_change_ls_group_auto);

void change_lsgroup_status(struct task_struct *p, enum MI_APP_TYPE type)
{
	struct mi_task_struct *mi_tsk = get_mi_task_struct_unsafe(p);
	struct ls_group *ls_grp;
	int old_flag;

	if (!mi_tsk)
		return;

	ls_grp = find_ls_grp_by_task(mi_tsk);
	if (!ls_grp)
		return;

	old_flag = ls_grp->flag;
	ls_grp->flag &= ~old_flag;
	ls_grp->flag |= (1 << type);
}

bool mi_group_ls_group(struct task_struct *p, int *cid)
{
	struct mi_task_struct *mi_tsk = get_mi_task_struct(p);
	struct mi_group *grp;

	return false;

	if (!mi_tsk)
		return false;

	grp = find_mi_group_by_task(p, mi_tsk);
	if (!grp)
		return false;

	if (ls_grp_prefer_cid == -1)
		return false;

	*cid = ls_grp_prefer_cid;
	if (grp->prefer_cluster >= 0)
		*cid = grp->prefer_cluster;

	return mi_tsk->group_flag & MASK_CLEAR_JOIN_TYPE;

}
EXPORT_SYMBOL_GPL(mi_group_ls_group);

/*******default_group*******/
struct mi_default_group *alloc_mi_default_group(int grp_id, enum MI_APP_TYPE type)
{
	struct mi_default_group *grp = NULL;

	grp = kzalloc(sizeof(*grp), GFP_NOWAIT);
	if (!grp) {
		pr_err("BUG alloc default group failed!!!");
		return NULL;
	}

	grp->id = deafult_id++;
	grp->flag |= 1 << type;

	grp->mi_grp = find_add_mi_group_id(grp_id, type);

	if (unlikely(group_debug == 3))
		pr_info("alloc grp_id%d type%d", deafult_id, type);
	return grp;
}

struct mi_default_group *create_mi_default_group(struct user_struct *user)
{
	int uid = user->uid.val;
	struct mi_default_group *grp = NULL;
	int debug = 0;
	struct list_head *list, *next;
	struct fore_uid_list *fl;

	if (system_process(uid)) {
		grp = alloc_mi_default_group(GROUP_SYSTEM, SYSTEM);
		debug = 1;
	} else {
		list_for_each_safe(list, next, &fore_uid_list_head) {
			if (!list)
				break;
			fl = list_entry(list, struct fore_uid_list, list);
			if (unlikely(!fl))
				continue;
			if (fl->uid == uid) {
				grp = alloc_mi_default_group(GROUP_CREATE,
						fl->type);
				break;
			}
		}

		debug += 2;

		if (!grp) {
			grp = alloc_mi_default_group(GROUP_BACKGROUND,
					BACKGROUND);
			debug += 3;
		}
	}

	if (unlikely(group_debug == 5))
		pr_info("uid:%d, debug_type:%d in %s",
				uid, debug, __FUNCTION__);

	return grp;
}

void free_mi_default_group(struct mi_default_group *grp)
{
	if (!grp) {
		pr_info("default group has been free\n");
		return;
	}

	if (!(grp->mi_grp->group_type & MASK_NON_DEL_TYPE))
		grp->mi_grp->group_type |= GROUP_NEED_DECEL;
	mi_group_ref_dec(grp->mi_grp, NULL);
	grp->mi_grp = NULL;

	if (unlikely(group_debug == 5))
		pr_info("free_mi_default_group!!!!");


	kfree(grp);
	grp = NULL;
}

/********************/
void change_group_fps(int id, unsigned int fps, enum GROUP_CMD type)
{
	struct mi_group *grp;
	kuid_t uid;
	struct user_struct *user;
	struct mi_user_struct *mi_user;
	struct task_struct *p;
	struct mi_task_struct *mi_tsk;

	switch (type) {
	case APP_CHANGE_FPS:

		if (id == 0 || id == 1000)
			return;
		uid.val = id;
		user = find_user(uid);
		if (!user)
			return;

		mi_user = get_mi_user_struct(user);
		if (!mi_user) {
			free_uid(user);
			return;
		}
		grp = find_mi_group_by_user(mi_user);

		if (grp) {
			grp->fps = fps;
			grp->target_period = TARGET_PERIOD_NS(fps);
			grp->pred_target_period = get_pred_target_period(fps);
			if (unlikely(group_debug == 4))
				pr_info("APP_CHANGE_FPS:uid%d, fps%d", id, fps);
		}

		free_uid(user);
		break;
	case TASK_CHANGE_FPS:

	    p = get_pid_task(find_vpid(id), PIDTYPE_PID);
		if (!p)
			return;

		mi_tsk = get_mi_task_struct(p);
		if (!mi_tsk) {
			put_task_struct(p);
			return;
		}

		grp = find_mi_group_by_task(p, mi_tsk);
		if (grp) {
			grp->fps = fps;
			grp->target_period = TARGET_PERIOD_NS(fps);
			grp->pred_target_period = get_pred_target_period(fps);
			if (unlikely(group_debug == 4))
				pr_info("TASK_CHANGE_FPS:pid%d, fps%d", id, fps);
		}

		put_task_struct(p);
		break;
	default:
		break;
	}
}

static void update_fore_uid_list(int user_id, enum MI_APP_TYPE type)
{
	unsigned int uid_in = 0;
	struct list_head *list, *next;
	struct fore_uid_list *fl;

	switch (type) {
	case BACKGROUND:
		spin_lock(&fore_uid_list_head_lock);
		list_for_each_safe(list, next, &fore_uid_list_head) {
			if (!list)
				return;

			fl = list_entry(list, struct fore_uid_list, list);
			if (unlikely(!fl))
				continue;

			if (fl->uid == user_id) {
				list_del_init(&fl->list);
				spin_unlock(&fore_uid_list_head_lock);
				kfree(fl);
				return;
			}
		}
		spin_unlock(&fore_uid_list_head_lock);

		break;
	case FORE_POINT:
	case FORE_NOPOINT:
		list_for_each_safe(list, next, &fore_uid_list_head) {
			if (!list)
				break;
			fl = list_entry(list, struct fore_uid_list, list);
			if (unlikely(!fl))
				continue;
			if (fl->uid == user_id) {
				fl->type = type;
				uid_in = 1;
				break;
			}
		}

		if (!uid_in) {
			fl = kzalloc(sizeof(*fl), GFP_NOWAIT);
			if (!fl) {
				return;
			}

			fl->uid = user_id;
			fl->type = type;
			INIT_LIST_HEAD(&fl->list);

			spin_lock(&fore_uid_list_head_lock);
			list_add(&fl->list, &fore_uid_list_head);
			spin_unlock(&fore_uid_list_head_lock);
		}

		break;
	default:
		break;
	}
}

static void change_APP_status(int user_id, enum MI_APP_TYPE type,
			unsigned int fps)
{
	struct user_struct *user;
	struct mi_user_struct *mi_user;
	kuid_t kuid;
	u32 old_flags;


	if (user_id == 0 || user_id == 1000) {
		if (unlikely(group_debug == 5))
			pr_info("user%d in [user_id == 0 || user_id == 1000]",
					user_id);
		return;
	}

	kuid.val = user_id;
	user = find_user(kuid);
	if (!user) {
		pr_info("!user%d in %s", user_id, __FUNCTION__);
		return;
	}

	mi_user = get_mi_user_struct(user);
	if (!mi_user) {
		free_uid(user);
		pr_info("%d-!mi_user in %s", user_id, __FUNCTION__);
		return;
	}


	switch (type) {
	case BACKGROUND:
		if (!mi_user->default_group) {
			mi_user->default_group = alloc_mi_default_group(GROUP_BACKGROUND,
							BACKGROUND);
			if (unlikely(group_debug == 5))
				pr_info("BACK !d_grp!!!!");
			goto free_uid;
		}

		old_flags = mi_user->default_group->flag;
		if (old_flags & (APP_BACKGROUND | APP_SYSTEM | KERNEL_GROUP | SYSTEM_DISPLAY)) {
			if (unlikely(group_debug == 5))
				pr_info("BACK old_flags is %d", old_flags);
			goto free_uid;
		}

		if (mi_user->default_group->mi_grp) {
			mi_user->default_group->mi_grp->group_type
							|= GROUP_NEED_DECEL;
			mi_group_ref_dec(mi_user->default_group->mi_grp, NULL);
			mi_user->default_group->mi_grp = NULL;
		}

		mi_user->default_group->mi_grp = find_add_mi_group_id(GROUP_BACKGROUND,
						BACKGROUND);

		mi_user->default_group->flag &= ~old_flags;
		mi_user->default_group->flag |= 1 << type;

		if (task_group_change_update_hook)
			task_group_change_update_hook();

		if (unlikely(group_debug == 5))
			pr_info("uid%d-id%d old%d->back%d-id%d",
								user_id, mi_user->default_group->id,
								old_flags, mi_user->default_group->flag,
								mi_user->default_group->mi_grp->id);
		break;
	case FORE_POINT:
		fallthrough;
	case FORE_NOPOINT:
		if (!mi_user->default_group) {
			mi_user->default_group = alloc_mi_default_group(GROUP_CREATE, type);
			goto free_uid;
		}

		old_flags = mi_user->default_group->flag;
		if (old_flags & APP_BACKGROUND) {
			if (mi_user->default_group->mi_grp) {
				mi_group_ref_dec(mi_user->default_group->mi_grp, NULL);
				mi_user->default_group->mi_grp = NULL;
			}

			mi_user->default_group->mi_grp = find_add_mi_group_id(GROUP_CREATE, type);

			if (task_group_change_update_hook) {
				task_group_change_update_hook();
			}
		}  else if (old_flags & (APP_SYSTEM | KERNEL_GROUP | SYSTEM_DISPLAY)) {
			if (unlikely(group_debug == 5))
				pr_info("FORE old_flags is %d", old_flags);
			goto free_uid;
		}
	
		mi_user->default_group->flag &= ~old_flags;
		mi_user->default_group->flag |= 1 << type;

		if (unlikely(group_debug == 5))
			pr_info("uid%d-id%d old%d->fore%d-id%d",
								user_id, mi_user->default_group->id,
								old_flags, type, mi_user->default_group->mi_grp->id);
		break;
	default:
		pr_info("change APP status error in %d", type);
		break;
	}

free_uid:
	if (mi_user && mi_user->default_group
			&& mi_user->default_group->mi_grp) {
		if (fps)
			mi_user->default_group->mi_grp->target_period
					= TARGET_PERIOD_NS(fps);
		else
			mi_user->default_group->mi_grp->target_period = 0;
	}

	free_uid(user);

	if (unlikely(group_debug == 5))
		pr_info("user%d old%d->new%d.", user_id, old_flags, type);
}

void change_system_to_display(int pid)
{
	struct task_struct *p, *next;
	struct mi_task_struct *mi_tsk;
	struct mi_group *mi_grp;
	int i;

	p = get_pid_task(find_vpid(pid), PIDTYPE_PID);
	if (!p)
		return;

	for_each_thread(p, next) {
		mi_tsk = get_mi_task_struct(next);
		mi_grp = find_mi_group_by_task(next, mi_tsk);
		if (mi_grp) {
			if (mi_grp->group_type & GROUP_DISPLAY)
				continue;
			for (i = 0; i < NUM_SCHED_CLUSTERS; i++) {
				atomic_cmpxchg(&mi_grp->cluster_token_pid[i], p->pid, 0);
			}
			mi_group_ref_dec(mi_grp, NULL);
			mi_tsk->mi_grp = NULL;
		}

		mi_tsk->mi_grp = find_add_mi_group_id(GROUP_DISPLAY, DISPLAY);
		if (unlikely(group_debug == 6))
			pr_info("p%d add in grp%d[%d]",
					next->pid, mi_tsk->mi_grp->id,
					mi_tsk->mi_grp->group_type);
	}

	put_task_struct(p);
}

int thread_change_ls_group_explicit(struct ls_group *grp, int pid, unsigned int type)
{
	struct task_struct *p;
	int ret;

	if (pid < 1)
		return -1;

	p = get_pid_task(find_vpid(pid), PIDTYPE_PID);
	if (!p)
		return -1;

	if (!grp)
		ret = change_lsgroup(p, NULL, type);
	else
		ret = change_lsgroup(p, grp, type);

	put_task_struct(p);
	return ret;
}
EXPORT_SYMBOL_GPL(thread_change_ls_group_explicit);

static void change_group_cid(int pid, unsigned int cid)
{
	struct mi_group *mi_grp;
	struct task_struct *p;
	struct mi_task_struct *mi_tsk;

	if (pid < 1)
		return;

	p = get_pid_task(find_vpid(pid), PIDTYPE_PID);
	if (unlikely(!p))
		return;

	mi_tsk = get_mi_task_struct(p);
	if (!mi_tsk) {
		put_task_struct(p);
		return;
	}

	mi_grp = find_mi_group_by_task(p, mi_tsk);
	if (!mi_grp) {
		put_task_struct(p);
		return;
	}

	mi_grp->prefer_cluster = cid;

	if (unlikely(group_debug == 3))
		pr_info("change_group_cid pid%d id%d 2cid%d",
				pid, mi_grp->id, cid);

	put_task_struct(p);
}

static int mi_group_open(struct inode *inode, struct file *file)
{
	return 0;
}

static int mi_group_release(struct inode *ignored, struct file *file)
{
	return 0;
}

static int mi_group_mmap(struct file *file, struct vm_area_struct *vma)
{
	return 0;
}

static long mi_group_ioctl(struct file *fp, unsigned int cmd,
				unsigned long arg)
{
	int user_cmd = _IOC_NR(cmd);
	void __user *ubuf = (void __user*)arg;
	unsigned int size = _IOC_SIZE(cmd);
	unsigned int ret = 0;
	struct mi_group_data data;
	struct ls_group *ls_grp;
	enum MI_APP_TYPE type;
	int id;
	int pid;


	if (unlikely(group_debug))
		pr_info("ioctl-in-cmd:%d", user_cmd);

	if (size != sizeof(struct mi_group_data)) {
		pr_info("err:size%d != sizeof(struct mi_group_data", size);
		ret = -EINVAL;
		goto err;
	}

	if (copy_from_user(&data, ubuf, sizeof(data))) {
		pr_info("err:copy_from_user(&data, ubuf, sizeof(data))");
		ret = -EFAULT;
		goto err;
	}

	type = data.type;
	id = data.id;
	if (unlikely(group_debug))
		pr_info("cmd:%d, id:%d, type:%d, fps:%d, lstype%d",
				user_cmd, id, type, data.fps, data.ls_type);

	switch (user_cmd) {
	case APP_CHANGE_STATUS:
		update_fore_uid_list(id, type);
		change_APP_status(id, type, data.fps); //uid
		if (unlikely(group_debug == 5))
			pr_info("change_APP_status, uid%d, type%d, fps%d",
					id, type, data.fps);

		break;
	case CREATE_LATENCY_GROUP:
		break;//temporary
		ls_grp = create_ls_group(id, type, data.fps, data.ls_type);//pid

		//thread_change_ls_group_explicit(ls_grp, id, JOIN_EXPLICIT_CREATOR);

		break;
	case DESTORY_LATENCY_GROUP:
		break;//temporary
		APP_destory_ls_group(id);//pid
		break;
	case CHANGE_LS_GROUP:
		break;//temporary
		pid = (int)data.fps;
		if (id == -1) {
			thread_change_ls_group_explicit(NULL, pid, data.ls_type);
			break;
		}

		ls_grp = find_ls_group_by_pid(id); //
		if (likely(ls_grp))
			thread_change_ls_group_explicit(ls_grp, pid, JOIN_EXPLICIT);
		else
			pr_info("err non-find ls grp");
		break;

	case APP_CHANGE_FPS:
		change_group_fps(id, data.fps, APP_CHANGE_FPS);//uid
		break;
	case TASK_CHANGE_FPS:
		change_group_fps(id, data.fps, TASK_CHANGE_FPS);//pid
		break;
	case CHANGE_GRP_PREFER_CID:
		change_group_cid(id, data.fps);//pid, cid
		break;
	case CHANGE_DISPLAY:
		change_system_to_display(id);
		break;
	default:
		break;
	}
err:
	return ret;
}

static const struct file_operations group_fops = {
	.owner = THIS_MODULE,
	.open = mi_group_open,
	.release = mi_group_release,
	.mmap = mi_group_mmap,
	.unlocked_ioctl = mi_group_ioctl,
	.compat_ioctl = mi_group_ioctl,
};

static struct miscdevice group_misc = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "mi_group",
	.fops = &group_fops,
};

//init
void init_mi_group(void)
{

	mi_grp_system = alloc_add_mi_group(SYSTEM);
	mi_grp_system->group_type |= MASK_NON_DEL_TYPE;
	mi_grp_system->in_period_freq_list = true;
	mi_grp_background = alloc_add_mi_group(BACKGROUND);
	mi_grp_background->group_type |= MASK_NON_DEL_TYPE;
	mi_grp_background->in_period_freq_list = true;
	mi_grp_display = alloc_add_mi_group(DISPLAY);
	mi_grp_display->group_type |= MASK_NON_DEL_TYPE;
	mi_grp_kernel = alloc_add_mi_group(KERRNEL);
	mi_grp_kernel->group_type |= MASK_NON_DEL_TYPE;
	mi_grp_kernel->in_period_freq_list = true;
	mi_id++; //skip 4

	misc_register(&group_misc);
	pr_info("mi group init !!!!!!");
}
void exit_mi_group(void)
{
	misc_deregister(&group_misc);
}

//END Performance_TurboSched