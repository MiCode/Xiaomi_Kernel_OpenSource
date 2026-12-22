// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#include <linux/gpio/consumer.h>
#include <linux/workqueue.h>
#include <linux/completion.h>
#include <linux/irq.h>
#include <linux/debugfs.h>
#include <linux/of.h>

#include "dsi_display.h"
#include "dsi_connector.h"
#include "dpu_drv.h"
#include "dsi_esd.h"


#define MAX_STRING_LEN 256
#define ESD_CHECK_PERIOD_MS 5000

#if defined(CONFIG_XRING_DPU_DSI_ESD)

/**
 * enum dsi_esd_mode - the esd mode type
 * @DSI_ESD_MODE_ERR_INT: esd check by gpio interruption
 * @DSI_ESD_MODE_REG_READ: esd check by read panel regist
 * @DSI_ESD_MODE_ERR_INT_AND_REG_READ: esd check by gpio interruption & read regist
 * @DSI_ESD_MODE_PANEL_TE: esd check by panel te irq
 * @DSI_ESD_MODE_SW_SUCCESS: for debugfs, always return esd check success
 * @DSI_ESD_MODE_SW_FAILURE: for debugfs, always return esd check falied
 */
enum dsi_esd_mode {
	DSI_ESD_MODE_ERR_INT,
	DSI_ESD_MODE_REG_READ,
	DSI_ESD_MODE_ERR_INT_AND_REG_READ,
	DSI_ESD_MODE_PANEL_TE,
	DSI_ESD_MODE_SW_SUCCESS,
	DSI_ESD_MODE_SW_FAILURE,
	DSI_ESD_MODE_MAX,
};

/**
 * struct dsi_esd_info - the esd info
 * @enable: esd check enable
 * @esd_mode: esd check mode
 * @err_irq_gpio_name: name of the err gpio
 * @err_irq_gpio: the err irq gpio id
 * @err_irq_gpio_flag: the flag of err irq gpio
 * @err_irq_gpio_num: the number of err irq gpio
 * @err_irq: the esd check err irq id
 * @err_irq_enabled: err irq enabled
 * @panel_status_cmd: the cmd set of read panel reg
 * @status_length: the read back panel status lenght
 * @status_length_total: the total read back status length
 * @status_value:  the normal panel status value
 * @status_buf: the read back result buffer
 * @period: the period of read panel status reg
 */
struct dsi_esd_info {
	bool enable;
	enum dsi_esd_mode esd_mode;
	/* err irq */
	const char *err_irq_gpio_name[DSI_ESD_GPIO_MAX];
	struct gpio_desc *err_irq_gpio[DSI_ESD_GPIO_MAX];
	int err_irq_gpio_flag[DSI_ESD_GPIO_MAX];
	int err_irq_gpio_num;
	int err_irq[DSI_ESD_GPIO_MAX];
	bool err_irq_enabled;
	/* status read */
	struct dsi_cmd_set panel_status_cmd;
	u32 *status_length;
	u32 status_length_total;
	u32 *status_value;
	u8 *status_buf;
	u32 period;
};

/**
 * struct dsi_esd - Structure representing ESD protection
 * @display: Pointer to the associated DSI display structure
 * @esd_check_enabled: Flag indicating if ESD checking is enabled
 * @esd_info: Structure containing ESD related information
 * @esd_check_work: Delayed work for ESD checking
 * @panel_recovery_pending: Atomic flag indicating if panel recovery is pending
 */
struct dsi_esd {
	struct dsi_display *display;
	bool esd_check_enabled;
	struct dsi_esd_info esd_info;
	struct delayed_work esd_check_work;
	atomic_t panel_recovery_pending;
};


static int dsi_esd_status_reg_check(struct dsi_display *display);
static char *dsi_esd_mode_name_get(int esd_mode);
static int dsi_esd_irq_parse(struct dsi_display *display,
		struct dsi_esd_info *esd_info, struct device_node *np);
static int dsi_esd_status_cmd_parse(struct dsi_esd_info *esd_info, struct device_node *np);
static int dsi_panel_esd_attack_trigger(struct dsi_panel *panel);
static void dsi_esd_ctrl_init(struct dsi_esd *esd);
static void dsi_esd_ctrl_deinit(struct dsi_esd *esd);


static int dsi_debug_esd_check_mode_show(struct seq_file *s, void *unused)
{
	struct dsi_esd *esd = s->private;
	enum dsi_esd_mode esd_mode;
	int i;

	esd_mode = esd->esd_info.esd_mode;
	seq_puts(s, "Supported esd check mode:\n");
	for (i = 0; i < DSI_ESD_MODE_MAX; ++i)
		seq_printf(s, "%d:%s\n", i, dsi_esd_mode_name_get(i));
	seq_printf(s, "current esd mode: %u\n", esd_mode);
	seq_printf(s, "current esd enabled = %d\n", esd->esd_check_enabled);
	return 0;
}

static int dsi_debug_esd_check_mode_open(struct inode *inode, struct file *file)
{
	return single_open(file, dsi_debug_esd_check_mode_show,
			inode->i_private);
}

