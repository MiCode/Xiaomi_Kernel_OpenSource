// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#include <linux/errno.h>
#include <linux/version.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/sched.h>
#include <linux/pm_opp.h>
#include <soc/xring/xr_gpufreq.h>
#include "xr_dynamic_governor.h"
#include <soc/xring/atf_shmem.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>
#include <dt-bindings/xring/common/clk/include/xring_o1/clk_resource.h>
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
#include <governor.h>
#else
#include <drivers/devfreq/governor.h>
#endif
#define CREATE_TRACE_POINTS
#include "gpufreq_trace.h"
#undef CREATE_TRACE_POINTS
#include <soc/xring/xr_gpuprofile.h>

#define XR_GPU_CORE_DEFAULT_NUM		16

#define XR_GPUFREQ_DEFAULT_GOVERNOR	"dynamic"
#define XR_GPUFREQ_DEFAULT_POLLING_MS	20U
#define MHZ				1000000U
#define XR_GPUFREQ_MAX_CORE_NUM         0xFFFF

#define DFX_GPU_PROF_OFFSET			128
#define DFX_GPU_PROF_SIZE			256
#define DFX_GPU_PROF_USAGE_OFFSET	256
#define DFX_GPU_PROF_USAGE_SIZE		512

DEFINE_MUTEX(xr_gpufreq_mutex);

#ifndef MAX
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#endif

static unsigned long top_vote_freq, top_linked_freq;

struct xr_gpufreq_vfreq {
	unsigned long vfreq; /* virtual freq */
	unsigned long rfreq; /* real freq */
	u32 core_num;
};

struct xr_gpufreq_boost_freq {
	unsigned long freq_hz;
	struct list_head boost_node;
};

static struct xr_gpufreq *g_gpufreq_data[XR_GPUFREQ_MAX];

static unsigned long xr_gpufreq_find_linkage_freq(struct xr_gpufreq *gpufreq_data, unsigned long freq)
{
	int i;
	u32 core_freq;

	if (!gpufreq_data)
		goto out;

	if (gpufreq_data->linked_freq_disable)
		goto out;

	if (!gpufreq_data->linked_table || gpufreq_data->linked_table_size == 0)
		goto out;

	core_freq = (u32)freq;
	for (i = 0; i < gpufreq_data->linked_table_size; i++) {
		if (core_freq <= gpufreq_data->linked_table[i].core_freq)
			return (unsigned long)gpufreq_data->linked_table[i].top_freq;
	}

out:
	return freq;
}

static void xr_gpufreq_find_real_freq(struct xr_gpufreq *gpufreq_data,
				     unsigned long vfreq,
				     unsigned long *rfreq,
				     u32 *core_num)
{
	int i;

	for (i = 0; i < gpufreq_data->vfreq_num; i++) {
		if (gpufreq_data->vfreq_table[i].vfreq >= vfreq) {
			*rfreq = gpufreq_data->vfreq_table[i].rfreq;
			*core_num = gpufreq_data->vfreq_table[i].core_num;
			return;
		}
	}

	*rfreq = vfreq;
	*core_num = XR_GPU_CORE_DEFAULT_NUM;
}

static unsigned long xr_gpufreq_smooth_freq(struct xr_gpufreq *gpufreq_data, unsigned long current_freq, unsigned long target_freq)
{
	int i;
	unsigned long min_real_freq;

	if (gpufreq_data->vfreq_table == NULL || gpufreq_data->vfreq_num == 0) {
		pr_err("vfreq table is NULL or no valid vfreq node\n");
		return target_freq;
	}

	min_real_freq = gpufreq_data->vfreq_table[gpufreq_data->vfreq_num - 1].rfreq;

	if (target_freq >= current_freq || target_freq >= min_real_freq)
		return target_freq;

	for (i = gpufreq_data->vfreq_num - 1; i > 0; i--) {
		if (current_freq == gpufreq_data->vfreq_table[i].vfreq)
			return gpufreq_data->vfreq_table[i - 1].vfreq;
	}

	if (current_freq > min_real_freq)
		return min_real_freq;

	return target_freq;
}

