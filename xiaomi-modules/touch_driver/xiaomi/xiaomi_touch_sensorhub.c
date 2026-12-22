#ifdef TOUCH_SENSORHUB_SUPPORT
#include "xiaomi_touch_sensorhub.h"
#include "xiaomi_touch.h"
#include "xiaomi_touch_device.h"
#include "xiaomi_touch_shm.h"

#ifdef TOUCH_PLATFORM_XRING
/* Global variables for sensorhub notifiers */
#include <soc/xring/sensorhub/shub_notifier.h>
#include <dt-bindings/xring/platform-specific/fastirq_sh_lpctrl.h>
#include <linux/limits.h>
static struct notifier_block g_xiaomi_sh_reset_nb;
static struct notifier_block g_xiaomi_sh_recovery_nb;
static struct notifier_block g_xiaomi_sh_reset_atomic_nb;
static bool g_xiaomi_sh_notifiers_registered = false;
#ifdef THP_FIRQ_SUPPORT
#define THP_MSG_FIFO_SIZE 16
#endif
typedef int (*notifier_handler_t)(struct ipc_pkt *pkt, u16 ipc_tag, u8 cmd, void *arg);

#define THP_LOG_MAX_SIZE 256

#pragma pack(4)
typedef struct send_event_data {
#ifdef THP_FIRQ_SUPPORT
    int shm_status;
    int dump_en;
    int sensor_call_en;
#endif
    uint32_t touch_id;
    uint32_t point_count;
    hal_report_piont_t data[10];
    uint32_t ssh_status; /* AP writes ssh_status for BP to read via shared memory, placed at end to avoid affecting point data */
    uint64_t timestamp;                 /* BP 发送时刻(与 BP send_event_data_t 布局对齐) */
} send_event_data_t;

/*
 * 日志独立结构体: 走独立 SHM 区 + 独立 FIRQ 通道(FIRQ_CH_SH_LOG_CHANNEL),
 * 与报点物理隔离。布局必须与 BP 侧 send_log_event_data_t 完全一致。
 */
typedef struct send_log_event_data {
    uint32_t shm_status;
    uint64_t timestamp;
    int32_t  log_len;
    char     log_msg[THP_LOG_MAX_SIZE];
} send_log_event_data_t;

typedef struct {
	uint32_t touch_id;
	uint8_t gesture_id;
	uint8_t gesture_type;
	uint8_t reserved[2];
	uint64_t timestamp;
} send_gesture_data_t;

typedef struct {
	uint32_t touch_id;
	int32_t message_length;
	char message[THP_LOG_MAX_SIZE];
} send_log_data_t;

typedef struct {
	uint32_t touch_id;
	int32_t mode;
	int32_t value;
} send_mode_data_t;

typedef struct {
	uint16_t type;
	uint16_t code;
	uint16_t value;
	uint16_t reserved;
} send_mqs_data_t;
#pragma pack()

/* Scene definitions for abnormal event reporting */
typedef enum {
    SCENE_RESUME_NORMAL = 0x00,
    SCENE_RESUME_GAME   = 0x10,
    SCENE_SUSPEND       = 0x20,
} SENSORHUB_SCENE_TYPE;

static int32_t g_sensorhub_is_suspend;
static int32_t g_sensorhub_is_gamemode;

static uint32_t get_current_scene(int32_t is_suspend, int32_t is_in_game)
{
    if (is_suspend) {
        return (uint32_t)SCENE_SUSPEND;
    } else if (is_in_game) {
        return (uint32_t)SCENE_RESUME_GAME;
    } else {
        return (uint32_t)SCENE_RESUME_NORMAL;
    }
}

#ifdef THP_FIRQ_SUPPORT
typedef struct shm_data {
    void __iomem *thp_shm_base;
	struct kfifo fifo;
	spinlock_t fifo_lock;
	struct task_struct *thp_report_kthread;
	wait_queue_head_t thp_wait;
	/* 日志走独立 FIRQ 通道(FIRQ_CH_SH_LOG_CHANNEL) + 独立 SHM 区, 与报点物理隔离 */
	void __iomem *thp_log_shm_base;
	struct kfifo log_fifo;
	struct task_struct *thp_log_kthread;
	wait_queue_head_t thp_log_wait;
} shm_data_t;
static shm_data_t shm_data;
#endif

struct delayed_work xiaomi_touch_ipc_work;

static void xiaomi_touch_ipc_handler(struct work_struct *work)
{
	//TODO: handle ipc event
	return;
}

static __maybe_unused void xiaomi_touch_ipc_gesture_event(void *data, int32_t data_size)
{
	send_gesture_data_t *gesture_msg = (send_gesture_data_t *)data;
	int ret = 0;
	int gesture_id = 0;
	int gesture_type = 0;
	uint64_t timestamp = 0;
	s8 touch_id = 0;

	if (data == NULL) {
		LOG_ERROR("data is NULL");
		return;
	}

	if (data_size < sizeof(send_gesture_data_t)) {
		LOG_ERROR("data_size:%d is too small, expected:%lu", data_size, sizeof(send_gesture_data_t));
		return;
	}

	touch_id = gesture_msg->touch_id;
	gesture_id = gesture_msg->gesture_id;
	gesture_type = gesture_msg->gesture_type;
	timestamp = gesture_msg->timestamp;


	LOG_DEBUG("report gesture event ipc, gesture_id:%d, gesture_type:%d, timestamp:%llu",
		gesture_id, gesture_type, timestamp);

	ret = report_gesture_event_ipc(touch_id, gesture_type);
	if (ret < 0) {
		LOG_ERROR("report_gesture_event_ipc failed, ret = %d", ret);
		return;
	}

	return;
}

static __maybe_unused void xiaomi_touch_ipc_log_event(void *data, int32_t data_size)
{
	send_log_data_t *log_msg = (send_log_data_t *)data;

	if (data == NULL) {
		LOG_ERROR("log data is NULL");
		return;
	}

	if (data_size < sizeof(send_log_data_t)) {
		LOG_ERROR("log data_size:%d is too small, expected:%lu", data_size, sizeof(send_log_data_t));
		return;
	}

	if (log_msg->message_length <= 0 || log_msg->message_length >= THP_LOG_MAX_SIZE) {
		LOG_ERROR("invalid message_length:%d", log_msg->message_length);
		return;
	}

	log_msg->message[log_msg->message_length] = '\0';
	LOG_INFO("[BP][TP_ID:%u] %s", log_msg->touch_id, log_msg->message);
	return;
}

static struct work_struct g_mqs_event_work;
static send_mqs_data_t g_mqs_event_data;
static DEFINE_SPINLOCK(g_mqs_event_lock);

static __maybe_unused void xiaomi_touch_ipc_mqs_event(void *data, int32_t data_size)
{
	unsigned long flags;
	send_mqs_data_t *event = (send_mqs_data_t *)data;

	if (data == NULL) {
		LOG_ERROR("abnormal event data is NULL");
		return;
	}

	if (data_size <= 0 || data_size < sizeof(send_mqs_data_t)) {
		LOG_ERROR("abnormal event data_size:%d is too small, expected:%lu",
			data_size, sizeof(send_mqs_data_t));
		return;
	}

	LOG_INFO("report mqs event from BP, type:%u, code:%u, value:%u",
		event->type, event->code, event->value);

	spin_lock_irqsave(&g_mqs_event_lock, flags);
	memcpy(&g_mqs_event_data, event, sizeof(send_mqs_data_t));
	spin_unlock_irqrestore(&g_mqs_event_lock, flags);

	queue_work(system_unbound_wq, &g_mqs_event_work);
	return;
}

static struct work_struct g_mode_event_work;
static send_mode_data_t g_mode_event_data;
static DEFINE_SPINLOCK(g_mode_event_lock);
static bool g_sensorhub_need_recovery = false;
static int32_t g_pen_charge_status;
static int xiaomi_touch_send_recovery_for_sensorhub(s8 touch_id);

