// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#include <linux/slab.h>
#include <linux/platform_device.h>
#include "xring/xring_venc_clk_manager.h"
#include "xring/xring_venc_log.h"
#include "xring/power_mgr/xring_venc_power_base.h"
#include "xring/xring_venc_dev.h"
#include "xring/xring_venc_trace.h"
#include "misight/xring_venc_misight.h"

u32 runtime_cm_enable = 1;

static void xring_venc_clk_mgr_destroy_owner_ht(struct xring_venc_clk_mgr *cm);
static u32 xring_venc_clk_mgr_update_owner_state(struct xring_venc_clk_mgr *cm, u64 cur_time);
static int xring_venc_clk_mgr_read_array(struct xring_venc_clk_mgr *cm,
	struct device_node *venc_node, char *name, u32 *out_array, u16 *count);

static int xring_venc_clk_mgr_read_array(struct xring_venc_clk_mgr *cm,
	struct device_node *venc_node, char *name, u32 *out_array, u16 *count)
{
	int array_count = 0;
	int ret = 0;
	u32 array[XRING_VENC_CLK_RATE_MAX_NUM];

	array_count = of_property_count_u32_elems(venc_node, name);
	if (array_count <= 0 || array_count > XRING_VENC_CLK_RATE_MAX_NUM) {
		xring_venc_cm_klog(XRING_LOGLVL_ERROR, "count is %d, invalid!\n", array_count);
		return -EINVAL;
	}

	ret = of_property_read_u32_array(venc_node, name, array, array_count);
	if (ret) {
		xring_venc_cm_klog(XRING_LOGLVL_ERROR, "array node's read failed, %d\n", ret);
		return -EINVAL;
	}
	for (int i = 0; i < array_count; i++) {
		out_array[i] = array[i];
		xring_venc_cm_klog(XRING_LOGLVL_INFO, "count(%d) %s[%d] = %u\n",
				array_count, name, i, out_array[i]);
	}
	if (count)
		*count = array_count;
	return 0;
}

static struct xring_venc_clk_mgr *xring_venc_clk_mgr_init(void *__clk)
{
	struct clk *clk = (struct clk *)__clk;
	struct xring_venc_clk_mgr *cm = NULL;
	struct device_node *venc_node = NULL;
	int ret;
	int rate_count = 0;
	u32 array[XRING_VENC_CLK_RATE_MAX_NUM];

	if (!clk) {
		xring_venc_cm_klog(XRING_LOGLVL_ERROR, "clk is NULL, invalid para!\n");
		goto err;
	}

	cm = kzalloc(sizeof(struct xring_venc_clk_mgr), GFP_KERNEL);
	if (!cm) {
		xring_venc_cm_klog(XRING_LOGLVL_ERROR, "xring_venc_clk_mgr kzalloc failed!\n");
		goto err;
	}

	venc_node = of_find_compatible_node(NULL, NULL, "xring,vpu-enc");
	if (!venc_node) {
		xring_venc_cm_klog(XRING_LOGLVL_ERROR, "venc_node is NULL, device name not found!\n");
		goto err;
	}

	ret = xring_venc_clk_mgr_read_array(cm, venc_node, "clk-rate", array, &cm->count);
	if (ret < 0) {
		xring_venc_cm_klog(XRING_LOGLVL_ERROR, "read clk-rate failed!\n");
		goto err;
	}
	for (int i = 0; i < cm->count; i++) {
		cm->clk_rate[i].rate = array[i];
		xring_venc_cm_klog(XRING_LOGLVL_INFO, "count(%d) profile_%d = %u\n",
				cm->count, i, cm->clk_rate[i].rate);
	}