static ssize_t dsi_debug_esd_check_mode_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct seq_file *s = file->private_data;
	struct dsi_esd *esd = s->private;
	struct dsi_esd_info *esd_info;
	enum dsi_esd_mode esd_mode;
	struct dsi_display *display;
	struct device_node *np;
	size_t len;
	u8 *buf;
	int ret = 0;

	buf = kzalloc(MAX_STRING_LEN, GFP_KERNEL);
	if (IS_ERR_OR_NULL(buf)) {
		ret = -ENOMEM;
		goto error;
	}

	len = min_t(size_t, count, MAX_STRING_LEN - 1);
	if (copy_from_user(buf, ubuf, len)) {
		DSI_ERROR("writing value is invalid\n");
		ret = -EINVAL;
		goto error;
	}

	buf[len - 1] = '\0';
	display = esd->display;
	esd_info = &esd->esd_info;
	if (!esd_info->enable) {
		DSI_ERROR("esd is disabled, please check your config\n");
		ret = -EINVAL;
		goto error;
	}

	np = display->panel->mipi_device.dev.of_node;
	if (!strcmp(buf, "status_reg_read")) {
		ret = dsi_esd_status_cmd_parse(esd_info, np);
		if (ret) {
			DSI_ERROR("failed to parse esd reg read config, mode unchanged, ret %d\n", ret);
			goto exit;
		}
		esd_mode = DSI_ESD_MODE_REG_READ;
	} else if (!strcmp(buf, "status_err_irq")) {
		ret = dsi_esd_irq_parse(display, esd_info, np);
		if (ret) {
			DSI_ERROR("failed to parse esd irq config, mode unchanged, ret %d\n", ret);
			goto exit;
		}
		esd_mode = DSI_ESD_MODE_ERR_INT;
	} else if (!strcmp(buf, "status_err_irq_and_reg_read")) {
		ret = dsi_esd_irq_parse(display, esd_info, np);
		if (ret) {
			DSI_ERROR("failed to parse esd irq config, mode unchanged, ret %d\n", ret);
			goto exit;
		}

		ret = dsi_esd_status_cmd_parse(esd_info, np);
		if (ret) {
			DSI_ERROR("failed to parse esd reg read config, mode unchanged, ret %d\n", ret);
			goto exit;
		}
		esd_mode = DSI_ESD_MODE_ERR_INT_AND_REG_READ;
	} else if (!strcmp(buf, "status_sw_success")) {
		esd_mode = DSI_ESD_MODE_SW_SUCCESS;
	} else if (!strcmp(buf, "status_sw_failure")) {
		esd_mode = DSI_ESD_MODE_SW_FAILURE;
	} else {
		DSI_ERROR("get invalid esd mode: %s\n", buf);
		goto exit;
	}

	if (esd_info->esd_mode != esd_mode) {
		dsi_esd_ctrl(display, false);
		dsi_esd_ctrl_deinit(esd);
		esd_info->esd_mode = esd_mode;
		dsi_esd_ctrl_init(esd);
		dsi_esd_ctrl(display, true);
		DSI_INFO("switch esd check mode as: %s\n", buf);
	} else {
		DSI_INFO("esd_mode unchanged\n");
	}

exit:
	ret = count;
error:
	kfree(buf);
	return ret;
}

static const struct file_operations dsi_debug_esd_check_mode_fops = {
	.open = dsi_debug_esd_check_mode_open,
	.read = seq_read,
	.write = dsi_debug_esd_check_mode_write,
	.release = single_release,
};

static int dsi_debug_esd_period_show(struct seq_file *s, void *unused)
{
	struct dsi_esd *esd = s->private;

	seq_printf(s, "current esd status check period: %d\n", esd->esd_info.period);
	return 0;
}

static int dsi_debug_esd_period_open(struct inode *inode, struct file *file)
{
	return single_open(file, dsi_debug_esd_period_show,
			inode->i_private);
}

static ssize_t dsi_debug_esd_period_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct seq_file *s = file->private_data;
	struct dsi_esd *esd = s->private;
	u32 period;
	int ret;
	u8 *buf;

	buf = memdup_user(ubuf, count);
	if (IS_ERR(buf))
		return -PTR_ERR(buf);

	ret = kstrtouint(buf, 0, &period);
	if (ret) {
		DSI_ERROR("failed to parse esd check period\n");
		ret = -EINVAL;
		goto error;
	}

	esd->esd_info.period = period;
	DSI_INFO("get new esd check peroid %u\n", esd->esd_info.period);
	ret = count;
error:
	kfree(buf);
	return ret;
}

static const struct file_operations dsi_debug_esd_check_period_fops = {
	.open = dsi_debug_esd_period_open,
	.read = seq_read,
	.write = dsi_debug_esd_period_write,
	.release = single_release,
};

static ssize_t dsi_debug_esd_trigger_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct seq_file *s = file->private_data;
	struct dsi_esd *esd = s->private;
	u32 trigger;
	u8 buf[3] = {0};
	int ret;

	if (copy_from_user(&buf, ubuf, sizeof(buf)))
		return -EFAULT;

	buf[sizeof(buf) - 1] = '\0';

	ret = kstrtouint(buf, 10, &trigger);
	if (ret < 0) {
		DSI_ERROR("invalid trigger value: %s\n", buf);
		ret = -EINVAL;
		goto error;
	}

	if (!trigger) {
		DSI_INFO("the esd check is untriggered, do nothing\n");
		goto exit;
	}

	DSI_INFO("trigger esd check by debugfs\n");
	ret = dsi_panel_esd_attack_trigger(esd->display->panel);
	if (ret) {
		DSI_ERROR("failed to trigger esd attack by debugfs, ret %d\n",
				ret);
		goto error;
	}
