#ifndef _MINET_TC_LIMITER_H_
#define _MINET_TC_LIMITER_H_

#include "minet_idletimer.h"

/**
 * tc limiter list types
 * high: high priority uid
 * white: white list uid
 * temp white: temp white list uid
 * black: black list uid
 */
#define TC_LIST_HIGH		1
#define TC_LIST_WHITE		2
#define TC_LIST_TEMP_WHITE	4
#define TC_LIST_BLACK		8
#define TC_LIST_MASK		0x0f
/**
 * tc limiter list options
 * option add: add uid to list with type
 * option remove: remove uid from list with type
 * option clear: clear tc list. ignore uid and type
 */
#define TC_LIST_OPT_ADD		1
#define TC_LIST_OPT_REMOVE	2
#define TC_LIST_OPT_CLEAR	3

/**
 * data struct for netlink
 */
typedef struct _tc_set_app {
	u8 type; // bit0:tc high; bit1:tc white; bit2:tc temp white; bit3:tc black;
	u8 opt; // 1:add; 2:remove; 3:clear;
	u32 uid_aid;
} tc_set_app;

/**
 * tc config version
 * 0 disable otherwise enable
 * version 1: idletimer tc high;
 * version 2: tc white/black/temp white;
 */
#define TC_CONFIG_VERSION_DISABLE 0
#define TC_CONFIG_VERSION_IDLETIMER 1
#define TC_CONFIG_VERSION_TC_LIST 2
#define TC_CONFIG_VERSION_SUPPORT TC_CONFIG_VERSION_IDLETIMER

// 0x20000000/0x30000000
typedef struct _tc_set_config {
	u32 version;
	// tc controller ct mark
    u32 mask;
    u32 white_mark;
    u32 black_mark;
	// android system uid definition
	u32 aid_user_offset;
	u32 aid_app_start;
} tc_set_config;

/**
 * MINET_CMD_TC_REPLY
 * MINET_ATTR_COMMON: tc_reply_common
 */
#define TC_REPLY_SUCCESS 0
#define TC_REPLY_REENABLE 1
#define TC_REPLY_UNSPECIFIC_ERROR 2
#define TC_REPLY_INVALID_PARAM 3
#define TC_REPLY_NOMEM 4

typedef struct _tc_reply_common {
	u32 version;
	u32 error_code;
	u32 payload_len;
} tc_reply_common;

typedef struct _tc_dump_config {
	u32 version;
	u32 mask;
	u32 white_mark;
	u32 black_mark;
	u32 aid_user_offset;
	u32 aid_app_start;
	u32 max_version;
	// tc high idletimer
	u32 timeout;
	char label[MAX_NAME_LEN];
	char iniface[IFNAMSIZ];
	unsigned char iniface_mask[IFNAMSIZ];
} tc_dump_config;

/**
 * MINET_CMD_TC_REPLY
 * MINET_ATTR_DUMP_TC_LIST: tc_dump_app_list
 * content:
 * 	app_uid : u32
 * 	type  : u8
 */
#define TC_DUMP_APP_LIST_VERSION_TYPE 1
#define TC_DUMP_APP_LIST_VERSION TC_DUMP_APP_LIST_VERSION_TYPE

typedef struct _tc_dump_app_list {
	u32 ver;
	u32 count;
} tc_dump_app_list;

void tl_after_filter_in(struct sk_buff *skb, u32 uid);
int minet_tc_limiter_init(void);
void minet_tc_limiter_finit(void);

#endif /* _MINET_TC_LIMITER_H_ */