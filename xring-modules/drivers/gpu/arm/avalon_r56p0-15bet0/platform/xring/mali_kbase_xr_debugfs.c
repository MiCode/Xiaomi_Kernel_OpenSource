// SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note
/*
 * Copyright (C) 2022-2026 XiaoMi, Inc.
 * Licensed under the Apache License, Version 2.0 (the "License").
 */
#include <mali_kbase.h>
#include <device/mali_kbase_device.h>
#include <csf/ipa_control/mali_kbase_csf_ipa_control.h>
#include "mali_kbase_xr_hw_access.h"
#include "mali_kbase_config_platform.h"
#if IS_ENABLED(CONFIG_MALI_XR_SLC)
#include "mali_kbase_xr_slc.h"
#endif
#if IS_ENABLED(CONFIG_MALI_MIDGARD_DVFS)
#include <mali_kbase_xr_dvfs.h>
#include <soc/xring/xr_gpufreq.h>
#endif
#include "mali_kbase_xr_debugfs.h"
#if IS_ENABLED(CONFIG_DEBUG_FS)
#if IS_ENABLED(CONFIG_MALI_XR_SLC)
#define MAX_ID_LEN 16
#endif
#define MAX_PID_NAME_LEN 64
#if IS_ENABLED(CONFIG_MALI_MIDGARD_DVFS)
#define DVFS_MAX_TYPE_NUM 4
#endif
#define QOS_MAX_INT_ID_NUM 32
#define QOS_MAX_REMAP_MODE_VAL 4
#define INTID_BITNUM 2
#define INTID_MASK 3ULL

enum kbase_xr_dvfs_type {
       REGISTER,
       GET_VOLT_FREQ,
       GET_UTILISATION,
       NOTIFY_CHANGE
};

#if IS_ENABLED(CONFIG_MALI_XR_SLC)
/**
 * kbasep_xr_gpu_vpartid_reamap_show - Show gpu vpartid and slc partid map.
 * @sfile: The debugfs entry
 * @data: Data associated with the entry
 *
 * This function is called to show gpu vpartid and slc partid map.
 *
 * Return:
 * * 0 if successfully prints data in debugfs entry file
 * * -1 if it encountered an error
 */
static int kbasep_xr_slc_gpu_vpartid_reamap_show(struct seq_file *sfile, void *data)
{
	struct list_head *entry = NULL;
	const struct list_head *kbdev_list = NULL;
	int i;

	kbdev_list = kbase_device_get_list();
	list_for_each(entry, kbdev_list) {
		struct kbase_device *kbdev = NULL;

		kbdev = list_entry(entry, struct kbase_device, entry);
		if (kbdev != NULL) {
			mutex_lock(&kbdev->gpu_dev_data.slc_lock);
			seq_printf(sfile, "GPU vpartid:	");
			for (i = 0; i < MAX_VPARTID_NUM; i++) {
				seq_printf(sfile, "%2d  ", i);
			}
			seq_printf(sfile, "\n");

			seq_printf(sfile, "SLC partid:	");
			for (i = 0; i < MAX_VPARTID_NUM; i++) {
				seq_printf(sfile, "%2d  ", kbdev->gpu_dev_data.vpartid[i].partid_map);
			}
			seq_printf(sfile, "\n");
			mutex_unlock(&kbdev->gpu_dev_data.slc_lock);
		}
	}
	kbase_device_put_list(kbdev_list);
	return 0;
}

static int kbasep_xr_slc_gpu_vpartid_remap_debugfs_open(
		    struct inode *in, struct file *file)
{
	return single_open(file, kbasep_xr_slc_gpu_vpartid_reamap_show, NULL);
}

static ssize_t kbasep_xr_slc_gpu_vpartid_remap_debugfs_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct list_head *entry = NULL;
	const struct list_head *kbdev_list = NULL;
	struct kbase_device *kbdev = NULL;
	char kbuf[MAX_ID_LEN];
	unsigned long partid = 0;
	unsigned long vpartid = 0;

	if (count >= MAX_ID_LEN) {
		pr_err("mali: count %zu invalid", count);
		return -E2BIG;
	}

	if (copy_from_user(kbuf, ubuf, count)) {
		pr_err("mali: copy ubuf fail");
		return -EINVAL;
	}
	kbuf[count] = '\0';

	if (sscanf(kbuf, "%lu %lu", &vpartid, &partid) != 2) {
		pr_err("mali: input param invalid");
		return -EINVAL;
	}

	if (vpartid >= MAX_VPARTID_NUM) {
		pr_err("mali: vpartid %2lu invalid", vpartid);
		return -EINVAL;
	}

	if (partid >= GPU_PARTID_MAX) {
		pr_err("mali: partid %2lu invalid", partid);
		return -EINVAL;
	}

	kbdev_list = kbase_device_get_list();
	list_for_each(entry, kbdev_list) {
		kbdev = list_entry(entry, struct kbase_device, entry);
		if (kbdev != NULL) {
			mutex_lock(&kbdev->gpu_dev_data.slc_lock);
			if (kbase_io_is_gpu_powered(kbdev))
				kbase_xr_slc_setup_partid_remap(kbdev, vpartid, partid);
			kbdev->gpu_dev_data.vpartid[vpartid].partid_map = partid;
			pr_info("mali: update vpartid %2lu -> partid %2lu", vpartid, partid);
			mutex_unlock(&kbdev->gpu_dev_data.slc_lock);
		}
	}
	kbase_device_put_list(kbdev_list);

	return count;
}

static const struct file_operations kbasep_xr_slc_gpu_vpartid_remap_debugfs_fops = {
	.owner = THIS_MODULE,
	.open = kbasep_xr_slc_gpu_vpartid_remap_debugfs_open,
	.read = seq_read,
	.write = kbasep_xr_slc_gpu_vpartid_remap_debugfs_write,
	.llseek = seq_lseek,
	.release = single_release,
};

static void kbasep_xr_slc_gpu_vpartid_remap_debugfs_init(
		    struct kbase_device *kbdev,
		    struct dentry *dentry)
{
	if (!kbdev->gpu_dev_data.is_slc_available)
		return;

