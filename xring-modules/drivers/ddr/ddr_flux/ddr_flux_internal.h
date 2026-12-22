/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */
#ifndef __DDR_FLUX_INTERNAL_H__
#define __DDR_FLUX_INTERNAL_H__

#if IS_ENABLED(CONFIG_XRING_DDR_FLUX)
int ddr_flux_init(void);
void ddr_flux_exit(void);
#else
static inline int ddr_flux_init(void) { return 0; }
static inline void ddr_flux_exit(void) { }
#endif

#endif
