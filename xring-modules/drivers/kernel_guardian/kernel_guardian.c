// SPDX-License-Identifier: GPL-2.0
/*
 * kernel_guardian.ko - hot cacheline lock via SLC PARTID sticky
 *
 * SLC sticky + periodic prefetch keeps hot kernel/module cachelines resident,
 * plus MPAM L3/SLC resource isolation for critical tasks.
 *
 * Common path: PRFM pldl3keep hot CL into L3, periodic prefetch kthread
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/kthread.h>
#include <linux/sched.h>
#include <linux/delay.h>
#include <linux/slab.h>
#include <linux/fs.h>
#include <linux/namei.h>
#include <linux/cred.h>
#include <linux/vmalloc.h>
#include <linux/debugfs.h>
#include <linux/seq_file.h>
#include <linux/mm.h>
#include <linux/sizes.h>
#include <linux/io.h>
#include <linux/string.h>
#include <linux/cpu.h>
#include "kernel_guardian.h"

/* Best-effort SLC config call: warn (don't abort) on failure */
#define SLC_TRY(call) do {					\
	int _r = (call);					\
	if (_r)							\
		pr_warn("%s failed: %d\n", #call, _r);		\
} while (0)

#undef pr_fmt
#define pr_fmt(fmt) "kernel_guardian: " fmt

/* Binary file magic */
#define KHOT_MAGIC		0x4B484F54	/* "KHOT" */
#define MHOT_MAGIC		0x4D484F54	/* "MHOT" */

/* Limits and sizes */
#define MAX_HOT_LINES		65536
#define CACHE_LINE_BYTES	64
#define PREFETCH_BATCH_SIZE	32
#define DEFAULT_PREFETCH_MS	0	/* 0 = prefetch once (default) */

/* Buffer lengths */
#define SYSFS_PATH_LEN		128
#define SYSFS_VAL_LEN		32
#define MOD_NAME_LEN		64
#define SEC_NAME_LEN		32

/* Default parameters */
#define DEFAULT_CPU_FIRST	0	/* prefetch kthread affinity range */
#define DEFAULT_CPU_LAST	7
#define DEFAULT_PARTID		7
#define DEFAULT_SLC_PARTID	23
#define DEFAULT_SLC_QUOTA	2048	/* KB, = 2MB */
#define MAX_PARTID_NUM		8

/* Critical-task PARTIDs excluded from non-critical L3/SLC restriction */
#define PARTID_FOREGROUND	2	/* P2 foreground */
#define PARTID_SF_DISPLAY	3	/* P3 SF/HWC */
#define DSE_PARTID_GAME		6	/* P6 top-app */
#define DSE_PARTID_GUARDIAN	7	/* P7 guardian */

/* MPAM resource-isolation tunables */
#define SLC_PARTID_BASE		16	/* CPU PARTID n -> SLC PARTID (16+n) */
#define MAX_SLC_PARTID		31	/* SLC PARTID space is 0-31 */
#define CPU_TO_SLC_PARTID(p)	(SLC_PARTID_BASE + (p))
#define L3_CMIN_FOREGROUND	0x400	/* P2 guaranteed L3 capacity */
#define L3_CMIN_SF_DISPLAY	0x800	/* P3 guaranteed L3 capacity */
#define L3_CMAX_NONCRIT		0x200	/* non-critical max L3 occupation */
#define MCM_PRIO_HIGHEST	2	/* highest MCM cache priority */
#define SLC_QUOTA_NONCRIT_KB	2048	/* non-critical SLC cap (2MB) */


/* Sysfs base paths */
#define DSU_MSC_PATH	"/sys/devices/platform/dd010000.dsu_msc"
#define CPU_MPAM_PATH	"/sys/devices/system/cpu/mpam"

/* ---------- module parameters ---------- */

static char *config = "/vendor/etc/kernel_hot.bin";
module_param(config, charp, 0444);
MODULE_PARM_DESC(config, "Path to kernel_hot.bin (KHOT format)");

static char *mod_config = "";
module_param(mod_config, charp, 0444);
MODULE_PARM_DESC(mod_config, "Path to module_hot.bin (MHOT v5 format)");

