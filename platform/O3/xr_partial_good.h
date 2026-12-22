/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 */
#ifndef __XR_PARTIAL_GOOD__
#define __XR_PARTIAL_GOOD__
#include "sys_ctrl.h"
#include "fcm_acpu_address_map.h"

#define ACPU_SCTRL6_ADDR (ACPU_LMS_SYS_CTRL + SYS_CTRL_SC_REG_USEC6)
#define ACPU_SCTRL7_ADDR (ACPU_LMS_SYS_CTRL + SYS_CTRL_SC_REG_USEC7)
#define ACPU_SCTRL8_ADDR (ACPU_LMS_SYS_CTRL + SYS_CTRL_SC_REG_USEC8)

typedef union {
	uint32_t val;
	struct {
		uint32_t hpm: 2;
		uint32_t reserve1: 1;
		uint32_t npu_partial_good: 4;
		uint32_t slc_partial_good: 3;
		uint32_t reserve2: 6;
		uint32_t bitmask: 16;
	} reg;
} sctrl6_para;

typedef union {
	uint32_t val;
	struct {
		uint32_t cpu_partial_good: 6;
		uint32_t cme_partial_good: 2;
		uint32_t gpune_partial_good: 8;
		uint32_t bitmask: 16;
	} reg;
} sctrl7_para;

typedef union {
	uint32_t val;
	struct {
		uint32_t gpu_partial_good: 16;
		uint32_t bitmask: 16;
	} reg;
} sctrl8_para;

#endif
