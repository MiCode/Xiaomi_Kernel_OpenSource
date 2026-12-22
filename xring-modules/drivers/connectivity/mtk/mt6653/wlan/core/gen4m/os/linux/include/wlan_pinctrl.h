/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2021 MediaTek Inc.
 */

#ifndef _WLAN_PINCTRL_H
#define _WLAN_PINCTRL_H

#include "mt66xx_reg.h"

enum WLAN_PINCTRL_MSG {
	WLAN_PINCTRL_MSG_FUNC_ON,
	WLAN_PINCTRL_MSG_FUNC_OFF,
	WLAN_PINCTRL_MSG_FUNC_PTA_UART_INIT,
	WLAN_PINCTRL_MSG_FUNC_PTA_UART_ON,
	WLAN_PINCTRL_MSG_FUNC_PTA_UART_OFF,
#ifdef CFG_XRING_PLAT
	WLAN_PINCTRL_MSG_FUNC_WK_HOST_ON,
	WLAN_PINCTRL_MSG_FUNC_WK_HOST_OFF,
#endif
	WLAN_PINCTRL_MSG_FUNC_NUM,
};

struct WLAN_PLAT_OPS {
	int32_t (*init)(struct mt66xx_chip_info *chip_info);
	int32_t (*action)(struct mt66xx_chip_info *chip_info,
		enum WLAN_PINCTRL_MSG msg);
	uint32_t (*GetCpuBoostThreshold)(void);
	int32_t (*CheckTputLoad)(struct ADAPTER *prAdapter,
			 uint32_t u4CurrPerfLevel,
			 uint32_t u4TarPerfLevel,
			 int32_t i4Pending,
			 uint32_t u4Used);
	u_int8_t (*CheckBoostCpuMargin)(struct ADAPTER *prAdapter);
	void (*SetCpuBoost)(struct ADAPTER *prAdapter,
			 struct BOOST_INFO *prBoostInfo);
	int32_t (*BoostCpu)(struct ADAPTER *prAdapter,
			uint32_t u4TarPerfLevel, uint32_t u4BoostCpuTh);
	uint32_t (*GetEmiMetOffset)(void);
	uint32_t (*GetProjectId)(void);
	void (*SetEmiMetOffset)(uint32_t newEmiMetOffset);
};

static inline int32_t wlan_pinctrl_init(struct mt66xx_chip_info *chip_info)
{
	if (!chip_info ||
	    !chip_info->plat_ops ||
	    !chip_info->plat_ops->init)
		return 0;

	return chip_info->plat_ops->init(chip_info);
}

static inline int32_t wlan_pinctrl_action(struct mt66xx_chip_info *chip_info,
	enum WLAN_PINCTRL_MSG msg)
{
#define XRING_WLAN_PLAT_OPS_WAIT (500)
	uint32_t wait = 0;

	while ((!chip_info ||
	    !chip_info->plat_ops ||
	    !chip_info->plat_ops->action) &&
	    wait < XRING_WLAN_PLAT_OPS_WAIT) {
		DBGLOG(INIT, INFO, "plat_ops not ready, wait[%d]\n", wait++);
		mdelay(1); /* why wlan_pinctrl_init ok? as called after plat_ops init */
	}

	if (wait >= XRING_WLAN_PLAT_OPS_WAIT) {
		DBGLOG(INIT, INFO, "pinctrl-msg: %d, plat_ops not inited!\n", msg);
		return -1;
	}

	return chip_info->plat_ops->action(chip_info, msg);
#undef XRING_WLAN_PLAT_OPS_WAIT
}

#endif
