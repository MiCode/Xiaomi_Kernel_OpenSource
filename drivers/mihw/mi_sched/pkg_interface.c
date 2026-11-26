// MIUI ADD: Performance_TurboSched
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/uaccess.h>
#include <linux/sched/signal.h>
#include <linux/init.h>
#include <linux/mi_sched.h>
#include <linux/list.h>
#include "pkg.h"

static char *top_package[PACKAGE_TYPES] = {
	"g:     top_package",
	"score: top_package",
	"b2core: top_package",
	"b1core: top_package",
	"lcore: top_package",
};

static int runtime_traced_uid = 1000;
static int compact_traced_uid = 1000;
static int traced_window = 3;
static int top_package_uid[PACKAGE_TYPES];
static int develop_mode = 1;
static struct user_struct *user_zero;
int pause_mode;

static struct proc_dir_entry *package_rootdir;
static struct proc_dir_entry *package_dir;
static struct proc_dir_entry *stat_dir;
static struct proc_dir_entry *package_showall_entry;
static struct proc_dir_entry *package_tracestat_entry;
static struct proc_dir_entry *package_top_bcore_entry;
static struct proc_dir_entry *package_top_lcore_entry;
static struct proc_dir_entry *package_top_entry;
static struct proc_dir_entry *package_trace_entry;
static struct proc_dir_entry *package_window_size_entry;
static struct proc_dir_entry *package_develop_mode_entry;
static struct proc_dir_entry *package_runtime_entry;
static struct proc_dir_entry *package_trace_window;
static struct proc_dir_entry *package_pause_mode_entry;
static struct proc_dir_entry *package_resettraced_window;
static struct proc_dir_entry *package_compact_entry;
static struct runtime_info *package_runtime_info;

extern DECLARE_BITMAP(package_uid_bit, (TRACE_UID_MAX+1));
extern bool is_32B_user(int uid);

