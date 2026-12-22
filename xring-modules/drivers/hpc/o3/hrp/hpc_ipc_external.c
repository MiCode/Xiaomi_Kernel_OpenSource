// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2022-2026 XiaoMi, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */
#include "hpc_internal.h"
#include <linux/of.h>
#include <linux/of_platform.h>
#include <linux/atomic.h>
#include <linux/workqueue.h>
#include <soc/xring/ipc/xr_ipc_prot.h>
#include <dt-bindings/xring/platform-specific/ipc_tags_sh_ap.h>
#include <dt-bindings/xring/platform-specific/ipc_cmds_sh_ap.h>
#include <dt-bindings/xring/platform-specific/ipc_resource.h>
#include <soc/xring/sensorhub/shub_notifier.h>

struct hpc_ipc_external_global {
	struct hpc_device *hdev_dfx;
	struct mutex lock;
	bool aoc_booted;
};

static struct hpc_ipc_external_global g_hpc_ipc_ext;

static void hpc_aoc_cancel_pid(uint32_t pid)
{
	hpc_send_cancel_event(pid);
}

static int hpc_aon_reset_cb(struct notifier_block *nb,
				 unsigned long action, void *data)
{
	hpc_pm_sr_lock();

	mutex_lock(&g_hpc_ipc_ext.lock);
	if (g_hpc_ipc_ext.hdev_dfx != NULL) {
		if (g_hpc_ipc_ext.aoc_booted) {
			hpc_aoc_cancel_pid(1);
			hdev_shutdown(g_hpc_ipc_ext.hdev_dfx);
		}
		g_hpc_ipc_ext.aoc_booted = false;
	}

	mutex_unlock(&g_hpc_ipc_ext.lock);
	hpc_pm_sr_unlock();
	return NOTIFY_DONE;
}

static struct notifier_block hpc_aon_reset_notifier = {
	.notifier_call = hpc_aon_reset_cb,
};

static void npu_power_on_handler(struct work_struct *work)
{
	int ret;
	struct hpc_device *hdev = container_of(work, struct hpc_device,
				ipc_boot_on_work);

	if (!hdev) {
		hpcerr("hdev is NULL!\n");
		return;
	}
	hpc_pm_sr_lock();
	mutex_lock(&g_hpc_ipc_ext.lock);

	if (g_hpc_ipc_ext.aoc_booted) {
		(void)ap_ipc_send_sync(IPC_VC_LPIS_NS_AP_SH_AOC, TAG_SH_AOC_REE,
			CMD_SH_AOC_NPU_POWER_ON_DONE, NULL, 0);
		goto unlock;
	}

	ret = hdev_boot(hdev);
	if (ret != 0 || (!atomic_read(&hdev->power))) {
		hpcerr("aoc hpc boot fail, ret %d power count %d\n",
					ret, atomic_read(&hdev->power));
		goto unlock;
	}

	g_hpc_ipc_ext.aoc_booted = true;

	ret = ap_ipc_send_sync(IPC_VC_LPIS_NS_AP_SH_AOC, TAG_SH_AOC_REE,
		CMD_SH_AOC_NPU_POWER_ON_DONE, NULL, 0);
	if (ret != 0) {
		hpcerr("send power done msg to SH Fail:%d!\n", ret);
		if (ret == -EDOM) {
			hpcerr("sensorhub did not reply with an ack\n");
			g_hpc_ipc_ext.aoc_booted = false;
			hdev_shutdown(hdev);
			goto unlock;
		} else if (ret == -EPIPE) {
		} else {
			hpcerr("ipc channel could have been released\n");
			g_hpc_ipc_ext.aoc_booted = false;
			hdev_shutdown(hdev);
			goto unlock;
		}
	}
unlock:
	mutex_unlock(&g_hpc_ipc_ext.lock);
	hpc_pm_sr_unlock();
}

