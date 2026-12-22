#ifndef __DFX_DATA_INJECT_DUMP__
#define __DFX_DATA_INJECT_DUMP__

#include "xr_sensor_common.h"

#define DFX_BUFFER_SIZE 2048
#define DFX_BATCH_BUFFER_SIZE 10240
#define DFX_BUFFER_NUM  2
#define IS_LAST_PAYLOAD_MASK    (1 << 0)
#define IS_FLUSH_PAYLOAD_MASK   (1 << 1)

enum dfx_cmd_type {
	DFX_SET_MODE = 0,
	DFX_SUBSCRIBE_RECORD,
	DFX_CUSTOM_RECORD,
	DFX_DUMP_COMMON_SENSOR_DATA,
	DFX_INJECT_COMMON_SENSOR_DATA,
	DFX_DUMP_CUSTOM_DATA,
	DFX_INJECT_CUSTOM_DATA,
	DFX_INJECT_RESET,
	DFX_INJECT_START,
	DFX_REQ_SHM,
	DFX_REQ_SHM_ACK,
	DFX_DUMP_SHM_DATA,
	DFX_DUMP_SHM_DATA_ACK,
	DFX_SEND_SENSOR_LIST,
	DFX_DEFAULT,
};

enum inject_mode {
	INJECT_MODE_DISABLE = 0,
	INJECT_MODE_ENABLE = 1,
	INJECT_MODE_RESET = 2,
	INJECT_MODE_START = 3,
	INJECT_MODE_SR_ENABLE = 4,
};

enum dfx_shm_id {
	DFX_SHM_AOC_DUMP = 0,
};

enum dfx_shm_req_type {
	DFX_REQ_SHM_ALLOC = 0,
};

struct dfx_shm_req {
	struct xr_sensor_id id;
	uint32_t sensor_type;
	uint32_t shm_req_type;
	uint32_t shm_id;
	uint32_t size;
};

struct shub_sensor_shm {
	uint64_t phy_addr;
	uint32_t size;
};

struct dfx_shm_req_ack {
	uint32_t ack_flag;
	struct dfx_shm_req req;
	struct shub_sensor_shm shm_alloc;
};

struct dfx_shm_dump_payload {
	uint32_t sensor_type;
	uint32_t shm_id;
	uint64_t shm_addr;
	uint32_t dump_size;
};

struct dfx_shm_dump_ack {
	struct xr_sensor_id id;
	uint32_t ack_flag;
	struct dfx_shm_dump_payload dum_payload;
};

struct dfx_msg {
	int32_t dfx_type;
	int32_t size;
	int8_t buffer[0];
};

struct dfx_data {
	struct xr_sensor_id id;
	uint32_t last_payload;
	int32_t mask;
	int32_t payload_len;
	int8_t payload[0];
};

struct dfx_set_mode {
	int32_t mode;
	uint32_t buffer_size;
};

struct dfx_subscribe_record {
	struct xr_sensor_id id;
	bool enable;
	uint32_t interval;
	uint32_t batch_latency;
};

struct dfx_custom_record {
	struct xr_sensor_id id;
	bool enable;
	int32_t mask;
};

struct dfx_buffer {
	uint32_t len;
	struct dfx_msg msg;
};

struct dump_file_head {
	uint32_t elem_size;
	struct dfx_data dfx_head;
};

struct dfx_inject_info {
	struct dfx_data dfx_head;
	uint32_t elem_size;
	uint32_t is_dump;
	uint32_t file_index;
	uint32_t fd;
	uint32_t bias;
	uint32_t pre_fd;
	uint32_t pre_bias;
	uint32_t pre_datasize;
	uint64_t timeStamp;
};

struct common_data {
        uint64_t timestamp;
        uint8_t payload[0];
};

#endif
