// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/types.h>
#include <linux/mm.h>
#include <linux/vmstat.h>
#include <linux/mmzone.h>
#include <linux/printk.h>
#include <linux/sched.h>
#include <linux/sched/signal.h>
#include <linux/freezer.h>
#include <linux/oom.h>
#include <linux/notifier.h>
#include <linux/vmalloc.h>
#include <linux/ratelimit.h>
#include <linux/version.h>
#include <linux/module.h>
#include <linux/swap.h>
#include <linux/stackdepot.h>
#include <linux/slab.h>
#include <linux/kstrtox.h>
#include <linux/string.h>
#include <linux/shmem_fs.h>
#include <trace/hooks/mm.h>

#include <soc/xring/xr_dmabuf_helper.h>
#include "soc/xring/xring_mem_adapter.h"
#include "meminfo.h"
#include "../mm/slab.h"
#include "../drivers/staging/android/ashmem.h"
#include "../mem_adapter/xring_meminfo_notify_lmkd.h"

#define TMPFS_PATH_LEN		64
// Keep ashmem_area synchronized with the content of the ashmem.c
#define ASHMEM_NAME_PREFIX "dev/ashmem/"
#define ASHMEM_NAME_PREFIX_LEN (sizeof(ASHMEM_NAME_PREFIX) - 1)
#define ASHMEM_FULL_NAME_LEN (ASHMEM_NAME_LEN + ASHMEM_NAME_PREFIX_LEN)

struct ashmem_area {
	char name[ASHMEM_FULL_NAME_LEN];
	struct list_head unpinned_list;
	struct file *file;
	size_t size;
	unsigned long prot_mask;
};

static DEFINE_MUTEX(xr_meminfo_mutex);
static DECLARE_WAIT_QUEUE_HEAD(xr_meminfo_show_wait);
static BLOCKING_NOTIFIER_HEAD(xr_lowmem_notify_list);
static bool meminfo_verbose;
static enum meminfo_source meminfo_where;
static unsigned int swap_warning_factor = 1;
static unsigned int shmem_warning_factor = 8;
static unsigned int task_tmpfs_bytes_threshhold = 0x20000000;
static unsigned int task_swap_pages_threshhold = 60000;
static unsigned int task_pages_threshhold = 60000;
static unsigned int oom_show_alltask;
static struct task_struct *xr_meminfo_show_thread;
static char *const meminfo_source_text[] = {
	"FROM_OOM",
	"FROM_DMAHEAP",
	"FROM_SHRINKER",
	"FROM_KERNEL",
	"FROM_USER",
	"MEMINFO_SOURCE_MAX",
};

typedef void (*show_mem_func)(unsigned int flags, nodemask_t *nodemask, int max_zone_idx);
static void xr_show_mem(void)
{
	show_mem_func show_mem_symbol = (show_mem_func)__show_mem_ptr;

	show_mem_symbol(0, NULL, MAX_NR_ZONES - 1);
}

int register_xr_lowmem_notifier(struct notifier_block *nb)
{
	return blocking_notifier_chain_register(&xr_lowmem_notify_list, nb);
}
EXPORT_SYMBOL(register_xr_lowmem_notifier);

int unregister_xr_lowmem_notifier(struct notifier_block *nb)
{
	return blocking_notifier_chain_unregister(&xr_lowmem_notify_list, nb);
}
EXPORT_SYMBOL(unregister_xr_lowmem_notifier);

void show_dmabuf(void)
{
	show_dmabuf_detail();
}

