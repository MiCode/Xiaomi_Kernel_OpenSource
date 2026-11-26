// MIUI ADD: Performance_TurboSched
#define pr_fmt(fmt) "flw: " fmt
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/cpu.h>
#include <linux/sched.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/time.h>
#include <linux/miscdevice.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/uaccess.h>
#include <linux/irq_work.h>
#include <linux/pkg_stat.h>
#include <linux/sched/walt.h>
#include "../../../kernel/sched/walt/walt.h"
#include "../include/mi_module.h"
#include "../mi_sched/group.h"
#include "cpugov_mi.h"
//#include "mi_frame_pmu.h"
#include "trace.h"

#define MAX_FREQ_NUMS	2
#define MAX_WINDOW_NUMS	5
#define DEFAULT_FPS	60

#define CPU_NUMS	8
DECLARE_PER_CPU_SHARED_ALIGNED(struct mi_rq, mi_runqueues);
#define cpu_mi_rq(cpu)             (&per_cpu(mi_runqueues, (cpu)))
#define this_mi_rq()               this_cpu_ptr(&mi_runqueues)
#define task_mi_rq(p)              cpu_mi_rq(task_cpu(p))

enum CPUFREQ_LOAD_POLICY {
	GRP_UTIL,
	CPU_UTIL, //1-util_policy
	GRP_MAX_UTIL, //2
	GRP_AVG_UTIL,//3
	SUM_AVG_UTIL, //4
	MAX_CID_UTIL,//5
	SUM_FORE_AVG_UTIL,//6
	ADD_SYS_BACK, //7
	MAX_AVG_UTIL,//8-choose_result_util_policy
	NORMAL_RUNNINGTIME,//9
	CPU_NR_RUNNING_RUNNINGTIME,//10
	NORMAL_RUNTIME, //11-cal_running_time_type
	CPUFREQ_LOAD_POLICY_NUMS,
};

enum UTIL_BOOST_POLICY {
	UTIL_BOOST_CONV,
	UTIL_BOOST_DECL,
	UTIL_BOOST_CONV_PERF,
	UTIL_BOOST_PERF,
};
#define MASK_UTIL_BOOST_CONV		(1 << UTIL_BOOST_CONV) //1
#define MASK_UTIL_BOOST_DECL		(1 << UTIL_BOOST_DECL) //2
#define MASK_UTIL_BOOST_CONV_PERF	(1 << UTIL_BOOST_CONV_PERF) //4
#define MASK_UTIL_BOOST_PERF		(1 << UTIL_BOOST_PERF) //8

enum miframe_cmd {
	QUEUE_BUFFER = 1,
	VSYNC_TOUCH,
	FPS_CHANGE,
};

enum load_task_state {
    INACTIVE,
    WOKEN,        // 已被唤醒
    MIGRATED      // 迁移待更新
};

struct mi_load_data {
        int pid;
        unsigned int fps;
};

struct window_load_items {
	raw_spinlock_t lock;
	u64 window_start; //global frame

	u64 last_window_start;//adjust for async
	u64 last_window_period;
	u64 llast_window_period;

	u64 grp_util[NUM_SCHED_CLUSTERS];
	u64 cluster_util[NUM_SCHED_CLUSTERS];
	unsigned int divisor;
};

struct frame_load_rq {
	u64 need_sleep_irq_exec;
	u64 prev_need_sleep_irq_exec;
	u64 need_sleep_io_exec;
	u64 prev_need_sleep_io_exec;
};

enum PERCENT_TYPE {
	FORE,
	SYS,
	BACK,
	MAX_PERCENT_NUMS,
};



struct period_traced {
	int pid;
	unsigned int fps;
	struct list_head head;
//	struct pmc_event_info info;
};

static LIST_HEAD(period_freq_list);
extern spinlock_t period_freq_list_lock;
static LIST_HEAD(period_list);
static DEFINE_SPINLOCK(period_list_lock);
//static DEFINE_PER_CPU(struct frame_load_rq, load_rq);
static struct window_load_items window_load_history;
static atomic_t flw_work_in_process;
//static struct irq_work flw_migrate_irq_work;
static struct irq_work flw_cpufreq_irq_work;
static struct irq_work flw_async_cpufreq_irq_work;
static struct irq_work flw_change_status_irq_work;
static int period_traced_pid;
static unsigned int hist_freq_num;
static bool ioctl_flag;
static atomic64_t flw_irq_work_lastq_ws;
static unsigned int cur_record_freq[NUM_SCHED_CLUSTERS];
static u64 last_freq_change_time[NUM_SCHED_CLUSTERS];
static u64 sum_freq_rt[NUM_SCHED_CLUSTERS][MAX_FREQ_NUMS];
static unsigned int sum_avg_freq[NUM_SCHED_CLUSTERS];
static unsigned int hist_nums;
static struct proc_dir_entry *frame_load_dir;
static struct proc_dir_entry *flw_dir;
static struct proc_dir_entry *taskgrpid_entry;
static struct proc_dir_entry *usergrpid_entry;
static struct proc_dir_entry *group_dir;
static struct proc_dir_entry *all_group_show_entry;
static unsigned int grp_traced_pid = 0;
static int grp_traced_uid = 0;
static u64 pred_cpu_fps_period;
static u64 cpu_fps_period;
static unsigned int util_policy;
module_param(util_policy, uint, 0644);
static unsigned int grp_percent;
module_param(grp_percent, uint, 0644);
static unsigned int flw_debug;
module_param(flw_debug, uint, 0644);
static unsigned int choose_result_util_policy = MAX_CID_UTIL;
module_param(choose_result_util_policy, uint, 0644);
static unsigned int back_percent = 5;
module_param(back_percent, uint, 0644);
static unsigned int sys_percent = 20;
module_param(sys_percent, uint, 0644);
static unsigned int kern_percent = 100;
module_param(kern_percent, uint, 0644);
static unsigned int expand_shift;
module_param(expand_shift, uint, 0644);
static unsigned int target_delta_flag = 1;
module_param(target_delta_flag, uint, 0644);
static unsigned int freq_target_delta_flag = 1;
module_param(freq_target_delta_flag, uint, 0644);
static unsigned int cal_running_time_type = NORMAL_RUNNINGTIME;
module_param(cal_running_time_type, uint, 0644);
static unsigned int frame_vip_boost;
module_param(frame_vip_boost, uint, 0644);
static unsigned int frame_drop_boost;
module_param(frame_drop_boost, uint, 0644);
static unsigned int frame_util_boost[NUM_SCHED_CLUSTERS] = {1, 1};
module_param_array(frame_util_boost, uint, NULL, 0644);
static unsigned int util_boost_percent[NUM_SCHED_CLUSTERS] = {0};
module_param_array(util_boost_percent, uint, NULL, 0644);
static unsigned int util_zero_boost_percent[NUM_SCHED_CLUSTERS] = {20, 20};
module_param_array(util_zero_boost_percent, uint, NULL, 0644);
static unsigned int down_util_margin[NUM_SCHED_CLUSTERS] = {80, 20};
module_param_array(down_util_margin, uint, NULL, 0644);

unsigned int skip_walt_result[NUM_SCHED_CLUSTERS];

extern unsigned int target_makeup_ns;
extern u64 get_pred_target_period(unsigned int);
extern bool mi_task_exiting(struct task_struct *);
extern void walt_update_task_ravg(struct task_struct *p, struct rq *rq, int event,
						u64 wallclock, u64 irqtime);
extern void register_mi_update_fravg(mi_update_fravg_hooks f);
extern void unregister_mi_update_fravg(void);
extern void register_walt_update_hooks(walt_window_update_f f);
extern void unregister_walt_update_hooks(void);
extern struct list_head *get_active_mi_groups(void);
extern struct mi_group *find_mi_group_by_task(struct task_struct *, struct mi_task_struct *);
extern u64 get_scale_exec_time(u64 delta, int cpu, struct walt_task_struct *wts);
extern int cpu_is_waiting_on_io(struct rq *rq);
extern enum cluster_type get_cluster_type(int cpu);
extern bool is_new_task(struct task_struct *p);
extern void mi_set_fas_req(struct mi_task_struct *p);
extern struct mi_task_struct *get_mi_task_struct_unsafe(struct task_struct *tsk);
extern void register_task_group_change_update_f(task_group_change_update_f f);
extern void unregister_task_group_change_update_f(void);
extern void register_mi_migrate_hook(mi_migrate_fload_f f);
extern void unregister_mi_migrate_hook(void);
extern void register_mi_update_group_nr(mi_update_group_nr_hooks f);
extern void unregister_mi_update_group_nr(void);
extern int migtgov_register(void);
extern void migtgov_unregister(void);
extern struct mi_group *find_mi_group_by_user(struct mi_user_struct *user);
extern void register_mi_migarte_fix_fld_hooks(mi_migarte_fix_fld_f);
extern void unregister_mi_migarte_fix_fld_hooks(void);
extern struct mi_group *get_mi_system_group(void);
extern struct mi_group *get_mi_back_group(void);
extern struct mi_group *get_mi_kern_group(void);
extern void register_mi_update_global_period_f(mi_update_global_period_f f);
extern void unregister_mi_update_global_period_f(void);
extern void register_ui_task_detect(int mod, task_detect_f ui_detect,
		task_detect_f ui_pipeline_detect);
extern void unregister_ui_task_detect(int mod);
extern struct mi_group *find_add_mi_group_by_user(struct mi_user_struct *user);
extern struct mi_group *find_add_mi_group_id(int grp_id, enum MI_APP_TYPE type);
extern struct mi_group *find_mi_group_id(int grp_id, enum MI_APP_TYPE type);

/*
extern void register_mi_dequeue_task_fair_hook(int mod, mi_dequeue_task_fair f);
extern void unregister_mi_dequeue_task_fair_hook(int mod);
extern void register_mi_enqueue_task_fair_hook(int mod, mi_enqueue_task_fair f);
extern void unregister_mi_enqueue_task_fair_hook(int mod);
*/

//global frame
static void update_frame_period(unsigned int pid, unsigned int fps)
{
	struct list_head *p, *next;
	struct period_traced *pt;

	if (pid && fps) {

		list_for_each_safe(p, next, &period_list) {
			pt = list_entry(p, struct period_traced, head);
			if (unlikely(!pt))
				continue;
			if (pt->pid == pid) {
				pt->fps = fps;
				break;
			}
		}
		period_traced_pid = pid;
		window_load_history.last_window_period = TARGET_PERIOD_NS(fps);
		pred_cpu_fps_period = get_pred_target_period(fps);
		cpu_fps_period = TARGET_PERIOD_NS(fps);
		ioctl_flag = 1;
	} else {
		u64 target_period, pred_target_period;

		ioctl_flag = 0;
		period_traced_pid = 0;
		if (fps > 0) {
			target_period = TARGET_PERIOD_NS(fps);
			pred_target_period = get_pred_target_period(fps);
		} else {
			target_period = TARGET_PERIOD_NS(DEFAULT_FPS);
			pred_target_period = get_pred_target_period(DEFAULT_FPS);
		}

		cpu_fps_period = target_period;
		pred_cpu_fps_period = pred_target_period;
		window_load_history.divisor = target_period >> SCHED_CAPACITY_SHIFT;
		window_load_history.last_window_period = target_period;
		window_load_history.window_start = 0;

		list_for_each_safe(p, next, &period_list) {
			pt = list_entry(p, struct period_traced, head);
			if (unlikely(!pt))
				continue;
			list_del_init(&pt->head);
			kfree(pt);
		}
	}
}

static int set_update_fps(const char *buf, const struct kernel_param *kp)
{
	const char *cp = buf;
	unsigned int uid, fps;

	if (sscanf(cp, "%u,%u", &uid, &fps) != 2)
		return -EINVAL;

	update_frame_period(uid, fps);

	return 0;
}

static int get_update_fps(char *buf, const struct kernel_param *kp)
{
	return sprintf(buf, "ioctl:%u period:%llu pred%llu, period_pid:%d\n",
			ioctl_flag,
			cpu_fps_period / NSEC_PER_MSEC,
			pred_cpu_fps_period / NSEC_PER_MSEC,
			period_traced_pid);
}

static const struct kernel_param_ops param_ops_fps = {
	.set = set_update_fps,
	.get = get_update_fps,
};

module_param_cb(update_frame_fps, &param_ops_fps, NULL, 0644);

static void update_gloabal_target_period(unsigned int fps)
{
	if (unlikely(!fps))
		return;

	cpu_fps_period = TARGET_PERIOD_NS(fps);
	pred_cpu_fps_period = get_pred_target_period(fps);
}

static inline void flw_irq_work_queue(struct irq_work *work)
{
	if (likely(cpu_online(raw_smp_processor_id())))
		irq_work_queue(work);
	else
		irq_work_queue_on(work, cpumask_any(cpu_online_mask));
}

static inline u64 scale_time_to_miutil(u64 d, unsigned int divisor)
{
	do_div(d, divisor);
	return d;
}

static inline u64 scale_time_to_miload(u64 d)
{
	return d << SCHED_CAPACITY_SHIFT;
}

unsigned int find_cal_divisor(u64 pred_target_period, u64 target_period, u64 real_period)
{
	unsigned int divisor;
	switch (target_delta_flag) {
	case 3:
		divisor = target_period >> SCHED_CAPACITY_SHIFT;
		break;
	case 2:
		if (target_period < real_period)
			divisor = target_period >> SCHED_CAPACITY_SHIFT;
		else
			divisor = real_period >> SCHED_CAPACITY_SHIFT;
		break;
	case 1:
		if (pred_target_period < real_period)
			divisor = pred_target_period >> SCHED_CAPACITY_SHIFT;
		else
			divisor = real_period >> SCHED_CAPACITY_SHIFT;
		break;
	case 0:
	default:
		divisor = real_period >> SCHED_CAPACITY_SHIFT;
		break;
	}
	return divisor;
}

