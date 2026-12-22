/* SPDX-License-Identifier: GPL-2.0-only
 *
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */
#ifndef __MDR_COMMON_H__
#define __MDR_COMMON_H__

u32 get_reboot_reason_map_size(void);
u32 get_exception_subtype_map_size(void);
char *mdr_get_category_name(u32 e_exce_type, u32 subtype);
char *get_core_name(unsigned int coreid);
char *get_reboot_reason_name(unsigned int exec);
char *get_reboot_subtype_name(unsigned int exec, unsigned int subtype);
int mdr_mem_init(void);
u64 get_dfx_reservedmem_addr(void);

#endif
