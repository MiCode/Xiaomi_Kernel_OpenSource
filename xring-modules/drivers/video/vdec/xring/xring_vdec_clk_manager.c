// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#include <linux/slab.h>
#include <linux/ktime.h>
#include "xring/xring_vdec_clk_manager.h"
#include "xring/xring_vdec_log.h"
#include "common/hantrovcmd_priv.h"
#include "xring/xring_vdec_dev.h"
#include "xring/power_mgr/xring_vdec_power_base.h"
#include "plat/include/xring_vdec_platform_wrapper.h"
#include "xring/xring_vdec_trace.h"
#include "misight/xring_vdec_misight.h"

u32 runtime_cm_enable = 1;

static void xring_vdec_clk_mgr_destroy_owner_ht(struct xring_vdec_clk_mgr *cm);
static u32 xring_vdec_clk_mgr_update_owner_state(struct xring_vdec_clk_mgr *cm, u64 cur_time, bool *boost);
static int xring_vdec_clk_mgr_read_array(struct xring_vdec_clk_mgr *cm,
	struct device_node *vdec_node, char *name, u32 *out_array, u16 *count);

static int xring_vdec_clk_mgr_read_array(struct xring_vdec_clk_mgr *cm,
	struct device_node *vdec_node, char *name, u32 *out_array, u16 *count)
{
	int array_count = 0;
	int ret = 0;
	u32 array[XRING_VDEC_CLK_RATE_MAX_NUM];

	array_count = of_property_count_u32_elems(vdec_node, name);
	if (array_count <= 0 || array_count > XRING_VDEC_CLK_RATE_MAX_NUM) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "count is %d, invalid!\n", array_count);
		return -EINVAL;
	}

	ret = of_property_read_u32_array(vdec_node, name, array, array_count);
	if (ret) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "array node's read failed, %d\n", ret);
		return -EINVAL;
	}
	for (int i = 0; i < array_count; i++) {
		out_array[i] = array[i];
		xring_vdec_cm_klog(XRING_LOGLVL_INFO, "count(%d) %s[%d] = %u\n",
				array_count, name, i, out_array[i]);
	}
	if (count)
		*count = array_count;
	xring_vdec_cm_klog(XRING_LOGLVL_DEBUG, "read %s success, count %d\n", name, array_count);
	return 0;
}

static int xring_vdec_clk_mgr_pixel_init(struct device_node *vdec_node, struct xring_vdec_clk_mgr *cm)
{
	u32 array[XRING_VDEC_CLK_RATE_MAX_NUM];
	int ret = 0;

	ret = xring_vdec_clk_mgr_read_array(cm, vdec_node, "clk-rate", array, &cm->count);
	if (ret < 0) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "read clk-rate failed!\n");
		return ret;
	}
	for (int i = 0; i < cm->count; i++) {
		cm->clk_rate[i].rate = array[i];
		xring_vdec_cm_klog(XRING_LOGLVL_INFO, "count(%d) profile_%d = %u\n",
				cm->count, i, cm->clk_rate[i].rate);
	}

	ret = xring_vdec_clk_mgr_read_array(cm, vdec_node, "pixel-level", cm->pixel_level, NULL);
	if (ret < 0) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "read pixel-level failed!\n");
		return ret;
	}

	ret = xring_vdec_clk_mgr_read_array(cm, vdec_node, "sec-pixel-level", cm->sec_pixel_level, NULL);
	if (ret < 0) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "read sec-pixel-level failed!\n");
		return ret;
	}
	return ret;
}

static int xring_vdec_clk_mgr_bitrate_init(struct device_node *vdec_node, struct xring_vdec_clk_mgr *cm)
{
	int array_count = 0;
	int ret = 0;

	array_count = of_property_count_u32_elems(vdec_node, "bitrate");
	if (array_count <= 0 || array_count > DEC_FORMAT_MAX) {
		xring_vdec_cm_klog(XRING_LOGLVL_INFO, "count is %d invalid, not enable cm by bitrate\n", array_count);
		cm->max_bitrate[0] = 0;
		return 0;
	}

	ret = of_property_read_u32_array(vdec_node, "bitrate", cm->max_bitrate, array_count);
	if (ret) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "array node's read failed, %d\n", ret);
		return -EINVAL;
	}

	ret = of_property_read_u32_array(vdec_node, "sec-bitrate", cm->sec_max_bitrate, array_count);
	if (ret) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "array node's read failed, %d\n", ret);
		return -EINVAL;
	}
	return ret;
}

