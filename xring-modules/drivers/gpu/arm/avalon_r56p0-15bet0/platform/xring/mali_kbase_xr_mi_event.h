 // SPDX-License-Identifier: GPL-2.0-only
 /*
  * Copyright (c) 2020-2021, The Linux Foundation. All rights reserved.
  */

#ifndef __MALI_KBASE_XR_MI_EVENT_H
#define __MALI_KBASE_XR_MI_EVENT_H

#include <mali_kbase.h>
#include <linux/printk.h>

enum gpu_mievent_type {
	MI_EVENT_GPU_PAGE_FAULT = 911001017,
	MI_EVENT_GPU_HANG = 911002003,
	MI_EVENT_GPU_FENCE_TIMEOUT = 911002004,
	MI_EVENT_GPU_BUS_FAULT = 911201001,
	MI_EVENT_GPU_FAULT = 911201002,
	MI_EVENT_GPU_CS_FAULT = 911201003,
	MI_EVENT_UNHANDLE_PAGE_FAULT = 911201004,
	MI_EVENT_GPU_REGULATOR_ON_FAIL = 911201005,
	MI_EVENT_GPU_REGULATOR_OFF_FAIL = 911201006,
	MI_EVENT_GPU_IRQ_FAULT = 911202001,
	MI_EVENT_HARD_RESET_TIME_OUT = 911202002,
	MI_EVENT_GPU_BIT_STUCK = 911202003,
	MI_EVENT_GPU_INTERRUPT_TIMEOUT = 911202004,
	MI_EVENT_GPU_CS_FATAL = 911201011,
	MI_EVENT_GPU_MAX_EVENT_TYPE,
};

struct mi_event_info{
 	int event_type;
};

void kbase_xr_mievent_report_int(struct kbase_device *kbdev, struct mi_event_info *mievent);

#endif /* __MALI_KBASE_XR_MI_EVENT_H */