bool xiaomi_sensorhub_is_need_recovery(void)
{
	return g_sensorhub_need_recovery;
}
EXPORT_SYMBOL_GPL(xiaomi_sensorhub_is_need_recovery);

static void xiaomi_touch_ipc_mode_work_func(struct work_struct *work)
{
	send_mode_data_t local_msg;
	unsigned long flags;
	xiaomi_touch_driver_param_t *xiaomi_touch_driver_param = NULL;

	spin_lock_irqsave(&g_mode_event_lock, flags);
	memcpy(&local_msg, &g_mode_event_data, sizeof(send_mode_data_t));
	spin_unlock_irqrestore(&g_mode_event_lock, flags);

	xiaomi_touch_driver_param = get_xiaomi_touch_driver_param(local_msg.touch_id);
	if (!xiaomi_touch_driver_param)
		return;

	LOG_DEBUG("[BP] mode event (work): touch_id=%u, mode=%d, value=%d",
		 local_msg.touch_id, local_msg.mode, local_msg.value);

	if (local_msg.mode == DATA_MODE_43) {
		LOG_ERROR("sensorhub error reported from BP, value=%d, switching to AP mode", local_msg.value);
		xiaomi_notify_sensorhub_enable(local_msg.touch_id, false, true);
		g_sensorhub_need_recovery = true;
		if (local_msg.value == SENSORHUB_CRC_CHECK_ERROR)
			update_abnormal_event(local_msg.touch_id, DATA_MODE_32, GESTURE_ID_SENSORHUB_CRC_CHECK_ERROR | get_current_scene(g_sensorhub_is_suspend, g_sensorhub_is_gamemode));
		else
			update_abnormal_event(local_msg.touch_id, DATA_MODE_32, GESTURE_ID_SENSORHUB_ERR | get_current_scene(g_sensorhub_is_suspend, g_sensorhub_is_gamemode));
		switch (local_msg.value) {
		case SENSORHUB_IC_FD_ERR:
		case SENSORHUB_IC_FE_ERR:
			if (xiaomi_touch_driver_param->hardware_operation.set_mode_value)
				xiaomi_touch_driver_param->hardware_operation.set_mode_value(local_msg.mode, &local_msg.value);
			break;
		}
	} else if (local_msg.mode == DATA_MODE_22) {
		if (xiaomi_touch_driver_param->hardware_operation.set_mode_value)
			xiaomi_touch_driver_param->hardware_operation.set_mode_value(local_msg.mode, &local_msg.value);
	} else if (local_msg.mode == DATA_MODE_24) {
		if (xiaomi_touch_driver_param->hardware_operation.set_mode_value)
			xiaomi_touch_driver_param->hardware_operation.set_mode_value(local_msg.mode, &local_msg.value);
	} else if (local_msg.mode == DATA_MODE_235) {
		/* P81C 笔身防误触:BP 报点状态机转发的抑制状态,经 nvt_set_cur_value
		 * → nvt_pen_report_status_update 由 kobject_uevent 通知蓝牙。*/
		if (xiaomi_touch_driver_param->hardware_operation.set_mode_value)
			xiaomi_touch_driver_param->hardware_operation.set_mode_value(local_msg.mode, &local_msg.value);
	}
}

static void xiaomi_touch_ipc_mqs_work_func(struct work_struct *work)
{
	send_mqs_data_t local_event;
	unsigned long flags;

	spin_lock_irqsave(&g_mqs_event_lock, flags);
	memcpy(&local_event, &g_mqs_event_data, sizeof(send_mqs_data_t));
	spin_unlock_irqrestore(&g_mqs_event_lock, flags);

	update_abnormal_event(local_event.type, local_event.code, local_event.value);
}

static __maybe_unused void xiaomi_touch_ipc_mode_event(void *data, int32_t data_size)
{
	unsigned long flags;

	if (data == NULL) {
		LOG_ERROR("mode data is NULL");
		return;
	}

	if (data_size < sizeof(send_mode_data_t)) {
		LOG_ERROR("mode data_size:%d is too small, expected:%lu", data_size, sizeof(send_mode_data_t));
		return;
	}

	spin_lock_irqsave(&g_mode_event_lock, flags);
	memcpy(&g_mode_event_data, data, sizeof(send_mode_data_t));
	spin_unlock_irqrestore(&g_mode_event_lock, flags);
	schedule_work(&g_mode_event_work);
}

static __maybe_unused void xiaomi_touch_ipc_touch_event(void *data, int32_t data_size)
{
	int ret = 0;
	send_event_data_t *send_msg = (send_event_data_t *)data;
	uint32_t point_count = 0;
	s8 touch_id = 0;

	touch_id = send_msg->touch_id;
	point_count = send_msg->point_count;

	if (data == NULL) {
		LOG_ERROR("data is NULL");
		return;
	}

	if (IS_TOUCH_ID_INVALID(touch_id) || data_size <= 0) {
		LOG_ERROR("touch_id:%d, data_size:%d, point_count:%d", touch_id, data_size, point_count);
		return;
	}

	LOG_DEBUG("report touch event ipc, touch_id:%d, data_size:%d, point_count:%d", touch_id, data_size, point_count);

	ret = report_touch_event_ipc(touch_id, point_count, send_msg->data);
	if (ret < 0) {
		LOG_ERROR("report_touch_event_ipc failed, ret = %d", ret);
		return;
	}

	return;
}


static bool g_sensorhub_init_ready_handled = false;
static bool g_sensorhub_recovery_ready = false;
static struct work_struct g_sensorhub_init_ready_work;
static s8 g_sensorhub_init_ready_touch_id;
void xiaomi_sensorhub_recovery(s8 touch_id)
{
	xiaomi_touch_data_t *xiaomi_touch_data = get_xiaomi_touch_data(touch_id);

	if (!xiaomi_touch_data) {
		LOG_ERROR("invalid touch_id:%d", touch_id);
		return;
	}
	if (!g_sensorhub_need_recovery || !xiaomi_touch_data->ssh_cloud_status || !xiaomi_is_sensorhub_init_ready()) {
		LOG_DEBUG("sensorhub recovery not needed,need_recovery:%d,ssh_cloud_status:%d, init_ready:%d", g_sensorhub_need_recovery, xiaomi_touch_data->ssh_cloud_status, xiaomi_is_sensorhub_init_ready());
	} else {
		LOG_INFO("sensorhub recovery, touch_id:%d", touch_id);
		xiaomi_notify_sensorhub_enable(touch_id, true, false);
		xiaomi_touch_send_recovery_for_sensorhub(touch_id);
	}
}
EXPORT_SYMBOL_GPL(xiaomi_sensorhub_recovery);

void xiaomi_sensorhub_set_need_recovery(s8 touch_id, bool need)
{
	LOG_INFO("touch_id:%d, set need_recovery:%d", touch_id, need);
	g_sensorhub_need_recovery = need;
}
EXPORT_SYMBOL_GPL(xiaomi_sensorhub_set_need_recovery);

static void xiaomi_touch_ipc_init_ready_work_func(struct work_struct *work)
{
	xiaomi_touch_data_t *xiaomi_touch_data = NULL;

	LOG_INFO("sensorhub init ready, touch_id:%d", g_sensorhub_init_ready_touch_id);
	g_sensorhub_init_ready_handled = true;
	g_sensorhub_recovery_ready = true;

#if defined CONFIG_TOUCH_FACTORY_BUILD || defined CONFIG_FACTORY_BUILD
	LOG_INFO("don't enable sensorhub in factory build");
	return;
#endif
	xiaomi_touch_data = get_xiaomi_touch_data(g_sensorhub_init_ready_touch_id);
	if (xiaomi_touch_data && xiaomi_touch_data->ssh_cloud_status) {
		xiaomi_touch_send_cloud_control_for_sensorhub(g_sensorhub_init_ready_touch_id, true, xiaomi_touch_data->is_suspend);
		xiaomi_notify_sensorhub_enable(g_sensorhub_init_ready_touch_id, true, false);
	} else {
		LOG_INFO("cloud control disabled, skip sensorhub enable");
	}
}

