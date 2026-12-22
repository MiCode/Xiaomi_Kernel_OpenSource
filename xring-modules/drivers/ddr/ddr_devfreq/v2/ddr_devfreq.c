// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */
#include "ddr_devfreq/ddr_devfreq_internal.h"
#include <linux/module.h>
#include <linux/init.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/devfreq.h>
#include <linux/pm_opp.h>
#include <linux/pm_qos.h>
#include <linux/units.h>
#include <linux/version.h>
#include <drivers/devfreq/governor.h>
#include <soc/xring/vote_mng.h>
#include <soc/xring/ddr_devfreq.h>
#include <soc/xring/securelib/securec.h>
#include <ddr_spec_define.h>
#include <ddr_soc_define.h>
#include <ddr_dvfs_vote.h>
#include <xctrl_ddr_msg_define.h>
#include "ddr_pub_res_ops.h"

#define DDR_DEVFREQ_NAME			"ddr_devfreq"
#define FREQ_SHOW_MAX_LEN			100
#define VOTE_SHOW_MAX_LEN			100
#define CUR_MODE_SHOW_MAX_LEN			20
#define LOCK_MODE_SHOW_MAX_LEN			20
#define FREQ_BW_SHOW_MAX_LEN			100
#undef pr_fmt
#define pr_fmt(fmt)				DDR_DEVFREQ_NAME ": " fmt
#define DDR_DURATION_SEND_PACKET(freq, mode)	((mode) << 16 | (freq))
#define DDR_DURATION_END_FLAG			0xFFFFFFFF

struct ddr_devfreq_data {
	unsigned long min_freq;
	unsigned long max_freq;
	struct vote_mng *vote_mng;
	struct vote_mng *vote_mng_freq_duration;
	struct vote_mng *vote_mng_lock_mode;
	struct devfreq *devfreq;
	bool is_initialized;
};

static struct ddr_devfreq_data g_ddr_devfreq_data = {
	.min_freq = 0,
	.max_freq = PM_QOS_MAX_FREQUENCY_DEFAULT_VALUE,
	.vote_mng = NULL,
	.vote_mng_freq_duration = NULL,
	.vote_mng_lock_mode = NULL,
	.devfreq = NULL,
	.is_initialized = false,
};
static unsigned int g_ddr_type;
static const struct of_device_id g_ddr_devfreq_of_match[] = {
	{
		.compatible = "xring,ddr_devfreq",
	},
	{},
};
MODULE_DEVICE_TABLE(of, g_ddr_devfreq_of_match);

static unsigned int (*data_rate_to_bandwidth)(unsigned int data_rate_mbps);

static unsigned int data_rate_to_bandwidth_lp5(unsigned int data_rate_mbps)
{
	return ((data_rate_mbps) * 8 * 60 / 100);
}

static unsigned int data_rate_to_bandwidth_lp6(unsigned int data_rate_mbps)
{
	return ((data_rate_mbps) * 32 * 60 / 3 / 100);
}