static int runtime_show_all(struct seq_file *m, void *v)
{
	int scluster_usage = 0;
	int b2cluster_usage = 0;
	int b1cluster_usage = 0;
	int lcluster_usage = 0;
	u64 scluster_total_usage = 0;
	u64 b2cluster_total_usage = 0;
	u64 b1cluster_total_usage = 0;
	u64 lcluster_total_usage = 0;
	int scluster_bias = 0;
	int b2cluster_bias = 0;
	int b1cluster_bias = 0;
	int app_run_on_scluster, app_run_on_b2cluster, app_run_on_b1cluster, app_run_on_lcluster;
	int top_package_load[PACKAGE_TYPES];
	u64 package_runtime;
	struct user_struct *user;
	struct mi_user_struct *mi_user;
	struct package_runtime_info *user_pkg;
	kuid_t uid;
	int i, bit;
	int last_uid = MIN(*((int *) get_uid_max_value()) + 1, TRACE_UID_MAX-1);
	int print_user_zero = 0;
	int pprev_index = HISTORY_ITMES + 1;
	int prev_index = HISTORY_ITMES;
	u64 delta_exec = jiffies_to_nsecs(get_jiffies_64() -
		       package_runtime_info[pprev_index].update_time);
	package_runtime_info[prev_index].update_time = get_jiffies_64();

	if (develop_mode) {
		pprev_index = HISTORY_ITMES + 1;
		prev_index = HISTORY_ITMES;
		package_runtime_info[prev_index].update_time = get_jiffies_64();
		delta_exec = jiffies_to_nsecs(get_jiffies_64() -
			package_runtime_info[pprev_index].update_time);
	}
	if (delta_exec <= 0)
		return 0;

	memset(top_package_load, 0, PACKAGE_TYPES * sizeof(int));
	seq_printf(m, "time info: from [%llu]s to [%llu]s ago\n",
		(get_jiffies_64()
			- package_runtime_info[prev_index].update_time) / HZ,
		(get_jiffies_64()
			- package_runtime_info[pprev_index].update_time) / HZ);

	for_each_set_bit(bit, package_uid_bit, last_uid) {
		uid.val = bit;
		user = find_user(uid);
		if (bit == last_uid && !print_user_zero) {
			user = user_zero;
			print_user_zero = 1;
			printk("-----------non user info -----------------\n");
		}

		if (!user)
			continue;

		mi_user = get_mi_user_struct(user);
		if (!mi_user) {
			printk("mi user struct is null\n");
			continue;
		}

		user_pkg = &mi_user->pkg;
		package_runtime =
		    (user_pkg->sup_cluster_runtime[prev_index] +
		    user_pkg->big_cluster_2_runtime[prev_index] +
		    user_pkg->big_cluster_1_runtime[prev_index] +
		    user_pkg->little_cluster_runtime[prev_index]) -
		    (user_pkg->sup_cluster_runtime[pprev_index] +
		    user_pkg->big_cluster_2_runtime[pprev_index] +
		    user_pkg->big_cluster_1_runtime[pprev_index] +
		    user_pkg->little_cluster_runtime[pprev_index]);

		if (!package_runtime)
			continue;

		if ((user_pkg->sup_cluster_runtime[prev_index]
		    < user_pkg->sup_cluster_runtime[pprev_index])
		    || (user_pkg->big_cluster_2_runtime[prev_index]
		    < user_pkg->big_cluster_2_runtime[pprev_index])
		    || (user_pkg->big_cluster_1_runtime[prev_index]
		    < user_pkg->big_cluster_1_runtime[pprev_index])
		    || (user_pkg->little_cluster_runtime[prev_index]
		    < user_pkg->little_cluster_runtime[pprev_index])
		    )
			continue;

		app_run_on_scluster = (int)
		    ((user_pkg->sup_cluster_runtime[prev_index] -
		    user_pkg->sup_cluster_runtime[pprev_index])
		    * 10000 / delta_exec);
		if (app_run_on_scluster >= top_package_load[TOP_ON_SCORE]) {
			/*top load package in big cluster*/
			top_package_load[TOP_ON_SCORE] = app_run_on_scluster;
			top_package_uid[TOP_ON_SCORE] = bit;
		}

		if (app_run_on_scluster > 0)
			scluster_usage += app_run_on_scluster;

		app_run_on_b2cluster =
			(int)((user_pkg->big_cluster_2_runtime[prev_index] -
			user_pkg->big_cluster_2_runtime[pprev_index])
			* 10000 / delta_exec);
		if (app_run_on_b2cluster >= top_package_load[TOP_ON_B2CORE]) {
			/*top load package in big cluster*/
			top_package_load[TOP_ON_B2CORE] = app_run_on_b2cluster;
			top_package_uid[TOP_ON_B2CORE] = bit;
		}

		if (app_run_on_b2cluster > 0)
			b2cluster_usage += app_run_on_b2cluster;

		app_run_on_b1cluster =
			(int)((user_pkg->big_cluster_1_runtime[prev_index] -
			user_pkg->big_cluster_1_runtime[pprev_index])
			* 10000 / delta_exec);
		if (app_run_on_b1cluster >= top_package_load[TOP_ON_B1CORE]) {
			/*top load package in big cluster*/
			top_package_load[TOP_ON_B1CORE] = app_run_on_b1cluster;
			top_package_uid[TOP_ON_B1CORE] = bit;
		}

		if (app_run_on_b1cluster > 0)
			b1cluster_usage += app_run_on_b1cluster;

		app_run_on_lcluster =
			(int)((user_pkg->little_cluster_runtime[prev_index] -
			user_pkg->little_cluster_runtime[pprev_index])
			* 10000 / delta_exec);
		if (app_run_on_lcluster >= top_package_load[TOP_ON_LCORE]) {
			/*top load package in little cluster*/
			top_package_load[TOP_ON_LCORE] = app_run_on_lcluster;
			top_package_uid[TOP_ON_LCORE] = bit;
		}

		if (app_run_on_lcluster > 0)
			lcluster_usage += app_run_on_lcluster;

		if (app_run_on_scluster + app_run_on_b2cluster + app_run_on_b1cluster
			+ app_run_on_lcluster > top_package_load[TOP_ALL]) {
			/*top load package*/
			top_package_load[TOP_ALL] = app_run_on_scluster
				+ app_run_on_b2cluster + app_run_on_b1cluster + app_run_on_lcluster;
			top_package_uid[TOP_ALL] = bit;
		}

		b1cluster_bias = (int)((user_pkg->big_cluster_1_runtime[prev_index]
			- user_pkg->big_cluster_1_runtime[pprev_index])
			* 10000 / package_runtime);
		if (b1cluster_bias < 0)
			b1cluster_bias = 0;

		b2cluster_bias = (int)((user_pkg->big_cluster_2_runtime[prev_index]
			- user_pkg->big_cluster_2_runtime[pprev_index])
			* 10000 / package_runtime);
		if (b2cluster_bias < 0)
			b2cluster_bias = 0;

		scluster_bias = (int)((user_pkg->sup_cluster_runtime[prev_index]
			- user_pkg->sup_cluster_runtime[pprev_index])
			* 10000 / package_runtime);
		if (scluster_bias < 0)
			scluster_bias = 0;

		scluster_total_usage += (user_pkg->sup_cluster_runtime[prev_index] -
			user_pkg->sup_cluster_runtime[pprev_index]);
		b2cluster_total_usage += (user_pkg->big_cluster_2_runtime[prev_index] -
			user_pkg->big_cluster_2_runtime[pprev_index]);
		b1cluster_total_usage += (user_pkg->big_cluster_1_runtime[prev_index] -
			user_pkg->big_cluster_1_runtime[pprev_index]);
		lcluster_total_usage += (user_pkg->little_cluster_runtime[prev_index]
			- user_pkg->little_cluster_runtime[pprev_index]);

		seq_printf(m,
			"%5d: <s>%16llu [%3d.%02d] <b2>%16llu [%3d.%02d] <b1>%16llu [%3d.%02d] <l>: %16llu ",
			bit,
			(user_pkg->sup_cluster_runtime[prev_index] -
			user_pkg->sup_cluster_runtime[pprev_index]),
			app_run_on_scluster/100, app_run_on_scluster%100,
			(user_pkg->big_cluster_2_runtime[prev_index] -
			user_pkg->big_cluster_2_runtime[pprev_index]),
			app_run_on_b2cluster/100, app_run_on_b2cluster%100,
			(user_pkg->big_cluster_1_runtime[prev_index] -
			user_pkg->big_cluster_1_runtime[pprev_index]),
			app_run_on_b1cluster/100, app_run_on_b1cluster%100,
			(user_pkg->little_cluster_runtime[prev_index]
			- user_pkg->little_cluster_runtime[pprev_index]));
		seq_printf(m, " [%3d.%02d]--bias: s-[%3d.%02d] b2-[%3d.%02d] b1-[%3d.%02d] %s\n",
			scluster_bias/100, scluster_bias%100,
			b2cluster_bias/100, b2cluster_bias%100,
			b1cluster_bias/100, b1cluster_bias%100,
			app_run_on_lcluster/100, app_run_on_lcluster%100,
			((is_32B_user(bit)) ? "32BIT" : "64BIT"));

		free_uid(user);

	}

	seq_printf(m,
		"\nusage---sup cluster:[%d.%d] big cluster 2:[%d.%d] big cluster 1:[%d.%d] little cluster :[%d.%d]\n",
		scluster_usage/100, scluster_usage%100,
		b2cluster_usage/100, b2cluster_usage%100,
		b1cluster_usage/100, b1cluster_usage%100,
		lcluster_usage/100, lcluster_usage%100);
	seq_printf(m,
		"total_usage---sup cluster:[%llu] big cluster 2:[%llu] big cluster 1:[%llu] little cluster:[%llu] \n",
		scluster_total_usage, b2cluster_total_usage, b1cluster_total_usage, lcluster_total_usage);

	seq_printf(m, "top load package info--- 0 for s/b2/b1/l cluster\n");

	for (i = 0; i < PACKAGE_TYPES; i++)
		seq_printf(m, "%s: %d %3d.%02d\n", top_package[i],
			top_package_uid[i], top_package_load[i]/100,
			top_package_load[i]%100);

	return 0;
}