static struct xring_vdec_clk_mgr *xring_vdec_clk_mgr_init(void *__clk)
{
	struct device_node *vdec_node = NULL;
	struct clk *clk = (struct clk *)__clk;
	struct xring_vdec_clk_mgr *cm = NULL;
	int ret;

	if (!clk) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "clk is NULL, invalid para!\n");
		goto err;
	}

	cm = kzalloc(sizeof(struct xring_vdec_clk_mgr), GFP_KERNEL);
	if (!cm) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "xring_vdec_clk_mgr kzalloc failed!\n");
		goto err;
	}

	vdec_node = of_find_compatible_node(NULL, NULL, "xring,vpu-dec");
	if (!vdec_node) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "vdec_node is NULL, device name not found!\n");
		goto err;
	}

	if (xring_vdec_clk_mgr_pixel_init(vdec_node, cm)) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "xring_vdec_clk_mgr_pixel_init failed!\n");
		goto err;
	}

	if (xring_vdec_clk_mgr_bitrate_init(vdec_node, cm)) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "xring_vdec_clk_mgr_bitrate_init failed!\n");
		goto err;
	}

	spin_lock_init(&cm->spin_lock);
	hash_init(cm->owner_ht);

	cm->clk = clk;
	cm->user_clk_rate = 0;

	return cm;
err:
	kfree(cm);
	return NULL;
}

static int xring_vdec_clk_mgr_deinit(struct xring_vdec_clk_mgr *cm)
{
	if (!cm) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "clk_mgr is NULL, invalid para!\n");
		return -EINVAL;
	}

	xring_vdec_clk_mgr_destroy_owner_ht(cm);
	// cm->clk will free in xring_vdec_power_mgr_deinit
	kfree(cm);
	return 0;
}

static void vdec_clk_mgr_push(struct xring_vdec_clk_mgr *cm, u64 rate)
{
	for (int i = cm->count - 1; i >= 0; i--) {
		if (rate == cm->clk_rate[i].rate) {
			cm->clk_rate[i].ref_count++;
			return;
		}
	}
}

static void vdec_clk_mgr_pop(struct xring_vdec_clk_mgr *cm, u64 rate)
{
	for (int i = cm->count - 1; i >= 0; i--) {
		if (rate == cm->clk_rate[i].rate) {
			cm->clk_rate[i].ref_count--;
			return;
		}
	}
}

static void _vdec_clk_mgr_update(struct xring_vdec_clk_mgr *cm,
				u64 clk_rate, enum clk_mgr_update_mode mode)
{
	unsigned long flags = 0;

	if (!cm) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "clk_mgr is NULL!\n");
		return;
	}

	// Maintain the maximum frequency in cmdbuf of all work linked lists.
	spin_lock_irqsave(&cm->spin_lock, flags);
	if (mode == CLK_MGR_PUSH)
		vdec_clk_mgr_push(cm, clk_rate);
	else if (mode == CLK_MGR_POP)
		vdec_clk_mgr_pop(cm, clk_rate);
	spin_unlock_irqrestore(&cm->spin_lock, flags);

	xring_vdec_cm_klog(XRING_LOGLVL_DEBUG,
		"[runtime_freq] vdec_clk_mgr_update mode = %d, profile_3(%u), profile_2(%u), profile_1(%u), profile_0(%u)",
		mode,
		cm->clk_rate[XRING_VDEC_CLK_RATE_PROFILE_3].ref_count,
		cm->clk_rate[XRING_VDEC_CLK_RATE_PROFILE_2].ref_count,
		cm->clk_rate[XRING_VDEC_CLK_RATE_PROFILE_1].ref_count,
		cm->clk_rate[XRING_VDEC_CLK_RATE_PROFILE_0].ref_count);
}

