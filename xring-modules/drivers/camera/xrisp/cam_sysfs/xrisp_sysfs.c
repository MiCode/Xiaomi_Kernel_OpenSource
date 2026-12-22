// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#define pr_fmt(fmt)  "[XRISP_DRV][%14s] %s(%d): " fmt, "sysfs", __func__, __LINE__
#define dev_fmt(fmt) "[XRISP_DRV][%s] %s(%d): " fmt, "sysfs", __func__, __LINE__

#include <linux/sysfs.h>
#include <linux/kobject.h>
#include <linux/kstrtox.h>
#include <media/v4l2-event.h>
#include <linux/completion.h>
#include <linux/delay.h>
#include <linux/kthread.h>
#include <dt-bindings/xring/platform-specific/xrisp.h>
#include "xrisp_top.h"
#include "xrisp_sysfs.h"
#include "xrisp_log.h"

struct xrisp_user_entry {
	uint32_t uid;
	struct task_struct *task;
	struct list_head list;
};

DECLARE_COMPLETION(sysfs_init_done);
static struct xrisp_sysfs_data *xrisp_sysfs_priv_p;

static void xrisp_sys_send_sig(void)
{
	struct xrisp_user_entry *entry;

	mutex_lock(&xrisp_sysfs_priv_p->prop_mtx);

	list_for_each_entry(entry, &xrisp_sysfs_priv_p->user_task_list, list) {
		if (entry->task) {
			send_sig(SIGIO, entry->task, 0);
			XRISP_PR_DEBUG("send SIGIO to %s (pid=%d, uid=%d)", entry->task->comm,
				       task_pid_nr(entry->task), entry->uid);
		}
	}

	mutex_unlock(&xrisp_sysfs_priv_p->prop_mtx);
}

static int xrisp_sysfs_send_sig_th(void *data)
{
	bool need_send_sig = false;

	while (!kthread_should_stop()) {
		mutex_lock(&xrisp_sysfs_priv_p->prop_mtx);
		if (PROP_INDEX(xrisp_sysfs_priv_p->write_idx) !=
		    PROP_INDEX(xrisp_sysfs_priv_p->read_idx)) {
			need_send_sig = true;
		} else {
			need_send_sig = false;
			set_current_state(TASK_INTERRUPTIBLE);
			XRISP_PR_DEBUG("prop ringbuf empty");
		}
		mutex_unlock(&xrisp_sysfs_priv_p->prop_mtx);

		if (need_send_sig) {
			xrisp_sys_send_sig();
			XRISP_PR_DEBUG("need read prop");
			msleep(2000);
		} else {
			schedule();
		}
	}

	xrisp_sysfs_priv_p->send_sig_th = NULL;
	return 0;
}

static ssize_t xrisp_prop_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
	ssize_t len = 0;
	u64 val;

	mutex_lock(&xrisp_sysfs_priv_p->prop_mtx);

	if (PROP_INDEX(xrisp_sysfs_priv_p->write_idx) == PROP_INDEX(xrisp_sysfs_priv_p->read_idx)) {
		XRISP_PR_DEBUG("prop ringbuf empty");
		val = 0;
	} else {
		val = xrisp_sysfs_priv_p->prop_buf[xrisp_sysfs_priv_p->read_idx];
		xrisp_sysfs_priv_p->read_idx = PROP_INDEX(xrisp_sysfs_priv_p->read_idx + 1);
	}

	mutex_unlock(&xrisp_sysfs_priv_p->prop_mtx);

	len = snprintf(buf, sizeof(val), "%llu\n", val);
	XRISP_PR_DEBUG("read data %llu", val);

	return len;
}

static ssize_t xrisp_prop_store(struct kobject *kobj, struct kobj_attribute *attr, const char *buf,
				size_t count)
{
	u64 val;
	int full_try = 0;

	if (kstrtou64(buf, 0, &val)) {
		XRISP_PR_ERROR("get write val failed");
		return -EINVAL;
	}

	XRISP_PR_DEBUG("write data %llu", val);

	mutex_lock(&xrisp_sysfs_priv_p->prop_mtx);

	while (PROP_INDEX(xrisp_sysfs_priv_p->write_idx + 1) ==
	       PROP_INDEX(xrisp_sysfs_priv_p->read_idx)) {
		XRISP_PR_INFO("prop ringbuf full");
		mutex_unlock(&xrisp_sysfs_priv_p->prop_mtx);

		if (full_try++ > 3)
			return -EINVAL;
		wake_up_process(xrisp_sysfs_priv_p->send_sig_th);
		msleep(1000);

		mutex_lock(&xrisp_sysfs_priv_p->prop_mtx);
	}

	xrisp_sysfs_priv_p->prop_buf[xrisp_sysfs_priv_p->write_idx] = val;
	xrisp_sysfs_priv_p->write_idx = PROP_INDEX(xrisp_sysfs_priv_p->write_idx + 1);

	mutex_unlock(&xrisp_sysfs_priv_p->prop_mtx);
	wake_up_process(xrisp_sysfs_priv_p->send_sig_th);

	return count;
}

static struct kobj_attribute dyn_prop_attr = __ATTR_RW(xrisp_prop);

static struct attribute *xrisp_prop_attrs[] = {
	&dyn_prop_attr.attr,
	NULL,
};

static const struct attribute_group xrisp_prop_attr_group = {
	.attrs = xrisp_prop_attrs,
};