static int runtime_open_all(struct inode *inode, struct file *file)
{
	return single_open(file, runtime_show_all, NULL);
}

static const struct proc_ops package_show_all_fops = {
	.proc_open      = runtime_open_all,
	.proc_read      = seq_read,
	.proc_lseek    = seq_lseek,
	.proc_release   = single_release,
};

static int package_runtime_show(struct seq_file *m, void *v)
{
	struct task_struct *tsk, *p;
	struct mi_task_struct *mi_task;
	struct package_runtime_info *pkg;
	int app_run_on_scluster, app_run_on_b2cluster, app_run_on_b1cluster, app_run_on_lcluster;
	int scluster_bias, b2cluster_bias, b1cluster_bias;
	u64 app_run_stime, app_run_b2time, app_run_b1time, app_run_ltime;
	int scluster_usage = 0;
	int b2cluster_usage = 0;
	int b1cluster_usage = 0;
	int lcluster_usage = 0;
	bool is_32bit_app = false;
	u64 scluster_total_usage = 0;
	u64 b2cluster_total_usage = 0;
	u64 b1cluster_total_usage = 0;
	u64 lcluster_total_usage = 0;
	int traced_uid = *((int *)m->private);
	int pprev_index = HISTORY_ITMES + 1;
	int prev_index = HISTORY_ITMES;
	u64 delta_exec = jiffies_to_nsecs(get_jiffies_64() -
			package_runtime_info[pprev_index].update_time);
	package_runtime_info[prev_index].update_time = get_jiffies_64();

	if (develop_mode) {
		pprev_index = HISTORY_ITMES + 1;
		prev_index = HISTORY_ITMES;
		package_runtime_info[prev_index].update_time = get_jiffies_64();
		delta_exec = jiffies_to_nsecs(get_jiffies_64() -
			package_runtime_info[pprev_index].update_time);
	}

	seq_printf(m, "traced uid %d time delta is %llu\n",
			traced_uid, delta_exec);
	seq_printf(m, "time info: from [%llu]s to [%llu]s ago\n",
		(get_jiffies_64() -
		 package_runtime_info[prev_index].update_time)/HZ,
		(get_jiffies_64() -
		 package_runtime_info[pprev_index].update_time)/HZ);

	rcu_read_lock();
	for_each_process(tsk) {
		if (task_uid(tsk).val != traced_uid)
			continue;

		for_each_thread(tsk, p) {
			mi_task = get_mi_task_struct(p);
			if (!mi_task) {
				continue;
			}

			if (is_compat_thread(task_thread_info(p)))
				is_32bit_app = true;

			pkg = &mi_task->pkg;
			app_run_stime = pkg->sup_cluster_runtime[prev_index]
				- pkg->sup_cluster_runtime[pprev_index];
			app_run_b2time = pkg->big_cluster_2_runtime[prev_index]
				- pkg->big_cluster_2_runtime[pprev_index];
			app_run_b1time = pkg->big_cluster_1_runtime[prev_index]
				- pkg->big_cluster_1_runtime[pprev_index];
			app_run_ltime = pkg->little_cluster_runtime[prev_index]
				- pkg->little_cluster_runtime[pprev_index];

			if (!(app_run_stime + app_run_b2time + app_run_b1time))
				continue;

			if ((pkg->sup_cluster_runtime[prev_index]
				< pkg->sup_cluster_runtime[pprev_index])
				|| (pkg->big_cluster_2_runtime[prev_index]
				< pkg->big_cluster_2_runtime[pprev_index])
				|| (pkg->big_cluster_1_runtime[prev_index]
				< pkg->big_cluster_1_runtime[pprev_index])
				|| (pkg->little_cluster_runtime[prev_index]
				< pkg->little_cluster_runtime[pprev_index]))
				continue;

			app_run_on_scluster = (int)(app_run_stime
				* 10000 / delta_exec);
			if (app_run_on_scluster > 0)
				scluster_usage += app_run_on_scluster;
			else
				app_run_on_scluster = 0;

			app_run_on_b2cluster = (int)(app_run_b2time
				* 10000 / delta_exec);
			if (app_run_on_b2cluster > 0)
				b2cluster_usage += app_run_on_b2cluster;
			else
				app_run_on_b2cluster = 0;

			app_run_on_b1cluster = (int)(app_run_b1time
				* 10000 / delta_exec);
			if (app_run_on_b1cluster > 0)
				b2cluster_usage += app_run_on_b1cluster;
			else
				app_run_on_b1cluster = 0;

			app_run_on_lcluster = (int)(app_run_ltime
				* 10000 / delta_exec);
			if (app_run_on_lcluster > 0)
				lcluster_usage += app_run_on_lcluster;
			else
				app_run_on_lcluster = 0;

			scluster_bias = (int)(app_run_stime * 10000
				/ (app_run_stime + app_run_b2time + app_run_b1time + app_run_ltime));
			if (scluster_bias < 0)
				scluster_bias = 0;

			b2cluster_bias = (int)(app_run_b2time * 10000
				/ (app_run_stime + app_run_b2time + app_run_b1time + app_run_ltime));
			if (b2cluster_bias < 0)
				b2cluster_bias = 0;

			b1cluster_bias = (int)(app_run_b1time * 10000
				/ (app_run_stime + app_run_b2time + app_run_b1time + app_run_ltime));
			if (b1cluster_bias < 0)
				b1cluster_bias = 0;

			scluster_total_usage += app_run_stime;
			b2cluster_total_usage += app_run_b2time;
			b1cluster_total_usage += app_run_b1time;
			lcluster_total_usage += app_run_ltime;

			seq_printf(m,
				"%5d,%16s, s:%16llu [%3d.%02d], b2:%16llu [%3d.%02d], b1:%16llu [%3d.%02d]",
				p->pid, p->comm, app_run_stime, app_run_on_scluster/100,
				app_run_on_scluster%100,
				app_run_b2time, app_run_on_b2cluster/100, app_run_on_b2cluster%100,
				app_run_b1time, app_run_on_b1cluster/100, app_run_on_b1cluster%100);
			seq_printf(m,
				"l:%16llu [%3d.%02d],| s:[%3d.%02d], b2:[%3d.%02d], b1:[%3d.%02d] %s\n",
				app_run_ltime, app_run_on_lcluster/100, app_run_on_lcluster%100,
				scluster_bias/100, scluster_bias%100,
				b2cluster_bias/100, b2cluster_bias%100,
				b1cluster_bias/100, b1cluster_bias%100,
				(is_compat_thread(task_thread_info(p))) ? "32B" : "64B");
		}
	}
	seq_printf(m, "[%s]usage total sup:[%d.%d] big2:[%d.%d] big1:[%d.%d] little:[%d.%d] \n",
		is_32bit_app ? "32B" : "64B",
		scluster_usage/100, scluster_usage%100, 
		b2cluster_usage/100, b2cluster_usage%100,
		b1cluster_usage/100, b1cluster_usage%100,
		lcluster_usage/100, lcluster_usage%100);
	seq_printf(m, "\ntotal_usage---sup cluster:[%llu] big cluster 2:[%llu] big cluster 1:[%llu] little cluster:[%llu] \n",
		scluster_total_usage, b2cluster_total_usage, b1cluster_total_usage, lcluster_total_usage);

	rcu_read_unlock();
	return 0;
}

