/*
 * Copyright (C) 2024 XiaoMi, Inc.
 * Description: hvc fid definitions
 *
 *
 *
 *
 *
 *
 *
 *
 */
#pragma once

#define OEM_BASE                           0xc3U
#define VENDOR_SPECIFIC_HYP_BASE           0xc6U
#define VENDOR_SPECIFIC_HYP32_BASE         0x86U

#define make_hvc_fid(oen, group, id)        (((((oen) << 16) + group) << 8) + id)
#define make_oem_fid(group, id)             make_hvc_fid(OEM_BASE, group, id)
#define make_vendor_spec_hyp_fid(group, id) make_hvc_fid(VENDOR_SPECIFIC_HYP_BASE, group, id)
#define make_vendor_spec_hyp32_fid(grp, id) make_hvc_fid(VENDOR_SPECIFIC_HYP32_BASE, grp, id)

#define XHEE_BASE_GROUP    0x00
#define XHEE_SCHEDGENIUS_REGULATE_GROUP 0x03
#define XHEE_RIP_GROUP     0x04
#define XHEE_QUIRK_MEM_GROUP 0x06
#define FID_XHEE_MAXGROUP  0xff

#define FID_OEM_START make_oem_fid(XHEE_BASE_GROUP, 0x00)
#define FID_OEM_END   make_oem_fid(FID_XHEE_MAXGROUP, 0xFF)

#define FID_XHEE_SCHEDGENIUS_REGULATE make_oem_fid(XHEE_SCHEDGENIUS_REGULATE_GROUP, 0x00)
#define FID_XHEE_SCHEDGENIUS_DISCOUNT make_oem_fid(XHEE_SCHEDGENIUS_REGULATE_GROUP, 0x01)

#define FID_XHEE_RIP_BASE                   make_oem_fid(XHEE_RIP_GROUP, 0x00)
#define FID_XHEE_RIP_REALTIME               make_oem_fid(XHEE_RIP_GROUP, 0x01)
#define FID_XHEE_RIP_GET_STATUS             make_oem_fid(XHEE_RIP_GROUP, 0x02)

#define FID_XHEE_MEM_RECLAIM                make_oem_fid(XHEE_QUIRK_MEM_GROUP, 0x00)
#define FID_XHEE_MEM_LEND                   make_oem_fid(XHEE_QUIRK_MEM_GROUP, 0x01)

#define XHEE_XRVM_BASE_GROUP                0x00
#define XHEE_XRVM_TEST_GROUP                0x01

#define ARM_SMCCC_XRVM_FUNC_FEATURES            0
#define ARM_SMCCC_XRVM_FUNC_HYP_MEMINFO         2
#define ARM_SMCCC_XRVM_FUNC_MEM_SHARE           3
#define ARM_SMCCC_XRVM_FUNC_MEM_UNSHARE         4

#define ARM_SMCCC_XHEE_MMIO_GUARD_INFO          5
#define ARM_SMCCC_XHEE_MMIO_GUARD_ENROLL        6
#define ARM_SMCCC_XHEE_MMIO_GUARD_MAP           7
#define ARM_SMCCC_XHEE_MMIO_GUARD_UNMAP         8
#define ARM_SMCCC_XRVM_FUNC_MEM_RELINQUISH      9
#define ARM_SMCCC_XHEE_MMIO_RGUARD_MAP          10
#define ARM_SMCCC_XHEE_MMIO_RGUARD_UNMAP        11

#define ARM_SMCCC_XRVM_FUNC_CREATE_VM           20
#define ARM_SMCCC_XRVM_FUNC_REMOVE_VM           21
#define ARM_SMCCC_XRVM_FUNC_CREATE_VCPU         22
#define ARM_SMCCC_XRVM_FUNC_REMOVE_VCPU         23
#define ARM_SMCCC_XRVM_FUNC_SET_MEMREGION       24
#define ARM_SMCCC_XRVM_FUNC_RUN_VCPU            25
#define ARM_SMCCC_XRVM_FUNC_GET_ONE_REG         26
#define ARM_SMCCC_XRVM_FUNC_SET_ONE_REG         27
#define ARM_SMCCC_XRVM_FUNC_INFORM_EXIT         28
#define ARM_SMCCC_XRVM_FUNC_CREATE_DEVICE       29
#define ARM_SMCCC_XRVM_FUNC_SET_DTB_CONFIG      30
#define ARM_SMCCC_XRVM_FUNC_SET_PVMFW_GPA       31
#define ARM_SMCCC_XRVM_FUNC_GET_PVMFW_SIZE      32
#define ARM_SMCCC_XRVM_FUNC_GET_GPA_SIZE        33
#define ARM_SMCCC_XRVM_FUNC_IRQ_LINE            34
#define ARM_SMCCC_XRVM_FUNC_ENABLE_CAP          35

