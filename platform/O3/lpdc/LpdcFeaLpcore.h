/*
Copyright (c) 2013-2016 Intel Corporation.

SPDX-License-Identifier: BSD-2-Clause-Patent

 */
#ifndef _LPDC_FEA_LPCORE_H_
#define _LPDC_FEA_LPCORE_H_

#include "lpdc/lpdc_base.h"
#include "lpdc/lpdc_item.h"
#include "lpdc/lpdc_def.h"

struct _fea_item LpdcLpcoreFea0[] = {
  {
    .Name = "lpctrl",
    .SaveName = "lpctrl",
    .Valid = LPDC_FEA_TRUE,
    .Data = {LPDC_LPCTRL_GROUP_DATA},
    .DataNum = 1,
    .Action = NULL,
    .Group = lpcore_lpctrl_group,
    .GroupSize = ARRAY_SIZE(lpcore_lpctrl_group),
    .SaveShift = LPCORE_LPCTRL_SHIFT,
  },
  {
    .Name = "media",
    .SaveName = "media",
    .Valid = LPDC_FEA_TRUE,
    .Data = {LPDC_MEDIA_GROUP_DATA},
    .DataNum = 1,
    .Action = NULL,
    .Group = lpcore_media_group,
    .GroupSize = ARRAY_SIZE(lpcore_media_group),
    .SaveShift = LPCORE_MEDIA_SHIFT,
  },
  {
    .Name = "lpis",
    .SaveName = "lpis",
    .Valid = LPDC_FEA_TRUE,
    .Data = {LPDC_LPIS_GROUP_DATA},
    .DataNum = 1,
    .Action = NULL,
    .Group = lpcore_lpis_group,
    .GroupSize = ARRAY_SIZE(lpcore_lpis_group),
    .SaveShift = LPCORE_LPIS_SHIFT,
  },
  {
    .Name = "sr",
    .SaveName = "sr",
    .Valid = LPDC_FEA_TRUE,
    .Data = {LPDC_SR_GROUP_DATA},
    .DataNum = 1,
    .Action = NULL,
    .Group = lpcore_sr_group,
    .GroupSize = ARRAY_SIZE(lpcore_sr_group),
    .SaveShift = LPCORE_SR_SHIFT,
  },
  {
    .Name = "doze",
    .SaveName = "dz",
    .Valid = (boolean)LPDC_DOZE_STAT,

    .DataNum = 0,
    .Action = NULL,
    .SaveShift = LPCORE_DOZE_SHIFT,
  },
  {
    .Name = "combusautofs",
    .SaveName = "cmfs",
    .Valid = (boolean)LPDC_COMMONBUSAUTOFS_STAT,

    .DataNum = 0,
    .Action = NULL,
    .SaveShift = LPCORE_COMBUSAUTOFS_SHIFT,
  },
  {
    .Name = "thermal",
    .SaveName = "thm",
    .Valid = (boolean)LPDC_THERMAL_STAT,

    .DataNum = 0,
    .Action = NULL,
    .SaveShift = LPCORE_THERMAL_SHIFT,
  },
  {
    .Name = "lowtemp",
    .SaveName = "ltp",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0},
    .DataNum = 1,
    .Action = NULL,
  },
  {
    .Name = "mediavoltbias",
    .SaveName = "mvb",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0},
    .DataNum = 4,
    .Action = NULL,
  },
  {
    .Name = "lpis_voltbias",
    .SaveName = "lvb",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0},
    .DataNum = 3,
    .Action = NULL,
  },
};

struct _fea_item LpdcLpcoreFea1[] = {
  {
    .Name = "perivoltbias",
    .SaveName = "pvb",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0},
    .DataNum = 5,
    .Action = NULL,
  },
  {
    .Name = "bcl",
    .SaveName = "bcl",
    .Valid = LPDC_FEA_TRUE,
    .Data = {LPDC_BCL_GROUP_DATA},
    .DataNum = 1,
    .Action = NULL,
    .Group = kernel_bcl_group,
    .GroupSize = ARRAY_SIZE(kernel_bcl_group),
    .SaveShift = LPCORE_BCL_SHIFT,
  },
  {
    .Name = "lpslglvl",
    .SaveName = "lslg",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {8},
    .DataNum = 1,
    .Action = NULL,
  },
  {
    .Name = "allautofs",
    .SaveName = "alfs",
    .Valid = (boolean)LPDC_ALLAUTOFS_STAT,

    .DataNum = 0,
    .Action = NULL,
    .SaveShift = LPCORE_ALLAUTOFS_SHIFT,
  },
  {
    .Name = "dvs",
    .SaveName = "dvs",
    .Valid = (boolean)LPDC_DVS_STAT,

    .DataNum = 0,
    .Action = NULL,
    .SaveShift = LPCORE_DVS_SHIFT,
  },
  {
    .Name = "xcpu",
    .SaveName = "xcpu",
    .Valid = LPDC_FEA_TRUE,
    .Data = {LPDC_XCPU_GROUP_DATA},
    .DataNum = 1,
    .Action = NULL,
    .Group = xctrlcpu_group,
    .GroupSize = ARRAY_SIZE(xctrlcpu_group),
    .SaveShift = LPCORE_XCPU_SHIFT,
  },
  {
    .Name = "mediadvfs_voltfix",
    .SaveName = "mvf",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0},
    .DataNum = 1,
    .Action = NULL,
  },
  {
    .Name = "sysstate",
    .SaveName = "sst",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {SYS_STAT_LED_SUSULP},
    .DataNum = 1,
    .Action = NULL,
  },
};

struct _fea_item LpdcLpcoreFea2[] = {
  {
    .Name = "npu",
    .SaveName = "npu",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {LPDC_NPU_GROUP_DATA},
    .DataNum = 1,
    .Action = NULL,
    .Group = lpcore_npu_group,
    .GroupSize = ARRAY_SIZE(lpcore_npu_group),
    .SaveShift = LPCORE_NPU_SHIFT,
  },
  {
    .Name = "npudvfs",
    .SaveName = "ndv",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {256},
    .DataNum = 1,
    .Action = NULL,
  },
  {
    .Name = "npulvoltbias",
    .SaveName = "nlvb",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0,0,0,0},
    .DataNum = 8,
    .Action = NULL,
  },
  {
    .Name = "npumvoltbias",
    .SaveName = "nmvb",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0,0,0,0},
    .DataNum = 8,
    .Action = NULL,
  },
  {
    .Name = "dfx",
    .SaveName = "dfx",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {LPDC_DFX_GROUP_DATA},
    .DataNum = 1,
    .Action = NULL,
    .Group = xloader_dfx_group,
    .GroupSize = ARRAY_SIZE(xloader_dfx_group),
    .SaveShift = LPCORE_DFX_SHIFT,
  },
};

#endif