static int _xr_gpufreq_target(struct device *dev,
			      struct xr_gpufreq *gpufreq_data,
			      unsigned long *target_freq,
			      unsigned long *rfreq,
			      u32 flags)
{
	struct dev_pm_opp *opp;
	unsigned long nominal_freq;
	unsigned long real_freq;
	unsigned long old_freq, cur_linked_freq;
	struct xr_gpufreq_ops *ops;
	u32 core_num = XR_GPU_CORE_DEFAULT_NUM;
	bool vfreq_status = false;
	int ret = 0;

	nominal_freq = *target_freq;

	ops = gpufreq_data->dev_ops;
	if (ops && ops->get_vfreq_status)
#ifdef CONFIG_XRING_GPU_DEVFREQ_O1
		vfreq_status = ops->get_vfreq_status(ops->data);
#else
		vfreq_status = ops->get_vfreq_status(ops->data, gpufreq_data->id);
#endif
	if (!vfreq_status && nominal_freq <= gpufreq_data->max_vfreq)
		nominal_freq = gpufreq_data->max_vfreq + 1;

	opp = devfreq_recommended_opp(dev, &nominal_freq, 0);
	if (IS_ERR_OR_NULL(opp)) {
		dev_err(dev, "Failed to get opp (%d)\n", PTR_ERR_OR_ZERO(opp));
		return IS_ERR(opp) ? PTR_ERR(opp) : -ENODEV;
	}
	dev_pm_opp_put(opp);

	if (vfreq_status)
		nominal_freq = xr_gpufreq_smooth_freq(gpufreq_data, gpufreq_data->df->previous_freq, nominal_freq);
	trace_gpu_frequency(nominal_freq, gpufreq_data->id);

	real_freq = nominal_freq;

	/* Only update if there is a change of frequency */
	old_freq = gpufreq_data->df->previous_freq;
	if (old_freq == nominal_freq) {
		*target_freq = nominal_freq;
		if (vfreq_status)
			xr_gpufreq_find_real_freq(gpufreq_data, nominal_freq,
								rfreq, &core_num);
		else
			*rfreq = nominal_freq;

		goto linked_freq_handler;
	}

	if (vfreq_status) {
		if (ops && ops->update_coremask) {
			if (real_freq > gpufreq_data->max_vfreq) {
				ops->update_coremask(ops->data, XR_GPUFREQ_MAX_CORE_NUM);
			} else {
				xr_gpufreq_find_real_freq(gpufreq_data, nominal_freq,
								&real_freq, &core_num);
				ops->update_coremask(ops->data, core_num);
			}
		}
	}

	*rfreq = real_freq;
	if (gpufreq_data->id == XR_GPUFREQ_TOP)
		top_vote_freq = real_freq;

	ret = vote_mng_vote_dmd(gpufreq_data->vote, gpufreq_data->vote_ch[GPUFREQ_VOTE_CH], real_freq / MHZ);
	if (ret != 0) {
		dev_err(dev, "vote gpu freq fail: %d\n", ret);
		return ret;
	}

	*target_freq = nominal_freq;

linked_freq_handler:
	if (gpufreq_data->linked_vote) {
		cur_linked_freq = xr_gpufreq_find_linkage_freq(gpufreq_data, real_freq);
		if (top_linked_freq == cur_linked_freq)
			return 0;

		top_linked_freq = cur_linked_freq;
		ret = vote_mng_vote_dmd(gpufreq_data->linked_vote, gpufreq_data->vote_ch[GPUFREQ_LINK_CH], cur_linked_freq / MHZ);
		if (ret != 0) {
			dev_err(dev, "vote gpu linked freq fail: %d\n", ret);
			return ret;
		}
	}

	return 0;
}

static int xr_gpufreq_target(struct device *dev,
			     unsigned long *target_freq,
			     u32 flags)
{
	struct xr_gpufreq *gpufreq_data = dev_get_drvdata(dev);
	struct xr_gpufreq_ops *ops;
	unsigned long rfreq;
	int ret;

	if (IS_ERR_OR_NULL(gpufreq_data))
		return 0;

	ret = _xr_gpufreq_target(dev, gpufreq_data, target_freq, &rfreq, flags);
	if (ret != 0)
		return ret;

	mutex_lock(&xr_gpufreq_mutex);
	ops = gpufreq_data->dev_ops;
#ifdef CONFIG_XRING_GPU_DEVFREQ_O1
	if (ops)
		ops->notify_change(ops->data, rfreq, gpufreq_data->id);
#else
	if (ops)
		ops->notify_change(ops->data, MAX(top_vote_freq, top_linked_freq), rfreq);
#endif
	mutex_unlock(&xr_gpufreq_mutex);

	return 0;
}

static void xr_gpufreq_suspend(u32 id)
{
	if (id >= XR_GPUFREQ_MAX)
		return;

	if (g_gpufreq_data[id]) {
		devfreq_suspend_device(g_gpufreq_data[id]->df);

		if (g_gpufreq_data[id]->dp && g_gpufreq_data[id]->dp->frame_boost_en)
			g_gpufreq_data[id]->dp->suspend_ts = ktime_get_ns();
	}
}

static void gpufreq_get_resume_freq(u32 id, unsigned long *target_freq)
{
	u64 delta_ms;
	*target_freq = g_gpufreq_data[id]->df->previous_freq;

	if (!g_gpufreq_data[id]->dp)
		return;

	if (!g_gpufreq_data[id]->dp->frame_boost_en || !g_gpufreq_data[id]->dp->suspend_ts)
		return;

	delta_ms = KTIME_NS2MS(ktime_get_ns() - g_gpufreq_data[id]->dp->suspend_ts);
	if (delta_ms >= g_gpufreq_data[id]->dp->threshold_ts)
		*target_freq = g_gpufreq_data[id]->dp->frame_boost_freq;
}

