// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */
#define pr_fmt(fmt) "[XRISP_DRV][%14s] %s(%d): " fmt, "parklens", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "parklens", __func__, __LINE__

#include <linux/init.h>
#include <linux/err.h>
#include <linux/kernel.h>
#include <linux/types.h>
#include <linux/wait.h>
#include <linux/i2c.h>
#include <linux/mutex.h>
#include <linux/of.h>
#include <linux/atomic.h>
#include <linux/ktime.h>

#include "xrisp_ipcm_api.h"
#include "xrisp_sensor_dev.h"
#include "xrisp_cam_parklens.h"

static struct cam_parklens_ctrl g_parklens_ctrl[CAM_SENSOR_NUM_MAX];
static DEFINE_MUTEX(g_parklens_probe_lock);

static inline void parklens_lock(struct cam_parklens_ctrl *ctrl)
{
	mutex_lock(&ctrl->mtx);
}

static inline void parklens_unlock(struct cam_parklens_ctrl *ctrl)
{
	mutex_unlock(&ctrl->mtx);
}

static struct cam_parklens_ctrl *parklens_get_ctrl(uint32_t sensor_id)
{
	if (sensor_id >= CAM_SENSOR_NUM_MAX)
		return NULL;

	if (!READ_ONCE(g_parklens_ctrl[sensor_id].probe_done))
		return NULL;

	return &g_parklens_ctrl[sensor_id];
}

static inline bool sensor_is_powered(struct cam_pm_dev *cam_pm)
{
	struct cam_power_ctrl_record *record = &cam_pm->power_info.power_record[POWER_TYPE_SENSOR];

	return atomic_read(&record->power_cnt) > 0;
}

static inline bool parklens_should_stop(struct cam_parklens_ctrl *ctrl)
{
	int reason = atomic_read(&ctrl->exit_reason);

	return reason == PARKLENS_EXIT_SKIP_POWER_UP || reason == PARKLENS_EXIT_ERROR ||
	       ctrl->force_cleanup;
}

static inline void parklens_request_stop(struct cam_parklens_ctrl *ctrl,
					 enum parklens_exit_reason reason)
{
	atomic_set(&ctrl->exit_reason, reason);
	wake_up_all(&ctrl->wq);
}

static void parklens_clear_saved_pd(struct cam_sensor_pd_params *pd)
{
	if (!pd)
		return;

	kfree(pd->power_settings);
	memset(pd, 0, sizeof(*pd));
}

static int parklens_slave_start(struct cam_parklens_ctrl *ctrl, uint8_t slave_id)
{
	parklens_lock(ctrl);

	if (ctrl->slaves[slave_id].running) {
		XRISP_PR_WARN("sensor[%d:%d] already running\n", ctrl->cam_id, slave_id);
		parklens_unlock(ctrl);
		return -EBUSY;
	}

	if (atomic_read(&ctrl->exit_reason) == PARKLENS_EXIT_SKIP_POWER_UP) {
		XRISP_PR_INFO("sensor[%d:%d] previous parklens stopping, drop handle\n",
			      ctrl->cam_id, slave_id);
		parklens_unlock(ctrl);
		return -EBUSY;
	}

	if (atomic_read(&ctrl->state) != PARKLENS_RUNNING) {
		parklens_clear_saved_pd(&ctrl->saved_pd);
		ctrl->force_cleanup = false;
		atomic_set(&ctrl->active_slave_num, 0);
		atomic_set(&ctrl->state, PARKLENS_RUNNING);
		atomic_set(&ctrl->exit_reason, PARKLENS_EXIT_NONE);
		reinit_completion(&ctrl->done_comp);
	}

	ctrl->slaves[slave_id].running = true;
	atomic_inc(&ctrl->active_slave_num);

	XRISP_PR_DEBUG("sensor[%d:%d] parklens start\n", ctrl->cam_id, slave_id);
	parklens_unlock(ctrl);
	return 0;
}

