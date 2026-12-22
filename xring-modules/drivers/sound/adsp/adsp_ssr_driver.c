// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2016-2021, The Linux Foundation. All rights reserved.
 */

#include <linux/vmalloc.h>
#include <linux/clk.h>
#include <linux/delay.h>
#include <linux/gpio.h>
#include <linux/of_gpio.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/io.h>
#include <linux/module.h>
#include <linux/input.h>
#include <linux/interrupt.h>
#include <linux/of_device.h>
#include <linux/of.h>
#include <linux/of_irq.h>
#include <linux/proc_fs.h>
#include <linux/version.h>
#include <linux/workqueue.h>
#include <soc/xring/ipc/xr_rproc.h>
#include <soc/xring/ipc/xr_ipc_prot.h>
#include <dt-bindings/xring/platform-specific/ipc_resource.h>
#include <dt-bindings/xring/platform-specific/ipc_tags_lpctrl_ap.h>
#include <dt-bindings/xring/platform-specific/dfx_memory_layout.h>
#include "adsp_boot_driver.h"
#include "adsp_ssr_driver.h"
#include "xr-acore.h"
#include "xr-audio-ipc.h"
#include "xr-audio-log.h"
#include "xr-audio-mailbox.h"
#include "xr-common-ctrl.h"

static struct xr_adsp_ssr_dev g_adsp_ssr_dev;

void *get_adsp_ssr_dev(void)
{
	return (void *)&g_adsp_ssr_dev;
}

int get_adsp_reset_switch(void)
{
	return g_adsp_ssr_dev.reset_switch;
}

void set_adsp_reset_switch(bool enable)
{
	g_adsp_ssr_dev.reset_switch = enable;
}

bool get_adsp_reset_process(void)
{
	return g_adsp_ssr_dev.adsp_reset_process;
}

static void adsp_recovery_init(void)
{
	atomic_set(&g_adsp_ssr_dev.ssr_client.ac_num, 0);
	INIT_LIST_HEAD(&g_adsp_ssr_dev.ssr_client.ac_list);
	mutex_init(&g_adsp_ssr_dev.ssr_client.list_lock);
}

static int xr_adsp_uevent_notify_user(const char *euvent_info)
{
	struct device *dev = &g_adsp_ssr_dev.pdev->dev;
	char buf[ADSP_SSR_UEVENT_BUF_MAXLEN];
	char *envp_ext[2];

	memset(buf, 0, sizeof(buf));
	snprintf(buf, ADSP_SSR_UEVENT_BUF_MAXLEN, "audio_ssr=%s", euvent_info);
	envp_ext[0] = buf;
	envp_ext[1] = NULL;
	kobject_uevent_env(&dev->kobj, KOBJ_CHANGE, envp_ext);
	AUD_LOG_INFO(AUD_DSP, "uevent notify: %s", envp_ext[0]);
	return 0;
}

int adsp_ssr_pre_recovery(void)
{
	struct adsp_ssr_action *ssr_action = NULL;
	int user_fixed = 0;
	int index = 0;

	AUD_LOG_INFO(AUD_DSP, "adsp ssr pre recovery enter");

	mutex_lock(&g_adsp_ssr_dev.ssr_client.list_lock);

	if (atomic_read(&g_adsp_ssr_dev.ssr_client.ac_num) == 0) {
		AUD_LOG_DBG(AUD_DSP, "no action need to done");
		mutex_unlock(&g_adsp_ssr_dev.ssr_client.list_lock);
		return 0;
	}

	list_for_each_entry(ssr_action, &g_adsp_ssr_dev.ssr_client.ac_list, action_list) {
		if ((ssr_action == NULL) || (ssr_action->ops == NULL)) {
			AUD_LOG_INFO(AUD_DSP, "ssr_action is NULL or ssr_action_ops is NULL");
			continue;
		}
		if (ssr_action->ops->pre_recovery)
			ssr_action->ops->pre_recovery(ssr_action->priv);
	}

	mutex_unlock(&g_adsp_ssr_dev.ssr_client.list_lock);

	xr_adsp_reset_done_set(user_fixed);

	/*reset ipc fifo*/
	g_adsp_ssr_dev.ssr_ipc->ops->reset(NULL);

	xr_adsp_uevent_notify_user(ADSP_UEVENT_RESET_OPEN);

	user_fixed = xr_adsp_reset_done_query();
	while (!user_fixed) {
		usleep_range(1000, 2000);
		index++;

		user_fixed = xr_adsp_reset_done_query();
		if (index >= 5000) {
			AUD_LOG_ERR(AUD_DSP, "hal process adsp assert timeout");
			return -EAGAIN;
		}
	}

	AUD_LOG_INFO(AUD_DSP, "adsp ssr pre recovery exit");
	return 0;
}