static void xr_gpufreq_resume(u32 id)
{
	static bool interval_init;
	struct devfreq *df;
	unsigned long target_freq;
	unsigned int polling_ms = XR_GPUFREQ_DEFAULT_POLLING_MS;

	if (id >= XR_GPUFREQ_MAX)
		return;

#ifndef CONFIG_XRING_GPU_DEVFREQ_O1
	if (id == XR_GPUFREQ_TOP)
		return;
#endif

	if (g_gpufreq_data[id]) {
		df = g_gpufreq_data[id]->df;
		if (!interval_init) {
			devfreq_update_interval(df, &polling_ms);
			interval_init = true;
		}

		gpufreq_get_resume_freq(id, &target_freq);
		df->resume_freq = target_freq;
		devfreq_resume_device(df);
	}
}

static u64 xr_gpuinfo_get_volt(u32 id)
{
	(void)id;
	return 500;
}

static u64 xr_gpufreq_get_freq(u32 id)
{
	u64 freq_hz = 0;

	if (id >= XR_GPUFREQ_MAX)
		return freq_hz;

	mutex_lock(&xr_gpufreq_mutex);
	if (g_gpufreq_data[id])
		freq_hz = g_gpufreq_data[id]->df->previous_freq;
	mutex_unlock(&xr_gpufreq_mutex);

	return freq_hz;
}

static int xr_gpufreq_set_freq(u64 freq, u32 id)
{
	unsigned long rfreq;
	int ret = -ENODEV;
	unsigned long target_freq = freq;
	struct xr_gpufreq_ops *ops;

	if (id >= XR_GPUFREQ_MAX)
		return ret;

	mutex_lock(&xr_gpufreq_mutex);
	if (g_gpufreq_data[id]) {
		ret = _xr_gpufreq_target(g_gpufreq_data[id]->dev, g_gpufreq_data[id], &target_freq, &rfreq, 0);
		ops = g_gpufreq_data[id]->dev_ops;
#ifdef CONFIG_XRING_GPU_DEVFREQ_O1
		if (ops && ret == 0)
			ops->notify_change(ops->data, rfreq, id);
#else
		if (ops && ret == 0)
			ops->notify_change(ops->data, MAX(top_vote_freq, top_linked_freq), rfreq);
#endif
	}
	mutex_unlock(&xr_gpufreq_mutex);

	return ret;
}

int xr_gpufreq_ops_register(struct xr_gpufreq_ops *ops)
{
	uint32_t i;

	if (!ops) {
		pr_err("gpufreq register:ops is null\n");
		return -ENOMEM;
	}

	ops->gpufreq_suspend = xr_gpufreq_suspend;
	ops->gpufreq_resume = xr_gpufreq_resume;
	ops->gpufreq_get_freq = xr_gpufreq_get_freq;
	ops->gpufreq_set_freq = xr_gpufreq_set_freq;
	ops->gpuinfo_get_volt = xr_gpuinfo_get_volt;

	mutex_lock(&xr_gpufreq_mutex);

	for (i = 0; i < XR_GPUFREQ_MAX; i++) {
		if (g_gpufreq_data[i])
			g_gpufreq_data[i]->dev_ops = ops;
	}

	mutex_unlock(&xr_gpufreq_mutex);

	return 0;
}
EXPORT_SYMBOL(xr_gpufreq_ops_register);

void xr_gpufreq_ops_term(struct xr_gpufreq_ops *ops)
{
	uint32_t i;

	if (!ops) {
		pr_err("gpufreq term:ops is null\n");
		return;
	}

	ops->gpufreq_suspend = NULL;
	ops->gpufreq_resume = NULL;
	ops->gpufreq_get_freq = NULL;
	ops->gpufreq_set_freq = NULL;
	ops->gpuinfo_get_volt = NULL;

	mutex_lock(&xr_gpufreq_mutex);
	for (i = 0; i < XR_GPUFREQ_MAX; i++) {
		if (g_gpufreq_data[i]) {
			if (g_gpufreq_data[i]->dev_ops == ops)
				g_gpufreq_data[i]->dev_ops = NULL;
		}
	}
	mutex_unlock(&xr_gpufreq_mutex);
}
EXPORT_SYMBOL(xr_gpufreq_ops_term);

struct device *xr_get_gpufreq_device(void)
{
	return &(g_gpufreq_data[XR_GPUFREQ]->df->dev);
}
EXPORT_SYMBOL(xr_get_gpufreq_device);

static struct dynamic_gov_data g_devfreq_gov_data = {
	.cl_accel = 0,
	.vfreq_status = 0,
};

static int xr_gpufreq_get_dev_status(struct device *dev,
				     struct devfreq_dev_status *stat)
{
	struct xr_gpufreq *gpufreq_data = dev_get_drvdata(dev);
	struct xr_gpufreq_ops *ops;
	int ret = 0;
	u32 freq_mhz = 0;
	struct dynamic_gov_data *priv_data = &g_devfreq_gov_data;

	if (IS_ERR_OR_NULL(gpufreq_data))
		return 0;

