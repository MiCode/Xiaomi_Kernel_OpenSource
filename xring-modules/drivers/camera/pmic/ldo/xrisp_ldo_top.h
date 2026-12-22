/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *  <liangpan@xiaomi.com>
 */

#ifndef XRISP_LDO_H
#define XRISP_LDO_H

#if IS_ENABLED(CONFIG_XRING_ISP_LDO_WL28681C)
int xrisp_wl28681c_ldo_init(void);
void xrisp_wl28681c_ldo_exit(void);
#endif

#if IS_ENABLED(CONFIG_XRING_ISP_LDO_ET5907MV)
int xrisp_et5907mv_ldo_init(void);
void xrisp_et5907mv_ldo_exit(void);
#endif

#if IS_ENABLED(CONFIG_XRING_ISP_LDO_WL2868C)
int xrisp_wl2868c_ldo_init(void);
void xrisp_wl2868c_ldo_exit(void);
#endif

#if IS_ENABLED(CONFIG_XRING_ISP_LDO_SGM38121)
int xrisp_sgm38121_ldo_init(void);
void xrisp_sgm38121_ldo_exit(void);
#endif

#endif /* XRISP_LDO_H */