static u64 vdec_clk_mgr_get_rate(struct xring_vdec_clk_mgr *cm)
{
	u64 desire_rate = 0;
	unsigned long flags = 0;
	int loglv = XRING_LOGLVL_DEBUG;

	spin_lock_irqsave(&cm->spin_lock, flags);
	// return max rate
	for (int i = cm->count - 1; i >= 0; i--) {
		if (cm->clk_rate[i].ref_count) {
			desire_rate = cm->clk_rate[i].rate;
			break;
		}
	}
	spin_unlock_irqrestore(&cm->spin_lock, flags);
	TRACE_VDEC_CLK(FTRACEMASK_CM, vdec_clk_get_rate, "[dec] clk manager get", desire_rate);
	if (unlikely(cm->print_clk))
		loglv = XRING_LOGLVL_WARNING;
	xring_vdec_cm_klog(loglv, "[runtime_freq] desire_rate = %llu", desire_rate);
	return desire_rate;
}

static void xring_vdec_clk_mgr_update(void *__vcmd_mgr, void *__obj, enum clk_mgr_update_mode mode)
{
	struct cmdbuf_obj *obj = (struct cmdbuf_obj *)__obj;
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)__vcmd_mgr;
	struct xring_vdec_dev *dec_dev = NULL;
	struct xring_vdec_clk_mgr *cm;

	if (!(runtime_cm_enable && obj->clk_rate))
		return;

	dec_dev = dev_get_drvdata(vcmd_mgr->dev);

	if (!dec_dev) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "dec_dev is NULL!\n");
		return;
	}

	cm = dec_dev->cm;

	if (!cm) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "xring_vdec_clk_mgr is NULL!\n");
		return;
	}
	_vdec_clk_mgr_update(cm, obj->clk_rate, mode);
}

static int xring_vdec_clk_rate_config_wrapper(void *__dev, void *__vcmd_mgr, void *__obj)
{
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)__vcmd_mgr;
	struct cmdbuf_obj *obj = (struct cmdbuf_obj *)__obj;
	struct xring_vdec_clk_mgr *cm = NULL;
	struct xring_vdec_power_mgr *pm = NULL;
	int ret = 0;
	struct xring_vdec_dev *dec_dev = NULL;
	struct hantrovcmd_dev *dev = (struct hantrovcmd_dev *)__dev;
	u64 desire_rate = 0;

	if (!runtime_cm_enable || !obj->clk_rate) {
		xring_vdec_cm_klog(XRING_LOGLVL_DEBUG,
					"runtime_cm disabled or cur cmdbuf do not need change clk rate!\n");
		return 0;
	}

	dec_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!dec_dev) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "dec_dev is NULL!\n");
		return -EINVAL;
	}

	pm = dec_dev->pm;
	if (!pm) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "xring_vdec_power_mgr is NULL!\n");
		return -EINVAL;
	}

	//set frequency
	cm = dec_dev->cm;
	if (!cm) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "xring_vdec_clk_mgr is NULL!\n");
		return -EINVAL;
	}

	desire_rate = vdec_clk_mgr_get_rate(cm);
	if (desire_rate) {
		xring_vdec_clk_rate_config(pm->clk_info, desire_rate);
#if IS_ENABLED(CONFIG_MIEV)
		xring_vdec_misight_append_rate(desire_rate);
#endif
	}
	return 0;
}

static void xring_vdec_clk_mgr_destroy_owner_ht(struct xring_vdec_clk_mgr *cm)
{
	struct xring_vdec_owner_data *data = NULL;
	struct hlist_node *tmp;
	int bkt;
	unsigned long flags;

	spin_lock_irqsave(&cm->spin_lock, flags);
	hash_for_each_safe(cm->owner_ht, bkt, tmp, data, node) {
		hash_del(&data->node);
		kfree(data);
	}
	spin_unlock_irqrestore(&cm->spin_lock, flags);
}

static struct xring_vdec_owner_data *xring_vdec_clk_mgr_find_data_by_owner(struct xring_vdec_clk_mgr *cm, void *owner)
{
	u64 key = (u64)hash_ptr(owner, 64);
	struct xring_vdec_owner_data *data = NULL;

