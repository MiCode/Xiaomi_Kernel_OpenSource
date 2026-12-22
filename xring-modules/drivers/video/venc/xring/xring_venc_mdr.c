// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#include <linux/kstrtox.h>
#include "xring/xring_venc_mdr.h"
#include "xring/xring_venc_log.h"
#include <dt-bindings/xring/common/mntn/mdr_pub.h>
/*
 * Chip platforms after xring_o3 all use the xrisp_edr_common.h
 * header file to adapt to the edr logcat file dump function.
 */
#if IS_ENABLED(CONFIG_XRING_ISP_EDR)
#include "xrisp_edr_common.h"

#ifndef EDR_LOGCAT_DUMP
#define EDR_LOGCAT_DUMP
#endif
#endif

#define MDR_VENC_EXP_TYPE_MAX 4
static struct mdr_exception_info_s g_venc_exception[MDR_VENC_EXP_TYPE_MAX] = {
	[0] = {
		.e_modid            = (u32)MODID_VPU_ENC_WDT_EXCEPTION,
		.e_modid_end        = (u32)MODID_VPU_ENC_WDT_EXCEPTION,
		.e_process_priority = MDR_OTHER,
		.e_reboot_priority  = MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_VENC,
		.e_reset_core_mask  = MDR_VENC,
		.e_from_core        = MDR_VENC,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = VPU_S_EXCEPTION,
		.e_exce_subtype     = VPU_S_ENC_WDT,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "VENC",
		.e_desc             = "vpu encoding watchdog exception",
	},
	[1] = {
		.e_modid            = (u32)MODID_VPU_ENC_NOC_EXCEPTION,
		.e_modid_end        = (u32)MODID_VPU_ENC_NOC_EXCEPTION,
		.e_process_priority = MDR_OTHER,
		.e_reboot_priority  = MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_VENC,
		.e_reset_core_mask  = MDR_VENC,
		.e_from_core        = MDR_VENC,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = VPU_S_EXCEPTION,
		.e_exce_subtype     = VPU_S_ENC_NOC,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "VENC",
		.e_desc             = "vpu encoding noc exception",
	},
	[2] = {
		.e_modid            = (u32)MODID_VPU_ENC_HANG_EXCEPTION,
		.e_modid_end        = (u32)MODID_VPU_ENC_HANG_EXCEPTION,
		.e_process_priority = MDR_OTHER,
		.e_reboot_priority  = MDR_REBOOT_NOW,
		.e_notify_core_mask = MDR_VENC,
		.e_reset_core_mask  = MDR_VENC,
		.e_from_core        = MDR_VENC,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = VPU_S_EXCEPTION,
		.e_exce_subtype     = VPU_S_ENC_HANG_FAULT,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "VENC",
		.e_desc             = "vpu encoding hang, not working",
	},
	[3] = {
		.e_modid            = (u32)MODID_VPU_ENC_EXTERNAL_TIMEOUT_EXCEPTION,
		.e_modid_end        = (u32)MODID_VPU_ENC_EXTERNAL_TIMEOUT_EXCEPTION,
		.e_process_priority = MDR_OTHER,
		.e_reboot_priority  = MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_VENC,
		.e_reset_core_mask  = MDR_VENC,
		.e_from_core        = MDR_VENC,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = VPU_S_EXCEPTION,
		.e_exce_subtype     = VPU_S_ENC_EXTERNAL_TIMEOUT,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "VENC",
		.e_desc             = "vpu encoding external timeout exception",
	}
};

static void mdr_venc_dump(u32 modid, u32 etype,
		u64 coreid, char *log_path, pfn_cb_dump_done pfn_cb, void *data)
{
	int ret = 0;

	if (!data) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "Invalid input data parameter");
		return;
	}

	xring_venc_klog(XRING_LOGLVL_ERROR, "===>moid=0x%x!!!\n", modid);

