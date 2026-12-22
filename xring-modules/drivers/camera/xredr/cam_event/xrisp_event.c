// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/debugfs.h>
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/slab.h>
#include <linux/vmalloc.h>
#include <linux/types.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/of_irq.h>
#include <linux/irq.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/poll.h>
#include <linux/spinlock.h>
#include <linux/device.h>
#include <linux/errno.h>
#include <linux/ioctl.h>
#include <linux/ktime.h>
#include <linux/sched/clock.h>

#include "xrisp_edr_common.h"
#include "xrisp_mdr_common.h"
#include <dt-bindings/xring/platform-specific/isp_edr_interface.h>


#define DEVICE_NAME  "edr_device"
#define CLASS_NAME   "edr_class"
#define DEVICE_MAJOR 0
#define DEVICE_MINOR 0
#define DEVICE_COUNT 1


DECLARE_WAIT_QUEUE_HEAD(sync_wq);

struct edr_node *edr_data;
static dev_t edr_dev;
static struct cdev edr_cdev;
static struct class *edr_class;
static struct device *edr_device;

static bool g_edr_event_inited;

struct tm edr_time;
EXPORT_SYMBOL(edr_time);

bool signal_quit_flag;
EXPORT_SYMBOL(signal_quit_flag);
bool mdr_submit_control = true;
EXPORT_SYMBOL(mdr_submit_control);

static edr_ipc_send_t edr_ipc_send_ptr;

void edr_register_ipc_send(edr_ipc_send_t func)
{
	edr_ipc_send_ptr = func;
}
EXPORT_SYMBOL(edr_register_ipc_send);

static edr_ramlog_level_set_t edr_ramlog_level_ptr;

void edr_register_ramlog_level(edr_ramlog_level_set_t func)
{
	edr_ramlog_level_ptr = func;
}
EXPORT_SYMBOL(edr_register_ramlog_level);

cam_get_log_level_func_t edr_get_log_level_ptr;
EXPORT_SYMBOL(edr_get_log_level_ptr);

void edr_register_get_log_level(cam_get_log_level_func_t func)
{
	edr_get_log_level_ptr = func;
}
EXPORT_SYMBOL(edr_register_get_log_level);

void edr_wake_event_queue(void)
{
	if (!edr_data)
		return;
	wake_up_interruptible(&edr_data->wq);
}
EXPORT_SYMBOL(edr_wake_event_queue);

void edr_flush_event_queue(void)
{
	edr_info("event queue flushed enter");
	struct edr_msg *event, *tmp;

	if (!edr_data)
		return;

	mutex_lock(&edr_data->lock);
	list_for_each_entry_safe(event, tmp, &edr_data->head, list) {
		list_del(&event->list);
		kfree(event);
	}
	mutex_unlock(&edr_data->lock);

	/* wake blocked edr_read so user-space can exit promptly */
	wake_up_interruptible(&edr_data->wq);

	edr_info("event queue flushed exit");
}
EXPORT_SYMBOL(edr_flush_event_queue);

static int edr_open(struct inode *inode, struct file *filp)
{
	return 0;
}

static int edr_release(struct inode *inode, struct file *filp)
{
	return 0;
}

static ssize_t edr_read(struct file *filp, char __user *buf, size_t count, loff_t *f_pos)
{
	ssize_t ret = 0;
	struct edr_msg *event = NULL;
	struct edr_msg tmp_event;
	const size_t user_edr_msg_size = sizeof(struct edr_msg) - sizeof(struct list_head);

	if (filp->f_flags & O_NONBLOCK) {
		mutex_lock(&edr_data->lock);
		if (list_empty(&edr_data->head)) {
			ret = -EAGAIN;
			goto unlock_data;
		}
	} else {
		if (wait_event_interruptible(edr_data->wq,
					     !list_empty(&edr_data->head) ||
					     signal_quit_flag))
			return -ERESTARTSYS;
		mutex_lock(&edr_data->lock);
		if (list_empty(&edr_data->head)) {
			/* queue was drained between wakeup and lock, e.g. by flush */
			ret = -EAGAIN;
			goto unlock_data;
		}
	}

	event = list_first_entry(&edr_data->head, struct edr_msg, list);
	/* copy to kernel buffer and release lock before copy_to_user,so flush is never blocked by a slow user-space page fault */
	memcpy(&tmp_event, event, sizeof(tmp_event));
	list_del(&event->list);
	kfree(event);
	mutex_unlock(&edr_data->lock);

	if (copy_to_user(buf, &tmp_event, user_edr_msg_size))
		return -EFAULT;

	return user_edr_msg_size;

unlock_data:
	mutex_unlock(&edr_data->lock);
	return ret;
}

