// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 * Description: pKVM host console driver
 * Modify time: 2025-07-09
 */
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/version.h>

#include <asm/kvm_pkvm_module.h>

#ifndef MODULE
BUILD_BUG("pKVM CONSOLE must be compiled as a module");
#endif

int kvm_nvhe_sym(console_hyp_init)(const struct pkvm_module_ops *ops);

static int __init console_host_init(void)
{
	int ret;

#if (KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE)
	unsigned long token;

	ret = pkvm_load_el2_module(kvm_nvhe_sym(console_hyp_init), &token);
#else
	ret = pkvm_load_el2_module(kvm_nvhe_sym(console_hyp_init));
#endif
	if (ret)
		return ret;

	pr_notice("pKVM console driver loaded\n");

	return 0;
}
module_init(console_host_init);

MODULE_LICENSE("GPL");
