// MIUI ADD: Performance_TurboSched

#define pr_fmt(fmt) "MI-PMU: " fmt

#include <linux/init.h>
#include <linux/fs.h>
#include <linux/device.h>
#include <linux/mutex.h>
#include <linux/delay.h>
#include <linux/uaccess.h>
#include <linux/ktime.h>
#include <linux/timer.h>
#include <linux/notifier.h>
#include <linux/cpumask.h>
#include <linux/cpufreq.h>
#include <linux/fb.h>
#include <linux/poll.h>
#include <linux/perf_event.h>
#include <soc/qcom/pmu_lib.h>
#include "mi_frame_pmu.h"


#define CPU_NUMS	8

enum PMC_HWEVENT_TYPE {
	PMC_HWEVENT_INSTR,
	PMC_HWEVENT_CYCLE,
	PMC_HWEVENT_BRANCH_MISS,
	PMC_HWEVENT_CACHE_MISS,
	PMC_HWEVENT_STALL_BACKEND_MEM,
	PMC_HWEVENT_MAX,
};


struct percpu_event {
	uint64_t refer_counts;
	struct perf_event *event[CPU_NUMS];
	uint32_t type;
	uint64_t config;
	uint64_t cur_period_value[CPU_NUMS];
	uint64_t last_read_value[CPU_NUMS];
	struct list_head list;
};

struct tsk_event {
	uint64_t refer_counts;
	uint64_t tmp_counts;
	uint64_t pause_counts;
	struct perf_event *event;
	uint32_t type;
	uint64_t config;
	struct task_struct *tsk;
	uint64_t cur_period_value;
	uint64_t last_read_value;
	struct list_head list;
};

#define PMC_THREAD_NAME "pmc_thread"


static struct pmc_work {
	int pid;
	enum PMC_VALUE_TYPE type;
	struct pmc_event_info *info;
} n_work;

static LIST_HEAD(global_percpu_ev);
static struct percpu_event *global_percpu_event[PMC_HWEVENT_MAX];
static atomic_t pmc_has_work_todo = ATOMIC_INIT(0);
static atomic_t pmc_init_sucess = ATOMIC_INIT(0);
struct task_struct *pmc_thread;

static unsigned int pmu_debug;
module_param(pmu_debug, uint, 0644);
static unsigned int pmu_enable;
module_param(pmu_enable, uint, 0644);

static add_work_to_migt(struct pmc_event_info)

static int pmc_hardwork(void *data)
{
	struct pmc_work *work = (struct pmc_work *)data;
	while (1) {
		set_current_state(TASK_INTERRUPTIBLE);
		if (!atomic_read(&pmc_has_work_todo)) {
			schedule();
			if (kthread_should_stop()) {
				pr_info("migt_ca has exit\n");
				return 0;
			}
		}
		set_current_state(TASK_RUNNING);
		if (work->pid) {
			get_percpu_pmu_value(work->type, work->info);
			work->pid = 0;
		}
		atomic_set(&pmc_has_work_todo, 0);
	}
	return 0;
}

static struct perf_event *create_percpu_event(int cpu, uint32_t type, uint64_t config, bool isRunning)
{
	struct perf_event *event = NULL;
	struct perf_event_attr attr;

	memset(&attr, 0, sizeof(struct perf_event_attr));
	attr.size = sizeof(struct perf_event_attr);
	attr.pinned = 1;
	attr.disabled = 1;
	attr.type = type;
	attr.config = config;

	event = perf_event_create_kernel_counter(&attr, cpu, NULL, NULL, NULL);
	if (IS_ERR(event))
		pr_err("create_percpu_event error\n");
	else {
		if (isRunning)
			perf_event_enable(event);
	}

	return event;
}

static struct perf_event *create_tsk_event(struct task_struct *tsk, uint32_t type, uint64_t config, bool isRunning)
{
	struct perf_event *event = NULL;
	struct perf_event_attr attr;

	memset(&attr, 0, sizeof(struct perf_event_attr));
	attr.size = sizeof(struct perf_event_attr);
	attr.pinned = 1;
	attr.disabled = 1;
	attr.type = type;
	attr.config = config;

	event = perf_event_create_kernel_counter(&attr, -1, tsk, NULL, NULL);
	if (IS_ERR(event))
		pr_err("create_tsk_event error\n");
	else {
		if (isRunning)
			perf_event_enable(event);
	}

	return event;
}



static inline void read_percpu_event(struct event_data *event, unsigned int cpu)
{
	int cpu;
	uint64_t enabled, running;
	uint64_t newval;

	for_each_possible_cpu(cpu) {
		newval = perf_event_read_value( ->event, &enabled, &running);
	}

}

void free_percpu_request(uint32_t type, uint64_t config)
{
	struct percpu_event *tmp_percpu_ev;
	int cpu;

	list_for_each_entry(tmp_percpu_ev, &global_percpu_ev, list) {
		if (tmp_percpu_ev->type == type && tmp_percpu_ev->config == config) {

			for_each_possible_cpu(cpu)
				perf_event_release_kernel(tmp_percpu_ev->event[cpu]);

			list_del(&tmp_percpu_ev->list);
			kfree(tmp_percpu_ev);
			tmp_percpu_ev = NULL;

			pr_info("free cpu-event type%d config%lld\n", type, config);
			break;
		}
	}

}