static ssize_t ddr_vote_val_show(struct device *dev,
	__maybe_unused struct device_attribute *attr, char *buf)
{
	struct vote_mng *mng = NULL;
	int ch_num;
	unsigned int i, cnt;
	unsigned int dmd_val, max_val, min_val;
	unsigned int dmd_res, max_res, min_res;
	struct devfreq *devfreq = NULL;
	struct ddr_devfreq_data *ddr_devfreq_data = NULL;

	devfreq = to_devfreq(dev);
	if (devfreq == NULL) {
		dev_err(dev, "vote_val: devfreq null\n");
		return -EINVAL;
	}

	ddr_devfreq_data = devfreq->data;
	if (ddr_devfreq_data == NULL) {
		dev_err(dev, "vote_val: ddr_devfreq_data null\n");
		return -EINVAL;
	}

	cnt = 0;
	mng = ddr_devfreq_data->vote_mng;
	ch_num = vote_mng_mode2_get_ch_num(mng);
	if (ch_num < 0) {
		dev_err(dev, "vote_val: neg ch_num %d\n", ch_num);
		return cnt;
	}

	dmd_res = 0;
	min_res = 0;
	max_res = 0xFFFF;

	for (i = 0; i < ch_num; i++) {
		vote_mng_mode2_get_dmd(mng, i, &dmd_val);
		vote_mng_mode2_get_max(mng, i, &max_val);
		vote_mng_mode2_get_min(mng, i, &min_val);
		cnt += snprintf(buf + cnt, VOTE_SHOW_MAX_LEN,
			"ch %-3d min=%-5d dmd=%-5d max=%-5d\n",
			 i, min_val, dmd_val, max_val);
		dmd_res += dmd_val;
		max_res = max_res > max_val ? max_val : max_res;
		min_res = min_res > min_val ? min_res : min_val;
	}
	cnt += snprintf(buf + cnt, VOTE_SHOW_MAX_LEN,
			"result min=%-5d dmd=%-5d max=%-5d\n",
			 min_res, dmd_res, max_res);
	return cnt;
}
static DEVICE_ATTR_RO(ddr_vote_val);

static ssize_t lock_mode_show(__maybe_unused struct device *dev,
	__maybe_unused struct device_attribute *attr, char *buf)
{
	int cnt;
	unsigned int lock_mode = ddr_get_lock_mode();

	if (lock_mode == 1) {
		cnt = snprintf_s(buf, LOCK_MODE_SHOW_MAX_LEN, LOCK_MODE_SHOW_MAX_LEN,
			"%u:lock efficiency\n", lock_mode);
	} else if (lock_mode == 2) {
		cnt = snprintf_s(buf, LOCK_MODE_SHOW_MAX_LEN, LOCK_MODE_SHOW_MAX_LEN,
			"%u:lock normal\n", lock_mode);
	} else {
		cnt = snprintf_s(buf, LOCK_MODE_SHOW_MAX_LEN, LOCK_MODE_SHOW_MAX_LEN,
			"%u:unlock\n", lock_mode);
	}

	return cnt;
}

static ssize_t lock_mode_store(__maybe_unused struct device *dev,
	__maybe_unused struct device_attribute *attr, const char *buf, size_t count)
{
	int ret;
	unsigned int msg[VOTE_MNG_MSG_SIZE] = {0};
	struct devfreq *devfreq = NULL;
	struct ddr_devfreq_data *ddr_devfreq_data = NULL;

	devfreq = to_devfreq(dev);
	if (devfreq == NULL) {
		dev_err(dev, "lock_mode: devfreq null\n");
		return -EINVAL;
	}

	ddr_devfreq_data = devfreq->data;
	if (ddr_devfreq_data == NULL) {
		dev_err(dev, "lock_mode: ddr_devfreq_data null\n");
		return -EINVAL;
	}

	ret = sscanf_s(buf, "%u", &msg[0]);
	if (ret != 1 || msg[0] > 2) {
		dev_err(dev, "lock_mode=%u or cnt=%d is wrong\n", msg[0], ret);
		return -EINVAL;
	}

	ret = vote_mng_msg_send(ddr_devfreq_data->vote_mng_lock_mode, msg, VOTE_MNG_MSG_SIZE, VOTE_MNG_MSG_SYNC);
	if (ret < 0) {
		dev_err(dev, "lock_mode: vote mng send fail:%d!\n", ret);
		return ret;
	}

	return count;
}
static DEVICE_ATTR_RW(lock_mode);

