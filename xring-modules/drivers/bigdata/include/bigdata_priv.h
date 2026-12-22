/* SPDX-License-Identifier: GPL-2.0-or-later */
/**
 * Copyright (C) 2026 XiaoMi, Inc.
 */

#ifndef __BIGDATA_PRIV_H__
#define __BIGDATA_PRIV_H__

#include <linux/device.h>
#include <linux/kobject.h>
#include <linux/mutex.h>
#include <soc/xring/vote_mng.h>
#include <dt-bindings/xring/common/timestamp/timestamp_dvfs.h>
#include "dvs_resource.h"

enum {
	LPIS_VOTER_LPCTRL = 0,
	LPIS_VOTER_SENSORHUB,
	LPIS_VOTER_AUDIO,
	LPIS_VOTER_TEMP,
	LPIS_VOTER_MAX,
};

struct bigdata_rpc_dev {
	struct vote_mng *vmng;
};

struct bigdata_dev {
	bool inited;
	struct class *class;
	struct device dev;

	struct bigdata_rpc_dev rpc_dev;

	struct kobject lpis_time_kobj;
	struct kobject peri_time_kobj;
	struct kobject data_reset_kobj;

	struct kobject lpis_kobj;
	struct kobject sensorhub_kobj;
	struct kobject adsp_kobj;

	struct kobject peri_kobj;
	struct kobject mainbus_kobj;
	struct kobject isp_kobj;
	struct kobject venc_kobj;
	struct kobject vdec_kobj;
	struct kobject dpu_kobj;
};
int bigdata_setup_sysfs(struct bigdata_dev *dev);
void bigdata_destroy_sysfs(struct bigdata_dev *dev);
#endif /* __BIGDATA_PRIV_H__ */
