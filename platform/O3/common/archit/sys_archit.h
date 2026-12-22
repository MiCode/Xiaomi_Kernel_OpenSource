/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */
#ifndef __SYS_ARCHIT_H__
#define __SYS_ARCHIT_H__

#define AIU_NONEXISTENT_ID	17

#define aiu_hw_id_to_logical_id(id) (((uint8_t)(id) > AIU_NONEXISTENT_ID) ? ((uint8_t)(id)-1) : (uint8_t)(id))

enum SUBSYS_ID {
	PERI_SUBSYS    = 0,
	AIU_SUBSYS     = 1,
	SUBSYS_NUM_MAX = 2,
};

enum AIU_ID {
	AIU_ID0  = 0,
	AIU_ID1  = 1,
	AIU_ID2  = 2,
	AIU_ID3  = 3,
	AIU_ID4  = 4,
	AIU_ID5  = 5,
	AIU_ID6  = 6,
	AIU_ID7  = 7,
	AIU_ID8  = 8,
	AIU_ID9  = 9,
	AIU_ID10 = 10,
	AIU_ID11 = 11,
	AIU_ID12 = 12,
	AIU_ID13 = 13,
	AIU_ID14 = 14,
	AIU_ID15 = 15,
	AIU_ID16 = 16,
	AIU_ID17 = 17,
	AIU_ID18 = 18,
	AIU_ID19 = 19,
	AIU_ID_MAX = 20,
};

#endif
