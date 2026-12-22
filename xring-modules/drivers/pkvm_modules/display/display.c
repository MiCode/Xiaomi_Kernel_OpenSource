// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 * Description: pKVM host display driver
 * Modify time: 2025-11-13
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/version.h>
#include <asm/kvm_pkvm_module.h>
#include "display.h"

int g_hvc_num;
int kvm_nvhe_sym(display_hyp_init)(const struct pkvm_module_ops *ops);
void kvm_nvhe_sym(display_driver_hyp_hvc)(struct user_pt_regs *regs);

int get_display_driver_hvc(void)
{
	return g_hvc_num;
}
EXPORT_SYMBOL(get_display_driver_hvc);

static int __init xring_pkvm_display_init(void)
{
	int ret;

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	unsigned long pkvm_module_token = 0UL;

	ret = pkvm_load_el2_module(kvm_nvhe_sym(display_hyp_init),
			&pkvm_module_token);
#else
	ret = pkvm_load_el2_module(kvm_nvhe_sym(display_hyp_init));
#endif
	if (ret < 0) {
		pr_err("fail to load EL2 DISPLAY module: %d\n", ret);
		return ret;
	}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	ret = pkvm_register_el2_mod_call(kvm_nvhe_sym(display_driver_hyp_hvc), pkvm_module_token);
#else
	ret = pkvm_register_el2_mod_call(kvm_nvhe_sym(display_driver_hyp_hvc));
#endif
	if (ret < 0) {
		g_hvc_num = 0;
		pr_err("fail to register HVC: %d\n", ret);
		return ret;
	}
	g_hvc_num = ret;

	return 0;
}

static void  __exit xring_pkvm_display_exit(void)
{
	pr_info("pKVM DISPLAY exit\n");
}

module_init(xring_pkvm_display_init);
module_exit(xring_pkvm_display_exit);

MODULE_DESCRIPTION("Xring DISPLAY Driver");
MODULE_LICENSE("GPL");
