// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */
#define pr_fmt(fmt) "[XRISP_DRV][%14s] %s(%d): " fmt, "sensor_ctrl", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "sensor_ctrl", __func__, __LINE__

#include <linux/gpio.h>
#include <linux/delay.h>
#include <linux/slab.h>
#include <linux/of_gpio.h>
#include <linux/pinctrl/consumer.h>
#include "xrisp_top.h"
#include "xrisp_sensor_dev.h"
#include "xrisp_cam_module_api.h"
#include "xrisp_debug.h"
#include "xrisp_csiphy_ctrl.h"
#include "xrisp_aoc_api.h"
#include "xrisp_io_mgr_api.h"
#include "xrisp_edr_common.h"
#include <dt-bindings/xring/platform-specific/isp_edr_interface.h>
#include "xrisp_cam_parklens.h"
#include "xrisp_log.h"

#include <soc/xring/xr_timestamp.h>
#include "cam_priv_led/xrisp_cam_privacy_led.h"
#include <soc/xring/sensorhub/app_router/shub_app_router.h>
#include <linux/regulator/consumer.h>

#define OIS_WAIT_MAX_TIME_MS (1000)

/**
 * xrisp_rgltr_notifier_cb - Regulator notifier callback for regulator reset
 * Uses standard kernel regulator notifier API.
 */
int xrisp_rgltr_notifier_cb(struct notifier_block *nb,
			     unsigned long event, void *data)
{
	if (event == REGULATOR_EVENT_FAIL) {
		struct cam_hw_info *hw_info = container_of(nb, struct cam_hw_info,
							    rgltr_callback_nb);
		struct cam_pm_dev *cam_pm = NULL;
		uint32_t log_info = EDR_RAMLOG | EDR_LOGCAT | EDR_KERNEL_KMSG | EDR_OFFLINELOG;
		int i;

		for (i = 0; i < CAM_SENSOR_NUM_MAX; i++) {
			cam_pm = xrisp_sensor_get_context(i);
			if (cam_pm && cam_pm->hw_info == hw_info)
				break;
		}

		if (!cam_pm || atomic_read(&cam_pm->power_info.power_record[0].power_cnt) == 0) {
			XRISP_PR_INFO("camera %d not powered on, skip edr report", i);
			return NOTIFY_OK;
		}

		XRISP_PR_ERROR("regulator reset detected on camera %d, notify recovery", cam_pm->id);
		edr_drv_submit_api(EDR_MCU, EDR_TIMEOUT_ERROR, log_info, 1, 1, 0);
	} else {
		XRISP_PR_INFO("regulator notifier event: 0x%lx", event);
	}
	return NOTIFY_OK;
}


int xrisp_notify_shub_ois_power_down(void)
{
	struct cam_pm_dev *cam_pm;
	int ret = 0;
	int i;

	for (i = 0; i < CAM_SENSOR_NUM_MAX; i++) {
		cam_pm = xrisp_sensor_get_context(i);
		if (!cam_pm)
			continue;

		reinit_completion(&cam_pm->power_info.ois.complete);
	}

	ret = app_router_notify_exit(1);
	if (ret > 0)
		XRISP_PR_INFO("notify shub success");
	else
		XRISP_PR_ERROR("notify shub fail");

	return ret;
}

void xrisp_sensor_ois_init(struct cam_pm_dev *cam_pm)
{
	if (!cam_pm)
		return;
	cam_pm->power_info.ois.wait = false;
	cam_pm->power_info.ois.sensor_id = cam_pm->id;
	init_completion(&cam_pm->power_info.ois.complete);
}

static void xrisp_sensor_ois_deinit(struct cam_pm_dev *cam_pm)
{
	if (!cam_pm)
		return;
	cam_pm->power_info.ois.wait = false;
	reinit_completion(&cam_pm->power_info.ois.complete);
}

static struct cam_power_ctrl_ois *xrisp_sensor_convert_ois(struct cam_power_ctrl_gpio *gpio_seq)
{
	struct cam_power_ctrl_info *power_info = NULL;

	if (IS_ERR_OR_NULL(gpio_seq))
		return NULL;

	power_info = container_of(gpio_seq, struct cam_power_ctrl_info, gpio_seq);
	if (IS_ERR_OR_NULL(power_info))
		return NULL;

	return &power_info->ois;
}

static int xrisp_sensor_ois_set_wait(struct cam_power_ctrl_ois *ois, bool need_wait)
{
	if (IS_ERR_OR_NULL(ois))
		return -EINVAL;

	ois->wait = need_wait;
	XRISP_PR_DEBUG("camid:%d set ois set wait=%d", ois->sensor_id, ois->wait);
	return 0;
}

static void xrisp_sensor_ois_wait(struct cam_power_ctrl_gpio *gpio_seq)
{
	struct cam_power_ctrl_ois *ois = xrisp_sensor_convert_ois(gpio_seq);
	unsigned long timeout;
	ktime_t ktime, timestamp;

	if (IS_ERR_OR_NULL(ois)) {
		XRISP_PR_ERROR("ois is null");
		return;
	}

	if (!ois->wait)
		return;

	ktime = ktime_get_boottime();
	timestamp = xr_timestamp_gettime();
	XRISP_PR_DEBUG("camid:%d ois wait start, boottime %llu, timestamp %llu", ois->sensor_id,
			   ktime, timestamp);

	timeout =
		wait_for_completion_timeout(&ois->complete, msecs_to_jiffies(OIS_WAIT_MAX_TIME_MS));
	ktime = ktime_get_boottime();
	timestamp = xr_timestamp_gettime();
	if (timeout) {

		XRISP_PR_DEBUG("camid:%d ois finish, wait %d ms, boottime %llu, timestamp %llu",
				  ois->sensor_id, OIS_WAIT_MAX_TIME_MS - jiffies_to_msecs(timeout),
				  ktime, timestamp);
	} else {
		XRISP_PR_ERROR("camid:%d ois timeout, boottime %llu, timestamp %llu",
				   ois->sensor_id, ktime, timestamp);
	}

	ois->wait = false;
	reinit_completion(&ois->complete);
}

int xrisp_sensor_ois_complete(uint32_t sensor_id)
{
	struct cam_pm_dev *cam_pm;

	cam_pm = xrisp_sensor_get_context(sensor_id);
	if (cam_pm == NULL) {
		XRISP_PR_ERROR("cam_pm is null");
		return -ENOMEM;
	}
	if (cam_pm->id != sensor_id) {
		XRISP_PR_ERROR("cam_pm id:%d mismatch sensor_id:%d!", cam_pm->id, sensor_id);
		return -EINVAL;
	}

	complete(&cam_pm->power_info.ois.complete);
	XRISP_PR_DEBUG("camid:%d ois complete", sensor_id);
	return 0;
}

static void xrisp_sensor_set_ap_ipc_pending(uint32_t cam_id, int val)
{
	struct cam_pm_dev *cam_pm;
	int shared_cam_id;

	cam_pm = xrisp_sensor_get_context(cam_id);
	if (cam_pm)
		atomic_set(&cam_pm->ap_ipc_pending, val);

	shared_cam_id = xrisp_aoc_get_shared_pos_sh_cam(cam_id);
	if (shared_cam_id >= 0) {
		cam_pm = xrisp_sensor_get_context(shared_cam_id);
		if (cam_pm)
			atomic_set(&cam_pm->ap_ipc_pending, val);
	}
}

static void xrisp_sensor_pm_mutex_lock(uint32_t cam_id)
{
	struct cam_pm_dev *cam_pm;
	struct cam_pm_dev *shared_cam_pm = NULL;
	int shared_cam_id;

	cam_pm = xrisp_sensor_get_context(cam_id);
	if (!cam_pm)
		return;

	shared_cam_id = xrisp_aoc_get_shared_pos_sh_cam(cam_id);
	if (shared_cam_id >= 0)
		shared_cam_pm = xrisp_sensor_get_context(shared_cam_id);

	/* Lock in ascending cam_id order to prevent ABBA deadlock */
	if (shared_cam_pm && shared_cam_id < cam_id) {
		mutex_lock(&shared_cam_pm->mlock);
		mutex_lock(&cam_pm->mlock);
	} else {
		mutex_lock(&cam_pm->mlock);
		if (shared_cam_pm)
			mutex_lock(&shared_cam_pm->mlock);
	}
}

static void xrisp_sensor_pm_mutex_unlock(uint32_t cam_id)
{
	struct cam_pm_dev *cam_pm;
	struct cam_pm_dev *shared_cam_pm = NULL;
	int shared_cam_id;

	cam_pm = xrisp_sensor_get_context(cam_id);
	if (!cam_pm)
		return;

	shared_cam_id = xrisp_aoc_get_shared_pos_sh_cam(cam_id);
	if (shared_cam_id >= 0)
		shared_cam_pm = xrisp_sensor_get_context(shared_cam_id);

	/* Unlock in descending cam_id order (reverse of lock) */
	if (shared_cam_pm && shared_cam_id < cam_id) {
		mutex_unlock(&cam_pm->mlock);
		mutex_unlock(&shared_cam_pm->mlock);
	} else {
		if (shared_cam_pm)
			mutex_unlock(&shared_cam_pm->mlock);
		mutex_unlock(&cam_pm->mlock);
	}
}

