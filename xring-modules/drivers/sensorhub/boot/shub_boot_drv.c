// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#define pr_fmt(fmt)            "[shub_boot]:" fmt

#include <soc/xring/display/panel_event_notifier.h>
#include <linux/delay.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/version.h>
#include <linux/byteorder/generic.h>
#include <linux/platform_device.h>
#include <soc/xring/sensorhub/firq.h>
#include <soc/xring/sensorhub/ipc/shub_ipc_drv.h>
#include <soc/xring/sensorhub/shub_boot_prepare.h>
#include <soc/xring/sensorhub/shub_notifier.h>
#include <soc/xring/sensorhub/shub_time_sync.h>
#include <soc/xring/securelib/securec.h>
#include <soc/xring/dfx_switch.h>
#include <dt-bindings/xring/platform-specific/sensorhub_ddr_layout.h>
#include <dt-bindings/xring/platform-specific/ipc_cmds_sh_ap.h>
#include <dt-bindings/xring/platform-specific/ipc_tags_sh_ap.h>
#include <dt-bindings/xring/platform-specific/sh_ipc_resource.h>
#include <dt-bindings/xring/platform-specific/sensorhub_dfx.h>
#include <dt-bindings/xring/platform-specific/sensorhub_dts.h>
#include <asm/io.h>
#include "shub_dfx_priv.h"

enum {
	SH_BOOT_EN = 1,
	AP_WAKEUP_SH,
	SH_BOOT_STATE
};

#define AP_SR_IPC_CHN_SH       SHUB_IPC_VC_LPIS_NS_AP_SH_DEFAULT
#define REG_INFO_SIZE 2
#define REG_INFO_BASE 0
#define REG_INFO_SIZE_INDEX 1
#define TIMES_RETRY                 (10)
#define USLEEP_MIN                  (1000)
#define USLEEP_MAX                  (1500)

#if IS_ENABLED(CONFIG_XRING_DRM_O1) || IS_ENABLED(CONFIG_XRING_DRM_O3)
static void *g_dis_panel_node_register_cookie;
#endif

static int aoc_power_sync_reg_reset(void)
{
	int      val;
	void __iomem  *baseaddr;
	uint32_t addr;

	addr = get_shub_regs_addr(SH_REGS_NAME_AOC_ON);
	if (addr == 0) {
		pr_err("%s get null addr\n", __func__);
		return -ENOENT;
	}
	baseaddr = ioremap(addr, SH_XRISP_AP_CAM_POWER_STATUS_SIZE);
	if (unlikely(baseaddr == NULL)) {
		pr_err("aoc reg iomap failed");
		return -ENOMEM;
	}

	val = SH_XRISP_SH_CAM_POWER_STATUS_IDLE & SH_XRISP_SH_CAM_POWER_STATUS_MASK;
	val |= (SH_XRISP_SH_CAM_POWER_STATUS_MASK << SH_XRISP_AP_CAM_ACTRL_BMRW_SHIFT);
	writel(val, baseaddr);
	pr_info("set aoc power sync_reg[%ld]=[0x%x]", SH_XRISP_SH_CAM_POWER_STATUS_MASK, val);

	val = SH_XRISP_SH_CAM_POWER_STATUS_IDLE & SH_XRISP_SH_CAM_CRASH_STATUS_MASK;
	val |= (SH_XRISP_SH_CAM_CRASH_STATUS_MASK << SH_XRISP_AP_CAM_ACTRL_BMRW_SHIFT);
	writel(val, baseaddr);
	pr_info("set aoc power sync_reg[%ld]=[0x%x]", SH_XRISP_SH_CAM_CRASH_STATUS_MASK, val);

	if (likely(baseaddr))
		iounmap(baseaddr);
	return 0;
}

static void shub_wdt_sw_init(void)
{
#ifdef CONFIG_XRING_DFX_SWITCH_MODULE
	bool flag = is_switch_on(SWITCH_SHUB_WDT);
	struct sh_bsp_dts *bsp_dts = shub_get_bsp_dts();

	bsp_dts->wdt_switch = flag ? 1 : 0;
	pr_warn("sh wdt flag=%u\n", flag);
#endif
}

