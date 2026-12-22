// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#define pr_fmt(fmt) "[XRISP_DRV][%14s] %s(%d): " fmt, "ipcm_dbg", __func__, __LINE__

#include <linux/debugfs.h>
#include <linux/kthread.h>
#include <linux/uaccess.h>
#include <linux/delay.h>
#include <linux/mutex.h>
#include <linux/string.h>

#include "xrisp_ipcm.h"
#include "xrisp_log.h"
#include "xrisp_debug.h"

static struct dentry *ipcm_dfs_dir;
static struct task_struct *ipcm_test_thread;
static bool ipcm_test_running;
static DEFINE_MUTEX(ipcm_test_lock);

static bool xrisp_ipcm_debug;
bool xrisp_ipcm_debug_is_enable(void)
{
	return xrisp_ipcm_debug;
}

static int xrisp_ipcm_msg_send_test(void *buff, size_t len)
{
	return xrisp_ipcm_msg_send_from_drv(buff, len, 0, IPCC_TOPIC_TEST);
}

static ssize_t xrisp_ipcm_send_write(struct file *file, const char __user *buf, size_t count,
				     loff_t *ppos)
{
	uint8_t kbuf[IPCM_PACKET_PAYLOAD_SIZE] = { 0 };
	int ret;

	if (count == 0 || count >= IPCM_PACKET_PAYLOAD_SIZE) {
		XRISP_PR_ERROR("invalid count=%zu\n", count);
		return -EINVAL;
	}

	if (copy_from_user(kbuf, buf, count)) {
		XRISP_PR_ERROR("copy from user failed\n");
		return -EFAULT;
	}

	ret = xrisp_ipcm_msg_send_test(kbuf, count);
	if (ret)
		XRISP_PR_ERROR("send msg failed, ret=%d\n", ret);
	else
		XRISP_PR_INFO("send msg pass, %s\n", kbuf);

	return count;
}

static const struct file_operations xrisp_ipcm_send_ops = {
	.write = xrisp_ipcm_send_write,
	.owner = THIS_MODULE,
};

static int ipcm_test_thread_fn(void *arg)
{
#define IPCM_TEST_BUF_SIZE (64)
	uint8_t buf[IPCM_TEST_BUF_SIZE] = { 0 };
	int i;
	int ret;

	for (i = 0; i < IPCM_TEST_BUF_SIZE; i++)
		buf[i] = (u8)i;

	XRISP_PR_INFO("ipcm test thread running\n");

	while (!kthread_should_stop()) {
		ret = xrisp_ipcm_msg_send_test(buf, IPCM_TEST_BUF_SIZE);
		if (ret) {
			XRISP_PR_ERROR("test send failed ret=%d\n", ret);
			break;
		}

		buf[0]++;

		msleep(20);
	}

	XRISP_PR_INFO("test thread stopped\n");
	return 0;
}

static ssize_t xrisp_ipcm_test_write(struct file *file, const char __user *buf, size_t count,
				     loff_t *ppos)
{
	char kbuf[16] = { 0 };
	int ret;

	if (count >= sizeof(kbuf))
		return -EINVAL;

	if (copy_from_user(kbuf, buf, count))
		return -EFAULT;

	kbuf[count] = '\0';
	strim(kbuf);

	mutex_lock(&ipcm_test_lock);
	if (sysfs_streq(kbuf, "start")) {
		if (ipcm_test_running) {
			ret = -EBUSY;
			goto test_out;
		}

		ipcm_test_thread = kthread_run(ipcm_test_thread_fn, NULL, "xrisp_ipcm_test");
		if (IS_ERR(ipcm_test_thread)) {
			XRISP_PR_ERROR("create test thread failed\n");
			ret = PTR_ERR(ipcm_test_thread);
			goto test_out;
		}

		ipcm_test_running = true;
		XRISP_PR_INFO("test started\n");
	} else if (sysfs_streq(kbuf, "stop")) {
		if (!ipcm_test_running) {
			XRISP_PR_INFO("test not running\n");
			ret = -EINVAL;
			goto test_out;
		}

		kthread_stop(ipcm_test_thread);

		ipcm_test_thread = NULL;
		ipcm_test_running = false;

		XRISP_PR_INFO("test stopped\n");
	} else {
		XRISP_PR_ERROR("invalid cmd, use 'start' or 'stop'\n");
		ret = -EINVAL;
	}
test_out:
	mutex_unlock(&ipcm_test_lock);
	return count;
}

