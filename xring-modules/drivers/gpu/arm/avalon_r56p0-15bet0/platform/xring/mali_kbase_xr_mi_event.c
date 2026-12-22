// SPDX-License-Identifier: GPL-2.0-only
/*
* Copyright (c) 2020-2021, The Linux Foundation. All rights reserved.
*/
#include <linux/types.h>
#include <miev/mievent.h>
#include "mali_kbase_xr_mi_event.h"

#define MI_EVENT_NUM 14

static const char *get_mievent_type_name(int event_type)
{
	switch (event_type) {
	case MI_EVENT_GPU_PAGE_FAULT:
		return "gpu_page_fault";
	case MI_EVENT_GPU_HANG:
		return "gpu_hang";
	case MI_EVENT_GPU_FENCE_TIMEOUT:
		return "gpu_fence_timeout";
	case MI_EVENT_GPU_BUS_FAULT:
		return "gpu_bus_fault";
	case MI_EVENT_GPU_FAULT:
		return "gpu_fault";
	case MI_EVENT_GPU_CS_FAULT:
		return "gpu_cs_fault";
	case MI_EVENT_UNHANDLE_PAGE_FAULT:
		return "unhandle_page_fault";
	case MI_EVENT_GPU_REGULATOR_ON_FAIL:
		return "gpu_regulator_on_fail";
	case MI_EVENT_GPU_REGULATOR_OFF_FAIL:
		return "gpu_regulator_off_fail";
	case MI_EVENT_GPU_IRQ_FAULT:
		return "gpu_irq_fault";
	case MI_EVENT_HARD_RESET_TIME_OUT:
		return "hard_reset_time_out";
	case MI_EVENT_GPU_BIT_STUCK:
		return "gpu_bit_stuck";
	case MI_EVENT_GPU_INTERRUPT_TIMEOUT:
		return "gpu_interrupt_timeout";
	case MI_EVENT_GPU_CS_FATAL:
		return "gpu_cs_fatal";
	default:
		return "unknown";
	}
}


void kbase_xr_mievent_report_int(struct kbase_device *kbdev, struct mi_event_info *mievent)
{
	struct misight_mievent *event;
	const char *event_name = NULL;
	static int err_count[MI_EVENT_NUM] = {0};

	if (!mievent)
		return;

	event_name = get_mievent_type_name(mievent->event_type);
	if (!strcmp(event_name, "unknown")) {
		dev_err(kbdev->dev, "GPU mievent report: Invalid event_type[%d]", mievent->event_type);
		return;
	}

	event  = cdev_tevent_alloc(mievent->event_type);
	if (!event)
		return;

	switch (mievent->event_type) {
	case MI_EVENT_GPU_PAGE_FAULT:
		err_count[0]++;
		dev_info(kbdev->dev, "GPU mievent report: event_type[%d], event_name[%s], err_count = %d\n",
			mievent->event_type, event_name, err_count[0]);
		cdev_tevent_add_int(event, event_name, err_count[0]);
		break;
	case MI_EVENT_GPU_HANG:
		err_count[1]++;
		dev_info(kbdev->dev, "GPU mievent report: event_type[%d], event_name[%s], err_count = %d\n",
			mievent->event_type, event_name, err_count[1]);
		cdev_tevent_add_int(event, event_name, err_count[1]);
		break;
	case MI_EVENT_GPU_FENCE_TIMEOUT:
		err_count[2]++;
		dev_info(kbdev->dev, "GPU mievent report: event_type[%d], event_name[%s], err_count = %d\n",
			mievent->event_type, event_name, err_count[2]);
		cdev_tevent_add_int(event, event_name, err_count[2]);
		break;
	case MI_EVENT_GPU_BUS_FAULT:
		err_count[3]++;
		dev_info(kbdev->dev, "GPU mievent report: event_type[%d], event_name[%s], err_count = %d\n",
			mievent->event_type, event_name, err_count[3]);
		cdev_tevent_add_int(event, event_name, err_count[3]);
		break;
	case MI_EVENT_GPU_FAULT:
		err_count[4]++;
		dev_info(kbdev->dev, "GPU mievent report: event_type[%d], event_name[%s], err_count = %d\n",
			mievent->event_type, event_name, err_count[4]);
		cdev_tevent_add_int(event, event_name, err_count[4]);
		break;
	case MI_EVENT_GPU_CS_FAULT:
		err_count[5]++;
		dev_info(kbdev->dev, "GPU mievent report: event_type[%d], event_name[%s], err_count = %d\n",
			mievent->event_type, event_name, err_count[5]);
		cdev_tevent_add_int(event, event_name, err_count[5]);
		break;
	case MI_EVENT_UNHANDLE_PAGE_FAULT:
		err_count[6]++;
		dev_info(kbdev->dev, "GPU mievent report: event_type[%d], event_name[%s], err_count = %d\n",
			mievent->event_type, event_name, err_count[6]);
		cdev_tevent_add_int(event, event_name, err_count[6]);
		break;
	case MI_EVENT_GPU_REGULATOR_ON_FAIL:
		err_count[7]++;
		dev_info(kbdev->dev, "GPU mievent report: event_type[%d], event_name[%s], err_count = %d\n",
			mievent->event_type, event_name, err_count[7]);
		cdev_tevent_add_int(event, event_name, err_count[7]);
		break;
	case MI_EVENT_GPU_REGULATOR_OFF_FAIL:
		err_count[8]++;
		dev_info(kbdev->dev, "GPU mievent report: event_type[%d], event_name[%s], err_count = %d\n",
			mievent->event_type, event_name, err_count[8]);
		cdev_tevent_add_int(event, event_name, err_count[8]);
		break;
	case MI_EVENT_GPU_IRQ_FAULT:
		err_count[9]++;
		dev_info(kbdev->dev, "GPU mievent report: event_type[%d], event_name[%s], err_count = %d\n",
			mievent->event_type, event_name, err_count[9]);
		cdev_tevent_add_int(event, event_name, err_count[9]);
		break;
	case MI_EVENT_HARD_RESET_TIME_OUT:
		err_count[10]++;
		dev_info(kbdev->dev, "GPU mievent report: event_type[%d], event_name[%s], err_count = %d\n",
			mievent->event_type, event_name, err_count[10]);
		cdev_tevent_add_int(event, event_name, err_count[10]);
		break;
	case MI_EVENT_GPU_BIT_STUCK:
		err_count[11]++;
		dev_info(kbdev->dev, "GPU mievent report: event_type[%d], event_name[%s], err_count = %d\n",
			mievent->event_type, event_name, err_count[11]);
		cdev_tevent_add_int(event, event_name, err_count[11]);
		break;
	case MI_EVENT_GPU_INTERRUPT_TIMEOUT:
		err_count[12]++;
		dev_info(kbdev->dev, "GPU mievent report: event_type[%d], event_name[%s], err_count = %d\n",
			mievent->event_type, event_name, err_count[12]);
		cdev_tevent_add_int(event, event_name, err_count[12]);
		break;
	case MI_EVENT_GPU_CS_FATAL:
		err_count[13]++;
		dev_info(kbdev->dev, "GPU mievent report: event_type[%d], event_name[%s], err_count = %d\n",
			mievent->event_type, event_name, err_count[13]);
		cdev_tevent_add_int(event, event_name, err_count[13]);
		break;
	default:
		break;
	}
	cdev_tevent_write(event);
	cdev_tevent_destroy(event);
}