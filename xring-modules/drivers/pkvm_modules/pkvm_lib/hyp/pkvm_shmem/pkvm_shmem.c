// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 *
 * Description: EL2 PKVM_LIB PKVM shared memory module
 * Create time: 2025-11-12
 */
#include <asm/kvm_hyp.h>
#include <asm/kvm_pkvm_module.h>
#include <asm/kvm_pgtable.h>
#include <pkvm_ops.h>
#include <soc/xring/pkvm_spinlock.h>
#include <linux/errno.h>
#include <linux/types.h>
#include <linux/mm.h>
#include <dt-bindings/xring/platform-specific/memory_layout.h>
#include <pkvm_shmem.h>
#include <soc/xring/pkvm_lib_shmem.h>
#include <hyp_print.h>

static struct hyp_spinlock shmem_lock = SPINLOCK_INIT;
static bool initialized;
static u64 pkvm_shmem_addr;
static u64 pkvm_shmem_size;

/*
 * Provide EL2 vendor module access the PKVM shmem info.
 * Must be initialized before use, otherwise return -ENXIO.
 * Todo: will add memory type parameter to extend share memory function
 */
s32 pkvm_shmem_get_info(u64 *shmem_va, u64 *size)
{
	if (!shmem_va || !size) {
		hyp_prints("pkvm vendor module access to pkvm shmem: invalid NULL parameter\n");
		return -EINVAL;
	}

	hyp_spin_lock(&shmem_lock);

	if (!initialized) {
		*shmem_va = 0x0ULL;
		*size = 0x0ULL;
		hyp_spin_unlock(&shmem_lock);
		return -ENXIO;
	}

	hyp_spin_unlock(&shmem_lock);
	*shmem_va = pkvm_shmem_addr;
	*size = pkvm_shmem_size;
	return 0;
}

s32 pkvm_shmem_init(void)
{
	s32 ret_val = -EINVAL;
	u64 shmem_base = XR_PKVM_SHMEM_BASE;
	u64 shmem_size = 0x10000;
	unsigned long hyp_addr;

	/*
	 * XR_PKVM_SHMEM_BASE and shmem_size are compile-time
	 * constants defined via dt-bindings. Enforce page alignment at build
	 * time so that the driver fails to compile on a misconfigured layout.
	 */
	BUILD_BUG_ON(!IS_ALIGNED(XR_PKVM_SHMEM_BASE, PAGE_SIZE));
	BUILD_BUG_ON(!IS_ALIGNED(0x10000, PAGE_SIZE));

	hyp_spin_lock(&shmem_lock);

	if (initialized) {
		ret_val = -EEXIST;
		hyp_spin_unlock(&shmem_lock);
		hyp_prints("hyp pkvm shmem base already initialized\n");
		goto out;
	}

	hyp_spin_unlock(&shmem_lock);

	ret_val = pkvm_lib_ops->create_private_mapping(shmem_base, shmem_size,
							PAGE_HYP_RO,
							&hyp_addr);
	if (ret_val) {
		ret_val = -ENOMEM;
		hyp_prints("hyp pkvm shmem init fail!\n");
		goto out;
	}

	hyp_spin_lock(&shmem_lock);
	initialized = true;
	hyp_spin_unlock(&shmem_lock);
	pkvm_shmem_addr = hyp_addr;
	pkvm_shmem_size = shmem_size;

	hyp_prints("hyp pkvm shmem init success!\n");

out:
	return ret_val;
}