void show_extra(enum meminfo_source where)
{
	unsigned long total, free, process_total, pagetables, zsmalloc, shmem, free_cma;
	unsigned long sreclaimable, sunreclaim, vmalloc;

	total = K((unsigned long)atomic_long_read(&_totalram_pages));
	free = K(global_zone_page_state(NR_FREE_PAGES));
	process_total = K(global_node_page_state(NR_ACTIVE_ANON) +
					global_node_page_state(NR_INACTIVE_ANON) +
					global_node_page_state(NR_ACTIVE_FILE) +
					global_node_page_state(NR_INACTIVE_FILE));
	pagetables = K(global_node_page_state(NR_PAGETABLE) +
					global_node_page_state(NR_SECONDARY_PAGETABLE));
	zsmalloc = K(global_zone_page_state(NR_ZSPAGES));
	shmem = K(global_node_page_state(NR_SHMEM));
	free_cma = K(global_zone_page_state(NR_FREE_CMA_PAGES));
	sreclaimable = K(global_node_page_state_pages(NR_SLAB_RECLAIMABLE_B));
	sunreclaim = K(global_node_page_state_pages(NR_SLAB_UNRECLAIMABLE_B));
	vmalloc = K(vmalloc_nr_pages());

	xrmeminfo_info("Xring-meminfo extra:[%s:%s]",
		current->comm,
		meminfo_source_text[where]);
	xrmeminfo_info("[total:%lukB] [free:%lukB] [tasks(anon+file):%lukB] [pagetables:%lukB] [zsmalloc:%lukB]\n",
		total,
		free,
		process_total,
		pagetables,
		zsmalloc);
	xrmeminfo_info("[shmem:%lukB] [free_cma:%lukB]\n",
		shmem,
		free_cma);
	xrmeminfo_info("[slab:%lukB] [slab-unr:%lukB] [vmalloc:%lukB] [skb:%dkB]\n",
		sreclaimable + sunreclaim,
		sunreclaim,
		vmalloc,
		0);
	xrmeminfo_info("[gpu:lookdown GPU memory info]\n");
	show_dmabuf();
	blocking_notifier_call_chain(&xr_lowmem_notify_list, 0, NULL);
}

#if KERNEL_VERSION(6, 12, 0) > LINUX_VERSION_CODE
static int build_path(char *buffer, int size, struct dentry *dentry)
{
	int len = 0;
	struct dentry *entry = dentry;
	int name_len = 0;

	if (size <= 0)
		return 0;

	// Traverse the dentry hierarchy to build the path
	while (entry) {
		name_len = strlen(entry->d_name.name);
		if (len + name_len + 1 > size)
			break;
		memcpy(buffer + len, entry->d_name.name, name_len);
		len += name_len;

		if (entry == entry->d_parent)
			break;
		entry = entry->d_parent;
		if (len >= size - 1)
			break;
		buffer[len++] = '/';
	}

	if (len < size)
		buffer[len] = '\0';
	else
		buffer[size - 1] = '\0';

	return len;
}

static bool is_tmpfs_file(struct file *f)
{
	return f && f->f_inode && f->f_inode->i_sb && f->f_inode->i_sb->s_magic == TMPFS_MAGIC;
}

static size_t each_tmpfs_file_not_show(const void *data, struct file *f, unsigned int fd)
{
	struct ashmem_area *asma = NULL;

	if (is_ashmem_file(f)) {
		asma = (struct ashmem_area *)f->private_data;
		return asma ? asma->size : 0;
	}

	if (is_tmpfs_file(f))
		return f->f_inode->i_size;

	return 0;
}

static size_t each_tmpfs_file(const void *data, struct file *f, unsigned int fd)
{
	const struct task_struct *task = data;
	struct shmem_inode_info *info = NULL;
	struct ashmem_area *asma = NULL;
	struct file *real_file = f;
	char tmpfs_path[TMPFS_PATH_LEN] = {0};

	if (!is_tmpfs_file(f))
		return 0;

	// ashmem is a special tmpfs file
	if (is_ashmem_file(f)) {
		asma = (struct ashmem_area *)f->private_data;
		real_file = asma->file;
	}

	if (!real_file || !real_file->f_inode)
		return 0;

	info = SHMEM_I(real_file->f_inode);
	if (real_file->f_inode->i_size > 0 || info->swapped > 0) {
		build_path(tmpfs_path, sizeof(tmpfs_path), real_file->f_path.dentry);
		xrmeminfo_info("%16s %8d %8u %32s %8llukB swap:%lukB ino:%lu\n",
			task->comm, task->pid, fd, tmpfs_path,
			real_file->f_inode->i_size >> 10,
			K(info->swapped),
			real_file->f_inode->i_ino);
	}

	return info->swapped;
}