	debugfs_create_file("vpartid_remap", 0644,
			dentry, kbdev,
			&kbasep_xr_slc_gpu_vpartid_remap_debugfs_fops);
}

static int kbasep_xr_slc_gpu_alloc_policy_reamap_show(
		struct seq_file *sfile, void *data)
{
	struct list_head *entry = NULL;
	const struct list_head *kbdev_list = NULL;
	int i;

	kbdev_list = kbase_device_get_list();
	list_for_each(entry, kbdev_list) {
		struct kbase_device *kbdev = NULL;

		kbdev = list_entry(entry, struct kbase_device, entry);
		if (kbdev != NULL) {
			mutex_lock(&kbdev->gpu_dev_data.slc_lock);
			seq_printf(sfile, "alloc index:	");
			for (i = 0; i < MAX_ALLOC_IDX; i++) {
				seq_printf(sfile, "%2d  ", i);
			}
			seq_printf(sfile, "\n");

			seq_printf(sfile, "alloc mode[R]:	");
			for (i = 0; i < MAX_ALLOC_IDX; i++) {
				seq_printf(sfile, "%2d  ",
					kbdev->gpu_dev_data.vpartid[i].alloc_policy_read);
			}
			seq_printf(sfile, "\n");

			seq_printf(sfile, "alloc mode[W]:	");
			for (i = 0; i < MAX_ALLOC_IDX; i++) {
				seq_printf(sfile, "%2d  ",
					kbdev->gpu_dev_data.vpartid[i].alloc_policy_write);
			}
			seq_printf(sfile, "\n");
			mutex_unlock(&kbdev->gpu_dev_data.slc_lock);
		}
	}
	kbase_device_put_list(kbdev_list);
	return 0;
}

static int kbasep_xr_slc_gpu_alloc_policy_remap_debugfs_open(
		    struct inode *in, struct file *file)
{
	return single_open(file, kbasep_xr_slc_gpu_alloc_policy_reamap_show, NULL);
}

static ssize_t kbasep_xr_slc_gpu_alloc_policy_remap_debugfs_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct list_head *entry = NULL;
	const struct list_head *kbdev_list = NULL;
	struct kbase_device *kbdev = NULL;
	char kbuf[MAX_ID_LEN];
	unsigned long index = 0;
	unsigned long mode = 0;
	unsigned char dir = 0;

	if (count >= MAX_ID_LEN) {
		pr_err("mali: count %zu invalid", count);
		return -E2BIG;
	}

	if (copy_from_user(kbuf, ubuf, count)) {
		pr_err("mali: copy ubuf fail");
		return -EINVAL;
	}
	kbuf[count] = '\0';

	if (sscanf(kbuf, "%c %lu %lu", &dir, &index, &mode) != 3) {
		pr_err("mali: input param invalid");
		return -EINVAL;
	}

	if (dir != 'r' && dir != 'w') {
		pr_err("mali: dir %c invalid", dir);
		return -EINVAL;
	}

	if (index >= MAX_ALLOC_IDX) {
		pr_err("mali: alloc_index %2lu invalid", index);
		return -EINVAL;
	}

	if (mode >= READ_POLICY_MAX) {
		pr_err("mali: alloc_policy %2lu invalid", mode);
		return -EINVAL;
	}

	kbdev_list = kbase_device_get_list();
	list_for_each(entry, kbdev_list) {
		kbdev = list_entry(entry, struct kbase_device, entry);
		if (kbdev != NULL) {
			mutex_lock(&kbdev->gpu_dev_data.slc_lock);
			if (dir == 'r') {
				if (kbase_io_is_gpu_powered(kbdev))
					kbase_xr_slc_setup_alloc_policy_remap(kbdev, DIR_READ, index, mode);
				kbdev->gpu_dev_data.vpartid[index].alloc_policy_read = mode;
			}
			else {
				if (kbase_io_is_gpu_powered(kbdev))
					kbase_xr_slc_setup_alloc_policy_remap(kbdev, DIR_WRITE, index, mode);
				kbdev->gpu_dev_data.vpartid[index].alloc_policy_write = mode;
			}
			pr_info("mali: update %c alloc_index %2lu -> alloc_mode %2lu",
					dir, index, mode);
			mutex_unlock(&kbdev->gpu_dev_data.slc_lock);
		}
	}
	kbase_device_put_list(kbdev_list);

	return count;
}

static const struct file_operations kbasep_xr_slc_gpu_alloc_policy_remap_debugfs_fops = {
	.owner = THIS_MODULE,
	.open = kbasep_xr_slc_gpu_alloc_policy_remap_debugfs_open,
	.read = seq_read,
	.write = kbasep_xr_slc_gpu_alloc_policy_remap_debugfs_write,
	.llseek = seq_lseek,
	.release = single_release,
};

static void kbasep_xr_slc_gpu_alloc_policy_remap_debugfs_init(
		    struct kbase_device *kbdev,
		    struct dentry *dentry)
{
	if (!kbdev->gpu_dev_data.is_slc_available)
		return;

	debugfs_create_file("alloc_policy_remap", 0644,
			dentry, kbdev,
			&kbasep_xr_slc_gpu_alloc_policy_remap_debugfs_fops);
}

static int kbasep_xr_slc_gpu_axcache_select_show(struct seq_file *sfile, void *data)
{
	struct list_head *entry = NULL;
	const struct list_head *kbdev_list = NULL;
	const char axcache_select[AXCACHE_SEL_MAX][MAX_ID_LEN] = {"PBHA","CACHE","PBHA","INTID"};

	kbdev_list = kbase_device_get_list();
	list_for_each(entry, kbdev_list) {
		struct kbase_device *kbdev = NULL;

		kbdev = list_entry(entry, struct kbase_device, entry);
		if (kbdev != NULL) {
			mutex_lock(&kbdev->gpu_dev_data.slc_lock);
			seq_printf(sfile, "axcache_select:	");
			seq_printf(sfile, "%s\n", axcache_select[kbdev->gpu_dev_data.axcache_select]);
			mutex_unlock(&kbdev->gpu_dev_data.slc_lock);
		}
	}
	kbase_device_put_list(kbdev_list);
	return 0;
}

