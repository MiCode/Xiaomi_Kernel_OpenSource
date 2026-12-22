/*
* Copyright (C) 2024 XiaoMi, Inc.
*/
#ifndef _LPDC_BASE_H_
#define _LPDC_BASE_H_

#define LPDC_DATA_MAX 10
#define LPDC_SAVE_NAME_LEN 10
#define LPDC_FEA_TRUE 1
#define LPDC_FEA_FALSE 0

#ifndef FALSE
# define FALSE 0
#endif
#ifndef TRUE
# define TRUE 1
#endif

#define LPDC_BACKCHIP_SETTING 1

#if LPDC_BACKCHIP_SETTING
#define ITEM_DEFAULT_PROP  TRUE
#define FEA_DEFAULT_PROP   FALSE
#define FEA_DEFAULT_VAL    0
#else
#define ITEM_DEFAULT_PROP  FALSE
#define FEA_DEFAULT_PROP   TRUE
#define FEA_DEFAULT_VAL    -1
#endif

struct _fea_item;
struct lpdc_item;
typedef struct _fea_item fea_item;
typedef struct _fea_item FEA_ITEM;
typedef struct lpdc_item LPDC_ITEM;
typedef unsigned char boolean;
typedef unsigned char BOOLEAN;

struct _fea_item {
	const char *Name;
	const char SaveName[LPDC_SAVE_NAME_LEN];
	boolean Valid;
	int Data[LPDC_DATA_MAX];
	unsigned int DataNum;
	const char **Group;
	unsigned int GroupSize;
	int (*Action)(fea_item *Arg);
	unsigned int SaveShift;
};

enum LPDC_GROUP {
	LPDC_GROUP_LPCORE,
	LPDC_GROUP_KERNEL,
	LPDC_GROUP_XCTRLCPU,
	LPDC_GROUP_XCTRLDDR,
	LPDC_GROUP_SENSORHUB,
	LPDC_GROUP_XLOADER,
	LPDC_GROUP_MAX,
};

struct lpdc_item {
	const char *NvName;
	unsigned int NvId;
	boolean Valid;
	enum LPDC_GROUP GrpId;
	unsigned int GrpNum;
	fea_item *Grp;
};

#endif
