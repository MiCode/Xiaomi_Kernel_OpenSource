/* SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Copyright (C) 2025 XiaoMi, Inc.
 *
 * pKVM lib Interface
 */
#ifndef __PKVM_LIB_HOST_H__
#define __PKVM_LIB_HOST_H__

#include <linux/types.h>

s32 kvm_nvhe_sym(pkvm_shmem_get_info)(u64 *addr, u64 *size);
EXPORT_SYMBOL(kvm_nvhe_sym(pkvm_shmem_get_info));
s32 kvm_nvhe_sym(xr_hwlock_trylock)(u16 lockid);
EXPORT_SYMBOL(kvm_nvhe_sym(xr_hwlock_trylock));
s32 kvm_nvhe_sym(xr_hwlock_unlock)(u16 lockid);
EXPORT_SYMBOL(kvm_nvhe_sym(xr_hwlock_unlock));

s32 kvm_nvhe_sym(hyp_prints)(const char *s);
EXPORT_SYMBOL(kvm_nvhe_sym(hyp_prints));
s32 kvm_nvhe_sym(hyp_printx64)(u64 x);
EXPORT_SYMBOL(kvm_nvhe_sym(hyp_printx64));

#endif
