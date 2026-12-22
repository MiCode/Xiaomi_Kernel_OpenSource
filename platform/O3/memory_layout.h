/* SPDX-License-Identifier: GPL-2.0 */

#ifndef __MEMORY_LAYOUT_H__
#define __MEMORY_LAYOUT_H__

#define XR_OFFSET                       32
#define XR_APPEND(high, low)            (((unsigned long long)(high) << XR_OFFSET) | (low))

#define XR_CMA_MEM_SIZE 0x6c00000

#define XR_ADSP_RUN_MEM_BASE_HIGH                  0x0
#define XR_ADSP_RUN_MEM_BASE_LOW                   0x370a0000
#define XR_ADSP_RUN_MEM_BASE                       XR_APPEND(XR_ADSP_RUN_MEM_BASE_HIGH, XR_ADSP_RUN_MEM_BASE_LOW)

#define XR_ADSP_SHARE_MEM_BASE_LOW                 0x3d2a0000

#define XR_BL2_MEM_BASE_LOW                        0x5f800000

#include "asic/memory_layout.h"

#endif
