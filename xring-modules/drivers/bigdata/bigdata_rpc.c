// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */
#include <linux/errno.h>
#include <linux/printk.h>
#include <bigdata_priv.h>
#include <bigdata_rpc.h>

static int __bigdata_rpc_req(struct bigdata_rpc_dev *rpc_dev, struct bigdata_msg *msg)
{
	int ret;

	if (!rpc_dev->vmng)
		return -ENODEV;

	ret = vote_mng_msg_send(rpc_dev->vmng, (uint32_t *)(msg), 4, VOTE_MNG_MSG_SYNC);
	if (ret)
		return ret;

	if (msg->ecode != BIGDATA_MSG_ECODE_OK)
		return -EIO;
	return 0;
}

int bigdata_rpc_get_volt_time(struct bigdata_dev *dev, uint8_t var_type, uint8_t sub_type, uint8_t volt_id, uint64_t *time_value)
{
	int ret;
	struct bigdata_msg msg;

	if (!dev || !time_value)
		return -EINVAL;

	memset(&msg, 0, sizeof(msg));
	msg.cmd = DVFS_GET_VOLT_TIME;
	msg.level = volt_id;
	msg.type = var_type;
	msg.sub_type = sub_type;
	ret = __bigdata_rpc_req(&dev->rpc_dev, &msg);
	if (ret) {
		pr_err("bigdata_rpc get volt time failed (sub_type=%d, volt=%u, ret=%d)\n",
		       sub_type, volt_id, ret);
		return ret;
	}

	*time_value = ((uint64_t)msg.timestamp1) << 32 | (uint64_t)msg.timestamp0;
	return 0;
}

int bigdata_rpc_reset_time(struct bigdata_dev *dev)
{
	int ret;
	struct bigdata_msg msg;

	if (!dev)
		return -EINVAL;

	memset(&msg, 0, sizeof(msg));
	msg.cmd = DVFS_SET_VOLT_TIME;

	ret = __bigdata_rpc_req(&dev->rpc_dev, &msg);
	if (ret) {
		pr_err("bigdata_rpc reset time failed (ret=%d)\n", ret);
		return ret;
	}

	return 0;
}