exit:
	ret = count;
error:
	return ret;
}

static int dsi_debug_esd_trigger_open(struct inode *inode, struct file *file)
{
	return single_open(file, dsi_debug_esd_check_mode_show, inode->i_private);
}

static const struct file_operations dsi_debug_esd_trigger_fops = {
	.open = dsi_debug_esd_trigger_open,
	.read = seq_read,
	.write = dsi_debug_esd_trigger_write,
	.release = single_release,
};

static ssize_t dsi_debug_panel_dead_notify_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct seq_file *s = file->private_data;
	struct dsi_esd *esd = s->private;
	u32 notify;
	u8 *buf;
	int ret;

	buf = memdup_user(ubuf, count);
	if (IS_ERR(buf))
		return -PTR_ERR(buf);

	ret = kstrtouint(buf, 0, &notify);
	if (ret) {
		DSI_ERROR("failed to parse notify status\n");
		ret = -EINVAL;
		goto error;
	}

	if (!esd->display) {
		DSI_ERROR("display is null\n");
		ret = -EINVAL;
		goto error;
	}
	if (notify)
		dsi_panel_dead_notify(esd->display);
	else
		DSI_INFO("notify status = 0\n");

	ret = count;
error:
	kfree(buf);
	return ret;
}

static int dsi_debug_panel_dead_notify_show(struct seq_file *s, void *unused)
{
	struct dsi_esd *esd = s->private;
	struct dsi_panel *panel;

	panel = esd->display->panel;
	seq_printf(s, "panel status: %s\n", atomic_read(&panel->panel_dead) ? "dead" : "alive");
	return 0;
}

static int dsi_debug_panel_dead_notify_open(struct inode *inode, struct file *file)
{
	return single_open(file, dsi_debug_panel_dead_notify_show,
		inode->i_private);
}

static const struct file_operations dsi_debug_panel_dead_notify_fops = {
	.open = dsi_debug_panel_dead_notify_open,
	.read = seq_read,
	.write = dsi_debug_panel_dead_notify_write,
	.release = single_release,
};

static ssize_t dsi_debug_panel_te_check_write(struct file *file,
		const char __user *ubuf, size_t count, loff_t *ppos)
{
	struct seq_file *s = file->private_data;
	struct dsi_esd *esd = s->private;
	struct dsi_display *display;
	u32 need_check;
	u8 *buf;
	int ret;

	buf = memdup_user(ubuf, count);
	if (IS_ERR(buf))
		return -PTR_ERR(buf);

	ret = kstrtouint(buf, 0, &need_check);
	if (ret) {
		DSI_ERROR("failed to parse need_check status\n");
		ret = -EINVAL;
		goto error;
	}

	display = esd->display;
	if (!display) {
		DSI_ERROR("display is null\n");
		ret = -EINVAL;
		goto error;
	}

	if (need_check)
		dsi_panel_te_check(esd->display->panel);
	else
		DSI_INFO("need_check = 0\n");


	ret = count;
error:
	kfree(buf);
	return ret;
}

static int dsi_debug_panel_te_check_show(struct seq_file *s, void *unused)
{
	struct dsi_esd *esd = s->private;
	struct dsi_panel_info *panel_info;

	panel_info = &esd->display->panel->panel_info;
	DSI_INFO("panel type: %s\n",
			panel_info->host_info.ctrl_mode == DSI_CMD_MODE ? "command" : "video");
	seq_printf(s, "panel%s support te check\n",
			panel_info->host_info.ctrl_mode ? "" : " not");
	return 0;
}

static int dsi_debug_panel_te_check_open(struct inode *inode, struct file *file)
{
	return single_open(file, dsi_debug_panel_te_check_show, inode->i_private);
}

static const struct file_operations dsi_debug_panel_te_check_fops = {
	.open = dsi_debug_panel_te_check_open,
	.read = seq_read,
	.write = dsi_debug_panel_te_check_write,
	.release = single_release,
};

int dsi_esd_debugfs_create(struct dsi_display *display, struct dentry *root)
{
	int ret = 0;
	struct dentry *file;
	struct dsi_esd *esd;

	if (unlikely(!display || !display->esd)) {
		DSI_ERROR("invalid parameters\n");
		return -EINVAL;
	}

	esd = display->esd;

	file = debugfs_create_file("esd_check_mode", 0644,
			root, esd, &dsi_debug_esd_check_mode_fops);
	if (!file) {
		DSI_ERROR("failed to create esd_check_mode\n");
		ret = PTR_ERR(file);
		goto error;
	}

	file = debugfs_create_file("esd_check_period_ms", 0644,
			root, esd, &dsi_debug_esd_check_period_fops);
	if (!file) {
		DSI_ERROR("failed to create esd_check_period_ms\n");
		ret = PTR_ERR(file);
		goto error;
	}

	file = debugfs_create_file("esd_trigger", 0644,
			root, esd, &dsi_debug_esd_trigger_fops);
	if (!file) {
		DSI_ERROR("failed to create esd_trigger\n");
		ret = PTR_ERR(file);
		goto error;
	}

	file = debugfs_create_file("panel_dead_notify", 0644,
			root, esd, &dsi_debug_panel_dead_notify_fops);
	if (!file) {
		DSI_ERROR("failed to create panel_dead_notify\n");
		ret = PTR_ERR(file);
		goto error;
	}

	file = debugfs_create_file("panel_te_check", 0644,
			root, esd, &dsi_debug_panel_te_check_fops);
	if (!file) {
		DSI_ERROR("failed to create panel_te_check\n");
		ret = PTR_ERR(file);
		goto error;
	}

error:
	return ret;
}