static unsigned long text_addr;
module_param(text_addr, ulong, 0444);
MODULE_PARM_DESC(text_addr, "_text address from /proc/kallsyms");

static unsigned long etext_addr;
module_param(etext_addr, ulong, 0444);
MODULE_PARM_DESC(etext_addr, "__end_rodata address from /proc/kallsyms");

static int cpu_first = DEFAULT_CPU_FIRST;
module_param(cpu_first, int, 0444);
MODULE_PARM_DESC(cpu_first, "First CPU of prefetch kthread affinity range (default 0)");

static int cpu_last = DEFAULT_CPU_LAST;
module_param(cpu_last, int, 0444);
MODULE_PARM_DESC(cpu_last, "Last CPU of prefetch kthread affinity range (default 7)");

static int mpam_partid = DEFAULT_PARTID;
module_param(mpam_partid, int, 0444);
MODULE_PARM_DESC(mpam_partid, "CPU MPAM PARTID");

static int slc_partid = DEFAULT_SLC_PARTID;
module_param(slc_partid, int, 0444);
MODULE_PARM_DESC(slc_partid, "SLC PARTID for sticky lock");

static int slc_quota = DEFAULT_SLC_QUOTA;
module_param(slc_quota, int, 0644);
MODULE_PARM_DESC(slc_quota, "SLC quota in KB (default 2048 = 2MB)");


static int prefetch_interval_ms = DEFAULT_PREFETCH_MS;
module_param(prefetch_interval_ms, int, 0644);
MODULE_PARM_DESC(prefetch_interval_ms, "Prefetch: <0=off, 0=once (default), >0=periodic ms");

/* ---------- binary config structures ---------- */

struct khot_header {
	u32 magic;
	u32 version;
	u32 count;
	u32 flags;
} __packed;

struct mhot_header {
	u32 magic;
	u32 version;
	u32 entry_count;
	u32 strtab_off;
} __packed;

struct mhot_entry {
	u32 str_off;
	u32 page_offset;
	u32 count;
} __packed;

/* ---------- non-cacheable array allocation ---------- */

static void **alloc_nc_array(u32 count)
{
	struct page **pages;
	void **arr;
	u32 nr_pages, i;
	unsigned long size = count * sizeof(void *);

	nr_pages = DIV_ROUND_UP(size, PAGE_SIZE);
	pages = kmalloc_array(nr_pages, sizeof(struct page *), GFP_KERNEL);
	if (!pages)
		return NULL;

	for (i = 0; i < nr_pages; i++) {
		pages[i] = alloc_page(GFP_KERNEL);
		if (!pages[i])
			goto free_pages;
	}

	arr = vmap(pages, nr_pages, VM_MAP, pgprot_writecombine(PAGE_KERNEL));
	if (!arr)
		goto free_pages;

	kfree(pages);
	memset(arr, 0, nr_pages * PAGE_SIZE);
	return arr;

free_pages:
	/* i indexes the failed (or nr_pages) slot; i-- frees only the
	 * successfully-allocated pages [0, i), never the failed pages[i].
	 */
	while (i--)
		__free_page(pages[i]);
	kfree(pages);
	return NULL;
}

static void free_nc_array(void **arr, u32 count)
{
	struct page *page;
	unsigned long addr;
	u32 nr_pages, i;

	if (!arr)
		return;

	nr_pages = DIV_ROUND_UP(count * sizeof(void *), PAGE_SIZE);
	/* Save page references before vunmap */
	for (i = 0; i < nr_pages; i++) {
		addr = (unsigned long)arr + i * PAGE_SIZE;
		page = vmalloc_to_page((void *)addr);
		if (page)
			__free_page(page);
	}
	vunmap(arr);
}

/* ---------- runtime state ---------- */

static void **hot_vas;
static u32 hot_count;
static u32 hot_alloc_count;	/* alloc size for free_nc_array */
static void **mod_hot_vas;
static u32 mod_hot_count;
static u32 mod_alloc_count;	/* alloc size for free_nc_array */
static struct task_struct *guardian_task;
static struct dentry *dbgfs_dir;
static u32 prefetch_done_rounds;

/* ---------- file open helper ---------- */