static int xrisp_sensor_request_gpio_table(struct device *dev,
					   struct cam_gpio_info *gpio_info,
					   uint32_t enable)
{
	int ret = 0;
	struct gpio *req_tbl;
	uint32_t req_size;
	uint32_t idx;
	int i;

	if (gpio_info == NULL || dev == NULL) {
		XRISP_PR_ERROR("gpio_info is NULL");
		return -ENOMEM;
	}
	req_tbl = gpio_info->gpio_req_tbl;
	if (req_tbl == NULL) {
		XRISP_PR_ERROR("req_tbl is NULL");
		return -ENOMEM;
	}

	req_size = gpio_info->gpio_req_tbl_size;
	if (!req_size) {
		XRISP_PR_ERROR("Invalid gpio request table size:%d.", req_size);
		return -EINVAL;
	}

	if (enable) {
		for (i = 0; i < req_size; i++) {
			idx = gpio_info->gpio_req_tbl_idx[i];
			if (xrisp_sensor_util_is_in_share_table(gpio_info,
				gpio_info->gpio_tbl[idx].gpio)) {
				ret = xrisp_io_mgr_pin_request(dev, gpio_info->gpio_tbl[idx].gpio);
				if (ret) {
					XRISP_PR_ERROR("share gpio:%d name:%s request failure.",
						gpio_info->gpio_tbl[idx].gpio,
						gpio_info->gpio_tbl[idx].label);
					break;
				}
			} else {
				ret = gpio_request_one(req_tbl[i].gpio,
					req_tbl[i].flags, req_tbl[i].label);
				if (ret) {
					XRISP_PR_ERROR("gpio request %d fail ret = %d.",
							req_tbl[i].gpio, ret);
					break;
				}
			}
		}
		if (ret) {
			for (--i; i >= 0; i--) {
				idx = gpio_info->gpio_req_tbl_idx[i];
				if (xrisp_sensor_util_is_in_share_table(gpio_info,
					gpio_info->gpio_tbl[idx].gpio)) {
					xrisp_io_mgr_pin_free(dev, gpio_info->gpio_tbl[idx].gpio);
				} else {
					gpio_free(req_tbl[i].gpio);
				}
			}

		}
	} else {
		for (i = 0; i < req_size; i++) {
			idx = gpio_info->gpio_req_tbl_idx[i];
			if (xrisp_sensor_util_is_in_share_table(gpio_info,
				gpio_info->gpio_tbl[idx].gpio)) {
				xrisp_io_mgr_pin_free(dev, gpio_info->gpio_tbl[idx].gpio);
			} else {
				gpio_free(req_tbl[i].gpio);
			}
		}
	}

	return ret;
}

static int xrisp_sensor_fill_vreg_params_one(struct cam_hw_info *hw_info, const char *name,
	struct cam_power_setting *power_setting)
{
	int i = 0;
	uint32_t num_vreg;

	if ((hw_info == NULL) || (name == NULL) || (power_setting == NULL)) {
		XRISP_PR_ERROR("Invalid params");
		return -ENOMEM;
	}

	num_vreg = hw_info->num_rgltr;
	if (num_vreg > CAM_MAX_REGULATOR) {
		XRISP_PR_ERROR("Invalid regulator number:%d.", num_vreg);
		return -EINVAL;
	}

	for (i = 0; i < num_vreg; i++) {
		if (!strcmp(hw_info->rgltr_nd_name[i], name)) {
			power_setting->seq_val = i;
			break;
		}
	}
	if (i == num_vreg)
		power_setting->seq_val = INVALID_VREG;
	return 0;
}

static int xrisp_sensor_fill_vreg_params(struct cam_hw_info *hw_info,
	struct cam_power_setting *power_settings,
	uint32_t power_setting_size)
{
	int ret = 0;
	int i, j;
	struct cam_seq_name regulator_tab[] = {
		{"cam_vdig", SENSOR_DVDD},
		{"cam_vana", SENSOR_AVDD},
		{"cam_bob1", SENSOR_BOB1},
		{"cam_vaf",  SENSOR_AF},
		{"cam_vois", SENSOR_OIS},
		{"cam_vio",  SENSOR_CAMIO},
		{"cam_bob2", SENSOR_BOB2},
		{"cam_apert", SENSOR_APERT},
	};

	if ((hw_info == NULL) || (power_settings == NULL)) {
		XRISP_PR_ERROR("Invalid params");
		return -ENOMEM;
	}

	for (i = 0; i < power_setting_size; i++) {
		if (power_settings[i].seq_type < SENSOR_DVDD ||
			power_settings[i].seq_type >= SENSOR_SEQ_TYPE_MAX) {
			XRISP_PR_ERROR("Invalid power seq type:%d.", power_settings[i].seq_type);
			return -EINVAL;
		}

		for (j = 0; j < ARRAY_SIZE(regulator_tab); j++) {
			if (power_settings[i].seq_type == regulator_tab[j].seq_type) {
				ret = xrisp_sensor_fill_vreg_params_one(hw_info,
					regulator_tab[j].name,
					&power_settings[i]);
				if (ret) {
					XRISP_PR_ERROR("fill:%s regulator seq val failed.",
						regulator_tab[j].name);
					return ret;
				}
				break;
			}
		}
	}

	return ret;
}

static int xrisp_sensor_gpio_set(struct cam_gpio_info *gpio_info,
				 struct cam_power_ctrl_gpio *gpio_seq,
				 enum xr_camera_power_seq_type seq_type,
				 uint32_t enable)
{
	int ret = 0;

	if (gpio_seq == NULL) {
		XRISP_PR_ERROR("gpio_seq is NULL");
		return -ENOMEM;
	}
	if (seq_type < SENSOR_DVDD || seq_type >= SENSOR_SEQ_TYPE_MAX) {
		XRISP_PR_ERROR("Invalid seq type:%d.", seq_type);
		return -EINVAL;
	}

	XRISP_PR_DEBUG("gpio_num:%d set begin,set:[%d],line:[%d]", gpio_seq->gpio_num[seq_type],
		       enable, __LINE__);
	if (gpio_seq->valid[seq_type] == 1) {
		if (xrisp_sensor_util_is_in_share_table(gpio_info, gpio_seq->gpio_num[seq_type]))
			xrisp_io_mgr_pin_set_value(gpio_seq->gpio_num[seq_type], enable);
		else
			gpio_set_value_cansleep(gpio_seq->gpio_num[seq_type], enable);
	}

	return ret;
}

