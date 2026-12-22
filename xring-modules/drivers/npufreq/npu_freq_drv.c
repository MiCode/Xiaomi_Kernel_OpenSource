// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */
#include <linux/module.h>
#include <linux/init.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/devfreq.h>
#include <linux/pm_opp.h>
#include <linux/pm_qos.h>
#include <linux/units.h>
#include <soc/xring/vote_mng.h>
#include <soc/xring/xr_npuprofile.h>
#include <linux/arm-smccc.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>
#include <linux/errno.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/version.h>
#include <soc/xring/atf_shmem.h>
#include "drivers/devfreq/governor.h"

#ifdef NPU_FREQ_DEBUG
#define npu_freq_debug(fmt, ...)         \
	pr_err("[%s][D]: " fmt, __func__, ##__VA_ARGS__)
#else
#define npu_freq_debug(fmt, ...)
#endif

struct npu_device_data {
	struct devfreq *devfreq;
	struct vote_mng *npu_vote;
	const char *governor_name;
};

#define NPU_DEVFREQ_MAX_VOTE_CH	2

/* NPU usage data layout from firmware via SMC */
#define DFX_NPU_PROF_SIZE	128	/* XCTRL_STATIC_NPU_PROF_SIZE */
#define DFX_NPU_PROF_USAGE_OFF	64	/* usage data starts at offset 64 within prof region */
#define LMS_TIMESTAMP_RATE	2730375
#define MS_PER_SEC		1000
#define HZ_TO_MHZ(freq_hz)	((freq_hz) / 1000000)
#define MHZ_TO_HZ(freq_mhz)	((unsigned long)(freq_mhz) * 1000000)

static const struct of_device_id g_npu_freq_of_match[] = {
	{
		.compatible = "xring,npu_freq",
	},
	{},
};
MODULE_DEVICE_TABLE(of, g_npu_freq_of_match);

static void npu_update_max_freq(struct device *dev, struct npu_device_data *npu_data)
{
	int ret;
	unsigned long min_freq = 0;
	unsigned long max_freq = 0;
	struct devfreq *devfreq = npu_data->devfreq;

	if (devfreq == NULL) {
		dev_err(dev, "npu devfreq data null\n");
		return;
	}

	devfreq_get_freq_range(devfreq, &min_freq, &max_freq);

	ret = vote_mng_vote_max(npu_data->npu_vote,
				NPU_DEVFREQ_MAX_VOTE_CH,
				HZ_TO_MHZ(max_freq));
	if (ret != 0)
		dev_err(dev, "vote npu freq max fail: %d\n", ret);
}

static int npu_set_target_freq(struct device *dev, unsigned long *freq, u32 flags)
{
	struct platform_device *pdev = container_of(dev, struct platform_device, dev);
	struct npu_device_data *npu_data = NULL;
	int ret;

	npu_data = platform_get_drvdata(pdev);
	if (npu_data == NULL) {
		dev_err(dev, "invalid pointer %d\n", __LINE__);
		return -EINVAL;
	}

	npu_freq_debug(" to %lu Mhz\n", HZ_TO_MHZ(*freq));

	npu_update_max_freq(dev, npu_data);

	ret = vote_mng_vote_min(npu_data->npu_vote, 0, HZ_TO_MHZ(*freq));
	if (ret != 0) {
		dev_err(dev, "vote npu freq fail: %d\n", ret);
		return ret;
	}

	return 0;
}

static int npu_get_cur_freq(struct device *dev, unsigned long *freq)
{
	struct vote_mng_mode2_result res;
	struct platform_device *pdev = container_of(dev, struct platform_device, dev);
	struct npu_device_data *npu_data = NULL;

	npu_data = platform_get_drvdata(pdev);
	if (npu_data == NULL) {
		dev_err(dev, "invalid pointer %d\n", __LINE__);
		return -EINVAL;
	}

	if (vote_mng_mode2_result_dump(npu_data->npu_vote, &res) < 0)
		return -EINVAL;

	npu_freq_debug(": min-%d Mhz max-%d Mhz dmd-%d Mhz\n",
			res.min,
			res.max,
			res.dmd);

	*freq = MHZ_TO_HZ(res.max < res.min ? res.max : res.min);

	return 0;
}

static int npu_get_dev_status(struct device *dev, struct devfreq_dev_status *stat)
{
	pr_debug("%s %d\n", __func__, __LINE__);

	return 0;
}

static ssize_t npufreq_usage_show(struct device *dev,
				   struct device_attribute *attr, char *buf)
{
	char *tmp_buf;
	u64 size;
	int ret;
	ssize_t cnt = 0;
	unsigned int prof_num, i;
	unsigned int *freq;
	uint64_t *usage;

	ret = get_atf_shm_size(&size);
	if (ret)
		return -EIO;

	if (size < DFX_NPU_PROF_SIZE)
		return -EIO;

	tmp_buf = kzalloc(size, GFP_KERNEL);
	if (IS_ERR_OR_NULL(tmp_buf))
		return -ENOMEM;

	ret = smc_shm_mode(FID_BL31_NPU_USAGE_GET, tmp_buf, size, TYPE_INOUT, 0);
	if (ret) {
		kfree(tmp_buf);
		return -EIO;
	}

	/* Layout: [prof_num(u32) + freq[](u32)] | [usage[](u64)] at offset 64 */
	prof_num = ((unsigned int *)tmp_buf)[0];
	if (prof_num > (DFX_NPU_PROF_SIZE - DFX_NPU_PROF_USAGE_OFF) / sizeof(uint64_t)) {
		kfree(tmp_buf);
		return -EIO;
	}
	freq = (unsigned int *)tmp_buf + 1;
	usage = (uint64_t *)(tmp_buf + DFX_NPU_PROF_USAGE_OFF);

	for (i = 0; i < prof_num; i++)
		cnt += scnprintf(buf + cnt, PAGE_SIZE - cnt, "%u %llu\n",
				freq[i], usage[i] * MS_PER_SEC / LMS_TIMESTAMP_RATE);

	kfree(tmp_buf);
	return cnt;
}
static DEVICE_ATTR_RO(npufreq_usage);

static struct attribute *npufreq_attrs[] = {
	&dev_attr_npufreq_usage.attr,
	NULL,
};

static struct attribute_group npufreq_attr_group = {
	.attrs = npufreq_attrs,
};

static struct devfreq_dev_profile g_npu_devfreq_profile = {
	.initial_freq   = 0,
	.polling_ms     = 20,
	.target         = npu_set_target_freq,
	.get_dev_status = npu_get_dev_status,
	.get_cur_freq   = npu_get_cur_freq,
	.freq_table     = NULL,
	.max_state      = 0,
	.is_cooling_device = true,
};

static int npu_freq_probe(struct platform_device *plat_dev)
{
	struct device *dev = &plat_dev->dev;
	struct npu_device_data *npu_data = NULL;
	struct devfreq *devfreq = NULL;
	int ret;

	npu_data = kzalloc(sizeof(struct npu_device_data), GFP_KERNEL);
	if (npu_data == NULL)
		return -ENOMEM;

	ret = of_property_read_string(dev->of_node, "governor_name", &npu_data->governor_name);
	if (ret != 0) {
		dev_err(dev, "Failed get npu freq governor name\n");
		goto err_out;
	}

	ret = dev_pm_opp_of_add_table(dev);
	if (ret != 0) {
		dev_err(dev, "Failed get npu freq table\n");
		goto err_out;
	}

	npu_data->npu_vote = vote_mng_get(dev, "npu_freq_vote");
	if (!npu_data->npu_vote) {
		dev_err(dev, "Failed get npu vote mng\n");
		goto err_out;
	}

	devfreq = devm_devfreq_add_device(dev, &g_npu_devfreq_profile,
					  npu_data->governor_name, NULL);
	if (IS_ERR_OR_NULL(devfreq)) {
		dev_err(dev, "Failed to init npu devfreq\n");
		dev_pm_opp_of_remove_table(dev);
		goto err_out;
	}
	npu_data->devfreq = devfreq;

	/* npufreq_usage: sysfs group for firmware-based usage tracking */
	ret = sysfs_create_group(&devfreq->dev.kobj, &npufreq_attr_group);
	if (ret)
		dev_warn(dev, "Failed to create npufreq_usage sysfs group\n");

	platform_set_drvdata(plat_dev, npu_data);

	return 0;

err_out:
	kfree(npu_data);
	return -ENODEV;
}

int xr_npu_profile_info_get(struct npu_profile_info *info)
{
	struct arm_smccc_1_2_regs para;
	struct arm_smccc_1_2_regs profile_res;

	if (info == NULL)
		return -EINVAL;

	para.a0 = FID_BL31_NPU_PROFILE_GET;
	arm_smccc_1_2_smc(&para, &profile_res);
	if (profile_res.a0) {
		pr_debug("get npu profile state fail\n");
		return -ECOMM;
	}

	info->npu_freq_khz = profile_res.a1;
	info->vdsp_freq_khz = profile_res.a2;
	info->logic_volt_mv = profile_res.a3;
	info->mem_volt_mv = profile_res.a4;
	pr_debug("core freq:%u, vdsp freq:%u, logic volt:%umv\n",
		 info->npu_freq_khz,
		 info->vdsp_freq_khz,
		 info->logic_volt_mv);

	return 0;
}
EXPORT_SYMBOL(xr_npu_profile_info_get);

static int _npu_freq_remove(struct platform_device *plat_dev)
{
	struct device *dev = &plat_dev->dev;
	struct npu_device_data *npu_data = NULL;

	dev_pm_opp_of_remove_table(dev);

	npu_data = platform_get_drvdata(plat_dev);
	if (npu_data == NULL)
		return -EINVAL;

	sysfs_remove_group(&npu_data->devfreq->dev.kobj, &npufreq_attr_group);

	devm_devfreq_remove_device(dev, npu_data->devfreq);
	platform_set_drvdata(plat_dev, NULL);
	vote_mng_put(dev, npu_data->npu_vote);
	kfree(npu_data);

	return 0;
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
static int npu_freq_remove(struct platform_device *plat_dev)
{
	return _npu_freq_remove(plat_dev);
}
#else
static void npu_freq_remove(struct platform_device *plat_dev)
{
	_npu_freq_remove(plat_dev);
}
#endif

static struct platform_driver g_npu_freq_driver = {
	.probe = npu_freq_probe,
	.remove = npu_freq_remove,
	.driver = {
		.name = "npu_freq",
		.owner = THIS_MODULE,
		.of_match_table = of_match_ptr(g_npu_freq_of_match),
	},
};
module_platform_driver(g_npu_freq_driver);

MODULE_SOFTDEP("pre: npu_freq_qos");
MODULE_AUTHOR("Hao Wang <wanghao69@xiaomi.com>");
MODULE_DESCRIPTION("XRing NPU Freq Driver");
MODULE_LICENSE("GPL v2");
