// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 *
 * Description: ub exception driver
 */

#define pr_fmt(fmt)	"[xr_dfx][ub]:%s %d: " fmt, __func__, __LINE__

/* platform include */
#include "dt-bindings/xring/common/mntn/mdr_pub.h"

/* public include */

/* internel include */
#include "ub.h"
#include "ub_exception.h"

static struct mdr_exception_info_s g_ub_tmo_exception = {
	.e_modid = MODID_XR_UB_TMO,
	.e_modid_end = MODID_XR_UB_TMO,
	.e_process_priority = MDR_ERR,
	.e_reboot_priority = MDR_REBOOT_NOW,
	.e_notify_core_mask = MDR_AP,
	.e_reset_core_mask = MDR_AP,
	.e_from_core = MDR_AP,
	.e_reentrant = (u32)MDR_REENTRANT_DISALLOW,
	.e_exce_type = XR_UB_TMO,
	.e_exce_subtype = 0,
	.e_upload_flag = MDR_UPLOAD_YES,
	.e_from_module = "ap",
	.e_desc = "ap",
};

static struct mdr_exception_info_s s_huf_exception = {
	.e_modid = MODID_XR_HUF_ERR,
	.e_modid_end = MODID_XR_HUF_ERR,
	.e_process_priority = MDR_ERR,
	.e_reboot_priority = MDR_REBOOT_NO,
	.e_notify_core_mask = 0,
	.e_reset_core_mask = 0,
	.e_from_core = MDR_AP,
	.e_reentrant = (u32)MDR_REENTRANT_DISALLOW,
	.e_exce_type = XR_BUS_EXCEPTION,
	.e_exce_subtype = XR_BUS_HUF,
	.e_upload_flag = MDR_UPLOAD_YES,
	.e_from_module = "huf",
	.e_desc = "ap",
};

void set_ub_tmo_flag(struct ub_device *ub_dev)
{
	ub_dev->is_tmo = true;
}

void ub_exception_process(struct ub_device *ub_dev)
{
	if (ub_dev->ub_exception_wq == NULL) {
		pr_err("invalid ub exception wq\n");
		return;
	}

	queue_work(ub_dev->ub_exception_wq, &ub_dev->ub_exception_w);
}

static void ub_exception_work_func(struct work_struct *work)
{
	struct ub_device *ub_dev = container_of(work, struct ub_device, ub_exception_w);

	pr_err("ub exception work func\n");

	if (ub_dev->is_tmo)
		mdr_syserr_process_for_ap(MODID_XR_UB_TMO, 0, 0);
	else
		mdr_system_error(MODID_XR_HUF_ERR, 0, 0);
}

int ub_exception_init(struct ub_device *ub_dev)
{
	ub_dev->ub_exception_wq = create_singlethread_workqueue("ub_exception_wq");
	if (!ub_dev->ub_exception_wq) {
		pr_err("create ub wq failed\n");
		return 0;
	}

	INIT_WORK(&ub_dev->ub_exception_w, ub_exception_work_func);

	if (!mdr_register_exception(&g_ub_tmo_exception))
		pr_err("register ub tmo exception failed\n");

	if (!mdr_register_exception(&s_huf_exception))
		pr_err("register huf exception failed\n");

	return 0;
}

void ub_exception_remove(struct ub_device *ub_dev)
{
	if (mdr_unregister_exception(s_huf_exception.e_modid))
		pr_err("unregister huf exception failed\n");

	if (mdr_unregister_exception(g_ub_tmo_exception.e_modid))
		pr_err("unregister ub tmo exception failed\n");

	cancel_work(&ub_dev->ub_exception_w);
	if (ub_dev->ub_exception_wq)
		destroy_workqueue(ub_dev->ub_exception_wq);
}