static bool parklens_slave_done(struct cam_parklens_ctrl *ctrl, uint8_t slave_id)
{
	bool last;

	parklens_lock(ctrl);
	ctrl->slaves[slave_id].running = false;
	last = atomic_dec_return(&ctrl->active_slave_num) == 0;
	parklens_unlock(ctrl);

	return last;
}

static void parklens_execute_exit(struct cam_parklens_ctrl *ctrl)
{
	int reason = atomic_read(&ctrl->exit_reason);
	struct cam_sensor_pd_params *pd = &ctrl->saved_pd;

	switch (reason) {
	case PARKLENS_EXIT_NONE:
		XRISP_PR_INFO("sensor[%d] parklens done\n", ctrl->cam_id);
		break;

	case PARKLENS_EXIT_DELAY_POWER_DOWN:
		XRISP_PR_INFO("sensor[%d] parklens done, power down now\n", ctrl->cam_id);

		if (!pd->hw_info || !pd->gpio_seq || !pd->power_settings ||
		    pd->power_setting_count == 0) {
			XRISP_PR_ERROR("sensor[%d] invalid saved params, skip power down\n",
				       ctrl->cam_id);
			break;
		}

		xrisp_sensor_core_power_down(pd->hw_info, pd->gpio_seq, pd->power_setting_count,
					     pd->power_settings, false);
		break;

	case PARKLENS_EXIT_SKIP_POWER_UP:
		XRISP_PR_INFO("sensor[%d] parklens stopped, skip power up\n", ctrl->cam_id);
		break;

	case PARKLENS_EXIT_ERROR:
		XRISP_PR_ERROR("sensor[%d] parklens stopped with error\n", ctrl->cam_id);
		break;

	default:
		XRISP_PR_WARN("sensor[%d] parklens unknown exit_reason: %d\n", ctrl->cam_id,
			      reason);
		break;
	}

	parklens_clear_saved_pd(pd);
	atomic_set(&ctrl->state, PARKLENS_IDLE);
	atomic_set(&ctrl->exit_reason, PARKLENS_EXIT_NONE);
	complete_all(&ctrl->done_comp);
}

__maybe_unused static int parklens_i2c_write(struct cam_parklens_ctrl *ctrl, uint16_t addr,
					     uint16_t reg_bits, uint16_t val_bits, uint32_t reg,
					     uint32_t val)
{
	struct i2c_msg msg;
	u8 buf[4];
	int len = 0;
	int ret;

	if (!ctrl->adap)
		return -ENODEV;

	if (reg_bits == 8) {
		buf[len++] = reg & 0xff;
	} else {
		buf[len++] = (reg >> 8) & 0xff;
		buf[len++] = reg & 0xff;
	}

	if (val_bits == 8) {
		buf[len++] = val & 0xff;
	} else {
		buf[len++] = (val >> 8) & 0xff;
		buf[len++] = val & 0xff;
	}

	msg.addr = addr;
	msg.flags = 0;
	msg.buf = buf;
	msg.len = len;

	ret = i2c_transfer(ctrl->adap, &msg, 1);

	if (ret != 1) {
		XRISP_PR_ERROR("I2C transfer failed: %d\n", ret);
		return -EIO;
	}

	return 0;
}

__maybe_unused static int parklens_i2c_read(struct cam_parklens_ctrl *ctrl, uint16_t addr,
					    uint16_t reg_bits, uint16_t val_bits, uint32_t reg,
					    uint32_t *val)
{
	struct i2c_msg msg[2];
	u8 wbuf[2];
	u8 rbuf[2];
	int wlen = 0;
	int rlen;
	int ret;

	if (!ctrl->adap || !val)
		return -EINVAL;

	if (reg_bits == 8) {
		wbuf[wlen++] = reg & 0xff;
	} else {
		wbuf[wlen++] = (reg >> 8) & 0xff;
		wbuf[wlen++] = reg & 0xff;
	}

	rlen = (val_bits == 8) ? 1 : 2;

	msg[0].addr = addr;
	msg[0].flags = 0;
	msg[0].buf = wbuf;
	msg[0].len = wlen;

	msg[1].addr = addr;
	msg[1].flags = I2C_M_RD;
	msg[1].buf = rbuf;
	msg[1].len = rlen;

	ret = i2c_transfer(ctrl->adap, msg, 2);

	if (ret == 2) {
		if (rlen == 1)
			*val = rbuf[0];
		else
			*val = ((uint32_t)rbuf[0] << 8) | rbuf[1];
		ret = 0;
	} else {
		XRISP_PR_ERROR("i2c_transfer failed, ret=%d\n", ret);
		ret = -EIO;
	}

	return ret;
}

