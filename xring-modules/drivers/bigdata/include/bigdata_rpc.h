/* SPDX-License-Identifier: GPL-2.0-or-later */
/**
 * Copyright (C) 2026 XiaoMi, Inc.
 */

#ifndef __BIGDATA_RPC_H__
#define __BIGDATA_RPC_H__

#include <linux/types.h>
#include <dt-bindings/xring/common/timestamp/timestamp_dvfs.h>

struct bigdata_dev;

int bigdata_rpc_get_volt_time(struct bigdata_dev *dev, uint8_t var_type, uint8_t sub_type, uint8_t volt_id, uint64_t *time_value);

int bigdata_rpc_reset_time(struct bigdata_dev *dev);

#endif /* __BIGDATA_RPC_H__ */
