/* SPDX-License-Identifier: GPL-2.0-only */

#ifndef __TIMESTAMP_DVFS_H__
#define __TIMESTAMP_DVFS_H__

#define BIGDATA_MSG_ECODE_OK		0x00
#define BIGDATA_MSG_ECODE_UNKNOWN	0xFF

enum {
	PERI_VOLT_550MV = 0,
	PERI_VOLT_600MV,
	PERI_VOLT_700_2MV,
	PERI_VOLT_700_1MV,
	PERI_VOLT_800MV,
	PERI_VOLT_TIME_MAX,
};

enum {
	LPIS_VOLT_600MV = 0,
	LPIS_VOLT_750MV,
	LPIS_VOLT_800MV,
	LPIS_VOLT_TIME_MAX,
};

enum {
	DVFS_LPIS_VOLT_TIME,
	DVFS_PERI_VOLT_TIME,
	DVFS_LPIS_SUB_VOLT_TIME,
	DVFS_PERI_SUB_VOLT_TIME,
	DVFS_TIME_STAT_MAX,
};

enum {
	DVFS_GET_VOLT_TIME,
	DVFS_SET_VOLT_TIME,
	DVFS_OLT_TIME_MAX,
};

struct bigdata_msg {
	unsigned char cmd;
	unsigned char level;
	unsigned char type;
	unsigned char ecode;
	unsigned int sub_type : 8;
	unsigned int reserved : 24;
	unsigned int timestamp0;
	unsigned int timestamp1;
};

#endif
