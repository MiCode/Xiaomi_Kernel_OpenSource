/*
* Copyright (C) 2024 XiaoMi, Inc.
*/
#ifndef __PMONITOR_LPCTRL_RPC_H__
#define __PMONITOR_LPCTRL_RPC_H__

#define SUCCE_CODE			0x0
#define ERROR_NOSUCH_MODULE		0x1
#define ERROR_INPUT_PARAM		0x2
#define ERROR_RET_OVERFLOW		0x3
#define ERROR_WRONG_RET			0x4
#define ERROR_WRONG_CHANNEL		0x5
#define ERROR_CODE_MASK			0xff

#define VOTE_MNG_MAX_SIZE		4

#define PMONITOR_MOD(MOD)		PMONITOR_##MOD

#endif
