/*
Copyright (c) 2013-2016 Intel Corporation.

SPDX-License-Identifier: BSD-2-Clause-Patent

 */
#ifndef _LPDC_FEA_XCTRLCPU_H_
#define _LPDC_FEA_XCTRLCPU_H_

#include "lpdc/lpdc_base.h"
#include "lpdc/lpdc_item.h"
#include "lpdc/lpdc_def.h"

struct _fea_item LpdcXctrlCpuFea0[] = {
  {
    .Name = "gpu",
    .SaveName = "gpu",
    .Valid = LPDC_FEA_TRUE,
    .Data = {LPDC_GPU_GROUP_DATA},
    .DataNum = 1,
    .Action = NULL,
    .Group = xctrlcpu_gpu_group,
    .GroupSize = ARRAY_SIZE(xctrlcpu_gpu_group),
    .SaveShift = XCPU_GPU_SHIFT,
  },
  {
    .Name = "cpu",
    .SaveName = "cpu",
    .Valid = LPDC_FEA_TRUE,
    .Data = {LPDC_CPU_GROUP_DATA},
    .DataNum = 1,
    .Action = NULL,
    .Group = kernel_cpu_group,
    .GroupSize = ARRAY_SIZE(kernel_cpu_group),
    .SaveShift = XCPU_CPU_SHIFT,
  },
  {
    .Name = "bootcpu",
    .SaveName = "bc",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0},
    .DataNum = 1,
    .Action = NULL,
  },
  {
    .Name = "cpulvoltbias3",
    .SaveName = "clvb3",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0,0,0,0,0,0},
    .DataNum = 10,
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
    .SaveShift = XCPU_BCL_SHIFT,
  },
};

struct _fea_item LpdcXctrlCpuFea1[] = {
  {
    .Name = "dvs",
    .SaveName = "dvs",
    .Valid = (boolean)LPDC_DVS_STAT,

    .DataNum = 0,
    .Action = NULL,
    .SaveShift = XCPU_DVS_SHIFT,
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
    .SaveShift = XCPU_SHIFT,
  },
	{
		.Name = "cpubfreqlt",
		.SaveName = "cbfl",
		.Valid = FEA_DEFAULT_PROP,
		.Data = {4195200},
		.DataNum = 1,
		.Action = NULL,
	},
};

struct _fea_item LpdcXctrlCpuFea2[] = {
  {
    .Name = "cpubf0",
    .SaveName = "cbf0",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0},
    .DataNum = 1,
    .Action = NULL,
  },
  {
    .Name = "cpubf1",
    .SaveName = "cbf1",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0},
    .DataNum = 1,
    .Action = NULL,
  },
  {
    .Name = "cpubf2",
    .SaveName = "cbf2",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0},
    .DataNum = 1,
    .Action = NULL,
  },
  {
    .Name = "cpubf3",
    .SaveName = "cbf3",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0},
    .DataNum = 1,
    .Action = NULL,
  },
  {
    .Name = "cpubf4",
    .SaveName = "cbf4",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0},
    .DataNum = 1,
    .Action = NULL,
  },
  {
    .Name = "gpubf",
    .SaveName = "gbf",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0},
    .DataNum = 1,
    .Action = NULL,
  },
  {
    .Name = "thm_dbg",
    .SaveName = "tmd",
    .Valid = LPDC_FEA_TRUE,
    .Data = {LPDC_TMD_GROUP_DATA},
    .DataNum = 1,
    .Action = NULL,
    .Group = xloader_tmd_group,
    .GroupSize = ARRAY_SIZE(xloader_tmd_group),
    .SaveShift = XCPU_THERMAL_SHIFT,
  },
};

struct _fea_item LpdcXctrlCpuFea3[] = {
  {
    .Name = "dsuvoltbias1",
    .SaveName = "dsuvb1",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0,0,0,0,0,0},
    .DataNum = 10,
    .Action = NULL,
  },
  {
    .Name = "dsuvoltbias2",
    .SaveName = "dsuvb2",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0,0,0,0,0,0},
    .DataNum = 10,
    .Action = NULL,
  },
};

