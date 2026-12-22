#ifndef __DIRECT_CHANNEL_PROTOCOL__
#define __DIRECT_CHANNEL_PROTOCOL__

#include "xr_sensor_common.h"

#define XRS_SHM_MANAGER_MAGIC (0xee4321dd)
#define LAST_NO_DATA_FLAG (0xff1234ee)

enum direct_channel_op {
    DIRECT_CHANNEL_INVALID,
    DIRECT_CHANNEL_CREATE,
    DIRECT_CHANNEL_DELETE,
    DIRECT_CHANNEL_CONFIG,
};
#pragma pack(1)

struct direct_channel_msg {
    uint8_t type;
    uint8_t padding[3];
    int32_t bias;
    int32_t channel_handle;
    union {
        struct {
            struct xr_sensor_id id;
            int32_t sample_rate;
        } config;
        struct {
            int32_t elem_size;
            int32_t size;
        } create;
    };
};
struct direct_channel_rsp {
    uint8_t type;
    uint8_t padding[3];
    int32_t err_code;
    int32_t bias;
    int32_t channel_handle;
    struct xr_sensor_id sub_id;
};
#pragma pack()

struct xrs_shm_manager {
    uint32_t magic;
    uint32_t total_size;
    uint32_t data_size;
    uint32_t data_base_addr;
    uint32_t data_end_addr;
    uint32_t sequence;
    volatile uint32_t write_offset;
    volatile uint32_t read_offset;
    volatile uint32_t produce_count;
    volatile uint32_t consume_count;
    volatile uint32_t overwrite;
    volatile int init_flag;
    int resv[4];
};

#endif