/*
 * filp_open() is exported by GKI only under the filesystem-internal namespace
 * ("ANDROID_GKI_VFS_internal_..._am_NOT_a_driver") and is therefore not part
 * of the vendor KMI: vendor modules fail modpost ("filp_open undefined") in
 * the user/precompile build. kern_path() + kernel_file_open() + path_put()
 * are plain EXPORT_SYMBOL_GPL (no namespace) and are present in the vendor
 * KMI, so use them to open files/sysfs nodes by path instead. The returned
 * file is closed with filp_close(), exactly like a filp_open() result.
 *
 * Note: the target path must already exist (kern_path resolves it); this is
 * always true for our config blobs and the sysfs nodes we poke.
 */
static struct file *kg_file_open(const char *name, int flags)
{
	struct path path;
	struct file *fp;
	int ret;

	ret = kern_path(name, LOOKUP_FOLLOW, &path);
	if (ret)
		return ERR_PTR(ret);

	fp = kernel_file_open(&path, flags, current_cred());
	path_put(&path);
	return fp;
}

/* ---------- sysfs helpers ---------- */

static void sysfs_write(const char *path, const char *val)
{
	struct file *fp;
	loff_t pos = 0;
	size_t len = strlen(val);
	ssize_t ret;

	fp = kg_file_open(path, O_WRONLY);
	if (IS_ERR(fp)) {
		pr_warn("cannot open %s: %ld\n", path, PTR_ERR(fp));
		return;
	}
	ret = kernel_write(fp, val, len, &pos);
	if (ret < 0 || (size_t)ret != len)
		pr_warn("write '%s' to %s failed: %zd\n", val, path, ret);
	filp_close(fp, NULL);
}

static int sysfs_read_ulong(const char *path, unsigned long *out)
{
	struct file *fp;
	char buf[SYSFS_VAL_LEN];
	loff_t pos = 0;
	ssize_t ret;

	fp = kg_file_open(path, O_RDONLY);
	if (IS_ERR(fp))
		return PTR_ERR(fp);
	ret = kernel_read(fp, buf, sizeof(buf) - 1, &pos);
	filp_close(fp, NULL);
	if (ret <= 0)
		return -EIO;
	buf[ret] = '\0';
	return kstrtoul(buf, 0, out);
}

/* ---------- config loading ---------- */

static int load_config(const char *path)
{
	struct file *fp;
	struct khot_header hdr;
	loff_t pos = 0;
	ssize_t ret;
	u32 i, *offsets;
	unsigned long text_size = etext_addr - text_addr;

	fp = kg_file_open(path, O_RDONLY);
	if (IS_ERR(fp)) {
		pr_err("cannot open %s: %ld\n", path, PTR_ERR(fp));
		return PTR_ERR(fp);
	}

	ret = kernel_read(fp, &hdr, sizeof(hdr), &pos);
	if (ret != sizeof(hdr) || hdr.magic != KHOT_MAGIC) {
		pr_err("bad header in %s\n", path);
		filp_close(fp, NULL);
		return -EINVAL;
	}

	if (hdr.count == 0 || hdr.count > MAX_HOT_LINES) {
		pr_err("invalid count %u\n", hdr.count);
		filp_close(fp, NULL);
		return -EINVAL;
	}

	offsets = kvmalloc_array(hdr.count, sizeof(u32), GFP_KERNEL);
	hot_vas = alloc_nc_array(hdr.count);
	if (!offsets || !hot_vas) {
		kvfree(offsets);
		free_nc_array(hot_vas, hdr.count);
		hot_vas = NULL;
		filp_close(fp, NULL);
		return -ENOMEM;
	}

	ret = kernel_read(fp, offsets, hdr.count * sizeof(u32), &pos);
	filp_close(fp, NULL);

	if (ret != (ssize_t)(hdr.count * sizeof(u32))) {
		pr_err("short read in %s: %zd/%u\n", path, ret,
		       hdr.count * (u32)sizeof(u32));
		kvfree(offsets);
		free_nc_array(hot_vas, hdr.count);
		hot_vas = NULL;
		return -EIO;
	}

	/* Allocation + read succeeded: record size for free_nc_array() */
	hot_alloc_count = hdr.count;

	hot_count = 0;
	for (i = 0; i < hdr.count; i++) {
		if (offsets[i] < text_size)
			hot_vas[hot_count++] =
				(void *)(text_addr + offsets[i]);
	}

	kvfree(offsets);
	pr_info("loaded %u/%u kernel hot CL (%u KB)\n",
		hot_count, hdr.count,
		hot_count * CACHE_LINE_BYTES / SZ_1K);
	return 0;
}