static __maybe_unused void xiaomi_touch_ipc_init_ready_event(void *data, int32_t data_size)
{
	if (g_sensorhub_init_ready_handled) {
		LOG_ERROR("sensorhub init ready already handled");
		return;
	}

	if (data == NULL || data_size < sizeof(int32_t)) {
		LOG_ERROR("invalid data or data_size:%d", data_size);
		return;
	}

	g_sensorhub_init_ready_touch_id = *(int32_t *)data;
	schedule_work(&g_sensorhub_init_ready_work);
}

static int xiaomi_touch_ipc_callback(struct ipc_pkt *pkt, u16 ipc_tag, u8 cmd, void *arg)
{
	uint16_t data_len = 0;
	uint8_t *data = NULL;
	uint8_t type = 0;
	struct ipc_shm *shm = NULL;
	struct ipc_shm_pkt *shm_pkt = NULL;


	if (pkt == NULL) {
    	LOG_ERROR("Null packet received in IPC callback");
    	return -EINVAL;
	}

	if (ipc_tag != TAG_SH_CONNECTIVITY) {
		LOG_ERROR("Wrong mailbox: 0x%x, would not handle!", ipc_tag);
		return -EINVAL;
	}

	type = pkt->header.control.type;
	switch (type) {
		case IPC_SHORT_PKT:
		case IPC_LONG_PKT:
			data = pkt->data;
			data_len = pkt->header.data_len;
			LOG_DEBUG("Handling ipc short/long msg, cmd 0x%x, data_len %d, type %d.", cmd, data_len, type);
			if (cmd == MSG_REPORT_POINT) {
				xiaomi_touch_ipc_touch_event(data, data_len);
			} else if (cmd == MSG_REPORT_GESTURE) {
				xiaomi_touch_ipc_gesture_event(data, data_len);
			} else if (cmd == MSG_REPORT_LOG) {
				xiaomi_touch_ipc_log_event(data, data_len);
			} else if (cmd == MSG_SENSORHUB_INIT_READY) {
				xiaomi_touch_ipc_init_ready_event(data, data_len);
			} else if (cmd == MSG_REPORT_MODE) {
				xiaomi_touch_ipc_mode_event(data, data_len);
			} else if (cmd == MSG_REPORT_MQS) {
				xiaomi_touch_ipc_mqs_event(data, data_len);
			}
			break;
		case IPC_SHM_PKT:
			shm_pkt = (struct ipc_shm_pkt*)pkt;
			shm = sh_ipc_get_shm(shm_pkt);
			LOG_DEBUG("Handling ipc shm pkt, cmd 0x%x, shm->data_len %d, shm_pkt->shm_len %d,type %d.", cmd, shm->data_len, shm_pkt->shm_len, type);
			if (cmd == MSG_REPORT_POINT) {
				xiaomi_touch_ipc_touch_event(shm->data, shm->data_len);
			}
			break;
		case IPC_FIXED_SHM_PKT:
			/*TODO*/
			break;
		case IPC_PKT_TYPE_INVALID:
			LOG_ERROR("Invalid IPC packet type: %d", type);
			break;
		default:
			break;
	}

	return 1;
}

void __maybe_unused xiaomi_touch_register_ipc_notifier(void)
{
	INIT_WORK(&g_sensorhub_init_ready_work, xiaomi_touch_ipc_init_ready_work_func);
	INIT_WORK(&g_mode_event_work, xiaomi_touch_ipc_mode_work_func);
	INIT_WORK(&g_mqs_event_work, xiaomi_touch_ipc_mqs_work_func);
	struct ipc_notifier_info info;
	info.callback = xiaomi_touch_ipc_callback;
	info.arg = NULL;

	if (sh_register_recv_notifier(IPC_VC_LPIS_NS_AP_SH_TP, TAG_SH_CONNECTIVITY, &info))
		LOG_ERROR("register ipc notifier failed!\n");

	INIT_DELAYED_WORK(&xiaomi_touch_ipc_work, xiaomi_touch_ipc_handler);

	return;
}

void __maybe_unused xiaomi_touch_unregister_ipc_notifier(void)
{
	struct ipc_notifier_info info;
	info.callback = xiaomi_touch_ipc_callback;
	info.arg = NULL;

	if (sh_unregister_recv_notifier(IPC_VC_LPIS_NS_AP_SH_TP, TAG_SH_CONNECTIVITY, &info))
		LOG_ERROR("unregister ipc notifier failed!\n");

	return;
}

#ifdef THP_FIRQ_SUPPORT
static shm_data_t *get_shm_data(void)
{
	return &shm_data;
}

static int xiaomi_touch_report_kthread(void *data) {
	int ret = -1;
	int kfifo_len = 0;
	int count = 0;
	shm_data_t *p_shm_data = get_shm_data();
	struct send_event_data thp_event_data;
	ktime_t record_time2;

	while (!kthread_should_stop()) {
		wait_event_interruptible(p_shm_data->thp_wait, (kfifo_len(&p_shm_data->fifo) >= sizeof(struct send_event_data)));
		kfifo_len = kfifo_len(&p_shm_data->fifo);
		count = kfifo_len / sizeof(struct send_event_data);
		LOG_DEBUG("xiaomi_touch: kfifo_len = %d, count = %d", kfifo_len, count);
		if (count > 0) {
			for (int i = 0; i < count; i++) {
				ret = kfifo_out(&p_shm_data->fifo, &thp_event_data, sizeof(struct send_event_data));
				if (!ret) {
					LOG_ERROR("xiaomi_touch fifo out failed");
					continue;
				}

				record_time2 = ktime_get_boottime_ns();
				ret = report_touch_event_ipc(thp_event_data.touch_id, thp_event_data.point_count, thp_event_data.data);
				LOG_DEBUG("point report delay =%lldus touch_id =%d point_count:%d, ssh_status:%d",
					(long long)(record_time2 - thp_event_data.timestamp) / 1000, thp_event_data.touch_id, thp_event_data.point_count, thp_event_data.ssh_status);
				if (ret < 0) {
					LOG_ERROR("report_touch_event_ipc failed, ret = %d", ret);
				}

				if (thp_event_data.dump_en == 1 && thp_event_data.sensor_call_en == 0)
					update_Bp_Request_state(1);
				else if (thp_event_data.dump_en == 0 && thp_event_data.sensor_call_en == 1)
					update_Bp_Request_state(2);
				else if (thp_event_data.dump_en == 1 && thp_event_data.sensor_call_en == 1)
					update_Bp_Request_state(3);
			}
		}
	}
	LOG_INFO("xiaomi_touch_report_kthread exit");
	return 0;
}

static int thp_firq_cb(uint32_t buf_addr, uint32_t buf_size)
{
	// unsigned long flags = 0;
	int ret = -1;
	struct send_event_data thp_event;
	uint64_t record_time;
	shm_data_t *p_shm_data = get_shm_data();

	record_time = ktime_get_boottime_ns();
	// LOG_DEBUG("thp_firq_cb record_time = %lld, buf_addr = %x buf_size = %d, send_event_data size = %lu\n",
	// 	 record_time, buf_addr, buf_size, sizeof(struct send_event_data));
	if (kfifo_avail(&p_shm_data->fifo) < sizeof(struct send_event_data)) {
		LOG_ERROR("xiaomi_touch fifo not allocate");
		return -1;
	}

	// spin_lock_irqsave(&p_shm_data->fifo_lock, flags);
	// todo read thp data from firq shm
	if (!p_shm_data->thp_shm_base) {
		LOG_ERROR("thp_shm_base is NULL");
		return -1;
	}

	if (buf_addr != THP_EVENT_ADDR_MAP) {
		LOG_ERROR("buf_addr = 0x%x buf_size = 0x%x", buf_addr, buf_size);
		return -1;
	}

	memcpy_fromio(&thp_event, p_shm_data->thp_shm_base, sizeof(struct send_event_data));

	/* BP->AP 报点传输耗时: AP 收到时刻 - BP 发送时刻(同一时间同步时基, 单位 ns) */
	LOG_DEBUG("point firq delay:%lldus", (long long)(record_time - (ktime_t)thp_event.timestamp) / 1000);

	// dump event
	// LOG_INFO("shm_status = %d, touch_id = %d, point_count = %d",
	// 		thp_event.shm_status, thp_event.touch_id, thp_event.point_count);
	// update shm_status 1:idle, 2:busy
	thp_event.shm_status = 1;
	memcpy_toio(p_shm_data->thp_shm_base, &thp_event.shm_status, sizeof(int));

	ret = kfifo_in(&p_shm_data->fifo, &thp_event, sizeof(struct send_event_data));
	//spin_unlock_irqrestore(&p_shm_data->fifo_lock, flags);
	if (ret != sizeof(struct send_event_data)) {
		LOG_ERROR("xiaomi_touch fifo in failed");
		return -1;
	}
	wake_up_interruptible(&p_shm_data->thp_wait);

	return 0;
}

