// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2026-2026 XRing Technologies Co., Ltd.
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

#include "dpu_hw_noc_ub_dump.h"
#include "dpu_addr_map.h"

/* NOC errlog */
#define NOC_ERRLOG_BASE   0x1C000
#define SERVICE_ERRVLD    0x0C
#define SERVICE_ERRCLR    0x10
#define SERVICE_ERRLOG0   0x14
#define SERVICE_ERRLOG1   0x18
#define SERVICE_ERRLOG3   0x20
#define SERVICE_ERRLOG4   0x24
#define SERVICE_ERRLOG5   0x28
#define SERVICE_ERRLOG6   0x2C
#define SERVICE_ERRLOG7   0x30
#define ERRCLR            0x1

/* UB PAXC instance bases */
#define UB_PAXC_DISP_0    0x00048000
#define UB_PAXC_DISP_1    0x0004C000

/* UB AA instance bases */
#define UB_AA_DISP0_PDS   0x00040000
#define UB_AA_DISP1_PDS   0x00044000
#define UB_AA_DISP0_PDM   0x01D50000
#define UB_AA_DISP1_PDM   0x01D54000

/* PAXC registers */
#define NUB_TPAC_INTR_ERR_INT_STATUS  0x120C
#define NUB_TPAC_INTR_ERR_INT_RAW     0x1200
#define NUB_TPAC_ERR0                 0x0700
#define NUB_TPAC_ERR1                 0x0704
#define NUB_TPAC_ERR3                 0x070C
#define ERR6_7_BASE_0                 0x0718
#define ERR6_7_BASE_1                 0x071C
#define ERR13_14_BASE_0               0x0734
#define ERR13_14_BASE_1               0x0738
#define NUB_TPAC_ERR15                0x073C
#define NUB_TPAC_ERR16                0x0740
#define NUB_TPAC_ERR18                0x0748
#define NUB_TPAC_ERR19                0x074C
#define ERR20_21_BASE_0               0x0750
#define ERR20_21_BASE_1               0x0754

/* AA registers */
#define AA_COMMON_AA_INTR_INT_STATUS  0x01B0
#define AA_COMMON_AA_INTR_INT_RAW     0x01A4
#define AA_COMMON_PD_REQ_DFX_0        0x012C
#define AA_COMMON_PD_REQ_DFX_1        0x0130
#define AA_COMMON_PD_REQ_DFX_2        0x0134
#define AA_COMMON_PD_REQ_DFX_3        0x0138
#define AA_COMMON_PD_CRSP_DFX_0       0x014C
#define AA_COMMON_PD_CRSP_DFX_1       0x0150
#define AA_COMMON_PD_CRSP_DFX_2       0x0154
#define AA_COMMON_PD_SRSP_DFX_0       0x0158
#define AA_COMMON_PD_SRSP_DFX_1       0x015C
#define AA_COMMON_PD_SRSP_DFX_2       0x0160
#define AA_COMMON_PD_WDAT_DFX_0       0x0164
#define AA_COMMON_PD_WDAT_DFX_1       0x0168
#define AA_COMMON_PD_WDAT_DFX_2       0x016C
#define AA_COMMON_PD_RDAT_DFX_0       0x0170
#define AA_COMMON_PD_RDAT_DFX_1       0x0174
#define AA_COMMON_PD_RDAT_DFX_2       0x0178
#define AA_COMMON_AA_DFX_1            0x01A0

static const u32 g_paxc_bases[] = { UB_PAXC_DISP_0, UB_PAXC_DISP_1 };
static const u32 g_aa_bases[] = { UB_AA_DISP0_PDS, UB_AA_DISP1_PDS,
				  UB_AA_DISP0_PDM, UB_AA_DISP1_PDM };

