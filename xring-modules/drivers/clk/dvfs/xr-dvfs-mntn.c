// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2025 XiaoMi, Inc.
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

#include <linux/interrupt.h>
#include "xr-dvfs-mntn.h"
#include "xr-common-hw-dvs.h"
#include "xr-dvs-cfg.h"
#include "xr-dvfs-private.h"
#include <soc/xring/dmd.h>
#include <dt-bindings/xring/xr-clock-base.h>
#include "../../debug/trace/trace.h"

#define DVS_DMD_BUFF_SIZE           512
#define DVS_DMD_ONE_LOG_SIZE_MAX    50

struct dvs_work {
	int base_id;
	struct work_struct dvs_ws;
};

static struct dvs_work g_peri_dvs_ws;
static struct dvs_work g_media_dvs_ws;

static struct workqueue_struct *g_dvs_wq;

struct dmd_client *g_dvs_client;

unsigned int g_dvs_dmd_init;

#if IS_ENABLED(CONFIG_XRING_DMD)
static struct dmd_dev dvs_dmd = {
	.name = "dvs",
	.module_name = "dvfs",
	.buff_size = DVS_DMD_BUFF_SIZE,
	.fault_level = "CRITICAL",
};
#endif

void trace_dvfs_point(struct dvfs_volt_vote *vote_inst, unsigned int cur_volt_level,
	unsigned int target_volt_level)
{
	struct dvs_hw hw = { 0 };
	uint32_t cur_volt, tar_volt;
	uint32_t dvs_state;
	bool is_low_temp;
	int ret;

	hw.base = XR_CLK_DVSMEDIA;
	hw.ch = vote_inst->channel_id;

	ret = dvs_get_cur_state(&hw, &dvs_state);
	if (ret) {
		clkerr("dvs get state fail %d\n", ret);
		return;
	}

	is_low_temp = (bool)dvfs_is_low_temperature(vote_inst);
	cur_volt = vote_inst->ops->get_volt_by_level(vote_inst->dev_id, cur_volt_level);
	tar_volt = vote_inst->ops->get_volt_by_level(vote_inst->dev_id, target_volt_level);

	trace_record_dvfs_done(vote_inst->name, is_low_temp, cur_volt,
			tar_volt, 0, dvs_state);
}
EXPORT_SYMBOL_GPL(trace_dvfs_point);

irqreturn_t dvs_timeout_interrupt_handle(int irq, void *dev)
{
	void __iomem *dvs_base = NULL;
	unsigned int base_id = (unsigned int)(uintptr_t)dev;
	struct work_struct *dvs_ws = NULL;

	if (base_id == XR_CLK_DVSPERI) {
		dvs_ws = &g_peri_dvs_ws.dvs_ws;
	} else if (base_id == XR_CLK_DVSMEDIA) {
		dvs_ws = &g_media_dvs_ws.dvs_ws;
	} else {
		clkerr("Invild base_id for dvs!\n");
		return -EINVAL;
	}

	clkinfo("dvs irq handle base %u!\n", base_id);
	dvs_base = get_xr_clk_base(base_id);
	if (!dvs_base)
		goto out;

	dvs_excep_dump(dvs_base);
	clr_dvs_intr(dvs_base);

	/* user version use DMD; debug version panic directly */
	if (IS_ENABLED(CONFIG_XRING_CLK_DEBUG))
		panic("dvs timeout irq happened!\n");
	else
		queue_work(g_dvs_wq, dvs_ws);


	return IRQ_HANDLED;
out:
	return IRQ_NONE;
}
EXPORT_SYMBOL_GPL(dvs_timeout_interrupt_handle);

static void dvs_timeout_work_handler(struct work_struct *work)
{
	int i, info_num;
	char buff[DVS_DMD_ONE_LOG_SIZE_MAX];
	char dvs_excep_info[DMD_MAX_LOG_SIZE] = { '\0' };
	struct dvs_work *dw = container_of(work, struct dvs_work, dvs_ws);
	struct dvs_dump_info *dump_info = get_dvs_cfg()->dump_info;

	/* record the base info */
	snprintf(buff, DVS_DMD_ONE_LOG_SIZE_MAX, "base_id=%d,", dw->base_id);
	strcat(dvs_excep_info, buff);

	info_num = get_dvs_cfg()->dvs_dump_size;
	/* record dvs register info */
	for (i = 0; i < info_num; i++) {
		snprintf(buff, DVS_DMD_ONE_LOG_SIZE_MAX, "%s=0x%x,", dump_info[i].info_name, dump_info[i].data);
		strcat(dvs_excep_info, buff);
	}

#if IS_ENABLED(CONFIG_XRING_DMD)
	dmd_client_record(g_dvs_client, DMD_PMD_DVS_ERROR_NO, "%s", dvs_excep_info);
#endif
}