/*
 * 日志处理线程: 与报点线程对称。BP 通过独立通道 FIRQ_CH_SH_LOG_CHANNEL + 独立 SHM 区
 * 下发日志, 与报点物理隔离, 不再有报点覆盖日志的竞态。
 */
static int xiaomi_touch_log_kthread(void *data) {
	int ret = -1;
	int kfifo_len = 0;
	int count = 0;
	shm_data_t *p_shm_data = get_shm_data();
	struct send_log_event_data thp_log_data;

	while (!kthread_should_stop()) {
		wait_event_interruptible(p_shm_data->thp_log_wait, (kfifo_len(&p_shm_data->log_fifo) >= sizeof(struct send_log_event_data)));
		kfifo_len = kfifo_len(&p_shm_data->log_fifo);
		count = kfifo_len / sizeof(struct send_log_event_data);
		if (count > 0) {
			for (int i = 0; i < count; i++) {
				ret = kfifo_out(&p_shm_data->log_fifo, &thp_log_data, sizeof(struct send_log_event_data));
				if (!ret) {
					LOG_ERROR("xiaomi_touch log fifo out failed");
					continue;
				}

				int log_len = thp_log_data.log_len;

				if (log_len > 0 && log_len < THP_LOG_MAX_SIZE) {
					thp_log_data.log_msg[log_len] = '\0';
					LOG_INFO("[BP] %s", thp_log_data.log_msg);
				} else {
					LOG_ERROR("invalid bp log_len:%d", log_len);
				}
			}
		}
	}
	LOG_INFO("xiaomi_touch_log_kthread exit");
	return 0;
}

/*
 * 日志硬中断回调: 校验日志区地址、memcpy_fromio、入 log_fifo、唤醒日志线程。
 * 读独立日志 SHM 区(thp_log_shm_base), 不回写 shm_status, 不在中断上下文打印。
 */
static int thp_log_firq_cb(uint32_t buf_addr, uint32_t buf_size)
{
	int ret = -1;
	struct send_log_event_data thp_log;
	shm_data_t *p_shm_data = get_shm_data();

	if (kfifo_avail(&p_shm_data->log_fifo) < sizeof(struct send_log_event_data)) {
		LOG_ERROR("xiaomi_touch log fifo not allocate");
		return -1;
	}

	if (!p_shm_data->thp_log_shm_base) {
		LOG_ERROR("thp_log_shm_base is NULL");
		return -1;
	}

	if (buf_addr != (THP_EVENT_ADDR_MAP + sizeof(struct send_event_data))) {
		LOG_ERROR("log buf_addr = 0x%x buf_size = 0x%x", buf_addr, buf_size);
		return -1;
	}

	memcpy_fromio(&thp_log, p_shm_data->thp_log_shm_base, sizeof(struct send_log_event_data));

	ret = kfifo_in(&p_shm_data->log_fifo, &thp_log, sizeof(struct send_log_event_data));
	if (ret != sizeof(struct send_log_event_data)) {
		LOG_ERROR("xiaomi_touch log fifo in failed");
		return -1;
	}
	wake_up_interruptible(&p_shm_data->thp_log_wait);

	return 0;
}

int xiaomi_touch_register_sh_irq(void)
{
	shm_data_t *p_shm_data = get_shm_data();
	int ret = 0;

	p_shm_data->thp_shm_base = ioremap(THP_EVENT_ADDR, THP_EVENT_BUF_SIZE);
	if (!p_shm_data->thp_shm_base) {
		LOG_ERROR("ioremap thp_shm failed");
		return -1;
	}

	ret = firq_sh_irq_cb_register(FIRQ_CH_SH_THP_POINT_CHANNEL, thp_firq_cb);
	if (ret < 0) {
		LOG_ERROR("thp firq register ret = %d!\n", ret);
		goto out_ioremap;
	}

	ret = kfifo_alloc(&p_shm_data->fifo, sizeof(struct send_event_data) * THP_MSG_FIFO_SIZE, GFP_KERNEL);
	if (ret) {
		LOG_ERROR("xiaomi_touch kfifo_alloc failed");
		goto out_unregister;
	}

	init_waitqueue_head(&p_shm_data->thp_wait);
	p_shm_data->thp_report_kthread = kthread_create(xiaomi_touch_report_kthread, (void *)p_shm_data, "xiaomi_touch_report_kthread");
	if (IS_ERR(p_shm_data->thp_report_kthread)) {
		LOG_ERROR("xiaomi_touch kthread_create failed");
		ret = PTR_ERR(p_shm_data->thp_report_kthread);
		goto out_free;
	}
	if (p_shm_data->thp_report_kthread) {
		sched_set_fifo(p_shm_data->thp_report_kthread);
	}
	wake_up_process(p_shm_data->thp_report_kthread);

	/* 日志走独立通道 FIRQ_CH_SH_THP_LOG_CHANNEL + 独立 SHM 区(紧接报点区之后), 与报点物理隔离 */
	p_shm_data->thp_log_shm_base = ioremap(THP_EVENT_ADDR + sizeof(struct send_event_data), THP_LOG_BUF_SIZE);
	if (!p_shm_data->thp_log_shm_base) {
		LOG_ERROR("ioremap thp_log_shm failed");
		goto out_stop_report;
	}

	ret = firq_sh_irq_cb_register(FIRQ_CH_SH_THP_LOG_CHANNEL, thp_log_firq_cb);
	if (ret < 0) {
		LOG_ERROR("thp log firq register ret = %d!\n", ret);
		goto out_log_ioremap;
	}

	ret = kfifo_alloc(&p_shm_data->log_fifo, sizeof(struct send_log_event_data) * THP_MSG_FIFO_SIZE, GFP_KERNEL);
	if (ret) {
		LOG_ERROR("xiaomi_touch log kfifo_alloc failed");
		goto out_unregister_log;
	}

	init_waitqueue_head(&p_shm_data->thp_log_wait);
	p_shm_data->thp_log_kthread = kthread_create(xiaomi_touch_log_kthread, (void *)p_shm_data, "xiaomi_touch_log_kthread");
	if (IS_ERR(p_shm_data->thp_log_kthread)) {
		LOG_ERROR("xiaomi_touch log kthread_create failed");
		ret = PTR_ERR(p_shm_data->thp_log_kthread);
		goto out_free_log;
	}
	if (p_shm_data->thp_log_kthread) {
		sched_set_fifo(p_shm_data->thp_log_kthread);
	}
	wake_up_process(p_shm_data->thp_log_kthread);

	LOG_INFO("register sh irq success");
	return 0;

out_free_log:
	kfifo_free(&p_shm_data->log_fifo);
out_unregister_log:
	firq_sh_irq_cb_unregister(FIRQ_CH_SH_THP_LOG_CHANNEL);
out_log_ioremap:
	iounmap(p_shm_data->thp_log_shm_base);
out_stop_report:
	if (p_shm_data->thp_report_kthread) {
		kthread_stop(p_shm_data->thp_report_kthread);
	}
out_free:
	kfifo_free(&p_shm_data->fifo);
out_unregister:
	firq_sh_irq_cb_unregister(FIRQ_CH_SH_THP_POINT_CHANNEL);
out_ioremap:
	iounmap(p_shm_data->thp_shm_base);

	return ret;
}