	hash_for_each_possible(cm->owner_ht, data, node, key) {
		if (data->owner == owner)
			return data;
	}

	return NULL;
}

static void xring_vdec_clk_mgr_add_owner(struct xring_vdec_clk_mgr *cm, struct xring_vdec_owner_data *data)
{
	hash_add(cm->owner_ht, &data->node, data->key);
	if (data->freq.secure)
		cm->secure_count++;
}

static inline u32 vdec_clk_mgr_calculate_pixel(struct xring_vdec_owner_data *data)
{
	return data->freq.pixel_density.width * data->freq.pixel_density.height * data->freq.pixel_density.frame_rate;
}

static u32 vdec_clk_mgr_normalize_bitrate(struct xring_vdec_clk_mgr *cm, struct xring_vdec_owner_data *data)
{
	u32 normalized_bitrate = 0;
	u32 normalized_max_bitrate = cm->max_bitrate[0];

	//not parse bitrate from dts, or not set valid format
	if (!normalized_max_bitrate || data->freq.format == DEC_FORMAT_INVALID)
		return 0;

	switch (data->freq.format) {
	case DEC_FORMAT_H265:
	case DEC_FORMAT_H264:
	case DEC_FORMAT_AV1:
	case DEC_FORMAT_VP9:
	case DEC_FORMAT_H266:
		normalized_bitrate = data->freq.bitrate * normalized_max_bitrate / cm->max_bitrate[data->freq.format];
		break;
	case DEC_FORMAT_JPEG:
	case DEC_FORMAT_HEIF:
		normalized_bitrate = 0;
		break;
	default:
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "[runtime_freq] format %d invalid, disable bitrate adjust freq\n", data->freq.format);
		normalized_bitrate = 0;
	}
	xring_vdec_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] format %d normalize bitrate %d to %d\n", data->freq.format,
		data->freq.bitrate, normalized_bitrate);
	return normalized_bitrate;
}

static u32 xring_vdec_clk_mgr_cal_pixel_freq(struct xring_vdec_clk_mgr *cm, u32 total_pixel)
{
	u32 *pixel_level = NULL;
	int rate_index = -1;

	if (cm->secure_count > 0)
		pixel_level = cm->sec_pixel_level;
	else
		pixel_level = cm->pixel_level;

	for (int i = 0; i < cm->count; i++) {
		if (total_pixel <= pixel_level[i]) {
			rate_index = i;
			break;
		}
	}
	if (rate_index == -1)
		rate_index = cm->count - 1;

	if (cm->secure_count > 0 && rate_index != cm->count - 1) // DRM enhance freq by one step
		rate_index++;

	return cm->clk_rate[rate_index].rate;
}

static u32 xring_vdec_clk_mgr_cal_bitrate_freq(struct xring_vdec_clk_mgr *cm, u32 total_bitrate)
{
	u32 *max_bitrate_arr = NULL;
	int rate_index = -1;
	u32 bitrate_freq = 0;

	if (cm->secure_count > 0)
		max_bitrate_arr = cm->sec_max_bitrate;
	else
		max_bitrate_arr = cm->max_bitrate;

	bitrate_freq = cm->clk_rate[cm->count - 1].rate * (u64)total_bitrate / max_bitrate_arr[0];
	for (int i = 0; i < cm->count; i++) {
		if (bitrate_freq <= cm->clk_rate[i].rate) {
			rate_index = i;
			break;
		}
	}
	if (rate_index == -1)
		rate_index = cm->count - 1;

	return cm->clk_rate[rate_index].rate;
}

