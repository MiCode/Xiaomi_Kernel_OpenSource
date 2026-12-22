/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */
#ifndef __THERMAL_AGENT_PROTO_H__
#define __THERMAL_AGENT_PROTO_H__

enum {
	THERMAL_AGENT_COLD_NOTIFY,
	THERMAL_AGENT_START,
	THERMAL_AGENT_AVS,
	THERMAL_AGENT_MAX,
};

enum {
	THERMAL_AGENT_NOTIFY_NONE,
	THERMAL_AGENT_NOTIFY_NOR2COLD,
	THERMAL_AGENT_NOTIFY_COLD2NOR,
	THERMAL_AGENT_NOTIFY_MAX,
};

struct cold_agent_proto {
	unsigned int enable : 1;
	unsigned int stub : 1;
	unsigned int is_cold : 1;
	int stub_temp;
	int active_temp;
	int passive_temp;
	unsigned int active_polling_us;
	unsigned int passive_polling_us;
};

union avs_proto {
	struct {
		unsigned int npu_event : 8;
		unsigned int media_event : 8;
		unsigned int peri_event : 8;
		unsigned int reserved : 8;
	} events;
	unsigned int data;
};

#define THERMAL_RPC_STATE_RPC_NOTIFY_READY_BIT		0
#define THERMAL_RPC_STATE_BOOT_STATE_COLD_BIT		1

#endif