static int package_runtime_open(struct inode *inode, struct file *file)
{
	struct seq_file *m;
	int ret = single_open(file, package_runtime_show, NULL);
	if (!ret) {
		m = file->private_data;
		m->private = &runtime_traced_uid;
	}
	return ret;
}

static ssize_t trace_package_write(struct file *filp,
		const char __user *buf, size_t count, loff_t *f_ops)
{
	unsigned char buffer[32] = {0};
	int value = 0;
	struct seq_file *m;

	if (copy_from_user(buffer, buf, (count > 32 ? 32 : count)))
		return count;

	value = simple_strtol(buffer, NULL, 10);
	printk(KERN_ERR "got user info: %d....\n", value);
	m = filp->private_data;
	*((int *)m->private) = value;
	return count;
}

static const struct proc_ops package_trace_fops = {
	.proc_open      = package_runtime_open,
	.proc_read      = seq_read,
	.proc_write     = trace_package_write,
	.proc_lseek    = seq_lseek,
	.proc_release   = single_release,
};

static int package_compact_show(struct seq_file *m, void *v)
{
	int traced_uid = *((int *)m->private);

	enum APP_COM_TYPE {
		UNKNOW,
		APP_32BIT,
		APP_64BIT,

	} flag = UNKNOW;

	const char *compact_type[] = {
		"unknow",
		"32",
		"64",
	};

	if (!traced_uid)
		return 0;

	if (is_32B_user(traced_uid))
		flag = APP_32BIT;
	else
		flag = APP_64BIT;

	seq_printf(m, "%d:%sBit\n", traced_uid, compact_type[flag]);
	return 0;
}