static char *dsi_esd_mode_name_get(int esd_mode)
{
	switch (esd_mode) {
	case DSI_ESD_MODE_ERR_INT:
		return "err_int";
	case DSI_ESD_MODE_REG_READ:
		return "reg_read";
	case DSI_ESD_MODE_ERR_INT_AND_REG_READ:
		return "err_int_and_reg_read";
	case DSI_ESD_MODE_PANEL_TE:
		return "panel_te";
	case DSI_ESD_MODE_SW_SUCCESS:
		return "always_success";
	case DSI_ESD_MODE_SW_FAILURE:
		return "always_failure";
	default:
		return "invalid ESD mode";
	}
}

void dsi_esd_recovery_state_clear(struct dsi_esd *esd)
{
	atomic_set(&esd->panel_recovery_pending, 0);
}

static int dsi_esd_panel_status_read(struct dsi_esd *esd, int port_index)
{
	struct dsi_esd_info *esd_info;
	struct dsi_cmd_set *cmd_set;
	struct dsi_cmd_desc *cmds;
	int i, ret = 0, index = 0;

	esd_info = &esd->esd_info;
	cmd_set = &esd_info->panel_status_cmd;
	cmds = cmd_set->cmds;

	for (i = 0; i < cmd_set->num_cmds; ++i) {
		cmds[i].msg.flags |= MIPI_DSI_MSG_UNICAST_COMMAND;
		cmds[i].port_index = port_index;
		cmds[i].msg.rx_buf = esd_info->status_buf + index;
		cmds[i].msg.rx_len = esd_info->status_length[i];
		if (esd_info->panel_status_cmd.cmd_state == DSI_CMD_SET_STATE_LP)
			cmds[i].msg.flags |= MIPI_DSI_MSG_USE_LPM;

		index += esd_info->status_length[i];
	}

	ret = dsi_cmd_set_send(esd->display, cmd_set->type, cmd_set, USE_CPU);
	if (ret)
		DSI_ERROR("failed to read panel status, ret %d\n", ret);

	for (i = 0; i < index; ++i)
		DSI_DEBUG("get panel status[%d] = 0x%x\n", i, esd_info->status_buf[i]);

	return ret;
}

static bool dsi_esd_panel_status_validate(struct dsi_esd *esd)
{
	struct dsi_esd_info *esd_info;
	int i;

	esd_info = &esd->esd_info;

	for (i = 0; i < esd_info->status_length_total; ++i) {
		DSI_DEBUG("status_buf[%d] = 0x%x, status_value[%d] = 0x%x\n",
				i, esd_info->status_buf[i],
				i, esd_info->status_value[i]);
		if (esd_info->status_buf[i] != esd_info->status_value[i]) {
			DSI_ERROR("status value validate failed, 0x%x, 0x%x\n",
					esd_info->status_buf[i],
					esd_info->status_value[i]);
			return false;
		}
	}

	return true;
}

static int dsi_panel_esd_attack_trigger(struct dsi_panel *panel)
{
	struct reset_ctrl *reset_ctrl;

	if (!panel) {
		DSI_ERROR("get invalid parameter, %pK", panel);
		return -EINVAL;
	}

	if (!dsi_panel_initialized(panel)) {
		DSI_INFO("panel is uninitialized, do nothing\n");
		return 0;
	}

	reset_ctrl = &panel->panel_info.reset_ctrl;

	if (IS_ERR_OR_NULL(reset_ctrl->gpio)) {
		DSI_ERROR("get invalid reset gpio %pK\n", reset_ctrl->gpio);
		return -EINVAL;
	}

	gpiod_set_value(reset_ctrl->gpio, 0);
	DSI_INFO("trigger esd attack by pull down the reset gpio output\n");
	return 0;
}

