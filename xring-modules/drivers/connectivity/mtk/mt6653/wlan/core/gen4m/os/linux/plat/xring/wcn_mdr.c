// SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 * Licensed under the Apache License, Version 2.0 (the "License").
 */
#ifdef CFG_XRING_TRIGGER_CRASH
#include "linux/kstrtox.h"
#include "wcn_mdr.h"
#include "gl_os.h"

static int flag_ssr_on = 0;
module_param(flag_ssr_on, int, S_IRUSR | S_IWUSR);


static struct mdr_exception_info_s wcn_exception[] = {
	[0] = {
		.e_modid            = (u32)MODID_WCN_WIFI_RESET,
		.e_modid_end        = (u32)MODID_WCN_WIFI_RESET,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_WAIT,
		.e_notify_core_mask = MDR_WCN,
		.e_reset_core_mask  = MDR_WCN,
		.e_from_core        = MDR_WCN,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = WCN_S_EXCEPTION,
		.e_exce_subtype     = WCN_S_WIFI_RST_FAULT,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "wcn",
		.e_desc             = "wifi rst exception",
	},
	[1] = {
		.e_modid            = (u32)MODID_WCN_WIFI_FwNotifyL05,
		.e_modid_end        = (u32)MODID_WCN_WIFI_FwNotifyL05,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_WAIT,
		.e_notify_core_mask = MDR_WCN,
		.e_reset_core_mask  = MDR_WCN,
		.e_from_core        = MDR_WCN,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = WCN_S_EXCEPTION,
		.e_exce_subtype     = WCN_S_WIFI_FwNotifyL05,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "wcn",
		.e_desc             = "wifi FwNotifyL05 exception",
	},
	[2] = {
		.e_modid            = (u32)MODID_WCN_WIFI_FwNotifyTriggerL0,
		.e_modid_end        = (u32)MODID_WCN_WIFI_FwNotifyTriggerL0,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_WAIT,
		.e_notify_core_mask = MDR_WCN,
		.e_reset_core_mask  = MDR_WCN,
		.e_from_core        = MDR_WCN,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = WCN_S_EXCEPTION,
		.e_exce_subtype     = WCN_S_WIFI_FwNotifyTriggerL0,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "wcn",
		.e_desc             = "wifi FwNotifyTriggerL0 exception",
	},
	[3] = {
		.e_modid            = (u32)MODID_WCN_BT_RESET,
		.e_modid_end        = (u32)MODID_WCN_BT_RESET,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_WAIT,
		.e_notify_core_mask = MDR_WCN,
		.e_reset_core_mask  = MDR_WCN,
		.e_from_core        = MDR_WCN,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = WCN_S_EXCEPTION,
		.e_exce_subtype     = WCN_S_BT_RST_FAULT,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "wcn",
		.e_desc             = "BT exception",
	},
};

static void mdr_wcn_dump(u32 modid, u32 etype,
		u64 coreid, char *log_path, pfn_cb_dump_done pfn_cb, void *data)
{
	extern void SalogPush(void);
	SalogPush();
}

static void mdr_wcn_reset(u32 modid, u32 etype, u64 coreid, void *data)
{
	DBGLOG(INIT, INFO, "Do nothing...");
}


int wcn_mdr_exception_register(void)
{
	int i;

	struct mdr_register_module_result info;
	struct mdr_module_ops wcn_ops = {
		.ops_dump = mdr_wcn_dump,
		.ops_reset = mdr_wcn_reset,
		/* .ops_data = some-args */
	};

	for (i = 0; i < ARRAY_SIZE(wcn_exception); i++) {
		/* this function is implemented by mdr and return 0 when error */
		if (mdr_register_exception(&wcn_exception[i]) == 0) {
			DBGLOG(INIT, INFO, "Register WCN MDR exception[%s] failed",
				wcn_exception[i].e_desc);
			return -EINVAL;
		}
	}
	mdr_register_module_ops(MDR_WCN, &wcn_ops, &info);
	DBGLOG(INIT, INFO, "Register WCN MDR exception OK");

	return 0;
}

int wcn_mdr_exception_unregister(void)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(wcn_exception); i++) {
		if (mdr_unregister_exception(wcn_exception[i].e_modid)) {
			DBGLOG(INIT, INFO, "Unregister WCN MDR [%s] failed",
			wcn_exception[i].e_desc);
			return -EINVAL;
		}
	}
	mdr_unregister_module_ops(MDR_WCN);
	DBGLOG(INIT, INFO, "Unregister WCN MDR exception OK");

	return 0;
}

void wcn_mdr_trigger_exception(modid_wcn type)
{
	if(flag_ssr_on == 1) {
		DBGLOG(INIT, INFO, "received WCN reset, do not trigger crash.");
		return;
	}
	DBGLOG(INIT, DEBUG, "MDR: wait coredump write to disk");
	kalMsleep(10000);
	mdr_system_error(type, 0, 0);
}
#endif