#ifdef EDR_LOGCAT_DUMP
	switch (modid) {
	case MODID_VPU_ENC_HANG_EXCEPTION:
		ret = edr_drv_submit_api_sync(XRING_S_VPU_ENC, VPU_ENC_HANG_EXCEPTION, EDR_LOGCAT, log_path);
		break;
	case MODID_VPU_ENC_WDT_EXCEPTION:
		ret = edr_drv_submit_api_sync(XRING_S_VPU_ENC, VPU_ENC_WDT_EXCEPTION, EDR_LOGCAT, log_path);
		break;
	case MODID_VPU_ENC_NOC_EXCEPTION:
		ret = edr_drv_submit_api_sync(XRING_S_VPU_ENC, VPU_ENC_NOC_EXCEPTION, EDR_LOGCAT, log_path);
		break;
	case MODID_VPU_ENC_EXTERNAL_TIMEOUT_EXCEPTION:
		ret = edr_drv_submit_api_sync(XRING_S_VPU_ENC, VPU_ENC_TIMEOUT_EXCEPTION, EDR_LOGCAT, log_path);
		break;
	default:
		xring_venc_klog(XRING_LOGLVL_ERROR, "===>modid=%u !!!\n", modid);
		return;
	}
	xring_venc_klog(XRING_LOGLVL_ERROR, "===>edr_drv_submit_api_sync %s !!!\n", (ret < 0) ? "fail" : "success");
#endif

	xring_venc_klog(XRING_LOGLVL_ERROR, "modid[%x], etype[%x], coreid[%llx], log_path[%s]\n",
		modid, etype, coreid, log_path);
}

static void mdr_venc_reset(u32 modid, u32 etype, u64 coreid, void *data)
{
	int ret = 0;

	if (!data) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "Invalid input data parameter");
		return;
	}
	xring_venc_klog(XRING_LOGLVL_WARNING, "modid[%x], etype[%x], coreid[%llx]\n", modid, etype, coreid);
}

static int mdr_venc_exception_register(struct device *dev)
{
	int ret = 0;
	int i = 0;
	struct mdr_register_module_result info;
	struct mdr_module_ops venc_ops = {
		.ops_dump = mdr_venc_dump,
		.ops_reset = mdr_venc_reset,
		.ops_data = dev,
	};

	xring_venc_klog(XRING_LOGLVL_INFO, "[%s]%d enter.\n", __func__, __LINE__);

	if (!dev)
		return -EINVAL;

	for (i = 0; i < MDR_VENC_EXP_TYPE_MAX; i++) {
		/* this function is implemented by mdr and return 0 when error */
		ret = mdr_register_exception(&g_venc_exception[i]);
		if (ret == 0) {
			xring_venc_klog(XRING_LOGLVL_ERROR, "VPU exception %d register fail, ret %d.\n", i, ret);
			return -EINVAL;
		}
	}

	/* this function is implemented by mdr and return negative value when error */
	ret = mdr_register_module_ops(MDR_VENC, &venc_ops, &info);
	if (ret < 0) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "VPU module register fail");
		return ret;
	}
	return 0;
}

static int mdr_venc_exception_unregister(struct device *dev)
{
	int ret = 0;
	int i = 0;

	if (!dev)
		return -EINVAL;

	for (i = 0; i < MDR_VENC_EXP_TYPE_MAX; i++) {
		/* this function is implemented by mdr and return 0 when error */
		ret = mdr_unregister_exception(g_venc_exception[i].e_modid);
		if (ret) {
			xring_venc_klog(XRING_LOGLVL_ERROR, "VPU exception %d unregister fail, ret %d.\n", i, ret);
			return -EINVAL;
		}
	}

	ret = mdr_unregister_module_ops(MDR_VENC);
	if (ret) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "VPU module unregister fail");
		return ret;
	}
	return 0;
}

struct xring_venc_mdr_ops xring_venc_mdr_ops = {
	.mdr_init = mdr_venc_exception_register,
	.mdr_deinit = mdr_venc_exception_unregister,
};