	mutex_lock(&xr_gpufreq_mutex);
	ops = gpufreq_data->dev_ops;
	if (ops) {
		/* gpufreq_core uses top load to improve dvfs performance */
		stat->busy_time = ops->get_utilization(ops->data, XR_GPUFREQ);

		if (ops->get_cl_accel)
			priv_data->cl_accel = ops->get_cl_accel(ops->data, gpufreq_data->id);

		if (ops->get_vfreq_status)
#ifdef CONFIG_XRING_GPU_DEVFREQ_O1
			priv_data->vfreq_status = ops->get_vfreq_status(ops->data) > 0 ? 1 : 0;
#else
			priv_data->vfreq_status = ops->get_vfreq_status(ops->data, gpufreq_data->id) > 0 ? 1 : 0;
#endif
	} else {
		ret = -ENODEV;
	}
	mutex_unlock(&xr_gpufreq_mutex);

	if (ret != 0) {
		dev_err(dev, "get gpufreq utilization fail: %d\n", ret);
		return ret;
	}

	/* if vfreq status is enabled get previous frequency, otherwise get real frequency */
	if (priv_data->vfreq_status) {
		stat->current_frequency = gpufreq_data->df->previous_freq;
	} else {
		ret = vote_mng_mode2_get_dmd(gpufreq_data->vote, gpufreq_data->vote_ch[GPUFREQ_VOTE_CH], &freq_mhz);
		if (ret != 0) {
			dev_err(dev, "get gpufreq current fail: %d\n", ret);
			return ret;
		}
		stat->current_frequency = (unsigned long)freq_mhz * MHZ;
	}

	stat->total_time = 100;
	stat->private_data = (void *)priv_data;

	return 0;
}

static int xr_gpufreq_vfreq_node_create(struct device *dev,
				     struct device_node *np,
				     struct xr_gpufreq_vfreq *vfreq_node)
{
	u64 vfreq;
	u64 rfreq;
	u32 core_num;
	int ret;

	if (vfreq_node == NULL) {
		dev_err(dev, "vfreq_node is NULL\n");
		return -EINVAL;
	}

	ret = of_property_read_u64(np, "opp-hz", &vfreq);
	if (ret < 0) {
		dev_err(dev, "not found opp-hz\n");
		return ret;
	}

	ret = of_property_read_u64(np, "opp-hz-real", &rfreq);
	if (ret) {
		dev_err(dev, "not found opp-hz-real\n");
		return ret;
	}

	ret = of_property_read_u32(np, "opp-core-num", &core_num);
	if (ret) {
		dev_err(dev, "not found opp-core-num\n");
		return ret;
	}

	vfreq_node->vfreq = vfreq;
	vfreq_node->rfreq = rfreq;
	vfreq_node->core_num = core_num;

	return 0;
}

static void xr_gpufreq_vfreq_table_init(struct device *dev, struct xr_gpufreq *gpufreq_data)
{
	unsigned long max_vfreq = 0;
	unsigned long min_vfreq = ~0;
	struct device_node *child, *opp_v2_np;
	u32 vfreq_idx = 0;
	int opp_cnt, ret;

	opp_v2_np = dev_pm_opp_of_get_opp_desc_node(dev);
	if (!opp_v2_np)
		goto put_opp_node;

	opp_cnt = dev_pm_opp_get_opp_count(dev);
	if (opp_cnt <= 0)
		goto put_opp_node;

	gpufreq_data->vfreq_table = devm_kcalloc(dev, opp_cnt, sizeof(struct xr_gpufreq_vfreq), GFP_KERNEL);
	if (!gpufreq_data->vfreq_table)
		goto put_opp_node;

	for_each_available_child_of_node(opp_v2_np, child) {
		if (unlikely(vfreq_idx >= opp_cnt)) {
			dev_err(dev, "%s: err vfreq_idx\n", __func__);
			break;
		}

		if (!of_find_property(child, "opp-type", NULL))
			continue;

		ret = xr_gpufreq_vfreq_node_create(dev, child, &gpufreq_data->vfreq_table[vfreq_idx]);
		if (ret) {
			dev_err(dev, "%s: fail to init vfreq_node\n", __func__);
			continue;
		}

		if (gpufreq_data->vfreq_table[vfreq_idx].vfreq < min_vfreq)
			min_vfreq = gpufreq_data->vfreq_table[vfreq_idx].vfreq;

		if (gpufreq_data->vfreq_table[vfreq_idx].vfreq > max_vfreq)
			max_vfreq = gpufreq_data->vfreq_table[vfreq_idx].vfreq;

		vfreq_idx++;
	}

	if (vfreq_idx == 0) {
		dev_err(dev, "No valid vfreq nodes\n");
		devm_kfree(dev, gpufreq_data->vfreq_table);
		gpufreq_data->vfreq_table = NULL;
		gpufreq_data->vfreq_num = 0;
		goto put_opp_node;
	}

	gpufreq_data->min_vfreq = min_vfreq;
	gpufreq_data->max_vfreq = max_vfreq;
	gpufreq_data->vfreq_num = vfreq_idx;

	for (int i = 0; i < vfreq_idx; i++)
		dev_dbg(dev, "vfreq:%lu, rfreq:%lu, core_num:%d\n",
			gpufreq_data->vfreq_table[i].vfreq,
			gpufreq_data->vfreq_table[i].rfreq,
			gpufreq_data->vfreq_table[i].core_num);

put_opp_node:
	of_node_put(opp_v2_np);
}