static void fix_fload_in_irq(struct rq *rq)
{
	struct mi_rq *m_rq = cpu_mi_rq(cpu_of(rq));
	u64 fs, prev_fs;
	int i;
	struct load_subs *ls = m_rq->ls;


	fs = m_rq->frame_start_group;
	prev_fs = fs - window_load_history.last_window_period;

	for (i = 0; i < MAX_TRACE_MIG; i++) {
		if (ls[i].fs == fs) {
			m_rq->cur_frame_exec -= ls[i].subs;
			m_rq->nt_cur_frame_exec -= ls[i].nt_subs;
			if (unlikely(flw_debug == 12))
				printk("[%d]fs=%llu,sub=%llu,rq->cur=%llu\n",
					cpu_of(rq), prev_fs,
					ls[i].subs, m_rq->cur_frame_exec);
		} else if (ls[i].fs == prev_fs) {
			m_rq->prev_frame_exec -= ls[i].subs;
			m_rq->nt_prev_frame_exec -= ls[i].nt_subs;
			if (unlikely(flw_debug == 12))
				printk("[%d]fs=%llu,sub=%llu,rq->prev=%llu\n",
					cpu_of(rq), prev_fs,
					ls[i].subs, m_rq->prev_frame_exec);
		}

		ls[i].subs = 0;
		ls[i].nt_subs = 0;
	}

	//assert
	if ((s64)m_rq->cur_frame_exec < 0) {
		if (unlikely(flw_debug == 13))
			printk("mi_rq->cur_frame_exec < 0\n");
		m_rq->cur_frame_exec = 0;
	}

	if ((s64)m_rq->prev_frame_exec < 0) {
		if (unlikely(flw_debug == 13))
			printk("mi_rq->prev_frame_exec < 0\n");
		m_rq->prev_frame_exec = 0;
	}

	if ((s64)m_rq->nt_cur_frame_exec < 0) {
		if (unlikely(flw_debug == 13))
			printk("mi_rq->nt_cur_frame_exec < 0\n");
		m_rq->nt_cur_frame_exec = 0;
        }

	if ((s64)m_rq->nt_prev_frame_exec < 0) {
		if (unlikely(flw_debug == 13))
			printk("mi_rq->nt_prev_frame_exec < 0\n");
		m_rq->nt_prev_frame_exec = 0;
	}

}

static inline void create_submig_entry(struct mi_rq *rq, u64 fs, int index)
{
	rq->ls[index].fs = fs;
	rq->ls[index].subs = 0;
	rq->ls[index].nt_subs = 0;
}

static int get_submig_index(struct mi_rq *rq, u64 fs)
{
	int i;
	u64 oldest = ULLONG_MAX;
	u64 oldest_index;

	for (i = 0; i < MAX_TRACE_MIG; i++) {
		u64 entry_fs = rq->ls[i].fs;

		if (entry_fs == fs)
			return i;

		if (entry_fs < oldest) {
			oldest = entry_fs;
			oldest_index = i;
		}
	}
	create_submig_entry(rq, fs, oldest_index);
	return oldest_index;
}

static void update_cluster_fls(struct mi_task_struct *mi_tsk, int cpu,
				struct mi_rq *rq, bool new_task)
{
	struct walt_sched_cluster *cluster = cpu_cluster(cpu);
	struct cpumask cluster_cpus = cluster->cpus;
	int i = -1;
	u64 fs, prev_fs;

	if (ioctl_flag) {
		fs = window_load_history.window_start;
	} else {
		fs = rq->frame_start_group;
	}

	prev_fs = fs - window_load_history.last_window_period;

	cpumask_clear_cpu(cpu, &cluster_cpus);

	raw_spin_lock(&cluster->load_lock);
	for_each_cpu(i, &cluster_cpus) {
		int index;
		rq = cpu_mi_rq(i);


		if (mi_tsk->curr_window_cpus[i]) {
			index = get_submig_index(rq, fs);
			rq->ls[index].subs += mi_tsk->curr_window_cpus[i];
			if (new_task)
				rq->ls[index].nt_subs +=
					mi_tsk->curr_window_cpus[i];
			mi_tsk->curr_window_cpus[i] = 0;
		}

		if (mi_tsk->prev_window_cpus[i]) {
			index = get_submig_index(rq, prev_fs);
			rq->ls[index].subs += mi_tsk->prev_window_cpus[i];
			if (new_task)
				rq->ls[index].nt_subs +=
					mi_tsk->prev_window_cpus[i];
			mi_tsk->prev_window_cpus[i] = 0;
		}
	}

	raw_spin_unlock(&cluster->load_lock);
}

static void migrate_inter_cluster_fload(bool add, struct task_struct *p,
					int cpu, bool new_task, bool inter_cluster)
{
	struct mi_task_struct *mi_tsk;
	struct mi_rq *rq = cpu_mi_rq(cpu);
	//struct mi_group *grp;

	if (is_idle_task(p) || mi_task_exiting(p)) {
		return;
	}

	mi_tsk = get_mi_task_struct(p);
	if (!mi_tsk)
		return;
	//grp = find_mi_group_by_task(p, mi_tsk);

	if (add) {
		if (inter_cluster) {
			mi_tsk->curr_window_cpus[cpu] = mi_tsk->curr_window_cpu;
			mi_tsk->prev_window_cpus[cpu] = mi_tsk->prev_window_cpu;

			rq->prev_frame_exec += mi_tsk->prev_window_cpu;
			rq->cur_frame_exec += mi_tsk->curr_window_cpu;

			if (new_task) {
				rq->nt_prev_frame_exec += mi_tsk->prev_window_cpu;
				rq->nt_cur_frame_exec += mi_tsk->curr_window_cpu;
			}
		}

	} else {
		if (inter_cluster) {
			if (rq->cur_frame_exec < mi_tsk->curr_window_cpus[cpu]) {
				if (unlikely(flw_debug == 13))
					printk("rq->cur_frame_exec < mi_tsk->curr_window_cpus[%d]\n",
							cpu);
				rq->cur_frame_exec = mi_tsk->curr_window_cpus[cpu];
			}
			rq->cur_frame_exec -= mi_tsk->curr_window_cpus[cpu];

			if (rq->prev_frame_exec < mi_tsk->prev_window_cpus[cpu]) {
				rq->prev_frame_exec = mi_tsk->prev_window_cpus[cpu];
				if (unlikely(flw_debug == 13))
					printk("rq->prev_frame_exec < mi_tsk->prev_window_cpus[%d]\n",
						cpu);
			}
			rq->prev_frame_exec -= mi_tsk->prev_window_cpus[cpu];

			if (new_task) {
				if (rq->nt_cur_frame_exec < mi_tsk->curr_window_cpus[cpu])
					rq->nt_cur_frame_exec = mi_tsk->curr_window_cpus[cpu];
				rq->nt_cur_frame_exec -= mi_tsk->curr_window_cpus[cpu];

				if (rq->nt_prev_frame_exec < mi_tsk->prev_window_cpus[cpu])
					rq->nt_prev_frame_exec = mi_tsk->prev_window_cpus[cpu];
				rq->nt_prev_frame_exec -= mi_tsk->prev_window_cpus[cpu];
			}

			mi_tsk->curr_window_cpus[cpu] = 0;
			mi_tsk->prev_window_cpus[cpu] = 0;
			update_cluster_fls(mi_tsk, cpu, rq, new_task);
		}

	}

	if (unlikely(flw_debug == 15)) {
		printk("migrate[%d][pid%d-cpu%d], prev%llu, curr%llu, tsk-prev%llu, tsk-curr%llu, prev%llu, curr%llu inter%d\n",
				add, p->pid, cpu,
				rq->prev_frame_exec, rq->cur_frame_exec,
				mi_tsk->prev_window_cpu, mi_tsk->curr_window_cpu,
				mi_tsk->prev_window_cpus[cpu], mi_tsk->curr_window_cpus[cpu], inter_cluster);

	}
}


static void fixup_grp_pred_runnable(struct task_struct *p, struct mi_task_struct *mi_tsk, int cpu,
															s64 demand_scaled_delta)
{
	struct mi_group *grp;
	s64 cumulative_runnable_avg_scaled;
	struct group_frame_status *stats;

	grp = find_mi_group_by_task(p, mi_tsk);
	if (!grp) {
		if (unlikely(flw_debug == 1))
			printk("%d have no mi-group\n", p->pid);
		return;
	}
	refcount_inc(&grp->usage);
	stats = &grp->stats;
	cumulative_runnable_avg_scaled = stats->cumulative_runnable_avg_scaled + demand_scaled_delta;
	if (cumulative_runnable_avg_scaled < 0) {
		if (unlikely(flw_debug == 1))
			printk("grp-id%d, cumulative_runnable_avg_scaled < 0\n", grp->id);
		cumulative_runnable_avg_scaled = 0;
	}
	stats->cumulative_runnable_avg_scaled = (u64)cumulative_runnable_avg_scaled;
	mi_group_ref_dec(grp, mi_tsk);
}

static void fixup_grp_pred_comm(struct task_struct *p, struct mi_task_struct *mi_tsk, int cpu,
												struct mi_task_ravg *tsk_ravg, u32 new)
{
	struct mi_task_ravg *ravg = &mi_tsk->load;
	s64 demand_scaled_delta = (s64)new - ravg->demand_scaled;

	fixup_grp_pred_runnable(p, mi_tsk, cpu, demand_scaled_delta);

}

static void update_task_in_frame_end(struct task_struct *p, struct mi_task_struct *mi_tsk, unsigned int divisor,
							int samples, int cpu)
{

	u64 sum = 0, max = 0, avg = 0;
	u64 runtime, runtime_scaled;
	u32 demand = 0, demand_scaled = 0;
	struct mi_task_ravg *ravg = &mi_tsk->load;
	unsigned int i;

	runtime = mi_tsk->load.running_exec
		+ mi_tsk->load.runnable_exec;
	runtime_scaled = scale_time_to_miutil(runtime, divisor);

	ravg->running_hist[hist_nums]
			= mi_tsk->load.running_exec;
	ravg->runnable_hist[hist_nums]
			= mi_tsk->load.runnable_exec;
	ravg->sum_hist[hist_nums]
			= runtime;
	ravg->sum_hist_util[hist_nums]
			= runtime_scaled;
	hist_nums++;
	hist_nums %= MAX_HIST_NUMS;

	for (i = 0; i < MAX_HIST_NUMS; i++) {
		sum += ravg->sum_hist[hist_nums];
		if (ravg->sum_hist[hist_nums] > max)
			max = ravg->sum_hist[hist_nums];
	}

	ravg->running_exec = 0;
	ravg->runnable_exec = 0;
	ravg->sleep_exec = 0;

	ravg->io_exec = 0;
	ravg->memstall_exec = 0;

	avg = div64_u64(sum, MAX_HIST_NUMS);
	demand = MAX(avg, runtime);
	demand_scaled = scale_time_to_miutil(demand, divisor);

	if (task_on_rq_queued(p))
		fixup_grp_pred_comm(p, mi_tsk, cpu, ravg, demand_scaled);

	ravg->demand = demand;
	ravg->demand_scaled = demand_scaled;
	ravg->coloc_demand = avg;
}

static void add_to_task_load(struct task_struct *p,
			struct mi_task_struct *mi_tsk,
			struct mi_group *grp, int cpu,
			u64 delta, u32 fstat, struct walt_task_struct *wts,
			int event)
{
	unsigned int lflags = mi_tsk->load.flags;

	delta = get_scale_exec_time(delta, cpu, wts);

	if (fstat & PKG_TASK_BUSY) {
		mi_tsk->load.running_exec += delta;
	} else if (fstat & FRAME_STAT_TASKBUSY) {
		mi_tsk->load.runnable_exec += delta;

	} else if (!fstat)
		mi_tsk->load.sleep_exec += delta;


	if (lflags & POINTED_TRACKED_IOWAIT)
		mi_tsk->load.io_exec += delta;
	else if (lflags & POINTED_MEMSTALL)
		mi_tsk->load.memstall_exec += delta;

	if (p->in_iowait) {
		if (event == PUT_PREV_TASK)
			mi_tsk->load.flags |= POINTED_TRACKED_IOWAIT;
		else if (event == TASK_WAKE)
			mi_tsk->load.flags &= ~POINTED_TRACKED_IOWAIT;
	}

	//now no modify < frame_period
	if (unlikely(flw_debug == 8))
		printk("pid[%d]fstat%d delta%llu flag%d\n",
				p->pid, fstat, delta, mi_tsk->load.flags);
}

static void adjust_frame_start(u64 *frame_start, u64 *frame_period, u64 wallclock)
{
	if (wallclock >= *frame_start)
		return;

	*frame_start -= *frame_period;
}

static void mi_frame_task_ravg(struct task_struct *p, struct rq *rq, u32 fstat,
			u64 wallclock, u64 irqtime, int event)
{
	struct mi_task_struct *mi_tsk;
	u64 window_start;
	u64 frame_period = window_load_history.last_window_period;
	struct walt_task_struct *wts = (struct walt_task_struct *)android_task_vendor_data(p);
	u64 delta, mark_start = wts->mark_start;
	bool new_frame;
	unsigned int cpu = cpu_of(rq);
	struct mi_group *grp = NULL;
	unsigned int divisor;

	if (is_idle_task(p) || mi_task_exiting(p))
		return;

	mi_tsk = get_mi_task_struct(p);
	if (!mi_tsk)
		return;

	grp = find_mi_group_by_task(p, mi_tsk);
	if (grp) {
		if (grp->group_type & GROUP_NEED_DECEL) {
			grp = NULL;
		} else {
			refcount_inc(&grp->usage);
		}
	}

	if (ioctl_flag) {
		if (grp && grp->window_start
			&& !(grp->group_type & MASK_NON_DEL_TYPE)) {
			window_start = grp->window_start;

			if (grp->window_period) {
				frame_period = grp->window_period;
				adjust_frame_start(&window_start, &frame_period, wallclock);
			}
			if (wallclock < window_start) {
				mi_group_ref_dec(grp, mi_tsk);
				return;
			}
			divisor = find_cal_divisor(grp->pred_target_period,
				grp->target_period, grp->window_period);
		} else {
			window_start = window_load_history.window_start;
			adjust_frame_start(&window_start, &frame_period, wallclock);
			if (wallclock < window_start) {// no-history now
				if (grp)
					mi_group_ref_dec(grp, mi_tsk);
				return;
			}
			divisor = find_cal_divisor(pred_cpu_fps_period,
				cpu_fps_period, window_load_history.last_window_period);
		}
	} else {
		window_start = cpu_mi_rq(cpu)->frame_start_group;
		divisor = find_cal_divisor(pred_cpu_fps_period,
				cpu_fps_period, window_load_history.last_window_period);
	}

	new_frame = mark_start <= window_start;

	if (!new_frame) {
		add_to_task_load(p, mi_tsk, grp, cpu, wallclock - mark_start,
					fstat, wts, event);
		goto done;
	}

	delta = window_start - mark_start;
	if (delta > frame_period)
		delta = frame_period;

	add_to_task_load(p, mi_tsk, grp, cpu, delta, fstat, wts, event);
	update_task_in_frame_end(p, mi_tsk, divisor, 1, cpu);

	add_to_task_load(p, mi_tsk, grp, cpu, wallclock - window_start,
				fstat, wts, event);

done:
	if (grp)
		mi_group_ref_dec(grp, mi_tsk);
	if (unlikely(flw_debug == 7))
		printk("p%d: running%llu, runnable%llu\n",
			p->pid, mi_tsk->load.running_exec,
			mi_tsk->load.runnable_exec);
}

