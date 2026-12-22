// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */
#include <linux/types.h>
#include <linux/device.h>
#include <linux/slab.h>
#include <linux/errno.h>
#include <linux/printk.h>
#include <linux/sysfs.h>
#include <soc/xring/xr_gpufreq.h>
#include <soc/xring/xr_gpuprofile.h>
#include <soc/xring/xctrl_cpu_debug.h>
#include <soc/xring/vote_mng.h>
#include <linux/arm-smccc.h>
#include <soc/xring/atf_shmem.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>
#include <dt-bindings/xring/common/clk/include/xring_o1/clk_resource.h>

#ifndef MIN
#define MIN(a, b)		((a) < (b) ? (a) : (b))
#endif
#define GPU_SLT_DMD_CH		1

static struct kobject kobj_gpufreq_debug;

struct gpufreq_debug_attr {
	struct attribute attr;
	ssize_t (*show)(char *buf);
	ssize_t (*store)(const char *buf, size_t cnt);
};

#define GPUFREQ_DEBUG_ATTR_RO(_name)                     \
static struct gpufreq_debug_attr gpufreq_debug_##_name = \
__ATTR(_name, 0444, gpufreq_debug_##_name##_show, NULL)

#define GPUFREQ_DEBUG_ATTR_RW(_name)                                            \
static struct gpufreq_debug_attr gpufreq_debug_##_name =                        \
__ATTR(_name, 0644, gpufreq_debug_##_name##_show, gpufreq_debug_##_name##_store)

static ssize_t gpufreq_debug_state_show(char *buf)
{
	int ret;
	struct gpu_profile_info info;
	struct gpu_profile_dev_info dev_info, core_dev_info;
	int len = 0;

	ret = xr_gpu_info_get(&info);
	if (ret != 0) {
		pr_err("get gpu cur profile info fail\n");
		return 0;
	}

	ret = xr_gpu_profile_info_get(XR_GPUFREQ, &dev_info);
	if (ret != 0) {
		pr_err("get gpu cur profile info fail\n");
		return 0;
	}

	len = snprintf(buf, PAGE_SIZE,
		"===== GPU Info =====\n"
		"gpu subchip power: %u\n"
		"gpu subsys power: %u\n"
		"gpu max freq: %u khz\n"
		"gpu min freq: %u khz\n"
		"gpu cur freq: %u khz\n"
		"gpu logic vol: %u mv\n"
		"gpu mem vol: %u mv\n",
		info.gpu_subchip_on,
		info.gpu_subsys_on,
		dev_info.gpu_max_freq_khz,
		dev_info.gpu_min_freq_khz,
		dev_info.gpu_freq_khz,
		dev_info.gpu_logic_volt_mv,
		dev_info.gpu_mem_volt_mv);
	if (len < 0) {
		pr_err("printf for gpu info failed\n");
		return 0;
	}

	ret = xr_gpu_profile_info_get(XR_GPUFREQ_CORE, &core_dev_info);
	if (ret != 0) {
		pr_err("get gpu cur profile info fail\n");
		return 0;
	}

	len += snprintf(buf + len, PAGE_SIZE - len,
		"===== GPU Core Info =====\n"
		"gpu max freq: %u khz\n"
		"gpu min freq: %u khz\n"
		"gpu cur freq: %u khz\n"
		"gpu logic vol: %u mv\n"
		"gpu mem vol: %u mv\n",
		core_dev_info.gpu_max_freq_khz,
		core_dev_info.gpu_min_freq_khz,
		core_dev_info.gpu_freq_khz,
		core_dev_info.gpu_logic_volt_mv,
		core_dev_info.gpu_mem_volt_mv);
	if (len < 0) {
		pr_err("printf for gpu info failed\n");
		return 0;
	}

	return len;
}

static ssize_t gpufreq_debug_freq_show(char *buf)
{
	return snprintf(buf, PAGE_SIZE, "null\n");
}

static ssize_t gpufreq_debug_freq_store(const char *buf, size_t count)
{
	int ret;
	unsigned int freq;
	struct vote_mng *gpu_freq;
	struct device *dev = xr_get_gpufreq_device()->parent;

	ret = kstrtou32(buf, 10, &freq);
	if (ret) {
		pr_err("gpufreq debug invalid input\n");
		return count;
	}

	gpu_freq = vote_mng_get(dev, "gpufreq_vote");
	if (IS_ERR_OR_NULL(gpu_freq)) {
		pr_err("get gpu freq vote fail\n");
		return count;
	}

	ret = vote_mng_vote_dmd(gpu_freq, GPU_SLT_DMD_CH, freq);
	if (ret != 0) {
		pr_err("gpufreq debug set freq fail\n");
		return count;
	}

	return count;
}

static ssize_t gpufreq_debug_volt_show(char *buf)
{
	return snprintf(buf, PAGE_SIZE, "null\n");
}

static ssize_t gpufreq_debug_volt_store(const char *buf, size_t count)
{
	int ret;
	unsigned int logic_vol, mem_vol;
	uint32_t data[VOTE_MNG_MSG_SIZE - 1];

	ret = sscanf(buf, "%u %u", &logic_vol, &mem_vol);
	if (ret != 2)
		pr_err("gpufreq debug invalid input\n");
	data[0] = logic_vol;
	data[1] = mem_vol;

	ret = xctrl_cpu_debug_send(data, VOTE_MNG_MSG_SIZE - 1, VOTE_MNG_MSG_SYNC, GPU_MOD_PROF_VOLT);
	if (ret < 0) {
		pr_err("gpu set voltage fail\n");
		return -EIO;
	}

	return count;
}

GPUFREQ_DEBUG_ATTR_RO(state);
GPUFREQ_DEBUG_ATTR_RW(freq);
GPUFREQ_DEBUG_ATTR_RW(volt);

static struct attribute *gpufreq_debug_attrs[] = {
	&(gpufreq_debug_state.attr),
	&(gpufreq_debug_freq.attr),
	&(gpufreq_debug_volt.attr),
	NULL
};
ATTRIBUTE_GROUPS(gpufreq_debug);

static ssize_t default_show(struct kobject *kobj, struct attribute *attr, char *buf)
{
	struct gpufreq_debug_attr *mattr = container_of(attr, struct gpufreq_debug_attr, attr);

	if (mattr->show)
		return mattr->show(buf);

	return -EIO;
}

static ssize_t default_store(struct kobject *kobj, struct attribute *attr, const char *buf, size_t count)
{
	struct gpufreq_debug_attr *mattr = container_of(attr, struct gpufreq_debug_attr, attr);

	if (mattr->store)
		return mattr->store(buf, count);

	return -EIO;
}

static const struct sysfs_ops gpufreq_debug_default_ops = {
	.show	= default_show,
	.store	= default_store,
};

static struct kobj_type ktype_gpufreq_debug = {
	.sysfs_ops = &gpufreq_debug_default_ops,
	.default_groups = gpufreq_debug_groups,
};

static int __init gpufreq_debug_init(void)
{
	struct device *dev = xr_get_gpufreq_device();

	return kobject_init_and_add(&kobj_gpufreq_debug, &ktype_gpufreq_debug, &dev->kobj, "gpufreq_debug");
}
module_init(gpufreq_debug_init);

static void __exit gpufreq_debug_deinit(void)
{
	kobject_del(&kobj_gpufreq_debug);
}
module_exit(gpufreq_debug_deinit);

MODULE_DESCRIPTION("XRing GPU Devfreq Driver");
MODULE_LICENSE("GPL v2");