static int load_mhot_config(const char *path)
{
	struct file *fp;
	struct mhot_header hdr;
	struct mhot_entry *entries = NULL;
	char *strtab = NULL;
	char mod_name[MOD_NAME_LEN];
	char sec_name[SEC_NAME_LEN];
	char spath[SYSFS_PATH_LEN];
	loff_t pos = 0;
	loff_t fsize;
	ssize_t ret;
	u32 i, resolved = 0, strtab_size;

	if (!path || !path[0])
		return 0;

	fp = kg_file_open(path, O_RDONLY);
	if (IS_ERR(fp))
		return 0;

	ret = kernel_read(fp, &hdr, sizeof(hdr), &pos);
	if (ret != sizeof(hdr) || hdr.magic != MHOT_MAGIC) {
		filp_close(fp, NULL);
		return 0;
	}

	if (hdr.entry_count == 0 || hdr.entry_count > MAX_HOT_LINES) {
		filp_close(fp, NULL);
		return 0;
	}

	entries = kvmalloc_array(hdr.entry_count, sizeof(*entries),
				 GFP_KERNEL);
	if (!entries) {
		filp_close(fp, NULL);
		return -ENOMEM;
	}

	ret = kernel_read(fp, entries,
			  hdr.entry_count * sizeof(*entries), &pos);
	if (ret != (ssize_t)(hdr.entry_count * sizeof(*entries)))
		goto err;

	fsize = i_size_read(file_inode(fp));
	if (hdr.strtab_off >= fsize) {
		pr_err("mhot: strtab_off %u >= file size %lld\n",
		       hdr.strtab_off, fsize);
		goto err;
	}
	strtab_size = fsize - hdr.strtab_off;
	strtab = kvmalloc(strtab_size + 1, GFP_KERNEL);
	if (!strtab)
		goto err;
	pos = hdr.strtab_off;
	ret = kernel_read(fp, strtab, strtab_size, &pos);
	filp_close(fp, NULL);
	fp = NULL;
	if (ret != (ssize_t)strtab_size)
		goto err;
	strtab[strtab_size] = '\0';

	mod_hot_vas = alloc_nc_array(hdr.entry_count);
	if (!mod_hot_vas)
		goto err;
	mod_alloc_count = hdr.entry_count;

	for (i = 0; i < hdr.entry_count; i++) {
		const char *label;
		u32 page_off = entries[i].page_offset;
		const char *colon;
		unsigned long base = 0;

		/* Bounds-check untrusted str_off against the string table */
		if (entries[i].str_off >= strtab_size)
			continue;
		label = &strtab[entries[i].str_off];

		colon = strchr(label, ':');
		if (colon) {
			if ((colon - label) >= sizeof(mod_name))
				continue;
			memcpy(mod_name, label, colon - label);
			mod_name[colon - label] = '\0';
			snprintf(sec_name, sizeof(sec_name),
				 ".%s", colon + 1);
		} else {
			if (strlen(label) >= sizeof(mod_name))
				continue;
			strscpy(mod_name, label, sizeof(mod_name));
			strscpy(sec_name, ".text", sizeof(sec_name));
		}

		snprintf(spath, sizeof(spath),
			 "/sys/module/%s/sections/%s",
			 mod_name, sec_name);
		if (sysfs_read_ulong(spath, &base) || !base)
			continue;
		mod_hot_vas[resolved++] =
			(void *)((base & PAGE_MASK) + page_off);
	}

	mod_hot_count = resolved;
	pr_info("loaded %u/%u module hot CL (%u KB)\n",
		resolved, hdr.entry_count,
		resolved * CACHE_LINE_BYTES / SZ_1K);
	kvfree(entries);
	kvfree(strtab);
	return 0;

err:
	if (!IS_ERR_OR_NULL(fp))
		filp_close(fp, NULL);
	kvfree(entries);
	kvfree(strtab);
	free_nc_array(mod_hot_vas, hdr.entry_count);
	mod_hot_vas = NULL;
	return -EIO;
}

