/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#ifndef ADSP_SSR_DRIVER_H_
#define ADSP_SSR_DRIVER_H_

#include <asm/bitops.h>
#include <asm/io.h>
#include <linux/types.h>
#include <linux/platform_device.h>

#include <dt-bindings/xring/platform-specific/fcm_acpu_address_map.h>
#include <dt-bindings/xring/platform-specific/audio_sys.h>
#include <dt-bindings/xring/platform-specific/audio_crg.h>
#include <dt-bindings/xring/platform-specific/lpis_actrl.h>
#include <dt-bindings/xring/platform-specific/DW_apb_wdt_header.h>
#include <dt-bindings/xring/platform-specific/memory_layout.h>
#include <dt-bindings/xring/common/mntn/mdr_pub.h>

#define ADSP_MARK_REG                 (ACPU_LPIS_ACTRL + LPIS_ACTRL_AUDSYS_RESERVED2)
#define AUD_0_SYS_M_INTR_FROM_ACPU    (ACPU_AUDIO_CFG + AUDIO_SYS_INTR_DEBUG_ACPU_ADSP0_INT_FORCE)
#define AUD_1_SYS_M_INTR_FROM_ACPU    (ACPU_AUDIO_CFG + AUDIO_SYS_INTR_DEBUG_ACPU_ADSP1_INT_FORCE)
#define AUD_SYS_WDT_INIT              (ACPU_AUDIO_CRG + AUDIO_CRG_RST0_CLR)
#define AUD_SYS_WDT_DEINIT            (ACPU_AUDIO_CRG + AUDIO_CRG_RST0_SET)

#define PHONE_DSP_CORE0_UNCACHELOG_ADDR     (XR_ADSP_RUN_MEM_BASE + 0x14A0600)
#define PHONE_DSP_CORE1_UNCACHELOG_ADDR     (XR_ADSP_RUN_MEM_BASE + 0x17F0000)
#define DSP_UNCACHELOG_SIZE                 (0x10000)

#define PHONE_DSP_CORE0_DDR_MEM             (XR_ADSP_RUN_MEM_BASE + 0xB80000)
#define PHONE_DSP_CORE0_DDR_SIZE            0x980000
#define PHONE_DSP_CORE0_TCM_MEM             (0xCE980000)
#define PHONE_DSP_CORE0_TCM_SIZE            0x80000

#define PHONE_DSP_CORE1_DDR0_MEM            (XR_ADSP_RUN_MEM_BASE + 0x700000)
#define PHONE_DSP_CORE1_DDR0_SIZE           0x300000
#define PHONE_DSP_CORE1_DDR1_MEM            (XR_ADSP_RUN_MEM_BASE + 0x1500000)
#define PHONE_DSP_CORE1_DDR1_SIZE           0x300000
#define PHONE_DSP_CORE1_DDR2_MEM            (XR_ADSP_RUN_MEM_BASE + 0x2200000)
#define PHONE_DSP_CORE1_DDR2_SIZE           0x300000
#define PHONE_DSP_CORE1_DDR3_MEM            (XR_ADSP_RUN_MEM_BASE + 0x14A0000)
#define PHONE_DSP_CORE1_DDR3_SIZE           0xF7000
#define PHONE_DSP_CORE1_TCM_MEM             (0xCEA88000)
#define PHONE_DSP_CORE1_TCM_SIZE            0x9000


#define IOREMAP_REGISTER_SIZE               0x4

#define ADSP_RESET_WAIT_TIME                300

/* clear wdt timeout intr */
#define WDOG_COUNTER_RESTART_KICK_VALUE     0x76

/* open INTR_FROM_ACPU W1P */
#define AUDIO_SYS_M_INTR_FROM_ACPU_VALUE    0x1

#define ADSP_SSR_UEVENT_BUF_MAXLEN          (128)
#define ADSP_UEVENT_RESET_OPEN              "reset_open"
#define ADSP_UEVENT_RESET_CLOSE             "reset_close"

