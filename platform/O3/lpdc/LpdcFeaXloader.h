/*
Copyright (c) 2013-2016 Intel Corporation.

SPDX-License-Identifier: BSD-2-Clause-Patent

 */
#ifndef _LPDC_FEA_XLOADER_H_
#define _LPDC_FEA_XLOADER_H_

#include "lpdc/lpdc_base.h"
#include <ddr_lpdc_define.h>
#include <ddr_power_define.h>
#include <ddr_soc_define.h>
#include "lpdc/lpdc_item.h"
#include "lpdc/lpdc_def.h"

struct _fea_item LpdcXloaderFea0[] = {
  {
    .Name = "ddrvdd",
    .SaveName = "drvdd",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0, 0, 0, 0, 0, 0, 0},
    .DataNum = SPEC_PROFILE_NUM_MAX,
    .Group = NULL,
    .GroupSize = 0,
    .Action = NULL,
  },
  {
    .Name = "ddrfreq",
    .SaveName = "drfq",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0},
    .DataNum = 1,
    .Group = NULL,
    .GroupSize = 0,
    .Action = NULL,
  },
  {
    .Name = "ddr5vdd2h",
    .SaveName = "drv2h",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {(int)DDR_VDD2H_PROFILE_DEFAULT},
    .DataNum = 1,
    .Group = NULL,
    .GroupSize = 0,
    .Action = NULL,
  },
};

struct _fea_item LpdcXloaderFea1[] = {
  {
    .Name = "ddr5vdd2l",
    .SaveName = "drv2l",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {(int)DDR_VDD2L_PROFILE_DEFAULT},
    .DataNum = 1,
    .Group = NULL,
    .GroupSize = 0,
    .Action = NULL,
  },
  {
    .Name = "ddrvdd1",
    .SaveName = "drvd1",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {(int)DDR_VDD1_PROFILE_DEFAULT},
    .DataNum = 1,
    .Group = NULL,
    .GroupSize = 0,
    .Action = NULL,
  },
  {
    .Name = "ddrphylog",
    .SaveName = "drpyl",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0},
    .DataNum = 1,
    .Group = NULL,
    .GroupSize = 0,
    .Action = NULL,
  },
  {
      .Name = "ddr6vdd2d",
      .SaveName = "drv2d",
      .Valid = FEA_DEFAULT_PROP,
      .Data = {0, 0, 0, 0, 0, 0, 0},
      .DataNum = SPEC_PROFILE_NUM_MAX,
      .Group = NULL,
      .GroupSize = 0,
      .Action = NULL,
  },
};

struct _fea_item LpdcXloaderFea2[] = {
  {
    .Name = "ddrvddqh",
    .SaveName = "ddrvdqh",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0},
    .DataNum = 1,
    .Group = NULL,
    .GroupSize = 0,
    .Action = NULL,
  },
  {
    .Name = "ddrvddql",
    .SaveName = "ddrvdql",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0},
    .DataNum = 1,
    .Group = NULL,
    .GroupSize = 0,
    .Action = NULL,
  },
  {
    .Name = "ddrsw",
    .SaveName = "ddrsw",
    .Valid = TRUE,
    .Data = {(int)LPDC_DDR_SWITCH_STATUS},
    .DataNum = 1,
    .Action = NULL,
    .Group = xloader_ddr_group,
    .GroupSize = ARRAY_SIZE(xloader_ddr_group),
    .SaveShift = XLOADER_DDR_SHIFT,
  },
  {
    .Name = "avs",
    .SaveName = "avs",
    .Valid = TRUE,
    .Data = {LPDC_AVS_GROUP_DATA},
    .DataNum = 1,
    .Action = NULL,
    .Group = xloader_avs_group,
    .GroupSize = ARRAY_SIZE(xloader_avs_group),
    .SaveShift = XLOADER_AVS_SHIFT,
  },
};

struct _fea_item LpdcXloaderFea3[] = {
  {
    .Name = "ddr6vdd2c",
    .SaveName = "ddrv2c",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0, 0, 0, 0, 0, 0, 0},
    .DataNum = 7,
    .Group = NULL,
    .GroupSize = 0,
    .Action = NULL,
  },
  {
    .Name = "vdecvoltbias",
    .SaveName = "vdvb",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0},
    .DataNum = 4,
    .Action = NULL,
  },
  {
    .Name = "freqlevel",
    .SaveName = "fl",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {10},
    .DataNum = 1,
    .Action = NULL,
  },
};

struct _fea_item LpdcXloaderFea4[] = {
  {
    .Name = "veuvoltbias",
    .SaveName = "vevb",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0},
    .DataNum = 4,
    .Action = NULL,
  },
  {
    .Name = "dpuvoltbias",
    .SaveName = "dvb",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0},
    .DataNum = 5,
    .Action = NULL,
  },
  {
    .Name = "ispvoltbias",
    .SaveName = "ivb",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0},
    .DataNum = 4,
    .Action = NULL,
  },
  {
    .Name = "vencvoltbias",
    .SaveName = "vvb",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0},
    .DataNum = 4,
    .Action = NULL,
  },
  {
    .Name = "vddmemvoltbias",
    .SaveName = "vmvb",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0},
    .DataNum = 1,
    .Action = NULL,
  },
};

#endif
