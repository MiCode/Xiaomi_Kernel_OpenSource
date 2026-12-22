/*
 *
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 */

#ifndef UAPI_XRISP_FLASH_H
#define UAPI_XRISP_FLASH_H

#include <linux/types.h>
#include <linux/ioctl.h>

#define XRISP_FLASH_CMD_NR			(0xF)

struct _led_info {
	__u32 id;
	__u32 max_torch_current_ma;
	__u32 max_flash_current_ma;
	__u32 max_flash_timeout_ms;
};

struct led_probe_info {
	__u32 led_num;
	struct _led_info info[];
};

#define XRISP_FLASH_PROBE		\
	_IOWR('F', XRISP_FLASH_CMD_NR, struct led_probe_info)

struct _led_torch {
	__u32 id;
	__u32 current_ma;
};

struct led_torch_batch {
	__u32 led_num;
	struct _led_torch torch[];
};

#define XRISP_TORCH_BATCH_CURRENT_SET		\
	_IOWR('F', XRISP_FLASH_CMD_NR + 1, struct led_torch_batch)

#define XRISP_TORCH_BATCH_CURRENT_GET		\
	_IOWR('F', XRISP_FLASH_CMD_NR + 2, struct led_torch_batch)

struct _led_flash {
	__u32 id;
	__u32 timeout_ms;
	__u32 current_ma;
	__u32 strobe;
};

struct led_flash_batch {
	__u32 led_num;
	struct _led_flash flash[];
};

#define XRISP_FLASH_BATCH_STROBE_SET		\
	_IOWR('F', XRISP_FLASH_CMD_NR + 3, struct led_flash_batch)

#define XRISP_FLASH_BATCH_STATUS_GET		\
	_IOWR('F', XRISP_FLASH_CMD_NR + 4, struct led_flash_batch)

#ifndef __KERNEL__

#define XRISP_PROBE_BATCH_SIZE(num_leds) \
	(sizeof(struct led_probe_info) + \
	 (num_leds) * sizeof(struct _led_info))

#define XRISP_TORCH_BATCH_SIZE(num_leds) \
	(sizeof(struct led_torch_batch) + \
	 (num_leds) * sizeof(struct _led_torch))

#define XRISP_FLASH_BATCH_SIZE(num_leds) \
	(sizeof(struct led_flash_batch) + \
	 (num_leds) * sizeof(struct _led_flash))

#endif

#endif