static int dsi_esd_status_check(struct dsi_display *display)
{
	struct dsi_esd *esd;
	struct dsi_esd_info *esd_info;
	struct dsi_panel *panel;
	int ret = 0;

	if (unlikely(!display)) {
		DSI_ERROR("get invalid parameter, %pK", display);
		return -EINVAL;
	}

	esd = display->esd;
	panel = display->panel;
	if (unlikely(!esd->esd_check_enabled)) {
		DSI_INFO("%s-display esd check is disabled\n",
				dsi_display_type_name_get(display));
		return 0;
	}
	dsi_panel_lock(panel);

	if (atomic_read(&esd->panel_recovery_pending)) {
		DSI_INFO("%s display already in panel_recovery_pending\n",
				dsi_display_type_name_get(display));
		goto exit_with_release_panel_lock;
	}

	if (!dsi_panel_initialized(panel)) {
		DSI_DEBUG("panel is uninitialized\n");
		goto exit_with_release_panel_lock;
	}

	esd_info = &esd->esd_info;
	if ((esd_info->esd_mode == DSI_ESD_MODE_SW_SUCCESS) ||
			dsi_panel_is_fake(panel)) {
		DSI_DEBUG("sw_success esd mode or fake panel\n");
		ret = 0;
		goto exit_with_release_panel_lock;
	}

	if (esd_info->esd_mode == DSI_ESD_MODE_SW_FAILURE) {
		DSI_INFO("sw_failure esd mode\n");
		ret = -EINVAL;
		goto exit_with_release_panel_lock;
	}

	DSI_DEBUG("%s display esd check begin\n", dsi_display_type_name_get(display));

	ret = dsi_esd_status_reg_check(display);
	if (!ret) {
		DSI_DEBUG("%s display status reg check success\n",
				dsi_display_type_name_get(display));
	} else if (ret == -EPERM) {
		DSI_WARN("%s read back is not in correct state, pls retry\n",
				dsi_display_type_name_get(display));
		ret = 0;
	} else if (!is_support_te_check(display->panel)) {
		DSI_ERROR("%s display status reg check failed\n",
				dsi_display_type_name_get(display));
		atomic_set(&esd->panel_recovery_pending, 1);
	} else {
		DSI_ERROR("%s display status reg check failed, recheck te\n",
				dsi_display_type_name_get(display));
		ret = __dsi_panel_te_check(display->panel);
		if (ret) {
			DSI_ERROR("%s display double check te failed\n",
					dsi_display_type_name_get(display));
			atomic_set(&esd->panel_recovery_pending, 1);
		}
	}

exit_with_release_panel_lock:
	dsi_panel_unlock(panel);
	return ret;
}

static void dsi_esd_work_ctrl(struct dsi_esd *esd, bool enable)
{
	u32 period;

	if (enable) {
		period = esd->esd_info.period;
		schedule_delayed_work(&esd->esd_check_work, msecs_to_jiffies(period));
	} else {
		cancel_delayed_work_sync(&esd->esd_check_work);
	}
}

static int dsi_esd_status_reg_check(struct dsi_display *display)
{
	int port_index, ret;

	display_for_each_active_port(port_index, display) {
		/* read panel status register in port i */
		ret = dsi_esd_panel_status_read(display->esd, port_index);
		if (ret) {
			DSI_ERROR("failed to read status reg on port %d\n", port_index);
			return ret;
		}

		/* validate the read back result */
		ret = dsi_esd_panel_status_validate(display->esd);
		if (!ret) {
			DSI_ERROR("validate read back result failed on port %d\n", port_index);
			ret = -EINVAL;
			return ret;
		}
	}

	DSI_DEBUG("status reg check success\n");
	return 0;
}

static void dsi_esd_check_work(struct work_struct *work)
{
	struct dsi_esd *esd;
	struct dsi_display *display;
	u32 period;
	int ret;

	esd = container_of(to_delayed_work(work),
			struct dsi_esd, esd_check_work);
	if (unlikely(!esd)) {
		DSI_ERROR("failed to get esd\n");
		return;
	}

	display = esd->display;
	ret = dsi_esd_status_check(display);
	if (ret) {
		dsi_panel_dead_notify(display);
		return;
	}

	DSI_DEBUG("status reg check success, just returned\n");
	period = esd->esd_info.period;
	DSI_DEBUG("%s display esd check success period: %d\n",
			dsi_display_type_name_get(display), period);
	schedule_delayed_work(&display->esd->esd_check_work,
			msecs_to_jiffies(period));
}

static irqreturn_t dsi_esd_irq_handle(int irq, void *data)
{
	struct dsi_esd *esd = (struct dsi_esd *)data;
	struct dsi_panel *panel;
	struct dsi_display *display;

	display = esd->display;
	panel = display->panel;
	DSI_ERROR("[%s] esd irq %d is triggered\n", panel->panel_info.name, irq);
	if (unlikely(!esd || !esd->display)) {
		DSI_ERROR("invalid parameter\n");
		return IRQ_HANDLED;
	}

	if (unlikely(!esd->esd_check_enabled)) {
		DSI_INFO("%s-display esd check is disabled\n",
				dsi_display_type_name_get(display));
		return IRQ_HANDLED;
	}
	dsi_esd_ctrl(display, false);
	dsi_panel_lock(panel);
	if (!dsi_panel_initialized(panel)) {
		DSI_WARN("panel is uninitialized, skip notify\n");
		goto exit_with_release_lock;
	}

	if (atomic_read(&esd->panel_recovery_pending)) {
		DSI_INFO("already in esd recovery process, returned\n");
		goto exit_with_release_lock;
	}

	if (!atomic_read(&panel->panel_dead)) {
		atomic_set(&esd->panel_recovery_pending, 1);
		DSI_DEBUG("panel first dead\n");
	} else {
		DSI_INFO("display%d already dead, skip notify\n",
				display->display_type);
		goto exit_with_release_lock;
	}

	DSI_DEBUG("panel get esd attack\n");
	dsi_panel_dead_notify(display);
exit_with_release_lock:
	dsi_panel_unlock(panel);
	return IRQ_HANDLED;
}