void xrisp_sys_set_user_task(uint32_t uid)
{
	struct xrisp_user_entry *entry;

	entry = kzalloc(sizeof(*entry), GFP_KERNEL);
	if (!entry) {
		XRISP_PR_ERROR("alloc xrisp_user_entry failed");
		return;
	}

	entry->task = current;
	entry->uid = uid;

	mutex_lock(&xrisp_sysfs_priv_p->prop_mtx);
	list_add_tail(&entry->list, &xrisp_sysfs_priv_p->user_task_list);
	mutex_unlock(&xrisp_sysfs_priv_p->prop_mtx);

	XRISP_PR_DEBUG("user task add %s(pid=%d, uid=%d)", current->comm, current->pid, uid);
}

void xrisp_sys_clear_user_task(uint32_t uid)
{
	struct xrisp_user_entry *entry, *tmp;

	XRISP_PR_DEBUG("user task close %s(pid=%d, uid=%d)", current->comm, current->pid, uid);
	mutex_lock(&xrisp_sysfs_priv_p->prop_mtx);

	list_for_each_entry_safe(entry, tmp, &xrisp_sysfs_priv_p->user_task_list, list) {
		if (entry->uid == uid) {
			list_del(&entry->list);
			kfree(entry);
			XRISP_PR_INFO("user task remove %s(pid=%d, uid=%d)", current->comm,
				      current->pid, uid);
			break;
		}
	}
	mutex_unlock(&xrisp_sysfs_priv_p->prop_mtx);
}

static void xrisp_sys_clear_all_user_task(void)
{
	struct xrisp_user_entry *entry, *tmp;

	mutex_lock(&xrisp_sysfs_priv_p->prop_mtx);

	list_for_each_entry_safe(entry, tmp, &xrisp_sysfs_priv_p->user_task_list, list) {
		list_del(&entry->list);
		kfree(entry);
	}

	mutex_unlock(&xrisp_sysfs_priv_p->prop_mtx);
}

static int xrisp_prop_ringbuf_init(void)
{
	memset(xrisp_sysfs_priv_p->prop_buf, 0, sizeof(u64) * PROP_RINGBUF_SIZE);
	mutex_init(&xrisp_sysfs_priv_p->prop_mtx);
	xrisp_sysfs_priv_p->read_idx = 0;
	xrisp_sysfs_priv_p->write_idx = 0;

	xrisp_sysfs_priv_p->send_sig_th =
		kthread_run(xrisp_sysfs_send_sig_th, NULL, "xrisp_prop_sig");
	if (IS_ERR(xrisp_sysfs_priv_p->send_sig_th)) {
		XRISP_PR_ERROR("create send_sig thread fail");
		mutex_destroy(&xrisp_sysfs_priv_p->prop_mtx);
		return -EINVAL;
	}
	return 0;
}

static void xrisp_prop_ringbuf_deinit(void)
{
	kthread_stop(xrisp_sysfs_priv_p->send_sig_th);
	mutex_destroy(&xrisp_sysfs_priv_p->prop_mtx);
}

int xrisp_wait_sysfs_init_done(void)
{
	unsigned long timeout;

	timeout = wait_for_completion_timeout(&sysfs_init_done, msecs_to_jiffies(500));
	if (timeout)
		return 0;

	XRISP_PR_ERROR("xrisp sysfs init timeout");
	return -ETIMEDOUT;
}

static void xrisp_sysfs_init_done(void)
{
	complete_all(&sysfs_init_done);
}

int xrisp_sysfs_init(void)
{
	int ret = 0;

	xrisp_sysfs_priv_p = kzalloc(sizeof(struct xrisp_sysfs_data), GFP_KERNEL);
	if (!xrisp_sysfs_priv_p)
		return -ENOMEM;

	xrisp_sysfs_priv_p->kobj = xrisp_get_isp_kobj();
	if (!xrisp_sysfs_priv_p->kobj) {
		XRISP_PR_ERROR("get xrisp kobj fail");
		goto kfree_mem;
	}
	ret = sysfs_create_group(xrisp_sysfs_priv_p->kobj, &xrisp_prop_attr_group);
	if (ret) {
		XRISP_PR_ERROR("sysfs_create_group fail");
		goto remove_link;
	}

	INIT_LIST_HEAD(&xrisp_sysfs_priv_p->user_task_list);
	ret = xrisp_prop_ringbuf_init();
	if (ret)
		goto remove_group;

	ret = xrisp_class_init();
	if (ret) {
		XRISP_PR_ERROR("xrisp class init fail");
		goto deinit_prop;
	}
	xrisp_sysfs_init_done();

	return 0;

deinit_prop:
	xrisp_prop_ringbuf_deinit();

remove_group:
	sysfs_remove_group(xrisp_sysfs_priv_p->kobj, &xrisp_prop_attr_group);

remove_link:
	xrisp_put_isp_kobj();

kfree_mem:
	kfree(xrisp_sysfs_priv_p);
	xrisp_sysfs_priv_p = NULL;

	return ret;
}

void xrisp_sysfs_exit(void)
{
	struct kobject *xrisp_kobj;

	if (!xrisp_sysfs_priv_p)
		return;

	xrisp_sys_clear_all_user_task();
	xrisp_prop_ringbuf_deinit();
	xrisp_class_exit();

	if (xrisp_sysfs_priv_p->kobj) {
		xrisp_kobj = xrisp_sysfs_priv_p->kobj;
		sysfs_remove_group(xrisp_kobj, &xrisp_prop_attr_group);
		kobject_put(xrisp_kobj);
	}

	kfree(xrisp_sysfs_priv_p);
}
