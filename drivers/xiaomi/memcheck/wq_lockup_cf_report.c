#include <linux/pid.h>
#include <linux/printk.h>
#include <linux/module.h>
#include <linux/workqueue.h>
#include <linux/rculist.h>
#include <linux/sched.h>
#include <linux/sched/task.h>
#include <linux/sched/signal.h>
#include <linux/string.h>
#include <linux/types.h>
#include "wq_lockup_cf_report.h"

#define do_each_thread(g, t) \
  	for (g = t = &init_task ; (g = t = next_task(g)) != &init_task ; ) do

static pid_t get_pid_by_name(const char *name)
{
    struct task_struct *g = NULL;
    struct task_struct *t = NULL;
    int pid = 0;

    rcu_read_lock();
    do_each_thread(g, t) {
        if (!strncmp(t->comm, name, TASK_COMM_LEN)) {
            pid = t->tgid;
            goto unlock;
        }
    } while_each_thread(g, t);

unlock:
    rcu_read_unlock();
    return pid;
}

void cf_work_around(void *data, int cpu, unsigned long ts)
{
	pid_t pid;
	struct task_struct *tsk;
	const char *name;
	const char *names[] = {"tencent.tmgp.cf", "cent.tmgp.sgame"};

	for (int i = 0; i < ARRAY_SIZE(names); i++) {
		name = names[i];
		pid = get_pid_by_name(name);
		if (pid <= 0) {
			pr_err("wq_lockup_cf_work_around: process %s not found", name);
				continue;
		}

		pr_err("wq_lockup_cf_work_around: found pid=%d, cpu=%d, ts=%lu, name=%s", pid, cpu, ts, name);

		tsk = get_pid_task(find_vpid(pid), PIDTYPE_PID);
		if (tsk) {
			send_sig(SIGKILL, tsk, 1);
			put_task_struct(tsk);
			pr_err("wq_lockup_cf_work_around: killed pid=%d, name=%s", pid, name);
		} else {
			pr_err("wq_lockup_cf_work_around: failed to kill pid=%d, name=%s", pid, name);
		}
	}
}
EXPORT_SYMBOL(cf_work_around);