static int dsi_esd_irq_ctrl(struct dsi_esd *esd, bool enable)
{
	struct dsi_esd_info *esd_info;
	int i;

	if (unlikely(!esd)) {
		DSI_ERROR("invalid parameter\n");
		return -EINVAL;
	}

	esd_info = &esd->esd_info;
	if (enable == esd_info->err_irq_enabled)
		return 0;

	for (i = 0; i < esd_info->err_irq_gpio_num; ++i) {
		if (enable) {
			enable_irq_wake(esd_info->err_irq[i]);
			enable_irq(esd_info->err_irq[i]);
			DSI_DEBUG("%s is enabled\n",
					esd_info->err_irq_gpio_name[i]);
		} else {
			disable_irq_wake(esd_info->err_irq[i]);
			disable_irq_nosync(esd_info->err_irq[i]);
			DSI_DEBUG("%s is disabled\n",
					esd_info->err_irq_gpio_name[i]);
		}
	}
	esd_info->err_irq_enabled = enable;

	return 0;
}

static void dsi_esd_irq_init(struct dsi_esd *esd)
{
	struct dsi_esd_info *esd_info;
	int i, ret = 0;

	if (unlikely(!esd))
		return;

	esd_info = &esd->esd_info;
	for (i = 0; i < esd_info->err_irq_gpio_num; ++i) {
		if (IS_ERR_OR_NULL(esd_info->err_irq_gpio[i])) {
			DSI_ERROR("%s is invalid\n",
					esd_info->err_irq_gpio_name[i]);
			continue;
		}

		ret = request_threaded_irq(esd_info->err_irq[i],
				NULL, dsi_esd_irq_handle,
				esd_info->err_irq_gpio_flag[i],
				esd_info->err_irq_gpio_name[i],
				esd);
		if (ret) {
			DSI_ERROR("failed regist %s, ret: %d\n",
					esd_info->err_irq_gpio_name[i], ret);
		} else {
			DSI_DEBUG("success regist %s\n",
					esd_info->err_irq_gpio_name[i]);
			disable_irq(esd_info->err_irq[i]);
		}
	}
}

static void dsi_esd_irq_deinit(struct dsi_esd *esd)
{
	struct dsi_esd_info *esd_info;
	int i;

	if (unlikely(!esd))
		return;

	esd_info = &esd->esd_info;
	for (i = 0; i < esd_info->err_irq_gpio_num; ++i) {
		if (IS_ERR_OR_NULL(esd_info->err_irq_gpio[i])) {
			DSI_ERROR("%s is invalid\n",
					esd_info->err_irq_gpio_name[i]);
			continue;
		}

		free_irq(esd_info->err_irq[i], esd);
	}
}

void dsi_esd_ctrl(struct dsi_display *display, bool enable)
{
	struct dsi_esd *esd;
	struct dsi_esd_info *esd_info;

	if (unlikely(!display || !display->esd)) {
		DSI_ERROR("get invalid parameter\n");
		return;
	}

	esd = display->esd;
	esd_info = &esd->esd_info;
	if (!esd_info->enable) {
		DSI_DEBUG("esd is disabled return\n");
		return;
	}

	dsi_panel_lock(display->panel);
	if (enable == esd->esd_check_enabled) {
		DSI_INFO("%s display esd check is already %s\n",
				dsi_display_type_name_get(display),
				enable ? "enabled" : "disabled");
		goto exit_with_release_lock;
	}

	if (enable && !dsi_panel_initialized(display->panel)) {
		DSI_INFO("panel is uninitialized, failed to enable esd\n");
		goto exit_with_release_lock;
	}

	switch (esd_info->esd_mode) {
	case DSI_ESD_MODE_ERR_INT:
		dsi_esd_irq_ctrl(esd, enable);
		break;
	case DSI_ESD_MODE_ERR_INT_AND_REG_READ:
		dsi_esd_irq_ctrl(esd, enable);
		dsi_esd_work_ctrl(esd, enable);
		break;
	case DSI_ESD_MODE_SW_SUCCESS:
	case DSI_ESD_MODE_SW_FAILURE:
	case DSI_ESD_MODE_PANEL_TE:
	case DSI_ESD_MODE_REG_READ:
		dsi_esd_work_ctrl(esd, enable);
		break;
	default:
		DSI_ERROR("get invalid esd mode %d\n", esd_info->esd_mode);
	}

	esd->esd_check_enabled = enable;

exit_with_release_lock:
	dsi_panel_unlock(display->panel);
	DSI_DEBUG("%s display esd mode %s %s success\n",
			dsi_display_type_name_get(display),
			dsi_esd_mode_name_get(esd_info->esd_mode),
			enable ? "enable" : "disable");
}

static void dsi_esd_ctrl_init(struct dsi_esd *esd)
{
	struct dsi_esd_info *esd_info;

	if (unlikely(!esd))
		return;

	esd_info = &esd->esd_info;
	if (!esd_info->enable) {
		DSI_DEBUG("esd is disabled return\n");
		return;
	}

	switch (esd_info->esd_mode) {
	case DSI_ESD_MODE_SW_SUCCESS:
	case DSI_ESD_MODE_SW_FAILURE:
	case DSI_ESD_MODE_PANEL_TE:
	case DSI_ESD_MODE_REG_READ:
		INIT_DELAYED_WORK(&esd->esd_check_work, dsi_esd_check_work);
		break;
	case DSI_ESD_MODE_ERR_INT:
		dsi_esd_irq_init(esd);
		break;
	case DSI_ESD_MODE_ERR_INT_AND_REG_READ:
		INIT_DELAYED_WORK(&esd->esd_check_work, dsi_esd_check_work);
		dsi_esd_irq_init(esd);
		break;
	default:
		DSI_ERROR("invalid esd mode: %s\n",
				dsi_esd_mode_name_get(esd_info->esd_mode));
	}
}

