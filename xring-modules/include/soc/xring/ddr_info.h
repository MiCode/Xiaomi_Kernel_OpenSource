/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */
#ifndef __DDR_INFO_H__
#define __DDR_INFO_H__

struct ddr_info {
	unsigned char rank_num;
	unsigned char vendor;
	unsigned char capacity;
	unsigned char width_type;
	unsigned char dram_type;
};

int get_ddr_info(struct ddr_info *info);

#endif