static int parklens_apply_i2c_sequence(struct cam_parklens_ctrl *ctrl, struct cam_pm_dev *cam_pm,
				       int slave_id, struct parklens_i2c_set *set,
				       uint32_t step_count, uint16_t seq_id)
{
	long wait_ret;
	int i, ret = 0;

	for (i = 0; i < step_count; i++) {
		struct parklens_i2c_set *cur = &set[i];

		XRISP_PR_DEBUG("sensor[%d:%d] step[%u]: addr=0x%x 0x%x=0x%x\n", ctrl->cam_id,
			       slave_id, i, ctrl->slaves[slave_id].addr, cur->reg_addr,
			       cur->reg_val);

#ifndef I2C_WRITE_CONFIG_DISABLE
		mutex_lock(&cam_pm->mlock);
		if (!sensor_is_powered(cam_pm) || ctrl->seq_id != seq_id) {
			mutex_unlock(&cam_pm->mlock);
			ret = -ENODEV;
			break;
		}

		ret = parklens_i2c_write(ctrl, ctrl->slaves[slave_id].addr,
					 ctrl->slaves[slave_id].reg_bits,
					 ctrl->slaves[slave_id].val_bits, cur->reg_addr,
					 cur->reg_val);

		mutex_unlock(&cam_pm->mlock);
#else
		ret = 0;
#endif
		if (ret < 0) {
			XRISP_PR_ERROR("sensor[%d:%d] i2c write error at step[%u], ret=%d\n",
				       ctrl->cam_id, slave_id, i, ret);
			break;
		}

		if (parklens_should_stop(ctrl)) {
			XRISP_PR_DEBUG("sensor[%d:%d] stop signal received\n", ctrl->cam_id,
				       slave_id);
			break;
		}

		if (cur->delay_ms) {
			wait_ret = wait_event_timeout(ctrl->wq, parklens_should_stop(ctrl),
						      msecs_to_jiffies(cur->delay_ms));
			if (wait_ret) {
				XRISP_PR_DEBUG("sensor[%d:%d] stop signal during delay\n",
					       ctrl->cam_id, slave_id);
				break;
			}
		}
	}

	XRISP_PR_DEBUG("sensor[%d:%d] i2c sequence done\n", ctrl->cam_id, slave_id);
	return ret;
}

static int xrisp_parklens_handle(void *data, unsigned int len)
{
	struct cam_parklens_settings_t *setting = data;
	struct cam_parklens_ctrl *ctrl;
	struct cam_pm_dev *cam_pm;
	uint8_t cam_id, slave_id, step_count;

	if (!data || len != sizeof(*setting))
		return -EINVAL;

	cam_id = setting->sensor_id;
	slave_id = setting->slave_id;
	step_count = setting->step_count;

	ctrl = parklens_get_ctrl(cam_id);
	if (!ctrl)
		return -ENODEV;

	cam_pm = xrisp_sensor_get_context(cam_id);
	if (!cam_pm)
		return -ENODEV;

	if (step_count == 0 || step_count > CAM_PARKLENS_I2C_SET_MAX) {
		XRISP_PR_ERROR("sensor[%d] invalid step_count=%d\n", cam_id, step_count);
		return -EINVAL;
	}

	if (slave_id >= ctrl->num_slaves) {
		XRISP_PR_ERROR("sensor[%d] invalid slave_id=%d\n", cam_id, slave_id);
		return -EINVAL;
	}

	mutex_lock(&cam_pm->mlock);

	if (!sensor_is_powered(cam_pm)) {
		XRISP_PR_DEBUG("sensor[%d] powered off, drop parklens\n", cam_id);
		mutex_unlock(&cam_pm->mlock);
		return 0;
	}

	if (ctrl->seq_id != setting->seq_id) {
		XRISP_PR_DEBUG("sensor[%d] seq_id mismatch %d!=%d\n", cam_id, setting->seq_id,
			       ctrl->seq_id);
		mutex_unlock(&cam_pm->mlock);
		return 0;
	}

	if (parklens_slave_start(ctrl, slave_id)) {
		mutex_unlock(&cam_pm->mlock);
		return -EBUSY;
	}

	mutex_unlock(&cam_pm->mlock);

	parklens_apply_i2c_sequence(ctrl, cam_pm, slave_id, setting->i2c_settings, step_count,
				    setting->seq_id);

	if (parklens_slave_done(ctrl, slave_id)) {
		parklens_lock(ctrl);
		parklens_execute_exit(ctrl);
		parklens_unlock(ctrl);
	}

	return 0;
}