static void dsi_esd_ctrl_deinit(struct dsi_esd *esd)
{
	struct dsi_esd_info *esd_info;

	if (unlikely(!esd))
		return;

	esd_info = &esd->esd_info;
	if (!esd_info->enable) {
		DSI_DEBUG("esd is disabled return\n");
		return;
	}

	switch (esd_info->esd_mode) {
	case DSI_ESD_MODE_ERR_INT:
	case DSI_ESD_MODE_ERR_INT_AND_REG_READ:
		dsi_esd_irq_deinit(esd);
		break;
	default:
		break;
	}
}

static int dsi_esd_mode_parse(struct dsi_esd_info *esd_info, struct device_node *np)
{
	const char *mode;
	int ret;

	ret = of_property_read_string(np, "dsi-panel-esd-mode",
			(const char **)&mode);
	if (ret) {
		DSI_ERROR("failed to parse esd check mode\n");
		return ret;
	}

	if (!strcmp(mode, "err_int")) {
		esd_info->esd_mode = DSI_ESD_MODE_ERR_INT;
	} else if (!strcmp(mode, "reg_read")) {
		esd_info->esd_mode = DSI_ESD_MODE_REG_READ;
	} else if (!strcmp(mode, "panel_te")) {
		esd_info->esd_mode = DSI_ESD_MODE_PANEL_TE;
	} else if (!strcmp(mode, "err_int_and_reg_read")) {
		esd_info->esd_mode = DSI_ESD_MODE_ERR_INT_AND_REG_READ;
	} else {
		DSI_ERROR("get invalid esd check mode: %s\n", mode);
		return -EINVAL;
	}

	DSI_DEBUG("get esd mode %s, %d\n", mode, esd_info->esd_mode);
	return 0;
}

static int dsi_esd_err_irq_parse(struct dsi_display *display,
		struct gpio_desc **desc, int *flags,
		int *err_irq, const char *gpio_name,
		const char *gpio_flag_name, struct device_node *np)
{
	int ret = 0;

	*desc = devm_gpiod_get(&display->panel->mipi_device.dev, gpio_name, GPIOD_ASIS);
	ret = of_property_read_u32(np, gpio_flag_name, flags);
	if (!IS_ERR_OR_NULL(*desc) && !ret) {
		*err_irq = gpiod_to_irq(*desc);
		gpiod_direction_input(*desc);
	} else {
		return ret;
	}

	DSI_DEBUG("get error irq gpio: %pK, flag: 0x%x\n", *desc, *flags);
	return ret;
}

static int dsi_esd_irq_parse(struct dsi_display *display,
		struct dsi_esd_info *esd_info, struct device_node *np)
{
	const char *gpio_0_name = "dsi-panel-esd-err-irq-0";
	const char *gpio_1_name = "dsi-panel-esd-err-irq-1";
	const char *gpio_0_flag_name = "dsi-panel-esd-err-irq-0-flag";
	const char *gpio_1_flag_name = "dsi-panel-esd-err-irq-1-flag";
	int index = 0;
	int ret;

	if (!IS_ERR_OR_NULL(esd_info->err_irq_gpio[0])) {
		DSI_DEBUG("err irq gpio already parsed\n");
		return 0;
	}

	ret = dsi_esd_err_irq_parse(display, &(esd_info->err_irq_gpio[index]),
			&esd_info->err_irq_gpio_flag[index],
			&esd_info->err_irq[index],
			gpio_0_name, gpio_0_flag_name, np);
	if (ret) {
		DSI_ERROR("fialed to parse %s err irq gpio\n", gpio_0_name);
		goto error;
	}

	esd_info->err_irq_gpio_name[index] = gpio_0_name;
	++index;
	ret = dsi_esd_err_irq_parse(display, &(esd_info->err_irq_gpio[index]),
			&esd_info->err_irq_gpio_flag[index],
			&esd_info->err_irq[index],
			gpio_1_name, gpio_1_flag_name, np);
	if (ret) {
		DSI_DEBUG("%s err irq gpio no used\n", gpio_1_name);
		ret = 0;
		goto error;
	}

	esd_info->err_irq_gpio_name[index] = gpio_1_name;
	++index;
	DSI_DEBUG("get %d err irq config success\n", index);
error:
	esd_info->err_irq_gpio_num = index;
	return ret;
}

static int dsi_esd_status_parse(const char *status_name,
		u32 **status, u32 target_len, struct device_node *np)
{
	u32 length;
	int ret;
	int i;

	length = of_property_count_u32_elems(np, status_name);
	if (length != target_len) {
		DSI_ERROR("get unmatch size, length %d, target_len %d\n",
				length, target_len);
		return -EINVAL;
	}

	*status = kcalloc(length, sizeof(u32), GFP_KERNEL);
	if (!(*status)) {
		DSI_ERROR("failed to alloc memory for %s\n", status_name);
		return -ENOMEM;
	}

	ret = of_property_read_u32_array(np, status_name,
			*status, length);
	if (ret) {
		DSI_ERROR("failed to read %s array\n", status_name);
		goto error;
	}

	DSI_DEBUG("get %s\n", status_name);
	for (i = 0; i < target_len; ++i)
		DSI_DEBUG("target status[%d] 0x%x\n", i, (*status)[i]);

	return 0;
error:
	kfree(*status);
	*status = NULL;
	return ret;
}