static int kbasep_xr_slc_gpu_axcache_select_debugfs_open(
		    struct inode *in, struct file *file)
{
	return single_open(file, kbasep_xr_slc_gpu_axcache_select_show, NULL);
}

static ssize_t kbasep_xr_slc_gpu_axcache_select_debugfs_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct list_head *entry = NULL;
	const struct list_head *kbdev_list = NULL;
	struct kbase_device *kbdev = NULL;
	char kbuf[MAX_ID_LEN];
	unsigned long axcache_sel = 0;

	if (count >= MAX_ID_LEN) {
		pr_err("mali: count %zu invalid", count);
		return -E2BIG;
	}

	if (copy_from_user(kbuf, ubuf, count)) {
		pr_err("mali: copy ubuf fail");
		return -EINVAL;
	}
	kbuf[count] = '\0';

	if (sscanf(kbuf, "%lu", &axcache_sel) != 1) {
		pr_err("mali: input param invalid");
		return -EINVAL;
	}

	if (axcache_sel >= AXCACHE_SEL_MAX) {
		pr_err("mali: axcache_sel %2lu invalid", axcache_sel);
		return -EINVAL;
	}

	kbdev_list = kbase_device_get_list();
	list_for_each(entry, kbdev_list) {
		kbdev = list_entry(entry, struct kbase_device, entry);
		if (kbdev != NULL) {
			mutex_lock(&kbdev->gpu_dev_data.slc_lock);
			if (kbase_io_is_gpu_powered(kbdev))
				kbase_xr_slc_select_axcache(kbdev, axcache_sel);
			kbdev->gpu_dev_data.axcache_select = axcache_sel;
			pr_info("mali: update axcache_select %2lu", axcache_sel);
			mutex_unlock(&kbdev->gpu_dev_data.slc_lock);
		}
	}
	kbase_device_put_list(kbdev_list);

	return count;
}

static const struct file_operations kbasep_xr_slc_gpu_axcache_select_debugfs_fops = {
	.owner = THIS_MODULE,
	.open = kbasep_xr_slc_gpu_axcache_select_debugfs_open,
	.read = seq_read,
	.write = kbasep_xr_slc_gpu_axcache_select_debugfs_write,
	.llseek = seq_lseek,
	.release = single_release,
};

static void kbasep_xr_slc_gpu_axcache_select_debugfs_init(
		    struct kbase_device *kbdev,
		    struct dentry *dentry)
{
	if (!kbdev->gpu_dev_data.is_slc_available)
		return;

	debugfs_create_file("axcache_select", 0644,
			dentry, kbdev,
			&kbasep_xr_slc_gpu_axcache_select_debugfs_fops);
}
#endif

#if IS_ENABLED(CONFIG_MALI_MIDGARD_DVFS)
static void kbasep_xr_report_dvfs(struct seq_file *sfile, struct kbase_device *kbdev)
{
	int ret;
	u64 ori_gpu_rate = 0;
	u64 new_gpu_freq = 0;
	u32 utilization = 0;
	struct xr_gpufreq_ops *gpufreq_ops = &kbdev->gpu_dev_data.gpufreq_ops;

	u8 dvfs_type = kbdev->gpu_dev_data.dvfs_type;
	u8 dvfs_id = kbdev->gpu_dev_data.dvfs_id;
	ori_gpu_rate = kbdev->csf.ipa_control.cur_gpu_rate;

	switch (dvfs_type) {
	case REGISTER:
		ret = kbase_xr_register_dvfs_op(kbdev);
		seq_printf(sfile, "%-16s trigger dvfs type %u call dvfs result: %d\n",
				kbdev->devname,
				dvfs_type,
				ret);
		break;
	case GET_VOLT_FREQ:
		if (atomic_read(&kbdev->gpu_dev_data.gpudvfs_ready) == 1){
			if (gpufreq_ops->gpufreq_get_freq)
				seq_printf(sfile, "%-16s trigger dvfs type %u call dvfs result: top freq %llu, core freq %llu\n",
					kbdev->devname,
					dvfs_type,
					gpufreq_ops->gpufreq_get_freq(XR_GPUFREQ_TOP),
					gpufreq_ops->gpufreq_get_freq(XR_GPUFREQ_CORE));
			if (gpufreq_ops->gpuinfo_get_volt)
				seq_printf(sfile, "%-16s trigger dvfs type %u call dvfs result: top volt %llu, core volt %llu, mem volt %llu\n",
					kbdev->devname,
					dvfs_type,
					gpufreq_ops->gpuinfo_get_volt(XR_GPUVOLT_TOP),
					gpufreq_ops->gpuinfo_get_volt(XR_GPUVOLT_CORE),
					gpufreq_ops->gpuinfo_get_volt(XR_GPUVOLT_MEM));
		}
		break;
	case GET_UTILISATION:
		utilization = kbase_xr_get_utilisation(kbdev->dev, dvfs_id);
		seq_printf(sfile, "%-16s trigger dvfs type %u id %u call dvfs result %d\n",
				kbdev->devname,
				dvfs_type,
                dvfs_id,
				utilization);
		break;
	case NOTIFY_CHANGE:
		kbase_xr_notify_change(kbdev->dev, 100, dvfs_id);
		new_gpu_freq = kbdev->csf.ipa_control.cur_gpu_rate;
		seq_printf(sfile, "%-16s trigger dvfs type %u id %u call dvfs result %llu\n",
				kbdev->devname,
				dvfs_type,
                dvfs_id,
				new_gpu_freq);
		kbase_xr_notify_change(kbdev->dev, ori_gpu_rate, dvfs_id);
		break;

	default:
		dev_err(kbdev->dev, "Unexpected dvfs_type");
	}
}

/**
 * kbasep_xr_dvfs_show - Show dvfs debug info
 * @sfile: The debugfs entry
 * @data: Data associated with the entry
 *
 * This function is called to show the dvfs debug report.
 *
 * Return:
 * * 0 if successfully prints data in debugfs entry file
 * * -1 if it encountered an error
 */