static void show_tmpfs_file(void)
{
	struct task_struct *task = NULL;
	size_t tmpfs_file_size;
	size_t tmpfs_swapped;
	size_t tasks_tmpfs_file_size_total = 0;
	size_t tasks_tmpfs_swapped_total = 0;
	struct sysinfo i;

	xrmeminfo_info("Detail tmpfs process info is below:\n");
	xrmeminfo_info("        taskname      pid       fd %32s       size swap   ino\n", "name");

	rcu_read_lock();
	for_each_process(task) {
		if (task->flags & PF_KTHREAD)
			continue;
		task_lock(task);

		tmpfs_file_size = xr_iterate_fd(task->files, 0, each_tmpfs_file_not_show, (void *)task);
		tasks_tmpfs_file_size_total += tmpfs_file_size;

		if (tmpfs_file_size > task_tmpfs_bytes_threshhold) {
			tmpfs_swapped = xr_iterate_fd(task->files, 0, each_tmpfs_file, (void *)task);
			tasks_tmpfs_swapped_total += tmpfs_swapped;
			xrmeminfo_info("%16s %8d %8u %32s %8lukB %4s:%lukB\n",
				task->comm, task->pid, 0, "tmpfs TOTAL", tmpfs_file_size >> 10,
				"swap", K(tmpfs_swapped));
		} else if (tmpfs_file_size * shmem_warning_factor > task_tmpfs_bytes_threshhold)
			xrmeminfo_info("%16s %8d %8u %32s %8lukB\n",
				task->comm, task->pid, 0, "tmpfs TOTAL", tmpfs_file_size >> 10);

		task_unlock(task);
	}
	rcu_read_unlock();

	si_swapinfo(&i);
	xrmeminfo_info("swapUsed: %lukB tmpfs_file TOTAL:%lukB tmpfs_swapped TOTAL :%lukB\n",
		K(i.totalswap - i.freeswap),
		tasks_tmpfs_file_size_total >> 10, K(tasks_tmpfs_swapped_total));
}
#else
static inline void show_tmpfs_file(void) { }
#endif

static unsigned long xr_dump_slab(void)
{
	struct kmem_cache *s;
	struct slabinfo sinfo;
	struct list_head *xr_slab_caches = (struct list_head*)slab_caches_ptr;
	struct mutex *xr_slab_mutex = (struct mutex*)slab_mutex_ptr;
	unsigned long total_size = 0;

	xrmeminfo_info("Unreclaimable slab info:\n");
	xrmeminfo_info("Name                      Used          Total\n");

	if (!mutex_trylock(xr_slab_mutex)) {
		pr_warn("excessive unreclaimable slab but cannot dump stats\n");
		return 0;
	}
	list_for_each_entry(s, xr_slab_caches, list) {
		if (s->flags & SLAB_RECLAIM_ACCOUNT)
			continue;

		get_slabinfo(s, &sinfo);

		if (sinfo.num_objs > 0) {
			xrmeminfo_info("%-32s %10luKB %10luKB\n", s->name,
				(sinfo.active_objs * s->size) / 1024,
				(sinfo.num_objs * s->size) / 1024);
			total_size += sinfo.num_objs * s->size;
		}
	}
	mutex_unlock(xr_slab_mutex);
	xrmeminfo_info("TOTAL               %10luKB\n", total_size / 1024);
	return total_size;
}


static struct task_struct *__find_lock_task_mm(struct task_struct *p)
{
	struct task_struct *t;

	rcu_read_lock();

	for_each_thread(p, t) {
		task_lock(t);
		if (likely(t->mm))
			goto found;
		task_unlock(t);
	}
	t = NULL;
found:
	rcu_read_unlock();

	return t;
}

void show_tasks(bool verbose)
{
	struct task_struct *p;
	struct task_struct *task = NULL;
	unsigned long task_mm_rss;
	unsigned long task_mm_swap;
	short task_oom_score_adj;
	char task_state = 0;
	char frozen_mark = ' ';
	unsigned long total_swap_rss = 0;
	unsigned long total, shmem;
	struct sysinfo i;

	xrmeminfo_info("Tasks state (memory values in pages):\n");
	xrmeminfo_info("[  pid  ]   uid  tgid       vm      rss     pgt_byte     swap   adj state frozen name\n");

	rcu_read_lock();
	for_each_process(p) {
		task = __find_lock_task_mm(p);
		if (!task)
			continue;

		task_oom_score_adj = task->signal->oom_score_adj;
		task_mm_rss = get_mm_rss(task->mm);
		task_mm_swap = get_mm_counter(task->mm, MM_SWAPENTS);
		total_swap_rss += task_mm_swap;

		if (!verbose && task_mm_rss < task_pages_threshhold && task_mm_swap < task_swap_pages_threshhold) {
			task_unlock(task);
			continue;
		}

		task_mm_swap = get_mm_counter(task->mm, MM_SWAPENTS);
		task_state = task_state_to_char(task);
		frozen_mark = (READ_ONCE(p->__state) & TASK_FROZEN) ? '*' : '-';

		xrmeminfo_info("[%7d] %5d %5d %8lu %8luKB %8ld %8luKB %5d %c %c %s\n",
				task->pid, from_kuid(&init_user_ns, task_uid(task)),
				task->tgid, task->mm->total_vm, task_mm_rss * 4,
				mm_pgtables_bytes(task->mm), task_mm_swap * 4,
				task_oom_score_adj, task_state, frozen_mark, task->comm);
		task_unlock(task);
	}
	rcu_read_unlock();

	si_swapinfo(&i);
	xrmeminfo_info("swapUsed: %lukB TOTAL swapRss :%lukB\n",
		K(i.totalswap - i.freeswap), K(total_swap_rss));
	total = (unsigned long)atomic_long_read(&_totalram_pages);
	shmem = global_node_page_state(NR_SHMEM);
	if (((i.totalswap - i.freeswap) >= swap_warning_factor * total_swap_rss / 2) ||
		shmem * shmem_warning_factor > total)
		show_tmpfs_file();
}