/* ---------- prefetch primitive ---------- */

static inline void prefetch_cacheline_l3(const void *addr)
{
	asm volatile("prfm pldl3keep, [%0]" : : "r"(addr));
}

/* ---------- per-task PARTID binding ---------- */

static void bind_task_partid(struct task_struct *tsk)
{
	char buf[SYSFS_VAL_LEN];

	snprintf(buf, sizeof(buf), "%d %d", tsk->pid, mpam_partid);
	sysfs_write(CPU_MPAM_PATH "/mpam_partid_map_task", buf);
	pr_info("task pid=%d bound to PARTID %d\n", tsk->pid, mpam_partid);
}

/* ---------- SLC sticky configuration ---------- */

static int configure_slc_sticky(void)
{
	enum slc_partid id = (enum slc_partid)slc_partid;
	int ret;

	/* PARTID dts_enable and read/write alloc mode rely on the SLC DTS
	 * defaults (partid status="okay", read_mode/write_mode=1), so they
	 * are not configured here.
	 */
	ret = slc_enable(id);		/* un-bypass: route this PARTID into SLC */
	if (ret) {
		pr_err("SLC partid-%d enable failed: %d\n", slc_partid, ret);
		return -ENODEV;
	}

	SLC_TRY(slc_set_partid_priority(id, true));
	SLC_TRY(slc_set_partid_sticky(id, 1));
	SLC_TRY(slc_set_partid_same_replace(id, 0));
	SLC_TRY(slc_set_partid_quota_wmarks(id, (u16)slc_quota, (u16)slc_quota));

	pr_info("SLC partid-%d: sticky=1 prio=1 replace=0 quota=%d KB (%d MB) [API]\n",
		slc_partid, slc_quota, slc_quota / SZ_1K);
	return 0;
}

static void restore_slc_sticky(void)
{
	enum slc_partid id = (enum slc_partid)slc_partid;

	SLC_TRY(slc_set_partid_priority(id, false));
	SLC_TRY(slc_set_partid_sticky(id, 0));
	SLC_TRY(slc_bypass(id));		/* route this PARTID back to DDR */

	pr_info("SLC partid-%d: restored (bypass) [API]\n", slc_partid);
}

/* ---------- MPAM L3/SLC resource isolation ---------- */

/* Saved pre-isolation state for restore (indexed by CPU PARTID) */
static u32 saved_l3_cmin[MAX_PARTID_NUM];
static u32 saved_l3_prio[MAX_PARTID_NUM];	/* cache_properity */
static u32 saved_l3_cmax[MAX_PARTID_NUM];
static u32 saved_slc_quota[MAX_PARTID_NUM];	/* raw UHA quota register */

/* Read/write a dsu_msc MCM "enhance" u32 attribute for a PARTID */
static u32 l3_enh_read(int partid, const char *attr)
{
	char path[SYSFS_PATH_LEN];
	unsigned long v = 0;

	snprintf(path, sizeof(path), DSU_MSC_PATH "/p%d/enhance/%s", partid, attr);
	sysfs_read_ulong(path, &v);
	return (u32)v;
}

static void l3_enh_write(int partid, const char *attr, u32 val)
{
	char path[SYSFS_PATH_LEN];
	char s[SYSFS_VAL_LEN];

	snprintf(path, sizeof(path), DSU_MSC_PATH "/p%d/enhance/%s", partid, attr);
	snprintf(s, sizeof(s), "0x%x", val);
	sysfs_write(path, s);
}

/*
 * Protect critical PARTIDs (P2 foreground, P3 SF/HWC, P6 top-app) and
 * restrict non-critical ones (P0/P1/P4/P5). Configured at insmod,
 * independent of whether a hot-config was loaded.
 *
 * Verified config (2026-06-03):
 *   L3: P2 cmin=0x400 prio=2, P3 cmin=0x800 prio=2, P0/P1/P4/P5 cmax=0x200
 *   SLC: partid-18/19/22 prio=1, partid-16/17/20/21 quota=2048kB
 *   Result: CPI -15~20%, BE-Mem -1~3%, high-freq time -3.5%
 */