	ret = xring_venc_clk_mgr_read_array(cm, venc_node, "pixel-level", cm->pixel_level, NULL);
	if (ret < 0) {
		xring_venc_cm_klog(XRING_LOGLVL_ERROR, "read pixel-level failed!\n");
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

static int xring_venc_clk_mgr_deinit(struct xring_venc_clk_mgr *cm)
{
	if (!cm) {
		xring_venc_cm_klog(XRING_LOGLVL_ERROR, "clk_mgr is NULL, invalid para!\n");
		return -EINVAL;
	}

	xring_venc_clk_mgr_destroy_owner_ht(cm);
	// cm->clk will free in hantroenc_power_mgr_deinit
	kfree(cm);
	return 0;
}

static void venc_clk_mgr_push(struct xring_venc_clk_mgr *cm, u64 rate)
{
	for (int i = cm->count - 1; i >= 0; i--) {
		if (rate == cm->clk_rate[i].rate) {
			cm->clk_rate[i].ref_count++;
			return;
		}
	}

}

static void venc_clk_mgr_pop(struct xring_venc_clk_mgr *cm, u64 rate)
{
	for (int i = cm->count - 1; i >= 0; i--) {
		if (rate == cm->clk_rate[i].rate) {
			cm->clk_rate[i].ref_count--;
			return;
		}
	}
}

static u64 venc_clk_mgr_get_rate(struct xring_venc_clk_mgr *cm)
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
	TRACE_VENC_CLK(FTRACEMASK_CM, venc_clk_get_rate, "[enc] clk manager get", desire_rate);

	if (unlikely(cm->print_clk))
		loglv = XRING_LOGLVL_WARNING;
	xring_venc_cm_klog(loglv, "[runtime_freq] desire_rate = %llu", desire_rate);
	return desire_rate;
}

static void venc_clk_mgr_update(struct xring_venc_clk_mgr *cm, u64 clk_rate, enum clk_mgr_update_mode mode)
{
	unsigned long flags = 0;

	spin_lock_irqsave(&cm->spin_lock, flags);
	if (mode == CLK_MGR_PUSH)
		venc_clk_mgr_push(cm, clk_rate);
	else if (mode == CLK_MGR_POP)
		venc_clk_mgr_pop(cm, clk_rate);
	spin_unlock_irqrestore(&cm->spin_lock, flags);

	xring_venc_cm_klog(XRING_LOGLVL_DEBUG,
		"[runtime_freq] mode = %d, profile_3(%u), profile_2(%u), profile_1(%u), profile_0(%u)",
		mode,
		cm->clk_rate[XRING_VENC_CLK_RATE_PROFILE_3].ref_count,
		cm->clk_rate[XRING_VENC_CLK_RATE_PROFILE_2].ref_count,
		cm->clk_rate[XRING_VENC_CLK_RATE_PROFILE_1].ref_count,
		cm->clk_rate[XRING_VENC_CLK_RATE_PROFILE_0].ref_count);
}

static void xring_venc_clk_mgr_update(
	void *dev, void *__obj, enum clk_mgr_update_mode mode)
{
	struct xring_venc_clk_mgr *cm = NULL;
	struct cmdbuf_obj *obj = (struct cmdbuf_obj *)__obj;
	struct xring_venc_dev *enc_dev = (struct xring_venc_dev *)dev;

	if (!enc_dev) {
		xring_venc_cm_klog(XRING_LOGLVL_ERROR, "enc_dev is NULL!\n");
		return;
	}

	if (runtime_cm_enable && obj->clk_rate) {
		cm = enc_dev->cm;
		if (!cm) {
			xring_venc_cm_klog(XRING_LOGLVL_ERROR, "xring_venc_clk_mgr is NULL!\n");
			return;
		}
		venc_clk_mgr_update(cm, obj->clk_rate, mode);
	}
}

static int xring_venc_clk_rate_config_wrapper(void *__obj, void *__dev)
{
	struct cmdbuf_obj *obj = (struct cmdbuf_obj *)__obj;
	unsigned long flags;
	struct hantrovcmd_dev *dev = (struct hantrovcmd_dev *)__dev;
	struct xring_venc_power_mgr *pm = NULL;
	struct xring_venc_clk_mgr *cm = NULL;
	struct xring_venc_dev *enc_dev = NULL;
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)dev->handler;
	u64 desire_rate = 0;

	if (!runtime_cm_enable || !obj->clk_rate) {
		xring_venc_cm_klog(XRING_LOGLVL_DEBUG,
					"runtime_cm disabled or cur cmdbuf do not need change clk rate!\n");
		return 0;
	}
	//set frequency
	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		xring_venc_cm_klog(XRING_LOGLVL_ERROR, "enc_dev is NULL!\n");
		return -EINVAL;
	}

	pm = enc_dev->pm;
	cm = enc_dev->cm;
	if (!cm || !pm) {
		xring_venc_cm_klog(XRING_LOGLVL_ERROR, "xring_venc_power_mgr or xring_venc_clk_mgr is NULL!\n");
		return -EINVAL;
	}

	desire_rate = venc_clk_mgr_get_rate(cm);
	if (desire_rate) {
		xring_venc_clk_rate_config(pm->clk_info, desire_rate);
#if IS_ENABLED(CONFIG_MIEV)
		xring_venc_misight_append_rate(desire_rate);
#endif
	}
	return 0;
}