static int kbasep_xr_dvfs_show(struct seq_file *sfile, void *data)
{
	struct list_head *entry = NULL;
	const struct list_head *kbdev_list = NULL;

	kbdev_list = kbase_device_get_list();
	list_for_each(entry, kbdev_list) {
		struct kbase_device *kbdev = NULL;

		kbdev = list_entry(entry, struct kbase_device, entry);
		kbasep_xr_report_dvfs(sfile, kbdev);
		seq_printf(sfile, "%-16s trigger dvfs type %u id %u\n",
				kbdev->devname,
				kbdev->gpu_dev_data.dvfs_type,
                kbdev->gpu_dev_data.dvfs_id);
	}
	kbase_device_put_list(kbdev_list);
	return 0;
}

static int kbasep_xr_dvfs_debugfs_open(struct inode *in, struct file *file)
{
	return single_open(file, kbasep_xr_dvfs_show, NULL);
}

static ssize_t kbase_xr_dvfs_debugfs_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	unsigned long type = 0;
	unsigned long id = 0;
	struct list_head *entry = NULL;
	const struct list_head *kbdev_list = NULL;
	struct kbase_device *kbdev = NULL;
	char raw_str[MAX_PID_NAME_LEN];
	char str1[MAX_PID_NAME_LEN];
	char str2[MAX_PID_NAME_LEN];

	if (count >= MAX_PID_NAME_LEN)
		return -E2BIG;
	if (copy_from_user(raw_str, ubuf, count))
		return -EINVAL;
	raw_str[count] = '\0';
	if (sscanf(raw_str, "%s %s", str1, str2) != 2)
	return -EINVAL;
	if (kstrtoul(str1, 0, &type))
		return -EINVAL;
	if (kstrtoul(str2, 0, &id))
		return -EINVAL;

	kbdev_list = kbase_device_get_list();
	list_for_each(entry, kbdev_list) {
		kbdev = list_entry(entry, struct kbase_device, entry);
		if (type < DVFS_MAX_TYPE_NUM)
			kbdev->gpu_dev_data.dvfs_type = type;
        if (id < XR_GPUFREQ_MAX)
            kbdev->gpu_dev_data.dvfs_id = id;
		dev_info(kbdev->dev, "DVFS write %lu %lu\n", type, id);
	}
	kbase_device_put_list(kbdev_list);
	return count;
}

static const struct file_operations kbasep_dvfs_debugfs_fops = {
	.owner = THIS_MODULE,
	.open = kbasep_xr_dvfs_debugfs_open,
	.read = seq_read,
	.write = kbase_xr_dvfs_debugfs_write,
	.llseek = seq_lseek,
	.release = single_release,
};

static void kbasep_xr_dvfs_debugfs_init(struct kbase_device *kbdev, struct dentry *dentry)
{
	debugfs_create_file("dvfs", 0644,
			dentry, kbdev,
			&kbasep_dvfs_debugfs_fops);
}
#endif

#if IS_ENABLED(CONFIG_MALI_XR_SMART_GAMING)
/**
 * kbasep_counters_show - Show counters value
 * @sfile: The debugfs entry
 * @data: Data associated with the entry
 *
 * This function is called to get the contents of the @ counter_query debugfs
 * file. This is a count value of counters.
 *
 * Return:
 * * 0 if successfully prints data in debugfs entry file
 * * -1 if it encountered an error
 */
static int kbasep_xr_counter_query_show(struct seq_file *sfile, void *data)
{
	int i = 0;
	u64 counter_value[XR_PERF_COUNTERS_NUM] = {0};

	kbase_xr_query_hwcounter(counter_value, XR_PERF_COUNTERS_NUM);
	for (i = 0; i < XR_PERF_COUNTERS_NUM; i++) {
		seq_printf(sfile, "counter %d value: %llu\n",
			i, counter_value[i]);
	}
	return 0;
}

/*
 *  File operations related to debugfs entry for counter query
 */
static int kbasep_xr_counter_query_debugfs_open(struct inode *in, struct file *file)
{
	return single_open(file, kbasep_xr_counter_query_show, NULL);
}

static const struct file_operations kbasep_counter_query_debugfs_fops = {
	.owner = THIS_MODULE,
	.open = kbasep_xr_counter_query_debugfs_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = single_release,
};

static void kbasep_xr_counter_query_debugfs_init(struct kbase_device *kbdev, struct dentry *dentry)
{
	debugfs_create_file("counter_query", 0444,
			dentry, NULL,
			&kbasep_counter_query_debugfs_fops);
}
#endif

