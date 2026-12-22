/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2023-2023 XRing Technologies Co., Ltd.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#ifndef _DPU_HW_OBUF_H_
#define _DPU_HW_OBUF_H_

#include "dpu_hw_obuf_extra.h"

/* obuffer_parms - obuffer paramters for configure */
struct obuf_parms {
	/* obuffer low level */
	uint16_t core_dfc_l_thre_buf;
	/* obuffer high level */
	uint16_t core_dfc_h_thre_buf;
	/* urgent level enable : 0- off, 1-on */
	uint8_t core_urgent_vld_en_buf;
	/* urgent low level */
	uint16_t core_urgent_l_thre_buf;
	/* urgent high level */
	uint16_t core_urgent_h_thre_buf;
	/* obuffer dpu dvfs low level */
	uint16_t core_dpu_dvfs_l_thre_buf;
	/* obuffer dpu dvfs high level */
	uint16_t core_dpu_dvfs_h_thre_buf;
	uint16_t core_obuf_lvl_thre_buf0;
	uint16_t core_obuf_lvl_thre_buf1;
	uint16_t core_obuf_lvl_thre_buf2;
	uint16_t core_obuf_th_buf;
	/* underflow = h, if obuffer low level < this value */
	uint16_t obuf_near_empty;
	/* side by side en */
	uint8_t split_en;
	/* mem sd: 0- by hardware, 1- by software */
	uint8_t core_mem_lp_auto_en_buf;
	/* bit i means mem i is used or not used */
	uint32_t obufen;
	/* obuffer enable : 0- Disable, 1- Enable */
	uint8_t core_fm_timing_en;
	/* obuf id */
	uint32_t obuf_id;
	/* obuf perf stat debug */
	uint32_t cnt_max0;
	uint32_t cnt_max1;
	int stat_sel0;
	int stat_sel1;
};

#endif /* _DPU_HW_OBUF_H_ */