#if IS_ENABLED(CONFIG_XRING_DDR_ENG)
static ssize_t temperature_vote_max_show(struct device *dev,
			  __maybe_unused struct device_attribute *attr,
			  char *buf)
{
	unsigned int vote_val;
	int ret, cnt;

	pr_info("[%s] Starting temperature vote max value retrieval\n",
		__func__);

	pr_debug("[%s] Test 1 - Normal scenario with valid parameter\n",
		 __func__);
	ret = ddr_get_temperature_vote_max(&vote_val);

	cnt = 0;

	if (ret < 0) {
		pr_err("[%s] Test FAILED - Unknown error from vote_mng_mode2_get_max, Error code: %d\n",
		       __func__, ret);
		return cnt += snprintf(buf + cnt, VOTE_SHOW_MAX_LEN,
				       "Error: %d\n", ret);
	}

	pr_info("[%s] Test 1 PASSED - Successfully retrieved temperature vote max value\n",
		__func__);
	pr_info("[%s] Temperature vote max value = %u\n", __func__, vote_val);

	pr_debug("[%s] Test 2 - Exception test with NULL parameter\n",
		 __func__);
	ret = ddr_get_temperature_vote_max(NULL);
	if (ret == -EINVAL)
		pr_info("[%s] Test 2 PASSED - Correctly handled NULL parameter, returned -EINVAL\n",
			__func__);
	else {
		pr_err("[%s] Test 2 FAILED - Expected -EINVAL for NULL parameter, got %d\n",
		       __func__, ret);
		return cnt += snprintf(buf + cnt, VOTE_SHOW_MAX_LEN,
				"NULL parameter test failed: %d\n", ret);
	}

	pr_info("[%s] All tests completed successfully\n", __func__);

	return cnt += snprintf(buf + cnt, VOTE_SHOW_MAX_LEN,
			"Temperature Vote Max Value: %u\n", vote_val);
}
static DEVICE_ATTR_RO(temperature_vote_max);

#if IS_ENABLED(CONFIG_XRING_DDR_GET_FREQ_TEST)
static ssize_t current_freq_hz_show(struct device *dev,
	__maybe_unused struct device_attribute *attr, char *buf)
{
	unsigned long freq_hz;
	int ret;

	ret = ddr_get_current_freq_hz(&freq_hz);
	if (ret) {
		dev_err(dev, "current_freq_hz: failed to get frequency: %d\n", ret);
		return ret;
	}

	return snprintf_s(buf, FREQ_SHOW_MAX_LEN, FREQ_SHOW_MAX_LEN, "%lu\n", freq_hz);
}
static DEVICE_ATTR_RO(current_freq_hz);
#endif

#endif

static bool is_ddr_freq_support_deff_mode(unsigned int freq)
{
	if (g_ddr_type == LPDDR5X || freq > 7500)
		return false;
	return true;
}