#if IS_ENABLED(CONFIG_MALI_XR_MDR)
static void kbasep_xr_report_mdr(struct kbase_device *kbdev, struct kbase_context *kctx, u8 mdr_type)
{
	switch (mdr_type) {
	case MDR_GPU_IRQ_FAULT:
		kbase_xr_mdr_system_error(kbdev, kctx, MODID_GPU_IRQ_FAULT, 0, 0);
		break;
	case MDR_GPU_BUS_FAULT:
		kbase_xr_mdr_system_error(kbdev, kctx, MODID_GPU_BUS_FAULT, 0, 0);
		break;
	case MDR_GPU_FAULT:
		kbase_xr_mdr_system_error(kbdev, kctx, MODID_GPU_FAULT, 0, 0);
		break;
	case MDR_GPU_CS_FAULT:
		kbase_xr_mdr_system_error(kbdev, kctx, MODID_GPU_CS_FAULT, 0, 0);
		break;
	case MDR_GPU_UNHANDLE_PAGE_FAULT:
		kbase_xr_mdr_system_error(kbdev, kctx, MODID_GPU_UNHANDLE_PAGE_FAULT, 0, 0);
		break;
	case MDR_MCU_UNHANDLE_PAGE_FAULT:
		kbase_xr_mdr_system_error(kbdev, kctx, MODID_MCU_UNHANDLE_PAGE_FAULT, 0, 0);
		break;
	case MDR_GPU_SOFT_RESET_TIME_OUT:
		kbase_xr_mdr_system_error(kbdev, kctx, MODID_GPU_SOFT_RESET_TIME_OUT, 0, 0);
		break;
	case MDR_GPU_HARD_RESET_TIME_OUT:
		kbase_xr_mdr_system_error(kbdev, kctx, MODID_GPU_HARD_RESET_TIME_OUT, 0, 0);
		break;
	case MDR_GPU_BIT_STUCK:
		kbase_xr_mdr_system_error(kbdev, kctx, MODID_GPU_BIT_STUCK, 0, 0);
		break;
	case MDR_GPU_REGULATOR_ON_FAIL:
		kbase_xr_mdr_system_error(kbdev, kctx, MODID_GPU_REGULATOR_ON_FAIL, 0, 0);
		break;
	case MDR_GPU_REGULATOR_OFF_FAIL:
		kbase_xr_mdr_system_error(kbdev, kctx, MODID_GPU_REGULATOR_OFF_FAIL, 0, 0);
		break;
	case MDR_GPU_FENCE_TIMEOUT:
		kbase_xr_mdr_system_error(kbdev, kctx, MODID_GPU_FENCE_TIMEOUT, 0, 0);
		break;
	case MDR_GPU_INTERRUPT_TIMEOUT:
		kbase_xr_mdr_system_error(kbdev, kctx, MODID_GPU_INTERRUPT_TIMEOUT, 0, 0);
		break;
	case MDR_GPU_CS_FATAL:
		kbase_xr_mdr_system_error(kbdev, kctx, MODID_GPU_CS_FATAL, 0, 0);
		break;
	case MDR_GPU_PM_TIMEOUT:
		kbase_xr_mdr_system_error(kbdev, kctx, MODID_GPU_PM_TIMEOUT, 0, 0);
		break;
	default:
		dev_err(kbdev->dev, "Unexpected mdr_type");
	}
}

/**
 * kbasep_xr_mdr_trigger_show - Trigger mdr report
 * @sfile: The debugfs entry
 * @data: Data associated with the entry
 *
 * This function is called to trigger the error report to mdr.
 *
 * Return:
 * * 0 if successfully prints data in debugfs entry file
 * * -1 if it encountered an error
 */
static int kbasep_xr_mdr_trigger_show(struct seq_file *sfile, void *data)
{
	struct list_head *entry = NULL;
	const struct list_head *kbdev_list = NULL;
	struct kbase_context *const kctx = sfile->private;

	kbdev_list = kbase_device_get_list();
	list_for_each(entry, kbdev_list) {
		struct kbase_device *kbdev = NULL;

		kbdev = list_entry(entry, struct kbase_device, entry);
		seq_printf(sfile, "%-16s trigger mdr type %u\n",
				kbdev->devname,
				kbdev->gpu_dev_data.mdr_type);
		kbasep_xr_report_mdr(kbdev, kctx, kbdev->gpu_dev_data.mdr_type);
	}
	kbase_device_put_list(kbdev_list);
	return 0;
}

/*
 *  File operations related to debugfs entry for fence query
 */
static int kbasep_xr_mdr_trigger_debugfs_open(struct inode *in, struct file *file)
{
	return single_open(file, kbasep_xr_mdr_trigger_show, NULL);
}

static ssize_t kbase_xr_mdr_trigger_debugfs_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	unsigned long type = 0;
	struct list_head *entry = NULL;
	const struct list_head *kbdev_list = NULL;
	struct kbase_device *kbdev = NULL;
	char raw_str[MAX_PID_NAME_LEN];

	if (count >= MAX_PID_NAME_LEN)
		return -E2BIG;
	if (copy_from_user(raw_str, ubuf, count))
		return -EINVAL;
	raw_str[count] = '\0';
	if (kstrtoul(raw_str, 0, &type))
		return -EINVAL;

	kbdev_list = kbase_device_get_list();
	list_for_each(entry, kbdev_list) {
		kbdev = list_entry(entry, struct kbase_device, entry);
		if (type < MDR_GPU_TYPES_COUNT)
			kbdev->gpu_dev_data.mdr_type = type;
		dev_info(kbdev->dev, "MDR write %lu", type);
	}
	kbase_device_put_list(kbdev_list);

	return count;
}

static const struct file_operations kbasep_mdr_trigger_debugfs_fops = {
	.owner = THIS_MODULE,
	.open = kbasep_xr_mdr_trigger_debugfs_open,
	.read = seq_read,
	.write = kbase_xr_mdr_trigger_debugfs_write,
	.llseek = seq_lseek,
	.release = single_release,
};

static void kbasep_xr_mdr_trigger_debugfs_init(struct kbase_device *kbdev, struct dentry *dentry)
{
	debugfs_create_file("mdr_trigger", 0644,
			dentry, kbdev,
			&kbasep_mdr_trigger_debugfs_fops);
}

/**
 * kbasep_xr_mdr_info_show - Show mdr cumulative number of times and thresholds.
 * @sfile: The debugfs entry
 * @data: Data associated with the entry
 *
 * This function is called to Show mdr cumulative number of times and thresholds.
 *
 * Return:
 * * 0 if successfully prints data in debugfs entry file
 * * -1 if it encountered an error
 */