static const struct file_operations xrisp_ipcm_test_ops = {
	.write = xrisp_ipcm_test_write,
	.owner = THIS_MODULE,
};

/* debug func */
static int xrisp_ipcm_msg_dump(void *data, unsigned int len)
{
	uint8_t *payload;
	char print_buf[256];
	uint32_t print_len = 0;
	int i;

	if (unlikely(!data || !len)) {
		XRISP_PR_ERROR("invalid msg\n");
		return -EINVAL;
	}

	payload = (uint8_t *)data;

	for (i = 0; i < len; i++) {
		print_len += scnprintf(print_buf + print_len, sizeof(print_buf) - print_len, "%02x ",
				      payload[i]);
		if ((i + 1) % 16 == 0 || i == len - 1) {
			XRISP_PR_INFO("%s\n", print_buf);
			print_len = 0;
			print_buf[0] = '\0';
		}
	}

	return 0;
}

static void xrisp_ipcm_topic_test_ops_register(void)
{
	xrisp_ipcm_topic_ops_register(IPCC_TOPIC_TEST, xrisp_ipcm_msg_dump);
}

static void xrisp_ipcm_topic_test_ops_unregister(void)
{
	xrisp_ipcm_topic_ops_unregister(IPCC_TOPIC_TEST);
}

int xrisp_ipcm_debugfs_init(void)
{
	struct dentry *root = xrisp_debugfs_get_root();
	struct dentry *debugfs_file = NULL;

	if (IS_ERR_OR_NULL(root)) {
		XRISP_PR_ERROR("xr-isp dir not found\n");
		return -ENOENT;
	}

	ipcm_dfs_dir = debugfs_create_dir("ipcm", root);
	if (IS_ERR_OR_NULL(ipcm_dfs_dir)) {
		XRISP_PR_ERROR("create ipcm dir failed\n");
		return -ENOENT;
	}

	debugfs_file = debugfs_create_file("send", 0600, ipcm_dfs_dir, NULL, &xrisp_ipcm_send_ops);
	if (IS_ERR_OR_NULL(debugfs_file)) {
		XRISP_PR_ERROR("create send ops failed\n");
		debugfs_remove(ipcm_dfs_dir);
		ipcm_dfs_dir = NULL;
		return -ENOENT;
	}

	debugfs_file = debugfs_create_file("test", 0600, ipcm_dfs_dir, NULL, &xrisp_ipcm_test_ops);
	if (IS_ERR_OR_NULL(debugfs_file)) {
		XRISP_PR_ERROR("create test ops failed\n");
		debugfs_remove(ipcm_dfs_dir);
		ipcm_dfs_dir = NULL;
		return -ENOENT;
	}

	debugfs_create_bool("debug_log_enable", 0600, ipcm_dfs_dir, &xrisp_ipcm_debug);

	xrisp_ipcm_topic_test_ops_register();

	return 0;
}

void xrisp_ipcm_debugfs_exit(void)
{
	if (ipcm_test_running && ipcm_test_thread) {
		kthread_stop(ipcm_test_thread);
		ipcm_test_thread = NULL;
		ipcm_test_running = false;
	}

	xrisp_ipcm_topic_test_ops_unregister();

	debugfs_remove(ipcm_dfs_dir);
	ipcm_dfs_dir = NULL;
}