static void dpu_hw_paxc_dump_one(u32 base)
{
	u32 status;

	status = DPU_REG_READ_BARE(&g_dpu_hw, base + NUB_TPAC_INTR_ERR_INT_STATUS);
	if (!status)
		return;

	DPU_WARN("[xr_huf] PAXC err at base 0x%x: pct_tmo=0x%x\n", base, status);

	DPU_WARN("[xr_huf] nup_tgtid:0x%x nup_srcid:0x%x nup_opc:0x%x\n",
		DPU_REG_READ_BARE(&g_dpu_hw, base + NUB_TPAC_ERR0),
		DPU_REG_READ_BARE(&g_dpu_hw, base + NUB_TPAC_ERR1),
		DPU_REG_READ_BARE(&g_dpu_hw, base + NUB_TPAC_ERR3));

	DPU_WARN("[xr_huf] nup_addrl:0x%x nup_addrh:0x%x nup_userl:0x%x nup_userh:0x%x\n",
		DPU_REG_READ_BARE(&g_dpu_hw, base + ERR6_7_BASE_0),
		DPU_REG_READ_BARE(&g_dpu_hw, base + ERR6_7_BASE_1),
		DPU_REG_READ_BARE(&g_dpu_hw, base + ERR13_14_BASE_0),
		DPU_REG_READ_BARE(&g_dpu_hw, base + ERR13_14_BASE_1));

	DPU_WARN("[xr_huf] cup_tgtid:0x%x cup_srcid:0x%x cup_opc:0x%x cup_resperr:0x%x\n",
		DPU_REG_READ_BARE(&g_dpu_hw, base + NUB_TPAC_ERR15),
		DPU_REG_READ_BARE(&g_dpu_hw, base + NUB_TPAC_ERR16),
		DPU_REG_READ_BARE(&g_dpu_hw, base + NUB_TPAC_ERR18),
		DPU_REG_READ_BARE(&g_dpu_hw, base + NUB_TPAC_ERR19));

	DPU_WARN("[xr_huf] cup_rsvdcl:0x%x cup_rsvdch:0x%x\n",
		DPU_REG_READ_BARE(&g_dpu_hw, base + ERR20_21_BASE_0),
		DPU_REG_READ_BARE(&g_dpu_hw, base + ERR20_21_BASE_1));

	DPU_REG_WRITE_BARE(&g_dpu_hw, base + NUB_TPAC_INTR_ERR_INT_RAW, status);
}