static int kbasep_xr_mdr_info_show(struct seq_file *sfile, void *data)
{
	struct list_head *entry = NULL;
	const struct list_head *kbdev_list = NULL;
	struct kbase_context *kctx = NULL;

	kbdev_list = kbase_device_get_list();
	list_for_each(entry, kbdev_list) {
		struct kbase_device *kbdev = NULL;

		kbdev = list_entry(entry, struct kbase_device, entry);
		seq_printf(sfile, "total_error_count:%u\n", kbdev->gpu_dev_data.total_error_count);
		seq_printf(sfile, "Type:                             "
			"IRQ_FAULT  BUS_FAULT  GPU_FAULT  CS_FAULT  "
			"PAGE_FAULT  MCU_PAGE_FAULT  SOFT_RS_TM  "
			"HARD_RESET_TM  BIT_STUCK  PM_ON  PM_OFF  FENCE_TM  IRQ_TM  CS_FATAL PM_TM\n");
		seq_printf(sfile, "Threshold:                        "
			"%2u         %2u         %2u         %2u         "
			"%2u           %2u             %2u         %2u              "
			"%2u        %2u      %2u      %2u         %2u         %2u     %2u\n",
			kbdev->gpu_dev_data.mdr_threshold[MDR_GPU_IRQ_FAULT],
			kbdev->gpu_dev_data.mdr_threshold[MDR_GPU_BUS_FAULT],
			kbdev->gpu_dev_data.mdr_threshold[MDR_GPU_FAULT],
			kbdev->gpu_dev_data.mdr_threshold[MDR_GPU_CS_FAULT],
			kbdev->gpu_dev_data.mdr_threshold[MDR_GPU_UNHANDLE_PAGE_FAULT],
			kbdev->gpu_dev_data.mdr_threshold[MDR_MCU_UNHANDLE_PAGE_FAULT],
			kbdev->gpu_dev_data.mdr_threshold[MDR_GPU_SOFT_RESET_TIME_OUT],
			kbdev->gpu_dev_data.mdr_threshold[MDR_GPU_HARD_RESET_TIME_OUT],
			kbdev->gpu_dev_data.mdr_threshold[MDR_GPU_BIT_STUCK],
			kbdev->gpu_dev_data.mdr_threshold[MDR_GPU_REGULATOR_ON_FAIL],
			kbdev->gpu_dev_data.mdr_threshold[MDR_GPU_REGULATOR_OFF_FAIL],
			kbdev->gpu_dev_data.mdr_threshold[MDR_GPU_FENCE_TIMEOUT],
			kbdev->gpu_dev_data.mdr_threshold[MDR_GPU_INTERRUPT_TIMEOUT],
			kbdev->gpu_dev_data.mdr_threshold[MDR_GPU_CS_FATAL],
			kbdev->gpu_dev_data.mdr_threshold[MDR_GPU_PM_TIMEOUT]);

		mutex_lock(&kbdev->kctx_list_lock);
		list_for_each_entry(kctx, &kbdev->kctx_list, kctx_list_link) {
			/* output the mdr info for each kctx
			 * opened on this device
			 */
			seq_printf(sfile, "%d %s-0x%pK:     "
				"%2u         %2u         %2u         %2u         "
				"%2u           %2u             %2u         %2u              "
				"%2u        %2u      %2u      %2u         %2u         %2u     %2u\n",
				kctx->tgid, "kctx", kctx,
				kctx->mdr_count[MDR_GPU_IRQ_FAULT],
				kctx->mdr_count[MDR_GPU_BUS_FAULT],
				kctx->mdr_count[MDR_GPU_FAULT],
				kctx->mdr_count[MDR_GPU_CS_FAULT],
				kctx->mdr_count[MDR_GPU_UNHANDLE_PAGE_FAULT],
				kctx->mdr_count[MDR_MCU_UNHANDLE_PAGE_FAULT],
				kctx->mdr_count[MDR_GPU_SOFT_RESET_TIME_OUT],
				kctx->mdr_count[MDR_GPU_HARD_RESET_TIME_OUT],
				kctx->mdr_count[MDR_GPU_BIT_STUCK],
				kctx->mdr_count[MDR_GPU_REGULATOR_ON_FAIL],
				kctx->mdr_count[MDR_GPU_REGULATOR_OFF_FAIL],
				kctx->mdr_count[MDR_GPU_FENCE_TIMEOUT],
				kctx->mdr_count[MDR_GPU_INTERRUPT_TIMEOUT],
				kctx->mdr_count[MDR_GPU_CS_FATAL],
				kctx->mdr_count[MDR_GPU_PM_TIMEOUT]);
		}
		mutex_unlock(&kbdev->kctx_list_lock);
		mutex_lock(&kbdev->gpu_dev_data.mdr_lock);
		seq_printf(sfile, "mali0:                            "
			"%2u         %2u         %2u         %2u         "
			"%2u           %2u             %2u         %2u              "
			"%2u        %2u      %2u      %2u         %2u         %2u     %2u\n",
			kbdev->gpu_dev_data.mdr_count[MDR_GPU_IRQ_FAULT],
			kbdev->gpu_dev_data.mdr_count[MDR_GPU_BUS_FAULT],
			kbdev->gpu_dev_data.mdr_count[MDR_GPU_FAULT],
			kbdev->gpu_dev_data.mdr_count[MDR_GPU_CS_FAULT],
			kbdev->gpu_dev_data.mdr_count[MDR_GPU_UNHANDLE_PAGE_FAULT],
			kbdev->gpu_dev_data.mdr_count[MDR_MCU_UNHANDLE_PAGE_FAULT],
			kbdev->gpu_dev_data.mdr_count[MDR_GPU_SOFT_RESET_TIME_OUT],
			kbdev->gpu_dev_data.mdr_count[MDR_GPU_HARD_RESET_TIME_OUT],
			kbdev->gpu_dev_data.mdr_count[MDR_GPU_BIT_STUCK],
			kbdev->gpu_dev_data.mdr_count[MDR_GPU_REGULATOR_ON_FAIL],
			kbdev->gpu_dev_data.mdr_count[MDR_GPU_REGULATOR_OFF_FAIL],
			kbdev->gpu_dev_data.mdr_count[MDR_GPU_FENCE_TIMEOUT],
			kbdev->gpu_dev_data.mdr_count[MDR_GPU_INTERRUPT_TIMEOUT],
			kbdev->gpu_dev_data.mdr_count[MDR_GPU_CS_FATAL],
			kbdev->gpu_dev_data.mdr_count[MDR_GPU_PM_TIMEOUT]);
		mutex_unlock(&kbdev->gpu_dev_data.mdr_lock);
	}
	kbase_device_put_list(kbdev_list);
	return 0;
}

/*
 *  File operations related to debugfs entry for bugon
 */
static int kbasep_xr_mdr_info_debugfs_open(struct inode *in, struct file *file)
{
	return single_open(file, kbasep_xr_mdr_info_show, NULL);
}

