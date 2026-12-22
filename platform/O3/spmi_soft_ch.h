/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 */

#ifndef __SPMI_CH_H
#define __SPMI_CH_H

#define SPMI_PERI_SOFT_CH_00    (0)
#define SPMI_PERI_SOFT_CH_01    (1)
#define SPMI_PERI_SOFT_CH_02    (2)
#define SPMI_PERI_SOFT_CH_03    (3)
#define SPMI_PERI_SOFT_CH_04    (4)
#define SPMI_PERI_SOFT_CH_05    (5)
#define SPMI_PERI_SOFT_CH_06    (6)
#define SPMI_PERI_SOFT_CH_07    (7)
#define SPMI_PERI_SOFT_CH_08    (8)
#define SPMI_PERI_SOFT_CH_09    (9)
#define SPMI_PERI_SOFT_CH_10    (10)

#define SPMI_PERI_SOFT_CH_11    (11)
#define SPMI_PERI_SOFT_CH_12    (12)
#define SPMI_PERI_SOFT_CH_13    (13)
#define SPMI_PERI_SOFT_CH_14    (14)
#define SPMI_PERI_SOFT_CH_15    (15)

#define SPMI_FAST_CH_MAX        SPMI_PERI_SOFT_CH_10
#define LPCTRL_SPMI_SOFT_CH     SPMI_PERI_SOFT_CH_06
#define XCTRL_CPU_SPMI_SOFT_CH  SPMI_PERI_SOFT_CH_10
#define SHUB_SPMI_SOFT_CH       SPMI_PERI_SOFT_CH_09

#endif