int xrisp_sensor_core_power_down(struct cam_hw_info *hw_info,
	struct cam_power_ctrl_gpio *gpio_seq,
	uint32_t power_setting_count,
	struct cam_power_setting *power_settings,
	uint32_t force)
{
	int ret;
	struct cam_pinctrl_info  *pinctrl_info;
	struct cam_power_setting *power_setting;
	uint32_t m;
	int idx;
	int vreg_idx = -1;
	int power_down_result = 0;

	if ((hw_info == NULL) || (gpio_seq == NULL) || (power_settings == NULL)) {
		XRISP_PR_ERROR("Invalid params");
		return -ENOMEM;
	}

	if (!power_setting_count) {
		XRISP_PR_ERROR("Invalid power setting count:%d.", power_setting_count);
		return -EINVAL;
	}

	pinctrl_info = &hw_info->pinctrl_info;

	for (idx = 0; idx < power_setting_count; idx++) {
		int retry_count = 0;
		int power_setting_ret = 0;

		if (force)
			m = power_setting_count - 1 - idx;
		else
			m = idx;
		power_setting = &power_settings[m];

		XRISP_PR_DEBUG("powerdown idx:%d seq_type:%d seq_val:0x%x.", m,
			       power_setting->seq_type, power_setting->seq_val);

		// Retry loop for each power setting
		do {
			power_setting_ret = 0;
			switch (power_setting->seq_type) {
			case SENSOR_MCLK:
				/* soc supply clock */
				if (!gpio_seq->valid[SENSOR_MCLK]) {
					power_setting_ret = xrisp_sensor_util_clk_set(
						hw_info, "cam_mclk", 0, CAM_NORMAL_VOTE);
					if (power_setting_ret) {
						XRISP_PR_ERROR("cam mclk disable failed.");
						break;
					}
				/* oscillator supply clock */
				} else {
					power_setting_ret = xrisp_sensor_util_regulator_set_by_name(
						hw_info, "cam_vclk", 0);
					if (power_setting_ret == -ENODEV) {
						XRISP_PR_DEBUG("cam_vclk not found.");
						power_setting_ret = 0;
					} else if (power_setting_ret) {
						XRISP_PR_ERROR("cam_vclk disable failed.");
						break;
					}
					XRISP_PR_DEBUG("cam mclk set gpio begin.");
					power_setting_ret = xrisp_sensor_gpio_set(&hw_info->gpio_info,
								gpio_seq, SENSOR_MCLK, 0);
					if (power_setting_ret)
						XRISP_PR_ERROR("cam mclk set gpio failed.");
				}
				break;
			case SENSOR_DVDD:
			case SENSOR_AVDD:
			case SENSOR_BOB1:
			case SENSOR_AF:
			case SENSOR_OIS:
			case SENSOR_CAMIO:
			case SENSOR_BOB2:
			case SENSOR_APERT:

				if (power_setting->seq_type == SENSOR_OIS)
					xrisp_sensor_ois_wait(gpio_seq);
				if (!gpio_seq->valid[power_setting->seq_type]) {
					vreg_idx = power_setting->seq_val;
					if (vreg_idx == INVALID_VREG)
						break;
					if ((vreg_idx < 0) || (vreg_idx >= hw_info->num_rgltr)) {
						XRISP_PR_ERROR("invalid seq:%d val:%d",
							power_setting->seq_type,
							power_setting->seq_val);
						break;
					}

					power_setting_ret = xrisp_sensor_util_regulator_set(hw_info->rgltr[vreg_idx],
						hw_info->rgltr_name[vreg_idx],
						hw_info->rgltr_min_volt[vreg_idx],
						hw_info->rgltr_max_volt[vreg_idx],
						hw_info->rgltr_op_mode[vreg_idx],
						hw_info->rgltr_delay[vreg_idx],
						0);
					if (power_setting_ret) {
						XRISP_PR_ERROR("regulator:%d disable failed.",
							power_setting->seq_type);
						break;
					}
				} else {
					power_setting_ret = xrisp_sensor_gpio_set(&hw_info->gpio_info, gpio_seq,
						power_setting->seq_type, 0);
					if (power_setting_ret) {
						XRISP_PR_ERROR("regulator:%d disable failed by gpio",
							power_setting->seq_type);
						break;
					}
				}
				break;
			case SENSOR_RESET:
			case SENSOR_STANDBY:
			case SENSOR_CUSTOM_GPIO1:
			case SENSOR_CUSTOM_GPIO2:
				power_setting_ret = xrisp_sensor_gpio_set(&hw_info->gpio_info, gpio_seq,
					power_setting->seq_type, 0);
				if (power_setting_ret) {
					XRISP_PR_ERROR("gpio:%d set failed.",
						power_setting->seq_type);
					break;
				}
				break;
			case SENSOR_CLK_VDD:
				break;
			default:
				XRISP_PR_ERROR("invalid power seq type:%d.",
					power_setting->seq_type);
				break;
			}

			if (power_setting_ret) {
				retry_count++;
				if (retry_count <= hw_info->power_retry_times) {
					XRISP_PR_INFO("powerdown seq_type:%d retry %d/%d", power_setting->seq_type, retry_count, hw_info->power_retry_times);
					xrisp_sensor_util_msleep(power_setting->delay);
					xrisp_sensor_util_msleep(hw_info->power_retry_delay);
				}
			}
		} while (power_setting_ret && retry_count <= hw_info->power_retry_times);

		if (power_setting_ret)
			ret = power_setting_ret;

		xrisp_sensor_util_msleep(power_setting->delay);
	}
	if (idx != power_setting_count)
		power_down_result = -EINVAL;

	ret = xrisp_sensor_request_gpio_table(hw_info->dev, &hw_info->gpio_info, 0);
	if (ret) {
		power_down_result = -EINVAL;
		XRISP_PR_ERROR("free gpio failed.");
	}

	if (pinctrl_info->pinctrl_supported) {
		ret = pinctrl_select_state(pinctrl_info->pinctrl,
			pinctrl_info->gpio_state_suspend);
		if (ret) {
			power_down_result = -EINVAL;
			XRISP_PR_ERROR("set pin to suspend failed.");
		}
		// share pinctrl config to suspend
		if (hw_info->gpio_info.pin_share_tbl_size > 0) {
			ret = xrisp_sensor_util_share_pin_select_state(hw_info->dev,
							&hw_info->gpio_info, false);
			if (ret) {
				XRISP_PR_ERROR("Config share pinctrl to suspend failure.");
				power_down_result = ret;
			}
		}
	}

	XRISP_PR_DEBUG("sensor power down.\n");
	return power_down_result;
}

static int xrisp_sensor_core_power_up(struct cam_hw_info *hw_info,
	struct cam_power_ctrl_gpio *gpio_seq,
	uint32_t power_setting_count,
	struct cam_power_setting *power_settings)
{
	int ret;
	struct cam_pinctrl_info  *pinctrl_info;
	struct cam_power_setting *power_setting;
	int idx;
	int vreg_idx = -1;
	int need_power_down = 0;

	if ((hw_info == NULL) || (gpio_seq == NULL) || (power_settings == NULL)) {
		XRISP_PR_ERROR("Invalid params");
		return -ENOMEM;
	}

	if (!power_setting_count) {
		XRISP_PR_ERROR("Invalid power setting count:%d.", power_setting_count);
		return -EINVAL;
	}
	pinctrl_info = &hw_info->pinctrl_info;
	if (pinctrl_info->pinctrl_supported) {
		if (pinctrl_info->pinctrl == NULL) {
			XRISP_PR_ERROR("pinctrl_info->pinctrl is NULL");
			return -ENOMEM;
		}
		ret = pinctrl_select_state(pinctrl_info->pinctrl,
			pinctrl_info->gpio_state_active);
		if (ret) {
			XRISP_PR_ERROR("set pin to activeve failed.");
			return -EINVAL;
		}
		// share pinctrl config to active
		if (hw_info->gpio_info.pin_share_tbl_size > 0) {
			ret = xrisp_sensor_util_share_pin_select_state(hw_info->dev,
							&hw_info->gpio_info, true);
			if (ret) {
				XRISP_PR_ERROR("Config share pinctrl to active failure.");
				ret = pinctrl_select_state(pinctrl_info->pinctrl,
						pinctrl_info->gpio_state_suspend);
				if (ret)
					XRISP_PR_ERROR("set pin to suspend failed.");

				return ret;
			}
		}
	}

	ret = xrisp_sensor_request_gpio_table(hw_info->dev, &hw_info->gpio_info, 1);
	if (ret) {
		XRISP_PR_ERROR("request gpio failed.");
		goto pinctrl_suspend;
	}

	for (idx = 0; idx < power_setting_count && need_power_down == 0; idx++) {
		power_setting = &power_settings[idx];
		if (!power_setting) {
			XRISP_PR_ERROR("Invalid power setting.");
			need_power_down = 1;
			break;
		}

		XRISP_PR_DEBUG("powerup idx:%d seq_type:%d seq_val:0x%x.",
			idx, power_setting->seq_type, power_setting->seq_val);
		switch (power_setting->seq_type) {
		case SENSOR_MCLK:
			/* soc supply clock */
			if (!gpio_seq->valid[SENSOR_MCLK]) {
				ret = xrisp_sensor_util_clk_set(hw_info,
					"cam_mclk", 1, CAM_NORMAL_VOTE);
				if (ret) {
					XRISP_PR_ERROR("cam mclk enable failed.");
					need_power_down = 1;
					break;
				}
				XRISP_PR_DEBUG("cam mclk xrisp_sensor_util_clk_set, line:[%d].", __LINE__);
			/* oscillator supply clock */
			} else {
				ret = xrisp_sensor_util_regulator_set_by_name(hw_info,
					"cam_vclk", 1);
				if (ret) {
					if (ret == -ENODEV) {
						XRISP_PR_DEBUG("cam_vclk not found.");
					} else {
						XRISP_PR_ERROR("cam_vclk enable failed.");
						need_power_down = 1;
						break;
					}
				}

				XRISP_PR_DEBUG("cam mclk set gpio begin, line:[%d].", __LINE__);
				ret = xrisp_sensor_gpio_set(&hw_info->gpio_info,
							     gpio_seq, SENSOR_MCLK, 1);
				if (ret) {
					XRISP_PR_ERROR("cam mclk set gpio failed.");
					xrisp_sensor_util_regulator_set_by_name(hw_info,
						"cam_vclk", 0);
					need_power_down = 1;
					break;
				}
			}
			break;
		case SENSOR_DVDD:
		case SENSOR_AVDD:
		case SENSOR_BOB1:
		case SENSOR_AF:
		case SENSOR_OIS:
		case SENSOR_CAMIO:
		case SENSOR_BOB2:
		case SENSOR_APERT:
			if (!gpio_seq->valid[power_setting->seq_type]) {
				vreg_idx = power_setting->seq_val;
				if (vreg_idx == INVALID_VREG)
					break;
				if ((vreg_idx < 0) || (vreg_idx >= hw_info->num_rgltr)) {
					XRISP_PR_ERROR("Invalid seq:%d val:%d",
						power_setting->seq_type,
						power_setting->seq_val);
					need_power_down = 1;
					break;
				}

				ret = xrisp_sensor_util_regulator_set(hw_info->rgltr[vreg_idx],
					hw_info->rgltr_name[vreg_idx],
					hw_info->rgltr_min_volt[vreg_idx],
					hw_info->rgltr_max_volt[vreg_idx],
					hw_info->rgltr_op_mode[vreg_idx],
					hw_info->rgltr_delay[vreg_idx],
					1);
				if (ret) {
					XRISP_PR_ERROR("regulator:%d enable failed.",
						power_setting->seq_type);
					need_power_down = 1;
					break;
				}
			} else {
				ret = xrisp_sensor_gpio_set(&hw_info->gpio_info, gpio_seq,
					power_setting->seq_type, 1);
				if (ret) {
					XRISP_PR_ERROR("regulator:%d enable failed by gpio.",
						power_setting->seq_type);
					need_power_down = 1;
					break;
				}
			}
			break;
		case SENSOR_RESET:
		case SENSOR_STANDBY:
		case SENSOR_CUSTOM_GPIO1:
		case SENSOR_CUSTOM_GPIO2:
			XRISP_PR_DEBUG("gpio:%d set begin,line:[%d].", power_setting->seq_type,
				       __LINE__);
			ret = xrisp_sensor_gpio_set(&hw_info->gpio_info, gpio_seq,
				power_setting->seq_type, 1);
			if (ret) {
				XRISP_PR_ERROR("gpio:%d set failed.",
					power_setting->seq_type);
				need_power_down = 1;
				break;
			}
			break;
		case SENSOR_CLK_VDD:
			break;
		default:
			XRISP_PR_ERROR("Invalid power seq type:%d.", power_setting->seq_type);
			need_power_down = 1;
			break;
		}

		xrisp_sensor_util_msleep(power_setting->delay);
	}

