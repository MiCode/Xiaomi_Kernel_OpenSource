/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 */
#ifndef __CPU_TOPOLOGY__
#define __CPU_TOPOLOGY__

#define PLAT_LIT_CORE_COUNT     4
#define PLAT_MID_CORE_COUNT     4
#define PLAT_BIG_CORE_COUNT     2
#define PLAT_CORE_COUNT         (PLAT_LIT_CORE_COUNT + \
                                 PLAT_MID_CORE_COUNT + PLAT_BIG_CORE_COUNT)

#define PLAT_LIT_ID_START      0
#define PLAT_MID_ID_START      (PLAT_LIT_ID_START + PLAT_LIT_CORE_COUNT)
#define PLAT_BIG_ID_START      (PLAT_MID_ID_START + PLAT_MID_CORE_COUNT)

#define PLAT_LIT_ID_MASK      (((1ULL << PLAT_LIT_CORE_COUNT) - 1) << PLAT_LIT_ID_START)
#define PLAT_MID_ID_MASK      (((1ULL << PLAT_MID_CORE_COUNT) - 1) << PLAT_MID_ID_START)
#define PLAT_BIG_ID_MASK      (((1ULL << PLAT_BIG_CORE_COUNT) - 1) << PLAT_BIG_ID_START)
#define PLAT_ALL_ID_MASK      ((1ULL << PLAT_CORE_COUNT) - 1)

#endif
