/* SPDX-License-Identifier: GPL-2.0-only
 *
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#ifndef _MDUMP_H_
#define _MDUMP_H_

#include "dt-bindings/xring/common/mntn/memdump.h"
#include "dt-bindings/xring/platform-specific/dfx_memory_layout.h"

#define MEMDUMP_MAX		10
#define MEMDUMP_MAX_SIZE	(2*1024*1024)
#define MEMDUMP_HEAD		0
#define MEMDUMP_ADDR_MAX	0x840000000
#define SIZE_4K			4096

int memdump_logbuf_init(void);
void memdump_logbuf_deinit(void);
void *get_memdump_vaddr(void);

#endif