int adsp_ssr_post_recovery(void)
{
	struct adsp_ssr_action *ssr_action = NULL;

	AUD_LOG_INFO(AUD_DSP, "adsp ssr post recovery enter");

	mutex_lock(&g_adsp_ssr_dev.ssr_client.list_lock);
	if (atomic_read(&g_adsp_ssr_dev.ssr_client.ac_num) == 0) {
		AUD_LOG_DBG(AUD_DSP, "no action need to done");
		mutex_unlock(&g_adsp_ssr_dev.ssr_client.list_lock);
		return 0;
	}

	list_for_each_entry(ssr_action, &g_adsp_ssr_dev.ssr_client.ac_list, action_list) {
		if ((ssr_action == NULL) || (ssr_action->ops == NULL)) {
			AUD_LOG_INFO(AUD_DSP, "ssr_action is NULL or ssr_action_ops is NULL");
			continue;
		}
		if (ssr_action->ops->post_recovery)
			ssr_action->ops->post_recovery(ssr_action->priv);
	}
	mutex_unlock(&g_adsp_ssr_dev.ssr_client.list_lock);

	xr_adsp_uevent_notify_user(ADSP_UEVENT_RESET_CLOSE);
	g_adsp_ssr_dev.adsp_reset_process = false;

	AUD_LOG_INFO(AUD_DSP, "adsp ssr post recovery exit");
	return 0;
}

struct adsp_ssr_action *xr_adsp_ssr_register(struct recovery_ops *ops, void *priv)
{
	struct adsp_ssr_action *ssr_action = NULL;

	ssr_action = kzalloc(sizeof(struct adsp_ssr_action), GFP_KERNEL);
	if (!ssr_action) {
		AUD_LOG_ERR(AUD_DSP, "alloc struct fail.");
		return NULL;
	}

	ssr_action->ops = ops;
	ssr_action->priv = priv;
	mutex_lock(&g_adsp_ssr_dev.ssr_client.list_lock);
	list_add_tail(&ssr_action->action_list, &g_adsp_ssr_dev.ssr_client.ac_list);
	atomic_inc(&g_adsp_ssr_dev.ssr_client.ac_num);
	mutex_unlock(&g_adsp_ssr_dev.ssr_client.list_lock);
	return ssr_action;
}
EXPORT_SYMBOL(xr_adsp_ssr_register);

int xr_adsp_ssr_unregister(struct adsp_ssr_action *action)
{
	struct adsp_ssr_action *ssr_action = NULL;
	struct adsp_ssr_action *ssr_action_temp = NULL;

	mutex_lock(&g_adsp_ssr_dev.ssr_client.list_lock);
	list_for_each_entry_safe(ssr_action, ssr_action_temp, &g_adsp_ssr_dev.ssr_client.ac_list, action_list) {
		if (ssr_action == action) {
			list_del(&ssr_action->action_list);
			atomic_dec(&g_adsp_ssr_dev.ssr_client.ac_num);
			AUD_LOG_INFO(AUD_DSP, "ac_num %d", atomic_read(&g_adsp_ssr_dev.ssr_client.ac_num));
			kfree(ssr_action);
			mutex_unlock(&g_adsp_ssr_dev.ssr_client.list_lock);
			return 0;
		}
	}
	mutex_unlock(&g_adsp_ssr_dev.ssr_client.list_lock);

	return -EINVAL;
}
EXPORT_SYMBOL(xr_adsp_ssr_unregister);

static int adsp_register_mdr(void)
{
	int ret = 0;
	int i;

	g_adsp_ssr_dev.mdr_adsp_ops.ops_dump = mdr_adsp_dump;
	g_adsp_ssr_dev.mdr_adsp_ops.ops_reset = mdr_adsp_reset;
	g_adsp_ssr_dev.mdr_adsp_ops.ops_data = NULL;

	for (i = 0; i < ADSP_MDR_EXP_TYPE_MAX; i++) {
		ret = mdr_register_exception(&g_adsp_exp[i]);
		if (ret == 0) {
			AUD_LOG_ERR(AUD_DSP, "exception %d register fail, ret %d.", i, ret);
			return ret;
		}
	}

	ret = mdr_register_module_ops(MDR_AUDIO, &g_adsp_ssr_dev.mdr_adsp_ops, &g_adsp_ssr_dev.mdr_retinfo);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_DSP, "module register fail, ret %d.", ret);
		return ret;
	}

	ret = mdr_filesys_write_log(MDR_AUDIO, "/proc/audio_dsp", "audio_dump.bin", 10 * 1024*1024);
	if (ret < 0) {
		AUD_LOG_ERR(AUD_DSP, "mdr_filesys_write_log fail, ret %d.\n", ret);
		return ret;
	}

	return ret;
}

