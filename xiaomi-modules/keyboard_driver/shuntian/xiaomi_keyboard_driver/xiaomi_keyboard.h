#ifndef _XIAOMI_KEYBOARD_H_
#define _XIAOMI_KEYBOARD_H_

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
#include "xiaomi_touchpad.h"
#include "xiaomi_keypad.h"
#include "xiaomi_keyboard_chardev.h"
#include "xiaomi_keyboard_notifier.h"
#include "xiaomi_keyboard_ipc_client.h"
#include "xiaomi_keyboard_cache.h"
#include "xiaomi_keyboard_input.h"


struct xiaomi_keyboard_pdata
{
    struct class *class;
    struct xiaomi_touchpad_pdata touchpad_pdata;
    struct xiaomi_keypad_pdata keypad_pdata;
    struct xiaomi_keyboard_chardev_pdata chardev_pdata;
    struct xiaomi_keyboard_notifier_pdata notifier_pdata;
    struct xiaomi_keyboard_ipc_client_pdata ipc_client_pdata;
    struct xiaomi_keyboard_cache_pdata cache_pdata;
    struct xiaomi_keyboard_input_pdata input_pdata;
};

extern struct xiaomi_keyboard_pdata *get_keyboard_pdata(void);
extern struct xiaomi_touchpad_pdata *get_touchpad_pdata(void);
extern struct xiaomi_keypad_pdata *get_keypad_pdata(void);
extern struct xiaomi_keyboard_chardev_pdata *get_keyboard_chardev_pdata(void);
extern struct xiaomi_keyboard_notifier_pdata *get_keyboard_notifier_pdata(void);
extern struct xiaomi_keyboard_ipc_client_pdata *get_keyboard_ipc_client_pdata(void);
extern struct xiaomi_keyboard_cache_pdata *get_keyboard_cache_pdata(void);
extern struct xiaomi_keyboard_input_pdata *get_keyboard_input_pdata(void);

#endif