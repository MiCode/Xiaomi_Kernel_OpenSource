/*
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 * Description: ABSTRACT, spm definition header file for
 */
#ifndef SYS_PM_COMM_HEADER_H
#define SYS_PM_COMM_HEADER_H

#if defined(__KERNEL__) && !defined(__NuttX__)
#include <dt-bindings/xring/platform-specific/lpis_actrl.h>
#include <dt-bindings/xring/platform-specific/sys_ctrl.h>
#else
#include "lpis_actrl.h"
#include "sys_ctrl.h"
#endif

#define ACTRL_PERI_RST_FLAG (SC_RSV_NS_BASE_10)
#define ACTRL_PERI_RST_FLAG_SHIFT (12)
#define ACTRL_PERI_RST_FLAG_MASK  (0xF000)
#define SCTRL_PERI_RST_BIT (8)

#define SYS_PM_RSV_REG   SC_RSV_NS_BASE_8
#define VOTEMNG_SIGN_BIT 4
#define PM_DOZE          0
#define PM_SR            1

#define SCTRL_TICKMARK_REG SYS_CTRL_SC_REG_USEC1

#define SCTRL_SC_REG_ULTRA_LOW_POWER_BIT	10
#define SCTRL_SC_REG_ULTRA_LOW_POWER_MODE_BIT	11

#endif