static int shub_boot_atomic_firq_cb(uint32_t var, uint32_t len)
{
	int ret = 0;
	uint32_t recovery_state = 0;

	pr_warn("boot fq cb var=%u len=%u\n", var, len);
	if ((var & MSG_SH_BOOT_READY_FLAG) != 0) {
		ret = shub_boot_atomic_notifier_call_chain(var & MSG_SH_BOOT_READY_FLAG);

		recovery_state = var & MSG_SH_RECOVERY_ALL_READY_FLAG;
		if (recovery_state != 0)
			recovery_msg_handler(ACTION_SH_RECOVERY_ALL_READY);

		pr_warn("boot rc state=%u ntf ret=%d\n", recovery_state, ret);
	} else if ((var & MSG_SH_RECOVERY_OS_READY_FLAG) != 0) {
		recovery_msg_handler(ACTION_SH_RECOVERY_OS_READY);
	} else {
		pr_warn("undef boot fq msg=%u\n", var);
	}
	return ret;
}

static bool pm_check_chipid(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct device_node *chipid_node = NULL;
	uint32_t reg_info[REG_INFO_SIZE];
	void __iomem *reg_base = NULL;
	uint32_t chip_id;
	uint32_t *supported_ids = NULL;
	int count, i;
	bool found = false;

	chipid_node = of_get_child_by_name(dev->of_node, "chipid-check");
	if (!chipid_node) {
		dev_err(dev, "no chipid-check node found\n");
		return false;
	}

	if (!of_device_is_available(chipid_node)) {
		of_node_put(chipid_node);
		return true;
	}

	if (of_property_read_u32_array(chipid_node, "current-chipid-reg", reg_info, REG_INFO_SIZE)) {
		dev_err(dev, "failed to read current-chipid-reg\n");
		goto out_put_node;
	}

	reg_base = ioremap(reg_info[REG_INFO_BASE], reg_info[REG_INFO_SIZE_INDEX]);
	if (!reg_base) {
		dev_err(dev, "ioremap failed for address 0x%x\n", reg_info[REG_INFO_BASE]);
		goto out_put_node;
	}
	chip_id = ioread32(reg_base);
	iounmap(reg_base);

	count = of_property_count_u32_elems(chipid_node, "supported-chipids");
	if (count <= 0) {
		dev_err(dev, "no supported-chipids found\n");
		goto out_put_node;
	}

	supported_ids = kmalloc_array(count, sizeof(u32), GFP_KERNEL);
	if (!supported_ids) {
		dev_err(dev, "memory allocation failed\n");
		goto out_put_node;
	}

	if (of_property_read_u32_array(chipid_node, "supported-chipids", supported_ids, count)) {
		dev_err(dev, "failed to read supported-chipids\n");
		goto out_free;
	}

	for (i = 0; i < count; i++) {
		if (supported_ids[i] == chip_id) {
			found = true;
			break;
		}
	}

out_free:
	kfree(supported_ids);

out_put_node:
	of_node_put(chipid_node);
	return found;
}

#if IS_ENABLED(CONFIG_XRING_DRM_O1) || IS_ENABLED(CONFIG_XRING_DRM_O3)
static void notifier_blank_unblank_callcack(enum xring_panel_event_tag tag,
	struct xring_panel_event_notification *notification, void *client_data)
{
	int ret = 0;

	switch (notification->type) {
	case DRM_PANEL_EVENT_BLANK:
		ret = sh_ipc_send_msg_async(AP_SR_IPC_CHN_SH, TAG_SH_PM_SCREEN_EVENT, CMD_SH_PM_SCREEN_OFF, NULL, 0, NULL, NULL);
		if (ret < 0)
			pr_err("screen off notify failed,ret=%x\n", ret);
		break;
	case DRM_PANEL_EVENT_UNBLANK:
		ret = sh_ipc_send_msg_async(AP_SR_IPC_CHN_SH, TAG_SH_PM_SCREEN_EVENT, CMD_SH_PM_SCREEN_ON, NULL, 0, NULL, NULL);
		if (ret < 0)
			pr_err("screen on notify failed,ret=%x\n", ret);
		break;
	default:
		pr_err("unsupported notifier type: %d\n", notification->type);
	}
}
#endif

