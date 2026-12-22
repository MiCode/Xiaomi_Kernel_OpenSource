/*
 * Copyright (C) 2022-2026 XiaoMi, Inc.
 * Licensed under the Apache License, Version 2.0 (the "License").
 */
#include <mali_kbase.h>
#include <device/mali_kbase_device.h>
#include <mali_kbase_config.h>
#include <mali_kbase_defs.h>
#include "mali_kbase_config_platform.h"
#include "mali_kbase_pbha.h"
#include "mali_kbase_xr_slc.h"
#include <platform/xring/mali_kbase_xr_hw_access.h>

#define VPARTID_GROUP_SIZE_BY_POLICY 9

static int kbase_xr_slc_select_alloc_policy(
		    struct kbase_device * const kbdev,
		    int partid, int policy_sel)
{
	if (partid < 0 || partid >= MAX_PARTID_NUM) {
		dev_err(kbdev->dev, "Invalid partid %d", partid);
		return -EINVAL;
	}
	if (policy_sel < 0 || policy_sel >= SEL_MODE_MAX) {
		dev_err(kbdev->dev, "Invalid policy_sel %d", policy_sel);
		return -EINVAL;
	}

	slc_set_partid_gpu_overwrite(partid, policy_sel);
	dev_dbg(kbdev->dev, "Set partid %d policy_sel: %d", partid, policy_sel);
	return 0;
}

int kbase_xr_slc_select_axcache(
		    struct kbase_device * const kbdev, int axcache_sel)
{
	if (axcache_sel < 0 || axcache_sel >= AXCACHE_SEL_MAX) {
		dev_err(kbdev->dev, "Invalid axcache_sel %d", axcache_sel);
		return -EINVAL;
	}

	kbase_xr_reg_write32(kbdev, kbdev->gpu_dev_data.subchip_ctrl_reg,
			    GPU_CTRL_AXCACHE_SEL, axcache_sel);
	dev_dbg(kbdev->dev, "Set axcache_sel: %d", axcache_sel);

	return 0;
}

int kbase_xr_slc_get_partid(struct kbase_device * const kbdev, int vpartid)
{
	if (!kbdev) {
		/* It fails to get partid while input is invalid.
		 * Just return partid 0 which means bypass SLC.
		 */
		pr_err("mali: kbdev is NULL");
		return 0;
	}
	if (vpartid < 0 || vpartid >= MAX_VPARTID_NUM) {
		/* It fails to get partid while input is invalid.
		 * Just return partid 0 which means bypass SLC.
		 */
		dev_err(kbdev->dev, "Invalid vpartid %d", vpartid);
		return 0;
	}

	return kbdev->gpu_dev_data.vpartid[vpartid].partid_map;
}

int kbase_xr_slc_setup_partid_remap(
		    struct kbase_device * const kbdev,
		    int vpartid, int partid)
{
	if (partid < 0 || partid >= MAX_PARTID_NUM) {
		dev_err(kbdev->dev, "Invalid partid %d", partid);
		return -EINVAL;
	}
	if (vpartid < 0 || vpartid >= MAX_VPARTID_NUM) {
		dev_err(kbdev->dev, "Invalid vpartid %d", vpartid);
		return -EINVAL;
	}

	const int idx = vpartid / PER_PARTID_COUNT;
	const int bit_offset = (vpartid % PER_PARTID_COUNT) * PARTID_FIELD_WIDTH;

	for (int i = 0; i < UB_AA_GPU_WRAP_NUM; i++) {
		u32 addr = UB_AA_GPU_REMAP_PARTID(idx);
		u32 reg_val = kbase_xr_reg_read32(kbdev,
					kbdev->gpu_dev_data.ub_aa_gpu_reg[i], addr);

		reg_val = (reg_val & ~(PARTID_MASK << bit_offset)) |
					((partid & PARTID_MASK) << bit_offset);

		kbase_xr_reg_write32(kbdev,
					kbdev->gpu_dev_data.ub_aa_gpu_reg[i], addr, reg_val);
	}

	dev_dbg(kbdev->dev, "Set remap: vpartid[%d] -> partid[%d]", vpartid, partid);

	return 0;
}