static int dsi_esd_status_cmd_parse(struct dsi_esd_info *esd_info,
		struct device_node *np)
{
	u32 status_length_total;
	int ret, i;

	/* default 5s, may updated when debugfs is config esd priod */
	esd_info->period = ESD_CHECK_PERIOD_MS;

	ret = dsi_panel_cmd_single_parse(&esd_info->panel_status_cmd,
			DSI_CMD_SET_PANEL_STATUS, np);
	if (ret) {
		DSI_ERROR("failed to parse cmd set %s",
				dsi_panel_cmd_set_name_get(DSI_CMD_SET_PANEL_STATUS));
		return -EINVAL;
	}

	ret = dsi_esd_status_parse("dsi-panel-status-length",
			&esd_info->status_length,
			esd_info->panel_status_cmd.num_cmds, np);
	if (ret) {
		DSI_ERROR("invalid panel status length\n");
		goto error_with_release_status_cmd_set;
	}

	status_length_total = 0;
	for (i = 0; i < esd_info->panel_status_cmd.num_cmds; ++i)
		status_length_total += esd_info->status_length[i];
	if (!status_length_total) {
		DSI_ERROR("invalid status_length_total\n");
		goto error_with_release_status_len;
	}
	DSI_DEBUG("get status_length_total %d\n", status_length_total);

	ret = dsi_esd_status_parse("dsi-panel-status-value",
			&esd_info->status_value,
			status_length_total, np);
	if (ret) {
		DSI_ERROR("invalid dsi-panel-status-value\n");
		goto error_with_release_status_len;
	}

	esd_info->status_buf = kcalloc(status_length_total,
			sizeof(unsigned char), GFP_KERNEL);
	esd_info->status_length_total = status_length_total;

	DSI_DEBUG("get esd reg read config success\n");
	return 0;

error_with_release_status_len:
	kfree(esd_info->status_length);
error_with_release_status_cmd_set:
	dsi_panel_cmds_free(&esd_info->panel_status_cmd);
	return ret;
}

static int dsi_esd_info_parse(struct dsi_display *display, struct dsi_esd_info *esd_info, struct device_node *np)
{
	int ret;

	esd_info->enable = of_property_read_bool(np, "dsi-panel-esd-check-enable");

	/* Requires te gpio to differentiate the miss te problem caused by AP/panel */

	if (!esd_info->enable) {
		DSI_INFO("esd check is diabled\n");
		return 0;
	}

	ret = dsi_esd_mode_parse(esd_info, np);
	if (ret) {
		DSI_ERROR("failed to parse esd mode\n");
		goto error;
	}

	/* parse all esd check mode info to support mode switch in debugfs */
	if (esd_info->esd_mode == DSI_ESD_MODE_ERR_INT ||
			esd_info->esd_mode == DSI_ESD_MODE_ERR_INT_AND_REG_READ) {
		ret = dsi_esd_irq_parse(display, esd_info, np);
		if (ret)
			DSI_ERROR("failed to parse esd gpio info\n");
	}

	if (esd_info->esd_mode == DSI_ESD_MODE_REG_READ ||
			esd_info->esd_mode == DSI_ESD_MODE_ERR_INT_AND_REG_READ) {
		ret = dsi_esd_status_cmd_parse(esd_info, np);
		if (ret)
			DSI_ERROR("failed to parse esd reg read info\n");
	}

	return 0;

error:
	return ret;
}

int dsi_esd_init(struct dsi_display *display, struct device_node *np)
{
	struct dsi_esd *esd;
	struct dsi_esd_info *esd_info;
	int ret;

	if (unlikely(!display) || unlikely(!np)) {
		DSI_ERROR("invalid parameters\n");
		return -EINVAL;
	}

	esd = kzalloc(sizeof(*esd), GFP_KERNEL);
	esd_info = &esd->esd_info;
	ret = dsi_esd_info_parse(display, esd_info, np);
	if (ret) {
		DSI_ERROR("failed to parse esd info\n");
		goto error;
	}
	esd->display = display;
	display->esd = esd;

	/* disable esd check untile the hwc is ready */
	esd->esd_check_enabled = false;

	dsi_esd_ctrl_init(esd);

	DSI_DEBUG("init esd check mode %s success\n",
			dsi_esd_mode_name_get(esd_info->esd_mode));

	return 0;

error:
	kfree(esd);
	display->esd = NULL;

	return ret;
}

void dsi_esd_deinit(struct dsi_display *display)
{
	struct dsi_esd_info *esd_info;

	if (unlikely(!display || !display->esd))
		return;

	dsi_esd_ctrl(display, false);

	dsi_esd_ctrl_deinit(display->esd);

	esd_info = &display->esd->esd_info;
	kfree(esd_info->status_length);
	kfree(esd_info->status_value);
	kfree(esd_info->status_buf);

	kfree(display->esd);
	display->esd = NULL;
}

#endif /* CONFIG_XRING_DPU_DSI_ESD */
