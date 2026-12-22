/* SPDX-License-Identifier: GPL-2.0+ */

#ifndef __PLATFORM_DVS_RESOURCE_H__
#define __PLATFORM_DVS_RESOURCE_H__

#include <dvs.h>

#define EDVS_TMOT           0xE335

#define EDVS_FAIL           0xE336

#define EDVS_TMOT_IRQ       0xE337

#define DVS_CH_NUM          16
#define DVS_VLD_TIMEOUT     500
#define DVS_UNSEC_CH_NUM    6
#define DVS_SOFT_VOTE_OFFSET(ch)                                                      \
	(((ch) >= DVS_UNSEC_CH_NUM)                                            \
	? (DVS_VOLT_REQ_6 + ((ch) - DVS_UNSEC_CH_NUM) * 0x4U)                    \
	: (DVS_VOLT_REQ_0 + (ch) * 0x4U))

#define DVS_PERI_SOFT_DPU_CH       0
#define DVS_PERI_SOFT_VDEC_CH      1
#define DVS_PERI_SOFT_ISP_CH       2
#define DVS_PERI_SOFT_VENC_CH      3
#define DVS_PERI_SOFT_ACPU_CH      4
#define DVS_PERI_SOFT_LPCTRL_CH    5
#define DVS_PERI_SOFT_LOWTEMP_CH   6

#define DVS_PERI_SOFT_DDR_CH       7
#define DVS_PERI_SOFT_MAX_CH       8

#define DPU_HW_DVFS_AVS_VOLT_DELTA_0 SC_RSV_NS_BASE_13
#define DPU_HW_DVFS_AVS_VOLT_DELTA_1 SC_RSV_NS_BASE_21
#define DPU_HW_DVFS_VOLT_TB_LEN 5

struct dvs_hw {
	unsigned int base;
	unsigned char ch;
};

union dvs_sw_reg {
	struct {
		unsigned int volt_req       : 8;
		unsigned int req_valid      : 1;
		unsigned int rsvd1          : 7;
		unsigned int volt_req_mask  : 8;
		unsigned int req_valid_mask : 1;
		unsigned int rsvd2          : 7;
	} mem;
	unsigned int data;
};

#endif