static void xr_gpufreq_linked_table_init(struct device *dev, struct xr_gpufreq *gpufreq_data)
{
	int i, ret, count, table_size;
	struct device_node *np = dev->of_node;

	count = of_property_count_u32_elems(np, "gpufreq_linked_table");
	if (count < 0) {
		gpufreq_data->linked_table = NULL;
		gpufreq_data->linked_table_size = 0;
		return;
	}

	if (count % 2 != 0) {
		dev_err(dev, "err count: %d\n", count);
		return;
	}

	table_size = count / 2;

	gpufreq_data->linked_table = devm_kzalloc(dev, table_size * sizeof(struct gpufreq_linked_info), GFP_KERNEL);
	if (!gpufreq_data->linked_table)
		return;

	ret = of_property_read_u32_array(np, "gpufreq_linked_table",  (u32 *)gpufreq_data->linked_table, count);
	if (ret < 0) {
		dev_err(dev, "read gpufreq_link_table faild, ret = %d\n", ret);
		return;
	}

	for (i = 0; i < table_size; i++) {
		dev_dbg(dev, "core=%u Hz, top=%u Hz\n",
			gpufreq_data->linked_table[i].core_freq,
			gpufreq_data->linked_table[i].top_freq);
	}

	gpufreq_data->linked_table_size = table_size;
}

static void xr_gpufreq_boost_freq_table_init(struct device *dev, struct xr_gpufreq *gpufreq_data)
{
	int ret;
	u64 tmp;
	struct xr_gpufreq_boost_freq *boost_freq;
	struct device_node *child;
	struct devfreq *df = gpufreq_data->df;
	struct device_node *opp_v2_np = dev_pm_opp_of_get_opp_desc_node(dev);

	if (!df) {
		pr_err("boost freq table init after devfreq\n");
		return;
	}

	gpufreq_data->boost_freq_num = 0;
	INIT_LIST_HEAD(&gpufreq_data->boost_freq_table);
	for_each_available_child_of_node(opp_v2_np, child) {
		if (!of_property_read_bool(child, "turbo-mode"))
			continue;

		boost_freq = devm_kzalloc(dev, sizeof(struct xr_gpufreq_boost_freq), GFP_KERNEL);
		if (!boost_freq)
			continue;

		ret = of_property_read_u64(child, "opp-hz", &tmp);
		if (ret < 0)
			pr_err("bad opp-hz para\n");
		else
			boost_freq->freq_hz = tmp;

		list_add_tail(&boost_freq->boost_node, &gpufreq_data->boost_freq_table);

		ret = dev_pm_opp_disable(dev, boost_freq->freq_hz);
		if (ret < 0)
			pr_err("boost freq %lu disable fail\n", boost_freq->freq_hz);

		gpufreq_data->boost_freq_num++;
	}
	of_node_put(opp_v2_np);

	mutex_lock(&gpufreq_data->df->lock);
	df->max_state -= gpufreq_data->boost_freq_num;
	mutex_unlock(&gpufreq_data->df->lock);
}

struct devfreq_dev_profile xr_gpufreq_profile = {
	/* it would be abnormal to enable devfreq monitor during initialization */
	.polling_ms     = 0,
	.target         = xr_gpufreq_target,
	.get_dev_status = xr_gpufreq_get_dev_status,
	.is_cooling_device = true,
};

struct devfreq_dev_profile xr_gpufreq_top_profile = {
	.polling_ms     = 0,
	.target         = xr_gpufreq_target,
	.get_dev_status = NULL,
	.is_cooling_device = true,
};

static int xr_gpufreq_initial_freq(struct device *dev, struct xr_gpufreq *gpufreq_data)
{
	u32 freq_mhz = 0;
	struct dev_pm_opp *opp = NULL;
	unsigned long freq_hz = 0;
	int ret;

	ret = vote_mng_mode2_get_dmd(gpufreq_data->vote, gpufreq_data->vote_ch[GPUFREQ_VOTE_CH], &freq_mhz);
	if (ret != 0)
		dev_err(dev, "get gpufreq vote dme fail: %d\n", ret);
	else
		freq_hz = (unsigned long)freq_mhz * MHZ;

	opp = dev_pm_opp_find_freq_ceil(dev, &freq_hz);
	if (IS_ERR(opp)) {
		/* try to find an available frequency */
		freq_hz = 0;
		opp = dev_pm_opp_find_freq_ceil(dev, &freq_hz);
		if (IS_ERR(opp)) {
			dev_err(dev, "no available frequency exist\n");
			return -ENFILE;
		}
	}
	dev_pm_opp_put(opp);

	dev_info(dev, "initial frequency %lu\n", freq_hz);

	xr_gpufreq_profile.initial_freq = freq_hz;

	return 0;
}