static void xring_vdec_clk_mgr_recal_freq(struct xring_vdec_clk_mgr *cm, bool pixel_changed, bool bitrate_changed)
{
	struct xring_vdec_owner_data *data = NULL;
	int bkt;
	u32 total_pixel = 0, total_bitrate = 0;

	if (!pixel_changed && !bitrate_changed)
		return;

	hash_for_each(cm->owner_ht, bkt, data, node) {
		if (data->idle)
			continue;
		total_pixel += data->calc_pixel;
		total_bitrate += data->normalized_bitrate;
	}

	if (pixel_changed) {
		cm->cur_pixel_freq = xring_vdec_clk_mgr_cal_pixel_freq(cm, total_pixel);
		xring_vdec_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] total_pixel %d, set rate %d\n",
			total_pixel, cm->cur_pixel_freq);
	}
	if (bitrate_changed) {
		cm->cur_bitrate_freq = xring_vdec_clk_mgr_cal_bitrate_freq(cm, total_bitrate);
		xring_vdec_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] total_bitrate %d, set rate %d\n",
			total_bitrate, cm->cur_bitrate_freq);
	}

	cm->cur_rate = cm->cur_pixel_freq > cm->cur_bitrate_freq ? cm->cur_pixel_freq : cm->cur_bitrate_freq;
	xring_vdec_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] cur_rate %d\n", cm->cur_rate);
}

static u32 xring_vdec_clk_mgr_update_owner_state(struct xring_vdec_clk_mgr *cm, u64 cur_time, bool *boost)
{
	struct xring_vdec_owner_data *data = NULL;
	int bkt;
	u32 changed = 0;

	hash_for_each(cm->owner_ht, bkt, data, node) {
		if (!data->idle) {
			if (cur_time - data->task_time > NSEC_PER_SEC) {
				data->idle = true;
				xring_vdec_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] set owner %p to idle\n", data->owner);
				changed++;
			} else {
				if (data->freq.boost_state)
					*boost = true;
			}
		}
	}

	return changed;
}

static u32 xring_vdec_clk_mgr_update_owner(void *__vcmd_mgr, void *owner, struct XRingDecFreq *dec_freq)
{
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)__vcmd_mgr;
	struct xring_vdec_dev *dec_dev = NULL;
	struct xring_vdec_clk_mgr *cm = NULL;
	struct xring_vdec_owner_data *data = NULL;
	bool new_inst = false, pixel_changed = false, bitrate_changed = false, boost = false;
	u32 cur_rate = 0;
	unsigned long flags;
	u64 cur_time = ktime_get_coarse_ns();

	if (!runtime_cm_enable) {
		xring_vdec_cm_klog(XRING_LOGLVL_DEBUG, "runtime_cm disabled\n");
		return 0;
	}

	dec_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!dec_dev) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "dec_dev is NULL!\n");
		return 0;
	}

	cm = dec_dev->cm;
	if (!cm) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "xring_vdec_clk_mgr is NULL!\n");
		return 0;
	}

	if (owner == NULL) {
		xring_vdec_cm_klog(XRING_LOGLVL_WARNING, "owner is NULL!\n");
		return 0;
	}

	spin_lock_irqsave(&cm->spin_lock, flags);
	data = xring_vdec_clk_mgr_find_data_by_owner(cm, owner);
	if (data == NULL) {
		spin_unlock_irqrestore(&cm->spin_lock, flags);
		data = kzalloc(sizeof(struct xring_vdec_owner_data), GFP_KERNEL);
		if (data == NULL) {
			xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "alloc owner data failed!\n");
			return 0;
		}
		data->owner = owner;
		data->key = (u64)hash_ptr(owner, 64);
		data->freq = *dec_freq;
		data->idle = false;
		data->task_time = cur_time;
		data->calc_pixel = vdec_clk_mgr_calculate_pixel(data);
		data->normalized_bitrate = vdec_clk_mgr_normalize_bitrate(cm, data);
		xring_vdec_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] add owner %p\n", data->owner);
		spin_lock_irqsave(&cm->spin_lock, flags);
		xring_vdec_clk_mgr_add_owner(cm, data);
		new_inst = true;
	}
	if (!new_inst) {
		if (memcmp(&data->freq.pixel_density, &dec_freq->pixel_density, sizeof(struct XRingDecPixelDensity)) != 0) {
			xring_vdec_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] owner %p pixel changed, %dx%d@%d to %dx%d@%d\n",
				data->owner, data->freq.pixel_density.width, data->freq.pixel_density.height, data->freq.pixel_density.frame_rate,
				dec_freq->pixel_density.width, dec_freq->pixel_density.height, dec_freq->pixel_density.frame_rate);
			data->freq.pixel_density = dec_freq->pixel_density;
			pixel_changed = true;
			data->calc_pixel = vdec_clk_mgr_calculate_pixel(data);
		}

		if (data->freq.bitrate != dec_freq->bitrate) {
			xring_vdec_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] owner %p bitrate changed, %d to %d",
				data->owner, data->freq.bitrate, dec_freq->bitrate);
			data->freq.bitrate = dec_freq->bitrate;
			bitrate_changed = true;
			data->normalized_bitrate = vdec_clk_mgr_normalize_bitrate(cm, data);
		}

		if (data->freq.boost_state != dec_freq->boost_state) {
			xring_vdec_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] owner %p boost cancel", data->owner);
			//boost state cancel, need to re-calculate all freq
			data->freq.boost_state = dec_freq->boost_state;
			new_inst = true;
		}

		if (data->idle) {
			data->idle = false;
			xring_vdec_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] set owner %p active\n", data->owner);
			new_inst = true;
		}
		data->task_time = cur_time;
	}

	u32 idle_changed = xring_vdec_clk_mgr_update_owner_state(cm, cur_time, &boost);

	if (boost) {
		cm->cur_rate = cm->clk_rate[cm->count - 1].rate;
		xring_vdec_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] cur boost use max freq %d\n", cur_rate);
	} else {
		if (new_inst || idle_changed > 0)
			xring_vdec_clk_mgr_recal_freq(cm, true, true);
		else
			xring_vdec_clk_mgr_recal_freq(cm, pixel_changed, bitrate_changed);
	}

	if (cm->user_clk_rate)
		cm->cur_rate = cm->user_clk_rate;

	cur_rate = cm->cur_rate;
	spin_unlock_irqrestore(&cm->spin_lock, flags);

	cur_rate = xring_vdec_clk_adjust_rate(dec_freq, cur_rate, cm->clk_rate[cm->count - 1].rate);
	xring_vdec_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] rate after adjust %d\n", cur_rate);
	return cur_rate;
}

