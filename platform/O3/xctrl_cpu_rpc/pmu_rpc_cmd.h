/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */
#ifndef __PMU_RPC_CMD_H__
#define __PMU_RPC_CMD_H__

typedef enum {
	PMU_CMD_GET_CODE,
	PMU_CMD_GET_VOLT,
	PMU_CMD_SET_CODE,
	PMU_CMD_SET_VOLT,
	PMU_CMD_ENABLE,
	PMU_CMD_DISABLE,
	PMU_CMD_FCCM,
	PMU_CMD_MAX,
} pmu_ops_t;

static unsigned char g_cmd_param_request[PMU_CMD_MAX] = {

	[PMU_CMD_GET_CODE] = 0,

	[PMU_CMD_GET_VOLT] = 0,

	[PMU_CMD_SET_CODE] = 1,

	[PMU_CMD_SET_VOLT] = 1,

	[PMU_CMD_ENABLE] = 1,

	[PMU_CMD_DISABLE] = 0,

	[PMU_CMD_FCCM] = 0,
};
#endif