static int shub_boot_probe(struct platform_device *pdev)
{
	int ret = 0;

	if (!pm_check_chipid(pdev)) {
		dev_err(&pdev->dev, "not support shub\n");
		return -ENODEV;
	}

	shub_wdt_sw_init();

	ret = firq_sh_recv_cb_register(2, shub_boot_atomic_firq_cb);
	if (ret != 0) {
		pr_warn("reg fq cb nok=%d!\n", ret);
		goto _err_node;
	}

	sh_log_ddr_rd_ptr_init();
	shub_timesync_init();
	shub_timesync_start();

	for (int i = 0; i < TIMES_RETRY; i++) {
		ret = sh_ipc_send_msg_sync(AP_SR_IPC_CHN_SH, TAG_SH_PM_AP_POWER, CMD_SH_PM_AP_FIRST_POWER_ON, NULL, 0);
		if ((ret == -EAGAIN) || (ret == -EBUSY)) {
			usleep_range(USLEEP_MIN, USLEEP_MAX);
			continue;
		} else {
			if (ret < 0)
				pr_err("ap->lpctrl ipc failed, ret=%d\n", ret);
			break;
		}
	}

	int ret_aoc = aoc_power_sync_reg_reset();

	if (ret_aoc)
		pr_err("shub aoc reset reg failed ret=%d!\n", ret_aoc);
	else
		pr_info("shub aoc reset reg success!\n");

#if IS_ENABLED(CONFIG_XRING_DRM_O1) || IS_ENABLED(CONFIG_XRING_DRM_O3)
	g_dis_panel_node_register_cookie = xring_dsi_panel_event_notifier_register_with_id(
		XRING_PANEL_EVENT_TAG_PRIMARY, XRING_PANEL_EVENT_CLIENT_SENSORHUB_NOTIFIER, DSI_PANEL_ID_PRIMARY,
		notifier_blank_unblank_callcack, NULL);
#endif

_err_node:
	pr_info("shub boot probe end. ret:%d\n", ret);
	return ret;
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
static int shub_boot_remove(struct platform_device *pdev)
#else
static void shub_boot_remove(struct platform_device *pdev)
#endif
{
	int ret = 0;

	ret = firq_sh_recv_cb_unregister(2);
	if (ret != 0)
		pr_warn("unreg fq cb nok=%d\n", ret);

#if IS_ENABLED(CONFIG_XRING_DRM_O1) || IS_ENABLED(CONFIG_XRING_DRM_O3)
	xring_panel_event_notifier_unregister(g_dis_panel_node_register_cookie);
#endif

	pr_info("shub boot remove end!\n");

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
	return ret;
#endif
}

#if IS_ENABLED(CONFIG_PM_SLEEP)
static int shub_boot_suspend(struct device *dev)
{
	int ret = 0;

	sh_timesync_cancel();

	dev_info(dev, "%s s\n", __func__);
	ret = sh_ipc_send_msg_sync(AP_SR_IPC_CHN_SH, TAG_SH_PM_AP_SR, CMD_SH_PM_AP_SR_OFF, NULL, 0);
	if (ret < 0)
		dev_err(dev, "Acore suspend: ap->sh ipc failed,ret=%x\n", ret);

	dev_info(dev, "%s e\n", __func__);
	return 0;
}

static int shub_boot_resume(struct device *dev)
{
	int ret = 0;

	shub_timesync_start();

	dev_info(dev, "%s s\n", __func__);
	ret = sh_ipc_send_msg_sync(AP_SR_IPC_CHN_SH, TAG_SH_PM_AP_SR, CMD_SH_PM_AP_SR_ON, NULL, 0);
	if (ret < 0)
		dev_err(dev, "Acore resume: ap->sh ipc failed,ret=%x\n", ret);

	dev_info(dev, "%s e\n", __func__);
	return 0;
}

#endif

static SIMPLE_DEV_PM_OPS(shub_boot_pm_ops, shub_boot_suspend, shub_boot_resume);

static const struct of_device_id shub_boot_dt_match[] = {
	{.compatible = "xring,sensorhub",},
	{}
};

static struct platform_driver shub_boot_driver = {
	.driver = {
		.name = "shub_boot",
		.pm = &shub_boot_pm_ops,
		.of_match_table = of_match_ptr(shub_boot_dt_match),
	},
	.probe  = shub_boot_probe,
	.remove = shub_boot_remove,
};

static int shub_boot_drv_init(void)
{
	int ret = 0;

	ret = platform_driver_register(&shub_boot_driver);
	if (ret) {
		pr_err("shub_boot driver register failed, %d\n", ret);
		goto _err_node;
	}

	pr_info("shub boot drv init end\n");

_err_node:
	return ret;
}

static void shub_boot_drv_exit(void)
{
	platform_driver_unregister(&shub_boot_driver);
	pr_info("shub boot drv exit\n");
}

module_init(shub_boot_drv_init);
module_exit(shub_boot_drv_exit);
MODULE_LICENSE("Dual BSD/GPL");
MODULE_DESCRIPTION("shub boot driver");
MODULE_SOFTDEP("pre: shub_sensor");