static void npu_power_off_handler(struct work_struct *work)
{
	int ret;
	struct hpc_device *hdev = container_of(work, struct hpc_device,
				ipc_boot_off_work);

	if (!hdev) {
		hpcerr("hdev is NULL!\n");
		return;
	}

	hpc_pm_sr_lock();
	mutex_lock(&g_hpc_ipc_ext.lock);

	if (!g_hpc_ipc_ext.aoc_booted) {
		hpc_pm_sr_unlock();
		mutex_unlock(&g_hpc_ipc_ext.lock);
		return;
	}

	ret = hdev_shutdown(hdev);
	if (ret != 0)
		hpcerr("hpc shutdown fail\n");
	else
		g_hpc_ipc_ext.aoc_booted = false;

	mutex_unlock(&g_hpc_ipc_ext.lock);
	hpc_pm_sr_unlock();
}

static int aoc_sh_ap_rx_callback(struct ipc_pkt *pkt,
			u16 ipc_tag, u8 cmd, void *arg)
{
	struct hpc_device *hdev = (struct hpc_device *)arg;

	if (!hdev) {
		hpcerr("hdev is NULL\n");
		return -EFAULT;
	}
	if (ipc_tag != TAG_SH_AOC_REE) {
		hpcerr("hpc ipc external protocol tag invalid\n");
		return -EPROTO;
	}

	if (cmd == CMD_SH_AOC_NPU_POWER_ON)
		queue_work(hdev->ipc_external_wq, &hdev->ipc_boot_on_work);
	else if (cmd == CMD_SH_AOC_NPU_POWER_OFF)
		queue_work(hdev->ipc_external_wq, &hdev->ipc_boot_off_work);
	else {
		hpcerr("aoc sh ipc cmd wrong\n");
		return -EPROTO;
	}
	return 0;
}

int hpc_ipc_external_handler_init(struct hpc_device *hdev, unsigned int flag)
{
	int ret = -1;

	if (!hdev) {
		hpcerr("hdev is NULL\n");
		return -EFAULT;
	}

	hdev->ipc_external_wq = alloc_ordered_workqueue("hpc_ipc_external_wq",
				WQ_HIGHPRI | WQ_MEM_RECLAIM);
	if (!hdev->ipc_external_wq) {
		hpcerr("alloc_workqueue failed\n");
		return -ENOMEM;
	}

	INIT_WORK(&hdev->ipc_boot_on_work, npu_power_on_handler);
	INIT_WORK(&hdev->ipc_boot_off_work, npu_power_off_handler);

	if (flag & MSG_SENSORHUB) {
		ret = ap_ipc_recv_register(IPC_VC_LPIS_NS_AP_SH_AOC,
			TAG_SH_AOC_REE, aoc_sh_ap_rx_callback, (void *)hdev);
		if (ret) {
			hpcerr("sh ap ipc_recv_register failed %d\n", ret);
			goto put_err_wq;
		}
	}
	mutex_init(&g_hpc_ipc_ext.lock);
	g_hpc_ipc_ext.hdev_dfx = hdev;
	g_hpc_ipc_ext.aoc_booted = false;

	sh_reset_notifier_register(&hpc_aon_reset_notifier);

	return 0;

put_err_wq:
	destroy_workqueue(hdev->ipc_external_wq);
	return ret;
}

int hpc_ipc_external_handler_deinit(struct hpc_device *hdev, unsigned int flag)
{
	int ret = -1;

	if (!hdev) {
		hpcerr("hdev is NULL\n");
		return -EFAULT;
	}

	if (flag & MSG_SENSORHUB) {
		ret = ap_ipc_recv_unregister(IPC_VC_LPIS_NS_AP_SH_AOC,
					TAG_SH_AOC_REE, aoc_sh_ap_rx_callback);
		if (ret)
			hpcerr("sh ap ipc_recv_unregister failed %d\n", ret);
	}

	sh_reset_notifier_unregister(&hpc_aon_reset_notifier);
	flush_workqueue(hdev->ipc_external_wq);
	destroy_workqueue(hdev->ipc_external_wq);
	mutex_destroy(&g_hpc_ipc_ext.lock);
	g_hpc_ipc_ext.hdev_dfx = NULL;
	g_hpc_ipc_ext.aoc_booted = false;

	return 0;
}
