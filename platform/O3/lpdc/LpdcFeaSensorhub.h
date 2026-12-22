/*
Copyright (c) 2013-2016 Intel Corporation.

SPDX-License-Identifier: BSD-2-Clause-Patent

 */

#ifndef _LPDC_FEA_SENSORHUB_H_
#define _LPDC_FEA_SENSORHUB_H_

#include "lpdc/lpdc_item.h"
#include "lpdc/lpdc_def.h"
#include "lpdc/lpdc_base.h"

FEA_ITEM LpdcSensorhubFea0[] = {
  {
    .Name = "shub",
    .SaveName = "shub",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {FEA_DEFAULT_VAL},
    .DataNum = 1,
    .Action = NULL,
    .Group = shub_sh_group,
    .GroupSize = ARRAY_SIZE(shub_sh_group),
  },
};

#endif
