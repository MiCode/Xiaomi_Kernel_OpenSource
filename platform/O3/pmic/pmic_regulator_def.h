/* SPDX-License-Identifier: GPL-2.0-or-later */

#ifndef __PMIC_REGULATOR_DEF_H__
#define __PMIC_REGULATOR_DEF_H__

#include "../ip_regulator_define.h"

#define MPMIC_ID_BASE  RELULATOR_MAX_COUNT
#define MAX_PMIC_REGL_ID (MPMIC_ID_BASE + MPMIC_REGULATOR_CNT -1)
#define MIN_PMIC_REGL_ID (MPMIC_ID_BASE)

#define MPMIC_MBUCK1           (MPMIC_ID_BASE + 0)
#define MPMIC_MBUCK2           (MPMIC_ID_BASE + 1)
#define MPMIC_MBUCK3           (MPMIC_ID_BASE + 2)
#define MPMIC_MBUCK4           (MPMIC_ID_BASE + 3)
#define MPMIC_MBUCK5           (MPMIC_ID_BASE + 4)
#define MPMIC_MBUCK6           (MPMIC_ID_BASE + 5)
#define MPMIC_MBUCK7           (MPMIC_ID_BASE + 6)
#define MPMIC_MBUCK8           (MPMIC_ID_BASE + 7)
#define MPMIC_MBUCK9           (MPMIC_ID_BASE + 8)
#define MPMIC_ULLDO1           (MPMIC_ID_BASE + 9)
#define MPMIC_ULLDO2           (MPMIC_ID_BASE + 10)
#define MPMIC_ULLDO3           (MPMIC_ID_BASE + 11)
#define MPMIC_ULLDO4           (MPMIC_ID_BASE + 12)
#define MPMIC_ULLDO5           (MPMIC_ID_BASE + 13)
#define MPMIC_LLDO1            (MPMIC_ID_BASE + 14)
#define MPMIC_LLDO2            (MPMIC_ID_BASE + 15)
#define MPMIC_LLDO3            (MPMIC_ID_BASE + 16)
#define MPMIC_LLDO4            (MPMIC_ID_BASE + 17)
#define MPMIC_LLDO5            (MPMIC_ID_BASE + 18)
#define MPMIC_LLDO6            (MPMIC_ID_BASE + 19)
#define MPMIC_LLDO7            (MPMIC_ID_BASE + 20)
#define MPMIC_LLDO8            (MPMIC_ID_BASE + 21)
#define MPMIC_LLDO9            (MPMIC_ID_BASE + 22)
#define MPMIC_MLDO1            (MPMIC_ID_BASE + 23)
#define MPMIC_MLDO2            (MPMIC_ID_BASE + 24)
#define MPMIC_MLDO3            (MPMIC_ID_BASE + 25)
#define MPMIC_MLDO4            (MPMIC_ID_BASE + 26)
#define MPMIC_MLDO5            (MPMIC_ID_BASE + 27)
#define MPMIC_MLDO6            (MPMIC_ID_BASE + 28)
#define MPMIC_MLDO7            (MPMIC_ID_BASE + 29)
#define MPMIC_MLDO8            (MPMIC_ID_BASE + 30)
#define MPMIC_MLDO9            (MPMIC_ID_BASE + 31)
#define MPMIC_HLDO1            (MPMIC_ID_BASE + 32)
#define MPMIC_HLDO2            (MPMIC_ID_BASE + 33)
#define MPMIC_HLDO3            (MPMIC_ID_BASE + 34)
#define MPMIC_HLDO4            (MPMIC_ID_BASE + 35)
#define MPMIC_HLDO5            (MPMIC_ID_BASE + 36)
#define MPMIC_HLDO6            (MPMIC_ID_BASE + 37)
#define MPMIC_HLDO7            (MPMIC_ID_BASE + 38)
#define MPMIC_HLDO8            (MPMIC_ID_BASE + 39)
#define CSI_POWER_ID           (MPMIC_ID_BASE + 41)
#define PERI_SUBSYS_ID         (MPMIC_ID_BASE + 42)
#define MPMIC_REGULATOR_CNT    (PERI_SUBSYS_ID - MPMIC_ID_BASE + 1)

#define MPMIC_BUCK1  MPMIC_MBUCK1
#define MPMIC_BUCK2  MPMIC_MBUCK2
#define MPMIC_BUCK3  MPMIC_MBUCK3
#define MPMIC_BUCK4  MPMIC_MBUCK4
#define MPMIC_BUCK5  MPMIC_MBUCK5
#define MPMIC_BUCK6  MPMIC_MBUCK6
#define MPMIC_BUCK7  MPMIC_MBUCK7
#define MPMIC_BUCK8  MPMIC_MBUCK8
#define MPMIC_BUCK9  MPMIC_MBUCK9

#endif
