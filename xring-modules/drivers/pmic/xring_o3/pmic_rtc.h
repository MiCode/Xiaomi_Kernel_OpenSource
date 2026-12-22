/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 */
#ifndef __PMIC_RTC_H__
#define __PMIC_RTC_H__
#include <dt-bindings/xring/platform-specific/pmic/rtc_ctrl.h>

#define PMIC_REG_RTC_CNT_EN         RTC_CTRL_SW_RTC_CNT_EN
#define PMIC_REG_RTC_TIME_0         RTC_CTRL_RTC_TIME_0
#define PMIC_REG_RELOAD_RTC_CFG_0   RTC_CTRL_SW_RELOAD_RTC_CFG_0
#define PMIC_REG_RELOAD_RTC_EN      RTC_CTRL_SW_RELOAD_RTC_EN
#define PMIC_REG_ALARM_CFG1_EN      RTC_CTRL_SW_ALARM_CFG1_EN
#define PMIC_REG_ALARM_T_CFG1_0     RTC_CTRL_SW_ALARM_T_CFG1_0
#define PMIC_REG_ALARM_CFG2_EN      RTC_CTRL_SW_ALARM_CFG2_EN
#define PMIC_REG_ALARM_T_CFG2_0     RTC_CTRL_SW_ALARM_T_CFG2_0
#define PMIC_REG_RTC_IRQ_MASK       RTC_CTRL_RTC_INT_INT_MASK
#endif
