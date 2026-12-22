#ifndef _XIAOMI_KEYPAD_H_
#define _XIAOMI_KEYPAD_H_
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
#include <linux/types.h>
#include <linux/hid.h>
#include <linux/delay.h>

struct pogopin_firmware_info{
    int keyboard_state;
    short keyboard_firmware_version;
};

// for evdev start
struct keypad_event
{
    char *input_dev_name;
    unsigned int keycode;
    int keyvalue;
    struct timespec64 event_time;
};

#define LAST_KEYPAD_EVENTS_MAX 1024
struct last_keypad_event
{
    int head;
    struct keypad_event keypad_event_buf[LAST_KEYPAD_EVENTS_MAX];
};
// for evdev end

struct xiaomi_keypad_pdata
{
    struct class *class;
    dev_t dev_num;
    struct device *dev;
    struct attribute_group attrs;

    struct spinlock last_keypad_events_lock;
    struct proc_dir_entry  *last_keypad_events_proc;
    struct last_keypad_event last_keypad_events;

    short keyboard_status;
    atomic_t  keyboard_hall_n;
    atomic_t  keyboard_hall_s;
    atomic_t  keyboard_sleep_status;
    char vers_keyboard[5];
    char vers_touchpad[5];

    struct pogopin_firmware_info info_node;
};
extern void xiaomi_keypad_notify(int keyboard_state, short keyboard_firmware_version);
extern int xiaomi_keypad_init(struct class *class, dev_t dev_num, struct xiaomi_keypad_pdata *keypad_pdata);
extern void xiaomi_keypad_deinit(struct xiaomi_keypad_pdata *pdata);

#endif
