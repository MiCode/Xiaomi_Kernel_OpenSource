/*
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 * Description: head file for xloader tcm address map

 *
 */

#ifndef __XLOADER_TCM_LAYOUT_H__
#define __XLOADER_TCM_LAYOUT_H__

#define TCM_FTEST_SHUB_DTCM              	(0x600000)
#define TCM_FTEST_READ_SHUB_DTCM_OFFSET 	(0x90000)
#define TCM_FTEST_READ_SHUB_DTCM_ADDRESS	(TCM_FTEST_SHUB_DTCM + TCM_FTEST_READ_SHUB_DTCM_OFFSET)
#define TCM_FTEST_READ_SHUB_DTCM_SIZE    	(0x10000)

#endif