static void clear_grp_ravg(struct group_frame_ravg *ravg)
{

	ravg->running_sum_exec_runtime = 0;
	ravg->runnable_sum_exec_runtime = 0;
	ravg->sleep_sum_exec_runtime = 0;
	ravg->sum_exec_runtime = 0;
}

static void update_grp_period(unsigned int id, struct group_frame_ravg *prev,
				struct group_frame_ravg *curr, int full_window)
{

	if (unlikely(full_window)) {
		clear_grp_ravg(curr);
	}

	prev->running_sum_exec_runtime = curr->running_sum_exec_runtime;
	prev->runnable_sum_exec_runtime = curr->runnable_sum_exec_runtime;
	prev->sleep_sum_exec_runtime = curr->sleep_sum_exec_runtime;
	prev->sum_exec_runtime = curr->sum_exec_runtime;

	clear_grp_ravg(curr);

	if (unlikely(flw_debug == 9))
		printk("flw-cur_traced%d start%llu grp-%d-update_grp_period! prunning%llu, prunnable%llu, sum%llu\n",
			period_traced_pid, window_load_history.window_start,
			id, prev->running_sum_exec_runtime,
			prev->runnable_sum_exec_runtime,
			prev->sum_exec_runtime);

}

static void add_to_grp_frame_load(struct mi_group *mi_grp,
				struct group_frame_ravg *grp_ravg, u64 delta,
				u32 fstat, struct walt_task_struct *wts,
				int cpu, bool special_type, int nr)
{
	int cpu_nr = atomic_read(&mi_grp->cpu_nr_running[cpu]);

	if (fstat & PKG_TASK_BUSY)
		grp_ravg->running_sum_exec_runtime += delta;
	else if (fstat & FRAME_STAT_TASKBUSY)
		grp_ravg->runnable_sum_exec_runtime += delta; //dulp
	else if (!fstat) {
		grp_ravg->sleep_sum_exec_runtime += delta; //
		return;
	}

	switch (cal_running_time_type) {
	case NORMAL_RUNNINGTIME:
		grp_ravg->sum_exec_runtime = grp_ravg->running_sum_exec_runtime;
		break;
	case CPU_NR_RUNNING_RUNNINGTIME:
		if (fstat & PKG_TASK_BUSY)
			grp_ravg->sum_exec_runtime += delta;
		else if (fstat & FRAME_STAT_TASKBUSY) {
			if (cpu_nr == 1)
				grp_ravg->sum_exec_runtime += delta;
		}
		break;
	case NORMAL_RUNTIME:
	default:
		grp_ravg->sum_exec_runtime = grp_ravg->running_sum_exec_runtime
				+ grp_ravg->runnable_sum_exec_runtime;
		break;

	}

	if (unlikely(flw_debug == 3))
		printk("[%d-%d]runnable%llu running%llu sum%llu delta%llu, fstat%d, cid-nr%d, cpu-nr%d\n",
				cpu, mi_grp->id, grp_ravg->runnable_sum_exec_runtime,
				grp_ravg->running_sum_exec_runtime,
				grp_ravg->sum_exec_runtime,
				delta, fstat, nr, cpu_nr);
}

static int account_busy_for_group_demand(struct rq *rq, struct task_struct *p,
		struct walt_task_struct *wts, int event)
{
	if (is_idle_task(p))
		return 0;

	if (event == TASK_WAKE)
		return 0;

	if (event == PICK_NEXT_TASK && rq->curr == rq->idle)
		return 0;

	return 1;
}

static void mi_update_group_group(struct task_struct *p, int cpu, int event)
{
	struct mi_task_struct *mi_tsk;
	struct mi_group *grp = NULL;
	struct walt_task_struct *wts = (struct walt_task_struct *)android_task_vendor_data(p);
	int cid = get_cluster_type(cpu);

	if (!skip_walt_result[cid])
		return;

	if (is_idle_task(p))
		return;

	mi_tsk = get_mi_task_struct_unsafe(p);
	if (!mi_tsk) {
		if (unlikely(flw_debug == 15))
			printk("%d[event%d]-mi-tsk is NULL\n", p->pid, event);
		return;
	}

	grp = find_mi_group_by_task(p, mi_tsk);
	if (event == TASK_WAKE && mi_tsk->load_state == INACTIVE) {
		if (unlikely(!grp))
			return;
		mi_tsk->wake_grp = grp;
		mi_tsk->wake_group_type = grp->group_type;
	} else if (wts->enqueue_after_migration != 0
			&& event == TASK_UPDATE
			&& mi_tsk->load_state == MIGRATED) {
		if (unlikely(!grp))
			return;
		mi_tsk->wake_grp = grp;
		mi_tsk->wake_group_type = grp->group_type;
	} else if ((event == TASK_MIGRATE && mi_tsk->load_state == WOKEN)
			|| (event == PUT_PREV_TASK && !task_is_runnable(p) && mi_tsk->load_state == WOKEN)) {
		if (unlikely(!grp))
			return;
		if (mi_tsk->wake_grp && grp != mi_tsk->wake_grp
			&& (mi_tsk->wake_group_type & MASK_NON_DEL_TYPE)) {
			grp = mi_tsk->wake_grp;
		}
		mi_tsk->wake_grp = NULL;
		mi_tsk->wake_group_type = 0;
	}

	if (unlikely(!grp))
		return;

	if (grp->group_type & GROUP_NEED_DECEL) {
		return;
	}
	refcount_inc(&grp->usage);
	if ((grp->group_type & PERIOD_GROUP)) {
		raw_spin_lock(&grp->lock);

		if (event == TASK_WAKE) {
			grp->nr_running++;

			if (unlikely(flw_debug == 50))
				printk("%d[event%d-ADD]nr_running%d\n",
						p->pid, event, grp->nr_running);
		} else if ((event == PUT_PREV_TASK && !task_is_runnable(p))
			|| event == TASK_MIGRATE) {
			grp->nr_running--;
			//mi_tsk->enqueue_after_migration = wts->enqueue_after_migration;
			if (unlikely(flw_debug == 50))
				printk("%d[event%d-SUB]nr_running%d\n",
						p->pid, event, grp->nr_running);
		} else if (wts->enqueue_after_migration != 0 && event == TASK_UPDATE) {
			grp->nr_running++;
			//mi_tsk->enqueue_after_migration = 0;
			if (unlikely(flw_debug == 50))
				printk("%d[event%d-ADD]cpu%d-grpid%d-mig-nr_running%d\n",
						p->pid, event, cpu, grp->id, grp->nr_running);
		}

		if ((int)grp->nr_running < 0) {
			WARN_ON(1);
			printk("grp->nr_running < 0!!\n");
			grp->nr_running = 0;
		}

		raw_spin_unlock(&grp->lock);

	} else {
		switch (event) {
		case TASK_WAKE:
			if (mi_tsk->load_state == INACTIVE) {
				mi_tsk->load_state = WOKEN;
				atomic_add(1, &grp->cpu_nr_running[cpu]);
				if (unlikely(flw_debug == 50)) {
					pr_info("%d[event%d-ADD]cpu%d-grpid%d-nr_running%d[state:%d]\n",
						p->pid, event, cpu,
						grp->id, atomic_read(&grp->cpu_nr_running[cpu]), READ_ONCE(p->__state));
				}
			}
			break;
		case TASK_MIGRATE:
			if (mi_tsk->load_state == WOKEN) {
				atomic_sub(1, &grp->cpu_nr_running[cpu]);
				mi_tsk->load_state = MIGRATED;// 标记需要迁移后恢复
				if (unlikely(flw_debug == 50))
					pr_info("%d[event%d-SUB]cpu%d-grpid%d-mig-nr_running%d\n",
						p->pid, event, cpu,
						grp->id, atomic_read(&grp->cpu_nr_running[cpu]));
			}
			break;
		case TASK_UPDATE:
			if (wts->enqueue_after_migration != 0 && mi_tsk->load_state == MIGRATED) {
				atomic_add(1, &grp->cpu_nr_running[cpu]);
				mi_tsk->load_state = WOKEN;
				if (unlikely(flw_debug == 50))
					pr_info("%d[event%d-ADD]cpu%d-grpid%d-mig-nr_running%d\n",
						p->pid, event, cpu,
						grp->id, atomic_read(&grp->cpu_nr_running[cpu]));
			}
			break;
		case PUT_PREV_TASK:
			if (!task_is_runnable(p) && mi_tsk->load_state == WOKEN) {
				atomic_sub(1, &grp->cpu_nr_running[cpu]);
				mi_tsk->load_state = INACTIVE;
				if (unlikely(flw_debug == 50))
					pr_info("%d[event%d-SUB]cpu%d-grpid%d-nr_running%d\n",
						p->pid, event, cpu,
						grp->id, atomic_read(&grp->cpu_nr_running[cpu]));
			}
			break;
		default:
			break;
		}

		if ((int)atomic_read(&grp->cpu_nr_running[cpu]) < 0) {
			//WARN_ON(1);
			if (unlikely(flw_debug == 50))
				printk("event-cpu[%d]id%d cpu_nr_running < 0!!\n",
					cpu, grp->id);
			//just task add group adjust!!!
			atomic_set(&grp->cpu_nr_running[cpu], 0);
		}
	}
	mi_group_ref_dec(grp, mi_tsk);

}

static u64 empty_windows[WALT_NR_CPUS] = {0};
static void rollover_task_grp_window(struct mi_task_struct *mi_tsk, bool rollover)
{
	unsigned int i;
	u64 *curr_cpu_windows = empty_windows;
	u64 curr_window = 0;

	if (!rollover) {
		curr_window = mi_tsk->grp_curr_window_cpu;
		curr_cpu_windows = mi_tsk->grp_curr_window_cpus;
	}

	mi_tsk->grp_prev_window_cpu = curr_window;
	mi_tsk->grp_curr_window_cpu = 0;

	for (i = 0; i < WALT_NR_CPUS; i++) {
		mi_tsk->grp_prev_window_cpus[i] = curr_cpu_windows[i];
		mi_tsk->grp_curr_window_cpus[i] = 0;
	}

	if (unlikely(flw_debug == 2))
		printk("flw-rollover_task_grp_window!, prev-window%llu\n",
				curr_window);
}