	if (need_power_down == 0) {
		XRISP_PR_DEBUG("sensor core power up success.\n");
		return 0;
	}

	for (idx = idx - 2; idx >= 0; idx--) {
		int retry_count = 0;
		int power_setting_ret = 0;

		power_setting = &power_settings[idx];

		XRISP_PR_INFO("power_setting free resource idx:%d seq_type:%d seq_val:0x%x.",
			idx, power_setting->seq_type, power_setting->seq_val);

		// Retry loop for each power setting
		do {
			power_setting_ret = 0;
			switch (power_setting->seq_type) {
			case SENSOR_MCLK:
				/* soc supply clock */
				if (!gpio_seq->valid[SENSOR_MCLK]) {
					power_setting_ret = xrisp_sensor_util_clk_set(
						hw_info, "cam_mclk", 0, CAM_NORMAL_VOTE);
					if (power_setting_ret) {
						XRISP_PR_ERROR("cam mclk disable failed.");
						break;
					}
				/* oscillator supply clock */
				} else {
					power_setting_ret = xrisp_sensor_util_regulator_set_by_name(
						hw_info, "cam_vclk", 0);
					if (power_setting_ret == -ENODEV) {
						XRISP_PR_DEBUG("cam_vclk not found.");
						power_setting_ret = 0;
					} else if (power_setting_ret) {
						XRISP_PR_ERROR("cam_vclk disable failed.");
						break;
					}
					power_setting_ret = xrisp_sensor_gpio_set(&hw_info->gpio_info,
								gpio_seq, SENSOR_MCLK, 0);
					if (power_setting_ret)
						XRISP_PR_ERROR("cam mclk set gpio failed.");
				}
				break;
			case SENSOR_DVDD:
			case SENSOR_AVDD:
			case SENSOR_BOB1:
			case SENSOR_AF:
			case SENSOR_OIS:
			case SENSOR_CAMIO:
			case SENSOR_BOB2:
			case SENSOR_APERT:
				if (power_setting->seq_type == SENSOR_OIS)
					xrisp_sensor_ois_wait(gpio_seq);
				if (!gpio_seq->valid[power_setting->seq_type]) {
					vreg_idx = power_setting->seq_val;
					if (vreg_idx == INVALID_VREG)
						break;
					if ((vreg_idx < 0) || (vreg_idx >= hw_info->num_rgltr)) {
						XRISP_PR_ERROR("free resource invalid seq:%d val:%d",
							power_setting->seq_type,
							power_setting->seq_val);
						break;
					}

					power_setting_ret = xrisp_sensor_util_regulator_set(hw_info->rgltr[vreg_idx],
						hw_info->rgltr_name[vreg_idx],
						hw_info->rgltr_min_volt[vreg_idx],
						hw_info->rgltr_max_volt[vreg_idx],
						hw_info->rgltr_op_mode[vreg_idx],
						hw_info->rgltr_delay[vreg_idx],
						0);
					if (power_setting_ret) {
						XRISP_PR_ERROR("free resource regulator:%d disable failed.",
							power_setting->seq_type);
						break;
					}
				} else {
					power_setting_ret = xrisp_sensor_gpio_set(&hw_info->gpio_info, gpio_seq,
						power_setting->seq_type, 0);
					if (power_setting_ret) {
						XRISP_PR_ERROR("free resource regulator:%d disable failed by gpio",
							power_setting->seq_type);
						break;
					}
				}
				break;
			case SENSOR_RESET:
			case SENSOR_STANDBY:
			case SENSOR_CUSTOM_GPIO1:
			case SENSOR_CUSTOM_GPIO2:
				power_setting_ret = xrisp_sensor_gpio_set(&hw_info->gpio_info, gpio_seq,
					power_setting->seq_type, 0);
				if (power_setting_ret) {
					XRISP_PR_ERROR("free resource gpio:%d set failed.",
						power_setting->seq_type);
					break;
				}
				break;
			case SENSOR_CLK_VDD:
				break;
			default:
				XRISP_PR_ERROR("free resource invalid power seq type:%d.",
					power_setting->seq_type);
				break;
			}

			if (power_setting_ret) {
				retry_count++;
				if (retry_count <= hw_info->power_retry_times) {
					XRISP_PR_INFO("powerdown seq_type:%d retry %d/%d",
						power_setting->seq_type, retry_count, hw_info->power_retry_times);
					xrisp_sensor_util_msleep(power_setting->delay);
					xrisp_sensor_util_msleep(hw_info->power_retry_delay);
				}
			}
		} while (power_setting_ret && retry_count <= hw_info->power_retry_times);

		if (power_setting_ret)
			ret = power_setting_ret;

		xrisp_sensor_util_msleep(power_setting->delay);
	}

	xrisp_sensor_request_gpio_table(hw_info->dev, &hw_info->gpio_info, 0);

pinctrl_suspend:
	if (pinctrl_info->pinctrl_supported) {
		// share pinctrl config to suspend
		if (hw_info->gpio_info.pin_share_tbl_size > 0) {
			ret = xrisp_sensor_util_share_pin_select_state(hw_info->dev,
							&hw_info->gpio_info, false);
			if (ret)
				XRISP_PR_ERROR("Config share pinctrl to suspend failure.");
		}
		if (pinctrl_select_state(pinctrl_info->pinctrl, pinctrl_info->gpio_state_suspend))
			XRISP_PR_ERROR("pinctrl suspend failed.");
	}

	return -EINVAL;
}

static int xrisp_sensor_power_down_impl(struct xrisp_sensor_power_ctrl *ctrl,
	enum cam_power_type type)
{
	int ret;
	struct cam_pm_dev *cam_pm;
	struct cam_hw_info *hw_info;
	struct cam_power_ctrl_gpio   *gpio_seq;
	struct cam_power_ctrl_record *power_record;
	struct cam_power_setting *power_settings;
	int idx;

	if (ctrl == NULL) {
		XRISP_PR_ERROR("ctrl is NULL");
		return -ENOMEM;
	}
	if (ctrl->sensor_id >= CAM_SENSOR_NUM_MAX) {
		XRISP_PR_ERROR("sensor_id:%d out of range failed!", ctrl->sensor_id);
		return -EINVAL;
	}

	if (!ctrl->count) {
		XRISP_PR_ERROR("Invalid power setting!");
		return -EINVAL;
	}

	if ((type < POWER_TYPE_SENSOR) || (type >= POWER_TYPE_MAX)) {
		XRISP_PR_ERROR("Invalid power type:%d!", type);
		return -EINVAL;
	}

