// SPDX-License-Identifier: GPL-2.0

#define pr_fmt(fmt)	"[xr_mem]:%s:%d " fmt, __func__, __LINE__

#include <linux/init.h>
#include <linux/module.h>
#include <linux/version.h>

#if IS_ENABLED(CONFIG_XRING_HUGEPAGE)
#include "hugepage/xring_hugepage.h"
#endif
#if IS_ENABLED(CONFIG_XRING_LMK)
#include "lowmemorykiller/xring_lmk.h"
#endif
#if IS_ENABLED(CONFIG_XRING_MM_ABORD)
#include "abord_mm_opt/xr_mm_abord.h"
#endif
#if IS_ENABLED(CONFIG_XRING_KSHRINK_SLABD)
#include "kshrink_slabd/xr_kshrink_slabd.h"
#endif
#if IS_ENABLED(CONFIG_XRING_FAULT_AHEAD)
#include "fault_ahead/fault_ahead.h"
#endif

static int __init xr_mem_stage2_init(void)
{
	int ret = 0;

#if IS_ENABLED(CONFIG_XRING_HUGEPAGE)
	ret = xrhp_init();
	if (ret) {
		pr_err("xrhp_init failed!\n");
		return -1;
	}
#endif

#if IS_ENABLED(CONFIG_XRING_LMK)
	ret = lowmem_init();
	if (ret) {
		pr_err("lowmem_init failed!\n");
		return -1;
	}
#endif

#if IS_ENABLED(CONFIG_XRING_MM_ABORD)
	ret = abort_mm_opt_init();
	if (ret) {
		pr_err("meminfo failed!\n");
		return -1;
	}
#endif

#if IS_ENABLED(CONFIG_XRING_KSHRINK_SLABD)
	ret = shrink_slabd_init();
	if (ret) {
		pr_err("shrink_slabd_init failed!\n");
		return -1;
	}
#endif

#if IS_ENABLED(CONFIG_XRING_FAULT_AHEAD)
	ret = fault_ahead_init();
	if (ret) {
		pr_err("fault_ahead init failed!\n");
		return -1;
	}
#endif

	return ret;
}

static void __exit xr_mem_stage2_exit(void)
{
#if IS_ENABLED(CONFIG_XRING_HUGEPAGE)
	xrhp_exit();
#endif
#if IS_ENABLED(CONFIG_XRING_LMK)
	lowmem_exit();
#endif
#if IS_ENABLED(CONFIG_XRING_MM_ABORD)
	abort_mm_opt_exit();
#endif
#if IS_ENABLED(CONFIG_XRING_KSHRINK_SLABD)
	shrink_slabd_exit();
#endif
#if IS_ENABLED(CONFIG_XRING_FAULT_AHEAD)
	fault_ahead_exit();
#endif
}

MODULE_SOFTDEP("pre: xr_mem_s1");
MODULE_SOFTDEP("pre: xr_zram");
MODULE_SOFTDEP("pre: xr_qi");

module_init(xr_mem_stage2_init);
module_exit(xr_mem_stage2_exit);

MODULE_AUTHOR("X-Ring technologies Inc");
MODULE_DESCRIPTION("X-Ring Memory Driver Stage2");
MODULE_LICENSE("GPL v2");
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
MODULE_IMPORT_NS("MINIDUMP");
#else
MODULE_IMPORT_NS(MINIDUMP);
#endif