#define ARM_SMCCC_XRVM_FUNC_GET_CAP             0xff

#define FID_XRVM_CREATE_VM                  make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_CREATE_VM)
#define FID_XRVM_REMOVE_VM                  make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_REMOVE_VM)
#define FID_XRVM_CREATE_VCPU                make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_CREATE_VCPU)
#define FID_XRVM_REMOVE_VCPU                make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_REMOVE_VCPU)
#define FID_XRVM_SET_MEMREGION              make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_SET_MEMREGION)
#define FID_XRVM_VCPU_RUN                   make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_RUN_VCPU)
#define FID_XRVM_GET_ONE_REG                make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_GET_ONE_REG)
#define FID_XRVM_SET_ONE_REG                make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_SET_ONE_REG)
#define FID_XRVM_INFORM_EXIT                make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_INFORM_EXIT)
#define FID_XRVM_CREATE_DEVICE              make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_CREATE_DEVICE)
#define FID_XRVM_SET_DTB_CONFIG             make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_SET_DTB_CONFIG)
#define FID_XRVM_SET_PVMFW_GPA              make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_SET_PVMFW_GPA)
#define FID_XRVM_GET_PVMFW_SIZE             make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_GET_PVMFW_SIZE)
#define FID_XRVM_GET_GPA_SIZE             make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_GET_GPA_SIZE)
#define FID_XRVM_IRQ_LINE                   make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_IRQ_LINE)
#define FID_XRVM_GET_CAP                    make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_GET_CAP)
#define FID_XRVM_SET_MEMREGION_TEST         make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_SET_MEMREGION_TEST)
#define FID_XRVM_FUNC_FEATURES            make_vendor_spec_hyp32_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_FEATURES)
#define FID_XRVM_FUNC_HYP_MEMINFO           make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_HYP_MEMINFO)
#define FID_XRVM_FUNC_MEM_SHARE             make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_MEM_SHARE)
#define FID_XRVM_FUNC_MEM_UNSHARE           make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_MEM_UNSHARE)
#define FID_XRVM_FUNC_MEM_RELINQUISH        make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_MEM_RELINQUISH)

#define FID_XHEE_MMIO_GUARD_INFO            make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XHEE_MMIO_GUARD_INFO)
#define FID_XHEE_MMIO_GUARD_ENROLL          make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XHEE_MMIO_GUARD_ENROLL)
#define FID_XHEE_MMIO_GUARD_MAP             make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XHEE_MMIO_GUARD_MAP)
#define FID_XHEE_MMIO_GUARD_UNMAP           make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XHEE_MMIO_GUARD_UNMAP)
#define FID_XHEE_MMIO_RGUARD_MAP             make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XHEE_MMIO_RGUARD_MAP)
#define FID_XHEE_MMIO_RGUARD_UNMAP           make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XHEE_MMIO_RGUARD_UNMAP)

#define FID_XRVM_ENABLE_CAP                  make_vendor_spec_hyp_fid( \
	XHEE_XRVM_BASE_GROUP, ARM_SMCCC_XRVM_FUNC_ENABLE_CAP)

#define FID_HYP_CALL_UID                    0x8600ff01

#define ARM_SMCCC_XRVM_TEST_VGIC_MMIO_INIT    0
#define ARM_SMCCC_XRVM_FUNC_VGIC_MMIO_DEINIT  1

#define FID_XRVM_TEST_VGIC_MMIO_INIT          make_vendor_spec_hyp_fid( \
	XHEE_XRVM_TEST_GROUP, ARM_SMCCC_XRVM_TEST_VGIC_MMIO_INIT)
#define FID_XRVM_TEST_VGIC_MMIO_DEINIT        make_vendor_spec_hyp_fid( \
	XHEE_XRVM_TEST_GROUP, ARM_SMCCC_XRVM_FUNC_VGIC_MMIO_DEINIT)