int xrisp_parklens_start_ioc(struct xrisp_control_arg *cmd)
{
	struct xrisp_sensor_power_parklens parklens_set;
	struct cam_parklens_ctrl *ctrl;
	struct cam_pm_dev *cam_pm;
	uint16_t cam_id, seq_id;

	if (!cmd)
		return -EINVAL;

	if (cmd->size != sizeof(struct xrisp_sensor_power_parklens)) {
		XRISP_PR_ERROR("cmd size error\n");
		return -EINVAL;
	}

	if (copy_from_user(&parklens_set, u64_to_user_ptr(cmd->handle), cmd->size)) {
		XRISP_PR_ERROR("copy from user failed\n");
		return -EFAULT;
	}

	cam_id = parklens_set.cam_id;
	seq_id = parklens_set.seq_id;

	ctrl = parklens_get_ctrl(cam_id);
	if (!ctrl) {
		XRISP_PR_ERROR("sensor[%d] parklens ctrl get failed\n", cam_id);
		return -ENODEV;
	}

	cam_pm = xrisp_sensor_get_context(cam_id);
	if (!cam_pm) {
		XRISP_PR_ERROR("sensor[%d] cam_pm get failed\n", cam_id);
		return -ENODEV;
	}

	XRISP_PR_DEBUG("sensor[%d] seq_id=%d\n", cam_id, seq_id);

	mutex_lock(&cam_pm->mlock);
	ctrl->seq_id = seq_id;
	mutex_unlock(&cam_pm->mlock);

	return 0;
}

static int parklens_wait_done(struct cam_parklens_ctrl *ctrl)
{
	long ret;
	ktime_t start, end;

	start = ktime_get();
	ret = wait_for_completion_timeout(&ctrl->done_comp,
					  msecs_to_jiffies(CAM_PARKLENS_WAIT_TIMEOUT_MS));
	if (ret) {
		end = ktime_get();
		XRISP_PR_DEBUG("sensor[%d] parklens done in %lld ms\n", ctrl->cam_id,
			       ktime_ms_delta(end, start));
		return 0;
	}

	XRISP_PR_WARN("sensor[%d] parklens timeout\n", ctrl->cam_id);
	return -ETIMEDOUT;
}

int xrisp_sensor_powerup_parklens_set(uint32_t sensor_id)
{
	struct cam_parklens_ctrl *ctrl = parklens_get_ctrl(sensor_id);

	if (!ctrl)
		return 0;

	parklens_lock(ctrl);
	if (atomic_read(&ctrl->state) != PARKLENS_RUNNING) {
		parklens_unlock(ctrl);
		return 0;
	}
	parklens_request_stop(ctrl, PARKLENS_EXIT_SKIP_POWER_UP);
	parklens_unlock(ctrl);

	if (parklens_wait_done(ctrl))
		return PARKLENS_RESULT_FAIL;

	XRISP_PR_INFO("sensor[%d] parklens stopped, skip power up\n", sensor_id);
	return PARKLENS_RESULT_SKIP_POWER_UP;
}

