// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#include <linux/hwspinlock.h>
#include <linux/string.h>
#include <linux/of.h>
#include <asm/io.h>

#include "dpu_reg_ops.h"
#include "dpu_sensorhub.h"
#include "dpu_log.h"

#define POWER_STATUS_REG_SIZE        4
#define WAIT_SPINLOCK_TIMEDOUT_MS    5000

struct display_lpis_actrl_sc_14_t {
	union {
		uint32_t val;
		struct {
			/* ----------val------------ */
			uint32_t val_rsv0          : 2;
			uint32_t ap_dsi_power      : 1;
			uint32_t sh_dsi_power      : 1;
			uint32_t val_2             : 1;
			uint32_t val_3             : 1;
			uint32_t val_4             : 1;
			uint32_t val_5             : 1;
			uint32_t val_rsv1          : 8;
			/* ----------mask----------- */
			uint32_t mask_rsv0         : 2;
			uint32_t ap_dsi_power_mask : 1;
			uint32_t sh_dsi_power_mask : 1;
			uint32_t val_bit2          : 1;
			uint32_t val_bit3          : 1;
			uint32_t val_bit4          : 1;
			uint32_t val_bit5          : 1;
			uint32_t mask_rsv1         : 8;
		};
	};
};

enum ap_dsi_power_status {
	AP_DSI_POWER_OFF = 0,
	AP_DSI_POWER_ON,
};

enum sh_dsi_power_status {
	SH_DSI_POWER_OFF = 0,
	SH_DSI_POWER_ON,
};

struct dpu_sensorhub_mgr {
	struct hwspinlock *hwlock;
	void __iomem *power_status_reg;
	uint32_t sc_reg_addr;
	uint32_t sc_reg_mask;
	uint32_t hw_lock_id;
	bool enable;
};

struct dpu_sensorhub_mgr *g_sh_mgr;

static void dsi_power_status_set(uint32_t status)
{
	struct display_lpis_actrl_sc_14_t actrl_sc_14 = {0};

	actrl_sc_14.ap_dsi_power_mask = 0x1;
	actrl_sc_14.ap_dsi_power = status;
	writel(actrl_sc_14.val, g_sh_mgr->power_status_reg);
}

static void sh_dsi_power_status_set(uint32_t status)
{
	struct display_lpis_actrl_sc_14_t actrl_sc_14 = {0};

	actrl_sc_14.sh_dsi_power_mask = 0x1;
	actrl_sc_14.sh_dsi_power = status;
	writel(actrl_sc_14.val, g_sh_mgr->power_status_reg);
}

static bool is_sensorhub_dsi_power_on(void)
{
	struct display_lpis_actrl_sc_14_t actrl_sc_14 = {0};
	uint32_t sh_dsi_power_state;

	actrl_sc_14.sh_dsi_power = SH_DSI_POWER_ON;
	sh_dsi_power_state = readl(g_sh_mgr->power_status_reg) & actrl_sc_14.val;
	return (sh_dsi_power_state == actrl_sc_14.val) ? true : false;
}

static void sensorhub_dsi_work_wait(void)
{
	uint32_t wait_count = 10;

	while (wait_count--) {
		if (!is_sensorhub_dsi_power_on())
			return;

		DPU_MSLEEP(1);
	}

	DPU_WARN("wait sensorhub work timeout\n");
}