/*
 * +---------------------------------------+ <--- [0]
 * |           gpu top freq info           | 128B
 * +---------------------------------------+ <--- [128]
 * |           gpu core freq info          | 128B
 * +---------------------------------------+ <--- [256]
 * |         gpu top freq usage info       | 256B
 * +---------------------------------------+ <--- [512]
 * |         gpu top freq usage info       | 256B
 * +---------------------------------------+ <--- [768]
 */
static ssize_t gpufreq_usage_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	int ret;
	uint32_t i;
	uint64_t opp_cnt;
	uint32_t *freq;
	uint64_t *usage;
	char *tmp_buf = NULL;
	u64 size = 0;
	uint32_t cnt = 0;
	uint64_t prof_num = 0;
	struct xr_gpufreq *gpufreq_data = dev_get_drvdata(dev);

	ret = get_atf_shm_size(&size);
	if (ret != 0) {
		cnt = snprintf(buf, PAGE_SIZE, "atf_shemem get size fail\n");
		return cnt;
	}

	size = size > PAGE_SIZE ? PAGE_SIZE : size;

	tmp_buf = kzalloc(size, GFP_KERNEL);
	if (tmp_buf == NULL) {
		cnt = snprintf(buf, PAGE_SIZE, "kmalloc for tmp_buf fail\n");
		return cnt;
	}

	ret = smc_shm_mode(FID_BL31_GPU_USAGE_GET, tmp_buf, size, TYPE_INOUT, 0);
	if (ret != 0) {
		cnt = snprintf(buf, PAGE_SIZE, "atf_shemem get usage fail\n");
		goto free_buf;
	}

	switch (gpufreq_data->id) {
	case XR_GPUFREQ_TOP:
		prof_num = ((unsigned int *)tmp_buf)[0];
		freq = (unsigned int *)tmp_buf + 1;
		usage = (uint64_t *)(tmp_buf + DFX_GPU_PROF_SIZE);
		break;
	case XR_GPUFREQ_CORE:
		prof_num = ((unsigned int *)(tmp_buf + DFX_GPU_PROF_OFFSET))[0];
		freq = (unsigned int *)(tmp_buf + DFX_GPU_PROF_OFFSET + sizeof(unsigned int));
		usage = (uint64_t *)(tmp_buf + DFX_GPU_PROF_SIZE + DFX_GPU_PROF_USAGE_OFFSET);
		break;
	default:
		break;
	}

	opp_cnt = dev_pm_opp_get_opp_count(dev->parent) - gpufreq_data->vfreq_num;
	prof_num = opp_cnt < prof_num ? opp_cnt : prof_num;
	for (i = 0; i < prof_num; ++i)
		cnt += snprintf(buf + cnt, PAGE_SIZE - cnt, "%u %llu\n", freq[i],
				usage[i] * 100 / LMS_TIMESTAMP_RATE);

free_buf:
	kfree(tmp_buf);
	return cnt;
}
static DEVICE_ATTR_RO(gpufreq_usage);

static ssize_t boost_frequencies_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct xr_gpufreq_boost_freq *boost_freq;
	uint32_t cnt = 0;
	struct xr_gpufreq *gpufreq_data = dev_get_drvdata(dev);

	list_for_each_entry(boost_freq, &gpufreq_data->boost_freq_table, boost_node)
		cnt += snprintf(buf + cnt, PAGE_SIZE - cnt, "%lu ", boost_freq->freq_hz);

	cnt += snprintf(buf + cnt, PAGE_SIZE - cnt, "\n");
	return cnt;
}
static DEVICE_ATTR_RO(boost_frequencies);

static ssize_t boost_enable_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct xr_gpufreq *gpufreq_data = dev_get_drvdata(dev);

	return sprintf(buf, "%lu\n", gpufreq_data->boost_enable);
}

static ssize_t boost_enable_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
	int ret;
	unsigned long enable;
	struct xr_gpufreq_boost_freq *boost_freq;
	struct devfreq *df = to_devfreq(dev);
	struct xr_gpufreq *gpufreq_data = dev_get_drvdata(dev);

	ret = kstrtoul(buf, 0, &enable);
	if (ret < 0)
		return ret;

	enable = enable > 0 ? 1 : 0;
	mutex_lock(&xr_gpufreq_mutex);
	if (enable == gpufreq_data->boost_enable) {
		mutex_unlock(&xr_gpufreq_mutex);
		return count;
	}

	gpufreq_data->boost_enable = enable;

	list_for_each_entry(boost_freq, &gpufreq_data->boost_freq_table, boost_node) {
		if (!gpufreq_data->boost_enable) {
			ret = dev_pm_opp_disable(dev->parent, boost_freq->freq_hz);
			if (ret < 0)
				pr_err("boost freq %lu disable fail\n", boost_freq->freq_hz);
		} else {
			ret = dev_pm_opp_enable(dev->parent, boost_freq->freq_hz);
			if (ret < 0)
				pr_err("boost freq %lu enable fail\n", boost_freq->freq_hz);
		}
	}
	mutex_unlock(&xr_gpufreq_mutex);

	mutex_lock(&gpufreq_data->df->lock);

	if (enable)
		df->max_state += gpufreq_data->boost_freq_num;
	else
		df->max_state -= gpufreq_data->boost_freq_num;

	ret = update_devfreq(df);
	mutex_unlock(&gpufreq_data->df->lock);
	if (ret < 0)
		pr_err("update boost freq fail\n");

	return count;
}
static DEVICE_ATTR_RW(boost_enable);