int kbase_xr_slc_setup_alloc_policy_remap(
		    struct kbase_device * const kbdev,
		    int dir, int alloc_index, int alloc_mode)
{
	if (alloc_index < 0 || alloc_index >= MAX_ALLOC_IDX) {
		dev_err(kbdev->dev, "Invalid allocidx %d", alloc_index);
		return -EINVAL;
	}
	if (alloc_mode < 0 || alloc_mode >= READ_POLICY_MAX) {
		dev_err(kbdev->dev, "Invalid alloc_mode %d", alloc_mode);
		return -EINVAL;
	}
	if (dir < 0 || dir >= DIR_MAX) {
		dev_err(kbdev->dev, "Invalid dir %d", dir);
		return -EINVAL;
	}

	/* READ alloc_index 0~31, WRITE alloc_index 32~63 */
	const int alloc_index_in = (dir == DIR_WRITE) ? (alloc_index + MAX_ALLOC_IDX) : alloc_index;
	const int idx = alloc_index_in / PER_ALLOC_POLICY_COUNT;
	const int bit_offset = (alloc_index_in % PER_ALLOC_POLICY_COUNT) * ALLOC_POLICY_FIELD_WIDTH;

	for (int i = 0; i < UB_AA_GPU_WRAP_NUM; i++) {
		u32 addr = UB_AA_GPU_REMAP_ALLOC_POLICY(idx);
		u32 reg_val = kbase_xr_reg_read32(kbdev,
					kbdev->gpu_dev_data.ub_aa_gpu_reg[i],
					addr);

		reg_val = (reg_val & ~(ALLOC_POLICY_MASK << bit_offset)) |
					((alloc_mode & ALLOC_POLICY_MASK) << bit_offset);

		kbase_xr_reg_write32(kbdev,
					kbdev->gpu_dev_data.ub_aa_gpu_reg[i],
					addr, reg_val);
	}
	dev_dbg(kbdev->dev, "Set %s alloc_policy: allocidx[%d] -> alloc_mode[%d]",
					(dir == DIR_WRITE) ? "write" : "read",
					alloc_index, alloc_mode);

	return 0;
}

static void kbase_xr_slc_partid_init(struct kbase_device * const kbdev)
{
	kbase_xr_slc_select_alloc_policy(kbdev, GPU_PARTID_4, SEL_GPU_MODE);
	kbase_xr_slc_select_alloc_policy(kbdev, GPU_PARTID_5, SEL_GPU_MODE);
	kbase_xr_slc_select_alloc_policy(kbdev, GPU_PARTID_6, SEL_GPU_MODE);
}