static void mi_frame_group_ravg(struct task_struct *p, struct rq *rq, u32 fstat,
				u64 wallclock, u64 irqtime, int event)
{
	struct mi_task_struct *mi_tsk;
	struct mi_group *grp;
	u64 frame_start, frame_period;
	int new_frame, full_window, cpu = cpu_of(rq);
	struct walt_task_struct *wts = (struct walt_task_struct *)android_task_vendor_data(p);
	u64 mark_start = wts->mark_start;
	//unsigned int group_flag;
	unsigned int default_flag = 1;
	u64 delta;
	bool busy = (fstat & PKG_TASK_BUSY);
	bool special_type;
	int i, cid, nr = 0;
	u64 cur_running_time;
	u64 flatten_period;

	if (!ioctl_flag)
		return;

	if (is_idle_task(p)) {
		return;
	}

	mi_tsk = get_mi_task_struct_unsafe(p);
	if (!mi_tsk) {
		return;
	}

	grp = find_mi_group_by_task(p, mi_tsk);

	if (unlikely(!grp)) { //non-group task
		if (unlikely(flw_debug == 2))
			printk("flw-pid%d !grp in %s\n", p->pid, __FUNCTION__);
		return;
	}

	if (grp->group_type & GROUP_NEED_DECEL) {
		if (unlikely(flw_debug == 1))
			printk("pid%d grpid%d is GROUP_NEED_DECEL!\n", p->pid, grp->id);
		return;
	}

	refcount_inc(&grp->usage);
	special_type = !(grp->group_type & MASK_NON_DEL_TYPE);
	if (ioctl_flag) {
		if (grp->window_start && special_type) {
			frame_start = grp->window_start;
			frame_period = grp->window_period;
			default_flag = 0;
			flatten_period = grp->pred_target_period;
		} else {
			frame_start = window_load_history.window_start;
			frame_period = window_load_history.last_window_period;
			flatten_period = cpu_fps_period;
		}
	} else {
		frame_start = cpu_mi_rq(cpu_of(rq))->frame_start_group;
		frame_period = window_load_history.last_window_period;
		flatten_period = cpu_fps_period;
	}

	grp->last_update_time = wallclock;
	cur_running_time = wallclock - frame_start;

	if ((grp->group_type & PERIOD_GROUP)) {
		if (!account_busy_for_group_demand(rq, p, wts, event)) {
			mi_group_ref_dec(grp, mi_tsk);
			return;
		}

		raw_spin_lock(&grp->lock);

		if (unlikely(wallclock <= grp->window_start)) {
			printk("flw-wallclock < frame_start grp-id%d\n", grp->id);
			raw_spin_unlock(&grp->lock);
			mi_group_ref_dec(grp, mi_tsk);
			return;
		}


		grp->cal_cid = get_cluster_type(task_cpu(p)); //update run-cpu

		mark_start = grp->mark_start;
		if (grp->nr_running == 1)
			mark_start = max(wts->mark_start, mark_start);

		if (unlikely(wallclock <= mark_start)) {
			raw_spin_unlock(&grp->lock);
			mi_group_ref_dec(grp, mi_tsk);
			return;
		}

		new_frame = mark_start <= frame_start;

		if (!new_frame) {
			delta = wallclock - mark_start;
			delta = get_scale_exec_time(delta, cpu, wts);
			add_to_grp_frame_load(grp, &(grp->curr_frame),
					delta,
					fstat, wts, cpu, special_type, 0);

			if (unlikely(flw_debug == 20))
				printk("flw-cgrp-pid%d[id%d||%d]cid%d[nr%d] prunning%llu prunnable%llu crunning%llu crunnable%llu, delta%llu, ms%llu, cal-ms%llu, fs%llu, wc%llu\n",
					p->pid, grp->id, grp->group_type,
					grp->cal_cid, grp->nr_running,
					grp->prev_frame.running_sum_exec_runtime,
					grp->prev_frame.runnable_sum_exec_runtime,
					grp->curr_frame.running_sum_exec_runtime,
					grp->curr_frame.runnable_sum_exec_runtime, delta,
					grp->mark_start, mark_start, frame_start, wallclock);

			goto skip;
		}

		delta = frame_start - mark_start;
		delta = get_scale_exec_time(delta, cpu, wts);

		add_to_grp_frame_load(grp, &(grp->prev_frame), delta,
                       	                fstat, wts, cpu, special_type, 0);
		if (unlikely(flw_debug == 20))
			printk("flw-p1grp-pid%d[id%d||%d]cid%d[nr%d] prunning%llu prunnable%llu crunning%llu crunnable%llu, delta%llu, ms%llu, cal-ms%llu, fs%llu, wc%llu\n",
				p->pid, grp->id, grp->group_type,
				grp->cal_cid, grp->nr_running,
				grp->prev_frame.running_sum_exec_runtime,
				grp->prev_frame.runnable_sum_exec_runtime,
				grp->curr_frame.running_sum_exec_runtime,
				grp->curr_frame.runnable_sum_exec_runtime, delta,
				grp->mark_start, mark_start, frame_start, wallclock);

		delta = wallclock - frame_start;
		delta = get_scale_exec_time(delta, cpu, wts);
		add_to_grp_frame_load(grp, &(grp->curr_frame), delta,
					fstat, wts, cpu, special_type, 0);

		if (unlikely(flw_debug == 20))
			printk("flw-p2grp-pid%d[id%d||%d]cid%d[nr%d] prunning%llu prunnable%llu crunning%llu crunnable%llu, delta%llu, ms%llu, cal-ms%llu, fs%llu, wc%llu\n",
				p->pid, grp->id, grp->group_type,
				grp->cal_cid, grp->nr_running,
				grp->prev_frame.running_sum_exec_runtime,
				grp->prev_frame.runnable_sum_exec_runtime,
				grp->curr_frame.running_sum_exec_runtime,
				grp->curr_frame.runnable_sum_exec_runtime, delta,
				grp->mark_start, mark_start, frame_start, wallclock);

skip:
		grp->mark_start = wallclock;

		raw_spin_unlock(&grp->lock);
		mi_group_ref_dec(grp, mi_tsk);
		return;
	}

	cid = get_cluster_type(cpu);
	for_each_cpu(i, cpu_possible_mask) {
		if (cid != get_cluster_type(i))
			continue;
		nr += atomic_read(&grp->cpu_nr_running[i]);
	}

	adjust_frame_start(&frame_start, &frame_period, wallclock);
	if (wallclock < frame_start) {  // no-history now
		if (unlikely(flw_debug == 2))
			printk("flw-wallclock < frame_start grp-id%d\n", grp->id);
		mi_group_ref_dec(grp, mi_tsk);
		return;
	}

	new_frame = (mark_start <= frame_start);
	if (new_frame) {
		full_window = (frame_start - mark_start) >= frame_period;
		rollover_task_grp_window(mi_tsk, full_window);
		mi_tsk->window_start = frame_start;
	}

	if (!new_frame) {
		delta = wallclock - mark_start;
		delta = get_scale_exec_time(delta, cpu, wts);
		add_to_grp_frame_load(grp, &(grp->cpu_curr_frame[cpu]),
					delta,
					fstat, wts, cpu, special_type, nr);
		if (busy) {
			mi_tsk->grp_curr_window_cpu += delta;
			mi_tsk->grp_curr_window_cpus[cpu] += delta;
		}

		goto done;
	}

	if (!default_flag || !full_window) {
		delta = frame_start - mark_start;
		delta = get_scale_exec_time(delta, cpu, wts);
		add_to_grp_frame_load(grp, &(grp->cpu_prev_frame[cpu]),
					delta, fstat, wts, cpu, special_type, nr);

		if (busy) {
			mi_tsk->grp_prev_window_cpu += delta;
			mi_tsk->grp_prev_window_cpus[cpu] += delta;
		}
	} else {
		delta = frame_period;
		delta = get_scale_exec_time(delta, cpu, wts);
		add_to_grp_frame_load(grp, &(grp->cpu_prev_frame[cpu]),
					delta,
					fstat, wts, cpu, special_type, nr);

		if (busy) {
			mi_tsk->grp_prev_window_cpu += delta;
			mi_tsk->grp_prev_window_cpus[cpu] += delta;
		}
	}

	delta = wallclock - frame_start;
	delta = get_scale_exec_time(delta, cpu, wts);
	add_to_grp_frame_load(grp, &(grp->cpu_curr_frame[cpu]),
					delta,
					fstat, wts, cpu, special_type, nr);

	if (busy) {
		mi_tsk->grp_curr_window_cpu += delta;
		mi_tsk->grp_curr_window_cpus[cpu] += delta;
	}
done:
	if (!account_busy_for_group_demand(rq, p, wts, event)) {
		goto done1;
	}

	mark_start = grp->cluster_mark_start[cid];
	if (atomic_cmpxchg(&grp->cluster_token_pid[cid], 0, p->pid) == 0) {
		if (unlikely(flw_debug == 50))
			printk("flw-grpid%d[%d]-set token pid %d, ms%llu wait_wake%d\n",
				grp->id, cid, p->pid, mark_start, grp->wait_wake_flag[cid]);
		if (grp->wait_wake_flag[cid]) {
			grp->wait_wake_flag[cid] = 0;
			mark_start = max(wts->mark_start, mark_start);
		}
	} else {
		goto done1;
	}

	if (wallclock <= mark_start)
		goto done2;

	new_frame = (mark_start <= frame_start);
	if (new_frame)
		full_window = (frame_start - mark_start) >= frame_period;

	if (!new_frame) {
		delta = wallclock - mark_start;
		delta = get_scale_exec_time(delta, cpu, wts);

		if (special_type)
			grp->cluster_curr_frame[cid].sum_exec_runtime += delta;
		else if (fstat & PKG_TASK_BUSY)
			grp->cluster_curr_frame[cid].sum_exec_runtime += delta;
		goto done2;
	}

	if (!default_flag || !full_window) {
		delta = frame_start - mark_start;
		delta = get_scale_exec_time(delta, cpu, wts);

		if (special_type)
			grp->cluster_prev_frame[cid].sum_exec_runtime += delta;
		else if (fstat & PKG_TASK_BUSY)
			grp->cluster_prev_frame[cid].sum_exec_runtime += delta;
	} else {
		delta = frame_period;
		delta = get_scale_exec_time(delta, cpu, wts);

		if (special_type)
			grp->cluster_prev_frame[cid].sum_exec_runtime += delta;
		else if (fstat & PKG_TASK_BUSY)
			grp->cluster_prev_frame[cid].sum_exec_runtime += delta;
	}

	delta = wallclock - frame_start;
	delta = get_scale_exec_time(delta, cpu, wts);

	if (special_type)
		grp->cluster_curr_frame[cid].sum_exec_runtime += delta;
	else if (fstat & PKG_TASK_BUSY)
		grp->cluster_curr_frame[cid].sum_exec_runtime += delta;

done2:
	grp->cluster_mark_start[cid] = wallclock;
	if (nr == 0)
		grp->wait_wake_flag[cid] = 1;

	atomic_set(&grp->cluster_token_pid[cid], 0);

	if (event == PUT_PREV_TASK) {
		if ((frame_util_boost[cid] & MASK_UTIL_BOOST_PERF)
			&& (grp->group_type & (APP_FORE | SYSTEM_DISPLAY))
			&& !grp->up_pred_util[cid]) {
				if (grp->cluster_prev_frame[cid].sum_exec_runtime
					&& (grp->cluster_curr_frame[cid].sum_exec_runtime
					> (grp->cluster_prev_frame[cid].sum_exec_runtime
					* (100 + util_boost_percent[cid]) / 100))) {
					migov_run_callback(rq, MI_CPUFREQ_UTIL_BOOST);
					grp->up_pred_util[cid] = true;
				} else if (!grp->cluster_prev_frame[cid].sum_exec_runtime
					&&  (((flatten_period * util_zero_boost_percent[cid]) / 100)
					< grp->cluster_curr_frame[cid].sum_exec_runtime)) {
					migov_run_callback(rq, MI_CPUFREQ_UTIL_BOOST);
					grp->up_pred_util[cid] = true;
				}
		}
	}

	if ((frame_util_boost[cid] & MASK_UTIL_BOOST_CONV_PERF)
		&& (grp->group_type & (APP_FORE | SYSTEM_DISPLAY))
		&& !grp->down_pred_util[cid]
		&& ((flatten_period * down_util_margin[cid] / 100) < cur_running_time)
		&& (cur_running_time < flatten_period)
		&& ((grp->cluster_curr_frame[cid].sum_exec_runtime * (flatten_period / cur_running_time))
		< grp->cluster_prev_frame[cid].sum_exec_runtime)) {
		migov_run_callback(rq, MI_CPUFREQ_UTIL_DECEL);
		grp->down_pred_util[cid] = true;
	}

	if (unlikely(flw_debug == 50))
		printk("flw-grpid%d[%d]-clear token pid %d, ms%llu nr%d\n",
			grp->id, cid, p->pid, mark_start, nr);

	if (unlikely(flw_debug == 51)) {
		printk("flw-grp-cid%d-cpu%dpid%d[id%d] psum%llu csum%llu nr%d ms%llu fs%llu wc%llu event%d\n",
			cid, cpu, p->pid, grp->id,
			grp->cluster_prev_frame[cid].sum_exec_runtime,
			grp->cluster_curr_frame[cid].sum_exec_runtime,nr,
			mark_start, frame_start, wallclock, event);

		trace_cluster_real_scale_delta(grp->id, cid, p->pid, nr,
			grp->cluster_prev_frame[cid].sum_exec_runtime,
			grp->cluster_curr_frame[cid].sum_exec_runtime);

	}

done1:
	if (unlikely(flw_debug == 2)) {
		printk("flw-grp-cpu-pid=%d[%d|id%d] cpu=%d prev_running=%llu prev_runnable=%llu sum%llu cur_running=%llu cur_runnable=%llu sum%llu start=%llu period=%llu nr=%d\n",
			p->pid, grp->group_type, grp->id, cpu,
			grp->cpu_prev_frame[cpu].running_sum_exec_runtime,
			grp->cpu_prev_frame[cpu].runnable_sum_exec_runtime,
			grp->cpu_prev_frame[cpu].sum_exec_runtime,
			grp->cpu_curr_frame[cpu].running_sum_exec_runtime,
			grp->cpu_curr_frame[cpu].runnable_sum_exec_runtime,
			grp->cpu_curr_frame[cpu].sum_exec_runtime,
			frame_start, frame_period, nr);

		printk("mi-tsk%d for migrate [%d]prev%llu cur %llu total-prev%llu cur%llu\n",
			p->pid, cpu, mi_tsk->grp_prev_window_cpu, mi_tsk->grp_curr_window_cpu,
			mi_tsk->grp_prev_window_cpus[cpu], mi_tsk->grp_curr_window_cpus[cpu]);

	}
	mi_group_ref_dec(grp, mi_tsk);

}

static void rollover_cpu_fload(struct mi_rq *rq, bool rollover)
{
	if (rollover) {
		rq->cur_frame_exec = 0;
		rq->nt_cur_frame_exec = 0;
		rq->grp_cur_frame_exec = 0;
	}

	rq->grp_prev_frame_exec = rq->grp_cur_frame_exec;
	rq->prev_frame_exec = rq->cur_frame_exec;
	rq->nt_prev_frame_exec = rq->nt_cur_frame_exec;

	rq->grp_cur_frame_exec = 0;
	rq->cur_frame_exec = 0;
	rq->nt_cur_frame_exec = 0;
}

static void rollover_task_cpu_load(struct mi_task_struct *mi_tsk, bool rollover)
{
	unsigned int i;
	u64 *curr_cpu_windows = empty_windows;
	u64 curr_window = 0;

	if (!rollover) {
		curr_window = mi_tsk->curr_window_cpu;
		curr_cpu_windows = mi_tsk->curr_window_cpus;
	}

	mi_tsk->prev_window_cpu = curr_window;
	mi_tsk->curr_window_cpu = 0;

	for (i = 0; i < WALT_NR_CPUS; i++) {
		mi_tsk->prev_window_cpus[i] = curr_cpu_windows[i];
		mi_tsk->curr_window_cpus[i] = 0;
	}

}