static void configure_resource_isolation(void)
{
	int p;

	/* === L3: critical P2/P3 — save current, then set cmin + prio === */
	saved_l3_cmin[PARTID_SF_DISPLAY] = l3_enh_read(PARTID_SF_DISPLAY, "cmin");
	saved_l3_prio[PARTID_SF_DISPLAY] =
		l3_enh_read(PARTID_SF_DISPLAY, "cache_properity");
	l3_enh_write(PARTID_SF_DISPLAY, "cmin", L3_CMIN_SF_DISPLAY);
	l3_enh_write(PARTID_SF_DISPLAY, "cache_properity", MCM_PRIO_HIGHEST);

	saved_l3_cmin[PARTID_FOREGROUND] = l3_enh_read(PARTID_FOREGROUND, "cmin");
	saved_l3_prio[PARTID_FOREGROUND] =
		l3_enh_read(PARTID_FOREGROUND, "cache_properity");
	l3_enh_write(PARTID_FOREGROUND, "cmin", L3_CMIN_FOREGROUND);
	l3_enh_write(PARTID_FOREGROUND, "cache_properity", MCM_PRIO_HIGHEST);

	/*
	 * SLC: critical P2/P3/P6 get high prio. NOTE: SLC prio has no
	 * getter (prio sysfs is write-only), so the original value cannot
	 * be saved; restore() best-effort resets it to low.
	 */
	SLC_TRY(slc_set_partid_priority(CPU_TO_SLC_PARTID(PARTID_FOREGROUND), true));
	SLC_TRY(slc_set_partid_priority(CPU_TO_SLC_PARTID(PARTID_SF_DISPLAY), true));
	SLC_TRY(slc_set_partid_priority(CPU_TO_SLC_PARTID(DSE_PARTID_GAME), true));

	/* === Non-critical (P0/P1/P4/P5): save then restrict cmax + quota === */
	for (p = 0; p < MAX_PARTID_NUM; p++) {
		if (p == PARTID_FOREGROUND || p == PARTID_SF_DISPLAY ||
		    p == DSE_PARTID_GAME || p == DSE_PARTID_GUARDIAN)
			continue;
		saved_l3_cmax[p] = l3_enh_read(p, "cmax");
		l3_enh_write(p, "cmax", L3_CMAX_NONCRIT);
		saved_slc_quota[p] =
			slc_get_partid_quota_wmarks(CPU_TO_SLC_PARTID(p));
		SLC_TRY(slc_set_partid_quota_wmarks(CPU_TO_SLC_PARTID(p),
						    SLC_QUOTA_NONCRIT_KB,
						    SLC_QUOTA_NONCRIT_KB));
	}

	pr_info("resource isolate: L3 P2/P3 cmin+prio2, non-critical cmax + SLC quota limited\n");
}

static void restore_resource_isolation(void)
{
	int p;

	/* L3: restore P2/P3 cmin + priority to saved values */
	l3_enh_write(PARTID_SF_DISPLAY, "cmin", saved_l3_cmin[PARTID_SF_DISPLAY]);
	l3_enh_write(PARTID_SF_DISPLAY, "cache_properity",
		     saved_l3_prio[PARTID_SF_DISPLAY]);
	l3_enh_write(PARTID_FOREGROUND, "cmin", saved_l3_cmin[PARTID_FOREGROUND]);
	l3_enh_write(PARTID_FOREGROUND, "cache_properity",
		     saved_l3_prio[PARTID_FOREGROUND]);

	/* SLC prio: no getter to save original -> best-effort reset to low */
	SLC_TRY(slc_set_partid_priority(CPU_TO_SLC_PARTID(PARTID_FOREGROUND), false));
	SLC_TRY(slc_set_partid_priority(CPU_TO_SLC_PARTID(PARTID_SF_DISPLAY), false));
	SLC_TRY(slc_set_partid_priority(CPU_TO_SLC_PARTID(DSE_PARTID_GAME), false));

	/* Non-critical: restore L3 cmax + SLC quota to saved values */
	for (p = 0; p < MAX_PARTID_NUM; p++) {
		u32 q;
		u16 lo, hi;

		if (p == PARTID_FOREGROUND || p == PARTID_SF_DISPLAY ||
		    p == DSE_PARTID_GAME || p == DSE_PARTID_GUARDIAN)
			continue;
		l3_enh_write(p, "cmax", saved_l3_cmax[p]);
		/* unpack saved quota reg: (low/4) | (high/4)<<16, in 4KB units */
		q = saved_slc_quota[p];
		lo = (q & 0xffff) * 4;
		hi = ((q >> 16) & 0xffff) * 4;
		SLC_TRY(slc_set_partid_quota_wmarks(CPU_TO_SLC_PARTID(p), lo, hi));
	}

	pr_info("resource isolate: restored saved values\n");
}