static ssize_t kbase_xr_mdr_info_debugfs_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct list_head *entry = NULL;
	const struct list_head *kbdev_list = NULL;
	struct kbase_device *kbdev = NULL;
	char raw_str[MAX_PID_NAME_LEN];
	char str1[MAX_PID_NAME_LEN];
	char str2[MAX_PID_NAME_LEN];
	unsigned long index = 0;
	unsigned long threshold = 0;

	if (count >= MAX_PID_NAME_LEN)
		return -E2BIG;
	if (copy_from_user(raw_str, ubuf, count))
		return -EINVAL;
	raw_str[count] = '\0';
	if (sscanf(raw_str, "%s %s", str1, str2) != 2)
		return -EINVAL;
	if (kstrtoul(str1, 0, &index))
		return -EINVAL;
	if (kstrtoul(str2, 0, &threshold))
		return -EINVAL;

	kbdev_list = kbase_device_get_list();
	list_for_each(entry, kbdev_list) {
		kbdev = list_entry(entry, struct kbase_device, entry);
		if (index < MDR_GPU_TYPES_COUNT)
			kbdev->gpu_dev_data.mdr_threshold[index] = threshold;
	}
	kbase_device_put_list(kbdev_list);

	return count;
}

static const struct file_operations kbasep_mdr_info_debugfs_fops = {
	.owner = THIS_MODULE,
	.open = kbasep_xr_mdr_info_debugfs_open,
	.read = seq_read,
	.write = kbase_xr_mdr_info_debugfs_write,
	.llseek = seq_lseek,
	.release = single_release,
};

static void kbasep_xr_mdr_info_debugfs_init(struct kbase_device *kbdev, struct dentry *dentry)
{
	debugfs_create_file("mdr_info", 0644,
			dentry, kbdev,
			&kbasep_mdr_info_debugfs_fops);
}
#endif // CONFIG_MALI_XR_MDR

/**
 * kbasep_xr_qos_remap_show - Show qos remap mode info
 * @sfile: The debugfs entry
 * @data: Data associated with the entry
 *
 * This function is called to show the qos remap mode report.
 *
 * Return:
 * * 0 if successfully prints data in debugfs entry file
 * * -1 if it encountered an error
 */
static int kbasep_xr_qos_remap_show(struct seq_file *sfile, void *data)
{
	struct list_head *entry = NULL;
	const struct list_head *kbdev_list = NULL;
	u64 remap_mode_aw_val = 0;
	u64 remap_mode_ar_val = 0;

	kbdev_list = kbase_device_get_list();
	list_for_each(entry, kbdev_list) {
		struct kbase_device *kbdev = NULL;

		kbdev = list_entry(entry, struct kbase_device, entry);
		mutex_lock(&kbdev->gpu_dev_data.qos_lock);
		if (kbase_io_is_gpu_powered(kbdev)) {
			remap_mode_aw_val = kbase_xr_reg_read64(kbdev, kbdev->gpu_dev_data.subchip_ctrl_reg, MAGNI_AW_QOS_LOW);
			remap_mode_ar_val = kbase_xr_reg_read64(kbdev, kbdev->gpu_dev_data.subchip_ctrl_reg, MAGNI_AR_QOS_LOW);
			seq_printf(sfile, "%-16s int_id: %u, aw mode val: 0x%llx, ar mode val: 0x%llx\n",
					kbdev->devname,
					kbdev->gpu_dev_data.qos_int_id,
					remap_mode_aw_val,
					remap_mode_ar_val);
		} else {
			pr_info("The GPU is not powered on");
		}
		mutex_unlock(&kbdev->gpu_dev_data.qos_lock);
	}
	kbase_device_put_list(kbdev_list);
	return 0;
}

/*
 *  File operations related to debugfs entry for bugon
 */
static int kbasep_xr_qos_remap_debugfs_open(struct inode *in, struct file *file)
{
	return single_open(file, kbasep_xr_qos_remap_show, NULL);
}

static void kbasep_xr_write_qos(struct kbase_device *kbdev)
{
	u8 remap_offset = 0;
	u64 aw_reg_value = 0;
	u64 ar_reg_value = 0;

	remap_offset = kbdev->gpu_dev_data.qos_int_id * INTID_BITNUM;

	u64 mask = ~(INTID_MASK << remap_offset);
	aw_reg_value = kbase_xr_reg_read64(kbdev, kbdev->gpu_dev_data.subchip_ctrl_reg, MAGNI_AW_QOS_LOW) & mask;
	ar_reg_value = kbase_xr_reg_read64(kbdev, kbdev->gpu_dev_data.subchip_ctrl_reg, MAGNI_AR_QOS_LOW) & mask;

	kbase_xr_reg_write64(kbdev, kbdev->gpu_dev_data.subchip_ctrl_reg, MAGNI_AW_QOS_LOW,
			(aw_reg_value | ((kbdev->gpu_dev_data.qos_remap_mode_val & INTID_MASK) << remap_offset)));
	kbase_xr_reg_write64(kbdev, kbdev->gpu_dev_data.subchip_ctrl_reg, MAGNI_AR_QOS_LOW,
			(ar_reg_value | ((kbdev->gpu_dev_data.qos_remap_mode_val & INTID_MASK) << remap_offset)));
}

static ssize_t kbase_xr_qos_remap_debugfs_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct list_head *entry = NULL;
	const struct list_head *kbdev_list = NULL;
	struct kbase_device *kbdev = NULL;
	char raw_str[MAX_PID_NAME_LEN];
	char str1[MAX_PID_NAME_LEN];
	char str2[MAX_PID_NAME_LEN];
	unsigned long int_id = 0;
	unsigned long remap_mode_val = 0;

	if (count >= MAX_PID_NAME_LEN)
		return -E2BIG;
	if (copy_from_user(raw_str, ubuf, count))
		return -EINVAL;
	raw_str[count] = '\0';
	if (sscanf(raw_str, "%s %s", str1, str2) != 2)
		return -EINVAL;
	if (kstrtoul(str1, 0, &int_id))
		return -EINVAL;
	if (kstrtoul(str2, 0, &remap_mode_val))
		return -EINVAL;

	kbdev_list = kbase_device_get_list();
	list_for_each(entry, kbdev_list) {
		kbdev = list_entry(entry, struct kbase_device, entry);
		if (int_id < QOS_MAX_INT_ID_NUM)
			kbdev->gpu_dev_data.qos_int_id = int_id;
		if (remap_mode_val < QOS_MAX_REMAP_MODE_VAL)
			kbdev->gpu_dev_data.qos_remap_mode_val = remap_mode_val;
		mutex_lock(&kbdev->gpu_dev_data.qos_lock);
		if (kbase_io_is_gpu_powered(kbdev))
			kbasep_xr_write_qos(kbdev);
		pr_info("mali: qos write intid:%lu, mode val:%lu", int_id, remap_mode_val);
		mutex_unlock(&kbdev->gpu_dev_data.qos_lock);
	}
	kbase_device_put_list(kbdev_list);

	return count;
}