	cam_pm = xrisp_sensor_get_context(ctrl->sensor_id);
	if ((cam_pm == NULL) || (cam_pm->hw_info == NULL)) {
		XRISP_PR_ERROR("cam_pm or hw_info are NULL, sensor_id:%d", ctrl->sensor_id);
		return -ENOMEM;
	}
	if (cam_pm->id != ctrl->sensor_id) {
		XRISP_PR_ERROR("cam pm id:%d mismatch sensor_id:%d!", cam_pm->id, ctrl->sensor_id);
		return -EINVAL;
	}
	hw_info = cam_pm->hw_info;

	gpio_seq = &cam_pm->power_info.gpio_seq;
	power_record = &cam_pm->power_info.power_record[type];

	xrisp_sensor_pm_mutex_lock(cam_pm->id);
	/*
	 * FIX: SH path must also check power_cnt to avoid force-power-down
	 * a camera that AP is actively using. Check HW power_status as well.
	 */
	if (ctrl->user == CAM_SH_POWER_REQUEST) {
		/* SH requesting power down: reject if AP is using this camera */
		if (atomic_read(&power_record->power_cnt) > 0) {
			XRISP_PR_ERROR("camera id:%d AP in use cnt:%d, reject SH power down.",
				ctrl->sensor_id, atomic_read(&power_record->power_cnt));
			xrisp_sensor_pm_mutex_unlock(cam_pm->id);
			return -EBUSY;
		}
	} else {

		if (atomic_read(&power_record->power_cnt) == 0) {
			XRISP_PR_INFO("type:%d is already powerdown.", type);
			xrisp_sensor_pm_mutex_unlock(cam_pm->id);
			return 0;
		}

		if (atomic_dec_return(&power_record->power_cnt)) {
			if (atomic_read(&power_record->power_cnt) < 0)
				atomic_set(&power_record->power_cnt, 0);

			XRISP_PR_INFO("power count:%d.", atomic_read(&power_record->power_cnt));
			xrisp_sensor_pm_mutex_unlock(cam_pm->id);
			return 0;
		}
	}

	power_settings = kcalloc(ctrl->count, sizeof(struct cam_power_setting), GFP_KERNEL);
	if (!power_settings) {
		ret = -ENOMEM;
		goto pm_unlock;
	}

	for (idx = 0; idx < ctrl->count; idx++) {
		power_settings[idx].seq_type =
			ctrl->power_settings[idx].power_seq_type;
		power_settings[idx].delay =
			ctrl->power_settings[idx].delay_milli_seconds;
		power_settings[idx].seq_val = 0;
	}

	ret = xrisp_sensor_fill_vreg_params(hw_info,
		power_settings, ctrl->count);
	if (ret) {
		XRISP_PR_ERROR("fill regulator info failed.");
		goto power_settings_free;
	}

	if (!ctrl->ois_delay)
		xrisp_sensor_ois_deinit(cam_pm);

	if (type == POWER_TYPE_SENSOR) {
		int parklens_result = xrisp_sensor_powerdown_parklens_set(
			ctrl->sensor_id, cam_pm, power_settings, ctrl->count);

		if (parklens_result == PARKLENS_RESULT_DELAY_POWER_DOWN) {
			XRISP_PR_DEBUG("parklens running and delay sensor powerdown\n");
			goto delay_sensor_powerdown;
		}
	}

	ret = xrisp_sensor_core_power_down(hw_info, gpio_seq,
		ctrl->count, power_settings, 0);
	if (ret) {
		XRISP_PR_ERROR("image sensor power down failed.");
		goto power_settings_free;
	}

delay_sensor_powerdown:
	power_record->count = 0;
	kfree(power_record->power_settings);
	power_record->power_settings = NULL;
	kfree(power_settings);
	xrisp_aoc_set_power_status(cam_pm->id, AOC_CAM_POWER_IDLE, false);
	xrisp_sensor_pm_mutex_unlock(cam_pm->id);

	XRISP_PR_DEBUG("camid:%d sensor power down success.", cam_pm->id);
	return ret;

power_settings_free:
	kfree(power_settings);

pm_unlock:
	power_record->count = 0;
	kfree(power_record->power_settings);
	power_record->power_settings = NULL;
	xrisp_aoc_set_power_status(cam_pm->id, AOC_CAM_POWER_IDLE, false);
	xrisp_sensor_pm_mutex_unlock(cam_pm->id);

	return ret;
}

static int xrisp_sensor_power_up_impl(struct xrisp_sensor_power_ctrl *ctrl,
	enum cam_power_type type)
{
	int ret = 0;
	struct cam_pm_dev *cam_pm;
	struct cam_hw_info *hw_info;
	struct cam_power_ctrl_gpio   *gpio_seq;
	struct cam_power_ctrl_record *power_record;
	struct cam_power_setting *power_setting;
	int idx;
	int power_count;
	int power_status;

	if (ctrl == NULL) {
		XRISP_PR_ERROR("ctrl is NULL");
		return -ENOMEM;
	}
	if (ctrl->sensor_id >= CAM_SENSOR_NUM_MAX) {
		XRISP_PR_ERROR("sensor_id:%d out of range failed!", ctrl->sensor_id);
		return -EINVAL;
	}

	if (!ctrl->count) {
		XRISP_PR_ERROR("Invalid power setting!");
		return -EINVAL;
	}

	if ((type < POWER_TYPE_SENSOR) || (type >= POWER_TYPE_MAX)) {
		XRISP_PR_ERROR("Invalid power type:%d!", type);
		return -EINVAL;
	}

	cam_pm = xrisp_sensor_get_context(ctrl->sensor_id);
	if ((cam_pm == NULL) || (cam_pm->hw_info == NULL)) {
		XRISP_PR_ERROR("cam_pm or hw_info are NULL sensor_id:%d", ctrl->sensor_id);
		return -ENOMEM;
	}
	if (cam_pm->id != ctrl->sensor_id) {
		XRISP_PR_ERROR("cam pm id:%d mismatch sensor_id:%d!", cam_pm->id, ctrl->sensor_id);
		return -EINVAL;
	}
	hw_info = cam_pm->hw_info;

	gpio_seq = &cam_pm->power_info.gpio_seq;
	power_record = &cam_pm->power_info.power_record[type];

	xrisp_sensor_pm_mutex_lock(cam_pm->id);

	power_count = atomic_read(&power_record->power_cnt);
	power_status = xrisp_aoc_get_power_status(cam_pm->id);

	if (ctrl->user == CAM_SH_POWER_REQUEST) {
		if (atomic_read(&cam_pm->ap_ipc_pending)) {
			XRISP_PR_INFO("camid:%d SH power request rejected, AP IPC in progress.",
				cam_pm->id);
			xrisp_sensor_pm_mutex_unlock(cam_pm->id);
			return -EBUSY;
		}
		if (power_status != AOC_CAM_POWER_IDLE) {
			XRISP_PR_INFO("camid:%d SH power request rejected, AP already owns power. power_count:%d",
				cam_pm->id, power_count);
			xrisp_sensor_pm_mutex_unlock(cam_pm->id);
			return -EBUSY;
		}

	} else {

		//AP Request Power UP
		if (power_count > 0) {

			atomic_inc(&power_record->power_cnt);
			XRISP_PR_INFO("camid:%d already powerup count:%d.",
					cam_pm->id, atomic_read(&power_record->power_cnt));
			xrisp_sensor_pm_mutex_unlock(cam_pm->id);
			return 0;
		}

		if (power_status == AOC_CAM_POWER_AP_AOC || power_status == AOC_CAM_POWER_SH_AOC) {
			unsigned int target_sh_cam_id = ctrl->sensor_id;

			if (power_status == AOC_CAM_POWER_AP_AOC) {
				/* Read cam_stat under lock for accurate SH camera ID */
				if (xrisp_aoc_get_shared_sh_cam_status(ctrl->sensor_id, &target_sh_cam_id) <= 0) {
					XRISP_PR_WARN("camera id:%d cannot find SH cam, fallback to self",
						ctrl->sensor_id);
					target_sh_cam_id = ctrl->sensor_id;
				}
			}

			XRISP_PR_INFO("camera id:%d notify SH cam id:%d to release",
				ctrl->sensor_id, target_sh_cam_id);

			/* Release lock before synchronous IPC to avoid deadlock with SH workqueue */
			xrisp_sensor_set_ap_ipc_pending(cam_pm->id, 1);
			xrisp_sensor_pm_mutex_unlock(cam_pm->id);

			ret = xrisp_aoc_ap_to_sh_pw_request(target_sh_cam_id);

			xrisp_sensor_pm_mutex_lock(cam_pm->id);
			xrisp_sensor_set_ap_ipc_pending(cam_pm->id, 0);

			if (ret) {
				XRISP_PR_ERROR("camera id:%d AP-to-SH IPC failed:%d",
					target_sh_cam_id, ret);
				goto pm_unlock;
			}
		}
	}

	if (ctrl->user == CAM_SH_POWER_REQUEST)
		ret = xrisp_aoc_set_power_status(cam_pm->id, AOC_CAM_POWER_AP_AOC, false);
	else
		ret = xrisp_aoc_set_power_status(cam_pm->id, AOC_CAM_POWER_AP_CAM, false);

