/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2022-2024 XiaoMi, Inc.
 *
 * Description: ras driver
 */

#ifndef __PLAT_RAS_H__
#define __PLAT_RAS_H__

typedef union {
	struct {
		u64 serr:8;          //SERR, bits [7:0]
		u64 ierr:8;          //IERR, bits [15:8]
		u64 resv1:3;         //Bits [18:16], reserved
		u64 ci:1;            //CI, bit [19]
		u64 uet:2;           //UET, bits [21:20]
		u64 pn:1;            //PN, bit [22]
		u64 de:1;            //DE, bit [23]
		u64 ce:2;            //CE, bits [25:24]
		u64 mv:1;            //MV, bit [26]
		u64 of:1;            //OF, bit [27]
		u64 er:1;            //ER, bit [28]
		u64 ue:1;            //UE, bit [29]
		u64 v:1;             //V, bit [30]
		u64 av:1;            //AV, bit [31]
		u64 resv0:32;        //Bits [63:32] ,reserved
	};
	u64 raw;
} ras_err_status_reg_t;

void ras_pseudo_fault_generate(u32 err_selr_id, u32 err_type);
void ras_smc_interrupt_op(u64 op, u64 intr);

#endif