static const struct file_operations kbasep_qos_remap_debugfs_fops = {
	.owner = THIS_MODULE,
	.open = kbasep_xr_qos_remap_debugfs_open,
	.read = seq_read,
	.write = kbase_xr_qos_remap_debugfs_write,
	.llseek = seq_lseek,
	.release = single_release,
};

static void kbasep_xr_qos_remap_debugfs_init(struct kbase_device *kbdev, struct dentry *dentry)
{
	debugfs_create_file("qos_remap", 0644,
			dentry, kbdev,
			&kbasep_qos_remap_debugfs_fops);
	mutex_init(&kbdev->gpu_dev_data.qos_lock);
}


#if IS_ENABLED(CONFIG_MALI_XR_GPU_DEBUG)
static int kbasep_xr_debug_proc_show(struct seq_file *sfile, void *data)
{
	struct list_head *entry = NULL;
	const struct list_head *kbdev_list = NULL;

	kbdev_list = kbase_device_get_list();
	list_for_each(entry, kbdev_list) {
		struct kbase_device *kbdev = NULL;

		kbdev = list_entry(entry, struct kbase_device, entry);
		seq_printf(sfile, "debug proc name: %s\n",
				kbdev->gpu_dev_data.debug_proc);
	}
	kbase_device_put_list(kbdev_list);
	return 0;
}

static int kbasep_xr_debug_proc_debugfs_open(struct inode *in, struct file *file)
{
	return single_open(file, kbasep_xr_debug_proc_show, NULL);
}

static ssize_t kbase_xr_debug_proc_debugfs_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct list_head *entry = NULL;
	const struct list_head *kbdev_list = NULL;
	struct kbase_device *kbdev = NULL;
	char raw_str[MAX_PID_NAME_LEN] = {0};
	char proc_name[MAX_PID_NAME_LEN] = {0};

	if (count >= MAX_PID_NAME_LEN)
		return -E2BIG;
	if (copy_from_user(raw_str, ubuf, count))
		return -EINVAL;

	if (sscanf(raw_str, "%s", proc_name) != 1)
		return -EINVAL;

	kbdev_list = kbase_device_get_list();
	list_for_each(entry, kbdev_list) {
		kbdev = list_entry(entry, struct kbase_device, entry);
		strscpy(kbdev->gpu_dev_data.debug_proc, proc_name, MAX_PID_NAME_LEN);
		dev_info(kbdev->dev, "debug proccess: %s\n", kbdev->gpu_dev_data.debug_proc);
	}
	kbase_device_put_list(kbdev_list);
	return count;
}

static const struct file_operations kbasep_debug_proc_debugfs_fops = {
	.owner = THIS_MODULE,
	.open = kbasep_xr_debug_proc_debugfs_open,
	.read = seq_read,
	.write = kbase_xr_debug_proc_debugfs_write,
	.llseek = seq_lseek,
	.release = single_release,
};

static void kbasep_xr_debug_proc_debugfs_init(struct kbase_device *kbdev, struct dentry *dentry)
{
	/* debug off by default */
	strscpy(kbdev->gpu_dev_data.debug_proc, "", MAX_PID_NAME_LEN);

	debugfs_create_file("debug_proc", 0644,
			dentry, kbdev,
			&kbasep_debug_proc_debugfs_fops);
}
#endif
/*
 *  Initialize debugfs entry for xr
 */
void kbasep_xr_debugfs_init(struct kbase_device *kbdev)
{
	struct dentry *dentry = debugfs_create_dir("xr", kbdev->mali_debugfs_directory);

	if (IS_ERR_OR_NULL(dentry)) {
		dev_err(kbdev->dev, "Couldn't create mali debugfs xr directory\n");
		return;
	}

#if IS_ENABLED(CONFIG_MALI_XR_SLC)
	struct dentry *gpu_slc_debugfs_directory = debugfs_create_dir("gpu_slc", dentry);
	if (IS_ERR_OR_NULL(gpu_slc_debugfs_directory)) {
		dev_warn(kbdev->dev, "Couldn't create gpu_slc debugfs directory\n");
	} else {
		kbasep_xr_slc_gpu_vpartid_remap_debugfs_init(kbdev, gpu_slc_debugfs_directory);
		kbasep_xr_slc_gpu_alloc_policy_remap_debugfs_init(kbdev, gpu_slc_debugfs_directory);
		kbasep_xr_slc_gpu_axcache_select_debugfs_init(kbdev, gpu_slc_debugfs_directory);
	}
#endif
#if IS_ENABLED(CONFIG_MALI_MIDGARD_DVFS)
	kbasep_xr_dvfs_debugfs_init(kbdev, dentry);
#endif
#if IS_ENABLED(CONFIG_MALI_XR_SMART_GAMING)
	kbasep_xr_counter_query_debugfs_init(kbdev, dentry);
#endif
#if IS_ENABLED(CONFIG_MALI_XR_MDR)
	kbasep_xr_mdr_trigger_debugfs_init(kbdev, dentry);
	kbasep_xr_mdr_info_debugfs_init(kbdev, dentry);
#endif
	kbasep_xr_qos_remap_debugfs_init(kbdev, dentry);
#if IS_ENABLED(CONFIG_MALI_XR_GPU_DEBUG)
	kbasep_xr_debug_proc_debugfs_init(kbdev, dentry);
#endif
}

#else
/*
 * Stub functions for when debugfs is disabled
 */
void kbasep_xr_debugfs_init(struct kbase_device *kbdev) {}
#endif
