/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef __XRING_EDR_COMMON_H__
#define __XRING_EDR_COMMON_H__

#include <dt-bindings/xring/platform-specific/isp_edr_interface.h>


#define EDR_DEBUG         1

enum {
	XRISP_EDR_LOG_ERROR = 0,
	XRISP_EDR_LOG_FORCE,
	XRISP_EDR_LOG_WARN,
	XRISP_EDR_LOG_INFO,
	XRISP_EDR_LOG_DEBUG,
};

#define _EDRLOG(level, level_str, fmt, ...) \
	do { \
		if (edr_get_log_level_ptr && edr_get_log_level_ptr() >= level) { \
			level_str("[XRISP_DRV][edr] (%d)-<%s>: " fmt, \
				__LINE__, __func__, ##__VA_ARGS__); \
		} \
	} while (0)

#define edr_err(fmt, ...) \
	_EDRLOG(XRISP_EDR_LOG_ERROR, pr_err, fmt, ##__VA_ARGS__)

#define edr_force(fmt, ...) \
	_EDRLOG(XRISP_EDR_LOG_FORCE, pr_info, fmt, ##__VA_ARGS__)

#define edr_warn(fmt, ...) \
	_EDRLOG(XRISP_EDR_LOG_WARN, pr_warn, fmt, ##__VA_ARGS__)

#define edr_info(fmt, ...) \
	_EDRLOG(XRISP_EDR_LOG_INFO, pr_info, fmt, ##__VA_ARGS__)

#define edr_debug(fmt, ...) \
	_EDRLOG(XRISP_EDR_LOG_DEBUG, pr_debug, fmt, ##__VA_ARGS__)


#define EDR_RAMLOG      (1 << 0)
#define EDR_FW_COREDUMP (1 << 1)
#define EDR_RESERVEDBUF (1 << 2)
#define EDR_MM_DUMP     (1 << 3)
#define EDR_PERFMONITOR (1 << 8)
#define EDR_TRACE       (1 << 9)
#define EDR_LOGCAT      (1 << 10)
#define EDR_KERNEL_KMSG (1 << 11)
#define EDR_FILE        (1 << 13)
#define EDR_OFFLINELOG  (1 << 14)
#define EDR_DDR_STATUS  (1 << 15)
#define EDR_DUMP_MAX    (1 << 15)

//panictype
#define FW_WDT_HANG          0xf1
#define FW_TIMER_HANG        0xf2
//others type is panic

//process
enum {
	WDT_STAGE_START = 1,
	WDT_STAGE_CREATE,
	WDT_STAGE_KICK0,   //used middle 4bytes
	WDT_STAGE_KICK1,   //used last 4bytes
	WDT_STAGE_TIMEOUT,
	WDT_STAGE_PANIC,
	WDT_STAGE_COREDUMP_START,
	WDT_STAGE_COREDUMP_END,
};

#define EDR_CMD_NR                  (0x18)
#define EDR_CMD_COREDUMP            _IOW('E', EDR_CMD_NR + 0, struct EdrIpcAp2Isp)
#define EDR_CMD_EXIT                _IOW('E', EDR_CMD_NR + 1, struct EdrIpcAp2Isp)
#define EDR_CMD_LOGDONE             _IOW('E', EDR_CMD_NR + 2, struct EdrIpcAp2Isp)
#define EDR_CMD_FAULT_INJECT_CANCEL _IOW('E', EDR_CMD_NR + 3, struct EdrIpcAp2Isp)
#define EDR_CMD_TIMEZONE            _IOW('E', EDR_CMD_NR + 4, struct EdrIpcAp2Isp)
#define EDR_CMD_DUMP_MDR_LOG        _IOW('E', EDR_CMD_NR + 5, char*)
#define EDR_CMD_FW_LOG_LEVEL        _IOW('E', EDR_CMD_NR + 6, struct EdrIpcAp2Isp)

#define EDR_SIG_NOTIFY_CMD              _IOW('E', 0x1F, int)

#define EDR_MSG_OPCODE_INVALID          0x00
#define EDR_MSG_OPCODE_EXCEPTION_EVENT  0x01
#define EDR_MSG_OPCODE_BUF_INFO         0x02
#define EDR_MSG_OPCODE_FAULT_INJECT     0x03
#define EDR_MSG_OPCODE_FAULT_INJECT_ACK 0x04
#define EDR_MSG_OPCODE_RAMTRACE         0x05
#define EDR_MSG_OPCODE_PERFEVENT        0x06
#define EDR_MSG_OPCODE_THREAD_EXIT      0x07
#define EDR_MSG_OPCODE_FW_POWERON       0x08
#define EDR_MSG_OPCODE_MM_DUMP          0x09
#define EDR_MSG_OPCODE_LOGDONE          0xA0
#define EDR_MSG_OPCODE_LOGLEVEL_SET     0xA1
#define EDR_MSG_OPCODE_MDRLOG           0xA2
#define EDR_MSG_OPCODE_RECOVERY         0xA3

struct edr_exception_msg {
	uint8_t  need_callback;
	uint8_t  dev_id;
	uint16_t main_type;
	uint16_t sub_type;
	uint16_t log_dump_mask;
	uint64_t frame_id;
	char     mdr_path[24];
};

struct edr_node {
	struct list_head head;
	struct mutex lock;
	wait_queue_head_t wq;
};

struct edr_buf_msg {
	uint32_t usage;
	uint32_t size;
	uint64_t hwaddr;
};

struct edr_fault_inject_msg {
	uint8_t cmd;
	uint8_t cameraid;
	uint8_t sensorid;
	uint8_t interfaceid;
	char    param[12];
};

struct edr_fault_inject_ack_msg {
	uint8_t  cam_id;
	uint8_t  status;
	uint16_t subdev_id;
	uint16_t interface_id;
	uint16_t reserved;
};

struct edr_ramtrace_msg {
	uint32_t mode;
	uint32_t index;
	uint64_t size;
};

struct edr_perfevent_msg {
	uint32_t perf_event;
	uint32_t log_dump_mask;
	uint64_t time_cost;
};

struct TimeZone {
	uint8_t month;
	uint8_t day;
	uint16_t hour;
};

struct edr_msg {
	uint8_t  opcode;
	uint8_t  mdr_needed;
	uint16_t reserved;
	uint32_t msg_id;
	uint64_t timestamp;
	union {
		struct edr_exception_msg          exception_event;
		struct edr_buf_msg                       buf_info;
		struct edr_fault_inject_msg          fault_inject;
		struct edr_fault_inject_ack_msg  fault_inject_ack;
		struct edr_ramtrace_msg              ramtrace_msg;
		struct edr_perfevent_msg            perfevent_msg;
		struct TimeZone                       edrtimezone;
		int                                  mm_dump_size;
	};
	struct list_head list;
};

struct edr_recovery_msg {
	uint16_t submodule_id;
	uint16_t error_type;
};

struct EdrIpcAp2Isp {
	uint64_t msgid;
	uint32_t opcode;
	union {
		struct edr_buf_msg              buf_info;
		struct TimeZone              edrtimezone;
		struct edr_fault_inject_msg  faultinject;
		int                             loglevel;
		struct edr_recovery_msg        faultinfo;
	};
};

#define EDR_DEBUG      1

extern struct edr_node *edr_data;
extern char logpath[24];
extern atomic_t sync_done;
extern bool signal_quit_flag;
extern bool mdr_submit_control;
extern wait_queue_head_t sync_wq;

void submit_api_sync(struct edr_msg *event);
void submit_api(struct edr_exception_msg *event);
void submit_fw_api(struct edr_msg *event);
void edr_wake_event_queue(void);
void edr_flush_event_queue(void);

typedef int (*edr_ipc_send_t)(void *data, unsigned int len, int flag);
void edr_register_ipc_send(edr_ipc_send_t func);


typedef void (*edr_ramlog_level_set_t)(int level);
void edr_register_ramlog_level(edr_ramlog_level_set_t func);

typedef bool (*get_log_info_t)(void);
extern void register_log_info_callback(get_log_info_t func);

//domain: 0(fw) 1(drv) 2(hal)
void edr_drv_submit_api(uint16_t type, uint16_t subtype, uint16_t loginfo, uint8_t reset, uint8_t domain, uint64_t frameid);
void edr_fw_submit_api(struct edr_msg *ipc_edr_msg);
//for subsystem
int edr_drv_submit_api_sync(uint16_t type, uint16_t subtype, uint16_t loginfo, char *path);

typedef int (*cam_get_log_level_func_t)(void);
void edr_register_get_log_level(cam_get_log_level_func_t func);
extern cam_get_log_level_func_t edr_get_log_level_ptr;
int edr_dump_log_complete(void);


#endif
