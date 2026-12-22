/* SPDX-License-Identifier: GPL-2.0 */
/*
 * DMABUF Xring cga heap
 *
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 * Copyright (C) 2011 Google, Inc.
 */

#ifndef _XRING_MEM_ADAPTER_INTERNAL_H_
#define _XRING_MEM_ADAPTER_INTERNAL_H_

#define xrmem_err(fmt, ...) \
	pr_err("[MEM_ADAPTER] %s:%d: "fmt, __func__, __LINE__, ##__VA_ARGS__)

#define xrmem_warn(fmt, ...) \
	pr_warn("[MEM_ADAPTER] %s:%d: "fmt, __func__, __LINE__, ##__VA_ARGS__)

#define xrmem_info(fmt, ...) \
	pr_info("[MEM_ADAPTER] %s:%d: "fmt, __func__, __LINE__, ##__VA_ARGS__)

#define xrmem_debug(fmt, ...) \
	pr_debug("[MEM_ADAPTER] %s:%d: "fmt, __func__, __LINE__, ##__VA_ARGS__)

#define XR_MEM_INIT_IDLE		0
#define XR_MEM_INIT_DONE		1

int __init mm_syms_init(void);
void __exit mm_symbs_exit(void);

#ifdef CONFIG_XRING_MEM_ADAPTER
int __init xr_mem_adapter_init(void);
void __exit xr_mem_adapter_exit(void);
#else
static inline int __init xr_mem_adapter_init(void) { return 0; }
static inline void __exit xr_mem_adapter_exit(void) {}
#endif
#endif
