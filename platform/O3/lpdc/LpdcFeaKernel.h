/*
Copyright (c) 2013-2016 Intel Corporation.

SPDX-License-Identifier: BSD-2-Clause-Patent

 */

#ifndef _LPDC_FEA_KERNEL_H_
#define _LPDC_FEA_KERNEL_H_

#include "lpdc/lpdc_base.h"
#include "lpdc/lpdc_item.h"
#include "lpdc/lpdc_def.h"

FEA_ITEM LpdcKernelFea0[] = {
  {
    .Name = "cpu",
    .SaveName = "cpu",
    .Valid = TRUE,
    .Data = {LPDC_CPU_GROUP_DATA},
    .DataNum = 1,
    .Action = NULL,
    .Group = kernel_cpu_group,
    .GroupSize = ARRAY_SIZE(kernel_cpu_group),
  },
  {
    .Name = "gpufreq",
    .SaveName = "gf",
    .Valid = (BOOLEAN)LPDC_GPUFREQ_STAT,

    .DataNum = 0,
    .Action = NULL,
  },
  {
    .Name = "apsr",
    .SaveName = "apsr",
    .Valid = (BOOLEAN)LPDC_APSR_STAT,

    .DataNum = 0,
    .Action = NULL,
  },
  {
    .Name = "thermal",
    .SaveName = "thm",
    .Valid = (BOOLEAN)LPDC_THERMAL_STAT,

    .DataNum = 0,
    .Action = NULL,
  },
  {
    .Name = "perivoltbias",
    .SaveName = "pvb",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0},
    .DataNum = 5,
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
    .Name = "lowtemp",
    .SaveName = "ltp",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0},
    .DataNum = 1,
    .Action = NULL,
  },
  {
    .Name = "bcl",
    .SaveName = "bcl",
    .Valid = TRUE,
    .Data = {LPDC_BCL_GROUP_DATA},
    .DataNum = 1,
    .Action = NULL,
    .Group = kernel_bcl_group,
    .GroupSize = ARRAY_SIZE(kernel_bcl_group),
  },
  {
    .Name = "pmdvfs",
    .SaveName = "pmd",
    .Valid = TRUE,
    .Data = {LPDC_PMD_GROUP_DATA},
    .DataNum = 1,
    .Action = NULL,
    .Group = kernel_pmd_group,
    .GroupSize = ARRAY_SIZE(kernel_pmd_group),
  },
};
FEA_ITEM LpdcKernelFea1[] = {
  {
    .Name = "bootcpu",
    .SaveName = "bc",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0},
    .DataNum = 1,
    .Action = NULL,
  },
  {
    .Name = "cpumask",
    .SaveName = "cm",
    .Valid = LPDC_FEA_TRUE,
    .Data = {1023},
    .DataNum = 1,
    .Action = NULL,
  },
};

#endif