static void try_notify_lmkd(void)
{
	unsigned int notify = GPU_MASK;

	if (xr_should_dump_unreclaim_slab())
		notify |= SLAB_MASK;
	if (xr_should_dump_vmalloc())
		notify |= VMALLOC_MASK;
	lmkd_notify(notify);
}

static void xr_meminfo_show_core(bool verbose, enum meminfo_source where)
{
	if (where != FROM_OOM) { // OOM do this synchronously
		xr_show_mem();
		show_extra(where);
	}
	if (xr_should_dump_unreclaim_slab())
		xr_dump_slab();
	show_tasks(verbose);
	if (where <= FROM_KERNEL)
		try_notify_lmkd();
}

static int xr_meminfo_show_func(void *p)
{
	DEFINE_WAIT(wait);
	bool verbose;
	enum meminfo_source where;

	while (!kthread_should_stop()) {
		prepare_to_wait(&xr_meminfo_show_wait, &wait, TASK_INTERRUPTIBLE);
		schedule();
		finish_wait(&xr_meminfo_show_wait, &wait);

		mutex_lock(&xr_meminfo_mutex);
		verbose = meminfo_verbose;
		where = meminfo_where;
		mutex_unlock(&xr_meminfo_mutex);

		xr_meminfo_show_core(verbose, where);
	}
	return 0;
}

int xr_meminfo_create_thread(void)
{
	xr_meminfo_show_thread = kthread_run(xr_meminfo_show_func, NULL, "xr_meminfo");
	if (IS_ERR(xr_meminfo_show_thread)) {
		xrmeminfo_err("create xr_meminfo_show_thread failed\n");
		return -EINVAL;
	}
	return 0;
}

void xr_meminfo_destroy_thread(void)
{
	if (xr_meminfo_show_thread) {
		kthread_stop(xr_meminfo_show_thread);
		xr_meminfo_show_thread = NULL;
	}
}

void xr_meminfo_show(bool verbose, enum meminfo_source where)
{
	static DEFINE_RATELIMIT_STATE(brief_meminfo_ratelimit, 600 * HZ, 1);
	static DEFINE_RATELIMIT_STATE(detail_meminfo_ratelimit, 600 * HZ, 1);

	if (fatal_signal_pending(current))
		return;

	/* only the kernel's printout is limited here. */
	/* from_kernel == false means this log request comes from user. */
	if (where <= FROM_KERNEL && !verbose && !__ratelimit(&brief_meminfo_ratelimit))
		return;
	if (where <= FROM_KERNEL && verbose && !__ratelimit(&detail_meminfo_ratelimit))
		return;

	mutex_lock(&xr_meminfo_mutex);
	meminfo_verbose = verbose;
	meminfo_where = where;
	mutex_unlock(&xr_meminfo_mutex);
	wake_up(&xr_meminfo_show_wait);
}
EXPORT_SYMBOL(xr_meminfo_show);

static int meminfo_oom_notify(struct notifier_block *nb,
					   unsigned long action, void *data)
{
	static DEFINE_RATELIMIT_STATE(notify_lmkd_ratelimit, 30 * HZ, 1);

	xr_show_mem();
	show_extra(FROM_OOM);

	if (__ratelimit(&notify_lmkd_ratelimit)) {
		/* no need to print dmabuf/task/lmkd every time an OOM occurs */
		mutex_lock(&xr_meminfo_mutex);
		meminfo_verbose = oom_show_alltask;
		meminfo_where = FROM_OOM;
		mutex_unlock(&xr_meminfo_mutex);
		wake_up(&xr_meminfo_show_wait);
	}
	return 0;
}

