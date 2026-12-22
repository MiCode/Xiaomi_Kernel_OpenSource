/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */
#ifndef __SYS_PERI_RST_H__
#define __SYS_PERI_RST_H__

#define PERI_BM 0xFFFF
#define PERI_BM_SHIFT 16

enum master_bit {
	MASTER_CPU = 0,
	MASTER_GPU = 1,
	MASTER_MEDIA1 = 2,
	MASTER_MAX = 3,
};
#endif
