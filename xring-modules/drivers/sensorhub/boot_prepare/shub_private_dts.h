/* SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#ifndef __SHUB_PRIVATE_DTS__
#define __SHUB_PRIVATE_DTS__

#include <dt-bindings/xring/platform-specific/sensorhub_dts.h>

int shub_run_bsp_dts_cb(void);
void shub_shm_addr_map(void);
void shub_shm_addr_unmap(void);
int shub_parse_aoc_dts(struct device_node *parent, struct sh_bsp_dts *dts_mem_block);

#if IS_ENABLED(CONFIG_XRING_SH_AOD_DISPLAY)
int shub_parse_display_dts(struct device_node *parent, struct sh_bsp_dts *dts_mem_block);
#else
static inline int shub_parse_display_dts(struct device_node *parent, struct sh_bsp_dts *dts_mem_block) { return 0; }
#endif

#if IS_ENABLED(CONFIG_XRING_SH_MULTI_OIS)
int shub_parse_multi_ois_dts(struct device_node *parent, struct sh_bsp_dts *dts_mem_block);
#else
static inline int shub_parse_multi_ois_dts(struct device_node *parent, struct sh_bsp_dts *dts_mem_block) { return 0; }
#endif

#endif