static int package_compact_open(struct inode *inode, struct file *file)
{
	struct seq_file *m;
	int ret = single_open(file, package_compact_show, NULL);
	if (!ret) {
		m = file->private_data;
		m->private = &compact_traced_uid;
	}
	return ret;
}

static const struct proc_ops package_compact_fops = {
	.proc_open      = package_compact_open,
	.proc_read      = seq_read,
	.proc_write     = trace_package_write,
	.proc_lseek    = seq_lseek,
	.proc_release   = single_release,
};

static int top_package_on_b2core_open(struct inode *inode, struct file *file)
{
	struct seq_file *m;
	int ret = single_open(file, package_runtime_show, NULL);
	if (!ret) {
		m = file->private_data;
		m->private = &top_package_uid[TOP_ON_B2CORE];
	}
	return ret;
}

static const struct proc_ops package_top_b2core_fops = {
	.proc_open      = top_package_on_b2core_open,
	.proc_read      = seq_read,
	.proc_lseek    = seq_lseek,
	.proc_release   = single_release,
};

static int top_package_on_b1core_open(struct inode *inode, struct file *file)
{
	struct seq_file *m;
	int ret = single_open(file, package_runtime_show, NULL);
	if (!ret) {
		m = file->private_data;
		m->private = &top_package_uid[TOP_ON_B1CORE];
	}
	return ret;
}