void xiaomi_touch_unregister_sh_irq(void)
{
	shm_data_t *p_shm_data = get_shm_data();
	firq_sh_irq_cb_unregister(FIRQ_CH_SH_THP_POINT_CHANNEL);
	firq_sh_irq_cb_unregister(FIRQ_CH_SH_THP_LOG_CHANNEL);
	if (p_shm_data->thp_report_kthread) {
		kthread_stop(p_shm_data->thp_report_kthread);
	}
	if (p_shm_data->thp_log_kthread) {
		kthread_stop(p_shm_data->thp_log_kthread);
	}
	if (p_shm_data->thp_shm_base) {
		iounmap(p_shm_data->thp_shm_base);
	}
	if (p_shm_data->thp_log_shm_base) {
		iounmap(p_shm_data->thp_log_shm_base);
	}
	kfifo_free(&p_shm_data->fifo);
	kfifo_free(&p_shm_data->log_fifo);
}
#endif /* THP_FIRQ_SUPPORT */
#endif /* TOUCH_PLATFORM_XRING */

static DEFINE_MUTEX(notify_ssh_mutex);
bool xiaomi_get_sensorhub_status(s8 touch_id)
{
	xiaomi_touch_data_t *xiaomi_touch_data = get_xiaomi_touch_data(touch_id);
	bool ssh_status = 0;

	mutex_lock(&notify_ssh_mutex);
	if (!xiaomi_touch_data) {
		mutex_unlock(&notify_ssh_mutex);
		return 0;
	}
	ssh_status = xiaomi_touch_data->ssh_status;
	mutex_unlock(&notify_ssh_mutex);
	return ssh_status;
}
EXPORT_SYMBOL_GPL(xiaomi_get_sensorhub_status);

bool xiaomi_is_sensorhub_init_ready(void)
{
	return g_sensorhub_init_ready_handled && g_sensorhub_recovery_ready;
}
EXPORT_SYMBOL_GPL(xiaomi_is_sensorhub_init_ready);

static int xiaomi_touch_send_recovery_for_sensorhub(s8 touch_id)
{
	int ret = 0;
#ifdef TOUCH_PLATFORM_XRING
	int32_t tx_msg[7];
	u8 cmd = IPC_CMD_RECOVERY;

	tx_msg[0] = driver_get_touch_mode(touch_id, DATA_MODE_14);
	tx_msg[1] = driver_get_touch_mode(touch_id, DATA_MODE_24);
	tx_msg[2] = driver_get_touch_mode(touch_id, DATA_MODE_34);
	tx_msg[3] = driver_get_touch_mode(touch_id, DATA_MODE_20);
	tx_msg[4] = driver_get_touch_mode(touch_id, DATA_MODE_29);
	tx_msg[5] = driver_get_touch_mode(touch_id, DATA_MODE_39);
	tx_msg[6] = g_pen_charge_status;

	LOG_INFO("send recovery: dt=%d sqn=%d st=%d se=%d ss=%d sh=%d pc=%d",
		 tx_msg[0], tx_msg[1], tx_msg[2], tx_msg[3],
		 tx_msg[4], tx_msg[5], tx_msg[6]);

	ret = sh_ipc_send_msg_sync(IPC_VC_LPIS_NS_AP_SH_TP, TAG_SH_CONNECTIVITY,
				   cmd, tx_msg, sizeof(tx_msg));
	if (ret < 0)
		LOG_ERROR("send recovery failed, ret=%d", ret);
#endif
	return ret;
}

void xiaomi_notify_sensorhub_enable(s8 touch_id, bool status, bool force)
{
	xiaomi_touch_driver_param_t *xiaomi_touch_driver_param = get_xiaomi_touch_driver_param(touch_id);
	xiaomi_touch_data_t *xiaomi_touch_data = get_xiaomi_touch_data(touch_id);

	if (!xiaomi_touch_driver_param || !xiaomi_touch_data)
		return;

#if defined CONFIG_TOUCH_FACTORY_BUILD || defined CONFIG_FACTORY_BUILD
	LOG_INFO("don't enable sensorhub in factory build");
	return;
#endif

	mutex_lock(&notify_ssh_mutex);

	if (status == xiaomi_touch_data->ssh_status && !force) {
		LOG_INFO("ssh aleady in %d state", status);
		mutex_unlock(&notify_ssh_mutex);
		return;
	}
	LOG_INFO("sensorhub set state to:%d", status);
	if (status) {
		int ret = xiaomi_touch_send_enable_disable_for_sensorhub(touch_id, true);
		if (ret < 0) {
			LOG_ERROR("notify sensorhub enable failed, ret:%d", ret);
			mutex_unlock(&notify_ssh_mutex);
			return;
		}
		if (xiaomi_touch_driver_param->hardware_operation.ic_enable_irq) {
			xiaomi_touch_driver_param->hardware_operation.ic_enable_irq(false);
		}
		xiaomi_touch_data->ssh_status = status;
		LOG_INFO("notify sensorhub enable %d", status);

		/* 切换成功后清除sensorhub reset标志位 */
		if (g_sensorhub_need_recovery) {
			g_sensorhub_need_recovery = false;
			LOG_INFO("clear sensorhub reset flag after successful enable");
		}
	} else {
		if (xiaomi_touch_driver_param->hardware_operation.ic_enable_irq) {
			xiaomi_touch_driver_param->hardware_operation.ic_enable_irq(true);
		}
		/* 正常/BP主动上报错误(DATA_MODE_43)切AP:BP仍存活,发同步
		 * IPC 关 BP 中断。真崩溃(ACTION_SH_RESET,BP已挂)不经过本函数,由硬中断
		 * atomic 回调直接接管,天然绕开此处 IPC,无需白等超时。 */
		xiaomi_touch_send_enable_disable_for_sensorhub(touch_id, false);
		xiaomi_touch_data->ssh_status = status;
		LOG_INFO("notify sensorhub enable %d", status);
	}

	/* Write ssh_status to shared memory so BP can read it even when IPC is down */
#ifdef THP_FIRQ_SUPPORT
	shm_data_t *p_shm_data = get_shm_data();
	if (p_shm_data && p_shm_data->thp_shm_base) {
		uint32_t val = xiaomi_touch_data->ssh_status ? 1 : 0;
		memcpy_toio(((uint8_t *)p_shm_data->thp_shm_base) + offsetof(send_event_data_t, ssh_status), &val, sizeof(uint32_t));
	}
#endif

	mutex_unlock(&notify_ssh_mutex);
}
EXPORT_SYMBOL_GPL(xiaomi_notify_sensorhub_enable);

