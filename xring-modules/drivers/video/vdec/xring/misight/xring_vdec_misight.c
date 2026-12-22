// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#include "xring_vdec_misight.h"

#if IS_ENABLED(CONFIG_MIEV)
#include "miev/mievent.h"

#define MISIGHT_EVENT_ID 1000
#define MISIGHT_APP_ID "31000402177"
#define MISIGHT_VDEC_FREQ_EVENT "DecoderHWInfo"
#define MISIGHT_VDEC_FREQ_PARAM "DecFrequencyString"

#define RATE_STR_LEN 4096
#define MAX_USED_RATE_STR_LEN 400
static char rate_str[RATE_STR_LEN];
static uint32_t current_len;
static uint32_t last_rate;

static void xring_vdec_misight_send(void);

static void xring_vdec_misight_send(void)
{
	int ret = 0;

	struct misight_mievent *event = cdev_tevent_alloc(1000);

	if (!event)
		goto out;

	ret = cdev_tevent_add_str(event, "appId", MISIGHT_APP_ID);
	if (ret != 0)
		goto out;

	ret = cdev_tevent_add_str(event, "eventName", MISIGHT_VDEC_FREQ_EVENT);
	if (ret != 0)
		goto out;

	rate_str[current_len] = '\0';
	ret = cdev_tevent_add_str(event, MISIGHT_VDEC_FREQ_PARAM, rate_str);
	if (ret != 0)
		goto out;

	ret = cdev_tevent_write(event);
	if (ret != 0)
		goto out;

out:
	current_len = 0;
	if (event)
		cdev_tevent_destroy(event);
}

void xring_vdec_misight_append_rate(uint32_t rate)
{
	if (rate == last_rate)
		return;

	last_rate = rate;
	if (current_len >= MAX_USED_RATE_STR_LEN)
		xring_vdec_misight_send();

	int written = sprintf(rate_str + current_len, "%d,", rate);

	if (written > 0)
		current_len += written;
}

#else
void xring_vdec_misight_append_rate(uint32_t rate)
{
}
#endif