static int dpu_sensorhub_resource_init(struct dpu_sensorhub_mgr *sh_mgr)
{
	struct device_node *sh_aod_node = NULL;

	sh_mgr->enable = false;
	sh_aod_node = of_find_compatible_node(NULL, NULL, "xring,dpu-sh-aod");
	if (!sh_aod_node) {
		DPU_INFO("sensorhub aod disable, aod node not found\n");
		return 0;
	}

	sh_mgr->enable = of_device_is_available(sh_aod_node);
	if (!sh_mgr->enable) {
		DPU_INFO("sensorhub aod disable\n");
		return 0;
	}

	if (of_property_read_u32(sh_aod_node, "hw-sc-register",
			&sh_mgr->sc_reg_addr)) {
		DPU_WARN("get dpu sc register addr failure\n");
		return -EINVAL;
	}

	if (of_property_read_u32(sh_aod_node, "hw-sc-register-mask",
			&sh_mgr->sc_reg_mask)) {
		DPU_WARN("get dpu sc register mask failure\n");
		return -EINVAL;
	}

	if (of_property_read_u32(sh_aod_node, "hw-spinlock",
			&sh_mgr->hw_lock_id)) {
		DPU_WARN("get dpu hwspin id failure\n");
		return -EINVAL;
	}

	sh_mgr->power_status_reg = ioremap(sh_mgr->sc_reg_addr, POWER_STATUS_REG_SIZE);
	if (!sh_mgr->power_status_reg) {
		DPU_ERROR("xrse status reg ioremap failed\n");
		return -ENOMEM;
	}

	sh_mgr->hwlock = hwspin_lock_request_specific(sh_mgr->hw_lock_id);
	if (!sh_mgr->hwlock) {
		DPU_ERROR("dpu requesting specific lock %d failed\n", sh_mgr->hw_lock_id);
		iounmap(sh_mgr->power_status_reg);
		return -EINVAL;
	}

	DPU_DEBUG("sensorhub aod enable, register[0x%x], mask[0x%x], spinlock[%u]\n",
			sh_mgr->sc_reg_addr, sh_mgr->sc_reg_mask, sh_mgr->hw_lock_id);
	return 0;
}

static void dpu_sensorhub_hwspin_lock(void)
{
	int ret = 0;

	ret = hwspin_lock_timeout(g_sh_mgr->hwlock, WAIT_SPINLOCK_TIMEDOUT_MS);
	if (ret < 0)
		DPU_ERROR("lock id (hw:%d) has been used, timeout: %d ms, ret: %d\n",
				g_sh_mgr->hw_lock_id, WAIT_SPINLOCK_TIMEDOUT_MS, ret);
}

static void dpu_sensorhub_hwspin_unlock(void)
{
	hwspin_unlock(g_sh_mgr->hwlock);
}

int dpu_sensorhub_init(void)
{
	struct dpu_sensorhub_mgr *sh_mgr = NULL;
	int ret = 0;

	if (g_sh_mgr)
		return 0;

	sh_mgr = kzalloc(sizeof(struct dpu_sensorhub_mgr), GFP_KERNEL);
	if (!sh_mgr) {
		DPU_ERROR("failed to kzelloc dpu hwspinlock mgr\n");
		return -ENOMEM;
	}

	ret = dpu_sensorhub_resource_init(sh_mgr);
	if (ret) {
		kfree(g_sh_mgr);
		return ret;
	}

	g_sh_mgr = sh_mgr;

	if (g_sh_mgr->enable) {
		dsi_power_status_set(AP_DSI_POWER_OFF);
		sh_dsi_power_status_set(SH_DSI_POWER_OFF);
	}

	return 0;
}

void dpu_sensorhub_deinit(void)
{
	if (g_sh_mgr) {
		if (g_sh_mgr->enable) {
			iounmap(g_sh_mgr->power_status_reg);
			hwspin_lock_free(g_sh_mgr->hwlock);
		}
		kfree(g_sh_mgr);
		g_sh_mgr = NULL;
	}
}

int dsi_poweron_status_safe_set(void)
{
	if (g_sh_mgr->enable) {
		dpu_sensorhub_hwspin_lock();
		dsi_power_status_set(AP_DSI_POWER_ON);
		dpu_sensorhub_hwspin_unlock();
		sensorhub_dsi_work_wait();
	}

	return 0;
}

int dsi_poweroff_status_safe_set(void)
{
	if (g_sh_mgr->enable) {
		dpu_sensorhub_hwspin_lock();
		dsi_power_status_set(AP_DSI_POWER_OFF);
		dpu_sensorhub_hwspin_unlock();
	}

	return 0;
}
