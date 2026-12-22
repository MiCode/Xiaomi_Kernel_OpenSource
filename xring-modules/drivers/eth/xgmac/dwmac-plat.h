/* SPDX-License-Identifier: GPL-2.0 */
/*
 * X-Ring DWMAC specific glue layer.
 *
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 */
#ifndef DWMAC_PLAT_H
#define DWMAC_PLAT_H

#include <linux/stmmac.h>

struct plat_stmmacenet_data *
xr_stmmac_probe_config_dt(struct platform_device *pdev, u8 *mac);
void xr_stmmac_remove_config_dt(struct platform_device *pdev,
				struct plat_stmmacenet_data *plat);

#endif
