#ifndef _XIAOMI_KEYBOARD_INPUT_H_
#define _XIAOMI_KEYBOARD_INPUT_H_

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
#include "xiaomi_touchpad.h"
#include "xiaomi_keypad.h"
#include <linux/soc/qcom/panel_event_notifier.h>
#include "xiaomi_keyboard_macro.h"
#include <linux/hid.h>

/*input设备结构体*/
struct input_create_dev
{
    __u8 name[128];
    __u8 phys[64];
    __u8 uniq[64];
    __u8 *rd_data;
    __u16 rd_size;
    __u16 bus;
    __u32 vendor;
    __u32 product;
    __u32 version;
    __u32 country;
} __attribute__((__packed__));

/*input数据包类型*/
typedef enum
{
    EM_PACKET_KEYBOARD = 0, /*键盘*/
    EM_PACKET_CONSUMER,     /*多媒体*/
    EM_PACKET_MOUSE,        /*鼠标*/
    EM_PACKET_TOUCH,        /*触摸*/
    EM_PACKET_VENDOR,       /*vendor*/
    EM_PACKET_UNKOWN,       /*未知*/
} EM_PacketType;


struct xiaomi_keyboard_input_pdata
{
    struct hid_device *virtual_consumer_dev;
    struct hid_device *virtual_keypad_dev;
    struct hid_device *virtual_mouse_dev;
    struct hid_device *virtual_touchpad_dev;
    struct input_create_dev *keypad_device;
    struct input_create_dev *consumer_device;
    struct input_create_dev *mouse_device;
    struct input_create_dev *touchpad_device;

    struct input_dev *input_dev;
};

extern int xiaomi_keyboard_input_init(struct xiaomi_keyboard_input_pdata *pdata);
extern void xiaomi_keyboard_input_deinit(struct xiaomi_keyboard_input_pdata *pdata);
extern int xiaomi_keyboard_input_write(EM_PacketType type, void *buf, size_t len);
extern void xiaomi_keyboard_input_wakeup(void);
extern void xiaomi_keyboard_touchpad_packet_recovery(void);

#endif