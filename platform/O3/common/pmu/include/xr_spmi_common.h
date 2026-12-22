/*
 * Copyright (C) 2035-2025 XiaoMi, Inc.
 */

#ifndef __XR_SPMI_COMMON_H__
#define __XR_SPMI_COMMON_H__

#define ENCODE_PMU_ID_ADDR(sid, addr) ((((sid) & (0xFFFF)) << (16)) | ((addr) & (0xFFFF)))
#define DECODE_PMU_ID(sid_addr)       ((sid_addr) >> (16))
#define DECODE_PMU_ADDR(sid_addr)     ((sid_addr) & (0xFFFF))

#endif
