// SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note
/*
 * Copyright (C) 2022-2026 XiaoMi, Inc.
 * Licensed under the Apache License, Version 2.0 (the "License").
 */
#include <mali_kbase.h>
#include <sys_ctrl.h>
#include <fcm_acpu_address_map.h>
#include <mali_kbase_xr_pg.h>

#define PG_REG_ADDR_NE (ACPU_LMS_SYS_CTRL + SYS_CTRL_SC_REG_USEC7)
#define PG_REG_ADDR_CORE (ACPU_LMS_SYS_CTRL + SYS_CTRL_SC_REG_USEC8)
#define PG_REG_SIZE 4
#define PG_NE_VALUE_MASK 0xFF00
#define PG_NE_VALUE_SHIFT 8
#define PG_CORE_VALUE_MASK 0xFFFF

#define MAX_CORE_NUM 16
#define MAX_NE_NUM 8

enum core_id {
	CORE0  = 0,
	CORE1  = 1,
	CORE2  = 2,
	CORE3  = 4,
	CORE4  = 5,
	CORE5  = 6,
	CORE6  = 8,
	CORE7  = 9,
	CORE8  = 10,
	CORE9  = 16,
	CORE10 = 17,
	CORE11 = 18,
	CORE12 = 20,
	CORE13 = 21,
	CORE14 = 22,
	CORE15 = 26
};
// Expected good core mask
#define CORE_MASK 0x4770777
// Expected good NE core mask
#define NE_CORE_MASK 0x370111
#define BITS_PER_U64 (sizeof(u64) * 8)

struct pg_core_map {
	int bad_core_id;
	int bad_ne_id;
	u64 core_mask;
};

/*
 * GPU PG Strategy 14 Cores (including 7 NE cores):
 *
 * 1: NE cores (6,12,13) good + one bad non-NE core (7/8/15)
 *   Disable core 6 and the bad non-NE core
 *
 * 2: One bad NE core (6/12/13) + non-NE cores (7,8,15) good
 *   Disable core 7 and the bad NE core
 *
 * 3: One bad NE core (6/12/13) + one bad non-NE core (7/8/15)
 *   Disable both bad cores
 *
 * Result: All cases yield 14 cores (7 NE cores active)
 */

static const struct pg_core_map core_cutting_map[] = {
	// one ee core bad
	{ CORE7, -1, 0x4770477 },
	{ CORE8, -1, 0x4770277 },
	{ CORE15, -1, 0x770677 },
	// one ne core bad
	{ -1, CORE6,  0x4770477 },
	{ -1, CORE12, 0x4670577 },
	{ -1, CORE13, 0x4570577 }
};

static int kbase_xr_read_pg_value(struct kbase_device *kbdev, u16 *core_value, u8 *ne_value)
{
	void *vaddr = NULL;
	uint32_t pg_reg_val = 0;

	vaddr = ioremap(PG_REG_ADDR_CORE, PG_REG_SIZE);
	if (!vaddr) {
		dev_err(kbdev->dev, "Get pg ioremap core failed.");
		return -ENOMEM;
	}

	pg_reg_val = readl(vaddr);
	*core_value = pg_reg_val & PG_CORE_VALUE_MASK;
	iounmap(vaddr);

	vaddr = ioremap(PG_REG_ADDR_NE, PG_REG_SIZE);
	if (!vaddr) {
		dev_err(kbdev->dev, "Get pg ioremap ne failed.");
		return -ENOMEM;
	}

	pg_reg_val = readl(vaddr);
	*ne_value = (pg_reg_val & PG_NE_VALUE_MASK) >> PG_NE_VALUE_SHIFT;
	iounmap(vaddr);

	return 0;
}

int kbase_xr_get_pg_info(struct kbase_device *kbdev, u64 *core_mask, u64 *ne_mask)
{
	int i = 0;
	u16 core_value = 0;
	u8 ne_value = 0;
	int ret = 0;
	int bad_core_id = -1;
	int bad_ne_id = -1;
	int bad_core_count = 0;
	u64 missing_cores = 0;

	// Bit in coremask for all ee cores.
	u8 core_trans_table[MAX_CORE_NUM] = {
		CORE0, CORE1, CORE2, CORE3, CORE4, CORE5, CORE6, CORE7,
		CORE8, CORE9, CORE10, CORE11, CORE12, CORE13, CORE14, CORE15
	};
	// Bit in nemask for all ne cores.
	u8 ne_trans_table[MAX_NE_NUM] = {
		CORE0, CORE3, CORE6, CORE9, CORE10, CORE11, CORE12, CORE13
	};

	ret = kbase_xr_read_pg_value(kbdev, &core_value, &ne_value);
	if (ret) {
		dev_err(kbdev->dev, "Get pg value failed");
		return ret;
	}
	dev_info(kbdev->dev, "Get pg value core: 0x%04x, ne: 0x%02x\n", core_value, ne_value);

	if (core_value == PG_CORE_VALUE_MASK && ne_value == (PG_NE_VALUE_MASK >> PG_NE_VALUE_SHIFT)) {
		*core_mask = CORE_MASK;
		*ne_mask = NE_CORE_MASK;
		return 0;
	}

	*core_mask = 0;
	for (i = 0; i < MAX_CORE_NUM; i++) {
		if ((core_value >> i) & 0x1) {
			*core_mask |= (1ULL << core_trans_table[i]);
		}
	}

	for (i = 0; i < MAX_NE_NUM; i++) {
		// check ne value
		if (!((ne_value >> i) & 0x1)) {
			*core_mask &= ~(1ULL << ne_trans_table[i]);
		}
	}

	missing_cores = CORE_MASK & ~(*core_mask);
	for (i = 0; i < BITS_PER_U64; i++) {
		if (missing_cores & (1ULL << i)) {
			bad_core_count++;
			if (bad_core_count > 2) {
				dev_err(kbdev->dev, "Too many bad cores:%d, cannot proceed.", bad_core_count);
				return -EINVAL;
			}
			if (i == CORE7 || i == CORE8 || i == CORE15) {
				bad_core_id = i;
			} else if (i == CORE6 || i == CORE12 || i == CORE13) {
				bad_ne_id = i;
			} else {
				dev_err(kbdev->dev, "Non-cutting core %d is faulty, cannot proceed", i);
				return -EINVAL;
			}
		}
	}

	for (i = 0; i < ARRAY_SIZE(core_cutting_map); i++) {
		if (core_cutting_map[i].bad_core_id == bad_core_id &&
			core_cutting_map[i].bad_ne_id == bad_ne_id) {
			*core_mask = core_cutting_map[i].core_mask;
			break;
		}
	}
	*ne_mask = *core_mask & NE_CORE_MASK;

	dev_info(kbdev->dev, "Final masks - core: 0x%llx, ne: 0x%llx", *core_mask, *ne_mask);
	return ret;
}