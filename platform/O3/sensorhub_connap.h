/*
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 * Description: sensorhub connap header file.
 *
 */
#ifndef __SENSORHUB_CONNAP_H__
#define __SENSORHUB_CONNAP_H__

enum shub_conn_module_e : unsigned char {
	MODULE_GNSS = 0,
	MODULE_BT,
	MODULE_WIFI,
	MODULE_MODEM,
	MODULE_CONNSYS,
	MODULE_DFD_DUMP,
	MODULE_DFD_CLR,
	MODULE_GNSS_TSYNC,
	MODULE_NUM_MAX
};

enum shub_conn_driver_state_e : unsigned char {
	DRIVER_STATE_OFF,
	DRIVER_STATE_ON,
	DRIVER_STATE_USER_ON,
	DRIVER_STATE_USER_OFF,
	DRIVER_STATE_USER_DENY,
	DRIVER_STATE_NUM_MAX
};

enum shub_conn_request_cmd_e : unsigned char {
	SHUB_REQUEST_OFF,
	SHUB_REQUEST_ON,
	SHUB_REQUEST_STATUS,
	SHUB_REQUEST_CMD_MAX
};

enum shub_dfd_response_cmd_e : unsigned char {
	SHUB_DFD_SUCCESS,
	SHUB_DFD_FAIL,
};

enum shub_dfd_request_module_e : unsigned char {
	CONAP_SCP_DFD_DRV_WF = 0x1,
	CONAP_SCP_DFD_DRV_BT = 0x2,
};

#endif
