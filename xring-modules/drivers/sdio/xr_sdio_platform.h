/* SPDX-License-Identifier: GPL-2.0-or-later */
/**
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#ifndef __XR_SDIO_PLATFORM_H__
#define __XR_SDIO_PLATFORM_H__

#include <linux/regulator/consumer.h>
#include <linux/pinctrl/consumer.h>

struct xr_sdio_pltfm_data {
	struct regulator     *pwr_supply;
	bool                 fpga_version;
	bool                 skip_pinctrl;
	struct pinctrl       *pinctrl;
	struct pinctrl_state *pinctrl_state_default;
	struct pinctrl_state *pinctrl_state_sleep;
	u32                  max_freq;

	bool                 is_smmu_enabled;
	void __iomem         *smmu_ctrl_base;
	dma_addr_t           saved_align_addr;
};

int xr_sdio_platform_init(void);
void xr_sdio_platform_deinit(void);
int xr_sdio_platform_poweron(void);
void xr_sdio_platform_poweroff(void);

void xr_sdio_smmu_tbu_bypass(struct xr_sdio_pltfm_data *pltfm_data, int bypass);
int xr_sdio_smmu_enable(struct device *dev);
void xr_sdio_smmu_disable(struct device *dev);

#endif