/* ---------- periodic prefetch kthread ---------- */

static void do_prefetch_round(void)
{
	u32 i, batch;

	batch = 0;
	for (i = 0; i < hot_count; i++) {
		prefetch_cacheline_l3(hot_vas[i]);
		if (++batch >= PREFETCH_BATCH_SIZE) {
			asm volatile("dsb ish" ::: "memory");
			batch = 0;
		}
	}
	asm volatile("dsb ish" ::: "memory");

	batch = 0;
	for (i = 0; i < mod_hot_count; i++) {
		prefetch_cacheline_l3(mod_hot_vas[i]);
		if (++batch >= PREFETCH_BATCH_SIZE) {
			asm volatile("dsb ish" ::: "memory");
			batch = 0;
		}
	}
	asm volatile("dsb ish" ::: "memory");

	prefetch_done_rounds++;
}

static int prefetch_loop_fn(void *data)
{
	bind_task_partid(current);

	pr_info("prefetch start: %u+%u CL, interval=%dms cpu=%d\n",
		hot_count, mod_hot_count,
		prefetch_interval_ms, smp_processor_id());

	/* Always seed at least once (SLC sticky then pins the lines) */
	do_prefetch_round();

	/* interval_ms > 0: periodically refresh; otherwise idle until rmmod */
	set_current_state(TASK_INTERRUPTIBLE);
	while (!kthread_should_stop()) {
		if (prefetch_interval_ms > 0) {
			schedule_timeout(msecs_to_jiffies(prefetch_interval_ms));
			if (!kthread_should_stop())
				do_prefetch_round();
		} else {
			schedule();
		}
		set_current_state(TASK_INTERRUPTIBLE);
	}
	set_current_state(TASK_RUNNING);

	pr_info("prefetch: stopped after %u rounds\n", prefetch_done_rounds);
	return 0;
}

/* ---------- debugfs ---------- */

static int stats_show(struct seq_file *s, void *unused)
{
	seq_printf(s, "cpu_range:     %d-%d (PARTID %d)\n",
		   cpu_first, cpu_last, mpam_partid);
	seq_printf(s, "kernel_cl:     %u (%u KB)\n",
		   hot_count, hot_count * CACHE_LINE_BYTES / SZ_1K);
	seq_printf(s, "module_cl:     %u (%u KB)\n",
		   mod_hot_count,
		   mod_hot_count * CACHE_LINE_BYTES / SZ_1K);
	seq_printf(s, "interval_ms:   %d\n", prefetch_interval_ms);
	seq_printf(s, "total_rounds:  %u\n", prefetch_done_rounds);

	seq_printf(s, "slc_partid:    %d\n", slc_partid);
	seq_printf(s, "slc_quota:     %d KB (%d MB)\n",
		   slc_quota,
		   slc_quota / SZ_1K);
	return 0;
}
DEFINE_SHOW_ATTRIBUTE(stats);

static void debugfs_init(void)
{
	dbgfs_dir = debugfs_create_dir("kernel_guardian", NULL);
	debugfs_create_file("stats", 0444, dbgfs_dir, NULL, &stats_fops);
}

static void debugfs_cleanup(void)
{
	debugfs_remove_recursive(dbgfs_dir);
}

/* ---------- module init / exit ---------- */