static const struct proc_ops package_top_b1core_fops = {
	.proc_open      = top_package_on_b1core_open,
	.proc_read      = seq_read,
	.proc_lseek    = seq_lseek,
	.proc_release   = single_release,
};

static int top_package_on_lcore_open(struct inode *inode, struct file *file)
{
	struct seq_file *m;
	int ret = single_open(file, package_runtime_show, NULL);

	if (!ret) {
		m = file->private_data;
		m->private = &top_package_uid[TOP_ON_LCORE];
	}
	return ret;
}

static const struct proc_ops package_top_lcore_fops = {
	.proc_open      = top_package_on_lcore_open,
	.proc_read      = seq_read,
	.proc_lseek    = seq_lseek,
	.proc_release   = single_release,
};

static int top_package_open(struct inode *inode, struct file *file)
{
	struct seq_file *m;
	int ret = single_open(file, package_runtime_show, NULL);

	if (!ret) {
		m = file->private_data;
		m->private = &top_package_uid[TOP_ALL];
	}
	return ret;
}

static const struct proc_ops package_top_fops = {
	.proc_open      = top_package_open,
	.proc_read      = seq_read,
	.proc_lseek    = seq_lseek,
	.proc_release   = single_release,
};

static int package_trace_stat(struct seq_file *m, void *v)
{
	seq_printf(m, "traced uid  is %d\n", runtime_traced_uid);
	seq_printf(m, "traced max uid is %d\n", *((int *) get_uid_max_value()));
	return 0;
}

static int package_tracestat_open(struct inode *inode, struct file *file)
{
	return single_open(file, package_trace_stat, NULL);
}

static const struct proc_ops package_tracestat_fops = {
	.proc_open      = package_tracestat_open,
	.proc_read      = seq_read,
	.proc_lseek    = seq_lseek,
	.proc_release   = single_release,
};

static void set_traced_window(int window_idx)
{
	struct user_struct *user;
	struct mi_user_struct *mi_user;
	struct package_runtime_info *user_pkg;
	struct task_struct *tsk, *ptsk;
	struct mi_task_struct *mi_task;
	struct package_runtime_info *task_pkg;

	int curr_runtime_items = *((int *) get_curr_runtime_items());
	int uid_max_value = *((int *) get_uid_max_value());
	kuid_t uid;
	int bit;

	if (window_idx < 0 || window_idx >= HISTORY_ITMES)
		window_idx = (curr_runtime_items + 2)%HISTORY_ITMES;
	else
		window_idx = (HISTORY_ITMES + curr_runtime_items - window_idx)
			% HISTORY_ITMES;

	if (develop_mode)
		window_idx = HISTORY_ITMES;

	for_each_set_bit(bit, package_uid_bit,
		MIN(uid_max_value + 1, TRACE_UID_MAX - 1)) {
		uid.val = bit;
		user = find_user(uid);
		if (user) {
			mi_user = get_mi_user_struct(user);
			if (!mi_user) {
				printk("mi user struct is null\n");
				continue;
			}

			user_pkg = &mi_user->pkg;
			user_pkg->sup_cluster_runtime[HISTORY_ITMES + 1]
				= user_pkg->sup_cluster_runtime[window_idx];
			user_pkg->big_cluster_2_runtime[HISTORY_ITMES + 1]
				= user_pkg->big_cluster_2_runtime[window_idx];
			user_pkg->big_cluster_1_runtime[HISTORY_ITMES + 1]
				= user_pkg->big_cluster_1_runtime[window_idx];
			user_pkg->little_cluster_runtime[HISTORY_ITMES + 1]
				= user_pkg->little_cluster_runtime[window_idx];
			free_uid(user);
		} else {
			mi_user = get_mi_user_struct(user_zero);
			user_pkg = &mi_user->pkg;
			user_pkg->sup_cluster_runtime[HISTORY_ITMES + 1]
				= user_pkg->sup_cluster_runtime[window_idx];
			user_pkg->big_cluster_2_runtime[HISTORY_ITMES + 1]
				= user_pkg->big_cluster_2_runtime[window_idx];
			user_pkg->big_cluster_1_runtime[HISTORY_ITMES + 1]
				= user_pkg->big_cluster_1_runtime[window_idx];
			user_pkg->little_cluster_runtime[HISTORY_ITMES + 1]
				= user_pkg->little_cluster_runtime[window_idx];
		}

		if (refcount_read(&user->__count) == 1) {
			clear_bit(user->uid.val, package_uid_bit);
			free_uid(user);
		}
	}
	package_runtime_info[HISTORY_ITMES+1].update_time
		= get_jiffies_64();

	rcu_read_lock();
	for_each_process(ptsk) {
		for_each_thread(ptsk, tsk) {
			mi_task = get_mi_task_struct(tsk);
			if (!mi_task)
				continue;

			task_pkg = &mi_task->pkg;
			task_pkg->sup_cluster_runtime[HISTORY_ITMES + 1]
				= task_pkg->sup_cluster_runtime[window_idx];
			task_pkg->big_cluster_2_runtime[HISTORY_ITMES + 1]
				= task_pkg->big_cluster_2_runtime[window_idx];
			task_pkg->big_cluster_1_runtime[HISTORY_ITMES + 1]
				= task_pkg->big_cluster_1_runtime[window_idx];
			task_pkg->little_cluster_runtime[HISTORY_ITMES + 1]
				= task_pkg->little_cluster_runtime[window_idx];
		}
	}
	rcu_read_unlock();
}