static int xring_vdec_clk_mgr_remove_owner(void *__vcmd_mgr, void *owner)
{
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)__vcmd_mgr;
	struct xring_vdec_dev *dec_dev = NULL;
	struct xring_vdec_clk_mgr *cm = NULL;
	struct xring_vdec_owner_data *data = NULL;
	unsigned long flags;

	if (!runtime_cm_enable) {
		xring_vdec_cm_klog(XRING_LOGLVL_DEBUG, "runtime_cm disabled\n");
		return 0;
	}

	dec_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!dec_dev) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "dec_dev is NULL!\n");
		return -EINVAL;
	}

	cm = dec_dev->cm;
	if (!cm) {
		xring_vdec_cm_klog(XRING_LOGLVL_ERROR, "xring_vdec_clk_mgr is NULL!\n");
		return -EINVAL;
	}
	spin_lock_irqsave(&cm->spin_lock, flags);
	data = xring_vdec_clk_mgr_find_data_by_owner(cm, owner);
	if (data == NULL) {
		spin_unlock_irqrestore(&cm->spin_lock, flags);
		xring_vdec_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] not find owner %p\n", owner);
		return -EINVAL;
	}
	hash_del(&data->node);
	if (data->freq.secure)
		cm->secure_count--;
	xring_vdec_clk_mgr_recal_freq(cm, true, true);
	spin_unlock_irqrestore(&cm->spin_lock, flags);
	xring_vdec_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] remove owner %p\n", owner);
	kfree(data);
	return 0;
}

struct xring_vdec_clk_ops xring_vdec_clk_ops = {
	.name = "xring_vdec_clk_ops",
	.clk_mgr_init = xring_vdec_clk_mgr_init,
	.clk_mgr_deinit = xring_vdec_clk_mgr_deinit,
	.clk_mgr_update = xring_vdec_clk_mgr_update,
	.clk_rate_config = xring_vdec_clk_rate_config_wrapper,
	.clk_mgr_update_owner = xring_vdec_clk_mgr_update_owner,
	.clk_mgr_remove_owner = xring_vdec_clk_mgr_remove_owner,
};