static void xring_venc_clk_mgr_destroy_owner_ht(struct xring_venc_clk_mgr *cm)
{
	struct xring_venc_owner_data *data = NULL;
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

static struct xring_venc_owner_data *xring_venc_clk_mgr_find_data_by_owner(struct xring_venc_clk_mgr *cm, void *owner)
{
	u64 key = (u64)hash_ptr(owner, 64);
	struct xring_venc_owner_data *data = NULL;

	hash_for_each_possible(cm->owner_ht, data, node, key) {
		if (data->owner == owner)
			return data;
	}

	return NULL;
}

static void xring_venc_clk_mgr_add_owner(struct xring_venc_clk_mgr *cm, struct xring_venc_owner_data *data)
{
	hash_add(cm->owner_ht, &data->node, data->key);
}

static void xring_venc_clk_mgr_recal_rate(struct xring_venc_clk_mgr *cm)
{
	struct xring_venc_owner_data *data = NULL;
	u32 *pixel_level = NULL;
	int bkt;
	unsigned long flags;
	bool need_boost = false;
	u32 total_pixel = 0;
	int rate_index = -1;

	hash_for_each(cm->owner_ht, bkt, data, node) {
		if (data->idle)
			continue;
		if (data->freq.boost_state) {
			need_boost = true;
			xring_venc_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] owner %p need boost\n", data->owner);
			break;
		}
		if (data->freq.width == 0 || data->freq.height == 0 || data->freq.frame_rate == 0)
			continue;
		total_pixel += data->freq.width * data->freq.height * data->freq.frame_rate;
	}
	if (need_boost) {
		cm->cur_rate = cm->clk_rate[cm->count - 1].rate;
		xring_venc_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] set rate %d\n", cm->cur_rate);
		return;
	}
	pixel_level = cm->pixel_level;

	for (int i = 0; i < cm->count; i++) {
		if (total_pixel <= pixel_level[i]) {
			rate_index = i;
			break;
		}
	}
	if (rate_index == -1)
		rate_index = cm->count - 1;
	cm->cur_rate = cm->clk_rate[rate_index].rate;
	xring_venc_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] total_pixel %d, cur_rate %d\n", total_pixel, cm->cur_rate);
}

static u32 xring_venc_clk_mgr_update_owner_state(struct xring_venc_clk_mgr *cm, u64 cur_time)
{
	struct xring_venc_owner_data *data = NULL;
	int bkt;
	u32 changed = 0;

	hash_for_each(cm->owner_ht, bkt, data, node) {
		if (!data->idle && cur_time - data->task_time > NSEC_PER_SEC) {
			data->idle = true;
			xring_venc_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] set owner %p idle\n", data->owner);
			changed++;
		}
	}

	return changed;
}

