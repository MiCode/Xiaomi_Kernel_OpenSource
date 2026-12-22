/* SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Copyright (C) 2024 XiaoMi, Inc.
 * Description: pKVM hvc fid definitions
 *
 *
 *
 *
 *
 *
 *
 *
 */
#ifndef HVC_ID_H
#define HVC_ID_H

#define OEM_BASE                           0xc3U
#define VENDOR_SPECIFIC_HYP_BASE           0xc6U
#define VENDOR_SPECIFIC_HYP32_BASE         0x86U

#define make_hvc_fid(oen, group, id)        (((((oen) << 16) + group) << 8) + id)
#define make_oem_fid(group, id)             make_hvc_fid(OEM_BASE, group, id)
#define make_vendor_spec_hyp_fid(group, id) make_hvc_fid(VENDOR_SPECIFIC_HYP_BASE, group, id)
#define make_vendor_spec_hyp32_fid(grp, id) make_hvc_fid(VENDOR_SPECIFIC_HYP32_BASE, grp, id)

#define FID_OEM_START make_oem_fid(XHEE_BASE_GROUP, 0x00)
#define FID_OEM_END   make_oem_fid(FID_XHEE_MAXGROUP, 0xFF)

#define PKVM_MOD_BASE_GROUP 0x00
#define PKVM_MOD_TEST_GROUP 0x01
#define PKVM_MOD_DPU_GROUP  0x02

#define HVC_FUNC_DPU_RCH_SID_CONFIG               0x1
#define HVC_FUNC_DPU_WB_SID_CONFIG                0x2
#define HVC_FUNC_VEU_SID_CONFIG                   0x3
#define HVC_FUNC_DPU_SID_CONFIG                   0x4

#define FID_DPU_HVC_RCH_SID_CONFIG               make_vendor_spec_hyp_fid(PKVM_MOD_DPU_GROUP, HVC_FUNC_DPU_RCH_SID_CONFIG)
#define FID_DPU_HVC_WB_SID_CONFIG                make_vendor_spec_hyp_fid(PKVM_MOD_DPU_GROUP, HVC_FUNC_DPU_WB_SID_CONFIG)
#define FID_VEU_HVC_SID_CONFIG                   make_vendor_spec_hyp_fid(PKVM_MOD_DPU_GROUP, HVC_FUNC_VEU_SID_CONFIG)
#define FID_DPU_HVC_SID_CONFIG                   make_vendor_spec_hyp_fid(PKVM_MOD_DPU_GROUP, HVC_FUNC_DPU_SID_CONFIG)

#endif