static ssize_t ddr_freq_duration_show(struct device *dev, __maybe_unused struct device_attribute *attr, char *buf)
{
	unsigned int freq_time[7] = {0};
	unsigned int freq_time_deff[7] = {0};
	unsigned int freq_msg[VOTE_MNG_MSG_SIZE] = {0};
	unsigned int *data_ptr[VOTE_MNG_MSG_SIZE] = {NULL};
	struct vote_mng *mng = NULL;
	struct devfreq *devfreq = NULL;
	struct ddr_devfreq_data *ddr_devfreq_data = NULL;
	unsigned long *freq_table = NULL;
	unsigned int freq_num, freq_idx, idx, send_num;
	int ret, cnt;

	devfreq = to_devfreq(dev);
	if (devfreq == NULL) {
		dev_err(dev, "freq_dur: devfreq null\n");
		return -EINVAL;
	}

	ddr_devfreq_data = devfreq->data;
	if (ddr_devfreq_data == NULL) {
		dev_err(dev, "freq_dur: ddr_devfreq_data null\n");
		return -EINVAL;
	}

	freq_table = devfreq->freq_table;
	if (freq_table == NULL) {
		dev_err(dev, "freq_dur: freq_table null\n");
		return -EINVAL;
	}

	mng = ddr_devfreq_data->vote_mng_freq_duration;
	if (mng == NULL) {
		dev_err(dev, "freq_dur: freq duration mng null\n");
		return -EINVAL;
	}

	freq_num = devfreq->max_state;
	if (freq_num > 7) {
		dev_err(dev, "freq_dur: freq_num err: %u\n", freq_num);
		return -EINVAL;
	}
	for (freq_idx = 0; freq_idx < freq_num;) {
		for (idx = 0; idx < VOTE_MNG_MSG_SIZE; idx++) {
			if (freq_idx >= freq_num) {
				freq_msg[idx] = DDR_DURATION_END_FLAG;
				break;
			}

			freq_msg[idx] = DDR_DURATION_SEND_PACKET(freq_idx, DDR_MODE_NORMAL);
			data_ptr[idx] = &freq_time[freq_idx];
			if (is_ddr_freq_support_deff_mode(freq_table[freq_idx] / HZ_PER_MHZ) &&
				((idx + 1) < VOTE_MNG_MSG_SIZE)) {
				freq_msg[idx + 1] = DDR_DURATION_SEND_PACKET(freq_idx, DDR_MODE_EFFICIENCY);
				data_ptr[idx + 1] = &freq_time_deff[freq_idx];
				idx = idx + 1;
			}
			freq_idx = freq_idx + 1;
		}
		send_num = idx;
		ret = vote_mng_msg_send(mng, freq_msg, VOTE_MNG_MSG_SIZE, VOTE_MNG_MSG_SYNC);
		if (ret < 0) {
			dev_err(dev, "freq_dur: freq %u send xctrl_ddr fail %d!\n", freq_idx, ret);
			return ret;
		}

		for (idx = 0; idx < send_num; idx++)
			*data_ptr[idx] = freq_msg[idx];
	}

	cnt = 0;
	for (freq_idx = 0; freq_idx < freq_num; freq_idx++) {
		cnt += snprintf_s(buf + cnt, FREQ_SHOW_MAX_LEN, FREQ_SHOW_MAX_LEN, "%lu\t%u\n",
			freq_table[freq_idx], freq_time[freq_idx]);
		if (is_ddr_freq_support_deff_mode(freq_table[freq_idx] / HZ_PER_MHZ)) {
			cnt += snprintf_s(buf + cnt, FREQ_SHOW_MAX_LEN, FREQ_SHOW_MAX_LEN, "%lu_deff\t%u\n",
				freq_table[freq_idx], freq_time_deff[freq_idx]);
		}
	}
	return cnt;
}
static DEVICE_ATTR_RO(ddr_freq_duration);

static ssize_t cur_mode_show(__maybe_unused struct device *dev, __maybe_unused struct device_attribute *attr, char *buf)
{
	int cnt;
	enum ddr_mode cur_mode = ddr_get_current_mode();

	if (cur_mode == DDR_MODE_EFFICIENCY)
		cnt = snprintf_s(buf, CUR_MODE_SHOW_MAX_LEN, CUR_MODE_SHOW_MAX_LEN, "efficiency\n");
	else
		cnt = snprintf_s(buf, CUR_MODE_SHOW_MAX_LEN, CUR_MODE_SHOW_MAX_LEN, "normal\n");

	return cnt;
}
static DEVICE_ATTR_RO(cur_mode);

