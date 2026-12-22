#ifndef _XIAOMI_KEYBOARD_IPC_CLIENT_H_
#define _XIAOMI_KEYBOARD_IPC_CLIENT_H_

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
#include <uapi/linux/sched/types.h>
#include <linux/sched.h>
#include <linux/cpumask.h>
#include <linux/mi_sched.h>

/************************************ qmi client ********************************/
struct shared_buffer {
    uint8_t (*items)[128];  // 数据数组指针
    uint8_t read_index;     // 读指针
    uint8_t write_index;    // 写指针
    uint8_t capacity;       // 深度
    uint8_t count;          // 当前数据数量
    size_t filled;
    struct mutex lock;
    struct semaphore data_ready;
};
/************************************ qmi client ********************************/

struct xiaomi_keyboard_ipc_client_pdata
{
    struct task_struct *ipc_thread;
};

extern int xiaomi_keyboard_ipc_client_init(struct xiaomi_keyboard_ipc_client_pdata *pdata);
extern void xiaomi_keyboard_ipc_client_deinit(struct xiaomi_keyboard_ipc_client_pdata *pdata);

#endif