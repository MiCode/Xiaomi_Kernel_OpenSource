// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 * Description: PKVM LIB EL2 initialization module
 * Create time: 2025-11-12
 */
#include <asm/alternative-macros.h>
#include <asm/barrier.h>
#include <asm/kvm_mmu.h>
#include <asm/kvm_pkvm_module.h>
#include <asm/io.h>

#include <pkvm_shmem.h>
#include <hyp_print.h>
#include <pkvm_hwspinlock.h>
#include <pkvm_lib_hyp.h>

const struct pkvm_module_ops *pkvm_lib_ops;

int pkvm_lib_hyp_init(const struct pkvm_module_ops *ops)
{
	s32 ret_val;

	if (!ops) {
		hyp_prints_no_hwlock("failed to get pkvm ops\n");
		return -EINVAL;
	}
	pkvm_lib_ops = (const struct pkvm_module_ops *)ops;

	/* initialize pkvm hwspinlock module */
	ret_val = pkvm_hwspinlock_init();
	if (ret_val < 0) {
		hyp_prints_no_hwlock("failed to init pkvm hwspinlcok module\n");
		return -EPERM;
	}

	/* initialize pkvm shmem module */
	ret_val = pkvm_shmem_init();
	if (ret_val < 0) {
		hyp_prints("failed to init pkvm shmem module\n");
		return -EPERM;
	}

	return 0;
}