static ssize_t ddr_freq_bandwidth_show(struct device *dev,
	__maybe_unused struct device_attribute *attr, char *buf)
{
	struct devfreq *devfreq = NULL;
	unsigned long *freq_table = NULL;
	unsigned int freq_num, freq_idx;
	unsigned int cnt = 0;
	unsigned long freq_mbps, bandwidth_mbps;

	devfreq = to_devfreq(dev);
	if (devfreq == NULL) {
		dev_err(dev, "freq_bw: devfreq null\n");
		return -EINVAL;
	}

	freq_table = devfreq->freq_table;
	if (freq_table == NULL) {
		dev_err(dev, "freq_bw: freq_table null\n");
		return -EINVAL;
	}

	if (data_rate_to_bandwidth == NULL) {
		dev_err(dev, "freq_bw: data_rate_to_bandwidth null\n");
		return -EINVAL;
	}

	freq_num = devfreq->max_state;
	if (freq_num == 0) {
		dev_err(dev, "freq_bw: no frequencies available\n");
		return -EINVAL;
	}

	for (freq_idx = 0; freq_idx < freq_num; freq_idx++) {
		freq_mbps = freq_table[freq_idx] / HZ_PER_MHZ;
		bandwidth_mbps = data_rate_to_bandwidth(freq_mbps);

		cnt += snprintf_s(buf + cnt, FREQ_BW_SHOW_MAX_LEN, FREQ_BW_SHOW_MAX_LEN,
			"%lu ", bandwidth_mbps);
	}

	if (cnt > 0 && buf[cnt - 1] == ' ')
		buf[cnt - 1] = '\n';

	return cnt;
}
static DEVICE_ATTR_RO(ddr_freq_bandwidth);

static struct attribute *g_ddr_devfreq_attrs[] = {
	&dev_attr_ddr_vote_val.attr,
	&dev_attr_lock_mode.attr,
#if IS_ENABLED(CONFIG_XRING_DDR_ENG)
	&dev_attr_temperature_vote_max.attr,
#if IS_ENABLED(CONFIG_XRING_DDR_GET_FREQ_TEST)
	&dev_attr_current_freq_hz.attr,
#endif
#endif
	&dev_attr_ddr_freq_duration.attr,
	&dev_attr_cur_mode.attr,
	&dev_attr_ddr_freq_bandwidth.attr,
	NULL,
};

static struct attribute_group g_ddr_devfreq_attr_group = {
	.attrs = g_ddr_devfreq_attrs,
};

static unsigned long calc_vote_value(unsigned long freq_bps)
{
	unsigned long freq_mbps = freq_bps / HZ_PER_MHZ;

	if (freq_mbps > 0xFFFF)
		freq_mbps = 0xFFFF;

	return freq_mbps;
}

static int ddr_devfreq_target(struct device *dev, unsigned long *freq, u32 flags)
{
	struct platform_device *platform_dev = container_of(dev, struct platform_device, dev);
	struct ddr_devfreq_data *ddr_devfreq_data = platform_get_drvdata(platform_dev);
	struct devfreq *ddr_devfreq = NULL;
	unsigned long min_freq, max_freq;
	struct dev_pm_opp *opp = NULL;

	if (ddr_devfreq_data == NULL) {
		dev_err(dev, "devfreq data invalid pointer\n");
		return -EINVAL;
	}

	if (!ddr_devfreq_data->is_initialized)
		return 0;

	ddr_devfreq = ddr_devfreq_data->devfreq;
	if (ddr_devfreq == NULL) {
		dev_err(dev, "devfreq invalid pointer\n");
		return -EINVAL;
	}

	devfreq_get_freq_range(ddr_devfreq, &min_freq, &max_freq);

	if (max_freq != ddr_devfreq_data->max_freq) {
		vote_mng_vote_max(ddr_devfreq_data->vote_mng,
			DDR_DVFS_HW_VOTE_KERNEL, calc_vote_value(max_freq));
		ddr_devfreq_data->max_freq = max_freq;
#if IS_ENABLED(CONFIG_XRING_DDR_ENG)
		dev_info(dev, "vote max %ldbps\n", max_freq);
#endif
	}

	if (min_freq != ddr_devfreq_data->min_freq) {
		vote_mng_vote_min(ddr_devfreq_data->vote_mng,
			DDR_DVFS_HW_VOTE_KERNEL, calc_vote_value(min_freq));
		ddr_devfreq_data->min_freq = min_freq;
#if IS_ENABLED(CONFIG_XRING_DDR_ENG)
		dev_info(dev, "vote min %ldbps\n", min_freq);
#endif
	}

	*freq = ddr_get_current_freq();
	opp = devfreq_recommended_opp(dev, freq, flags);
	if (IS_ERR(opp)) {
		dev_err(dev, "%s %d, failed to get opp\n", __func__, __LINE__);
		return PTR_ERR(opp);
	}
	dev_pm_opp_put(opp);

	return 0;
}