#define ADSP_ASSERT_SUBTYPE_WDT             33
#define ADSP_ASSERT_SUBTYPE_IPC_TIMEOUT     34

#define MODID_ADSP_0_ILLEGAL_INSTRUCTION      0x84000001
#define MODID_ADSP_0_FETCH_ERR                0x84000002
#define MODID_ADSP_0_LOAD_ERR                 0x84000003
#define MODID_ADSP_0_ILLEGAL_NEXT_PC_VALUE    0x84000004
#define MODID_ADSP_0_DIVIDE_BY_ZERO           0x84000005
#define MODID_ADSP_0_UNALIGNED_LOAD           0x84000006
#define MODID_ADSP_0_MEM_NOT_FETCH            0x84000007
#define MODID_ADSP_0_MEM_NOT_LOAD             0x84000008
#define MODID_ADSP_0_MEM_NOT_STORE            0x84000009
#define MODID_ADSP_0_WRITE_ERR                0x8400000a
#define MODID_ADSP_0_WDT                      0x8400000b
#define MODID_ADSP_0_IPC_TIMEOUT              0x8400000c
#define MODID_ADSP_0_VOTEMSG_ERROR            0x8400000d
#define MODID_ADSP_0_ERROR_BRANCH             0x8400000e
#define MODID_ADSP_0_STACK_OVERFLOW           0x8400000f
#define MODID_ADSP_0_OTHER                    0x84000010
#define MODID_ADSP_1_ILLEGAL_INSTRUCTION      0x84000011
#define MODID_ADSP_1_FETCH_ERR                0x84000012
#define MODID_ADSP_1_LOAD_ERR                 0x84000013
#define MODID_ADSP_1_ILLEGAL_NEXT_PC_VALUE    0x84000014
#define MODID_ADSP_1_DIVIDE_BY_ZERO           0x84000015
#define MODID_ADSP_1_UNALIGNED_LOAD           0x84000016
#define MODID_ADSP_1_MEM_NOT_FETCH            0x84000017
#define MODID_ADSP_1_MEM_NOT_LOAD             0x84000018
#define MODID_ADSP_1_MEM_NOT_STORE            0x84000019
#define MODID_ADSP_1_WRITE_ERR                0x8400001a
#define MODID_ADSP_1_WDT                      0x8400001b
#define MODID_ADSP_1_IPC_TIMEOUT              0x8400001c
#define MODID_ADSP_1_VOTEMSG_ERROR            0x8400001d
#define MODID_ADSP_1_ERROR_BRANCH             0x8400001e
#define MODID_ADSP_1_STACK_OVERFLOW           0x8400001f
#define MODID_ADSP_1_OTHER                    0x84000020
#define MODID_ADSP_NNE_INFER_ERROR            0x84000021
#define MODID_ADSP_NNE_INFER_TIMEOUT          0x84000022

#define ADSP_MDR_EXP_TYPE_MAX                 0x22