	if (ret < 0) {
		XRISP_PR_ERROR("Set aoc camera id:%d status failure!", cam_pm->id);
		goto pm_unlock;
	}

	xrisp_sensor_ois_deinit(cam_pm);
	if (ctrl->ois_delay)
		xrisp_sensor_ois_set_wait(&cam_pm->power_info.ois, true);

	power_record->count = ctrl->count;
	power_record->power_settings = kcalloc(power_record->count,
		sizeof(struct cam_power_setting), GFP_KERNEL);
	if (!power_record->power_settings) {
		ret = -ENOMEM;
		goto free_aoc;
	}

	power_setting = power_record->power_settings;
	for (idx = 0; idx < ctrl->count; idx++) {
		power_setting[idx].seq_type =
			ctrl->power_settings[idx].power_seq_type;
		power_setting[idx].delay =
			ctrl->power_settings[idx].delay_milli_seconds;
		power_setting[idx].seq_val = 0;
	}

	ret = xrisp_sensor_fill_vreg_params(hw_info,
		power_record->power_settings, power_record->count);
	if (ret) {
		XRISP_PR_ERROR("fill regulator info failed.");
		goto power_settings_free;
	}

	if (type == POWER_TYPE_SENSOR) {
		int parklens_result = xrisp_sensor_powerup_parklens_set(ctrl->sensor_id);

		if ((parklens_result == PARKLENS_RESULT_SKIP_POWER_UP) ||
		    (parklens_result == PARKLENS_RESULT_FAIL)) {
			if (parklens_result == PARKLENS_RESULT_SKIP_POWER_UP)
				XRISP_PR_DEBUG("parklens running, skip sensor powerup\n");
			else
				XRISP_PR_WARN("parklens wait timeout, skip sensor powerup\n");
			goto skip_sensor_powerup;
		}
	}

	ret = xrisp_sensor_core_power_up(hw_info, gpio_seq,
		power_record->count, power_record->power_settings);
	if (ret) {
		XRISP_PR_ERROR("image sensor power up failed.");
		goto power_settings_free;
	}

skip_sensor_powerup:

	if (ctrl->user != CAM_SH_POWER_REQUEST)
		atomic_inc(&power_record->power_cnt);

	xrisp_sensor_pm_mutex_unlock(cam_pm->id);

	XRISP_PR_DEBUG("camid:%d sensor power up success.", cam_pm->id);
	return ret;

power_settings_free:
	kfree(power_record->power_settings);
	power_record->power_settings = NULL;

free_aoc:
	xrisp_aoc_set_power_status(cam_pm->id, AOC_CAM_POWER_IDLE, false);

pm_unlock:
	xrisp_sensor_pm_mutex_unlock(cam_pm->id);

	return ret;
}

int xrisp_sensor_power_up(struct xrisp_sensor_power_ctrl *ctrl)
{
	int ret;
	enum cam_power_type type;

	if (ctrl == NULL) {
		XRISP_PR_ERROR("ctrl is NULL");
		return -ENOMEM;
	}
	type = ctrl->power_type;
	XRISP_PR_DEBUG("camid:%d power up start type:%d.", ctrl->sensor_id, type);
	if ((type < POWER_TYPE_SENSOR) || (type >= POWER_TYPE_MAX)) {
		XRISP_PR_ERROR("Invalid power type:%d!", type);
		return -EINVAL;
	}
	if (type == POWER_TYPE_SENSOR) {
		ret = xrisp_csiphy_enable();
		if (ret) {
			XRISP_PR_ERROR("enable csiphy failed.");
			return ret;
		}
	}
	ret = xrisp_sensor_power_up_impl(ctrl, type);
	if (ret) {
		XRISP_PR_ERROR("camid:%d type:%d power up fail.",
			ctrl->sensor_id, type);
		goto csiphy_powerdown;
	}

	XRISP_PR_DEBUG("camid:%d type:%d aon flag:%d is_probe_event:%d power up success.",
		ctrl->sensor_id, type, ctrl->aon_boot_scene, ctrl->is_probe_event);

	if (type == POWER_TYPE_SENSOR && (!ctrl->aon_boot_scene && !ctrl->is_probe_event))
		xrisp_privacy_reminder_led_enable();

	return 0;

csiphy_powerdown:
	if (type == POWER_TYPE_SENSOR)
		xrisp_csiphy_disable();
	return ret;
}

int xrisp_sensor_power_down(struct xrisp_sensor_power_ctrl *ctrl)
{
	int ret;
	enum cam_power_type type;

	if (ctrl == NULL) {
		XRISP_PR_ERROR("ctrl is NULL");
		return -ENOMEM;
	}
	type = ctrl->power_type;
	XRISP_PR_DEBUG("camid:%d power down start tyep:%d.", ctrl->sensor_id, type);
	if ((type < POWER_TYPE_SENSOR) || (type >= POWER_TYPE_MAX)) {
		XRISP_PR_ERROR("Invalid power type:%d!", type);
		return -EINVAL;
	}

	ret = xrisp_sensor_power_down_impl(ctrl, type);
	if (ret != 0)
		XRISP_PR_ERROR("image sensor power down failed.");

	if (type == POWER_TYPE_SENSOR) {
		ret = xrisp_csiphy_disable();
		if (ret)
			XRISP_PR_ERROR("disable csiphy failed.");
	}

	XRISP_PR_DEBUG("camid:%d type:%d aon flag:%d is_probe_event:%d power down success.",
		ctrl->sensor_id, type, ctrl->aon_boot_scene, ctrl->is_probe_event);

	if (type == POWER_TYPE_SENSOR && (!ctrl->aon_boot_scene && !ctrl->is_probe_event))
		xrisp_privacy_reminder_led_disable();

	return ret;
}

int xrisp_sensor_power_down_force(uint32_t sensor_id, enum cam_power_type type)
{
	int ret;
	struct cam_pm_dev *cam_pm;
	struct cam_hw_info *hw_info;
	struct cam_power_ctrl_gpio   *gpio_seq;
	struct cam_power_ctrl_record *power_record;

	if (sensor_id >= CAM_SENSOR_NUM_MAX) {
		XRISP_PR_ERROR("sensor_id:%d out of range failed!", sensor_id);
		return -EINVAL;
	}

	if ((type < POWER_TYPE_SENSOR) || (type >= POWER_TYPE_MAX)) {
		XRISP_PR_ERROR("Invalid power type:%d!", type);
		return -EINVAL;
	}

	cam_pm = xrisp_sensor_get_context(sensor_id);
	if (cam_pm == NULL)
		return 0;

	if (cam_pm->id != sensor_id) {
		XRISP_PR_ERROR("cam id:%d mismatch sensor_id:%d!", cam_pm->id, sensor_id);
		return -EINVAL;
	}

	hw_info = cam_pm->hw_info;
	if (hw_info == NULL) {
		XRISP_PR_ERROR("sensor force power down get hw_info failed.");
		return -EINVAL;
	}
	gpio_seq = &cam_pm->power_info.gpio_seq;
	power_record = &cam_pm->power_info.power_record[type];

	xrisp_sensor_pm_mutex_lock(cam_pm->id);
	if (atomic_read(&power_record->power_cnt) == 0) {
		ret = 0;
		xrisp_sensor_pm_mutex_unlock(cam_pm->id);
		goto power_settings_free;
	} else {
		XRISP_PR_DEBUG("cam id:%d type:%d power count:%d.",
			cam_pm->id, type, atomic_read(&power_record->power_cnt));
		atomic_set(&power_record->power_cnt, 0);
	}

	ret = xrisp_sensor_core_power_down(hw_info, gpio_seq,
		power_record->count, power_record->power_settings, 1);
	if (ret)
		XRISP_PR_ERROR("sensor force power down failed.");

	xrisp_sensor_pm_mutex_unlock(cam_pm->id);

	if (type == POWER_TYPE_SENSOR)
		xrisp_csiphy_disable_force();

power_settings_free:
	xrisp_sensor_pm_mutex_lock(cam_pm->id);
	power_record->count = 0;
	if (power_record->power_settings != NULL) {
		kfree(power_record->power_settings);
		power_record->power_settings = NULL;
	}
	xrisp_sensor_pm_mutex_unlock(cam_pm->id);

	return ret;
}

static struct xrisp_sensor_power_ctrl *xrisp_cam_module_get_param(struct xrisp_control_arg *cmd)
{
	int ret;
	struct xrisp_sensor_power_ctrl *sensor_set;

	if (cmd == NULL) {
		XRISP_PR_ERROR("input parameter addr is NULL");
		return NULL;
	}

	if (cmd->size > POWER_SET_SIZE_MAX) {
		XRISP_PR_ERROR("sensor power cmd->size > %d err\n", POWER_SET_SIZE_MAX);
		return NULL;
	}