void xr_meminfo_show_manual_trigger(void)
{
	/* FROM_USER is not limited but wont notify lmkd, so do it later */
	xr_meminfo_show(true, FROM_USER);
	try_notify_lmkd();
}

struct notifier_block meminfo_oom_nb = {
	.notifier_call = meminfo_oom_notify,
};

int xr_process_show_meminfo(void *arg)
{
	struct xr_meminfo_args xma;

	if (copy_from_user(&xma, (void __user *)arg, sizeof(struct xr_meminfo_args))) {
		xrmeminfo_err("copy_from_user failed\n");
		return -EFAULT;
	}
	xr_meminfo_show(xma.verbose, FROM_USER);
	return 0;
}

int xr_process_show_kill(void *arg)
{
	struct xr_meminfo_args xma;

	if (copy_from_user(&xma, (void __user *)arg, sizeof(struct xr_meminfo_args))) {
		xrmeminfo_err("copy_from_user failed\n");
		return -EFAULT;
	}
	if (xma.pid)
		xrmeminfo_info("Kill '%s' (%d), uid %d, oom_score_adj %d reason %d to free %lldkB rss, %lldkB swap;\n",
			xma.taskname, xma.pid, xma.uid, xma.oomadj, xma.kill_reason, xma.rss_kb, xma.swap_kb);
	return 0;
}

static inline void print_assist(char *str, size_t length)
{
	int i;
	char *ptr = str;

	for (i = 0; i < length && ptr < (str + length); i++) {
		if (str[i] == ';') {
			str[i] = '\0';
			xrmeminfo_info("%s\n", ptr);
			ptr = str + i + 1;
		}
	}
	if (ptr < (str + length))
		xrmeminfo_info("%s\n", ptr);
}

int xr_process_transmit(void *arg)
{
	struct xr_meminfo_write_buf write_buf;
	char *buf = NULL;
	int ret = 0;

	if (copy_from_user(&write_buf, (void __user *)arg, sizeof(struct xr_meminfo_write_buf))) {
		xrmeminfo_err("copy from user failed\n");
		return -EFAULT;
	}
	if (write_buf.len == 0 || write_buf.len >= TRANSMIT_MAX_LEN) {
		xrmeminfo_err("len %u is invalid\n", write_buf.len);
		return -EFAULT;
	}

	buf = kzalloc(write_buf.len, GFP_KERNEL);
	if (!buf)
		return -ENOMEM;
	if (copy_from_user(buf, (void __user *)(arg + sizeof(write_buf)), write_buf.len)) {
		xrmeminfo_err("copy from user failed\n");
		kfree(buf);
		return -EFAULT;
	}
	buf[write_buf.len - 1] = '\0';
	print_assist(buf, write_buf.len);
	kfree(buf);
	return ret;
}

static int pfn_cb(const char *val, const struct kernel_param *kp)
{
	char local_buf[64];
	int ret;
	int i;
	long target_pfn;
	long target_pfn_len;

	if (!val)
		return -EINVAL;

	if (strlen(val) >= sizeof(local_buf)) {
		xrmeminfo_err("input too long\n");
		return -EINVAL;
	}

	memcpy(local_buf, val, strlen(val) + 1);

	ret = sscanf(local_buf, "%ld %ld", &target_pfn, &target_pfn_len);
	if (ret != 2) {
		xrmeminfo_err("invalid input\n");
		return -EINVAL;
	}

	pr_warn("page_virt: 0x%lx PFN_PHYS: 0x%lx page_struct_phy:0x%lx\n",
		(uintptr_t)pfn_to_page(0), (unsigned long)PFN_PHYS(0), (unsigned long)virt_to_phys(pfn_to_page(0)));

	for (i = 0; i < target_pfn_len; i++)
		dump_page(pfn_to_page(target_pfn + i), "see");

	return 0;
}

static const struct kernel_param_ops pfn_param_ops = {
	.set = pfn_cb,
};

module_param(swap_warning_factor, uint, 0644);
module_param(shmem_warning_factor, uint, 0644);
module_param(task_swap_pages_threshhold, uint, 0644);
module_param(task_tmpfs_bytes_threshhold, uint, 0644);
module_param(task_pages_threshhold, uint, 0644);
module_param(oom_show_alltask, uint, 0644);
module_param_cb(pfn_dump, &pfn_param_ops, NULL, 0644);