int xrisp_sensor_powerdown_parklens_set(uint32_t sensor_id, struct cam_pm_dev *cam_pm,
					struct cam_power_setting *power_settings,
					uint32_t power_setting_count)
{
	struct cam_parklens_ctrl *ctrl;
	struct cam_power_setting *saved;

	if (!cam_pm || !power_settings || !power_setting_count) {
		XRISP_PR_ERROR("Invalid params\n");
		return -EINVAL;
	}

	ctrl = parklens_get_ctrl(sensor_id);
	if (!ctrl)
		return 0;

	parklens_lock(ctrl);

	if (atomic_read(&ctrl->state) != PARKLENS_RUNNING) {
		XRISP_PR_DEBUG("sensor[%d] parklens not running, sensor powerdown continue\n",
			       sensor_id);
		parklens_unlock(ctrl);
		return 0;
	}

	if (atomic_read(&ctrl->exit_reason) != PARKLENS_EXIT_NONE) {
		XRISP_PR_INFO("sensor[%d] parklens exit_reason(%d) error, powerdown continue\n",
			      sensor_id, atomic_read(&ctrl->exit_reason));
		parklens_unlock(ctrl);
		return 0;
	}

	saved = kmemdup(power_settings, power_setting_count * sizeof(struct cam_power_setting),
			GFP_KERNEL);
	if (!saved) {
		XRISP_PR_ERROR("sensor[%d] save power settings failed\n", sensor_id);
		parklens_request_stop(ctrl, PARKLENS_EXIT_ERROR);
		parklens_unlock(ctrl);
		parklens_wait_done(ctrl);
		return PARKLENS_RESULT_FAIL;
	}

	ctrl->saved_pd.hw_info = cam_pm->hw_info;
	ctrl->saved_pd.gpio_seq = &cam_pm->power_info.gpio_seq;
	ctrl->saved_pd.power_settings = saved;
	ctrl->saved_pd.power_setting_count = power_setting_count;

	atomic_set(&ctrl->exit_reason, PARKLENS_EXIT_DELAY_POWER_DOWN);
	parklens_unlock(ctrl);

	XRISP_PR_INFO("sensor[%d] parklens running, powerdown delayed\n", sensor_id);
	return PARKLENS_RESULT_DELAY_POWER_DOWN;
}

void xrisp_parklens_resources_cleanup(uint32_t sensor_id)
{
	struct cam_parklens_ctrl *ctrl = parklens_get_ctrl(sensor_id);
	bool need_wait = false;

	if (!ctrl)
		return;

	parklens_lock(ctrl);
	if (atomic_read(&ctrl->state) == PARKLENS_RUNNING) {
		need_wait = true;
		ctrl->force_cleanup = true;
		wake_up_all(&ctrl->wq);
	}
	parklens_unlock(ctrl);

	if (need_wait)
		parklens_wait_done(ctrl);
}

