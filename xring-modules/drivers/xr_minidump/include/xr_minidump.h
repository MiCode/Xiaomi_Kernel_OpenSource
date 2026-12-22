/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 * Description: Public API for xring minidump region registration
 */

#ifndef _XR_MINIDUMP_H_
#define _XR_MINIDUMP_H_

#include <linux/types.h>

/*
 * Maximum length of region name (including null terminator).
 * Must match the internal definition in xr_minidump.c.
 */
#define XR_MINIDUMP_NAME_MAX 16

/**
 * struct xr_minidump_region - Describes a memory region for minidump
 * @name:       Region name, max 15 chars + null terminator
 * @pbase_addr: Physical base address of the region
 * @vbase_addr: Virtual base address of the region
 * @size:       Size of the region in bytes
 *
 * This structure describes a contiguous memory region that should be
 * captured during a minidump. The UEFI payload will read @size bytes
 * starting from @pbase_addr on panic.
 */
struct xr_minidump_region {
	char name[XR_MINIDUMP_NAME_MAX];
	u64 pbase_addr;
	u64 vbase_addr;
	u64 size;
};

#if IS_ENABLED(CONFIG_XRING_MINIDUMP)

/**
 * xr_minidump_register_region - Register a custom region for minidump
 * @region: Pointer to the region descriptor
 *
 * Registers a memory region to be included in the minidump. The region
 * will be written to the shared physical memory header so that UEFI
 * can dump it on panic.
 *
 * Can be called at any time after xr_minidump module initialization.
 * Typically called during driver probe or init.
 *
 * Returns 0 on success, negative error code on failure.
 */
int xr_minidump_register_region(const struct xr_minidump_region *region);

/**
 * xr_minidump_unregister_region - Unregister a previously registered region
 * @name: Name of the region to unregister
 *
 * Removes a previously registered custom region from the minidump list.
 * Only regions registered via xr_minidump_register_region() can be
 * unregistered. Built-in regions (percpu, pstore, printk, etc.) cannot
 * be removed.
 *
 * Returns 0 on success, -ENOENT if the region was not found.
 */
int xr_minidump_unregister_region(const char *name);

/**
 * xr_minidump_update_region - Update a region's physical/virtual addresses
 * @name:  Name of the region to update
 * @vaddr: New virtual base address
 * @paddr: New physical base address
 *
 * Updates the virtual and physical addresses of a registered region.
 * Useful for regions whose backing memory may change over time (e.g.,
 * vmalloc'd buffers). The region size and name remain unchanged.
 *
 * Returns 0 on success, -ENOENT if the region was not found.
 */
int xr_minidump_update_region(const char *name, u64 vaddr, u64 paddr);

#else /* !CONFIG_XRING_MINIDUMP */

static inline int xr_minidump_register_region(const struct xr_minidump_region *region)
{
	return -ENODEV;
}

static inline int xr_minidump_unregister_region(const char *name)
{
	return -ENODEV;
}

static inline int xr_minidump_update_region(const char *name, u64 vaddr, u64 paddr)
{
	return -ENODEV;
}

#endif /* CONFIG_XRING_MINIDUMP */

#endif /* _XR_MINIDUMP_H_ */
