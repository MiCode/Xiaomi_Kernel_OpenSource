/*
Copyright (c) 2013-2016 Intel Corporation.

SPDX-License-Identifier: BSD-2-Clause-Patent

 */
#ifndef _LPDC_ITEM_MAP_H_
#define _LPDC_ITEM_MAP_H_

#include "lpdc/lpdc_item.h"
#include "lpdc/lpdc_def.h"
#include "lpdc/lpdc_base.h"
#include "lpdc/LpdcFeaKernel.h"
#include "lpdc/LpdcFeaLpcore.h"
#include "lpdc/LpdcFeaSensorhub.h"
#include "lpdc/LpdcFeaXctrlCpu.h"
#include "lpdc/LpdcFeaXloader.h"

#ifndef ARRAY_SIZE
#define ARRAY_SIZE(Array)  (sizeof (Array) / sizeof ((Array)[0]))
#endif

struct lpdc_item LpdcItemMap[] = {
	{
		.NvName = "sensorhub_1",
		.NvId = 8,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_SENSORHUB,
		.GrpNum = ARRAY_SIZE(LpdcSensorhubFea0),
		.Grp = LpdcSensorhubFea0,
	},
	{
		.NvName = "lpcore_0",
		.NvId = 9,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_LPCORE,
		.GrpNum = ARRAY_SIZE(LpdcLpcoreFea0),
		.Grp = LpdcLpcoreFea0,
	},
	{
		.NvName = "lpcore_1",
		.NvId = 10,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_LPCORE,
		.GrpNum = ARRAY_SIZE(LpdcLpcoreFea1),
		.Grp = LpdcLpcoreFea1,
	},
	{
		.NvName = "kernel_0",
		.NvId = 11,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_KERNEL,
		.GrpNum = ARRAY_SIZE(LpdcKernelFea0),
		.Grp = LpdcKernelFea0,
	},
	{
		.NvName = "kernel_1",
		.NvId = 12,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_KERNEL,
		.GrpNum = ARRAY_SIZE(LpdcKernelFea1),
		.Grp = LpdcKernelFea1,
	},
	{
		.NvName = "xctrlcpu_0",
		.NvId = 13,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_XCTRLCPU,
		.GrpNum = ARRAY_SIZE(LpdcXctrlCpuFea0),
		.Grp = LpdcXctrlCpuFea0,
	},
	{
		.NvName = "xctrlcpu_1",
		.NvId = 14,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_XCTRLCPU,
		.GrpNum = ARRAY_SIZE(LpdcXctrlCpuFea1),
		.Grp = LpdcXctrlCpuFea1,
	},

	{
		.NvName = "xctrlcpu_2",
		.NvId = 15,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_XCTRLCPU,
		.GrpNum = ARRAY_SIZE(LpdcXctrlCpuFea2),
		.Grp = LpdcXctrlCpuFea2,
	},
	{
		.NvName = "xctrlcpu_3",
		.NvId = 16,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_XCTRLCPU,
		.GrpNum = ARRAY_SIZE(LpdcXctrlCpuFea3),
		.Grp = LpdcXctrlCpuFea3,
	},
	{
		.NvName = "xctrlcpu_4",
		.NvId = 17,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_XCTRLCPU,
		.GrpNum = ARRAY_SIZE(LpdcXctrlCpuFea4),
		.Grp = LpdcXctrlCpuFea4,
	},

	{
		.NvName = "xctrlcpu_5",
		.NvId = 18,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_XCTRLCPU,
		.GrpNum = ARRAY_SIZE(LpdcXctrlCpuFea5),
		.Grp = LpdcXctrlCpuFea5,
	},
	{
		.NvName = "xctrlcpu_6",
		.NvId = 19,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_XCTRLCPU,
		.GrpNum = ARRAY_SIZE(LpdcXctrlCpuFea6),
		.Grp = LpdcXctrlCpuFea6,
	},
	{
		.NvName = "xctrlcpu_7",
		.NvId = 20,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_XCTRLCPU,
		.GrpNum = ARRAY_SIZE(LpdcXctrlCpuFea7),
		.Grp = LpdcXctrlCpuFea7,
	},
	{
		.NvName = "xctrlcpu_8",
		.NvId = 21,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_XCTRLCPU,
		.GrpNum = ARRAY_SIZE(LpdcXctrlCpuFea8),
		.Grp = LpdcXctrlCpuFea8,
	},
	{
		.NvName = "xctrlcpu_9",
		.NvId = 22,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_XCTRLCPU,
		.GrpNum = ARRAY_SIZE(LpdcXctrlCpuFea9),
		.Grp = LpdcXctrlCpuFea9,
	},
	{
		.NvName = "xctrlcpu_10",
		.NvId = 23,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_XCTRLCPU,
		.GrpNum = ARRAY_SIZE(LpdcXctrlCpuFea10),
		.Grp = LpdcXctrlCpuFea10,
	},
	{
		.NvName = "xctrlcpu_11",
		.NvId = 35,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_XCTRLCPU,
		.GrpNum = ARRAY_SIZE(LpdcXctrlCpuFea11),
		.Grp = LpdcXctrlCpuFea11,
	},
	{
		.NvName = "xloader_0",
		.NvId = 30,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_XLOADER,
		.GrpNum = ARRAY_SIZE(LpdcXloaderFea0),
		.Grp = LpdcXloaderFea0,
	},
	{
		.NvName = "xloader_1",
		.NvId = 31,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_XLOADER,
		.GrpNum = ARRAY_SIZE(LpdcXloaderFea1),
		.Grp = LpdcXloaderFea1,
	},
	{
		.NvName = "xloader_2",
		.NvId = 32,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_XLOADER,
		.GrpNum = ARRAY_SIZE(LpdcXloaderFea2),
		.Grp = LpdcXloaderFea2,
	},
	{
		.NvName = "xloader_3",
		.NvId = 33,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_XLOADER,
		.GrpNum = ARRAY_SIZE(LpdcXloaderFea3),
		.Grp = LpdcXloaderFea3,
	},
	{
		.NvName = "xloader_4",
		.NvId = 34,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_XLOADER,
		.GrpNum = ARRAY_SIZE(LpdcXloaderFea4),
		.Grp = LpdcXloaderFea4,
	},
	{
		.NvName = "lpcore_2",
		.NvId = 36,
		.Valid = ITEM_DEFAULT_PROP,
		.GrpId = LPDC_GROUP_LPCORE,
		.GrpNum = ARRAY_SIZE(LpdcLpcoreFea2),
		.Grp = LpdcLpcoreFea2,
	},
};
#endif