static void dpu_hw_aa_dump_one(u32 base)
{
	u32 status;

	status = DPU_REG_READ_BARE(&g_dpu_hw, base + AA_COMMON_AA_INTR_INT_STATUS);
	if (!status)
		return;

	DPU_WARN("[xr_huf] AA err at base 0x%x: aa_error_status=0x%x\n", base, status);

	DPU_WARN("[xr_huf] pd_req_dfx: 0x%x 0x%x 0x%x 0x%x\n",
		DPU_REG_READ_BARE(&g_dpu_hw, base + AA_COMMON_PD_REQ_DFX_0),
		DPU_REG_READ_BARE(&g_dpu_hw, base + AA_COMMON_PD_REQ_DFX_1),
		DPU_REG_READ_BARE(&g_dpu_hw, base + AA_COMMON_PD_REQ_DFX_2),
		DPU_REG_READ_BARE(&g_dpu_hw, base + AA_COMMON_PD_REQ_DFX_3));

	DPU_WARN("[xr_huf] pd_crsp_dfx: 0x%x 0x%x 0x%x\n",
		DPU_REG_READ_BARE(&g_dpu_hw, base + AA_COMMON_PD_CRSP_DFX_0),
		DPU_REG_READ_BARE(&g_dpu_hw, base + AA_COMMON_PD_CRSP_DFX_1),
		DPU_REG_READ_BARE(&g_dpu_hw, base + AA_COMMON_PD_CRSP_DFX_2));

	DPU_WARN("[xr_huf] pd_srsp_dfx: 0x%x 0x%x 0x%x\n",
		DPU_REG_READ_BARE(&g_dpu_hw, base + AA_COMMON_PD_SRSP_DFX_0),
		DPU_REG_READ_BARE(&g_dpu_hw, base + AA_COMMON_PD_SRSP_DFX_1),
		DPU_REG_READ_BARE(&g_dpu_hw, base + AA_COMMON_PD_SRSP_DFX_2));

	DPU_WARN("[xr_huf] pd_wdat_dfx: 0x%x 0x%x 0x%x\n",
		DPU_REG_READ_BARE(&g_dpu_hw, base + AA_COMMON_PD_WDAT_DFX_0),
		DPU_REG_READ_BARE(&g_dpu_hw, base + AA_COMMON_PD_WDAT_DFX_1),
		DPU_REG_READ_BARE(&g_dpu_hw, base + AA_COMMON_PD_WDAT_DFX_2));

	DPU_WARN("[xr_huf] pd_rdat_dfx: 0x%x 0x%x 0x%x\n",
		DPU_REG_READ_BARE(&g_dpu_hw, base + AA_COMMON_PD_RDAT_DFX_0),
		DPU_REG_READ_BARE(&g_dpu_hw, base + AA_COMMON_PD_RDAT_DFX_1),
		DPU_REG_READ_BARE(&g_dpu_hw, base + AA_COMMON_PD_RDAT_DFX_2));

	DPU_WARN("[xr_huf] pd_pwr_dfx: 0x%x\n",
		DPU_REG_READ_BARE(&g_dpu_hw, base + AA_COMMON_AA_DFX_1));

	DPU_REG_WRITE_BARE(&g_dpu_hw, base + AA_COMMON_AA_INTR_INT_RAW, status);
}

void dpu_hw_noc_errlog_dump(void)
{
	u32 errvld, errlog0, errlog1, errlog3, errlog4, errlog5, errlog6, errlog7;

	errvld  = DPU_REG_READ_BARE(&g_dpu_hw, NOC_ERRLOG_BASE + SERVICE_ERRVLD);
	errlog0 = DPU_REG_READ_BARE(&g_dpu_hw, NOC_ERRLOG_BASE + SERVICE_ERRLOG0);
	errlog1 = DPU_REG_READ_BARE(&g_dpu_hw, NOC_ERRLOG_BASE + SERVICE_ERRLOG1);
	errlog3 = DPU_REG_READ_BARE(&g_dpu_hw, NOC_ERRLOG_BASE + SERVICE_ERRLOG3);
	errlog4 = DPU_REG_READ_BARE(&g_dpu_hw, NOC_ERRLOG_BASE + SERVICE_ERRLOG4);
	errlog5 = DPU_REG_READ_BARE(&g_dpu_hw, NOC_ERRLOG_BASE + SERVICE_ERRLOG5);
	errlog6 = DPU_REG_READ_BARE(&g_dpu_hw, NOC_ERRLOG_BASE + SERVICE_ERRLOG6);
	errlog7 = DPU_REG_READ_BARE(&g_dpu_hw, NOC_ERRLOG_BASE + SERVICE_ERRLOG7);

	DPU_WARN("[xr_noc] errvld=0x%x errlog0=0x%x errlog1=0x%x errlog3=0x%x "
		 "errlog4=0x%x errlog5=0x%x errlog6=0x%x errlog7=0x%x\n",
		 errvld, errlog0, errlog1, errlog3,
		 errlog4, errlog5, errlog6, errlog7);

	DPU_REG_WRITE_BARE(&g_dpu_hw, NOC_ERRLOG_BASE + SERVICE_ERRCLR, ERRCLR);
}

void dpu_hw_ub_errlog_dump(void)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(g_paxc_bases); i++)
		dpu_hw_paxc_dump_one(g_paxc_bases[i]);

	for (i = 0; i < ARRAY_SIZE(g_aa_bases); i++)
		dpu_hw_aa_dump_one(g_aa_bases[i]);
}
