// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 * Description: PKVM LIB EL1 module
 * Create time: 2025-11-12
 */
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/version.h>
#include <asm/kvm_asm.h>
#include <asm/kvm_pkvm_module.h>

#include "pkvm_lib_host.h"

#ifndef MODULE
BUILD_BUG("pKVM lib must be compiled as a module");
#endif

int kvm_nvhe_sym(pkvm_lib_hyp_init)(const struct pkvm_module_ops *ops);

static int __init pkvm_lib_init(void)
{
	int ret;

#if (KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE)
	unsigned long token = 0UL;

	ret = pkvm_load_el2_module(kvm_nvhe_sym(pkvm_lib_hyp_init), &token);
#else
	ret = pkvm_load_el2_module(kvm_nvhe_sym(pkvm_lib_hyp_init));
#endif
	if (ret < 0) {
		pr_err("fail to load EL2 pKVM lib module: %d\n", ret);
		return ret;
	}

	pr_info("pkvm_lib init done\n");
	return 0;
}

module_init(pkvm_lib_init);

static void  __exit pkvm_lib_exit(void)
{
	pr_info("pKVM lib exit\n");
}

module_exit(pkvm_lib_exit);

MODULE_DESCRIPTION("Xring pKVM lib Driver");
MODULE_LICENSE("GPL");
