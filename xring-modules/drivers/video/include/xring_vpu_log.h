/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
 */
#ifndef _XRING_VPU_LOG_H_
#define _XRING_VPU_LOG_H_

/* xring log level enumeration */
enum {
	XRING_LOGLVL_ERROR    = 0,		// log error
	XRING_LOGLVL_WARNING  = 1,		// log warning msg
	XRING_LOGLVL_INFO     = 2,		// log info msg
	XRING_LOGLVL_DEBUG    = 3,		// log all debug msg
	XRING_LOGLVL_VERBOSE  = 4,		// log all
	XRING_LOGLVL_NUM,
};

/* brief dump register tag */
enum {
	DUMP_REGISTER_LEVEL_VERBOSE = 0,			//dump all registers in isr
	DUMP_REGISTER_LEVEL_BRIEF,					//dump brief registers in isr
	DUMP_REGISTER_LEVEL_VERBOSE_ONERROR,		//dump all registers on error
	DUMP_REGISTER_LEVEL_BRIEF_ONERROR,			//dump brief registers on error
};

/* vsi log level enumeration */
enum {
	LOGLVL_VERBOSE = 0,		// log all
	LOGLVL_FLOW,			// log all debug msg
	LOGLVL_CONFIG,			// log ctrl/config info, mostly at beginning
	LOGLVL_BRIEF,			// log critical point
	LOGLVL_INFO,		    // log info msg
	LOGLVL_DEBUG,		    // log all debug msg
	LOGLVL_WARNING,			// log warning msg
	LOGLVL_ERROR,			// log error
};

static inline int convert_log_level(int level)
{
	int _result;

	switch (level) {
	case LOGLVL_VERBOSE:
		_result = XRING_LOGLVL_VERBOSE;
		break;
	case LOGLVL_FLOW:
		_result = XRING_LOGLVL_DEBUG;
		break;
	case LOGLVL_CONFIG:
		_result = XRING_LOGLVL_DEBUG;
		break;
	case LOGLVL_BRIEF:
		_result = XRING_LOGLVL_INFO;
		break;
	case LOGLVL_INFO:
		_result = XRING_LOGLVL_INFO;
		break;
	case LOGLVL_DEBUG:
		_result = XRING_LOGLVL_DEBUG;
		break;
	case LOGLVL_WARNING:
		_result = XRING_LOGLVL_WARNING;
		break;
	case LOGLVL_ERROR:
		_result = XRING_LOGLVL_ERROR;
		break;
	default:
		_result = XRING_LOGLVL_ERROR;
		break;
	}
	return _result;
}

static char *kloglevel[XRING_LOGLVL_NUM] = {"E", "W", "I", "D", "V"};

#define vpu_klog_base(tag, lvl, fmt, ...) {	\
	if (lvl == XRING_LOGLVL_ERROR)	\
		pr_err(tag "[%s:%d]: " fmt, kloglevel[lvl], __func__, __LINE__, ##__VA_ARGS__);	\
	else if (lvl == XRING_LOGLVL_WARNING)	\
		pr_warn(tag "[%s:%d]: " fmt, kloglevel[lvl], __func__, __LINE__, ##__VA_ARGS__);	\
	else if (lvl >= XRING_LOGLVL_INFO)	\
		pr_info(tag "[%s:%d]: " fmt, kloglevel[lvl], __func__, __LINE__, ##__VA_ARGS__);	\
}
#endif
