#ifndef __SH_XR_SENSOR_PROTOCOL__
#define __SH_XR_SENSOR_PROTOCOL__

#include "xr_sensor_common.h"

#define MAX_SENSOR_T_NAME			64
#define MAX_SENSOR_T_VENDOR			64
#define MAX_SENSOR_T_STRINGTYPE		10
#define MAX_SENSOR_T_REQUIREDPERMISSION	10
#define DRIVER_EVENT_FLAG			0xFF

enum request_type {
	XR_SENSOR_REQUEST_EMPTY,
	XR_SENSOR_REQUEST_ENABLE,
	XR_SENSOR_REQUEST_DISABLE,
	XR_SENSOR_REQUEST_CONFIG,
	XR_SENSOR_REQUEST_FLUSH,
	XR_SENSOR_REQUEST_CUSTOM,
	XR_SENSOR_REQUEST_DRIVER_CTRL,
	XR_SENSOR_REQUEST_END,
};

enum subscrible_type {
	XR_SENSOR_NO_WAKEUP_SUBSCRIBLE = 0,
	XR_SENSOR_WAKEUP_SUBSCRIBLE,
	XR_SENSOR_DIRECT_CHANNEL_SUBSCRIBLE,
	XR_SENSOR_SUB_TYPE_MAX,
};

enum xr_event_type {
	EVENT_TYPE_INVALID,
	EVENT_TYPE_NORMAL,
	EVENT_TYPE_FLUSH,
	EVENT_TYPE_CONFIG,
	EVENT_TYPE_CUSTOM,
	EVENT_TYPE_ERR,
	EVENT_TYPE_FLUSH_COMPLETE,
	EVENT_TYPE_DRIVER_CTL,
	EVENT_TYPE_DRIVER_CTL_RSP,
	EVENT_TYPE_STRING,
	EVENT_TYPE_DIRECT_CHANNEL_DATA,
	EVENT_TYPE_WAKEUP,
	EVENT_TYPE_CUSTOM_DATA_DUMP,
	EVENT_TYPE_REQ_SHM_ACK,
	EVENT_TYPE_DUMP_SHM_ACK,
	EVENT_TYPE_DISCONNECT,
	EVENT_TYPE_INJECT_RESET,
	EVENT_TYPE_DELAYED_EVENT,
	EVENT_TYPE_CNT,
};

enum app_router_type {
	EMPTY_APP_ROUTER,
	SENSOR_REQUEST,
	GET_INFO,
	END_APP_ROUTER,
};

#pragma pack(1)

struct config_data {
	int64_t sample_interval;
	int64_t max_report_latency;
};

struct sensor_request_msg {
	uint8_t type;
	uint8_t subscrible_type;
	uint16_t length;
	union {
		struct config_data batch;
		int8_t data[0];
	};
};

struct aosp_sensor_t {
	char name[MAX_SENSOR_T_NAME];
	char vendor[MAX_SENSOR_T_VENDOR];
	int version;
	int handle;
	int type;
	float maxRange;
	float resolution;
	float power;
	int32_t minDelay;
	uint32_t fifoReservedEventCount;
	uint32_t fifoMaxEventCount;
	char stringType[MAX_SENSOR_T_STRINGTYPE];
	char requiredPermission[MAX_SENSOR_T_REQUIREDPERMISSION];
	int32_t maxDelay;
	uint32_t flags;
};

struct XRSensorInfo {
	struct aosp_sensor_t info;
	bool is_default_sensor;
	uint16_t elem_size;
	uint8_t reserve[1];
};

struct app_router_msg {
	struct xr_sensor_id xrs_id;
	uint8_t type;
	uint8_t padding[1];
	uint16_t data_len;
	uint8_t data[];
};

struct sensor_get_info {
    uint32_t type;
};

struct app_router_rsp {
	struct xr_sensor_id xrs_id;
	uint8_t type;
	uint8_t reserve[3];
	int32_t status;
};

struct ap_sensor_info {
	struct xr_sensor_id xrs_id;
	struct XRSensorInfo info;
};

struct xrs_event {
    uint8_t event_type;
    uint8_t is_driver_event;
    uint16_t payload_len;
    struct xr_sensor_id id;
    uint8_t payload[0];
};

#pragma pack()

struct sensor_ctl {
	uint32_t len;
	char data[1];
};

struct xrs_driver_ctl {
	int32_t cmd;
	struct xr_sensor_id src_id;
	bool need_rsp;
	struct sensor_ctl ctl;
};

#endif