static int xrisp_parklens_probe(struct i2c_client *client)
{
	struct cam_parklens_ctrl *ctrl;
	uint32_t sensor_id, slave_id, reg_bits, val_bits;
	int ret;

	if (!i2c_check_functionality(client->adapter, I2C_FUNC_I2C)) {
		XRISP_PR_ERROR("check i2c functionality failed\n");
		return -EIO;
	}

	ret = of_property_read_u32(client->dev.of_node, "sensor-cell", &sensor_id);
	if (ret) {
		XRISP_PR_ERROR("get sensor_id failed, ret=%d\n", ret);
		return ret;
	}
	if (sensor_id >= CAM_SENSOR_NUM_MAX) {
		XRISP_PR_ERROR("sensor_id %d out of range\n", sensor_id);
		return -EINVAL;
	}

	ret = of_property_read_u32(client->dev.of_node, "slave-id", &slave_id);
	if (ret) {
		XRISP_PR_ERROR("sensor[%d] missing slave-id, ret=%d\n", sensor_id, ret);
		return ret;
	}
	if (slave_id >= CAM_PARKLENS_SLAVE_DEV_MAX) {
		XRISP_PR_ERROR("sensor[%d] slave_id %d out of range (max %d)\n", sensor_id,
			       slave_id, CAM_PARKLENS_SLAVE_DEV_MAX);
		return -EINVAL;
	}

	ret = of_property_read_u32(client->dev.of_node, "reg-bits", &reg_bits);
	if (ret) {
		XRISP_PR_ERROR("sensor[%d] missing reg-bits, ret=%d\n", sensor_id, ret);
		return ret;
	}
	ret = of_property_read_u32(client->dev.of_node, "val-bits", &val_bits);
	if (ret) {
		XRISP_PR_ERROR("sensor[%d] missing val-bits, ret=%d\n", sensor_id, ret);
		return ret;
	}

	mutex_lock(&g_parklens_probe_lock);

	ctrl = &g_parklens_ctrl[sensor_id];

	if (ctrl->slaves[slave_id].addr) {
		XRISP_PR_ERROR("sensor[%d:%d] already probed\n", sensor_id, slave_id);
		mutex_unlock(&g_parklens_probe_lock);
		return -EEXIST;
	}

	/* First slave: initialize ctrl */
	if (!ctrl->probe_done) {
		ctrl->cam_id = sensor_id;
		ctrl->adap = client->adapter;
		ctrl->force_cleanup = false;

		init_waitqueue_head(&ctrl->wq);
		init_completion(&ctrl->done_comp);

		atomic_set(&ctrl->state, PARKLENS_IDLE);
		atomic_set(&ctrl->exit_reason, PARKLENS_EXIT_NONE);
		atomic_set(&ctrl->active_slave_num, 0);

		mutex_init(&ctrl->mtx);
	}

	ctrl->slaves[slave_id].addr = client->addr;
	ctrl->slaves[slave_id].reg_bits = reg_bits;
	ctrl->slaves[slave_id].val_bits = val_bits;
	ctrl->slaves[slave_id].running = false;
	ctrl->num_slaves++;

	ctrl->probe_done = true;
	i2c_set_clientdata(client, ctrl);

	mutex_unlock(&g_parklens_probe_lock);

	XRISP_PR_INFO("sensor[%d:%d] parklens probe, addr=0x%x\n", sensor_id, slave_id,
		      client->addr);
	return 0;
}

static void xrisp_parklens_remove(struct i2c_client *client)
{
	struct cam_parklens_ctrl *ctrl = i2c_get_clientdata(client);

	if (!ctrl)
		return;

	mutex_lock(&g_parklens_probe_lock);

	if (--ctrl->num_slaves == 0) {
		xrisp_parklens_resources_cleanup(ctrl->cam_id);
		parklens_clear_saved_pd(&ctrl->saved_pd);
		mutex_destroy(&ctrl->mtx);
		ctrl->probe_done = false;
	}

	mutex_unlock(&g_parklens_probe_lock);

	i2c_set_clientdata(client, NULL);
}

static const struct of_device_id cam_parklens_i2c_of_match_table[] = {
	{ .compatible = "xring,cam-parklens" },
	{}
};
MODULE_DEVICE_TABLE(of, cam_parklens_i2c_of_match_table);

static struct i2c_driver parklens_driver = {
	.driver = {
		.owner = THIS_MODULE,
		.name = "cam-parklens",
		.of_match_table = of_match_ptr(cam_parklens_i2c_of_match_table),
	},
	.probe  = xrisp_parklens_probe,
	.remove = xrisp_parklens_remove,
};

int xrisp_parklens_init(void)
{
	xrisp_ipcm_topic_ops_register(IPCC_TOPIC_PARKLENS, xrisp_parklens_handle);
	return i2c_add_driver(&parklens_driver);
}

void xrisp_parklens_exit(void)
{
	i2c_del_driver(&parklens_driver);
	xrisp_ipcm_topic_ops_unregister(IPCC_TOPIC_PARKLENS);
}