static int ddr_devfreq_get_dev_status(struct device *dev, struct devfreq_dev_status *stat)
{
	return 0;
}

static int ddr_devfreq_get_cur_freq(struct device *dev, unsigned long *freq)
{
	*freq = ddr_get_current_freq();
	return 0;
}

int ddr_get_cur_bandwidth(unsigned long *bandwidth_mbytes_ps)
{
	unsigned long freq_mbps;

	if (bandwidth_mbytes_ps == NULL) {
		pr_err("bandwidth_mbytes_ps is null\n");
		return -EFAULT;
	}

#ifdef CONFIG_DDR_SAMPLE_BACK
	*bandwidth_mbytes_ps = 0;
	return 0;
#endif

	if (!g_ddr_devfreq_data.is_initialized) {
		pr_err("ddr devfreq is not initialized\n");
		return -EFAULT;
	}

	freq_mbps = ddr_get_current_freq() / HZ_PER_MHZ;
	*bandwidth_mbytes_ps = data_rate_to_bandwidth(freq_mbps);
	if (ddr_get_current_mode() == DDR_MODE_EFFICIENCY)
		*bandwidth_mbytes_ps = *bandwidth_mbytes_ps / 2;

	return 0;
}
EXPORT_SYMBOL(ddr_get_cur_bandwidth);

int ddr_get_max_bandwidth(unsigned long *bandwidth_mbytes_ps)
{
	unsigned long freq_mbps;
	struct devfreq *devfreq = NULL;

	if (bandwidth_mbytes_ps == NULL) {
		pr_err("bandwidth_mbytes_ps is null\n");
		return -EFAULT;
	}

#ifdef CONFIG_DDR_SAMPLE_BACK
	*bandwidth_mbytes_ps = 0;
	return 0;
#endif

	if (!g_ddr_devfreq_data.is_initialized) {
		pr_err("ddr devfreq is not initialized\n");
		return -EFAULT;
	}

	devfreq = g_ddr_devfreq_data.devfreq;
	freq_mbps = devfreq->freq_table[devfreq->max_state - 1] / HZ_PER_MHZ;
	*bandwidth_mbytes_ps = data_rate_to_bandwidth(freq_mbps);

	return 0;
}
EXPORT_SYMBOL(ddr_get_max_bandwidth);

int ddr_get_current_freq_hz(unsigned long *freq_hz)
{
	if (freq_hz == NULL) {
		pr_err("freq_hz pointer is NULL\n");
		return -EINVAL;
	}
	if (!g_ddr_devfreq_data.is_initialized) {
		pr_err("ddr devfreq is not initialized\n");
		return -ENODEV;
	}

	*freq_hz = ddr_get_current_freq();
	return 0;
}
EXPORT_SYMBOL(ddr_get_current_freq_hz);

static struct devfreq_dev_profile g_ddr_devfreq_dev_profile = {
	.polling_ms = 0,
	.target = ddr_devfreq_target,
	.get_dev_status = ddr_devfreq_get_dev_status,
	.get_cur_freq = ddr_devfreq_get_cur_freq,
	.freq_table = NULL,
	.max_state = 0,
};

static int ddr_prepare_devfreq_data(struct platform_device *platform_dev,
	struct ddr_devfreq_data *ddr_devfreq_data)
{
	struct device *dev = &platform_dev->dev;
	struct devfreq *ddr_devfreq = NULL;
	struct device_node *dev_node = dev->of_node;
	int ret;

	if (dev_node == NULL) {
		dev_err(dev, "no device node\n");
		return -ENODEV;
	}

