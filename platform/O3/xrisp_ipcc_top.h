/* SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note */

#ifndef IPCC_TOP_H
#define IPCC_TOP_H
#ifdef __cplusplus
extern "C" {
#endif

#define IPCC_TOPIC_START          (0x00)

#define IPCC_TOPIC_TEST              (0x01)
#define IPCC_TOPIC_OS_INIT           (0x02)
#define IPCC_TOPIC_RAMLOG            (0x03)
#define IPCC_TOPIC_VERIFY_FW         (0x04)
#define IPCC_TOPIC_RPC_ISP2DRV       (0x10)
#define IPCC_TOPIC_RPC_DRV2ISP       (0x11)
#define IPCC_TOPIC_RPROC             (0x20)
#define IPCC_TOPIC_PARKLENS          (0x30)
#define IPCC_TOPIC_USER_CLOSE        (0x40)
#define IPCC_TOPIC_EDR               (0x50)
#define IPCC_TOPIC_CAMERA_DEBUG      (0x51)
#define IPCC_TOPIC_ISP_RPC_KERNEL    (0x52)
#define IPCC_TOPIC_ISP_RPC_HAL       (0x53)
#define IPCC_TOPIC_ISP_RPC           (0x54)

#define IPCC_TOPIC_ISP_CDM           (0x64)
#define IPCC_TOPIC_RPC_ISP2HAL       (0x70)
#define IPCC_TOPIC_RPC_HAL2ISP       (0x71)
#define IPCC_TOPIC_MAX               (0xFF)

#define IPCC_MAX_CHANNELS        (3)
#define IPCC_MSG_HEAD_SIZE       (sizeof(struct ipcc_msg_head))
#define IPCC_MSG_META_SIZE       (sizeof(struct ipcc_msg_meta))

#define IPCC_MSG_MBOX_MAX_SIZE   (60)
#define IPCC_MBOX_AVAILABLE_SIZE (IPCC_MSG_MBOX_MAX_SIZE - IPCC_MSG_HEAD_SIZE)
#define IPCC_CHANNEL_BUFF_SIZE   (512)
#define IPCC_PAYLOAD_MAX_SIZE    (IPCC_CHANNEL_BUFF_SIZE - IPCC_MSG_META_SIZE)
#define XRRPC_LOAD_SIZE_MAX      (IPCC_PAYLOAD_MAX_SIZE - sizeof(struct xrisp_rpc_head))

enum xrisp_rproc_boot_stage {
	XRISP_BOOT_STAGE_ISP_BOOT_DONE = 0,
	XRISP_BOOT_STAGE_ISP_IPCM_READY,
	XRISP_BOOT_STAGE_DRV_IPCM_READY,
	XRISP_BOOT_STAGE_ISP_SERVICE_ONLINE,
	XRISP_BOOT_STAGE_INVALID,
};

#define IPCC_MSG_FLAG_ORDERED        (1 << 0)
#define IPCC_MSG_FLAG_CRITICAL       (1 << 1)
#define IPCC_MSG_FLAG_ISP_BOOT       (1 << 6)
#define IPCC_MSG_FLAG_ISP_IPCM_READY (1 << 7)
#define O3_IPCC_MSG_MAGIC            (0x5555)

struct ipcc_msg_head {
	uint8_t flags;
	uint8_t ch_id;
	uint16_t payload_len;
	uint32_t magic;
} __attribute__((packed));

struct ipcc_msg_meta {
	uint8_t user_id;
	uint8_t topic;
	uint8_t verify;
	uint8_t reserved;
	uint32_t seq_id;
	uint64_t send_ts;
	uint64_t recv_ts;
} __attribute__((packed));

enum xrisp_rpc_func_id {

	XRRPC_FUNCID_HEAP_ALLOC = 0,
	XRRPC_FUNCID_HEAP_FREE = 1,
	XRRPC_FUNCID_HEAP_DUMP = 2,
	XRRPC_FUNCID_NPU_POWER_REQ = 3,

	XRRPC_FUNCID_ISP2DRV_MAX = 63,

	XRRPC_FUNCID_DRV2ISP_START = 64,

	XRRPC_FUNCID_ISP2HAL_START = 128,

	XRRPC_FUNCID_HAL2ISP_START = 192,

	XRRPC_FUNCID_MAX = 256
};

enum xrisp_rpc_dir {
	XRISP_RPC_DIR_REQUEST = 0,
	XRISP_RPC_DIR_RESPONSE,
};

enum xrisp_rpc_sync_type {
	XRISP_RPC_SYNC_BLOCKING = 0,
	XRISP_RPC_SYNC_NONBLOCKING,
};

enum xrisp_drvrpc_ret {
	XR_RPC_OK = 0,

	XR_RPC_ERR_UNKNOWN,
	XR_RPC_ERR_INVALID_PARAM,
	XR_RPC_ERR_INVALID_SIZE,
	XR_RPC_ERR_INVALID_FUNCID,
	XR_RPC_ERR_DUPLICATE_FUNCID,
	XR_RPC_ERR_NO_HANDLER,
	XR_RPC_ERR_NOT_SUPPORTED,

	XR_RPC_ERR_NOT_READY,
	XR_RPC_ERR_BUSY,

	XR_RPC_ERR_NO_MEMORY,
	XR_RPC_ERR_NO_RESOURCE,

	XR_RPC_ERR_TIMEOUT,
	XR_RPC_ERR_IPC_CLOSED,
	XR_RPC_ERR_SEND_FAIL,
};

struct xrisp_rpc_head {
	uint8_t request_id;
	uint8_t func_id;
	uint8_t dir;
	uint8_t reserved;
	uint32_t seq_id;
	uint32_t func_ts;
	union {
		uint8_t need_reply;
		int32_t ret;
	};
	uint32_t size;
	uint8_t rpcload[];
} __attribute__((packed));

typedef int (*xrisp_drvrpc_handler_t)(void *arg, uint32_t size, void *result, uint32_t *result_size);

struct xrisp_rpc_send {
	uint32_t seq_id;
	uint8_t func_id;
	uint8_t sync_type;
	uint8_t need_reply;
	uint8_t topic;
	uint32_t timeout_ms;
	uint32_t size;
	uint8_t rpcload[XRRPC_LOAD_SIZE_MAX];
};

enum xrrpc_rpc_heap_type {
	HEAPBUF_PREVIEW = 0,
	HEAPBUF_SNAPSHOT,
	HEAPBUF_MAXTYPES,
};

struct rpc_heap_alloc_req {
	uint32_t type;
	uint32_t region_handle;
	uint32_t size;
};

struct rpc_heap_alloc_result {
	uint64_t buf_handle;
	uint64_t iova;
	uint32_t size;
	uint32_t type;
};

struct rpc_heap_free_req {
	uint32_t type;
};

struct rpc_heap_dump_req {
	uint32_t type;
	uint64_t buf_handle;
	uint32_t size;
};

enum xrrpc_rpc_npu_power_state {
	POWER_UP,
	POWER_DOWN,
	POWER_RESET,
};

struct rpc_npu_power_req {
	uint32_t req_power_state;
};

struct rpc_npu_power_result {
	int32_t req_power_result;
};

#define CAM_PARKLENS_WAIT_TIMEOUT_MS (2000)
#define CAM_PARKLENS_I2C_SET_MAX     (30)
#define CAM_PARKLENS_SLAVE_DEV_MAX   (4)

struct parklens_i2c_set {
	uint16_t reg_addr;
	uint16_t reg_val;
	uint16_t delay_ms;
};

struct cam_parklens_settings_t {
	uint32_t seq_id;
	uint8_t sensor_id;
	uint8_t slave_id;
	uint8_t step_count;
	struct parklens_i2c_set i2c_settings[CAM_PARKLENS_I2C_SET_MAX];
} __attribute__((packed));

#ifdef __cplusplus
}
#endif
#endif