static ssize_t linked_freq_disable_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct xr_gpufreq *gpufreq_data = dev_get_drvdata(dev);

	return sprintf(buf, "%u\n", gpufreq_data->linked_freq_disable);
}

/* The node ensures that the top frequency = core frequency */
static ssize_t linked_freq_disable_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
	int ret;
	bool disable;
	unsigned long val;
	struct devfreq *df = to_devfreq(dev);
	struct xr_gpufreq *gpufreq_data = dev_get_drvdata(dev);

	if (!gpufreq_data)
		return -EINVAL;

	ret = kstrtoul(buf, 0, &val);
	if (ret < 0)
		return ret;

	disable = !!val;
	mutex_lock(&gpufreq_data->df->lock);

	if (disable == gpufreq_data->linked_freq_disable) {
		mutex_unlock(&gpufreq_data->df->lock);
		return count;
	}
	gpufreq_data->linked_freq_disable = disable;

	ret = update_devfreq(df);
	mutex_unlock(&gpufreq_data->df->lock);
	if (ret < 0)
		dev_err(dev, "update devfreq fail: %d\n", ret);

	return count;
}
static DEVICE_ATTR_RW(linked_freq_disable);

static struct attribute *gpufreq_attrs[] = {
	&(dev_attr_gpufreq_usage.attr),
	&(dev_attr_boost_enable.attr),
	&(dev_attr_boost_frequencies.attr),
	&(dev_attr_linked_freq_disable.attr),
	NULL
};

static struct attribute_group g_gpufreq_group = {
	.attrs = gpufreq_attrs,
};

/* simulate in case of gpu driver not ready */

static u32 sim_get_utilization(void *data, u32 id)
{
	return ktime_to_ms(ktime_get()) % 100;
}
#ifdef CONFIG_XRING_GPU_DEVFREQ_O1
static void sim_notify_change(void *data, u64 freq, u32 id)
{
}
#else
static void sim_notify_change(void *data, u64 top_freq, u64 core_freq)
{
}
#endif


static struct xr_gpufreq_ops sim_ops = {
	.get_utilization = sim_get_utilization,
	.notify_change = sim_notify_change,
};

static void xr_gpufreq_simulate(u32 id)
{
	xr_gpufreq_ops_register(&sim_ops);
}

static int xr_gpufreq_parse_dts_info(struct device *dev, struct xr_gpufreq *gpufreq_data)
{
	int ret, opp_count;
	u32 vote_ch[GPUFREQ_CH_NUM];
	u32 policy_buffer[3];

	ret = dev_pm_opp_of_add_table(dev);
	if (ret != 0) {
		dev_err(dev, "Failed get opp table\n");
		return ret;
	}

	opp_count = dev_pm_opp_get_opp_count(dev);
	if (opp_count <= 0) {
		dev_err(dev, "opp is null %d\n", opp_count);
		return -ENOMEM;
	}

	ret = of_property_read_u32(dev->of_node, "gpufreq-id", &(gpufreq_data->id));
	if (ret != 0 || gpufreq_data->id >= XR_GPUFREQ_MAX) {
		dev_err(dev, "Failed gpufreq id\n");
		return ret;
	}

	gpufreq_data->vote = vote_mng_get(dev, "gpufreq_vote");
	if (IS_ERR_OR_NULL(gpufreq_data->vote)) {
		dev_err(dev, "Failed get vote mng\n");
		return -ENOMEM;
	}

	gpufreq_data->linked_vote = vote_mng_get(dev, "gpufreq_linked_vote");
	if (IS_ERR_OR_NULL(gpufreq_data->linked_vote)) {
		dev_info(dev, "no link vote mng\n");
		gpufreq_data->linked_vote = NULL;
	}

	if (gpufreq_data->linked_vote)
		ret = of_property_read_u32_array(dev->of_node, "vote-mng-ch", vote_ch, 2);
	else
		ret = of_property_read_u32_array(dev->of_node, "vote-mng-ch", vote_ch, 1);

	if (ret) {
		dev_err(dev, "Failed to read vote-mng-ch , ret=%d\n", ret);
		return ret;
	}

	gpufreq_data->vote_ch[GPUFREQ_VOTE_CH] = vote_ch[GPUFREQ_VOTE_CH];
	if (gpufreq_data->linked_vote)
		gpufreq_data->vote_ch[GPUFREQ_LINK_CH] = vote_ch[GPUFREQ_LINK_CH];

	gpufreq_data->dp = devm_kzalloc(dev, sizeof(struct gpufreq_dvfs_policy), GFP_KERNEL);
	if (!gpufreq_data->dp)
		return 0;

	ret = of_property_read_u32_array(dev->of_node, "dvfs_policy", policy_buffer, 3);
	if (ret < 0) {
		gpufreq_data->dp = NULL;
		dev_info(dev, "no dvfs_policy\n");
		return 0;
	}

	gpufreq_data->dp->frame_boost_en = policy_buffer[0];
	gpufreq_data->dp->threshold_ts =  policy_buffer[1];
	gpufreq_data->dp->frame_boost_freq = policy_buffer[2];

	return 0;
}