	if (cmd->size < sizeof(struct xrisp_sensor_power_ctrl)) {
		XRISP_PR_ERROR("cmd->size = %u too small\n", cmd->size);
		return NULL;
	}

	sensor_set = kzalloc(cmd->size, GFP_KERNEL);
	if (sensor_set == NULL) {
		XRISP_PR_ERROR("kzalloc failure.\n");
		return NULL;
	}

	ret = copy_from_user(sensor_set, u64_to_user_ptr(cmd->handle), cmd->size);
	if (ret != 0) {
		XRISP_PR_ERROR("op_code %d: failed copying from user ret:%d",
			cmd->op_code, ret);
		goto free_sensor_set;
	}
	sensor_set->user = 0;

	if ((sensor_set->sensor_id > SENSOR_ID_MAX) ||
		(sensor_set->count > SENSOR_SEQ_TYPE_MAX) ||
		(sensor_set->power_type > POWER_TYPE_MAX)) {
		XRISP_PR_ERROR("invalid param sensor_id:%d power_type:%d count:%d!",
			sensor_set->sensor_id, sensor_set->power_type, sensor_set->count);
		goto free_sensor_set;
	}

	if (sensor_set->count * sizeof(struct xrisp_sensor_power_setting) +
		sizeof(struct xrisp_sensor_power_ctrl) != cmd->size) {
		XRISP_PR_ERROR("op_code %d: invalid param size:%u, count = %u",
			cmd->op_code, cmd->size, sensor_set->count);
		goto free_sensor_set;
	}

	return sensor_set;

free_sensor_set:
	kfree(sensor_set);

	return NULL;
}

static void xrisp_cam_module_put_param(struct xrisp_sensor_power_ctrl *power_ctrl)
{
	kfree(power_ctrl);
}

static int xrisp_cam_module_ctx_resource_release(uint32_t sensor_id, enum cam_power_type type)
{
	int ret = 0;
	struct cam_pm_dev *cam_pm;
	struct cam_hw_info *hw_info;
	struct cam_power_ctrl_gpio   *gpio_seq;
	struct cam_power_ctrl_record *power_record;

	if (sensor_id >= CAM_SENSOR_NUM_MAX) {
		XRISP_PR_ERROR("sensor_id:%d out of range failed!", sensor_id);
		return -EINVAL;
	}

	if ((type < POWER_TYPE_SENSOR) || (type >= POWER_TYPE_MAX)) {
		XRISP_PR_ERROR("Invalid power type:%d!", type);
		return -EINVAL;
	}

	cam_pm = xrisp_sensor_get_context(sensor_id);
	if (cam_pm == NULL)
		return 0;

	if (cam_pm->id != sensor_id) {
		XRISP_PR_ERROR("cam id:%d mismatch sensor_id:%d!", cam_pm->id, sensor_id);
		return -EINVAL;
	}

	hw_info = cam_pm->hw_info;
	if (hw_info == NULL) {
		XRISP_PR_ERROR("sensor force power down get hw_info failed.");
		return -EINVAL;
	}
	gpio_seq = &cam_pm->power_info.gpio_seq;
	power_record = &cam_pm->power_info.power_record[type];

	xrisp_sensor_pm_mutex_lock(cam_pm->id);
	if (atomic_read(&power_record->power_cnt) == 0) {
		XRISP_PR_INFO("type:%d is already powerdown.", type);
		xrisp_sensor_pm_mutex_unlock(cam_pm->id);
		goto power_settings_free;
	}

	if (atomic_dec_return(&power_record->power_cnt)) {
		if (atomic_read(&power_record->power_cnt) < 0)
			atomic_set(&power_record->power_cnt, 0);

		XRISP_PR_INFO("power count:%d.", atomic_read(&power_record->power_cnt));
		xrisp_sensor_pm_mutex_unlock(cam_pm->id);
		goto power_settings_free;
	}

	if (type == POWER_TYPE_SENSOR)
		xrisp_parklens_resources_cleanup(sensor_id);

	ret = xrisp_sensor_core_power_down(hw_info, gpio_seq,
		power_record->count, power_record->power_settings, 1);
	if (ret)
		XRISP_PR_ERROR("sensor force power down failed.");

	xrisp_sensor_pm_mutex_unlock(cam_pm->id);

	if (type == POWER_TYPE_SENSOR)
		xrisp_csiphy_disable();

power_settings_free:
	xrisp_sensor_pm_mutex_lock(cam_pm->id);
	power_record->count = 0;
	if (power_record->power_settings != NULL) {
		kfree(power_record->power_settings);
		power_record->power_settings = NULL;
	}
	if (type == POWER_TYPE_SENSOR)
		xrisp_privacy_reminder_led_clear();
	xrisp_sensor_pm_mutex_unlock(cam_pm->id);

	return ret;
}

void xrisp_cam_module_ctx_deinit(int ctx_id, struct xrisp_sensor_module_ctx_data *ctx_data)
{
	int i, j;
	struct sensor_id_info   *id_info = NULL;
	struct sensor_type_info *type_info = NULL;

	if (ctx_data->ctx_id != ctx_id) {
		XRISP_PR_ERROR("Mismatch ctx_id:%d ctx_data->ctx_id:%d.",
			ctx_id, ctx_data->ctx_id);
		return;
	}

	xrisp_notify_shub_ois_power_down();

	for (i = 0; i < SENSOR_ID_MAX; i++) {
		id_info = &ctx_data->id_info[i];
		for (j = 0; j < POWER_TYPE_MAX; j++) {
			type_info = &id_info->type_info[j];
			if (atomic_read(&type_info->power_count) > 0) {
				xrisp_cam_module_ctx_resource_release(i, j);
				atomic_set(&type_info->power_count, 0);
			}
		}
	}
}

void xrisp_cam_module_ctx_init(int ctx_id, struct xrisp_sensor_module_ctx_data *ctx_data)
{
	int i, j;
	struct sensor_id_info   *id_info = NULL;
	struct sensor_type_info *type_info = NULL;

	ctx_data->ctx_id = ctx_id;
	for (i = 0; i < SENSOR_ID_MAX; i++) {
		id_info = &ctx_data->id_info[i];
		for (j = 0; j < POWER_TYPE_MAX; j++) {
			type_info = &id_info->type_info[j];
			atomic_set(&type_info->power_count, 0);
		}
	}
}

int xrisp_sensor_power_set_from_sh(int cam_id, int is_enable)
{
	struct cam_pm_dev *cam_pm;
	struct xrisp_sensor_power_ctrl *ctrl;
	struct cam_hw_info *hw_info;
	struct cam_power_ctrl_tab *power_tab;
	struct cam_power_ctrl *power_info;
	int power_setting_count;
	int type = POWER_TYPE_SENSOR;
	int ret = 0;
	int i;

	cam_pm = xrisp_sensor_get_context(cam_id);
	if ((cam_pm == NULL) || (cam_pm->hw_info == NULL)) {
		XRISP_PR_ERROR("cam_pm or hw_info are NULL, sensor_id:%d", cam_id);
		return -ENOMEM;
	}
	hw_info = cam_pm->hw_info;
	power_tab = hw_info->power_tab;
	if (power_tab == NULL) {
		XRISP_PR_ERROR("power_tab is null");
		return -ENOMEM;
	}

	if ((type < POWER_TYPE_SENSOR) || (type >= POWER_TYPE_MAX)) {
		XRISP_PR_ERROR("Invalid power type:%d.", type);
		return -EINVAL;
	}

	if (is_enable)
		power_info = &power_tab->pu_settings[type];
	else
		power_info = &power_tab->pd_settings[type];

	if (!power_info->count) {
		XRISP_PR_ERROR("type:%d power setting is not exist.", type);
		return -EINVAL;
	}
	if (power_info->power_settings == NULL) {
		XRISP_PR_ERROR("power_info->power_settings is null");
		return -ENOMEM;
	}
	power_setting_count = power_info->count;
	ctrl = kzalloc((sizeof(struct xrisp_sensor_power_ctrl) +
		(sizeof(struct xrisp_sensor_power_setting) * power_setting_count)),
		GFP_KERNEL);
	if (!ctrl) {
		XRISP_PR_ERROR("camid:%d alloc memory failed.", cam_pm->id);
		return -ENOMEM;
	}
	ctrl->sensor_id = cam_pm->id;
	ctrl->power_type = type;
	ctrl->user = CAM_SH_POWER_REQUEST;
	ctrl->count = power_setting_count;
	ctrl->aon_boot_scene = true;

	for (i = 0; i < power_setting_count; i++) {
		ctrl->power_settings[i].power_seq_type =
			(char)power_info->power_settings[i].seq_type;
		ctrl->power_settings[i].delay_milli_seconds =
			(short int)power_info->power_settings[i].seq_delay;
		ctrl->power_settings[i].power_seq_value =
			(uint64_t)power_info->power_settings[i].seq_val;
	}
	if (is_enable) {
		ret = xrisp_sensor_power_up(ctrl);
		if (ret) {
			XRISP_PR_ERROR("cam:%d powerup failed.", cam_pm->id);
			goto free_ctrl;
		}
	} else {
		ret = xrisp_sensor_power_down(ctrl);
		if (ret) {
			XRISP_PR_ERROR("cam:%d powerdown failed.", cam_pm->id);
			goto free_ctrl;
		}
	}

	ctrl->aon_boot_scene = false;
	kfree(ctrl);
	return 0;

free_ctrl:
	ctrl->aon_boot_scene = false;
	kfree(ctrl);
	return ret;
}