void submit_api(struct edr_exception_msg *event)
{
	struct edr_msg *drv_event;

	if (event == NULL) {
		edr_err("event is null");
		return;
	}

	drv_event = kmalloc(sizeof(struct edr_msg), GFP_ATOMIC);
	if (!drv_event)
		return;

	drv_event->opcode                             = EDR_MSG_OPCODE_EXCEPTION_EVENT;
	drv_event->mdr_needed                         = 0;
	drv_event->reserved                           = 0;
	drv_event->msg_id                             = 0;
	drv_event->timestamp                          = 0;

	drv_event->exception_event.need_callback = event->need_callback;
	drv_event->exception_event.dev_id = event->dev_id;
	drv_event->exception_event.main_type = event->main_type;
	drv_event->exception_event.sub_type = event->sub_type;
	drv_event->exception_event.log_dump_mask = event->log_dump_mask;
	drv_event->exception_event.frame_id = event->frame_id;

	memset(drv_event->exception_event.mdr_path, '\0', sizeof(drv_event->exception_event.mdr_path));

#if EDR_DEBUG
	edr_info("edr submit: ");
	edr_info("dev_id[%d]", drv_event->exception_event.dev_id);
	edr_info("need_callback[%d]", drv_event->exception_event.need_callback);
	edr_info("maintype[%d]", drv_event->exception_event.main_type);
	edr_info("subtype[%d]", drv_event->exception_event.sub_type);
	edr_info("logdumpmask[%d]", drv_event->exception_event.log_dump_mask);
	edr_info("frame_id[%llu]", drv_event->exception_event.frame_id);
	edr_info("logpath[%s][%lu]", drv_event->exception_event.mdr_path, sizeof(struct edr_msg));
#endif
	mutex_lock(&edr_data->lock);
	list_add_tail(&drv_event->list, &edr_data->head);
	mutex_unlock(&edr_data->lock);
	wake_up_interruptible(&edr_data->wq);
}

void submit_fw_api(struct edr_msg *event)
{
	struct edr_msg *fw_event;

	if (event == NULL) {
		edr_err("event is null");
		return;
	}

	fw_event = kmalloc(sizeof(struct edr_msg), GFP_ATOMIC);
	if (!fw_event)
		return;

	fw_event->opcode                             = event->opcode;
	fw_event->mdr_needed                         = event->mdr_needed;
	fw_event->reserved                           = event->reserved;
	fw_event->msg_id                             = event->msg_id;
	fw_event->timestamp                          = event->timestamp;
	fw_event->exception_event.need_callback      = event->exception_event.need_callback;
	fw_event->exception_event.dev_id             = event->exception_event.dev_id;
	fw_event->exception_event.main_type          = event->exception_event.main_type;
	fw_event->exception_event.sub_type           = event->exception_event.sub_type;
	fw_event->exception_event.log_dump_mask      = event->exception_event.log_dump_mask;
	fw_event->exception_event.frame_id           = event->exception_event.frame_id;

#if EDR_DEBUG
	edr_debug("edr submit: ");
	edr_debug("opcode: %d", fw_event->opcode);
	edr_info("mdr_needed: %d", fw_event->mdr_needed);
	edr_info("reserved: %d", fw_event->reserved);
	edr_debug("msg_id: %d", fw_event->msg_id);
	edr_debug("timestamp: %lld", fw_event->timestamp);
#endif
	mutex_lock(&edr_data->lock);
	list_add_tail(&fw_event->list, &edr_data->head);
	mutex_unlock(&edr_data->lock);
	//just exception go mdr
	if (fw_event->opcode == EDR_MSG_OPCODE_EXCEPTION_EVENT) {
		if (mdr_submit_control) {
			if (!fw_event->mdr_needed) {
				wake_up_interruptible(&edr_data->wq);
				return;
			}
			if (fw_event->exception_event.main_type == EDR_MIPI && fw_event->reserved == 1) {
				edr_info("dpin hotplug, no need to send mdr");
				wake_up_interruptible(&edr_data->wq);
				return;
			}
			//type/subtype translate to modid
			uint32_t modid;

			modid = xrisp_exception_to_mdr(fw_event->exception_event.main_type, fw_event->exception_event.sub_type);
			if (modid > MODID_ISP_CVE_LA_DATA_OF_ERROR) {
				edr_err("unknown modid for type[%d] subtype[%d], drop event",
					fw_event->exception_event.main_type,
					fw_event->exception_event.sub_type);
				mutex_lock(&edr_data->lock);
				list_del(&fw_event->list);
				mutex_unlock(&edr_data->lock);
				kfree(fw_event);
				return;
			}
			//submit modid exception to mdr
			mdr_system_error(modid, 0, 0);
		} else {
			wake_up_interruptible(&edr_data->wq);
			return;
		}
	} else {
		wake_up_interruptible(&edr_data->wq);
		return;
	}
}

