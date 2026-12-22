// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2021, Linaro Limited.
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 * Description: tee memory monitor file
 * Modify time: 2025-07-15
 * Author: Security-TEEOS
 */

#define pr_fmt(fmt) "[" KBUILD_MODNAME "][%s:%d]" fmt, __func__, __LINE__

#include <linux/errno.h>
#include <linux/io.h>
#include <linux/scatterlist.h>
#include <linux/sched.h>
#include <linux/slab.h>
#include <linux/string.h>
#include <linux/types.h>
#include <linux/notifier.h>

#include "mitee_secmem_notifier.h"


static BLOCKING_NOTIFIER_HEAD(g_mitee_secmem_notifier_chain);

/*
 * mitee_secmem_register_notifier - Register a notifier for secure memory events
 * @nb: Pointer to notifier block to be registered
 * Returns 0 on success, -ENOMEM if allocation fails
 */
int mitee_secmem_register_notifier(struct notifier_block *nb)
{
	int ret = blocking_notifier_chain_register(&g_mitee_secmem_notifier_chain, nb);

	if (ret)
		pr_err("Notifier registration failed: %d\n", ret);
	return ret;
}
EXPORT_SYMBOL_GPL(mitee_secmem_register_notifier);

int mitee_secmem_unregister_notifier(struct notifier_block *nb)
{
	return blocking_notifier_chain_unregister(
		&g_mitee_secmem_notifier_chain, nb);
}
EXPORT_SYMBOL_GPL(mitee_secmem_unregister_notifier);

int mitee_secmem_notifiers_call_chain(unsigned long val, void *v)
{
	return blocking_notifier_call_chain(&g_mitee_secmem_notifier_chain,
		val, v);
}
EXPORT_SYMBOL_GPL(mitee_secmem_notifiers_call_chain);
