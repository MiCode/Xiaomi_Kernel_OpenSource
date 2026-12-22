/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#ifndef XRISP_IO_MANAGER_H
#define XRISP_IO_MANAGER_H

#include <linux/device.h>
#include <linux/types.h>
#include <linux/mutex.h>
#include <linux/atomic.h>

#define MAX_PIN_SHARE_NUM 16
#define MAX_PIN_NAME_BYTE_SIZE 32

enum pin_state {
	PIN_STATE_GET = 0,
	PIN_STATE_ACTIVE,
	PIN_STATE_SUSPEND,
	PIN_STATE_PUT,
};

struct cam_pin_state {
	struct pinctrl_state  *active;
	struct pinctrl_state  *suspend;
	enum pin_state        state;
};

struct cam_pin_desc {
	struct list_head list;
	uint32_t gpio_num;
	char     gpio_name[MAX_PIN_NAME_BYTE_SIZE];
	int      active_cnt;
	int      request_cnt;
	int      pwr_cnt;
};

struct cam_io_dt {
	uint32_t pin_share_tab_num;
	uint32_t pin_share_tab[MAX_PIN_SHARE_NUM];
	const char *pin_share_tab_names[MAX_PIN_SHARE_NUM];
};

struct io_mgr_dev {
	struct device          *dev;
	struct cam_io_dt       dt_info;
	struct pinctrl         *pinctrl;
	struct cam_pin_state   pin_stat[MAX_PIN_SHARE_NUM];
	struct list_head       pin_share_list;
	struct mutex           pin_mlock;
};

#endif /* XRISP_IO_MANAGER_H */