void enable_percpu_request(void)
{
	struct percpu_event *tmp_percpu_ev;
	int cpu;

	list_for_each_entry(tmp_percpu_ev, &global_percpu_ev, list) {
		if (tmp_percpu_ev) {
			for_each_possible_cpu(cpu)
				perf_event_enable(tmp_percpu_ev->event[cpu]);
		}
	}
	pr_info("enable_percpu_request");
}

void disable_percpu_request(void)
{
	struct percpu_event *tmp_percpu_ev;
	int cpu;

	list_for_each_entry(tmp_percpu_ev, &global_percpu_ev, list) {
		if (tmp_percpu_ev) {
			for_each_possible_cpu(cpu)
				perf_event_disable(tmp_percpu_ev->event[cpu]);
		}
	}
	pr_info("disable_percpu_request");
}

struct percpu_event * create_percpu_request(uint32_t type, uint64_t config, bool isRunning)
{
	uint32_t type = PERF_TYPE_HARDWARE;
	struct percpu_event *new_percpu_ev;
	struct percpu_event *tmp_percpu_ev;
	struct perf_event *tmp_event;
	int cpu;

	list_for_each_entry(tmp_percpu_ev, &global_percpu_ev, list) {
		if (tmp_percpu_ev
			&& tmp_percpu_ev->type == type
			&& tmp_percpu_ev->config == config) {

			return tmp_percpu_ev;
		}
	}

	new_percpu_ev = kmalloc(sizeof(*new_percpu_ev), GFP_KERNEL);
	if (!new_percpu_ev) {
			pr_err("Failed to allocate memory for new_percpu_ev\n");
			return NULL;
	}
	memset(new_percpu_ev, 0, sizeof(*new_percpu_ev));

	new_percpu_ev->type = type;
	new_percpu_ev->config = config;
	/* Create events per CPU */
	for_each_possible_cpu(cpu) {
		tmp_event = create_percpu_event(cpu, type, config, false);
		if (IS_ERR(tmp_event)) {
			pr_err("Failed to create event for cpu %d\n", cpu);
			kfree(new_percpu_ev);
			return NULL;
		}
		new_percpu_ev->event[cpu] = tmp_event;
	}
	list_add_tail(&new_percpu_ev->list, &global_percpu_ev);
	return new_percpu_ev;
}

int init_pmu_counter(void)
{
	int cpu;
	unsigned int i;
	unsigned int nums = 0;

	INIT_LIST_HEAD(&global_percpu_ev);

	global_percpu_event[PMC_HWEVENT_INSTR] = create_percpu_request(PERF_TYPE_HARDWARE, PERF_COUNT_HW_INSTRUCTIONS, false);
	global_percpu_event[PMC_HWEVENT_CYCLE] = create_percpu_request(PERF_TYPE_HARDWARE, PERF_COUNT_HW_CPU_CYCLES, false);

	pmc_thread = kthread_run(pmc_hardwork, &n_work, PMC_THREAD_NAME);
	if (IS_ERR_OR_NULL(pmc_thread)) {
		pr_err("create pmc_thread failed!\n");
		return -1;
	}
	atomic_set(&pmc_init_sucess, 1);

	pr_info("init_pmu_counter init success!!");

	return 0;
}

void exit_pmu_counter(void)
{
	atomic_set(&pmc_init_sucess, 0);
	if (!IS_ERR_OR_NULL(pmc_thread))
		kthread_stop(pmc_thread);
}

void get_percpu_pmu_value(enum PMC_VALUE_TYPE type, struct pmc_event_info *info)
{

	uint64_t enabled, running;
	uint64_t newval;

	if (!pmu_enable)
		return 100;

	switch (type) {
	case PMC_VALUE_IPC:
		for_each_possible_cpu(cpu) {
			new_val = perf_event_read_value(global_percpu_event[INST_EVENT]->event[cpu], &enabled, &running);
			global_percpu_event[PMC_HWEVENT_INSTR]->cur_period_value[cpu] = new_val - global_percpu_event[INST_EVENT]->current_value[cpu];
			global_percpu_event[PMC_HWEVENT_INSTR]->last_read_value[cpu] = new_val;
			info->last_inst_period_time[cpu] = new_val - info->inst_last_update_value[cpu];
			info->inst_last_update_value[cpu] = new_val;

			new_val = perf_event_read_value(global_percpu_event[CYC_EVENT]->event[cpu], &enabled, &running);
			global_percpu_event[PMC_HWEVENT_CYCLE]->cur_period_value[cpu] = new_val - global_percpu_event[CYC_EVENT]->current_value[cpu];
			global_percpu_event[PMC_HWEVENT_CYCLE]->last_read_value[cpu] = new_val;
			info->last_cyc_period_time[cpu] = new_val - info->cyc_last_update_value[cpu];
			info->cyc_last_update_value[cpu] = new_val;

			info->ipc_value[cpu] = 100 * info->last_inst_period_time[cpu] / info->last_cyc_period_time[cpu];

		}
		break;
	default:
		break;
	}

}
// END Performance_TurboSched