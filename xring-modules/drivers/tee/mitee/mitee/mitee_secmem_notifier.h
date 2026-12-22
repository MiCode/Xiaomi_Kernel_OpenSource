/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 * Description: tee memory monitor Kernel CA header file
 * Modify time: 2025-07-11
 * Author: Security-TEEOS
 */

#ifndef MITEE_SECMEM_NOTIFIER_H
#define MITEE_SECMEM_NOTIFIER_H

int mitee_secmem_register_notifier(struct notifier_block *nb);
int mitee_secmem_unregister_notifier(struct notifier_block *nb);
int mitee_secmem_notifiers_call_chain(unsigned long val, void *v);
#endif
