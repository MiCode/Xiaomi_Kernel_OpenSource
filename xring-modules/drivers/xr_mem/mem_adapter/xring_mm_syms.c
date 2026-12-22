// SPDX-License-Identifier: GPL-2.0

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/kprobes.h>
#include <linux/kallsyms.h>
#include <linux/version.h>

#include <soc/xring/xring_mem_adapter.h>

#include "xring_mem_adapter.h"

static struct kprobe kp = {
	.symbol_name = "kallsyms_lookup_name"
};

typedef unsigned long (*kallsyms_lookup_name_t)(const char *name);
static kallsyms_lookup_name_t mm_kallsyms_lookup;

void *init_mm_ptr;
EXPORT_SYMBOL(init_mm_ptr);
void *iterate_supers_ptr;
EXPORT_SYMBOL(iterate_supers_ptr);
void *drop_slab_ptr;
EXPORT_SYMBOL(drop_slab_ptr);
void *try_to_free_pages_ptr;
EXPORT_SYMBOL(try_to_free_pages_ptr);
void *try_to_compact_pages_ptr;
EXPORT_SYMBOL(try_to_compact_pages_ptr);
void *__show_mem_ptr;
EXPORT_SYMBOL(__show_mem_ptr);
void *slab_caches_ptr;
EXPORT_SYMBOL(slab_caches_ptr);
void *slab_mutex_ptr;
EXPORT_SYMBOL(slab_mutex_ptr);
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
void *mthp_stats_ptr;
EXPORT_SYMBOL(mthp_stats_ptr);
#endif

static int handler_pre(struct kprobe *p, struct pt_regs *regs)
{
	return 0;
}

int __init mm_syms_init(void)
{
	int ret;

	kp.pre_handler = handler_pre;

	ret = register_kprobe(&kp);
	if (ret < 0) {
		pr_err("register_kprobe failed: %d\n", ret);
		return ret;
	}

	mm_kallsyms_lookup = (kallsyms_lookup_name_t)kp.addr;
	xrmem_debug("kallsyms_lookup_name addr: %lx\n", (unsigned long)mm_kallsyms_lookup);

	unregister_kprobe(&kp);

	init_mm_ptr = (void *)mm_kallsyms_lookup("init_mm");
	if (!init_mm_ptr) {
		pr_err("Failed to find init_mm symbol\n");
		return -EINVAL;
	}

	iterate_supers_ptr = (void *)mm_kallsyms_lookup("iterate_supers");
	if (!iterate_supers_ptr) {
		pr_err("Failed to find iterate_supers symbol\n");
		return -EINVAL;
	}

	drop_slab_ptr = (void *)mm_kallsyms_lookup("drop_slab");
	if (!drop_slab_ptr) {
		pr_err("Failed to find drop_slab symbol\n");
		return -EINVAL;
	}

	try_to_free_pages_ptr = (void *)mm_kallsyms_lookup("try_to_free_pages");
	if (!try_to_free_pages_ptr) {
		pr_err("Failed to find try_to_free_pages symbol\n");
		return -EINVAL;
	}

	try_to_compact_pages_ptr = (void *)mm_kallsyms_lookup("try_to_compact_pages");
	if (!try_to_compact_pages_ptr) {
		pr_err("Failed to find try_to_compact_pages symbol\n");
		return -EINVAL;
	}

	__show_mem_ptr = (void *)mm_kallsyms_lookup("__show_mem");
	if (!__show_mem_ptr) {
		pr_err("Failed to find __show_mem symbol\n");
		return -EINVAL;
	}

	slab_caches_ptr = (void *)mm_kallsyms_lookup("slab_caches");
	if (!slab_caches_ptr) {
		pr_err("Failed to find slab_caches symbol\n");
		return -EINVAL;
	}

	slab_mutex_ptr = (void *)mm_kallsyms_lookup("slab_mutex");
	if (!slab_mutex_ptr) {
		pr_err("Failed to find slab_mutex symbol\n");
		return -EINVAL;
	}

#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
	mthp_stats_ptr = (void *)mm_kallsyms_lookup("mthp_stats");
	if (!mthp_stats_ptr) {
		pr_err("Failed to find mthp_stats symbol\n");
		return -EINVAL;
	}
#endif

	xrmem_debug("init_mm found at: %lx\n", (unsigned long)init_mm_ptr);
	xrmem_debug("iterate_supers found at: %lx\n", (unsigned long)iterate_supers_ptr);
	xrmem_debug("drop_slab found at: %lx\n", (unsigned long)drop_slab_ptr);
	xrmem_debug("try_to_free_pages found at: %lx\n", (unsigned long)try_to_free_pages_ptr);
	xrmem_debug("try_to_compact_pages found at: %lx\n", (unsigned long)try_to_compact_pages_ptr);
	xrmem_debug("__show_mem found at: %lx\n", (unsigned long)__show_mem_ptr);
	xrmem_debug("slab_caches found at: %lx\n", (unsigned long)slab_caches_ptr);
	xrmem_debug("slab_mutex found at: %lx\n", (unsigned long)slab_mutex_ptr);
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
	xrmem_debug("mthp_stats found at: %lx\n", (unsigned long)mthp_stats_ptr);
#endif

	return 0;
}

void __exit mm_symbs_exit(void)
{
}
