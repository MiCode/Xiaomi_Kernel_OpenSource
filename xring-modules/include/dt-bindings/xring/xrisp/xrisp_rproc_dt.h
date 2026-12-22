/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */


#ifndef __XRING_RPROC_DT_H__
#define __XRING_RPROC_DT_H__

#define RPROC_MEM_TYPE_RESVERED		0 /* support bypass iommu eg: resvered mem */
#define RPROC_MEM_TYPE_DMABUF		1
#define RPROC_MEM_TYPE_EMBEDDED		2 /* support bypass iommu eg: llram */
#define RPROC_MEM_TYPE_EXTRA		3 /* support bypass iommu eg: dfx mem, ocm */
#define RPROC_MEM_TYPE_CMA		4
#define RPROC_MEM_TYPE_MAX		5

#endif //__XRING_RPROC_DT_H__