static u32 xring_venc_clk_mgr_update_owner(void *__vcmd_mgr, void *owner, struct XRingEncFreq *enc_freq)
{
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)__vcmd_mgr;
	struct xring_venc_dev *enc_dev = NULL;
	struct xring_venc_clk_mgr *cm = NULL;
	struct xring_venc_owner_data *data = NULL;
	bool need_update_rate = false;
	u32 cur_rate = 0;
	unsigned long flags;
	u64 cur_time = ktime_get_coarse_ns();

	if (!runtime_cm_enable) {
		xring_venc_cm_klog(XRING_LOGLVL_DEBUG, "runtime_cm disabled\n");
		return 0;
	}

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		xring_venc_cm_klog(XRING_LOGLVL_ERROR, "enc_dev is NULL!\n");
		return 0;
	}

	cm = enc_dev->cm;
	if (!cm) {
		xring_venc_cm_klog(XRING_LOGLVL_ERROR, "xring_venc_clk_mgr is NULL!\n");
		return 0;
	}

	if (owner == NULL) {
		xring_venc_cm_klog(XRING_LOGLVL_WARNING, "[runtime_freq] owner is NULL\n");
		return 0;
	}

	spin_lock_irqsave(&cm->spin_lock, flags);
	data = xring_venc_clk_mgr_find_data_by_owner(cm, owner);
	if (data == NULL) {
		spin_unlock_irqrestore(&cm->spin_lock, flags);
		data = kzalloc(sizeof(struct xring_venc_owner_data), GFP_KERNEL);
		if (data == NULL) {
			xring_venc_cm_klog(XRING_LOGLVL_ERROR, "[runtime_freq] alloc owner data failed!\n");
			return 0;
		}
		data->owner = owner;
		data->key = (u64)hash_ptr(owner, 64);
		data->freq = *enc_freq;
		data->idle = false;
		data->task_time = cur_time;
		xring_venc_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] add owner %p\n", owner);
		spin_lock_irqsave(&cm->spin_lock, flags);
		hash_add(cm->owner_ht, &data->node, data->key);
		need_update_rate = true;
	}
	if (!need_update_rate) {
		if (memcmp(&data->freq, enc_freq, sizeof(struct XRingEncFreq)) != 0) {
			xring_venc_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] owner %p changed, %dx%d@%d, boost %d to %dx%d@%d, boost %d\n",
				data->owner, data->freq.width, data->freq.height, data->freq.frame_rate, data->freq.boost_state,
				enc_freq->width, enc_freq->height, enc_freq->frame_rate, enc_freq->boost_state);
			data->freq = *enc_freq;
			need_update_rate = true;
		}
		if (data->idle) {
			data->idle = false;
			need_update_rate = true;
			xring_venc_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] set owner %p active\n", owner);
		}
		data->task_time = cur_time;
	}

	u32 idle_changed = xring_venc_clk_mgr_update_owner_state(cm, cur_time);

	if (need_update_rate || idle_changed > 0)
		xring_venc_clk_mgr_recal_rate(cm);
	if (cm->user_clk_rate)
		cm->cur_rate = cm->user_clk_rate;

	cur_rate = cm->cur_rate;
	spin_unlock_irqrestore(&cm->spin_lock, flags);
	xring_venc_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] cur rate %d\n", cur_rate);
	return cur_rate;
}

static int xring_venc_clk_mgr_remove_owner(void *__vcmd_mgr, void *owner)
{
	vcmd_mgr_t *vcmd_mgr = (vcmd_mgr_t *)__vcmd_mgr;
	struct xring_venc_dev *enc_dev = NULL;
	struct xring_venc_clk_mgr *cm = NULL;
	struct xring_venc_owner_data *data = NULL;
	unsigned long flags;

	if (!runtime_cm_enable) {
		xring_venc_cm_klog(XRING_LOGLVL_DEBUG, "runtime_cm disabled\n");
		return 0;
	}

	enc_dev = dev_get_drvdata(vcmd_mgr->dev);
	if (!enc_dev) {
		xring_venc_cm_klog(XRING_LOGLVL_ERROR, "dec_dev is NULL!\n");
		return -EINVAL;
	}

	cm = enc_dev->cm;
	if (!cm) {
		xring_venc_cm_klog(XRING_LOGLVL_ERROR, "xring_venc_clk_mgr is NULL!\n");
		return -EINVAL;
	}
	spin_lock_irqsave(&cm->spin_lock, flags);
	data = xring_venc_clk_mgr_find_data_by_owner(cm, owner);
	if (data == NULL) {
		spin_unlock_irqrestore(&cm->spin_lock, flags);
		xring_venc_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] not find owner %p\n", owner);
		return -EINVAL;
	}
	hash_del(&data->node);
	xring_venc_clk_mgr_recal_rate(cm);
	spin_unlock_irqrestore(&cm->spin_lock, flags);
	kfree(data);
	xring_venc_cm_klog(XRING_LOGLVL_DEBUG, "[runtime_freq] remove owner %p\n", owner);
	return 0;
}

struct xring_venc_clk_ops xring_venc_clk_ops = {
	.name = "xring_venc_clk_ops",
	.clk_mgr_init = xring_venc_clk_mgr_init,
	.clk_mgr_deinit = xring_venc_clk_mgr_deinit,
	.clk_mgr_update = xring_venc_clk_mgr_update,
	.clk_rate_config = xring_venc_clk_rate_config_wrapper,
	.clk_mgr_update_owner = xring_venc_clk_mgr_update_owner,
	.clk_mgr_remove_owner = xring_venc_clk_mgr_remove_owner,
};