	ddr_devfreq_data->vote_mng = vote_mng_get(dev, "vote_mng_ddr_devfreq");
	if (IS_ERR_OR_NULL(ddr_devfreq_data->vote_mng)) {
		dev_err(dev, "get devfreq vote mng failed\n");
		return -ENOMEM;
	}

	ddr_devfreq_data->vote_mng_freq_duration = vote_mng_get(dev, "vote_mng_ddr_freq_duration");
	if (IS_ERR_OR_NULL(ddr_devfreq_data->vote_mng_freq_duration)) {
		dev_err(dev, "get freq_duration vote mng failed\n");
		ret = -ENOMEM;
		goto err_vote_mng_freq_duration;
	}

	ddr_devfreq_data->vote_mng_lock_mode = vote_mng_get(dev, "vote_mng_ddr_lock_mode");
	if (IS_ERR_OR_NULL(ddr_devfreq_data->vote_mng_lock_mode)) {
		dev_err(dev, "get lock_mode vote mng failed\n");
		ret = -ENOMEM;
		goto err_vote_mng_lock_mode;
	}

	if (dev_pm_opp_of_add_table(dev) != 0) {
		ddr_devfreq = NULL;
	} else {
		g_ddr_devfreq_dev_profile.initial_freq = ddr_get_current_freq();
		ddr_devfreq = devm_devfreq_add_device(dev,
			&g_ddr_devfreq_dev_profile, "powersave", (void *)ddr_devfreq_data);
	}
	if (IS_ERR_OR_NULL(ddr_devfreq)) {
		dev_err(dev, "Failed to add table or device\n");
		ret = -ENODEV;
		goto err_ddr_devfreq;
	}
	ddr_devfreq_data->devfreq = ddr_devfreq;
	ddr_devfreq_data->is_initialized = true;
	dev_info(dev, "Ready\n");
	return 0;
err_ddr_devfreq:
	vote_mng_put(dev, ddr_devfreq_data->vote_mng_lock_mode);
err_vote_mng_lock_mode:
	vote_mng_put(dev, ddr_devfreq_data->vote_mng_freq_duration);
err_vote_mng_freq_duration:
	vote_mng_put(dev, ddr_devfreq_data->vote_mng);
	return ret;
}