static void mi_frame_cpu_ravg(struct task_struct *p, struct rq *rq, u32 fstat,
			u64 wallclock, u64 irqtime, int event)
{
	struct walt_task_struct *wts = (struct walt_task_struct *)android_task_vendor_data(p);
	int new_frame, aging, p_is_curr_task = (p == rq->curr);
	int cpu = cpu_of(rq);
	u64 delta;
	struct mi_task_struct *mi_tsk = get_mi_task_struct(p);
	struct mi_rq *m_rq = cpu_mi_rq(cpu);
	u64 *prev_frame_exec = &m_rq->prev_frame_exec;
	u64 *nt_prev_frame_exec = &m_rq->nt_prev_frame_exec;
	u64 *cur_frame_exec = &m_rq->cur_frame_exec;
	u64 *nt_cur_frame_exec = &m_rq->nt_cur_frame_exec;
	u64 frame_start;
	u64 frame_period = window_load_history.last_window_period;
	bool busy = (fstat & FRAME_STAT_CPUBUSY);
	bool new_task = is_new_task(p);
	u64 mark_start = wts->mark_start;

	if (!mi_tsk)
		return;

	if (ioctl_flag) {
		frame_start = window_load_history.window_start;
		adjust_frame_start(&frame_start, &frame_period, wallclock);

		if (frame_start > wallclock) {
                	printk("frame_start > wallclock  pid[%d]\n", p->pid);
			return;
		}
	} else
		frame_start = m_rq->frame_start_group;

	new_frame = (mark_start < frame_start);
	if (new_frame) {
		aging = (frame_start - mark_start) >= frame_period;
		if (!is_idle_task(p))
			rollover_task_cpu_load(mi_tsk, aging);
	}

	if (ioctl_flag && m_rq->frame_load_last_update < frame_start
				&& frame_start != m_rq->frame_start_group) {
		bool rollover_flag = ((frame_start - m_rq->frame_load_last_update) >= frame_period);
		rollover_cpu_fload(m_rq, rollover_flag);
		m_rq->frame_start_group = frame_start;
	}

	m_rq->frame_load_last_update = wallclock;
	if (!busy)
		return;

	if (!new_frame) {
		if (!irqtime || !is_idle_task(p) || cpu_is_waiting_on_io(rq)) {
			delta = wallclock - mark_start;
		} else {
			delta = irqtime;
		}

		delta = get_scale_exec_time(delta, cpu, wts);

		*cur_frame_exec += delta;
		if (new_task)
			*nt_cur_frame_exec += delta;

		if (!is_idle_task(p)) {
			mi_tsk->curr_window_cpu += delta;
			mi_tsk->curr_window_cpus[cpu] += delta;
		}

		if (unlikely(flw_debug == 11)) {
			printk("[%d-%d]curr update running%llu,delta%llu,wc-ms%llu\n",
					cpu, p->pid, m_rq->cur_frame_exec,
					delta, wallclock - mark_start);
			printk("mi-tsk%d for migrate [%d]prev%llu cur %llu total-prev%llu cur%llu\n",
				p->pid, cpu, mi_tsk->prev_window_cpu, mi_tsk->curr_window_cpu,
				mi_tsk->prev_window_cpus[cpu], mi_tsk->curr_window_cpus[cpu]);
		}
		return;
	}

	if (!p_is_curr_task) {
		if (!aging) {
			delta = get_scale_exec_time(frame_start - mark_start,
							cpu, wts);
			mi_tsk->prev_window_cpu += delta;
			mi_tsk->prev_window_cpus[cpu] += delta;
		} else {
			delta = get_scale_exec_time(frame_period, cpu, wts);
			mi_tsk->prev_window_cpu = delta;
			mi_tsk->prev_window_cpus[cpu] = delta;
		}

		*prev_frame_exec += delta;
		if (new_task)
			*nt_prev_frame_exec += delta;

		delta = get_scale_exec_time(wallclock - frame_start, cpu, wts);
		*cur_frame_exec += delta;
		if (new_task)
			*nt_cur_frame_exec += delta;

		mi_tsk->curr_window_cpu = delta;
		mi_tsk->curr_window_cpus[cpu] = delta;

		if (unlikely(flw_debug == 11)) {
			printk("[%d]update curr-running%llu, prev%llu, fs-ms%llu[%d]\n",
					cpu, m_rq->cur_frame_exec, m_rq->prev_frame_exec,
					frame_start - mark_start, aging);
			printk("mi-tsk%d for migrate [%d]prev%llu cur %llu total-prev%llu cur%llu\n",
				p->pid, cpu, mi_tsk->prev_window_cpu, mi_tsk->curr_window_cpu,
				mi_tsk->prev_window_cpus[cpu], mi_tsk->curr_window_cpus[cpu]);
		}
		return;
	}

	if (!irqtime || !is_idle_task(p) || cpu_is_waiting_on_io(rq)) {
		if (!aging) {
			delta = get_scale_exec_time(frame_start - mark_start,
							cpu, wts);
			if (!is_idle_task(p)) {
				mi_tsk->prev_window_cpu += delta;
				mi_tsk->prev_window_cpus[cpu] += delta;
			}
		} else {
			delta = get_scale_exec_time(frame_period, cpu, wts);
			if (!is_idle_task(p)) {
				mi_tsk->prev_window_cpu = delta;
				mi_tsk->prev_window_cpus[cpu] = delta;
			}
		}

		*prev_frame_exec += delta;
		if (new_task)
			*nt_prev_frame_exec += delta;

		delta = get_scale_exec_time(wallclock - frame_start, cpu, wts);

		*cur_frame_exec += delta;
		if (new_task)
			*nt_cur_frame_exec += delta;

		if (!is_idle_task(p)) {
			mi_tsk->curr_window_cpu = delta;
			mi_tsk->curr_window_cpus[cpu] = delta;
		}

		if (unlikely(flw_debug == 11)) {
			printk("3-[%d]update curr-running%llu, prev%llu, fs-ms%llu[%d]\n",
					cpu, m_rq->cur_frame_exec, m_rq->prev_frame_exec,
					frame_start - mark_start, aging);
			printk("mi-tsk%d for migrate [%d]prev%llu cur %llu total-prev%llu cur%llu\n",
				p->pid, cpu, mi_tsk->prev_window_cpu, mi_tsk->curr_window_cpu,
				mi_tsk->prev_window_cpus[cpu], mi_tsk->curr_window_cpus[cpu]);
		}
		return;
	}

	if (irqtime) {
		BUG_ON(!is_idle_task(p));
		mark_start = wallclock - irqtime;
		if (mark_start > frame_start) {
			delta = get_scale_exec_time(irqtime, cpu, wts);
			*cur_frame_exec += delta;
			if (unlikely(flw_debug == 11))
				printk("4-[%d]curr update running%llu\n",
						cpu, m_rq->cur_frame_exec);
			return;
		}

		delta = frame_start - mark_start;
		if (delta > frame_period)
			delta = frame_period;

		delta = get_scale_exec_time(delta, cpu, wts);
		*prev_frame_exec += delta;

		delta = get_scale_exec_time(wallclock - frame_start, cpu, wts);
		*cur_frame_exec += delta;

		if (unlikely(flw_debug == 11))
			printk("4-[%d]update curr-running%llu, prev%llu\n",
					cpu, m_rq->cur_frame_exec, m_rq->prev_frame_exec);
	}

}

static u64 get_freq_period_target(u64 pred_target_period, u64 target_period, u64 real_period)
{
	u64 period;


	switch (freq_target_delta_flag) {
	case 3:
		period = target_period;
		break;
	case 2:
		if (target_period < real_period)
			period = target_period;
		else
			period = real_period;
		break;
	case 1:
		if (pred_target_period < real_period)
			period = pred_target_period;
		else
			period = real_period;
		break;
	default:
		period = real_period;
		break;
	}
	return period;
}

static void update_freq_record(u64 now)
{
	u64 delta;
	int j;
	u64 period = get_freq_period_target(pred_cpu_fps_period, cpu_fps_period,
			window_load_history.last_window_period);

	for (j = 0; j < NUM_SCHED_CLUSTERS; j++) {
		delta = now - last_freq_change_time[j];
		sum_freq_rt[j][hist_freq_num] += cur_record_freq[j] * delta;
		last_freq_change_time[j] = now;
		sum_avg_freq[j] = sum_freq_rt[j][hist_freq_num]
			/ period;
	}

	hist_freq_num++;
	hist_freq_num %= MAX_FREQ_NUMS;

	for (j = 0; j < NUM_SCHED_CLUSTERS; j++)
		sum_freq_rt[j][hist_freq_num] = 0;
}

static u64 update_frame_start(u64 now, struct rq *rq)
{
	s64 delta;
	int nr;
	unsigned int aging;
	u64 old_ws;
	u64 target_period = window_load_history.last_window_period;
	struct mi_rq *m_rq = cpu_mi_rq(cpu_of(rq));

	if (ioctl_flag)
		return 0;

	//raw_spin_lock(&window_load_history.lock);
	//old_ws = window_load_history.window_start;
	old_ws = m_rq->frame_start_group;

	delta = now - old_ws;
	if (delta < 0) {
		printk("rq%d error in delta < 0\n", rq->cpu);
		//raw_spin_unlock(&window_load_history.lock);
		return old_ws;
	}

	if (delta < target_period) {
		//raw_spin_unlock(&window_load_history.lock);
		return old_ws;
	}
/*
	window_load_history.last_window_start
			= window_load_history.window_start;
	window_load_history.last_window_period
			= window_load_history.llast_window_period;
*/
	nr = div64_u64(delta, target_period);
	m_rq->frame_start_group += nr * target_period;

	/*
	window_load_history.window_start += nr * target_period;
	window_load_history.last_window_period = target_period;
	*/

	//raw_spin_unlock(&window_load_history.lock);

	aging = (nr > 1);
	rollover_cpu_fload(m_rq, aging);

	update_freq_record(now);
	if (flw_debug == 11)
		printk("rq%d update fs %llu[%d]\n",
				cpu_of(rq), m_rq->frame_start_group, aging);
	return old_ws;
}

static void run_irq_work_window_end(u64 old_fs, struct rq *rq, int event)
{
	struct mi_rq *m_rq;
	u64 result;

	if (ioctl_flag)
		return;

	m_rq = cpu_mi_rq(cpu_of(rq));
	if (old_fs == m_rq->frame_start_group)
		return;

	result = atomic64_cmpxchg(&flw_irq_work_lastq_ws, old_fs,
                                                m_rq->frame_start_group);
	if (result == old_fs) {
		flw_irq_work_queue(&flw_cpufreq_irq_work);
		if (flw_debug == 11)
			printk("!ioctl-rq%d trigger irq work\n", cpu_of(rq));
	}

}


void mi_frame_load_ravg(struct task_struct *p, struct rq *rq, u32 fstat,
				u64 wallclock, u64 irqtime, int event)
{
	u64 old_fs;
	int cid = get_cluster_type(task_cpu(p));
	//unsigned int percent = 100;

	if (!skip_walt_result[cid])
		return;

	old_fs = update_frame_start(wallclock, rq);
	//percent = get_pmu_percent(cpu_of(rq));

	mi_frame_task_ravg(p, rq, fstat, wallclock, irqtime, event);
	mi_frame_group_ravg(p, rq, fstat, wallclock,
				irqtime, event);
	mi_frame_cpu_ravg(p, rq, fstat, wallclock, irqtime, event);

	if (skip_walt_result[cid])
		run_irq_work_window_end(old_fs, rq, event);
}


static void update_grp_freq_record(struct mi_group *grp, u64 now)
{
	u64 delta, period;
	int j;
	if (unlikely(!grp|| !(grp->group_type& APP_FORE)))
		return;

	period = get_freq_period_target(grp->pred_target_period,
		grp->target_period, grp->window_period);

	for (j = 0; j < NUM_SCHED_CLUSTERS; j++) {
		delta = now - grp->last_freq_change_time[j];
		grp->sum_freq_period[j] += grp->cur_record_freq[j] * delta;
		grp->last_freq_change_time[j] = now;
		grp->avg_freq_period[j] = grp->sum_freq_period[j] / period;
		grp->sum_freq_period[j] = 0;

		if (unlikely(flw_debug == 4))
			printk("cid%d-avg:%llu-period%llu\n", j, grp->avg_freq_period[j], period / NSEC_PER_MSEC);
	}
}

static void init_grp_freq_record(struct mi_group *grp, u64 now)
{
	int j;

	if (unlikely(!grp || (grp->group_type & GROUP_NEED_DECEL)
		|| !(grp->group_type & APP_FORE)))
		return;
	if (refcount_read(&grp->usage) == 2) {
		pr_info("ERROR:grp->usage == 2!!!");
		return;
	}
	for (j = 0; j < NUM_SCHED_CLUSTERS; j++) {
		grp->last_freq_change_time[j] = now;
		grp->sum_freq_period[j] = 0;
		grp->avg_freq_period[j] = 0;
		grp->cur_record_freq[j] = 0;
	}

	spin_lock(&period_freq_list_lock);
	if (!grp->in_period_freq_list) {
		list_add(&grp->freq_head, &period_freq_list);
		grp->in_period_freq_list = true;
	} else {
		pr_info("ERROR:grp Node is already in period_freq_list");
	}
	spin_unlock(&period_freq_list_lock);
}