int xrisp_cam_module_ioctl(struct xrisp_control_arg *arg,
	struct xrisp_sensor_module_ctx_data *ctx_data)
{
	int ret = 0;
	struct xrisp_control_arg *cmd = arg;
	struct xrisp_sensor_power_ctrl *sensor_set = NULL;
	struct sensor_id_info   *id_info = NULL;
	struct sensor_type_info *type_info = NULL;
	uint32_t log_info = EDR_RAMLOG | EDR_LOGCAT | EDR_KERNEL_KMSG | EDR_OFFLINELOG;

	if (cmd == NULL) {
		XRISP_PR_ERROR("input cmd is invalid");
		return -EINVAL;
	}

	switch (cmd->op_code) {
	case CAMERA_IOC_CMD_SENSOR_POWER_UP: {
		sensor_set = xrisp_cam_module_get_param(cmd);
		if (sensor_set == NULL) {
			XRISP_PR_ERROR("sensor power up param invalid!");
			return -EINVAL;
		}
		XRISP_PR_DEBUG("ctx:%d sensor_power_up, sensor id:%d, count:%d type:%d\n",
			ctx_data->ctx_id, sensor_set->sensor_id,
			sensor_set->count, sensor_set->power_type);

		id_info = &ctx_data->id_info[sensor_set->sensor_id];
		type_info = &id_info->type_info[sensor_set->power_type];
		if (atomic_read(&type_info->power_count) >= 1) {
			XRISP_PR_ERROR("ctx:%d sensor_id:%d type:%d has power up, power_count:%d",
				ctx_data->ctx_id, sensor_set->sensor_id,
				sensor_set->power_type, atomic_read(&type_info->power_count));
			goto put_param;
		}

		ret = xrisp_sensor_power_up(sensor_set);
		if (ret) {
			XRISP_PR_ERROR("ctx:%d SENSOR_POWER_UP fail, sensor_id:%d",
				ctx_data->ctx_id, sensor_set->sensor_id);
			ret = -EFAULT;
			edr_drv_submit_api(EDR_MCU, EDR_SENSOR_POWER_UP_ERROR, log_info, 1, 1, 0);
			goto put_param;
		}

		type_info->type = sensor_set->power_type;
		atomic_inc(&type_info->power_count);
		XRISP_PR_DEBUG("ctx:%d SENSOR_POWER_UP success, sensor_id:%d type:%d",
			ctx_data->ctx_id, sensor_set->sensor_id, sensor_set->power_type);
		xrisp_cam_module_put_param(sensor_set);
	} break;

	case CAMERA_IOC_CMD_SENSOR_POWER_DOWN: {
		sensor_set = xrisp_cam_module_get_param(cmd);
		if (sensor_set == NULL) {
			XRISP_PR_ERROR("sensor power up param invalid!");
			return -EINVAL;
		}
		XRISP_PR_DEBUG("ctx:%d sensor_power_down, sensor id:%d, count:%d type:%d\n",
			ctx_data->ctx_id, sensor_set->sensor_id,
			sensor_set->count, sensor_set->power_type);

		id_info = &ctx_data->id_info[sensor_set->sensor_id];
		type_info = &id_info->type_info[sensor_set->power_type];
		if (atomic_read(&type_info->power_count) <= 0) {
			XRISP_PR_ERROR("ctx:%d sensor id:%d type:%d has power down,power_count:%d",
				ctx_data->ctx_id, sensor_set->sensor_id,
				sensor_set->power_type, atomic_read(&type_info->power_count));
			goto put_param;
		}
		ret = xrisp_sensor_power_down(sensor_set);
		if (ret) {
			XRISP_PR_ERROR("ctx:%d SENSOR_POWER_DOWN fail, sensor_id:%d",
				ctx_data->ctx_id, sensor_set->sensor_id);
			ret = -EFAULT;
			goto put_param;
		}
		type_info->type = 0;
		atomic_dec(&type_info->power_count);
		XRISP_PR_DEBUG("ctx:%d SENSOR_POWER_DOWN success, sensor_id:%d type:%d",
			ctx_data->ctx_id, sensor_set->sensor_id, sensor_set->power_type);
		xrisp_cam_module_put_param(sensor_set);
	} break;

	case CAMERA_IOC_CMD_SENSOR_PARKLENS_START: {
		ret = xrisp_parklens_start_ioc(cmd);
	} break;

	case CAMERA_IOC_CMD_CSI_POWER_UP: {
		sensor_set = xrisp_cam_module_get_param(cmd);
		if (sensor_set == NULL) {
			XRISP_PR_ERROR("csi power up param invalid!");
			return -EINVAL;
		}
		XRISP_PR_DEBUG("ctx:%d CSI_POWER_UP, sensor_id:%d",
			ctx_data->ctx_id, sensor_set->sensor_id);

		id_info = &ctx_data->id_info[sensor_set->sensor_id];
		type_info = &id_info->type_info[POWER_TYPE_SENSOR];
		if (atomic_read(&type_info->power_count) >= 1) {
			XRISP_PR_ERROR("ctx:%d sensor_id:%d CSI already power up, power_count:%d",
				ctx_data->ctx_id, sensor_set->sensor_id,
				atomic_read(&type_info->power_count));
			xrisp_cam_module_put_param(sensor_set);
			break;
		}

		ret = xrisp_csiphy_enable();
		if (ret) {
			XRISP_PR_ERROR("ctx:%d CSI_POWER_UP fail", ctx_data->ctx_id);
			xrisp_cam_module_put_param(sensor_set);
			return ret;
		}

		type_info->type = POWER_TYPE_SENSOR;
		atomic_inc(&type_info->power_count);
		{
			struct cam_pm_dev *cam_pm = xrisp_sensor_get_context(sensor_set->sensor_id);

			if (cam_pm != NULL) {
				struct cam_power_ctrl_record *power_record =
					&cam_pm->power_info.power_record[POWER_TYPE_SENSOR];
				atomic_set(&power_record->power_cnt, 1);
			}
		}
		XRISP_PR_DEBUG("ctx:%d CSI_POWER_UP success, sensor_id:%d",
			ctx_data->ctx_id, sensor_set->sensor_id);
		xrisp_cam_module_put_param(sensor_set);
	} break;

	case CAMERA_IOC_CMD_CSI_POWER_DOWN: {
		sensor_set = xrisp_cam_module_get_param(cmd);
		if (sensor_set == NULL) {
			XRISP_PR_ERROR("csi power down param invalid!");
			return -EINVAL;
		}
		XRISP_PR_DEBUG("ctx:%d CSI_POWER_DOWN, sensor_id:%d",
			ctx_data->ctx_id, sensor_set->sensor_id);

		id_info = &ctx_data->id_info[sensor_set->sensor_id];
		type_info = &id_info->type_info[POWER_TYPE_SENSOR];
		if (atomic_read(&type_info->power_count) <= 0) {
			XRISP_PR_ERROR("ctx:%d sensor_id:%d CSI already power down, power_count:%d",
				ctx_data->ctx_id, sensor_set->sensor_id,
				atomic_read(&type_info->power_count));
			xrisp_cam_module_put_param(sensor_set);
			break;
		}

		ret = xrisp_csiphy_disable();
		if (ret) {
			XRISP_PR_ERROR("ctx:%d CSI_POWER_DOWN fail", ctx_data->ctx_id);
			xrisp_cam_module_put_param(sensor_set);
			return ret;
		}

		atomic_dec(&type_info->power_count);
		{
			struct cam_pm_dev *cam_pm = xrisp_sensor_get_context(sensor_set->sensor_id);

			if (cam_pm != NULL) {
				struct cam_power_ctrl_record *power_record =
					&cam_pm->power_info.power_record[POWER_TYPE_SENSOR];
				atomic_set(&power_record->power_cnt, 0);
			}
		}
		XRISP_PR_DEBUG("ctx:%d CSI_POWER_DOWN success, sensor_id:%d",
			ctx_data->ctx_id, sensor_set->sensor_id);
		xrisp_cam_module_put_param(sensor_set);
	} break;

	default: {
		XRISP_PR_ERROR("invalid Opcode: %d", cmd->op_code);
		return -EINVAL;
	} break;
	}

	return ret;

put_param:
	xrisp_cam_module_put_param(sensor_set);

	return ret;
}

