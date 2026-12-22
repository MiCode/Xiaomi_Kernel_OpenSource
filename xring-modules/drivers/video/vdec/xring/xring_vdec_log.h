/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#ifndef _XRING_VDEC_LOG_H_
#define _XRING_VDEC_LOG_H_

#include <linux/types.h>
#include "xring_vpu_log.h"

// Set log level of all driver groups to Verbose
#define XRING_VDEC_LOGMASK_DEFAULT 0xF0000FFFF

extern int vsi_kloglvl;
extern ulong vsi_klogMask;

enum {
	LOGMASK_VDEC  = 0,		// log vdec driver
	LOGMASK_VCMD  = 4,		// log vcmd
	LOGMASK_PM    = 8,		// log vdec power manager
	LOGMASK_CM    = 12,		// log clk manager
	LOGMASK_AXIFE = 16,		// log axife
	LOGMASK_MDR   = 20,		// log mdr
	LOGMASK_MMU   = 24,		// log mmu
	LOGMASK_REG   = 28,		// log register operations
	LOGMASK_WFD   = 32,		// log wfd
	LOGMASK_Max   = 60,
};

#define xring_klog(module, mask, lvl, fmt, ...) { \
	if (lvl <= XRING_LOGLVL_WARNING) { \
		vpu_klog_base("[VDEC %s]["module"]", lvl, fmt, ##__VA_ARGS__); \
	} else if (lvl <= vsi_kloglvl) { \
		if (lvl <= ((vsi_klogMask >> (mask)) & 0xF)) \
			vpu_klog_base("[VDEC %s]["module"]", lvl, fmt, ##__VA_ARGS__); \
	} \
}

#define xring_vdec_init_klog(lvl, fmt, ...) { \
	if (lvl <= XRING_LOGLVL_INFO)	{ \
		vpu_klog_base("[VDEC %s][INIT ]", lvl, fmt, ##__VA_ARGS__); \
	} else if (lvl <= vsi_kloglvl) { \
		if (lvl <= ((vsi_klogMask >> LOGMASK_VDEC) & 0xF)) \
			vpu_klog_base("[VDEC %s][VDEC ]", lvl, fmt, ##__VA_ARGS__); \
	} \
}

#define xring_vdec_klog(lvl, fmt, ...) \
	xring_klog("VDEC ", LOGMASK_VDEC, lvl, fmt, ##__VA_ARGS__)
#define xring_vcmd_klog(lvl, fmt, ...) \
	xring_klog("VCMD ", LOGMASK_VCMD, lvl, fmt, ##__VA_ARGS__)
#define xring_vdec_pm_klog(lvl, fmt, ...) \
	xring_klog("PM   ", LOGMASK_PM, lvl, fmt, ##__VA_ARGS__)
#define xring_vdec_cm_klog(lvl, fmt, ...) \
	xring_klog("CM   ", LOGMASK_CM, lvl, fmt, ##__VA_ARGS__)
#define xring_vdec_axife_klog(lvl, fmt, ...) \
	xring_klog("AXIFE", LOGMASK_AXIFE, lvl, fmt, ##__VA_ARGS__)
#define xring_vdec_mdr_klog(lvl, fmt, ...) \
	xring_klog("MDR  ", LOGMASK_MDR, lvl, fmt, ##__VA_ARGS__)
#define xring_vdec_mmu_klog(lvl, fmt, ...) \
	xring_klog("MMU  ", LOGMASK_MMU, lvl, fmt, ##__VA_ARGS__)
#define xring_vdec_reg_klog(lvl, fmt, ...) \
	xring_klog("REG  ", LOGMASK_REG, lvl, fmt, ##__VA_ARGS__)
#define xring_vdec_axi2to1_klog(lvl, fmt, ...) \
	xring_klog("AXI2TO1", LOGMASK_REG, lvl, fmt, ##__VA_ARGS__)
#define xring_vdec_wfd_klog(lvl, fmt, ...) \
	xring_klog("WFD  ", LOGMASK_WFD, lvl, fmt, ##__VA_ARGS__)

#endif