static bool need_send_mode_to_sensorhub(int32_t touchId, int32_t mode)
{
	bool isSensorhubThp = xiaomi_get_sensorhub_status(touchId);
	bool needSendtoSensorhub = false;

	if (touchId != 0) {
		needSendtoSensorhub = false;
		return false;
	}
	switch(mode) {
		case DATA_MODE_10:
		case DATA_MODE_11:
		case DATA_MODE_14:
		case DATA_MODE_16:
		case DATA_MODE_17:
		case DATA_MODE_24:
		case DATA_MODE_34:
#ifdef TOUCH_STYLUS_SUPPORT
		case DATA_MODE_20:			//手写笔连接/型号，sensorhub-THP 时转发到 BP 做笔使能综合判断
#endif
			needSendtoSensorhub = true;
			break;
		case DATA_MODE_15:
		case DATA_MODE_0:
		case DATA_MODE_1:
		case DATA_MODE_3:
		case DATA_MODE_4:
		case DATA_MODE_5:
		case DATA_MODE_6:
		case DATA_MODE_7:
		case DATA_MODE_8:
		case DATA_MODE_59:
		case DATA_MODE_60:
		case DATA_MODE_61:
		case DATA_MODE_62:
		case DATA_MODE_63:
		case DATA_MODE_212:
		case DATA_MODE_18:
		case DATA_MODE_165:
		case DATA_MODE_145:
		case DATA_MODE_146:
		case DATA_MODE_148:
		case DATA_MODE_151:
		case DATA_MODE_152:
		case DATA_MODE_154:
		case DATA_MODE_50:
		case DATA_MODE_51:
		case DATA_MODE_52:
		case DATA_MODE_53:
		case DATA_MODE_54:
		case DATA_MODE_178:
		case DATA_MODE_41:
		case DATA_MODE_42:
		case DATA_MODE_72:
		case DATA_MODE_26:
		case DATA_MODE_25:
		case DATA_MODE_69:						//游戏类型，fps/moba/rythm
		case DATA_MODE_64:				//轨迹预测
		case DATA_MODE_65:			//低通滤波
		//热区触控相关
		case DATA_MODE_169:				//APP下发区域信息
		case DATA_MODE_66:					//热区类型，APP下发/自适应识别
		case DATA_MODE_67:				//热区触控开关档位
		case DATA_MODE_181:			//游戏小窗
		case DATA_MODE_210:		//游戏包名
		case DATA_MODE_190:				//GPU HOOK 游戏列表状态下发
		case DATA_MODE_199:				//自适应准确性统计用，TODO
		case DATA_MODE_211:	//对局开始
		case DATA_MODE_226:	//游戏场景状态：启动/对局/大厅....
		case DATA_MODE_206:		//热区总开关/配置
		case DATA_MODE_217:	//热区使能
		case DATA_MODE_218:		//热区APP标识
		case DATA_MODE_182:			//热区算法参数步长
		case DATA_MODE_176:			//姿态检测
		case DATA_MODE_183:				//idle报点率
		case DATA_MODE_180:				//回环模式
		case DATA_MODE_83:
		case DATA_MODE_84:
#ifdef TOUCH_STYLUS_SUPPORT
		case DATA_MODE_33:	//手写笔游戏白名单，sensorhub-THP 时转发到 BP 做笔使能综合判断
		case DATA_MODE_29:		//手写笔静置状态，sensorhub-THP 时转发到 BP 重算笔使能并下发 IC 0x7E
		case DATA_MODE_22:	//手写笔跳频模式，sensorhub-THP 时转发到 BP 做笔使能综合判断
		case DATA_MODE_39:		//手写笔悬停报点开关，纯 alg 层功能，sensorhub-THP 时转发到 BP alg 控制 hover 坐标上报
		case DATA_MODE_36: 	//写画app白名单
#endif
			needSendtoSensorhub = isSensorhubThp ? true : false;
			break;
		default:
			needSendtoSensorhub = false;
			break;
    }
    return needSendtoSensorhub;
}

#define RECV_DATA_MAX_LEN			   60
#define IPC_RESP_STATUS(rx)	(((struct ipc_pkt_header *)(rx))->cmd)

int xiaomi_touch_set_mode_for_sensorhub(void *common_data)
{
	return 0;
}

int xiaomi_touch_send_suspend_resume_for_sensorhub(s8 touch_id, bool is_suspend)
{
	int ret = 0;
#ifdef TOUCH_PLATFORM_XRING
	int32_t tx_msg = 0;
	u8 rx_data[RECV_DATA_MAX_LEN] = {0};
	u8 cmd = IPC_CMD_SUSPEND_RESUME;

	if (xiaomi_get_sensorhub_status(touch_id) == false)
		return ret;

	if (is_suspend) {
		tx_msg = 1;
	} else {
		tx_msg = 0;
	}
	g_sensorhub_is_suspend = is_suspend ? 1 : 0;

	ret = sh_ipc_send_with_resp_msg(IPC_VC_LPIS_NS_AP_SH_TP, TAG_SH_CONNECTIVITY, \
			cmd, &tx_msg, sizeof(tx_msg), rx_data, RECV_DATA_MAX_LEN);
	if (ret < 0 || IPC_RESP_STATUS(rx_data) != IPC_RESP_OK) {
		LOG_ERROR("send ipc msg failed, cmd:%d, ret = %d, resp = %d", cmd, ret, IPC_RESP_STATUS(rx_data));
		update_abnormal_event(touch_id, DATA_MODE_32, GESTURE_ID_SENSORHUB_NO_RESPONSE | get_current_scene(g_sensorhub_is_suspend, g_sensorhub_is_gamemode));
	}
#endif
	return ret;
}
EXPORT_SYMBOL_GPL(xiaomi_touch_send_suspend_resume_for_sensorhub);

int xiaomi_touch_send_enable_disable_for_sensorhub(s8 touch_id, bool enable)
{
	int ret = 0;
#ifdef TOUCH_PLATFORM_XRING
	int32_t tx_msg = 0;
	u8 rx_data[RECV_DATA_MAX_LEN] = {0};
	u8 cmd = IPC_CMD_SENSORHUB_ENABLE_DISABLE;

	tx_msg = enable ? 1 : 0;
	ret = sh_ipc_send_with_resp_msg(IPC_VC_LPIS_NS_AP_SH_TP, TAG_SH_CONNECTIVITY, \
			cmd, &tx_msg, sizeof(tx_msg), rx_data, RECV_DATA_MAX_LEN);
	if (ret < 0 || IPC_RESP_STATUS(rx_data) != IPC_RESP_OK) {
		LOG_ERROR("send ipc msg failed, cmd:%d, ret = %d, resp = %d", cmd, ret, IPC_RESP_STATUS(rx_data));
		/* 开机阶段(sensorhub 首次 init_ready 事件到来之前)会有多处提前
		 * enable(云控、resume 等),此时 sensorhub thp 尚未初始化,IPC 必然
		 * 失败,属开机预期(init ready 后 work_func 会重新 enable),不上报故障。
		*/
		if (g_sensorhub_init_ready_handled)
			update_abnormal_event(touch_id, DATA_MODE_32, GESTURE_ID_SENSORHUB_NO_RESPONSE | get_current_scene(g_sensorhub_is_suspend, g_sensorhub_is_gamemode));
		return -1;
	}
#endif
	return ret;
}

int xiaomi_touch_send_temp_status_for_sensorhub(s8 touch_id, int32_t temp)
{
	int ret = 0;
#ifdef TOUCH_PLATFORM_XRING
	int32_t tx_msg = 0;
	u8 cmd = IPC_CMD_TEMP_STATUS;

	//todo check ,open here to debug temp
	return 0;
	if (xiaomi_get_sensorhub_status(touch_id) == false)
		return ret;

	tx_msg = temp;
	ret = sh_ipc_send_msg_sync(IPC_VC_LPIS_NS_AP_SH_TP, TAG_SH_CONNECTIVITY, \
			cmd, &tx_msg, sizeof(tx_msg));
	if (ret < 0) {
		LOG_ERROR("send ipc msg failed, cmd:%d, ret = %d", cmd, ret);
		update_abnormal_event(touch_id, DATA_MODE_32, GESTURE_ID_SENSORHUB_NO_RESPONSE | get_current_scene(g_sensorhub_is_suspend, g_sensorhub_is_gamemode));
	}
#endif
	return ret;
}
EXPORT_SYMBOL_GPL(xiaomi_touch_send_temp_status_for_sensorhub);

