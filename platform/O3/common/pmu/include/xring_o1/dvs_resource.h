/* SPDX-License-Identifier: GPL-2.0+ */

#ifndef __PLATFORM_DVS_RESOURCE_H__
#define __PLATFORM_DVS_RESOURCE_H__

#include <dvs.h>

#define EDVS_TMOT           0xE335

#define EDVS_FAIL           0xE336

#define EDVS_TMOT_IRQ       0xE337

#define DVS_CH_NUM          16
#define DVS_VLD_TIMEOUT     500
#define DVS_UNSEC_CH_NUM    8
#define DVS_SOFT_VOTE_OFFSET(ch)                                                      \
	(((ch) >= DVS_UNSEC_CH_NUM)                                            \
	? (DVS_VOLT_REQ_8 + ((ch) - DVS_UNSEC_CH_NUM) * 0x4U)                    \
	: (DVS_VOLT_REQ_0 + (ch)*0x4U))

#define DVS_SW_OFFSET(ch)                                                      \
	(((ch) >= DVS_UNSEC_CH_NUM)                                            \
	? (DVS_SW_OFFSET_8 + ((ch) - DVS_UNSEC_CH_NUM) * 0x4U)                    \
	: (DVS_SW_OFFSET_0 + (ch)*0x4U))

#define DVS_HW_OFFSET(ch)                                                      \
	((DVS_HW_OFFSET_0 + (ch)*0x4U))

#define DVS_PERI_SOFT_ACPU_CH       0
#define DVS_PERI_SOFT_LPCTRL_CH     1
#define DVS_PERI_SOFT_AVS_CH        2

#define DVS_MEDIA_SOFT_DPU_CH       0
#define DVS_MEDIA_SOFT_VDEC_CH      1
#define DVS_MEDIA_SOFT_ISP_CH       2
#define DVS_MEDIA_SOFT_VENC_CH      3
#define DVS_MEDIA_SOFT_RSV_CH       4
#define DVS_MEDIA_SOFT_LOWTEMP_CH   5

#define DVS_MEDIA_HW_DPU_CH         0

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

union dvs_offset_reg {
	struct {
		unsigned int offset         : 8;
		unsigned int coeff          : 1;
		unsigned int rsvd1          : 7;
		unsigned int offset_mask    : 8;
		unsigned int coeff_mask     : 1;
		unsigned int rsvd2          : 7;
	} mem;
	unsigned int data;
};
#endif
