#ifndef _XIAOMI_KEYBOARD_CHARDEV_H_
#define _XIAOMI_KEYBOARD_CHARDEV_H_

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

#define CHARDEV_NAME "xiaomi_keyboard"

struct xiaomi_keyboard_chardev_pdata
{
    char *name;
    struct device *dev;
    int keyboard_chardev_major;
    struct file_operations *fops;

};

/*buffer节点默认缓冲个数*/
#define MY_BUFFERSIZE (10)
/*默认写的i2c长度是66bytes*/
#define DATA_LENGTH_WRITE (66)

/*默认读的i2c长度是67bytes*/
#define DATA_LENGTH_READ (68)

/*buffer节点*/
typedef struct
{
    int datalen;
    uint8_t data[DATA_LENGTH_READ];
} my_buffer;

/*client结构体*/
typedef struct
{
    my_buffer buffer[10];
    uint8_t read_pos;
    uint8_t write_pos;
    bool exit;
    struct mutex read_mutex;
    struct list_head registry_node;
    wait_queue_head_t waitq;
} chardev_client;

extern int xiaomi_keyboard_chardev_init(struct class *class, struct xiaomi_keyboard_chardev_pdata *chardev_pdata);
extern void xiaomi_keyboard_chardev_deinit(struct xiaomi_keyboard_chardev_pdata *chardev_pdata);

extern int chardev_client_write(char *data, int datalen);

#endif