// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#include <linux/delay.h>
#include <linux/kernel.h>
#include <linux/io.h>
#include <linux/slab.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of_device.h>
#include <linux/version.h>
#include <trace/hooks/thermal.h>
#include <linux/notifier.h>
#include <linux/thermal.h>
#include <uapi/linux/thermal.h>
#include <soc/xring/xr_timestamp.h>
#include <soc/xring/xr_tsens.h>
#include <thermal_core.h>
#include "xr_soc_tm.h"
#include "xr_tm_main.h"

#define CREATE_TRACE_POINTS
#include "trace_xr_thermal.h"
#undef CREATE_TRACE_POINTS

static BLOCKING_NOTIFIER_HEAD(low_temp_notify_chain);

static void xr_thermal_genl_vendor_hook(void *unused, int event, int tz_id, int *enable_thermal_genl)
{
	int temp;
	struct thermal_zone_device *tz = xr_get_thermal_zone_by_id(tz_id);

	if (!tz)
		return;

	if (event != THERMAL_GENL_EVENT_TZ_TRIP_UP && event != THERMAL_GENL_EVENT_TZ_TRIP_DOWN)
		return;
	trace_xr_tz_record(tz_id, xr_timestamp_gettime());

	/* use updated temprature tz->temperature instead of thermal_zone_get_temp here,
	 * because we do not wanna a real-time temperature, but a temperature at the time of genl notification.
	 */
	temp = tz->temperature;
	if (strcmp(thermal_zone_device_type(tz), "soc-lowtemp") == 0)
		blocking_notifier_call_chain(&low_temp_notify_chain, event, &temp);
}

int thermal_low_temp_notifier_register(struct notifier_block *nb)
{
	return blocking_notifier_chain_register(&low_temp_notify_chain, nb);
}
EXPORT_SYMBOL(thermal_low_temp_notifier_register);

int thermal_low_temp_notifier_unregister(struct notifier_block *nb)
{
	return blocking_notifier_chain_unregister(&low_temp_notify_chain, nb);
}
EXPORT_SYMBOL(thermal_low_temp_notifier_unregister);


static int __init xr_thermal_init(void)
{
	xr_soc_tm_init();
	xr_virt_tm_init();
	xr_cpu_hotplug_cdev_init();
	xr_cpu_pause_cdev_init();
	xr_cpufreq_cdev_init();
	xr_board_tm_init();
	walt_thermal_init();

	register_trace_android_vh_enable_thermal_genl_check(&xr_thermal_genl_vendor_hook, NULL);
	return 0;
}

static void __exit xr_thermal_exit(void)
{
	unregister_trace_android_vh_enable_thermal_genl_check(&xr_thermal_genl_vendor_hook, NULL);

	xr_virt_tm_exit();
	xr_soc_tm_exit();
	xr_board_tm_exit();
	xr_cpu_hotplug_cdev_exit();
	xr_cpu_pause_cdev_exit();
	xr_cpufreq_cdev_exit();
}

module_init(xr_thermal_init);
module_exit(xr_thermal_exit);

MODULE_SOFTDEP("pre: xr_pmic xr_cpufreq dse");
MODULE_AUTHOR("Chongchong Ding <dingchongchong@xiaomi.com>");
MODULE_DESCRIPTION("XRing thermal driver");
MODULE_LICENSE("GPL v2");
