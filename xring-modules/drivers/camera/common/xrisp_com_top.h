/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *  <liangpan@xiaomi.com>
 */

#ifndef XRISPCOMTOP_H
#define XRISPCOMTOP_H

#include "xrisp_io_mgr_api.h"
#include "xrisp_sensorgroup_api.h"
#include "xrisp_log.h"

struct xrisp_com_submodule {
	char *submodule_name;
	int (*sub_init)(void);
	void (*sub_exit)(void);
};
#endif /* XRISPCOMTOP_H */