static int dvs_worker_create(unsigned int base_id)
{
	struct work_struct *dvs_ws = NULL;

	if (base_id == XR_CLK_DVSPERI) {
		g_peri_dvs_ws.base_id = base_id;
		dvs_ws = &g_peri_dvs_ws.dvs_ws;
	} else if (base_id == XR_CLK_DVSMEDIA) {
		g_media_dvs_ws.base_id = base_id;
		dvs_ws = &g_media_dvs_ws.dvs_ws;
	} else {
		clkerr("Invild base_id for dvs!\n");
		return -EINVAL;
	}

	if (IS_ERR_OR_NULL(g_dvs_wq)) {
		g_dvs_wq = create_workqueue("dvs_work_queue");
		if (!g_dvs_wq) {
			clkerr("Failed to create dvs intr workqueue\n");
			return -ENOMEM;
		}
	}

	INIT_WORK(dvs_ws, dvs_timeout_work_handler);

	return 0;
}

static int dvs_dmd_init(unsigned int base_id)
{
	if (g_dvs_dmd_init) {
		g_dvs_dmd_init |= BIT(base_id);
		return 0;
	}

#if IS_ENABLED(CONFIG_XRING_DMD)
	/* dmd register */
	g_dvs_client = dmd_register_client(&dvs_dmd);
	if (!g_dvs_client) {
		dmd_log_err("dvs dmd client register fail\n");
		return -EIO;
	}
#endif
	g_dvs_dmd_init = BIT(base_id);

	return 0;
}

static int dvs_irq_init(struct device *dev, const char *devname,
			unsigned int irq_num, unsigned int base_id)
{
	void __iomem *dvs_base = NULL;
	int ret;

	ret = devm_request_irq(dev, irq_num, dvs_timeout_interrupt_handle,
		IRQF_SHARED, devname, (void *)(uintptr_t)(base_id));
	if (ret) {
		clkerr("media dvs request irq failed %d\n", ret);
		return ret;
	}

	/* unmask dvs timeout intr */
	dvs_base = get_xr_clk_base(base_id);
	if (!dvs_base) {
		clkerr("Failed to get base %u\n", base_id);
		return -ENOMEM;
	}
	unmask_dvs_intr(dvs_base);

	return 0;
}

int dvs_timeout_workqueue_init(struct device *dev, const char *devname,
			unsigned int irq_num, unsigned int base_id)
{
	int ret;

	ret = dvs_worker_create(base_id);
	if (ret) {
		clkerr("Failed to create dvs intr workqueue\n");
		return ret;
	}
	ret = dvs_dmd_init(base_id);
	if (ret) {
		clkerr("Failed to init dvs dmd\n");
		return ret;
	}
	ret = dvs_irq_init(dev, devname, irq_num, base_id);
	if (ret)
		clkerr("Failed to init dvs irq\n");

	return ret;
}
EXPORT_SYMBOL_GPL(dvs_timeout_workqueue_init);

void dvs_timeout_workqueue_exit(unsigned int base_id)
{
	struct work_struct *dvs_ws;

	if (base_id == XR_CLK_DVSPERI) {
		dvs_ws = &g_peri_dvs_ws.dvs_ws;
	} else if (base_id == XR_CLK_DVSMEDIA) {
		dvs_ws = &g_media_dvs_ws.dvs_ws;
	} else {
		clkerr("Invild base_id for dvs!\n");
		return;
	}

	if (g_dvs_wq != NULL) {
		flush_workqueue(g_dvs_wq);
		destroy_workqueue(g_dvs_wq);
		g_dvs_wq = NULL;
	}

	if (g_dvs_dmd_init) {
		g_dvs_dmd_init &= (~BIT(base_id));
		return;
	}

#if IS_ENABLED(CONFIG_XRING_DMD)
	if (g_dvs_client != NULL)
		dmd_unregister_client(g_dvs_client, &dvs_dmd);
#endif
}
EXPORT_SYMBOL_GPL(dvs_timeout_workqueue_exit);