static int reset_traced_window_show(struct seq_file *m, void *v)
{
	set_traced_window(traced_window);
	seq_printf(m, "reset traced window show success!\n");
	return 0;
}

static int package_reset_traced_window(struct inode *inode, struct file *file)
{
	return single_open(file, reset_traced_window_show, NULL);
}


static const struct proc_ops package_reset_tracedwindow_fops = {
	.proc_open      = package_reset_traced_window,
	.proc_read      = seq_read,
	.proc_lseek    = seq_lseek,
	.proc_release   = single_release,
};

static int traced_window_show(struct seq_file *m, void *v)
{
	seq_printf(m, "traced window is last %d\n", traced_window);
	return 0;
}

static int package_open_traced_window(struct inode *inode, struct file *file)
{
	return single_open(file, traced_window_show, NULL);
}

static ssize_t traced_window_write(struct file *filp, const char __user *buf,
		size_t count, loff_t *f_ops)
{
	int window_idx = 0;
	unsigned char buffer[32] = {0};

	if (copy_from_user(buffer, buf, (count > 32 ? 32 : count)))
		return count;

	window_idx = simple_strtol(buffer, NULL, 10);
	traced_window = window_idx;

	printk(KERN_ERR "traced window %d\n", window_idx);

	return count;
}

static const struct proc_ops package_tracedwindow_fops = {
	.proc_open      = package_open_traced_window,
	.proc_read      = seq_read,
	.proc_write     = traced_window_write,
	.proc_lseek    = seq_lseek,
	.proc_release   = single_release,
};

static int window_size_show(struct seq_file *m, void *v)
{
	seq_printf(m, "window size is %d\n", *((int *) get_runtime_window_size()));
	return 0;
}

static int package_open_window_size(struct inode *inode, struct file *file)
{
	return single_open(file, window_size_show, NULL);
}

static const struct proc_ops package_windowsize_fops = {
	.proc_open      = package_open_window_size,
	.proc_read      = seq_read,
	.proc_lseek    = seq_lseek,
	.proc_release   = single_release,
};

static int develop_mode_show(struct seq_file *m, void *v)
{
	seq_printf(m, "develop mode %s\n", develop_mode ? "open" : "close");
	return 0;
}

static int develop_mode_open(struct inode *inode, struct file *file)
{
	return single_open(file, develop_mode_show, NULL);
}

static ssize_t develop_mode_set(struct file *filp, const char __user *buf,
		size_t count, loff_t *f_ops)
{
	unsigned char buffer[32] = {0};
	int value = 0;
	if (copy_from_user(buffer, buf, (count > 32 ? 32 : count)))
		return count;

	value = simple_strtol(buffer, NULL, 10);
	develop_mode = value;
	return count;
}

static const struct proc_ops develop_mode_fops = {
	.proc_open      = develop_mode_open,
	.proc_read      = seq_read,
	.proc_write     = develop_mode_set,
	.proc_lseek    = seq_lseek,
	.proc_release   = single_release,
};