static struct mdr_exception_info_s g_adsp_exp[ADSP_MDR_EXP_TYPE_MAX] = {
	[0] = {
		.e_modid            = (u32)MODID_ADSP_0_ILLEGAL_INSTRUCTION,
		.e_modid_end        = (u32)MODID_ADSP_0_ILLEGAL_INSTRUCTION,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask  = MDR_AUDIO,
		.e_from_core        = MDR_AUDIO,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_ILLEGAL_INSTRUCTION,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "ADSP",
		.e_desc             = "ADSP CORE0 ILLEGAL INSTRUCTION",
	},
	[1] = {
		.e_modid            = (u32)MODID_ADSP_0_FETCH_ERR,
		.e_modid_end        = (u32)MODID_ADSP_0_FETCH_ERR,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask  = MDR_AUDIO,
		.e_from_core        = MDR_AUDIO,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_FETCH_ERR,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "ADSP",
		.e_desc             = "ADSP CORE0 FETCH ERR",
	},
	[2] = {
		.e_modid            = (u32)MODID_ADSP_0_LOAD_ERR,
		.e_modid_end        = (u32)MODID_ADSP_0_LOAD_ERR,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask  = MDR_AUDIO,
		.e_from_core        = MDR_AUDIO,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_LOAD_ERR,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "ADSP",
		.e_desc             = "ADSP CORE0 LOAD ERROR",
	},
	[3] = {
		.e_modid            = (u32)MODID_ADSP_0_ILLEGAL_NEXT_PC_VALUE,
		.e_modid_end        = (u32)MODID_ADSP_0_ILLEGAL_NEXT_PC_VALUE,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask  = MDR_AUDIO,
		.e_from_core        = MDR_AUDIO,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_ILLEGAL_NEXT_PC_VALUE,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "ADSP",
		.e_desc             = "ADSP CORE0 ILLEGAL NEXT PC VALUE",
	},
	[4] = {
		.e_modid            = (u32)MODID_ADSP_0_DIVIDE_BY_ZERO,
		.e_modid_end        = (u32)MODID_ADSP_0_DIVIDE_BY_ZERO,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask  = MDR_AUDIO,
		.e_from_core        = MDR_AUDIO,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_DIVIDE_BY_ZERO,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "ADSP",
		.e_desc             = "ADSP CORE0 DIVIDE BY ZERO",
	},
	[5] = {
		.e_modid            = (u32)MODID_ADSP_0_UNALIGNED_LOAD,
		.e_modid_end        = (u32)MODID_ADSP_0_UNALIGNED_LOAD,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask  = MDR_AUDIO,
		.e_from_core        = MDR_AUDIO,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_UNALIGNED_LOAD,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "ADSP",
		.e_desc             = "ADSP CORE0 UNALIGNED LOAD",
	},
	[6] = {
		.e_modid            = (u32)MODID_ADSP_0_MEM_NOT_FETCH,
		.e_modid_end        = (u32)MODID_ADSP_0_MEM_NOT_FETCH,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask  = MDR_AUDIO,
		.e_from_core        = MDR_AUDIO,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_MEM_NOT_FETCH,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "ADSP",
		.e_desc             = "ADSP CORE0 MEM NOT FETCH",
	},
	[7] = {
		.e_modid            = (u32)MODID_ADSP_0_MEM_NOT_LOAD,
		.e_modid_end        = (u32)MODID_ADSP_0_MEM_NOT_LOAD,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask  = MDR_AUDIO,
		.e_from_core        = MDR_AUDIO,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_MEM_NOT_LOAD,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "ADSP",
		.e_desc             = "ADSP CORE0 MEM NOT LOAD",
	},
	[8] = {
		.e_modid            = (u32)MODID_ADSP_0_MEM_NOT_STORE,
		.e_modid_end        = (u32)MODID_ADSP_0_MEM_NOT_STORE,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask  = MDR_AUDIO,
		.e_from_core        = MDR_AUDIO,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_MEM_NOT_STORE,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "ADSP",
		.e_desc             = "ADSP CORE0 MEM NOT STORE",
	},
	[9] = {
		.e_modid            = (u32)MODID_ADSP_0_WRITE_ERR,
		.e_modid_end        = (u32)MODID_ADSP_0_WRITE_ERR,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask  = MDR_AUDIO,
		.e_from_core        = MDR_AUDIO,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_WRITE_ERR,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "ADSP",
		.e_desc             = "ADSP CORE0 WRITE ERROR",
	},
	[10] = {
		.e_modid            = (u32)MODID_ADSP_0_WDT,
		.e_modid_end        = (u32)MODID_ADSP_0_WDT,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask  = MDR_AUDIO,
		.e_from_core        = MDR_AUDIO,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_WDT,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "ADSP",
		.e_desc             = "ADSP CORE0 WDT",
	},
	[11] = {
		.e_modid            = (u32)MODID_ADSP_0_IPC_TIMEOUT,
		.e_modid_end        = (u32)MODID_ADSP_0_IPC_TIMEOUT,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask  = MDR_AUDIO,
		.e_from_core        = MDR_AUDIO,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_IPC_TIMEOUT,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "ADSP",
		.e_desc             = "ADSP CORE0 IPC TIMEOUT",
	},
	[12] = {
		.e_modid            = (u32)MODID_ADSP_0_VOTEMSG_ERROR,
		.e_modid_end        = (u32)MODID_ADSP_0_VOTEMSG_ERROR,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask  = MDR_AUDIO,
		.e_from_core        = MDR_AUDIO,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_VOTEMSG_ERROR,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "ADSP",
		.e_desc             = "ADSP CORE0 VOTEMSG ERROR",
	},
	[13] = {
		.e_modid            = (u32)MODID_ADSP_0_ERROR_BRANCH,
		.e_modid_end        = (u32)MODID_ADSP_0_ERROR_BRANCH,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask  = MDR_AUDIO,
		.e_from_core        = MDR_AUDIO,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_ERROR_BRANCH,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "ADSP",
		.e_desc             = "ADSP CORE0 ERROR BRANCH",
	},
	[14] = {
		.e_modid            = (u32)MODID_ADSP_0_STACK_OVERFLOW,
		.e_modid_end        = (u32)MODID_ADSP_0_STACK_OVERFLOW,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority  = MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask  = MDR_AUDIO,
		.e_from_core        = MDR_AUDIO,
		.e_reentrant        = (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type        = AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_STACK_OVERFLOW,
		.e_upload_flag      = (u32)MDR_UPLOAD_YES,
		.e_from_module      = "ADSP",
		.e_desc             = "ADSP CORE0 STACK OVERFLOW",
	},
	[15] = {
		.e_modid			= (u32)MODID_ADSP_0_OTHER,
		.e_modid_end		= (u32)MODID_ADSP_0_OTHER,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority	= MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask	= MDR_AUDIO,
		.e_from_core		= MDR_AUDIO,
		.e_reentrant		= (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type		= AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_OTHER,
		.e_upload_flag		= (u32)MDR_UPLOAD_YES,
		.e_from_module		= "ADSP",
		.e_desc				= "ADSP CORE0 OTHER ERROR",
	},
	[16] = {
		.e_modid			= (u32)MODID_ADSP_1_ILLEGAL_INSTRUCTION,
		.e_modid_end		= (u32)MODID_ADSP_1_ILLEGAL_INSTRUCTION,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority	= MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask	= MDR_AUDIO,
		.e_from_core		= MDR_AUDIO,
		.e_reentrant		= (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type		= AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_1_ILLEGAL_INSTRUCTION,
		.e_upload_flag		= (u32)MDR_UPLOAD_YES,
		.e_from_module		= "ADSP",
		.e_desc				= "ADSP CORE1 ILLEGAL INSTRUCTION",
	},
	[17] = {
		.e_modid			= (u32)MODID_ADSP_1_FETCH_ERR,
		.e_modid_end		= (u32)MODID_ADSP_1_FETCH_ERR,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority	= MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask	= MDR_AUDIO,
		.e_from_core		= MDR_AUDIO,
		.e_reentrant		= (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type		= AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_1_FETCH_ERR,
		.e_upload_flag		= (u32)MDR_UPLOAD_YES,
		.e_from_module		= "ADSP",
		.e_desc				= "ADSP CORE1 FETCH ERR",
	},
	[18] = {
		.e_modid			= (u32)MODID_ADSP_1_LOAD_ERR,
		.e_modid_end		= (u32)MODID_ADSP_1_LOAD_ERR,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority	= MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask	= MDR_AUDIO,
		.e_from_core		= MDR_AUDIO,
		.e_reentrant		= (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type		= AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_1_LOAD_ERR,
		.e_upload_flag		= (u32)MDR_UPLOAD_YES,
		.e_from_module		= "ADSP",
		.e_desc				= "ADSP CORE1 LOAD ERROR",
	},
	[19] = {
		.e_modid			= (u32)MODID_ADSP_1_ILLEGAL_NEXT_PC_VALUE,
		.e_modid_end		= (u32)MODID_ADSP_1_ILLEGAL_NEXT_PC_VALUE,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority	= MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask	= MDR_AUDIO,
		.e_from_core		= MDR_AUDIO,
		.e_reentrant		= (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type		= AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_1_ILLEGAL_NEXT_PC_VALUE,
		.e_upload_flag		= (u32)MDR_UPLOAD_YES,
		.e_from_module		= "ADSP",
		.e_desc				= "ADSP CORE1 ILLEGAL NEXT PC VALUE",
	},
	[20] = {
		.e_modid			= (u32)MODID_ADSP_1_DIVIDE_BY_ZERO,
		.e_modid_end		= (u32)MODID_ADSP_1_DIVIDE_BY_ZERO,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority	= MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask	= MDR_AUDIO,
		.e_from_core		= MDR_AUDIO,
		.e_reentrant		= (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type		= AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_1_DIVIDE_BY_ZERO,
		.e_upload_flag		= (u32)MDR_UPLOAD_YES,
		.e_from_module		= "ADSP",
		.e_desc				= "ADSP CORE1 DIVIDE BY ZERO",
	},
	[21] = {
		.e_modid			= (u32)MODID_ADSP_1_UNALIGNED_LOAD,
		.e_modid_end		= (u32)MODID_ADSP_1_UNALIGNED_LOAD,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority	= MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask	= MDR_AUDIO,
		.e_from_core		= MDR_AUDIO,
		.e_reentrant		= (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type		= AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_1_UNALIGNED_LOAD,
		.e_upload_flag		= (u32)MDR_UPLOAD_YES,
		.e_from_module		= "ADSP",
		.e_desc				= "ADSP CORE1 UNALIGNED LOAD",
	},
	[22] = {
		.e_modid			= (u32)MODID_ADSP_1_MEM_NOT_FETCH,
		.e_modid_end		= (u32)MODID_ADSP_1_MEM_NOT_FETCH,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority	= MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask	= MDR_AUDIO,
		.e_from_core		= MDR_AUDIO,
		.e_reentrant		= (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type		= AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_1_MEM_NOT_FETCH,
		.e_upload_flag		= (u32)MDR_UPLOAD_YES,
		.e_from_module		= "ADSP",
		.e_desc				= "ADSP CORE1 MEM NOT FETCH",
	},
	[23] = {
		.e_modid			= (u32)MODID_ADSP_1_MEM_NOT_LOAD,
		.e_modid_end		= (u32)MODID_ADSP_1_MEM_NOT_LOAD,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority	= MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask	= MDR_AUDIO,
		.e_from_core		= MDR_AUDIO,
		.e_reentrant		= (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type		= AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_1_MEM_NOT_LOAD,
		.e_upload_flag		= (u32)MDR_UPLOAD_YES,
		.e_from_module		= "ADSP",
		.e_desc				= "ADSP CORE1 MEM NOT LOAD",
	},
	[24] = {
		.e_modid			= (u32)MODID_ADSP_1_MEM_NOT_STORE,
		.e_modid_end		= (u32)MODID_ADSP_1_MEM_NOT_STORE,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority	= MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask	= MDR_AUDIO,
		.e_from_core		= MDR_AUDIO,
		.e_reentrant		= (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type		= AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_1_MEM_NOT_STORE,
		.e_upload_flag		= (u32)MDR_UPLOAD_YES,
		.e_from_module		= "ADSP",
		.e_desc				= "ADSP CORE1 MEM NOT STORE",
	},
	[25] = {
		.e_modid			= (u32)MODID_ADSP_1_WRITE_ERR,
		.e_modid_end		= (u32)MODID_ADSP_1_WRITE_ERR,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority	= MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask	= MDR_AUDIO,
		.e_from_core		= MDR_AUDIO,
		.e_reentrant		= (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type		= AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_1_WRITE_ERR,
		.e_upload_flag		= (u32)MDR_UPLOAD_YES,
		.e_from_module		= "ADSP",
		.e_desc				= "ADSP CORE1 WRITE ERROR",
	},
	[26] = {
		.e_modid			= (u32)MODID_ADSP_1_WDT,
		.e_modid_end		= (u32)MODID_ADSP_1_WDT,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority	= MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask	= MDR_AUDIO,
		.e_from_core		= MDR_AUDIO,
		.e_reentrant		= (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type		= AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_1_WDT,
		.e_upload_flag		= (u32)MDR_UPLOAD_YES,
		.e_from_module		= "ADSP",
		.e_desc				= "ADSP CORE1 WDT",
	},
	[27] = {
		.e_modid			= (u32)MODID_ADSP_1_IPC_TIMEOUT,
		.e_modid_end		= (u32)MODID_ADSP_1_IPC_TIMEOUT,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority	= MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask	= MDR_AUDIO,
		.e_from_core		= MDR_AUDIO,
		.e_reentrant		= (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type		= AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_1_IPC_TIMEOUT,
		.e_upload_flag		= (u32)MDR_UPLOAD_YES,
		.e_from_module		= "ADSP",
		.e_desc				= "ADSP CORE1 IPC TIMEOUT",
	},
	[28] = {
		.e_modid			= (u32)MODID_ADSP_1_VOTEMSG_ERROR,
		.e_modid_end		= (u32)MODID_ADSP_1_VOTEMSG_ERROR,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority	= MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask	= MDR_AUDIO,
		.e_from_core		= MDR_AUDIO,
		.e_reentrant		= (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type		= AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_1_VOTEMSG_ERROR,
		.e_upload_flag		= (u32)MDR_UPLOAD_YES,
		.e_from_module		= "ADSP",
		.e_desc				= "ADSP CORE1 VOTEMSG ERROR",
	},
	[29] = {
		.e_modid			= (u32)MODID_ADSP_1_ERROR_BRANCH,
		.e_modid_end		= (u32)MODID_ADSP_1_ERROR_BRANCH,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority	= MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask	= MDR_AUDIO,
		.e_from_core		= MDR_AUDIO,
		.e_reentrant		= (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type		= AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_1_ERROR_BRANCH,
		.e_upload_flag		= (u32)MDR_UPLOAD_YES,
		.e_from_module		= "ADSP",
		.e_desc				= "ADSP CORE1 ERROR BRANCH",
	},
	[30] = {
		.e_modid			= (u32)MODID_ADSP_1_STACK_OVERFLOW,
		.e_modid_end		= (u32)MODID_ADSP_1_STACK_OVERFLOW,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority	= MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask	= MDR_AUDIO,
		.e_from_core		= MDR_AUDIO,
		.e_reentrant		= (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type		= AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_1_STACK_OVERFLOW,
		.e_upload_flag		= (u32)MDR_UPLOAD_YES,
		.e_from_module		= "ADSP",
		.e_desc				= "ADSP CORE1 STACK OVERFLOW",
	},
	[31] = {
		.e_modid			= (u32)MODID_ADSP_1_OTHER,
		.e_modid_end		= (u32)MODID_ADSP_1_OTHER,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority	= MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask	= MDR_AUDIO,
		.e_from_core		= MDR_AUDIO,
		.e_reentrant		= (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type		= AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_1_OTHER,
		.e_upload_flag		= (u32)MDR_UPLOAD_YES,
		.e_from_module		= "ADSP",
		.e_desc				= "ADSP CORE1 OTHER ERRPR",
	},
	[32] = {
		.e_modid			= (u32)MODID_ADSP_NNE_INFER_ERROR,
		.e_modid_end		= (u32)MODID_ADSP_NNE_INFER_ERROR,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority	= MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask	= MDR_AUDIO,
		.e_from_core		= MDR_AUDIO,
		.e_reentrant		= (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type		= AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_NNE_INFER_ERROR,
		.e_upload_flag		= (u32)MDR_UPLOAD_YES,
		.e_from_module		= "ADSP",
		.e_desc				= "ADSP NNE INFER ERROR",
	},
	[33] = {
		.e_modid			= (u32)MODID_ADSP_NNE_INFER_TIMEOUT,
		.e_modid_end		= (u32)MODID_ADSP_NNE_INFER_TIMEOUT,
		.e_process_priority = MDR_ERR,
		.e_reboot_priority	= MDR_REBOOT_NO,
		.e_notify_core_mask = MDR_AUDIO,
		.e_reset_core_mask	= MDR_AUDIO,
		.e_from_core		= MDR_AUDIO,
		.e_reentrant		= (u32)MDR_REENTRANT_DISALLOW,
		.e_exce_type		= AUDIO_S_EXCEPTION,
		.e_exce_subtype		= ASP_S_NNE_INFER_TIMEOUT,
		.e_upload_flag		= (u32)MDR_UPLOAD_YES,
		.e_from_module		= "ADSP",
		.e_desc				= "ADSP NNE INFER TIMEOUT",
	},
};

struct adsp_mdr_item {
	int core;
	int except_excause;
	uint32_t mdr_exception_type;
};

struct recovery_ops {
	void (*pre_recovery)(void *priv);
	void (*post_recovery)(void *priv);
};

struct adsp_ssr_action {
	struct list_head action_list;
	struct recovery_ops *ops;
	void *priv;
};

struct adsp_ssr_client {
	atomic_t ac_num;
	struct list_head ac_list;
	struct mutex list_lock;
};

struct xr_adsp_ssr_dev {
	struct platform_device *pdev;

	/* ADSP_A mark reg */
	void __iomem *adsp_mark_reg;

	/* audsys power status */
	void __iomem *audsys_power_state;

	/* adsp tineout intr */
	int irqno_wdt0;

	/* adsp tineout intr */
	int irqno_wdt1;

	/* ipc driver priv */
	struct audio_ipc_drv_priv *ssr_ipc;

	/* adsp reset open ctrl */
	bool reset_switch;

	/* adsp core */
	int core;

	struct mdr_module_ops mdr_adsp_ops;
	struct mdr_register_module_result mdr_retinfo;
	struct adsp_ssr_client ssr_client;

	bool adsp_reset_process;

	/* audio sys 0 debug intr mask */
	void __iomem *adsp_0_debug_intr_trigger_reg;

	/* audio sys 1 debug intr mask */
	void __iomem *adsp_1_debug_intr_trigger_reg;

	/* audio wdt pause reg */
	void __iomem *adsp_wdt_pause_reg;

	/* audio wdt clear reg */
	void __iomem *adsp_wdt_clear_reg;

	/* acpu2adsp interrupt lock reg */
	void __iomem *acpu2adsp_interupt_lock_reg;

	/* Mutex for protecting DSP power and dump operations */
	struct mutex power_dump_mutex;
};

static inline unsigned int adsp_reg_read32(const void __iomem *reg)
{
	return __raw_readl(reg);
}

static inline void adsp_reg_write32(void __iomem *reg, int val)
{
	__raw_writel(val, reg);
}

int adsp_send_debug_intr_reset(void);
int adsp_exception_injection(int except_type);
ssize_t adsp_dump_read(struct file *file, char __user *buf, size_t size, loff_t *ppos);
void *get_adsp_ssr_dev(void);
void mdr_adsp_reset(u32 modid, u32 etype, u64 coreid, void *data);
void mdr_adsp_dump(u32 modid, u32 etype, u64 coreid, char *log_path,
	pfn_cb_dump_done pfn_cb, void *data);
int adsp_reset(int core, int subtype);
int get_adsp_reset_switch(void);
void set_adsp_reset_switch(bool enable);
bool get_adsp_reset_process(void);
int adsp_ssr_driver_initialize(struct platform_device *pdev);
struct adsp_ssr_action *xr_adsp_ssr_register(struct recovery_ops *ops, void *priv);
int xr_adsp_ssr_unregister(struct adsp_ssr_action *action);
int adsp_ssr_pre_recovery(void);
int adsp_ssr_post_recovery(void);

#endif //_ADSP_SSR_DRIVER_H_


