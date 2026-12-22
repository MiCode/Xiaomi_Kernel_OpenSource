#ifndef __XIAOMI_TOUCH_SENSORHUB_H__
#define __XIAOMI_TOUCH_SENSORHUB_H__
#ifdef TOUCH_SENSORHUB_SUPPORT
#include <linux/types.h>
#include <linux/notifier.h>
#if defined(TOUCH_PLATFORM_XRING)
#include <soc/xring/sensorhub/ipc/shub_ipc_drv.h>
#include <linux/kthread.h>
#include <linux/sched.h>
#include <linux/kfifo.h>
#include <uapi/linux/sched/types.h>
#include <asm/io.h>
#include "soc/xring/xr_timestamp.h"
#include <soc/xring/sensorhub/firq.h>
#include "xiaomi_touch_type_common.h"
#endif

#define GESTURE_ID_SENSORHUB_ERR 0x100
#define GESTURE_ID_SENSORHUB_ENABLED 0x101
#define GESTURE_ID_SENSORHUB_DISABLED 0x102
#define GESTURE_ID_SENSORHUB_RESET 0x103
#define GESTURE_ID_SENSORHUB_CRC_CHECK_ERROR 0x104
#define GESTURE_ID_SENSORHUB_NO_RESPONSE 0x105
#define GESTURE_ID_SENSORHUB_ERR_NORESUME 0x106
#define GESTURE_ID_SENSORHUB_ERR_NOSUSPEND 0x107
#define THP_FIRQ_SUPPORT
enum sensorhub_msg_type {
    MSG_REPORT_POINT    = 0,
    MSG_REPORT_GESTURE  = 1,
    MSG_REPORT_LOG      = 2,
    MSG_SENSORHUB_INIT_READY = 3,
    MSG_REPORT_MODE     = 4,
    MSG_REPORT_MQS      = 5,
};

enum sensorhub_err_type {
    SENSORHUB_ERR_SPI = 0,
    SENSORHUB_CRC_CHECK_ERROR,
    SENSORHUB_NO_RESPONSE,
    SENSORHUB_RESUME_DONE,
    SENSORHUB_SUSPEND_DONE,
    SENSORHUB_IC_FD_ERR,
    SENSORHUB_IC_FE_ERR,
};

enum abnormal_event_type {
	ABNORMAL_EVENT_TYPE_ABNORMAL = 0,
	TOUCHSENSOR_CMD_TYPE = 1,
	ABNORMAL_EVENT_TYPE_DFX = 2,
};

enum abnormal_event_code {
	ABNORMAL_EVENT_CODE_GHOST = 0,
	ABNORMAL_EVENT_CODE_IC_ALL_FREQ_NOISY = 1,
	ABNORMAL_EVENT_CODE_WATCH_DOG_CRASH = 2,
	ABNORMAL_TOUCH_EVENT_IC_ABNORMAL,
};

#if defined(TOUCH_PLATFORM_XRING)
typedef enum {
    IPC_CMD_START = 0,
    IPC_CMD_SENSORHUB_ENABLE_DISABLE,
    IPC_CMD_SUSPEND_RESUME,
    IPC_CMD_SEND_COMMON_DATA,
    IPC_CMD_TEMP_STATUS,
    IPC_CMD_CHARGING_STATUS,
    IPC_HAL_INIT_READY,
    IPC_CMD_SENSORHUB_INIT_READY,
    IPC_CMD_PEN_CHARGING_STATUS,
    IPC_CMD_CLOUD_CONTROL,
    IPC_CMD_RECOVERY,
    IPC_CMD_MAX,
} shub_ipc_cmd_type_t;

typedef enum {
	IPC_RESP_OK = 0,
	IPC_RESP_ERR,
} shub_ipc_status_t;
#endif

#if defined(TOUCH_PLATFORM_XRING)
typedef int (*notifier_handler_t)(struct ipc_pkt *pkt, u16 ipc_tag, u8 cmd, void *arg);
#endif

/* export for other module and xiaomi_touch module */
void xiaomi_notify_sensorhub_enable(s8 touch_id, bool status, bool force);
bool xiaomi_get_sensorhub_status(s8 touch_id);
bool xiaomi_is_sensorhub_init_ready(void);
void xiaomi_sensorhub_set_need_recovery(s8 touch_id, bool need);
bool xiaomi_sensorhub_is_need_recovery(void);
int xiaomi_touch_set_mode_for_sensorhub(void *common_data);
int xiaomi_touch_send_suspend_resume_for_sensorhub(s8 touch_id, bool is_resume);
int xiaomi_touch_send_enable_disable_for_sensorhub(s8 touch_id, bool enable);
int xiaomi_touch_send_temp_status_for_sensorhub(s8 touch_id, int32_t temp);
int xiaomi_touch_send_charging_status_for_sensorhub(s8 touch_id, int32_t charge_status);
int xiaomi_touch_send_pen_charging_status_for_sensorhub(s8 touch_id, int32_t charge_status);
int xiaomi_touch_send_cloud_control_for_sensorhub(s8 touch_id, bool enable, bool is_suspend);
int xiaomi_touch_send_hal_init_complete_for_sensorhub(s8 touch_id);
int xiaomi_touch_send_common_data_to_sensorhub(common_data_t *common_data);
int xiaomi_touch_sensorhub_init(void);
int xiaomi_touch_sensorhub_exit(void);
#if defined(TOUCH_PLATFORM_XRING)
void xiaomi_touch_register_ipc_notifier(void);
void xiaomi_touch_unregister_ipc_notifier(void);
int xiaomi_sh_register_notifiers(void);
void xiaomi_sh_unregister_notifiers(void);
bool xiaomi_sh_is_notifiers_registered(void);
#if defined(THP_FIRQ_SUPPORT)
int xiaomi_touch_register_sh_irq(void);
void xiaomi_touch_unregister_sh_irq(void);
void xiaomi_sensorhub_recovery(s8 touch_id);
#endif
#endif

#endif /* TOUCH_SENSORHUB_SUPPORT */
#endif /* __XIAOMI_TOUCH_SENSORHUB_H__ */