static int pause_mode_show(struct seq_file *m, void *v)
{
	seq_printf(m, "pause mode %s\n", pause_mode ? "yes" : "no");
	return 0;
}

static int pause_mode_open(struct inode *inode, struct file *file)
{
	return single_open(file, pause_mode_show, NULL);
}

static ssize_t pause_mode_set(struct file *filp, const char __user *buf,
		size_t count, loff_t *f_ops)
{
	unsigned char buffer[32] = {0};
	int value = 0;
	if (copy_from_user(buffer, buf, (count > 32 ? 32 : count)))
		return count;

	value = simple_strtol(buffer, NULL, 10);
	pause_mode = value;
	return count;
}

static const struct proc_ops pause_mode_fops = {
	.proc_open      = pause_mode_open,
	.proc_read      = seq_read,
	.proc_write     = pause_mode_set,
	.proc_lseek    = seq_lseek,
	.proc_release   = single_release,
};

void create_runtime_proc(void)
{
	pause_mode = 0;
	user_zero = (struct user_struct *)get_user_zero();
	package_rootdir = proc_mkdir("package", NULL);
	if (!package_rootdir)
		return;

	/*pkg runtime info in pkg dir */
	package_dir = proc_mkdir("pkg", package_rootdir);
	if (!package_dir)
		return;

	package_showall_entry =
		proc_create("show_all", 0664,
		package_dir, &package_show_all_fops);
	package_top_bcore_entry =
		proc_create("top_package_on_b2core", 0664,
		package_dir, &package_top_b2core_fops);
	package_top_bcore_entry =
		proc_create("top_package_on_b1core", 0664,
		package_dir, &package_top_b1core_fops);
	package_top_lcore_entry =
		proc_create("top_package_on_lcore", 0664,
		package_dir, &package_top_lcore_fops);
	package_top_entry =
		proc_create("top_package", 0664,
		package_dir, &package_top_fops);
	package_trace_entry =
		proc_create("show_traced_package", 0666,
		package_dir, &package_trace_fops);
	package_compact_entry =
		proc_create("show_32B_compact", 0666,
		package_dir, &package_compact_fops);
	/*pkg runtime stat*/
	stat_dir = proc_mkdir("stat", package_rootdir);
	if (!stat_dir)
		return;

	package_tracestat_entry =
		proc_create("show_tracestat", 0664,
		stat_dir, &package_tracestat_fops);
	package_trace_window =
		proc_create("show_traced_window", 0664,
		stat_dir, &package_tracedwindow_fops);
	package_window_size_entry =
		proc_create("show_windowsize", 0664,
		stat_dir, &package_windowsize_fops);
	package_develop_mode_entry =
		proc_create("develop_mode", 0666,
		stat_dir, &develop_mode_fops);

	package_resettraced_window =
		proc_create("reset_traced_window", 0664,
		stat_dir, &package_reset_tracedwindow_fops);

	package_pause_mode_entry =
		proc_create("pause_mode", 0666,
		stat_dir, &pause_mode_fops);
	package_runtime_info = get_package_runtime_info();

}

void delete_runtimeproc(void)
{
	if (!package_rootdir)
		return;

	if (!package_dir)
		goto remove_rootdir;

	if (package_showall_entry)
		proc_remove(package_showall_entry);
	if (package_tracestat_entry)
		proc_remove(package_tracestat_entry);
	if (package_top_bcore_entry)
		proc_remove(package_top_bcore_entry);
	if (package_top_lcore_entry)
		proc_remove(package_top_lcore_entry);
	if (package_top_entry)
		proc_remove(package_top_entry);
	if (package_compact_entry)
		proc_remove(package_compact_entry);
	proc_remove(package_dir);

	if (!stat_dir)
		return;

	if (package_trace_entry)
		proc_remove(package_trace_entry);
	if (package_trace_window)
		proc_remove(package_trace_window);
	if (package_window_size_entry)
		proc_remove(package_window_size_entry);
	if (package_develop_mode_entry)
		proc_remove(package_develop_mode_entry);
	if (package_runtime_entry)
		proc_remove(package_runtime_entry);
	if (package_pause_mode_entry)
		proc_remove(package_pause_mode_entry);
	if (package_resettraced_window)
		proc_remove(package_resettraced_window);
	proc_remove(stat_dir);

remove_rootdir:
	proc_remove(package_rootdir);
}
// END Performance_TurboSched