void submit_api_sync(struct edr_msg *event)
{
	struct edr_msg *value;

	if (event == NULL) {
		edr_err("event is null");
		return;
	}

	value = kmalloc(sizeof(struct edr_msg), GFP_ATOMIC);
	if (!value)
		return;

	value->opcode = event->opcode;
	value->mdr_needed = event->mdr_needed;
	value->reserved = event->reserved;
	value->msg_id = event->msg_id;
	value->timestamp = event->timestamp;
	value->exception_event.need_callback = event->exception_event.need_callback;
	value->exception_event.dev_id = event->exception_event.dev_id;
	value->exception_event.main_type = event->exception_event.main_type;
	value->exception_event.sub_type = event->exception_event.sub_type;
	value->exception_event.log_dump_mask = event->exception_event.log_dump_mask;
	value->exception_event.frame_id = event->exception_event.frame_id;

	strscpy(value->exception_event.mdr_path, event->exception_event.mdr_path, sizeof(value->exception_event.mdr_path) - 1);
	value->exception_event.mdr_path[sizeof(value->exception_event.mdr_path) - 1] = '\0';

	edr_info("type[%d]", value->exception_event.main_type);
	edr_info("subtype[%d]", value->exception_event.sub_type);
	edr_info("logdumpmask[%d]", value->exception_event.log_dump_mask);
	edr_info("mdrpath[%s]", value->exception_event.mdr_path);

	mutex_lock(&edr_data->lock);
	list_add_tail(&value->list, &edr_data->head);
	mutex_unlock(&edr_data->lock);

	wake_up_interruptible(&edr_data->wq);
}

static ssize_t edr_write(struct file *filp, const char __user *buf, size_t count, loff_t *f_pos)
{
	struct edr_exception_msg event;
	struct edr_msg data = { 0 };
	char message[64] = {0};
	char cmd_str[64] = {0};
	int cmd_val1 = 0;
	int cmd_val2 = 0;
	int cmd_val3 = 0;
	size_t write_size = 0;
	int argc = 0;
	struct edr_msg *drv_event;

	edr_info("edr write");
	write_size = min(count, sizeof(message));

	if (copy_from_user(message, buf, write_size))
		return -EFAULT;
	message[sizeof(message) - 1] = '\0';

	argc = sscanf(message, "%10s %d %d %d", cmd_str, &cmd_val1, &cmd_val2, &cmd_val3);
	if (strcmp(cmd_str, "except_inject") == 0) {
		if (argc < 4) {
			edr_err("exception_inject need 4 parameter");
		} else {
			edr_info("exception inject %d, %d, %d", cmd_val1, cmd_val2, cmd_val3);
			event.need_callback = 0;
			event.dev_id = -1;
			event.main_type = cmd_val1;
			event.sub_type = cmd_val2;
			event.log_dump_mask = cmd_val3;
			event.frame_id = 0;
			submit_api(&event);
		}
	} else if (strcmp(cmd_str, "mdr_control") == 0) {
		if (argc < 2) {
			edr_err("exception_inject need 2 parameter");
		} else {
			edr_info("mdr_control %d", cmd_val1);
			if (cmd_val1 == 0)
				mdr_submit_control = false;
			else
				mdr_submit_control = true;
		}
	} else if (strcmp(cmd_str, "ipc2isp") == 0) {
		edr_info("trigger ipc2isp");
		data.msg_id = 1;
		data.opcode = 2;
		data.buf_info.size = 16384;
		data.buf_info.hwaddr = 0xffff00;
		if (edr_ipc_send_ptr)
			edr_ipc_send_ptr(&data, sizeof(struct edr_msg), 1);
	} else if (strcmp(cmd_str, "mm_dump") == 0) {
		drv_event = kmalloc(sizeof(struct edr_msg), GFP_ATOMIC);
		if (!drv_event)
			return -ENOMEM;
		edr_info("trigger mm_dump");
		drv_event->opcode = EDR_MSG_OPCODE_MM_DUMP;
		mutex_lock(&edr_data->lock);
		list_add_tail(&drv_event->list, &edr_data->head);
		mutex_unlock(&edr_data->lock);
		wake_up_interruptible(&edr_data->wq);
	} else {
		edr_err("unknow cmd:%s", message);
	}
	return write_size;
}

