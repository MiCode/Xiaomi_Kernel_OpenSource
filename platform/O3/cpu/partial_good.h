/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 */
#ifndef __PARTIAL_GOOD__
#define __PARTIAL_GOOD__
#include "cpu_topology.h"

struct cpu_partial_good_info {
	uint64_t cpu_mask;
	uint16_t cme_mask;
	uint16_t _resv0;
	uint32_t _resv1;
};

#endif