struct _fea_item LpdcXctrlCpuFea4[] = {
  {
    .Name = "cpulvoltbias1",
    .SaveName = "clvb1",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0,0,0,0,0,0},
    .DataNum = 10,
    .Action = NULL,
  },
  {
    .Name = "cpulvoltbias2",
    .SaveName = "clvb2",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0,0,0,0,0,0},
    .DataNum = 10,
    .Action = NULL,
  },
};
struct _fea_item LpdcXctrlCpuFea5[] = {
  {
    .Name = "cpumvoltbias1",
    .SaveName = "cmvb1",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0,0,0,0,0,0},
    .DataNum = 10,
    .Action = NULL,
  },
  {
    .Name = "cpumvoltbias2",
    .SaveName = "cmvb2",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0,0,0,0,0,0},
    .DataNum = 10,
    .Action = NULL,
  },
};
struct _fea_item LpdcXctrlCpuFea6[] = {
  {
    .Name = "cpumvoltbias3",
    .SaveName = "cmvb3",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0,0,0,0,0,0},
    .DataNum = 10,
    .Action = NULL,
  },
  {
    .Name = "cpubvoltbias3",
    .SaveName = "cbvb3",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0,0,0,0,0,0},
    .DataNum = 10,
    .Action = NULL,
  },
};
struct _fea_item LpdcXctrlCpuFea7[] = {
  {
    .Name = "cpubvoltbias1",
    .SaveName = "cbvb1",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0,0,0,0,0,0},
    .DataNum = 10,
    .Action = NULL,
  },
  {
    .Name = "cpubvoltbias2",
    .SaveName = "cbvb2",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0,0,0,0,0,0},
    .DataNum = 10,
    .Action = NULL,
  },
};
struct _fea_item LpdcXctrlCpuFea8[] = {
  {
    .Name = "cpulvoltbiasm1",
    .SaveName = "clvbm1",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0,0,0,0,0,0},
    .DataNum = 10,
    .Action = NULL,
  },
  {
    .Name = "cpumvoltbiasm1",
    .SaveName = "cmvbm1",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0,0,0,0,0,0},
    .DataNum = 10,
    .Action = NULL,
  },
};
struct _fea_item LpdcXctrlCpuFea9[] = {
  {
    .Name = "gpuvoltbias1",
    .SaveName = "gvb1",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0,0,0,0,0,0},
    .DataNum = 10,
    .Action = NULL,
  },
  {
    .Name = "gpuvoltbias2",
    .SaveName = "gvb2",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0,0,0,0,0,0},
    .DataNum = 10,
    .Action = NULL,
  },
};

struct _fea_item LpdcXctrlCpuFea10[] = {
  {
    .Name = "gpumvoltbias1",
    .SaveName = "gvb3",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0,0,0,0,0,0},
    .DataNum = 10,
    .Action = NULL,
  },
  {
    .Name = "gpumvoltbias2",
    .SaveName = "gvb4",
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0,0,0,0,0,0,0,0,0,0},
    .DataNum = 10,
    .Action = NULL,
  },
};

struct _fea_item LpdcXctrlCpuFea11[] = {
  {
    .Name = "cbusy_pri",
    .SaveName = XCPU_CBUSY_PRI_MAP_NAME,
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0x0},
    .DataNum = 1,
    .Action = NULL,
  },
  {
    .Name = "cbusy_offset",
    .SaveName = XCPU_CBUSY_OFF_MAP_NAME,
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0x0},
    .DataNum = 1,
    .Action = NULL,
  },
  {
    .Name = "cbusy_disable",
    .SaveName = XCPU_CBUSY_DIS_NAME,
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0x3},
    .DataNum = 1,
    .Action = NULL,
  },
  {
    .Name = "cbusy_thres",
    .SaveName = XCPU_CBUSY_THR_NAME,
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0x0},
    .DataNum = 1,
    .Action = NULL,
  },
  {
    .Name = "idle_wa_x",
    .SaveName = XCPU_IDLE_WA_NAME,
    .Valid = FEA_DEFAULT_PROP,
    .Data = {0x0},
    .DataNum = 1,
    .Action = NULL,
  },
};

#endif