static unsigned int edr_poll(struct file *filp, poll_table *wait)
{
	unsigned int mask = 0;

	poll_wait(filp, &edr_data->wq, wait);

	mutex_lock(&edr_data->lock);
	if (!list_empty(&edr_data->head)) {
		mask |= POLLIN | POLLRDNORM;
		edr_debug("edr poll data");
	}
	mutex_unlock(&edr_data->lock);

	return mask;
}

static long edr_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	long ret = 0;
	struct EdrIpcAp2Isp cmd_data;
	int sig;

	switch (cmd) {
	case EDR_CMD_COREDUMP:
		if (copy_from_user(&cmd_data, (void *)arg, sizeof(struct EdrIpcAp2Isp)))
			return -EFAULT;
#if EDR_DEBUG
		edr_debug("EdripcAp2Isp cmd data is:");
		edr_debug("msg_id[%llu]", cmd_data.msgid);
		edr_debug("opcode[0x%x]", cmd_data.opcode);
		edr_debug("size[%d]", cmd_data.buf_info.size);
		edr_debug("iova[0x%llx]", cmd_data.buf_info.hwaddr);
#endif
		//send ipc to fw
		if (edr_ipc_send_ptr)
			edr_ipc_send_ptr(&cmd_data, sizeof(struct EdrIpcAp2Isp), 1);
		break;
	case EDR_CMD_TIMEZONE:
		if (copy_from_user(&cmd_data, (void *)arg, sizeof(struct EdrIpcAp2Isp)))
			return -EFAULT;
#if EDR_DEBUG
		edr_debug("EdripcAp2Isp cmd data is:");
		edr_debug("msg_id[%llu]", cmd_data.msgid);
		edr_debug("opcode[0x%x]", cmd_data.opcode);
		edr_debug("month[%d]", cmd_data.edrtimezone.month);
		edr_debug("day[%d]", cmd_data.edrtimezone.day);
		edr_debug("hour[%d]", cmd_data.edrtimezone.hour);
#endif
		edr_time.tm_mon = cmd_data.edrtimezone.month;
		edr_time.tm_mday = cmd_data.edrtimezone.day;
		edr_time.tm_hour = cmd_data.edrtimezone.hour;
		break;
	case EDR_CMD_EXIT:
		edr_drv_submit_api(EDR_MSG_OPCODE_THREAD_EXIT, EDR_MSG_OPCODE_THREAD_EXIT, EDR_MSG_OPCODE_THREAD_EXIT, 0, 0, 0);
		break;
	case EDR_CMD_LOGDONE:
		edr_info("edr log dump complete");
		atomic_set(&sync_done, 1);
		wake_up(&sync_wq);
		break;
	case EDR_CMD_FAULT_INJECT_CANCEL:
		if (copy_from_user(&cmd_data, (void *)arg, sizeof(struct EdrIpcAp2Isp)))
			return -EFAULT;
#if EDR_DEBUG
		edr_info("EdripcAp2Isp cmd data is:");
		edr_info("msg_id[%llu]", cmd_data.msgid);
		edr_info("opcode[0x%x]", cmd_data.opcode);
		edr_info("cmd[%d]", cmd_data.faultinject.cmd);
		edr_info("res[0x%x]", cmd_data.faultinject.cameraid);
		edr_info("sensorid[%d]", cmd_data.faultinject.sensorid);
		edr_info("intefaceid[%d]", cmd_data.faultinject.interfaceid);
		edr_info("param[%s]", cmd_data.faultinject.param);
#endif
		//send ipc to fw
		if (edr_ipc_send_ptr)
			edr_ipc_send_ptr(&cmd_data, sizeof(struct EdrIpcAp2Isp), 1);
		break;
	case EDR_CMD_FW_LOG_LEVEL:
		if (copy_from_user(&cmd_data, (void *)arg, sizeof(struct EdrIpcAp2Isp)))
			return -EFAULT;
		edr_debug("EdripcAp2Isp cmd data is:");
		edr_debug("msg_id[%llu]", cmd_data.msgid);
		edr_debug("opcode[0x%x]", cmd_data.opcode);
		edr_debug("loglevel: [%d]", cmd_data.loglevel);
		if (edr_ramlog_level_ptr)
			edr_ramlog_level_ptr(cmd_data.loglevel);
		break;
	case EDR_SIG_NOTIFY_CMD:
		if (copy_from_user(&sig, (void *)arg, sizeof(int)))
			return -EFAULT;
		edr_info("receive sig: %d", sig);
		signal_quit_flag = true;
		break;
	default:
		ret = -ENOTTY;
	}
	return ret;
}