int xiaomi_touch_send_charging_status_for_sensorhub(s8 touch_id, int32_t charge_status)
{
	int ret = 0;
#ifdef TOUCH_PLATFORM_XRING
	int32_t tx_msg = 0;
	u8 cmd = IPC_CMD_CHARGING_STATUS;

	//todo check ,open here to debug charging
	if (xiaomi_get_sensorhub_status(touch_id) == false)
		return ret;

	tx_msg = charge_status;
	ret = sh_ipc_send_msg_sync(IPC_VC_LPIS_NS_AP_SH_TP, TAG_SH_CONNECTIVITY, \
			cmd, &tx_msg, sizeof(tx_msg));
	if (ret < 0) {
		LOG_ERROR("send ipc msg failed, cmd:%d, ret = %d", cmd, ret);
		update_abnormal_event(touch_id, DATA_MODE_32, GESTURE_ID_SENSORHUB_NO_RESPONSE | get_current_scene(g_sensorhub_is_suspend, g_sensorhub_is_gamemode));
	}
#endif
	return ret;
}
EXPORT_SYMBOL_GPL(xiaomi_touch_send_charging_status_for_sensorhub);

int xiaomi_touch_send_pen_charging_status_for_sensorhub(s8 touch_id, int32_t charge_status)
{
	int ret = 0;
#ifdef TOUCH_PLATFORM_XRING
	int32_t tx_msg = 0;
	u8 cmd = IPC_CMD_PEN_CHARGING_STATUS;

	g_pen_charge_status = charge_status;

	if (xiaomi_get_sensorhub_status(touch_id) == false)
		return ret;

	tx_msg = charge_status;
	ret = sh_ipc_send_msg_sync(IPC_VC_LPIS_NS_AP_SH_TP, TAG_SH_CONNECTIVITY, \
			cmd, &tx_msg, sizeof(tx_msg));
	if (ret < 0) {
		LOG_ERROR("send ipc msg failed, cmd:%d, ret = %d", cmd, ret);
		update_abnormal_event(touch_id, DATA_MODE_32, GESTURE_ID_SENSORHUB_NO_RESPONSE | get_current_scene(g_sensorhub_is_suspend, g_sensorhub_is_gamemode));
	}
#endif
	return ret;
}
EXPORT_SYMBOL_GPL(xiaomi_touch_send_pen_charging_status_for_sensorhub);

int xiaomi_touch_send_cloud_control_for_sensorhub(s8 touch_id, bool enable, bool is_suspend)
{
	int ret = 0;
#ifdef TOUCH_PLATFORM_XRING
	int32_t tx_msg[3] = {touch_id, enable ? 1 : 0, is_suspend ? 1 : 0};
	u8 rx_data[RECV_DATA_MAX_LEN] = {0};
	u8 cmd = IPC_CMD_CLOUD_CONTROL;

	LOG_INFO("send cloud control, touch_id=%d, enable=%d, is_suspend=%d",
		touch_id, enable, is_suspend);
	ret = sh_ipc_send_with_resp_msg(IPC_VC_LPIS_NS_AP_SH_TP, TAG_SH_CONNECTIVITY,
			cmd, tx_msg, sizeof(tx_msg), rx_data, RECV_DATA_MAX_LEN);
	if (ret < 0 || IPC_RESP_STATUS(rx_data) != IPC_RESP_OK) {
		LOG_ERROR("send cloud control failed, touch_id=%d, enable=%d, ret=%d, resp=%d",
			touch_id, enable, ret, IPC_RESP_STATUS(rx_data));
		update_abnormal_event(touch_id, DATA_MODE_32, GESTURE_ID_SENSORHUB_NO_RESPONSE | get_current_scene(g_sensorhub_is_suspend, g_sensorhub_is_gamemode));
	}
	if (g_sensorhub_need_recovery && enable)
		xiaomi_touch_send_recovery_for_sensorhub(touch_id);
#endif
	return ret;
}
EXPORT_SYMBOL_GPL(xiaomi_touch_send_cloud_control_for_sensorhub);

int xiaomi_touch_send_hal_init_complete_for_sensorhub(s8 touch_id)
{
	int ret = 0;
#ifdef TOUCH_PLATFORM_XRING
	int32_t tx_msg = touch_id;
	u8 rx_data[RECV_DATA_MAX_LEN] = {0};
	u8 cmd = IPC_HAL_INIT_READY;

	ret = sh_ipc_send_with_resp_msg(IPC_VC_LPIS_NS_AP_SH_TP, TAG_SH_CONNECTIVITY, \
			cmd, &tx_msg, sizeof(tx_msg), rx_data, RECV_DATA_MAX_LEN);
	if (ret < 0 || IPC_RESP_STATUS(rx_data) != 0) {
		LOG_ERROR("send hal init complete ipc msg failed, touch_id = %d, ret = %d, resp = %d", touch_id, ret, IPC_RESP_STATUS(rx_data));
		update_abnormal_event(touch_id, DATA_MODE_32, GESTURE_ID_SENSORHUB_NO_RESPONSE | get_current_scene(g_sensorhub_is_suspend, g_sensorhub_is_gamemode));
	}
#endif
	return ret;
}

int xiaomi_touch_send_common_data_to_sensorhub(common_data_t *common_data)
{
	int ret = 0;
#ifdef TOUCH_PLATFORM_XRING
	u8 cmd = IPC_CMD_SEND_COMMON_DATA;

	if (common_data == NULL) {
		LOG_ERROR("common_data is NULL");
		return -EINVAL;
	}
	if (need_send_mode_to_sensorhub(common_data->touch_id, common_data->mode) == false) {
		LOG_DEBUG("no need send common data to sensorhub:mode is %d", common_data->mode);
		return -EINVAL;
	}

	if (common_data->mode == DATA_MODE_0)
		g_sensorhub_is_gamemode = common_data->data_buf[0];
	if (common_data->cmd == RESET_MODE)
		g_sensorhub_is_gamemode = 0;

	ret = sh_ipc_send_msg_sync(IPC_VC_LPIS_NS_AP_SH_TP, TAG_SH_CONNECTIVITY,
				   cmd, common_data, sizeof(common_data_t));
	if (ret < 0) {
		LOG_ERROR("send long data failed, cmd:%d, mode:%d, data_len:%d, ret=%d",
			  cmd, common_data->mode, common_data->data_len, ret);
		update_abnormal_event(common_data->touch_id, DATA_MODE_32, GESTURE_ID_SENSORHUB_NO_RESPONSE | get_current_scene(g_sensorhub_is_suspend, g_sensorhub_is_gamemode));
	}
#endif
	return ret;
}
EXPORT_SYMBOL_GPL(xiaomi_touch_send_common_data_to_sensorhub);

#ifdef TOUCH_PLATFORM_XRING
static struct work_struct g_sh_reset_work;

static void xiaomi_sh_reset_work_func(struct work_struct *work)
{
	update_abnormal_event(0, DATA_MODE_32,
		GESTURE_ID_SENSORHUB_RESET | get_current_scene(g_sensorhub_is_suspend, g_sensorhub_is_gamemode));
}

static int xiaomi_sh_notifier_callback(struct notifier_block *nb,
		unsigned long action, void *data)
{
	LOG_INFO("sensorhub notification received, action: 0x%lx", action);

	switch (action) {
	case ACTION_SH_RESET: {
		xiaomi_touch_driver_param_t *dp = get_xiaomi_touch_driver_param(0);
		xiaomi_touch_data_t *tdata = get_xiaomi_touch_data(0);

		/* atomic 回调已跑过: ssh_status=false, 标志位已设, 跳过 */
		g_sensorhub_recovery_ready = false;
		g_sensorhub_need_recovery = true;
		if (tdata && !tdata->ssh_status) {
			LOG_INFO("ACTION_SH_RESET: already handled by atomic callback");
			queue_work(system_unbound_wq, &g_sh_reset_work);
			break;
		}
		/* atomic 回调未跑: 兜底切 AP + 设标志位 */
		LOG_INFO("ACTION_SH_RESET: switching to AP mode");
		if (dp) {
			if (dp->hardware_operation.ic_enable_irq)
				dp->hardware_operation.ic_enable_irq(true);
		}
		if (tdata)
			tdata->ssh_status = false;

		queue_work(system_unbound_wq, &g_sh_reset_work);
		break;
	}

	case ACTION_SH_RECOVERY_OS_READY:
		LOG_INFO("sensorhub OS initialization completed");
		/* Sensorhub OS is ready but not fully operational yet */
		/* Touch driver can prepare for sensorhub recovery */
		break;

	case ACTION_SH_RECOVERY_ALL_READY:
		/* 通知sensorhub侧AP初始化完成 */
		xiaomi_touch_send_hal_init_complete_for_sensorhub(0);
		LOG_INFO("sensorhub fully recovered and operational");
		/* Sensorhub is fully recovered, touch driver can resume normal operation */
		g_sensorhub_recovery_ready = true;

		break;

	default:
		LOG_INFO("unknown sensorhub action: 0x%lx", action);
		break;
	}

	return 0;
}

