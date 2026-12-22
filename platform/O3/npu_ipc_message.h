#ifndef _NPU_IPC_MESSAGE_H_
#define _NPU_IPC_MESSAGE_H_
#include <sys/types.h>
#include <stdint.h>

enum npu_message_response_status {
	NPU_IPC_RESPONSE_STATUS_SUCCESS	= 0,
	NPU_IPC_RESPONSE_STATUS_FAIL    = 1,
};

enum npu_cmd_type_e {
    NPU_IPC_CMD_INIT            = 10,
    NPU_IPC_CMD_CREATE_STREAM   = 11,
    NPU_IPC_CMD_LAUNCH_TASK     = 12,
    NPU_IPC_CMD_CANCEL_STREAM   = 13,
    NPU_IPC_CMD_EXTEND_CONFIG   = 14,
    NPU_IPC_CMD_MAX,
};

struct npu_msg_header {
    uint32_t key;
    uint32_t process_id;
    uint32_t thread_id;
    uint32_t cmd;
    uint32_t msg_id;
};

struct npu_msg_response_status {
    struct npu_msg_header header;
    uint32_t status;
};

struct npu_init_para_t {
    struct npu_msg_header header;
    uint32_t version;
};

struct npu_init_ack_t {
    struct npu_msg_response_status header;
    uint32_t fw_version;
    uint32_t cu_num;
    uint32_t l2b_size;
    uint32_t queue_num;
};

struct npu_creat_stream_para_t {
    struct npu_msg_header header;
    uint32_t priority;
    uint32_t sid;
    uint32_t ssid;
    uint32_t device_id;
    uint32_t stream_type;
};

struct npu_creat_stream_ack_t {
    struct npu_msg_response_status header;
    uint32_t stream_id;
};

struct npu_ib_para_t {
    uint64_t ib_cmd_addr;
    uint64_t ib_cmd_size;
};

struct npu_halt_id_para_t {
    uint32_t halt_id_num;
    uint32_t halt_id;
    uint32_t *shadow_rcmd_addr;
    uint32_t *shadow_wcmd_addr;
    uint32_t *shadow_rcmd_size;
    uint32_t *shadow_wcmd_size;
};

#define MAX_HW_QUEUE_NUM (16)
struct npu_node_para_t {
    uint32_t vir_queue_num;
    uint32_t ib_cnt_prt_offset;
    uint32_t ib_para_prt_offset;
};

struct npu_launch_data_t {
    uint32_t max_va_use;
    uint32_t max_l2b_use;
    uint32_t max_queue_use;
    uint32_t node_num;
#ifdef CONFIG_PERF_FUN_ENABLE
    uint32_t perf_flag;
#endif
    uint32_t node_prt_offset;
};

struct npu_launch_para_t {
    struct npu_msg_header header;
    uint32_t stream_id;
    uint32_t data;
    uint32_t data_size;
};

struct npu_launch_ack_t {
    struct npu_msg_response_status header;
};

struct npu_destroy_stream_para_t {
    struct npu_msg_header header;
    unsigned int stream_id;
};

struct npu_destroy_stream_ack_t {
    struct npu_msg_response_status header;
};

#endif
