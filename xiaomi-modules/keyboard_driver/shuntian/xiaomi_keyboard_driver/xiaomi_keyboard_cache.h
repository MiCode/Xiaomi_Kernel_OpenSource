#ifndef _XIAOMI_KEYBOARD_CACHE_H_
#define _XIAOMI_KEYBOARD_CACHE_H_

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
#include "xiaomi_keyboard_input.h"
#include <linux/version.h>

#define MAX_CACHE_BLOCKS (30)

typedef struct
{
    EM_PacketType type;
    int datalen;
    uint8_t data[10];
} cache_buffer;

struct xiaomi_keyboard_cache_pdata
{
    cache_buffer cache_buf[MAX_CACHE_BLOCKS];
    uint8_t cache_read_pos;
    uint8_t cache_write_pos;
    struct mutex cache_mutex;
    struct timer_list cache_timer;
    struct work_struct cache_work;
    struct workqueue_struct* cache_wq;
    uint8_t cache_cnt;
};

extern int xiaomi_keyboard_cache_init(struct xiaomi_keyboard_cache_pdata *pdata);
extern void xiaomi_keyboard_cache_deinit(struct xiaomi_keyboard_cache_pdata *pdata);
extern int keyboard_cache_insert(EM_PacketType type, void *data, size_t datalen);
extern int keyboard_cache_put(void);


#endif