/* 硬中断上下文回调:由 sensorhub 崩溃硬中断经 atomic notifier 链直接触发。
 * BP reset 只需一次处理,核心就是让 AP 立刻接管报点,不睡眠、不加锁、不发 IPC:
 *   1. notify_bp_crash() —— 置 BP crash 首帧标记(下一帧写 tp_frame->bp_crash_flag);
 *   2. ic_enable_irq(true) —— 使能 AP 中断(复用现有接口,统一 irq_enabled 标记);
 *   3. ssh_status = false —— 裸写切 AP 态。原本 xiaomi_notify_sensorhub_enable 里
 *      这步被 mutex 保护,但那把锁保护的是"读态→发 IPC→写态"的复合序列;崩溃时
 *      IPC 本就要跳过(BP 已挂),且不会有并发的正常 enable 序列来竞争,故此处直接
 *      裸写单字节 bool 安全。HAL 异常事件上报(非核心)留在线程链。 */
static int xiaomi_sh_reset_atomic_callback(struct notifier_block *nb,
		unsigned long action, void *data)
{
	if (action == ACTION_SH_FAULT_FAST_NOTIFY) {
		xiaomi_touch_driver_param_t *dp = get_xiaomi_touch_driver_param(0);
		xiaomi_touch_data_t *tdata = get_xiaomi_touch_data(0);

		LOG_INFO("Switching to AP mode due to sensorhub reset (atomic)");
		g_sensorhub_recovery_ready = false;
		g_sensorhub_need_recovery = true;
		if (dp) {
			/* 先置 BP crash 首帧标记,保证标志先于任何 AP 帧产生 */
			if (dp->hardware_operation.notify_bp_crash)
				dp->hardware_operation.notify_bp_crash();
			/* 再使能 AP 中断,复用现有接口以统一 irq_enabled 标记 */
			if (dp->hardware_operation.ic_enable_irq)
				dp->hardware_operation.ic_enable_irq(true);
		}
		/* 切 AP 态:崩溃路径跳过关 BP 中断的同步 IPC,直接裸写 ssh_status */
		if (tdata)
			tdata->ssh_status = false;
	}

	return 0;
}

int xiaomi_sh_register_notifiers(void)
{
	int ret = 0;

	if (g_xiaomi_sh_notifiers_registered) {
		LOG_INFO("sensorhub notifiers already registered");
		return 0;
	}

	INIT_WORK(&g_sh_reset_work, xiaomi_sh_reset_work_func);

	/* Initialize reset notifier block */
	g_xiaomi_sh_reset_nb.notifier_call = xiaomi_sh_notifier_callback;
	/* 最高优先级,确保 SH reset 链上 touch 第一个执行,跳过 aoc/hpc 排队 */
	g_xiaomi_sh_reset_nb.priority = INT_MAX;

	/* Initialize recovery notifier block */
	g_xiaomi_sh_recovery_nb.notifier_call = xiaomi_sh_notifier_callback;
	g_xiaomi_sh_recovery_nb.priority = 0;

	/* Register reset notifier */
	ret = sh_reset_notifier_register(&g_xiaomi_sh_reset_nb);
	if (ret) {
		LOG_ERROR("failed to register sensorhub reset notifier: %d", ret);
		return ret;
	}
	LOG_INFO("sensorhub reset notifier registered successfully");

	/* Register recovery notifier */
	ret = sh_recovery_notifier_register(&g_xiaomi_sh_recovery_nb);
	if (ret) {
		LOG_ERROR("failed to register sensorhub recovery notifier: %d", ret);
		/* Rollback reset notifier registration */
		sh_reset_notifier_unregister(&g_xiaomi_sh_reset_nb);
		LOG_ERROR("rolled back sensorhub reset notifier registration");
		return ret;
	}
	LOG_INFO("sensorhub recovery notifier registered successfully");

	/* Register hardirq-safe atomic reset notifier (fast AP takeover) */
	g_xiaomi_sh_reset_atomic_nb.notifier_call = xiaomi_sh_reset_atomic_callback;
	g_xiaomi_sh_reset_atomic_nb.priority = INT_MAX;
	ret = sh_reset_fast_notifier_register(&g_xiaomi_sh_reset_atomic_nb);
	if (ret) {
		LOG_ERROR("failed to register sensorhub atomic reset notifier: %d", ret);
		sh_recovery_notifier_unregister(&g_xiaomi_sh_recovery_nb);
		sh_reset_notifier_unregister(&g_xiaomi_sh_reset_nb);
		return ret;
	}
	LOG_INFO("sensorhub atomic reset notifier registered successfully");

	g_xiaomi_sh_notifiers_registered = true;
	LOG_INFO("sensorhub reset and recovery notifiers registered successfully");

	return 0;
}
EXPORT_SYMBOL_GPL(xiaomi_sh_register_notifiers);

void xiaomi_sh_unregister_notifiers(void)
{
	if (!g_xiaomi_sh_notifiers_registered) {
		LOG_INFO("sensorhub notifiers not registered");
		return;
	}

	/* Unregister recovery notifier */
	sh_recovery_notifier_unregister(&g_xiaomi_sh_recovery_nb);
	LOG_INFO("sensorhub recovery notifier unregistered");

	/* Unregister hardirq-safe atomic reset notifier */
	sh_reset_fast_notifier_unregister(&g_xiaomi_sh_reset_atomic_nb);
	LOG_INFO("sensorhub atomic reset notifier unregistered");

	/* Unregister reset notifier */
	sh_reset_notifier_unregister(&g_xiaomi_sh_reset_nb);
	LOG_INFO("sensorhub reset notifier unregistered");

	g_xiaomi_sh_notifiers_registered = false;
	LOG_INFO("sensorhub reset and recovery notifiers unregistered successfully");
}
EXPORT_SYMBOL_GPL(xiaomi_sh_unregister_notifiers);

bool xiaomi_sh_is_notifiers_registered(void)
{
	return g_xiaomi_sh_notifiers_registered;
}
EXPORT_SYMBOL_GPL(xiaomi_sh_is_notifiers_registered);
#endif /* TOUCH_PLATFORM_XRING */

int xiaomi_touch_sensorhub_init(void)
{
#if defined(TOUCH_PLATFORM_XRING)
#if defined(THP_FIRQ_SUPPORT)
	/* register xring sh irq */
	xiaomi_touch_register_sh_irq();
#endif
	/* register xring sensorhub ipc notifier */
	xiaomi_touch_register_ipc_notifier();

	/* Register sensorhub reset and recovery notifiers */
	int ret = xiaomi_sh_register_notifiers();
	if (ret) {
		LOG_ERROR("failed to register sensorhub notifiers: %d", ret);
		return ret;
	}
#endif

	return 0;
}

int xiaomi_touch_sensorhub_exit(void)
{
#if defined(TOUCH_PLATFORM_XRING)
#if defined(THP_FIRQ_SUPPORT)
	/* register xring sh irq */
	xiaomi_touch_unregister_sh_irq();
#endif
	/* unregister xring sensorhub ipc notifier */
	xiaomi_touch_unregister_ipc_notifier();
	/* Unregister sensorhub reset and recovery notifiers */
	xiaomi_sh_unregister_notifiers();
#endif

	return 0;
}
#endif /* TOUCH_SENSORHUB_SUPPORT */