static int adsp_proc_show(struct seq_file *m, void *v)
{
	return 0;
}

static int adsp_dump_open(struct inode *inode, struct file *file)
{
	return single_open(file, adsp_proc_show, NULL);
}

static struct proc_ops adsp_proc_fops = {
	.proc_open      = adsp_dump_open,
	.proc_read      = adsp_dump_read,
	.proc_release   = single_release,
};

static int adsp_proc_node_init(void)
{
	struct proc_dir_entry *de;

	de = proc_create("audio_dsp", 0440, NULL, &adsp_proc_fops);
	if (!de) {
		AUD_LOG_ERR(AUD_DSP, "audio_dsp proc created failed");
		return -ENOENT;
	}

	return 0;
}

static int adsp_ssr_drv_probe(struct platform_device *pdev)
{
	int ret;

	struct xr_adsp_ssr_dev *adsp_ssr_dev = &g_adsp_ssr_dev;

	adsp_ssr_dev->adsp_reset_process = false;

	ret = adsp_register_mdr();
	if (ret) {
		AUD_LOG_ERR(AUD_DSP, "adsp register mdr failed, ret = %d", ret);
		ret = -EINVAL;
		goto err0;
	}

	adsp_ssr_dev->adsp_mark_reg = ioremap(ADSP_MARK_REG, IOREMAP_REGISTER_SIZE);
	if (!adsp_ssr_dev->adsp_mark_reg) {
		AUD_LOG_ERR(AUD_DSP, "can't remap ADSP_MARK_REG");
		ret = -EINVAL;
		goto err0;
	}

	adsp_ssr_dev->audsys_power_state = ioremap(AUDSYS_POWER_STATE,
			IOREMAP_REGISTER_SIZE);
	if (!adsp_ssr_dev->audsys_power_state) {
		AUD_LOG_ERR(AUD_DSP, "can't remap AUDSYS_POWEROFF_STATE");
		ret = -EINVAL;
		iounmap(adsp_ssr_dev->adsp_mark_reg);
		goto err0;
	}

	adsp_ssr_driver_initialize(pdev);

	adsp_proc_node_init();

	adsp_ssr_dev->ssr_ipc = xr_audio_ipc_drv_get(AP_AUDIO_MSG);
	if (!adsp_ssr_dev->ssr_ipc) {
		AUD_LOG_ERR(AUD_COMM, "invalid ipc driver!");
		ret = -EINVAL;
	}

	adsp_ssr_dev->pdev = pdev;

err0:
	return ret;
}

#if LINUX_VERSION_CODE > KERNEL_VERSION(6, 12, 0)
static void adsp_ssr_drv_remove(struct platform_device *pdev)
{
	int irq;

	irq = platform_get_irq_optional(pdev, 0);

	free_irq(irq, &pdev->dev);

	if (g_adsp_ssr_dev.adsp_mark_reg)
		iounmap(g_adsp_ssr_dev.adsp_mark_reg);
	if (g_adsp_ssr_dev.audsys_power_state)
		iounmap(g_adsp_ssr_dev.audsys_power_state);
}
#else
static int adsp_ssr_drv_remove(struct platform_device *pdev)
{
	int irq;

	irq = platform_get_irq_optional(pdev, 0);

	free_irq(irq, &pdev->dev);

	if (g_adsp_ssr_dev.adsp_mark_reg)
		iounmap(g_adsp_ssr_dev.adsp_mark_reg);
	if (g_adsp_ssr_dev.audsys_power_state)
		iounmap(g_adsp_ssr_dev.audsys_power_state);

	return 0;
}
#endif

static const struct of_device_id adsp_wdt_of_match[] = {
	{ .compatible = "xring,adsp-wdt", },
	{ /* sentinel */ }
};

static struct platform_driver adsp_ssr_driver = {
	.probe     = adsp_ssr_drv_probe,
	.remove    = adsp_ssr_drv_remove,
	.driver    = {
		.name  = "adsp_ssr",
		.owner = THIS_MODULE,
		.of_match_table = of_match_ptr(adsp_wdt_of_match),
	},
};

int __init adsp_ssr_init(void)
{
	adsp_recovery_init();

	return platform_driver_register(&adsp_ssr_driver);
}

void adsp_ssr_exit(void)
{
	platform_driver_unregister(&adsp_ssr_driver);
}

/* Module information */
MODULE_DESCRIPTION("XRING ADSP SSR driver");
MODULE_LICENSE("Dual BSD/GPL");