static const struct file_operations edr_fops = {
	.owner = THIS_MODULE,
	.open = edr_open,
	.release = edr_release,
	.read = edr_read,
	.write = edr_write,
	.poll = edr_poll,
	.unlocked_ioctl = edr_ioctl,
};

static int __init xring_edr_event_init(void)
{
	int ret;

	edr_info("event init");
	if (g_edr_event_inited) {
		edr_info("edr event is already initialized! ");
		return 0;
	}

	edr_data = kmalloc(sizeof(struct edr_node), GFP_KERNEL);
	if (edr_data == NULL)
		return -ENOMEM;

	INIT_LIST_HEAD(&edr_data->head);
	mutex_init(&edr_data->lock);
	init_waitqueue_head(&edr_data->wq);

	ret = alloc_chrdev_region(&edr_dev, DEVICE_MINOR, DEVICE_COUNT, DEVICE_NAME);
	if (ret < 0) {
		kfree(edr_data);
		return ret;
	}
	cdev_init(&edr_cdev, &edr_fops);
	edr_cdev.owner = THIS_MODULE;

	ret = cdev_add(&edr_cdev, edr_dev, DEVICE_COUNT);
	if (ret < 0) {
		unregister_chrdev_region(edr_dev, DEVICE_COUNT);
		kfree(edr_data);
		return ret;
	}

	// creaste device class
	edr_class = class_create(CLASS_NAME);
	if (IS_ERR(edr_class)) {
		edr_err("failed to create device class");
		cdev_del(&edr_cdev);
		unregister_chrdev_region(edr_dev, DEVICE_COUNT);
		kfree(edr_data);
		return PTR_ERR(edr_class);
	}

	// create device node
	edr_device = device_create(edr_class, NULL, edr_dev, NULL, DEVICE_NAME);
	if (IS_ERR(edr_device)) {
		edr_err("failed to create device node");
		class_destroy(edr_class);
		cdev_del(&edr_cdev);
		unregister_chrdev_region(edr_dev, DEVICE_COUNT);
		kfree(edr_data);
		return PTR_ERR(edr_device);
	}

	// mdr register
	xrisp_mdr_exception_register();
	g_edr_event_inited = true;

	xring_mdr_init();
	return 0;
}
static void __exit xring_edr_event_exit(void)
{
	struct edr_msg *event, *tmp;

	mutex_lock(&edr_data->lock);
	list_for_each_entry_safe(event, tmp, &edr_data->head, list) {
		list_del(&event->list);
		kfree(event);
	}
	mutex_unlock(&edr_data->lock);
	kfree(edr_data);

	device_destroy(edr_class, edr_dev);
	class_destroy(edr_class);
	cdev_del(&edr_cdev);
	unregister_chrdev_region(edr_dev, DEVICE_COUNT);
	xrisp_mdr_exception_unregister();
	xring_mdr_exit();
	edr_info("event exit");
}

module_init(xring_edr_event_init);
module_exit(xring_edr_event_exit);

MODULE_AUTHOR("fang jun<fangjun3@xiaomi.com>");
MODULE_DESCRIPTION("x-ring edr event");
MODULE_LICENSE("GPL v2");
#if KERNEL_VERSION(6, 18, 0) <= LINUX_VERSION_CODE
MODULE_IMPORT_NS("VFS_internal_I_am_really_a_filesystem_and_am_NOT_a_driver");
#else
MODULE_IMPORT_NS(VFS_internal_I_am_really_a_filesystem_and_am_NOT_a_driver);
#endif
