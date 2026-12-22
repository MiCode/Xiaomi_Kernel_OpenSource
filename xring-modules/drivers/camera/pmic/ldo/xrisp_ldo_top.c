// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *  <liangpan@xiaomi.com>
 */
#include <linux/kernel.h>
#include <linux/module.h>
#include "xrisp_ldo_top.h"
#include "xrisp_io_mgr_api.h"
#include "xrisp_sensorgroup_api.h"
#include "xrisp_log.h"

static int __init xrisp_ldo_init(void)
{
#if IS_ENABLED(CONFIG_XRING_ISP_LDO_WL28681C)
	xrisp_wl28681c_ldo_init();
#endif

#if IS_ENABLED(CONFIG_XRING_ISP_LDO_ET5907MV)
	xrisp_et5907mv_ldo_init();
#endif

#if IS_ENABLED(CONFIG_XRING_ISP_LDO_WL2868C)
	xrisp_wl2868c_ldo_init();
#endif

#if IS_ENABLED(CONFIG_XRING_ISP_LDO_SGM38121)
	xrisp_sgm38121_ldo_init();
#endif

	return 0;
}

static void xrisp_ldo_exit(void)
{
#if IS_ENABLED(CONFIG_XRING_ISP_LDO_WL28681C)
	xrisp_wl28681c_ldo_exit();
#endif

#if IS_ENABLED(CONFIG_XRING_ISP_LDO_ET5907MV)
	xrisp_et5907mv_ldo_exit();
#endif

#if IS_ENABLED(CONFIG_XRING_ISP_LDO_WL2868C)
	xrisp_wl2868c_ldo_exit();
#endif

#if IS_ENABLED(CONFIG_XRING_ISP_LDO_SGM38121)
	xrisp_sgm38121_ldo_exit();
#endif
}

module_init(xrisp_ldo_init);
module_exit(xrisp_ldo_exit);

MODULE_LICENSE("GPL");
MODULE_SOFTDEP("pre: xrisp_com");