static void update_flw_window_start(struct task_struct *p)
{
	u64 now = walt_sched_clock();
	struct mi_task_struct *mi_tsk = get_mi_task_struct(p);
	struct mi_group *grp = NULL, *dgrp = NULL, *traced_grp = NULL;
	int cur_pid = p->pid;
	int i, cpu = -1;
	u64 real_period;

	if (!ioctl_flag)
		return;

	if (!mi_tsk)
		return;

	if (unlikely(frame_vip_boost))
		mi_set_fas_req(mi_tsk);

	if (cur_pid == period_traced_pid) {
		if (unlikely(!(window_load_history.window_start))) {
			window_load_history.window_start = now;
			window_load_history.last_window_period = cpu_fps_period;
			window_load_history.divisor
				= window_load_history.last_window_period >> SCHED_CAPACITY_SHIFT;

			grp = get_mi_system_group();
			if (grp) {
				for_each_cpu(cpu, cpu_possible_mask) {
					update_grp_period(grp->id, &(grp->cpu_prev_frame[cpu]),
						&(grp->cpu_curr_frame[cpu]), 0);
				}

				for(i = 0; i < NUM_SCHED_CLUSTERS; i++) {
					update_grp_period(grp->id, &(grp->cluster_prev_frame[i]),
						&(grp->cluster_curr_frame[i]), 0);
					grp->up_pred_util[i] = false;
					grp->down_pred_util[i] = false;
					if (!grp->cluster_mark_start[i])
						grp->cluster_mark_start[i] = now;
				}
			}

			grp = get_mi_back_group();
			if (grp) {
				for_each_cpu(cpu, cpu_possible_mask) {
					update_grp_period(grp->id, &(grp->cpu_prev_frame[cpu]),
						&(grp->cpu_curr_frame[cpu]), 0);
				}
				for(i = 0; i < NUM_SCHED_CLUSTERS; i++) {
					update_grp_period(grp->id, &(grp->cluster_prev_frame[i]),
						&(grp->cluster_curr_frame[i]), 0);
					grp->up_pred_util[i] = false;
					grp->down_pred_util[i] = false;
					if (!grp->cluster_mark_start[i])
						grp->cluster_mark_start[i] = now;
				}
			}

			grp = get_mi_kern_group();
			if (grp) {
				for_each_cpu(cpu, cpu_possible_mask) {
					update_grp_period(grp->id, &(grp->cpu_prev_frame[cpu]),
						&(grp->cpu_curr_frame[cpu]), 0);
				}
				for(i = 0; i < NUM_SCHED_CLUSTERS; i++) {
					update_grp_period(grp->id, &(grp->cluster_prev_frame[i]),
						&(grp->cluster_curr_frame[i]), 0);
					grp->up_pred_util[i] = false;
					grp->down_pred_util[i] = false;
					if (!grp->cluster_mark_start[i])
						grp->cluster_mark_start[i] = now;
				}

			}
		} else {
			real_period = now -  window_load_history.window_start;
			if (unlikely(real_period< NSEC_PER_MSEC)) {
				if (unlikely(flw_debug == 2))
					printk("flw-%dupdate window start failed\n", cur_pid);
				return;
			}
			window_load_history.llast_window_period
				= window_load_history.last_window_period;
			window_load_history.last_window_start
				= window_load_history.window_start;
			window_load_history.last_window_period
				= real_period;
			window_load_history.window_start = now;

			grp = get_mi_system_group();
			if (grp) {
				for_each_cpu(cpu, cpu_possible_mask) {
					update_grp_period(grp->id, &(grp->cpu_prev_frame[cpu]),
						&(grp->cpu_curr_frame[cpu]), 0);
				}
				for(i = 0; i < NUM_SCHED_CLUSTERS; i++) {
					update_grp_period(grp->id, &(grp->cluster_prev_frame[i]),
						&(grp->cluster_curr_frame[i]), 0);
					grp->up_pred_util[i] = false;
					grp->down_pred_util[i] = false;
				}
			}

			grp = get_mi_back_group();
			if (grp) {
				for_each_cpu(cpu, cpu_possible_mask) {
					update_grp_period(grp->id, &(grp->cpu_prev_frame[cpu]),
						&(grp->cpu_curr_frame[cpu]), 0);
				}
				for(i = 0; i < NUM_SCHED_CLUSTERS; i++) {
					update_grp_period(grp->id, &(grp->cluster_prev_frame[i]),
						&(grp->cluster_curr_frame[i]), 0);
					grp->up_pred_util[i] = false;
					grp->down_pred_util[i] = false;
				}
			}

			grp = get_mi_kern_group();
			if (grp) {
				for_each_cpu(cpu, cpu_possible_mask) {
					update_grp_period(grp->id, &(grp->cpu_prev_frame[cpu]),
						&(grp->cpu_curr_frame[cpu]), 0);
				}
				for(i = 0; i < NUM_SCHED_CLUSTERS; i++) {
					update_grp_period(grp->id, &(grp->cluster_prev_frame[i]),
						&(grp->cluster_curr_frame[i]), 0);
					grp->up_pred_util[i] = false;
					grp->down_pred_util[i] = false;
				}
			}

			update_freq_record(now);
		}
	}

	traced_grp = find_mi_group_by_task(p, mi_tsk);
	if (!traced_grp) {
		if (unlikely(flw_debug == 1))
			printk("%d have no mi-group\n", p->pid);
		return;
	}
	refcount_inc(&traced_grp->usage);

	if (unlikely(!traced_grp->window_start)) {
		//raw_spin_lock_irqsave(&grp->lock, flag);

		traced_grp->mark_start = now;
		traced_grp->window_start = now;
		traced_grp->window_period = cpu_fps_period;
		init_grp_freq_record(traced_grp, now);

		for (i = 0; i < NUM_SCHED_CLUSTERS; i++) {
			traced_grp->cluster_mark_start[i] = now;
		}

		if (traced_grp->group_type & PERIOD_GROUP)
			update_grp_period(traced_grp->id, &(traced_grp->prev_frame),
					&(traced_grp->curr_frame), 0);
		else {
			for_each_cpu(cpu, cpu_possible_mask) {
				update_grp_period(traced_grp->id, &(traced_grp->cpu_prev_frame[cpu]),
						&(traced_grp->cpu_curr_frame[cpu]), 0);
			}
			for(i = 0; i < NUM_SCHED_CLUSTERS; i++) {
				update_grp_period(traced_grp->id, &(traced_grp->cluster_prev_frame[i]),
					&(traced_grp->cluster_curr_frame[i]), 0);
				traced_grp->up_pred_util[i] = false;
				traced_grp->down_pred_util[i] = false;
			}
		}
		//raw_spin_unlock_irqrestore(&grp->lock, flag);
		mi_group_ref_dec(traced_grp, mi_tsk);
		return;
	} else {
		real_period = now - traced_grp->window_start;
		if (unlikely(real_period< NSEC_PER_MSEC)) {
			if (unlikely(flw_debug == 2))
				printk("flw-%d-grp-%d update window start failed\n", cur_pid, grp->id);
			mi_group_ref_dec(traced_grp, mi_tsk);
			return;
		}
		//raw_spin_lock_irqsave(&grp->lock, flag);
		traced_grp->window_period = real_period;
		traced_grp->window_start = now;
		update_grp_freq_record(traced_grp, now);

		if (traced_grp->group_type & PERIOD_GROUP)
			update_grp_period(traced_grp->id, &(traced_grp->prev_frame),
					&(traced_grp->curr_frame), 0);
		else {
			for_each_cpu(cpu, cpu_possible_mask) {
				update_grp_period(traced_grp->id, &(traced_grp->cpu_prev_frame[cpu]),
						&(traced_grp->cpu_curr_frame[cpu]), 0);
			}

			for(i = 0; i < NUM_SCHED_CLUSTERS; i++) {
				update_grp_period(traced_grp->id, &(traced_grp->cluster_prev_frame[i]),
					&(traced_grp->cluster_curr_frame[i]), 0);
				traced_grp->up_pred_util[i] = false;
				traced_grp->down_pred_util[i] = false;
			}

		}

		if (unlikely(flw_debug == 20))
			printk("flw-grp[%d]-pid[%d] in update window_start grp:ws%llu period%llu prunning%llu prunnbale%llu crunning%llu crunnable%llu\n",
					traced_grp->id, cur_pid,
					traced_grp->window_start, traced_grp->window_period / NSEC_PER_MSEC,
					traced_grp->prev_frame.running_sum_exec_runtime,
					traced_grp->prev_frame.runnable_sum_exec_runtime,
					traced_grp->curr_frame.running_sum_exec_runtime,
					traced_grp->curr_frame.runnable_sum_exec_runtime);

	}

	if (flw_debug == 11)
	printk("grp%d pid%d update fs %llu\n",
			traced_grp->id, cur_pid, now);

	if (traced_grp->group_type & PERIOD_GROUP)
		dgrp = find_mi_group_by_user(mi_tsk->mi_user);
	mi_group_ref_dec(traced_grp, mi_tsk);

	if (unlikely(dgrp)) {
		refcount_inc(&dgrp->usage);
		if (unlikely(!dgrp->window_start)) {

			dgrp->mark_start = now;
			dgrp->window_start = now;
			dgrp->window_period = window_load_history.last_window_period;


		} else {
			dgrp->window_period = now - grp->window_start;
			dgrp->window_start = now;

			for_each_cpu(cpu, cpu_possible_mask) {
				update_grp_period(dgrp->id, &(dgrp->cpu_prev_frame[cpu]),
					&(dgrp->cpu_curr_frame[cpu]), 0);
			}
			for(i = 0; i < NUM_SCHED_CLUSTERS; i++)
					update_grp_period(grp->id, &(grp->cluster_prev_frame[i]),
						&(grp->cluster_curr_frame[i]), 0);

		}
		mi_group_ref_dec(dgrp, mi_tsk);
	}

	if (cur_pid == period_traced_pid) {
		flw_irq_work_queue(&flw_cpufreq_irq_work);
	} else
		flw_irq_work_queue(&flw_async_cpufreq_irq_work);
}

void transfer_APP_status(void)
{
	flw_irq_work_queue(&flw_change_status_irq_work);
}

static void update_avg_freq(int cid, unsigned int *avg_freq)
{
	*avg_freq = sum_avg_freq[cid];
}

static u32 get_cluster_cpu_max_util(struct cpufreq_policy *policy,
				unsigned int *avg_freq,
				unsigned int flags, u64 *target_delta, u64 *real_delta)
{
	unsigned int j;
	struct mi_rq *m_rq;
	u32 result;
	u64 max = 0;
	unsigned int cid;
	unsigned int divisor;

	divisor = find_cal_divisor(pred_cpu_fps_period, cpu_fps_period, window_load_history.last_window_period);

	for_each_cpu(j, policy->cpus) {
		m_rq = cpu_mi_rq(j);
		if (m_rq->frame_load_last_update < window_load_history.window_start)
			continue;

		if (m_rq->prev_frame_exec > max) {
			max = m_rq->prev_frame_exec;
		}
	}

	result = scale_time_to_miutil(max, divisor);

	cid = get_cluster_type(policy->cpu);
	window_load_history.cluster_util[cid] = result;
	*real_delta = window_load_history.last_window_period;
	*target_delta = cpu_fps_period;
	update_avg_freq(cid, avg_freq);

	if (unlikely(flw_debug == 9))
		printk("flw-cid%d max%llu result%u period%llu\n",
				cid, max, result, *target_delta);

	return result;
}

