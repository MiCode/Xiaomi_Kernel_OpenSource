/* SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Copyright (C) 2025 XiaoMi, Inc.
 * Description: pkvm shmem  head file
 * Create time: 2025-12-4
 */
#ifndef __PKVM__LIB_SHMEM_H__
#define __PKVM__LIB_SHMEM_H__

#include <linux/types.h>
#include <dt-bindings/xring/platform-specific/memory_layout.h>

/* TEE PKVM SHMEM - 16KB */
#define XR_PKVM_SHMEM_BASE_HIGH     0x0
#define XR_PKVM_SHMEM_BASE_LOW      0x22ef0000
#define XR_PKVM_SHMEM_BASE          0x22ef0000

_Static_assert(IS_ALIGNED(XR_PKVM_SHMEM_BASE, SZ_16K),
"XR_PKVM_SHMEM_BASE_LOW must be 16K aligned");

s32 pkvm_shmem_get_info(u64 *shmem_va, u64 *size);

#endif