static void kbase_xr_slc_vpartid_init(struct kbase_device * const kbdev)
{
	int i;

	mutex_lock(&kbdev->gpu_dev_data.slc_lock);
	kbdev->gpu_dev_data.axcache_select = PBHA_MODE;
	for (i = VPARTID_0; i < MAX_VPARTID_NUM; i++) {
		kbdev->gpu_dev_data.vpartid[i].vpartid = i;
		switch (i) {
			case VPARTID_1 ... VPARTID_9:
				kbdev->gpu_dev_data.vpartid[i].partid_map = GPU_PARTID_4;
				break;
			case VPARTID_10 ... VPARTID_18:
				kbdev->gpu_dev_data.vpartid[i].partid_map = GPU_PARTID_5;
				break;
			case VPARTID_19 ... VPARTID_30:
				kbdev->gpu_dev_data.vpartid[i].partid_map = GPU_PARTID_6;
				break;
			default :
				break;
		}
	}

	static const int vpartid_write_only[] = {
		VPARTID_1, VPARTID_4, VPARTID_7,
		VPARTID_10, VPARTID_13, VPARTID_16,
		VPARTID_19, VPARTID_22, VPARTID_25
	};
	static const int vpartid_read_only[] = {
		VPARTID_2, VPARTID_5, VPARTID_8,
		VPARTID_11, VPARTID_14, VPARTID_17,
		VPARTID_20, VPARTID_23, VPARTID_26
	};
	static const int vpartid_read_write[] = {
		VPARTID_3, VPARTID_6, VPARTID_9,
		VPARTID_12, VPARTID_15, VPARTID_18,
		VPARTID_21, VPARTID_24, VPARTID_27
	};

	for (i = 0; i < VPARTID_GROUP_SIZE_BY_POLICY; i++) {
		kbdev->gpu_dev_data.vpartid[vpartid_write_only[i]].alloc_policy_write = WRITE_ALLOC;
		kbdev->gpu_dev_data.vpartid[vpartid_write_only[i]].alloc_policy_read = READ_NO_ALLOC;
		kbdev->gpu_dev_data.vpartid[vpartid_read_only[i]].alloc_policy_write = WRITE_NO_ALLOC;
		kbdev->gpu_dev_data.vpartid[vpartid_read_only[i]].alloc_policy_read = READ_ALLOC;
		kbdev->gpu_dev_data.vpartid[vpartid_read_write[i]].alloc_policy_write = WRITE_ALLOC;
		kbdev->gpu_dev_data.vpartid[vpartid_read_write[i]].alloc_policy_read = READ_ALLOC;
	}
	for (i = VPARTID_28; i < MAX_VPARTID_NUM; i++) {
		kbdev->gpu_dev_data.vpartid[i].alloc_policy_read = READ_NO_ALLOC;
		kbdev->gpu_dev_data.vpartid[i].alloc_policy_write = WRITE_ALLOC;
	}
	mutex_unlock(&kbdev->gpu_dev_data.slc_lock);
}

void kbase_xr_slc_init(struct kbase_device * const kbdev)
{
	for (int i = GPU_PARTID_4; i <= GPU_PARTID_6; i++) {
		if (slc_enable(i) < 0) {
			dev_info(kbdev->dev, "Slc is not available");
			kbdev->gpu_dev_data.is_slc_available = false;
			return;
		}
	}

	mutex_init(&kbdev->gpu_dev_data.slc_lock);
	kbase_xr_slc_partid_init(kbdev);
	kbase_xr_slc_vpartid_init(kbdev);
	kbdev->gpu_dev_data.is_slc_available = true;
}

void kbase_xr_slc_term(struct kbase_device *kbdev)
{
	for (int i = GPU_PARTID_4; i <= GPU_PARTID_6; i++) {
		if (slc_bypass(i) < 0)
			dev_err(kbdev->dev, "Slc is not available");
	}
	kbdev->gpu_dev_data.is_slc_available = false;
}

void kbase_xr_slc_enable(struct kbase_device * const kbdev)
{
	int i;
	u8 partid, axcache_sel;
	u8 alloc_policy_read, alloc_policy_write;

	if (!kbdev->gpu_dev_data.is_slc_available)
		return;

	axcache_sel = kbdev->gpu_dev_data.axcache_select;
	kbase_xr_slc_select_axcache(kbdev, axcache_sel);

	for (i = VPARTID_0; i < MAX_VPARTID_NUM; i++) {
		partid = kbdev->gpu_dev_data.vpartid[i].partid_map;
		alloc_policy_read = kbdev->gpu_dev_data.vpartid[i].alloc_policy_read;
		alloc_policy_write = kbdev->gpu_dev_data.vpartid[i].alloc_policy_write;
		kbase_xr_slc_setup_partid_remap(kbdev, i, partid);
		kbase_xr_slc_setup_alloc_policy_remap(kbdev, DIR_READ, i, alloc_policy_read);
		kbase_xr_slc_setup_alloc_policy_remap(kbdev, DIR_WRITE, i, alloc_policy_write);
	}
}

void kbase_xr_slc_disable(struct kbase_device *kbdev)
{
}
