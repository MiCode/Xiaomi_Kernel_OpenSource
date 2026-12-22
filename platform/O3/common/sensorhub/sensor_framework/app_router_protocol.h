#ifndef __SH_APP_ROUTER_PROTOCOL__
#define __SH_APP_ROUTER_PROTOCOL__

#define APP_ROUTER_BROADCAST 0xff
#define SHM_DATA_HEAD_MAGIC  0xaa1234bb

enum adt_type {
	INVALID_PACKET,
	EMPTY_PACKET,
	NORMAL_PACKET,
	REQUEST_PACKET,
	RSP_PACKET,
	DISCARD_PACKET,
	DISCONNECT_PACKET,
	CONNECT_PACKET,
	PACKET_END
};

struct xrs_ipc_packet_attr {
	void *msg;
	uint16_t msg_len;
	bool need_rsp;
	bool is_response;
	uint32_t max_latency;
	uint8_t bit_flag;
	bool disconnect;
	bool connect;
	bool wakeup;
};

#pragma pack(1)
struct xrs_ipc_adt_packet {
	uint8_t type : 4;
	uint8_t wakeup : 1;
	uint8_t magic : 3;
	uint8_t bit_flag;
	uint16_t data_len;
	uint8_t data[0];
};
#pragma pack()

struct shm_data_header {
    uint32_t magic;
    uint32_t length;
    uint32_t sequence;
    uint32_t flags;
    uint64_t timestamp;
    uint32_t is_valid;
    uint32_t rev;
};

#endif