static int __init guardian_init(void)
{
	int ret;

	pr_info("init: cpu=[%d-%d] partid=%d slc_partid=%d\n",
		cpu_first, cpu_last, mpam_partid, slc_partid);

	if (!text_addr || !etext_addr || etext_addr <= text_addr) {
		pr_err("invalid text_addr/etext_addr\n");
		return -EINVAL;
	}

	/* Required params: reject invalid */
	if (cpu_first < 0 || cpu_last >= nr_cpu_ids || cpu_first > cpu_last) {
		pr_err("invalid cpu range [%d,%d]\n", cpu_first, cpu_last);
		return -EINVAL;
	}
	if (mpam_partid < 0 || mpam_partid >= MAX_PARTID_NUM) {
		pr_err("invalid mpam_partid %d (0-%d)\n",
		       mpam_partid, MAX_PARTID_NUM - 1);
		return -EINVAL;
	}
	if (slc_partid < 0 || slc_partid > MAX_SLC_PARTID) {
		pr_err("invalid slc_partid %d (0-%d)\n",
		       slc_partid, MAX_SLC_PARTID);
		return -EINVAL;
	}

	/* Tunables: clamp to safe range instead of failing */
	if (slc_quota <= 0) {
		pr_warn("slc_quota %d invalid, using %d\n",
			slc_quota, DEFAULT_SLC_QUOTA);
		slc_quota = DEFAULT_SLC_QUOTA;
	}
	/* prefetch_interval_ms: <0 disabled, 0 once, >0 periodic — all valid */

	/* Load hot config (optional: skip prefetch if not provided) */
	ret = load_config(config);
	if (ret) {
		pr_info("config not loaded (%d), prefetch disabled\n", ret);
		/* Continue without prefetch — resource isolation still applies */
	}

	if (!ret && mod_config && mod_config[0])
		load_mhot_config(mod_config);

	/* SLC sticky lock only if config was loaded successfully */
	if (!ret) {
		ret = configure_slc_sticky();
		if (ret) {
			free_nc_array(hot_vas, hot_alloc_count);
			free_nc_array(mod_hot_vas, mod_alloc_count);
			hot_vas = NULL;
			mod_hot_vas = NULL;
			return ret;
		}
	}

	/* Resource isolation (always, independent of hot-config) */
	configure_resource_isolation();

	debugfs_init();

	/* Prefetch kthread only if enabled (interval >= 0) and we have lines */
	if (prefetch_interval_ms >= 0 && (hot_count || mod_hot_count)) {
		guardian_task = kthread_create(prefetch_loop_fn, NULL,
					      "guardian_slc");
		if (IS_ERR(guardian_task)) {
			pr_err("cannot create kthread: %ld\n",
			       PTR_ERR(guardian_task));
			guardian_task = NULL;
		} else {
			struct cpumask mask;
			int c;

			cpumask_clear(&mask);
			for (c = cpu_first; c <= cpu_last; c++)
				if (cpu_online(c))
					cpumask_set_cpu(c, &mask);

			if (cpumask_empty(&mask))
				pr_warn("no online cpu in [%d,%d], default affinity\n",
					cpu_first, cpu_last);
			else
				kthread_bind_mask(guardian_task, &mask);
			wake_up_process(guardian_task);
		}
	} else {
		pr_info("prefetch disabled (interval=%d, hot=%u+%u)\n",
			prefetch_interval_ms, hot_count, mod_hot_count);
	}

	pr_info("active: slc, %u+%u CL (%u KB)\n",
		hot_count, mod_hot_count,
		(hot_count + mod_hot_count) * CACHE_LINE_BYTES / SZ_1K);
	return 0;
}

static void __exit guardian_exit(void)
{
	/* Quiesce the prefetch kthread first so nothing touches the hot
	 * arrays or SLC/L3 config during teardown.
	 */
	if (guardian_task) {
		kthread_stop(guardian_task);
		guardian_task = NULL;
	}

	debugfs_cleanup();

	/* Undo hardware config only after the worker has stopped */
	restore_resource_isolation();
	restore_slc_sticky();

	free_nc_array(hot_vas, hot_alloc_count);
	hot_vas = NULL;
	free_nc_array(mod_hot_vas, mod_alloc_count);
	mod_hot_vas = NULL;
	pr_info("unloaded\n");
}

module_init(guardian_init);
module_exit(guardian_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Xiaomi Kernel Team");
MODULE_DESCRIPTION("Hot CL lock via L3 MPAM or SLC sticky for DDR BW optimization");