static u32 get_cluster_grp_max_util(struct cpufreq_policy *policy,
					unsigned int *avg_freq,
					unsigned int flags, u64 *target_delta,
					u64 *real_delta, bool *fore_timeout, bool *need_update)
{
	struct list_head *grp_head = get_active_mi_groups();
	struct list_head *grp_list, *next;
	struct mi_group *mi_grp;
	u64 scale_delta, scale_delta_cur, scale_delta_temp;
	unsigned int divisor;
	unsigned long capacity = capacity_orig_of(policy->cpu);
	u64 point_period, fore_period;
	u32 delta_util;
	u32 old_util;
	u32 cluster_util = 0,cluster_temp_util = 0;
	u32 point_util = 0, fore_util = 0, back_util = 0, sys_util = 0,  ker_util = 0, sum_util = 0;
	u32 avg_fore = 0, avg_back = 0, avg_sys = 0, avg_kern = 0, temp_avg = 0, sum_avg = 0;
	u32 result_util = 0, avg_util = 0;
	unsigned int j;
	int max_cpu = -1, max_back_cpu = -1, max_sys_cpu = -1;
	unsigned int cid = get_cluster_type(policy->cpu);
	struct mi_rq *m_rq;
	u64 cur_running_time , now = walt_sched_clock();
	int nums = 0;
	bool cluster_use_cur_flag = false;
	bool cluster_use_flat_flag = false;
	u64 flatten_period;

	if (unlikely(!ioctl_flag))
		return get_cluster_cpu_max_util(policy, avg_freq,
					flags, target_delta, real_delta);

	old_util = window_load_history.grp_util[cid];

	list_for_each_safe(grp_list, next, grp_head) {
		scale_delta = 0;

		mi_grp = list_entry(grp_list, struct mi_group, head);

		if (!mi_grp || (mi_grp->group_type & GROUP_NEED_DECEL))
			continue;

		if (unlikely(mi_grp->group_type & PERIOD_GROUP)) {

			if (cid != mi_grp->cal_cid)
				continue;

			scale_delta = (mi_grp->prev_frame.running_sum_exec_runtime
					+ grp_percent * mi_grp->prev_frame.runnable_sum_exec_runtime);
			if (!scale_delta)
				continue;
			divisor = find_cal_divisor(mi_grp->pred_target_period,
				mi_grp->target_period,  mi_grp->window_period);
			delta_util = scale_time_to_miutil(scale_delta, divisor);

			if (delta_util > point_util) {
				point_util = delta_util;
				point_period = mi_grp->window_period;
			}

			if (unlikely(flw_debug == 11))
				printk("flw-grp-id%d, scale-delta%llu, period%llu\n",
						mi_grp->id, scale_delta, point_period);

			continue;
		}

		if (mi_grp->group_type & (APP_FORE | SYSTEM_DISPLAY)) {
			divisor = find_cal_divisor(mi_grp->pred_target_period,
				mi_grp->target_period, mi_grp->window_period);
			cur_running_time = now - mi_grp->window_start;
			flatten_period = mi_grp->pred_target_period;
			if (cur_running_time >  mi_grp->target_period) {
				*fore_timeout = true;
			}
		} else {
			cur_running_time = now - window_load_history.window_start;
			divisor = find_cal_divisor(pred_cpu_fps_period,
				cpu_fps_period, window_load_history.last_window_period);
			flatten_period = cpu_fps_period;
		}

		if (likely(choose_result_util_policy == MAX_CID_UTIL)) {
			cluster_temp_util = 0;
			cluster_use_cur_flag = false;
			cluster_use_flat_flag = false;

			scale_delta = mi_grp->cluster_prev_frame[cid].sum_exec_runtime;
			scale_delta_cur = mi_grp->cluster_curr_frame[cid].sum_exec_runtime;

			if (!scale_delta && !scale_delta_cur)
				continue;

			if (frame_util_boost[cid] & MASK_UTIL_BOOST_CONV) {
				if (scale_delta && ((scale_delta  * (100 + util_boost_percent[cid]) / 100)
					< scale_delta_cur)) {
					scale_delta =  scale_delta_cur;
					if ((mi_grp->group_type & (APP_FORE | SYSTEM_DISPLAY))
						&& cur_running_time > mi_grp->pred_target_period) {
						divisor = find_cal_divisor(mi_grp->pred_target_period,
							mi_grp->target_period, cur_running_time);
					}

					cluster_use_cur_flag = true;
				} else if (!scale_delta
					&&  ((flatten_period * util_zero_boost_percent[cid]) / 100
					< scale_delta_cur)) {
						scale_delta =  scale_delta_cur;
					if ((mi_grp->group_type & (APP_FORE | SYSTEM_DISPLAY))
						&& cur_running_time > mi_grp->pred_target_period) {
						divisor = find_cal_divisor(mi_grp->pred_target_period,
							mi_grp->target_period, cur_running_time);
					}
				}
			}

			if ((frame_util_boost[cid] & MASK_UTIL_BOOST_DECL) && !cluster_use_cur_flag) {
				if (((flatten_period * down_util_margin[cid] / 100) < cur_running_time)
					&& cur_running_time < flatten_period) {
					scale_delta_temp = scale_delta_cur * (flatten_period / cur_running_time);
					if (scale_delta_temp < scale_delta) {
						if (unlikely(flw_debug == 9)) {
							printk("flw-cluster%d, grp-id%d, cur_running_time%llu, scale_delta%llu, scale_delta_cur%llu, scale_delta_temp%llu\n",
								cid, mi_grp->id, cur_running_time,
								scale_delta, scale_delta_cur, scale_delta_temp);
						}
						scale_delta = scale_delta_temp;
						cluster_use_flat_flag = true;
					}
				}
			}

			cluster_temp_util = scale_time_to_miutil(scale_delta, divisor);
			if (cluster_temp_util > cluster_util) {
				cluster_util = cluster_temp_util;
				if (mi_grp->group_type & (APP_FORE | SYSTEM_DISPLAY)) {
					*real_delta = mi_grp->window_period;
					*target_delta = mi_grp->pred_target_period;
					*avg_freq = mi_grp->avg_freq_period[cid];
				} else {
					*target_delta = pred_cpu_fps_period;
					*real_delta = window_load_history.last_window_period;
					update_avg_freq(cid, avg_freq);
				}
			}
			if (unlikely(flw_debug == 9)) {
				printk("flw-cluster%d, grp-id%d, grp-flags%d, delta%llu, cid_util%u, avg_freq%d cluster_use_cur_flag%d period%llu\n",
					cid, mi_grp->id, mi_grp->group_type,
					scale_delta, cluster_temp_util, *avg_freq, cluster_use_cur_flag, flatten_period);
				trace_cluster_util_debug(cid, mi_grp->id,
					cluster_temp_util, *avg_freq, cluster_use_cur_flag);
			}
		} else {

			sum_util = 0;
			nums = 0;
			for_each_cpu(j, policy->cpus) {

				scale_delta = mi_grp->cpu_prev_frame[j].sum_exec_runtime;
				scale_delta_cur = mi_grp->cpu_curr_frame[j].sum_exec_runtime;

				if (!scale_delta)
					continue;

				nums++;
				m_rq = cpu_mi_rq(j);

				if (frame_util_boost[cid]
					&& ((scale_delta  * (100 + util_boost_percent[cid]) / 100) < scale_delta_cur)) {
					scale_delta = scale_delta_cur;
				}
				delta_util = scale_time_to_miutil(scale_delta, divisor);

				if (mi_grp->group_type & (APP_FORE | SYSTEM_DISPLAY)) {

					if (fore_util < delta_util) {
						fore_util = delta_util;
						fore_period = mi_grp->pred_target_period;
						*real_delta = mi_grp->window_period;
						max_cpu = j;
						*avg_freq = mi_grp->avg_freq_period[cid];
					}
				} else {
					if (mi_grp->group_type & APP_BACKGROUND) {

						if (back_util < delta_util) {
							back_util = delta_util;
							max_back_cpu = j;
						}
					} else if (mi_grp->group_type & APP_SYSTEM) {

						if (sys_util < delta_util) {
							sys_util = delta_util;
							max_sys_cpu = j;
						}
					} else if (mi_grp->group_type & KERNEL_GROUP) {
						if (ker_util < delta_util) {
							ker_util = delta_util;
						}
					}
				}

				sum_util += delta_util;
				if (unlikely(flw_debug == 9))
					printk("[flw-cpu%d]grp-id%d, grp-flag%d, delta%llu, util%u, pred_period%llu, real%llu, max-cpu%d, max-sys-cpu%d, max-back-cpu%d\n",
						j, mi_grp->id, mi_grp->group_type, scale_delta,
						delta_util, fore_period, *real_delta,
						max_cpu, max_sys_cpu, max_back_cpu);
			}

			temp_avg = sum_util / nums;
			if (mi_grp->group_type & (APP_FORE | SYSTEM_DISPLAY)) {
				sum_avg += temp_avg;
				if (temp_avg > avg_fore)
					avg_fore = temp_avg;
			} else if (mi_grp->group_type & APP_BACKGROUND)
				avg_back = temp_avg;
			else if (mi_grp->group_type & APP_SYSTEM)
				avg_sys = temp_avg;
			else if (mi_grp->group_type & KERNEL_GROUP)
				avg_kern = temp_avg;

			if (unlikely(flw_debug == 9)) {
				printk("flw-cluster%d, grp-id%d, grp-flags%d, delta%llu, sum%u, avg%u, nr%d, avg_freq%d\n",
					cid, mi_grp->id, mi_grp->group_type,
					scale_delta, sum_util, temp_avg, nums,
					*avg_freq);
			}
		}
	}

	result_util = MAX(fore_util, MAX(back_util, sys_util));
	avg_util = MAX(avg_fore, MAX(avg_back, avg_sys));
	switch (choose_result_util_policy) {
	case GRP_MAX_UTIL:

		if (result_util == fore_util) {
			*target_delta = fore_period;
		} else {
			*target_delta = pred_cpu_fps_period;
			*real_delta = window_load_history.last_window_period;
			update_avg_freq(cid, avg_freq);
		}

		if (unlikely(frame_drop_boost && *fore_timeout)) {
			result_util += ker_util * kern_percent / 100;
		} else
			result_util += avg_kern * kern_percent / 100;

		if (unlikely(expand_shift))
			result_util = result_util + (result_util >> expand_shift);
		break;
	case GRP_AVG_UTIL:

		if (avg_util == avg_fore) {
			*target_delta = fore_period;
		} else {
			*target_delta = pred_cpu_fps_period;
			*real_delta = window_load_history.last_window_period;
			update_avg_freq(cid, avg_freq);
		}
		result_util = avg_util + avg_kern * kern_percent / 100;
		if (unlikely(expand_shift))
			result_util = result_util + (result_util >> expand_shift);

		break;

	case MAX_CID_UTIL:
		result_util = cluster_util;
	    break;

	default:
		result_util = cluster_util;
		break;
	}

	if (unlikely(frame_drop_boost
		&& *fore_timeout)) {
		result_util = MAX(result_util, old_util);// just in multi-window for frame-drop
	}
	result_util = MIN(capacity, result_util);

	if (result_util == old_util)
		*need_update = false;

	window_load_history.grp_util[cid] = result_util;

	if (unlikely(flw_debug == 9))
		printk("flw-cluster%d result%u clus%u, point-util%u, fore-util%u , back-util%u, sys-util%u, avg-util%u, target_delta%llu, real_delta%llu, avg_freq%d, fore_timeout%d\n",
			cid, result_util, cluster_util, point_util, fore_util,
			back_util, sys_util, avg_util,
			*target_delta, *real_delta, *avg_freq, *fore_timeout);

	return result_util;
}


u64 get_group_util(struct cpufreq_policy *policy, unsigned int *avg_freq,
					unsigned int flags,
					u64 *target_delta, u64 *real_delta, bool *fore_timeout, bool *need_update)
{
	u64 result;

	switch (util_policy) {
	case GRP_UTIL:
		result = get_cluster_grp_max_util(policy, avg_freq,
					flags, target_delta, real_delta, fore_timeout, need_update);
		break;
	case CPU_UTIL:
	default:
		result = get_cluster_cpu_max_util(policy, avg_freq,
						flags, target_delta, real_delta);
		break;
	}

	return result;
}

static void flw_irq_work(struct irq_work *irq_work)
{
	int cpu = -1, level = 0;
	struct walt_sched_cluster *cluster = NULL;
	u64 wc;
	struct rq *rq;
	int flag = 0;
	int cluster_id;

	if (atomic_read(&flw_work_in_process))
		return;

	atomic_set(&flw_work_in_process, 1);

	for_each_cpu(cpu, cpu_possible_mask) {
		if (level == 0)
			raw_spin_lock(&cpu_rq(cpu)->__lock);
		else
			raw_spin_lock_nested(&cpu_rq(cpu)->__lock, level);
		level++;
	}

	wc = walt_sched_clock();

	for_each_sched_cluster(cluster) {
		cluster_id = cluster->id;
		if (!skip_walt_result[cluster_id])
			continue;
		raw_spin_lock(&cluster->load_lock);
		for_each_cpu(cpu, &cluster->cpus) {
			rq = cpu_rq(cpu);
			if (rq->curr) {
				/* only update ravg for locked cpus */
				if (cpumask_intersects(cpu_possible_mask,
							&cluster->cpus)) {
					walt_update_task_ravg(rq->curr, rq,
							      TASK_UPDATE, wc, 0);
					fix_fload_in_irq(rq);
				}
			}
		}
		raw_spin_unlock(&cluster->load_lock);
	}

	if (irq_work == &flw_change_status_irq_work)
		flag |= MI_APP_STATUS_CHANGE;
	else if (irq_work == &flw_async_cpufreq_irq_work)
		flag |= MI_CPUFREQ_PERIOD_ASYNC;
	else if (irq_work == &flw_cpufreq_irq_work)
		flag |= MI_CPUFREQ_PERIOD;

	for_each_sched_cluster(cluster) {
		cpumask_t cluster_online_cpus;
		unsigned int num_cpus, i = 1;
		cluster_id = cluster->id;
		if (!skip_walt_result[cluster_id])
			continue;
		cpumask_and(&cluster_online_cpus, &cluster->cpus,
						cpu_online_mask);
		num_cpus = cpumask_weight(&cluster_online_cpus);
		for_each_cpu(cpu, &cluster_online_cpus) {
			rq = cpu_rq(cpu);
			if (i == num_cpus) {
				migov_run_callback(cpu_rq(cpu), flag);
			} else
				continue;
				/*migov_run_callback(cpu_rq(cpu), flag |
						MI_CPUFREQ_CONTINUE);*/
			i++;
		}
	}

	for_each_cpu(cpu, cpu_possible_mask)
		raw_spin_unlock(&cpu_rq(cpu)->__lock);

	atomic_set(&flw_work_in_process, 0);
}

static void set_grp_enq_link(struct task_struct *p)
{
	struct mi_task_struct *mi_tsk = get_mi_task_struct(p);
	if (unlikely(!mi_tsk))
		return;

	mi_tsk->flag |= 1 << MI_GRP_LINK;
}

static unsigned int skip_walt_window_update(int cpu)
{
	int cid = get_cluster_type(cpu);


	return skip_walt_result[cid];
}

static int mi_frame_open(struct inode *inode, struct file *file)
{
	return 0;
}

static int mi_frame_release(struct inode *ignored, struct file *file)
{
	return 0;
}

static int mi_frame_mmap(struct file *file, struct vm_area_struct *vma)
{
	return 0;
}

static long mi_frame_ioctl(struct file *fp, unsigned int cmd,
				unsigned long arg)
{
	unsigned int ret = 0;
	int user_cmd = _IOC_NR(cmd);
	struct mi_load_data data;
	unsigned int size = _IOC_SIZE(cmd);
	void __user *ubuf = (void __user*)arg;
	int pid, new_pid = 0;
	unsigned int fps, max_fps = 0;
	unsigned int old_flag = 0;
	struct period_traced *pt = NULL;
	struct list_head *list = NULL, *next = NULL;
	unsigned long irqflag;

	if (unlikely(flw_debug == 1))
		printk("ioctl-cmd%d,pid%d\n", user_cmd, current->pid);

	if (!skip_walt_result[0] && !skip_walt_result[1])
		return ret;

	switch (user_cmd) {
	case QUEUE_BUFFER:
		break;
	case VSYNC_TOUCH:
		/*
		if (traced_pid != group_last_traced_pid) {
			ls_id = create_ls_group(traced_pid, FORE_POINT,
					60, LS_TYPE_RENDER);
			if (ls_id >= 0)
				thread_change_ls_group_explicit(ls_id, 0);
			group_last_traced_pid = traced_pid;
		}*/

		update_flw_window_start(current);
		set_grp_enq_link(current);

		break;
	case FPS_CHANGE:
		if (size != sizeof(struct mi_load_data)) {
			printk("err:size%d != sizeof(struct mi_load_data\n", size);
			ret = -EINVAL;
			goto err;
		}

		if (copy_from_user(&data, ubuf, sizeof(data))) {
			printk("err:copy_from_user(&data, ubuf, sizeof(data))\n");
			ret = -EFAULT;
			goto err;
		}

		pid = data.pid;
		fps = data.fps;
		if (unlikely(flw_debug == 1))
			printk("cmd%d,pid%d, fps%d\n",
					user_cmd, pid, fps);

		if (fps == 0) {
			list = NULL;
			spin_lock_irqsave(&period_list_lock, irqflag);
			list_for_each_safe(list, next, &period_list) {
				if (!list)
					break;
				pt = list_entry(list, struct period_traced, head);
				if (unlikely(!pt))
					continue;
				if (!pid || pt->pid == pid) {
					list_del_init(&pt->head);
					kfree(pt);
					break;
				}
				if (pt->fps > max_fps) {
					max_fps = pt->fps;
					new_pid = pt->pid;
				}
			}
			spin_unlock_irqrestore(&period_list_lock, irqflag);
		} else {
			list = NULL;
			list_for_each_safe(list, next, &period_list) {
				if (!list)
					break;
				pt = list_entry(list, struct period_traced, head);
				if (unlikely(!pt))
					continue;
				if (pt->pid == pid) {
					pt->fps = fps;
					old_flag = 1;
				}

				if (pt->fps > max_fps) {
					max_fps = pt->fps;
					new_pid = pt->pid;
				}
			}

			if (old_flag == 0) {
				pt = kzalloc(sizeof(*pt), GFP_NOWAIT);
				if (!pt) {
					printk("BUG alloc period traced failed!!!\n");
					ret = -EFAULT;
					goto err;
				}

				pt->pid = pid;
				pt->fps = fps;

				spin_lock_irqsave(&period_list_lock, irqflag);
				list_add(&pt->head, &period_list);
				spin_unlock_irqrestore(&period_list_lock, irqflag);

				if (fps > max_fps) {
					max_fps = pt->fps;
					new_pid = pt->pid;
				}
				if (unlikely(flw_debug == 1)) {
					printk("old_flag0 alloc pt%d-%d\n", pid, fps);
				}
			}
		}

		if (list_empty(&period_list)) {
			ioctl_flag = 0;
			period_traced_pid = 0;
			window_load_history.last_window_period
					= TARGET_PERIOD_NS(DEFAULT_FPS);
			window_load_history.window_start = 0;
			if (unlikely(flw_debug == 2))
				printk("period_list empty!window_start = 0\n");
	
			window_load_history.divisor = window_load_history.last_window_period >> SCHED_CAPACITY_SHIFT;
			cpu_fps_period = TARGET_PERIOD_NS(DEFAULT_FPS);
			pred_cpu_fps_period = get_pred_target_period(DEFAULT_FPS);
		} else {
			period_traced_pid = new_pid;
			window_load_history.last_window_period = TARGET_PERIOD_NS(max_fps);
			window_load_history.divisor = window_load_history.last_window_period >> SCHED_CAPACITY_SHIFT;
			cpu_fps_period = TARGET_PERIOD_NS(max_fps);
			pred_cpu_fps_period = get_pred_target_period(max_fps);
			ioctl_flag = 1;
			if (unlikely(period_traced_pid == 0 || cpu_fps_period == 0)) {
				ioctl_flag = 0;
				list = NULL;
				spin_lock_irqsave(&period_list_lock, irqflag);
				list_for_each_safe(list, next, &period_list) {
					if (!list)
						break;
					pt = list_entry(list, struct period_traced, head);
					if (unlikely(!pt))
						continue;
					list_del_init(&pt->head);
					kfree(pt);
				}
				spin_unlock_irqrestore(&period_list_lock, irqflag);
				cpu_fps_period = TARGET_PERIOD_NS(DEFAULT_FPS);
				pred_cpu_fps_period = get_pred_target_period(DEFAULT_FPS);
			}
		}
		break;
	default:
		break;
	}
err:
	return ret;
}

