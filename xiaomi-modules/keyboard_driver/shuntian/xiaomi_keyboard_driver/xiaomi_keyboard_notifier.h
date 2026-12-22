#ifndef _XIAOMI_KEYBOARD_NOTIFIER_H_
#define _XIAOMI_KEYBOARD_NOTIFIER_H_

#include <linux/device.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/wait.h>
#include <linux/types.h>
#include <linux/ioctl.h>
#include <linux/miscdevice.h>
#include <linux/proc_fs.h>
#include <linux/uaccess.h>
#include <linux/debugfs.h>
#include <linux/device.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/of_device.h>
#include <linux/platform_device.h>
#include <linux/wait.h>
#include <linux/poll.h>
#include <linux/slab.h>
#include <linux/input.h>
#include <linux/rtc.h>
#include <linux/soc/qcom/panel_event_notifier.h>
#include <linux/hid.h>


struct xiaomi_keyboard_notifier_pdata
{
    struct drm_panel *active_panel;
    void *notifier_cookie;
    struct workqueue_struct *event_wq;
    struct work_struct early_resume_work;
    struct work_struct resume_work;
    struct work_struct early_suspend_work;
    struct work_struct suspend_work;
    struct work_struct update_report_rate_work;
    int target_report_interval_ms;
    int report_interval_ms;
    atomic_t panel_state;
};


extern int xiaomi_keyboard_notifier_init(struct xiaomi_keyboard_notifier_pdata *pdata, struct device_node *np);
extern void xiaomi_keyboard_notifier_deinit(struct xiaomi_keyboard_notifier_pdata *pdata);


#endif