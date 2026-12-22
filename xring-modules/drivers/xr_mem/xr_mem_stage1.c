// SPDX-License-Identifier: GPL-2.0

#define pr_fmt(fmt)	"[xr_mem]:%s:%d " fmt, __func__, __LINE__

#include <linux/init.h>
#include <linux/module.h>
#include <linux/version.h>

#if IS_ENABLED(CONFIG_XRING_MEM_ADAPTER)
#include "mem_adapter/xring_mem_adapter.h"
#endif
#if IS_ENABLED(CONFIG_XRING_DMABUF_HEAPS)
#include "heaps/xring_heaps.h"
#endif
#if IS_ENABLED(CONFIG_XRING_MEMINFO)
#include "meminfo/meminfo.h"
#endif
#if IS_ENABLED(CONFIG_XRING_MEMTRACK)
#include "memtrack/memory_track.h"
#endif
#if IS_ENABLED(CONFIG_XRING_MM_EVENT)
#include "mm_event/mm_event.h"
#endif

static int __init xr_mem_stage1_init(void)
{
	int ret = 0;

#if IS_ENABLED(CONFIG_XRING_MEM_ADAPTER)
	ret = xr_mem_adapter_init();
	if (ret) {
		pr_err("xr_mem_adapter_init failed!\n");
		return -1;
	}
#endif

#if IS_ENABLED(CONFIG_XRING_DMABUF_HEAPS)
	ret = xring_heap_init();
	if (ret) {
		pr_err("xring_heap_init failed!\n");
		return -1;
	}
#endif

#if IS_ENABLED(CONFIG_XRING_MEMINFO)
	ret = xr_meminfo_init();
	if (ret) {
		pr_err("xr_meminfo_init failed!\n");
		return -1;
	}
#endif

#if IS_ENABLED(CONFIG_XRING_MEMTRACK)
	ret = xr_memtrack_init();
	if (ret) {
		pr_err("xr_memtrack_init failed!\n");
		return -1;
	}
#endif

#if IS_ENABLED(CONFIG_XRING_MM_EVENT)
	ret = mm_event_init();
	if (ret) {
		pr_err("mm_event_init failed!\n");
		return -1;
	}
#endif

	return ret;
}

static void __exit xr_mem_stage1_exit(void)
{
#if IS_ENABLED(CONFIG_XRING_MEM_ADAPTER)
	xr_mem_adapter_exit();
#endif

#if IS_ENABLED(CONFIG_XRING_DMABUF_HEAPS)
	xring_heap_exit();
#endif

#if IS_ENABLED(CONFIG_XRING_MEMINFO)
	xr_meminfo_exit();
#endif

#if IS_ENABLED(CONFIG_XRING_MEMTRACK)
	xr_memtrack_exit();
#endif

#if IS_ENABLED(CONFIG_XRING_MM_EVENT)
	mm_event_exit();
#endif
}

MODULE_SOFTDEP("pre: xring_smmu");
MODULE_SOFTDEP("pre: mitee");
MODULE_SOFTDEP("pre: miev");

module_init(xr_mem_stage1_init);
module_exit(xr_mem_stage1_exit);

MODULE_AUTHOR("X-Ring technologies Inc");
MODULE_DESCRIPTION("X-Ring Memory Driver Stage1");
MODULE_LICENSE("GPL v2");
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
MODULE_IMPORT_NS("MINIDUMP");
#else
MODULE_IMPORT_NS(MINIDUMP);
#endif