static const struct file_operations miframe_fops = {
	.owner = THIS_MODULE,
	.open = mi_frame_open,
	.release = mi_frame_release,
	.mmap = mi_frame_mmap,
	.unlocked_ioctl = mi_frame_ioctl,
	.compat_ioctl = mi_frame_ioctl,
};

static struct miscdevice miframe_misc = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "mi_frameload",
	.fops = &miframe_fops,
};

void group_frame_cpufreq_transition(void *unused, struct cpufreq_policy *policy)
{
	u64 delta, now = walt_sched_clock();
	int cid = get_cluster_type(policy->cpu);
	struct list_head *p, *next;
	struct mi_group *grp;

	if (!skip_walt_result[cid])
		return;

	delta = now - last_freq_change_time[cid];
	sum_freq_rt[cid][hist_freq_num] += cur_record_freq[cid] * delta;

	cur_record_freq[cid] = policy->cur;
	last_freq_change_time[cid] = now;

	list_for_each_safe(p, next, &period_freq_list) {
		grp = list_entry(p, struct mi_group, freq_head);
		if (unlikely(!grp
			|| (grp->group_type & GROUP_NEED_DECEL))) //并发不处理
			continue;

		delta = now - grp->last_freq_change_time[cid];
		grp->sum_freq_period[cid] += grp->cur_record_freq[cid] * delta;
		grp->cur_record_freq[cid] = policy->cur;
		grp->last_freq_change_time[cid] = now;
		if (unlikely(flw_debug == 4))
		printk("[grp%d-%d]%llu, %d\n", grp->id, cid, delta, cur_record_freq[cid]);
	}

	if (unlikely(flw_debug == 4))
		printk("[%d]%llu, %d\n", cid, delta, cur_record_freq[cid]);
}
EXPORT_SYMBOL_GPL(group_frame_cpufreq_transition);

static bool grp_enq_boost_pipeline(struct task_struct *p)
{
	return false;
}

static bool grp_enq_boost_task(struct task_struct *p)
{
	int cid = get_cluster_type(task_cpu(p));
	struct mi_task_struct *mi_tsk;
	if (skip_walt_result[cid]) {
		mi_tsk = get_mi_task_struct(p);
		if (unlikely(!mi_tsk))
			return false;

		return mi_tsk->flag & MASK_MI_GRP_LINK;
	}

	return false;
}

static int task_grp_id_show(struct seq_file *m, void *v)
{
	struct task_struct *tsk;
	struct mi_task_struct *mi_tsk;
	struct mi_group *mi_grp;
	unsigned int traced_pid = *((unsigned int *)m->private);
	int i;

	tsk = get_pid_task(find_vpid(traced_pid), PIDTYPE_PID);
	if (unlikely(!tsk))
		return 0;

	mi_tsk = get_mi_task_struct(tsk);
	if (!mi_tsk) {
		put_task_struct(tsk);
		return 0;
	}

	mi_grp = find_mi_group_by_task(tsk, mi_tsk);
	if (unlikely(!mi_grp))
		seq_printf(m, "traced pid %d, not in group\n", traced_pid);
	else {
		seq_printf(m, "traced pid %d, grp->id%d, target%llu,",
				traced_pid, mi_grp->id, mi_grp->target_period / NSEC_PER_MSEC);
		for(i = 0; i < NUM_SCHED_CLUSTERS; i++)
			seq_printf(m, "cid%d, token_pid%d;", i, atomic_read(&mi_grp->cluster_token_pid[i]));

		seq_printf(m, "\n");
	}
	put_task_struct(tsk);
	return 0;
}
static int task_grp_id_open(struct inode *inode, struct file *file)
{
	struct seq_file *m;
	int ret = single_open(file, task_grp_id_show, NULL);
	if (!ret) {
		m = file->private_data;
		m->private = &grp_traced_pid;
	}
	return ret;
}
static ssize_t task_grp_id_write(struct file *filp, const char __user *buf,
		size_t count, loff_t *f_ops)
{
	unsigned char buffer[32] = {0};
	int value = 0;
	struct seq_file *m;

	if (copy_from_user(buffer, buf, (count > 32 ? 32 : count)))
		return count;

	value = simple_strtol(buffer, NULL, 10);
	m = filp->private_data;
	*((unsigned int *)m->private) = value;

	return count;
}

static const struct proc_ops task_grp_id_fops = {
	.proc_open	  = task_grp_id_open,
	.proc_read	  = seq_read,
	.proc_write	 = task_grp_id_write,
	.proc_lseek	= seq_lseek,
	.proc_release   = single_release,
};

static int user_grp_id_show(struct seq_file *m, void *v)
{
	struct user_struct *user;
	kuid_t uid;
	struct mi_user_struct *mi_user;
	struct mi_group *mi_grp;
	unsigned int id = *((unsigned int *)m->private);
	int i;

	uid.val = id;

	user = find_user(uid);
	if (unlikely(!user))
		return 0;

	mi_user = get_mi_user_struct(user);
	if (!mi_user) {
		free_uid(user);
		return 0;
	}

	mi_grp = find_mi_group_by_user(mi_user);
	if (unlikely(!mi_grp))
		seq_printf(m, "traced uid %d, not in group\n", id);
	else {
		seq_printf(m, "traced uid %d, grp->id%d, target%llu,",
				id, mi_grp->id, mi_grp->target_period / NSEC_PER_MSEC);

		for(i = 0; i < NUM_SCHED_CLUSTERS; i++)
			seq_printf(m, "cid%d, token_pid%d;", i, atomic_read(&mi_grp->cluster_token_pid[i]));

		seq_printf(m, "\n");
	}
	return 0;
}
static int user_grp_id_open(struct inode *inode, struct file *file)
{
	struct seq_file *m;
	int ret = single_open(file, user_grp_id_show, NULL);
	if (!ret) {
		m = file->private_data;
		m->private = &grp_traced_uid;
	}
	return ret;
}
static ssize_t user_grp_id_write(struct file *filp, const char __user *buf,
		size_t count, loff_t *f_ops)
{
	unsigned char buffer[32] = {0};
	int value = 0;
	struct seq_file *m;

	if (copy_from_user(buffer, buf, (count > 32 ? 32 : count)))
		return count;

	value = simple_strtol(buffer, NULL, 10);
	m = filp->private_data;
	*((unsigned int *)m->private) = value;

	return count;
}

static const struct proc_ops user_grp_id_fops = {
	.proc_open	  = user_grp_id_open,
	.proc_read	  = seq_read,
	.proc_write	 = user_grp_id_write,
	.proc_lseek	= seq_lseek,
	.proc_release   = single_release,
};

static int all_group_show(struct seq_file *m, void *v)
{
	struct list_head *grp_head = get_active_mi_groups();
	struct list_head *grp_list, *next;
	struct mi_group *mi_grp;

	list_for_each_safe(grp_list, next, grp_head) {
		mi_grp = list_entry(grp_list, struct mi_group, head);
		if (!mi_grp) { 
			seq_printf(m, "error--!mi_grp\n");
			continue;
		}

		seq_printf(m, "grp->id%d, flag%d, need_decel%d, usage%d\n",
				mi_grp->id, mi_grp->group_type,
				mi_grp->group_type & GROUP_NEED_DECEL,
				refcount_read(&mi_grp->usage));

	}
	return 0;
}

static int all_group_show_open(struct inode *inode, struct file *file)
{

	return single_open(file, all_group_show, NULL);

}

static const struct proc_ops all_group_show_fops = {
	.proc_open	  = all_group_show_open,
	.proc_read	  = seq_read,
	.proc_lseek	= seq_lseek,
	.proc_release   = single_release,
};

static int frame_load_init(void)
{
	u64 now = walt_sched_clock();
	u64 target_period = TARGET_PERIOD_NS(DEFAULT_FPS);
	int cpu;
	struct mi_rq *rq;
	unsigned int i;

	for_each_possible_cpu(cpu) {
		rq = cpu_mi_rq(cpu);
		rq->frame_start_group = now;
		rq->frame_load_last_update = now;
	}
	for (i = 0; i < NUM_SCHED_CLUSTERS; i++) {
		last_freq_change_time[i] = now;
	}
	atomic64_set(&flw_irq_work_lastq_ws, now);

	window_load_history.window_start = 0;
	window_load_history.last_window_period = target_period;
	window_load_history.llast_window_period = target_period;
	cpu_fps_period = target_period;
	pred_cpu_fps_period = get_pred_target_period(DEFAULT_FPS);
	window_load_history.divisor = target_period >> SCHED_CAPACITY_SHIFT;

	util_policy = GRP_UTIL;

	register_mi_update_fravg(mi_frame_load_ravg);
	register_walt_update_hooks(skip_walt_window_update);
	register_task_group_change_update_f(transfer_APP_status);
	register_mi_migrate_hook(migrate_inter_cluster_fload);
	register_mi_update_group_nr(mi_update_group_group);
	register_mi_migarte_fix_fld_hooks(fix_fload_in_irq);
	//register_trace_android_rvh_cpufreq_transition(android_rvh_cpufreq_transition, NULL);
	register_ui_task_detect(GRP_FRAME, grp_enq_boost_task, grp_enq_boost_pipeline);
	register_mi_update_global_period_f(update_gloabal_target_period);

	misc_register(&miframe_misc);
	migtgov_register();
	init_irq_work(&flw_cpufreq_irq_work, flw_irq_work);
	init_irq_work(&flw_async_cpufreq_irq_work, flw_irq_work);
	init_irq_work(&flw_change_status_irq_work, flw_irq_work);

	frame_load_dir = proc_mkdir("frame_load", NULL);
	if (!frame_load_dir)
		goto suceess;

	group_dir = proc_mkdir("group", frame_load_dir);
	if (!group_dir)
		goto suceess;
	all_group_show_entry = proc_create("all_group", 0664,
		group_dir, &all_group_show_fops);

	flw_dir = proc_mkdir("flw", frame_load_dir);
	if (!flw_dir)
		goto suceess;
	taskgrpid_entry = proc_create("task_grp_id", 0664,
		flw_dir, &task_grp_id_fops);
	usergrpid_entry = proc_create("user_grp_id", 0664,
		flw_dir, &user_grp_id_fops);
suceess:
	printk("frame load init success\n");
	return 0;
}

static void __exit frame_load_exit(void)
{
	irq_work_sync(&flw_change_status_irq_work);
	irq_work_sync(&flw_async_cpufreq_irq_work);
	irq_work_sync(&flw_cpufreq_irq_work);
	migtgov_unregister();

	misc_deregister(&miframe_misc);

	unregister_mi_update_global_period_f();
	unregister_ui_task_detect(GRP_FRAME);
	unregister_mi_migarte_fix_fld_hooks();
	unregister_mi_update_group_nr();
	unregister_mi_migrate_hook();
	unregister_walt_update_hooks();
	unregister_mi_update_fravg();
	unregister_task_group_change_update_f();

	if(!flw_dir)
		goto remove_rootdir;
	if (taskgrpid_entry)
		proc_remove(taskgrpid_entry);
	if (usergrpid_entry)
		proc_remove(usergrpid_entry);
	proc_remove(flw_dir);
	if (!group_dir)
		goto remove_rootdir;
	if (all_group_show_entry)
		proc_remove(all_group_show_entry);
	proc_remove(group_dir);
remove_rootdir:
	proc_remove(frame_load_dir);
	printk("frame load exit!!!\n");
}


late_initcall(frame_load_init);
module_exit(frame_load_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("frame-load by David");
//END Performance_TurboSched