static int ddr_devfreq_probe(struct platform_device *platform_dev)
{
	struct ddr_devfreq_data *ddr_devfreq_data = &g_ddr_devfreq_data;
	struct device *dev = &platform_dev->dev;
	int ret;

	ret = ddr_pub_res_remap(dev);
	if (ret != 0) {
		dev_err(dev, "ioremap fail\n");
		return ret;
	}

	g_ddr_type = ddr_get_type();
	if (g_ddr_type == LPDDR6)
		data_rate_to_bandwidth = data_rate_to_bandwidth_lp6;
	else
		data_rate_to_bandwidth = data_rate_to_bandwidth_lp5;

	platform_set_drvdata(platform_dev, ddr_devfreq_data);
	ret = ddr_prepare_devfreq_data(platform_dev, ddr_devfreq_data);
	if (ret != 0) {
		dev_err(dev, "prepare data fail\n");
		platform_set_drvdata(platform_dev, NULL);
		return ret;
	}

	ret = sysfs_create_group(&ddr_devfreq_data->devfreq->dev.kobj, &g_ddr_devfreq_attr_group);
	if (ret != 0) {
		dev_err(dev, "failed to create sysfs group!\n");
		platform_set_drvdata(platform_dev, NULL);
		return ret;
	}

	ret = dev_pm_qos_update_request(&ddr_devfreq_data->devfreq->user_min_freq_req,
		PM_QOS_MAX_FREQUENCY_DEFAULT_VALUE);
	if (ret < 0)
		dev_err(dev, "init min fail\n");
	ret = dev_pm_qos_update_request(&ddr_devfreq_data->devfreq->user_max_freq_req,
		PM_QOS_MAX_FREQUENCY_DEFAULT_VALUE);
	if (ret < 0)
		dev_err(dev, "init max fail\n");
	return 0;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(6,12,0)
static int ddr_devfreq_remove(struct platform_device *platform_dev)
{
	struct ddr_devfreq_data *ddr_devfreq_data = NULL;
	struct device *dev = &platform_dev->dev;

	ddr_devfreq_data = platform_get_drvdata(platform_dev);
	if (ddr_devfreq_data == NULL)
		return -EINVAL;
	if (ddr_devfreq_data->devfreq == NULL)
		return -EINVAL;

	sysfs_remove_group(&ddr_devfreq_data->devfreq->dev.kobj, &g_ddr_devfreq_attr_group);
	vote_mng_put(dev, ddr_devfreq_data->vote_mng_lock_mode);
	vote_mng_put(dev, ddr_devfreq_data->vote_mng_freq_duration);
	vote_mng_put(dev, ddr_devfreq_data->vote_mng);
	devfreq_remove_device(ddr_devfreq_data->devfreq);
	platform_set_drvdata(platform_dev, NULL);
	ddr_devfreq_data->devfreq = NULL;
	ddr_devfreq_data->is_initialized = false;

	return 0;
}
#else
static void ddr_devfreq_remove(struct platform_device *platform_dev)
{
	struct ddr_devfreq_data *ddr_devfreq_data = NULL;
	struct device *dev = &platform_dev->dev;

	ddr_devfreq_data = platform_get_drvdata(platform_dev);
	if (ddr_devfreq_data == NULL) {
		dev_err(dev, "ddr_devfreq_data is NULL\n");
		return;
	}

	if (ddr_devfreq_data->devfreq == NULL) {
		dev_err(dev, "devfreq is NULL\n");
		return;
	}

	sysfs_remove_group(&ddr_devfreq_data->devfreq->dev.kobj, &g_ddr_devfreq_attr_group);
	vote_mng_put(dev, ddr_devfreq_data->vote_mng_lock_mode);
	vote_mng_put(dev, ddr_devfreq_data->vote_mng_freq_duration);
	vote_mng_put(dev, ddr_devfreq_data->vote_mng);
	devfreq_remove_device(ddr_devfreq_data->devfreq);
	platform_set_drvdata(platform_dev, NULL);
	ddr_devfreq_data->devfreq = NULL;
	ddr_devfreq_data->is_initialized = false;
}
#endif

static struct platform_driver g_ddr_devfreq_driver = {
	.probe = ddr_devfreq_probe,
	.remove = ddr_devfreq_remove,
	.driver = {
		.name = DDR_DEVFREQ_NAME,
		.owner = THIS_MODULE,
		.of_match_table = of_match_ptr(g_ddr_devfreq_of_match),
	},
};

int ddr_get_temperature_vote_max(unsigned int *vote_val)
{
	if (!vote_val) {
		pr_err("[%s] vote_val parameter is NULL\n", __func__);
		return -EINVAL;
	}

	if (!g_ddr_devfreq_data.is_initialized) {
		pr_err("[%s] DDR devfreq module not initialized\n", __func__);
		return -ENODEV;
	}

	if (!g_ddr_devfreq_data.vote_mng) {
		pr_err("[%s] vote manager not available\n", __func__);
		return -EFAULT;
	}

	int ret = vote_mng_mode2_get_max(g_ddr_devfreq_data.vote_mng,
					DDR_DVFS_HW_VOTE_TEMPERATURE, vote_val);

	if (ret < 0)
		pr_err("[%s] vote_mng_mode2_get_max failed with error %d\n", __func__, ret);

	return ret;
}
EXPORT_SYMBOL(ddr_get_temperature_vote_max);

int ddr_devfreq_init(void)
{
	return platform_driver_register(&g_ddr_devfreq_driver);
}

void ddr_devfreq_exit(void)
{
	platform_driver_unregister(&g_ddr_devfreq_driver);
}