static int xr_gpufreq_probe(struct platform_device *plat_dev)
{
	int ret;
	struct device *dev = &plat_dev->dev;
	struct xr_gpufreq *gpufreq_data;
	struct devfreq *df;
	struct devfreq_dev_profile *profile;
	const char *governor_name;

	gpufreq_data = devm_kzalloc(dev, sizeof(struct xr_gpufreq), GFP_KERNEL);
	if (IS_ERR_OR_NULL(gpufreq_data)) {
		dev_err(dev, "alloc gpufreq data failed\n");
		return -ENOMEM;
	}
	gpufreq_data->dev = dev;

	ret = xr_gpufreq_parse_dts_info(dev, gpufreq_data);
	if (ret != 0) {
		dev_err(dev, "failed to parse dts\n");
		goto err_out;
	}

	xr_gpufreq_vfreq_table_init(dev, gpufreq_data);

	xr_gpufreq_linked_table_init(dev, gpufreq_data);

	ret = xr_gpufreq_initial_freq(dev, gpufreq_data);
	if (ret != 0) {
		dev_err(dev, "failed to initial freq\n");
		goto err_out;
	}

#ifdef CONFIG_XRING_GPU_DEVFREQ_O1
	profile = &xr_gpufreq_profile;
	governor_name = XR_GPUFREQ_DEFAULT_GOVERNOR;
#else
	if (gpufreq_data->id == XR_GPUFREQ_TOP) {
		profile = &xr_gpufreq_top_profile;
		governor_name = DEVFREQ_GOV_USERSPACE;
	} else {
		profile = &xr_gpufreq_profile;
		governor_name = XR_GPUFREQ_DEFAULT_GOVERNOR;
	}
#endif

	df = devm_devfreq_add_device(dev,
				     profile,
				     governor_name,
				     NULL);
	if (IS_ERR(df)) {
		ret = PTR_ERR(df);
		dev_err(dev, "Fail to add devfreq device(%d)", ret);
		goto err_out;
	}
	gpufreq_data->df = df;

	xr_gpufreq_boost_freq_table_init(dev, gpufreq_data);

	mutex_lock(&xr_gpufreq_mutex);
	g_gpufreq_data[gpufreq_data->id] = gpufreq_data;
	mutex_unlock(&xr_gpufreq_mutex);

	dev_set_drvdata(&df->dev, gpufreq_data);
	platform_set_drvdata(plat_dev, gpufreq_data);

	ret = sysfs_create_group(&df->dev.kobj, &g_gpufreq_group);
	if (ret < 0)
		pr_err("gpufreq attrs create frail\n");

	xr_gpufreq_simulate(gpufreq_data->id);

	return 0;

err_out:
	vote_mng_put(dev, gpufreq_data->vote);

	if (gpufreq_data->linked_vote)
		vote_mng_put(dev, gpufreq_data->linked_vote);
	return ret;
}

static int __xr_gpufreq_remove(struct platform_device *plat_dev)
{
	struct device *dev = &plat_dev->dev;
	struct xr_gpufreq *gpufreq_data = NULL;

	gpufreq_data = platform_get_drvdata(plat_dev);
	if (!gpufreq_data)
		return -EINVAL;

	sysfs_remove_group(&gpufreq_data->df->dev.kobj, &g_gpufreq_group);

	mutex_lock(&xr_gpufreq_mutex);
	g_gpufreq_data[gpufreq_data->id] = NULL;
	mutex_unlock(&xr_gpufreq_mutex);

	vote_mng_put(dev, gpufreq_data->vote);

	if (gpufreq_data->linked_vote)
		vote_mng_put(dev, gpufreq_data->linked_vote);

	return 0;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0)
static int xr_gpufreq_remove(struct platform_device *plat_dev)
{
	return __xr_gpufreq_remove(plat_dev);
}
#else
static void xr_gpufreq_remove(struct platform_device *plat_dev)
{
	__xr_gpufreq_remove(plat_dev);
}
#endif

static const struct of_device_id g_xr_gpufreq_of_match[] = {
	{
		.compatible = "xring,gpufreq",
	},
	{},
};
MODULE_DEVICE_TABLE(of, g_xr_gpufreq_of_match);

static struct platform_driver g_xr_gpufreq_driver = {
	.probe = xr_gpufreq_probe,
	.remove = xr_gpufreq_remove,
	.driver = {
		.name = "xr_gpufreq",
		.owner = THIS_MODULE,
		.of_match_table = of_match_ptr(g_xr_gpufreq_of_match),
	},
};
module_platform_driver(g_xr_gpufreq_driver);

MODULE_DESCRIPTION("XRing GPU Devfreq Driver");
MODULE_LICENSE("GPL v2");
