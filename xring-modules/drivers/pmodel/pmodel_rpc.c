// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */
#include <linux/errno.h>
#include <linux/printk.h>
#include <pmodel_priv.h>
#include <pmodel_rpc.h>

static int __pmodel_rpc_req(struct pmodel_rpc_dev *rpc_dev, struct pmodel_msg *msg, uint32_t cmd, uint32_t var_type)
{
	int ret;

	msg->cmd = (uint8_t)cmd;
	msg->ecode = PMODEL_MSG_ECODE_UNKNOWN;
	msg->dst = (uint8_t)rpc_dev->dst_id;
	msg->var_type = (uint8_t)var_type;

	if (!rpc_dev->vmng)
		return -ENODEV;

	ret = vote_mng_msg_send(rpc_dev->vmng, (uint32_t *)(msg), 4, VOTE_MNG_MSG_SYNC);
	if (ret)
		return ret;

	if (msg->ecode != PMODEL_MSG_ECODE_OK)
		return -EIO;
	return 0;
}

int pmodel_rpc_dpm_per_ch_cfg_get(struct pmodel_dpm_dev *dpm_dev, uint32_t pmhub_ch, struct pmodel_msg *msg)
{
	int ret;
	struct pmodel_data *pmodel;
	struct pmhub_dev *pmhub;
	struct pmhub_per_ch_cfg *cfg = (struct pmhub_per_ch_cfg *)msg->params;

	if (!dpm_dev)
		return -ENODEV;

	pmodel = dpm_dev->pmodel;
	pmhub = &pmodel->pmhub;
	cfg->ch = pmhub_ch;

	ret = __pmodel_rpc_req(&pmhub->rpc_dev, msg, PMODEL_MSG_CMD_VAR_GET, PMODEL_MSG_VAR_PMHUB_PER_CH_CFG);
	if (ret) {
		pr_err("pmodel_rpc per-ch %u failed %d\n", pmhub_ch, ret);
		return ret;
	}

	return 0;
}

int pmodel_rpc_dpm_per_ch_cfg_set(struct pmodel_dpm_dev *dpm_dev, uint32_t pmhub_ch, struct pmodel_msg *msg)
{
	int ret;
	struct pmodel_data *pmodel;
	struct pmhub_dev *pmhub;
	struct pmhub_per_ch_cfg *cfg = (struct pmhub_per_ch_cfg *)msg->params;

	if (!dpm_dev)
		return -ENODEV;

	pmodel = dpm_dev->pmodel;
	pmhub = &pmodel->pmhub;
	cfg->ch = pmhub_ch;
	ret = __pmodel_rpc_req(&pmhub->rpc_dev, msg, PMODEL_MSG_CMD_VAR_SET, PMODEL_MSG_VAR_PMHUB_PER_CH_CFG);
	if (ret)
		pr_err("pmodel_rpc per-ch %u failed %d\n", pmhub_ch, ret);

	return ret;
}

int pmodel_rpc_dpm_trans_mode_get(struct pmodel_dpm_dev *dpm_dev, uint32_t dpm_ch, struct pmodel_msg *msg)
{
	int ret;
	struct dpm_trans_mode *mode = (struct dpm_trans_mode *)msg->params;

	if (!dpm_dev)
		return -ENODEV;

	mode->ch = dpm_ch;
	ret = __pmodel_rpc_req(&dpm_dev->rpc_dev, msg, PMODEL_MSG_CMD_VAR_GET, PMODEL_MSG_VAR_DPM_TRANS_MODE);
	if (ret) {
		pr_err("dpm %u get transmode failed %d\n", dpm_ch, ret);
		return ret;
	}

	return 0;
}

int pmodel_rpc_dpm_trans_mode_set(struct pmodel_dpm_dev *dpm_dev, uint32_t dpm_ch, struct pmodel_msg *msg)
{
	int ret;
	struct dpm_trans_mode *mode = (struct dpm_trans_mode *)msg->params;

	if (!dpm_dev)
		return -ENODEV;

	mode->ch = dpm_ch;
	ret = __pmodel_rpc_req(&dpm_dev->rpc_dev, msg, PMODEL_MSG_CMD_VAR_SET, PMODEL_MSG_VAR_DPM_TRANS_MODE);
	if (ret) {
		pr_err("dpm %u set transmode failed %d\n", dpm_ch, ret);
		return ret;
	}

	return 0;
}

int pmodel_rpc_req_dpm_restart(struct pmodel_dpm_dev *dpm_dev)
{
	int ret;
	struct pmodel_msg msg;

	ret = __pmodel_rpc_req(&dpm_dev->rpc_dev, &msg, PMODEL_MSG_CMD_VAR_SET, PMODEL_MSG_VAR_PMODEL_RESTART);
	if (ret) {
		pr_err("dpm %s restart failed %d\n", dpm_dev->name, ret);
		return ret;
	}

	return 0;
}

bool pmodel_rpc_dpm_restart_valid(struct pmodel_dpm_dev *dpm_dev)
{
	int ret;
	struct pmodel_msg msg;
	union _cmd_param *para = (union _cmd_param *)(msg.params);

	ret = __pmodel_rpc_req(&dpm_dev->rpc_dev, &msg, PMODEL_MSG_CMD_VAR_GET, PMODEL_MSG_VAR_DPM_RESTART_VALID);
	if (ret) {
		pr_err("dpm %s restart failed %d\n", dpm_dev->name, ret);
		return false;
	}
	return para->restart_pending ? false : true;
}

int pmodel_rpc_dpm_total_energy_get(struct pmodel_dpm_dev *dpm_dev, uint32_t dpm_ch, uint64_t *total_energy)
{
	int ret;
	struct pmodel_msg msg;
	union _cmd_param *para = (union _cmd_param *)(msg.params);

	para->energy.ch = dpm_ch;
	ret = __pmodel_rpc_req(&dpm_dev->rpc_dev, &msg, PMODEL_MSG_CMD_VAR_GET, PMODEL_MSG_VAR_DPM_TOTAL_ENERGY);
	if (ret) {
		pr_err("pmodel get total energy failed %d\n", ret);
		return msg.ecode;
	}
	*total_energy = para->energy.energy_nj_lo | ((uint64_t)para->energy.energy_nj_hi << 32);
	return 0;
}

int pmodel_rpc_dpm_leak_energy_get(struct pmodel_dpm_dev *dpm_dev, uint32_t dpm_ch, uint64_t *leak_energy)
{
	int ret;
	struct pmodel_msg msg;
	union _cmd_param *para = (union _cmd_param *)(msg.params);

	para->energy.ch = dpm_ch;
	ret = __pmodel_rpc_req(&dpm_dev->rpc_dev, &msg, PMODEL_MSG_CMD_VAR_GET, PMODEL_MSG_VAR_DPM_LEAK_ENERGY);
	if (ret) {
		pr_err("pmodel get total energy failed %d\n", ret);
		return msg.ecode;
	}
	*leak_energy = para->energy.energy_nj_lo | ((uint64_t)para->energy.energy_nj_hi << 32);
	return 0;
}

int pmodel_rpc_dpm_power_get(struct pmodel_dpm_dev *dpm_dev, uint32_t dpm_ch, struct pmodel_msg *msg)
{
	int ret;
	union _cmd_param *para = (union _cmd_param *)(msg->params);

	para->power.ch = dpm_ch;
	ret = __pmodel_rpc_req(&dpm_dev->rpc_dev, msg, PMODEL_MSG_CMD_VAR_GET, PMODEL_MSG_VAR_DPM_INSTANT_POWER);
	if (ret) {
		pr_err("pmodel get power failed %d\n", ret);
		return ret;
	}
	return 0;
}

int pmodel_rpc_pmhub_io_cfg(struct pmhub_dev *pmhub, uint64_t pa, uint32_t size)
{
	int ret;
	struct pmodel_msg msg;
	union _cmd_param *para = (union _cmd_param *)(msg.params);

	para->iopa.iopa_l = (unsigned int)(pa & 0xffffffff);
	para->iopa.iopa_h = (unsigned int)((pa >> 32) & 0xffffffff);
	para->iopa.iopa_size = size;
	ret = __pmodel_rpc_req(&pmhub->rpc_dev, &msg, PMODEL_MSG_CMD_VAR_SET, PMODEL_MSG_VAR_PMHUB_OFFLINE_IOPA);
	if (ret) {
		pr_err("pmodel set io cfg failed %d\n", ret);
		return ret;
	}
	return 0;
}

int pmodel_rpc_pmhub_offline_cfg(struct pmhub_dev *pmhub, uint64_t offline_ch_mask)
{
	int ret;
	uint32_t cnt;
	struct pmodel_msg msg;
	union _cmd_param *para = (union _cmd_param *)(msg.params);

	/* the num of offline channels is supposed to be no more than 12 */
	cnt = __builtin_popcountll(offline_ch_mask);
	if (cnt > 12)
		return -EINVAL;

	para->chs.ch_l = (unsigned int)(offline_ch_mask & 0xffffffff);
	para->chs.ch_h = (unsigned int)((offline_ch_mask >> 32) & 0xffffffff);
	ret = __pmodel_rpc_req(&pmhub->rpc_dev, &msg, PMODEL_MSG_CMD_VAR_SET, PMODEL_MSG_VAR_PMHUB_OFFLINE_CHEN);
	if (ret) {
		pr_err("pmodel offline cfg failed %d\n", ret);
		return ret;
	}
	return 0;
}

int pmodel_rpc_req_pmhub_restart(struct pmhub_dev *pmhub)
{
	int ret;
	struct pmodel_msg msg;

	ret = __pmodel_rpc_req(&pmhub->rpc_dev, &msg, PMODEL_MSG_CMD_VAR_SET, PMODEL_MSG_VAR_PMODEL_RESTART);
	if (ret) {
		pr_err("pmhub restart failed %d\n", ret);
		return ret;
	}

	return 0;
}

int pmodel_rpc_dpm_bw_cfg(struct pmodel_dpm_dev *dpm_dev, struct pmodel_msg *msg, uint32_t cmd, uint32_t var_type)
{
	int ret;
	struct pmodel_data *pmodel;
	struct pmodel_rpc_dev rpc_dev;

	if (!dpm_dev)
		return -ENODEV;

	pmodel = dpm_dev->pmodel;
	if (!pmodel || !pmodel->vmngs || pmodel->vmng_num == 0) {
		pr_err("pmodel: vote_mng not available\n");
		return -ENODEV;
	}

	/* Create RPC device using pmodel_xcpu vote_mng (index 0) */
	rpc_dev.dst_id = PMODEL_RPC_DST_DPM_SOC_BW;
	rpc_dev.vmng = pmodel->vmngs[0];

	/* Use __pmodel_rpc_req with pmodel_xcpu vote_mng */
	ret = __pmodel_rpc_req(&rpc_dev, msg, cmd, var_type);
	if (ret) {
		pr_err("pmodel get dpm attr cfg failed (type=%u, ret=%d)\n", var_type, ret);
		return ret;
	}

	return 0;
}

int pmodel_rpc_pcd_get(struct pmodel_pcd_dev *pcd_dev, struct pmodel_msg *msg,
				uint32_t req_type, uint32_t enable)
{
	int ret;
	struct pcd_req *pcd_info;

	if (!pcd_dev || !msg)
		return -ENODEV;

	pcd_info = (struct pcd_req *)msg->params;
	pcd_info->pcd_id = pcd_dev->pcd_id;
	pcd_info->req_type = req_type;
	pcd_info->enable = enable;

	ret = __pmodel_rpc_req(&pcd_dev->parent->rpc_dev, msg,
					PMODEL_MSG_CMD_VAR_GET, PMODEL_MSG_VAR_PCD_REQ);
	if (ret)
		return ret;

	return 0;
}

int pmodel_rpc_pcd_set(struct pmodel_pcd_dev *pcd_dev, struct pmodel_msg *msg)
{
	int ret;

	if (!pcd_dev || !msg)
		return -ENODEV;

	ret = __pmodel_rpc_req(&pcd_dev->parent->rpc_dev, msg,
					PMODEL_MSG_CMD_VAR_SET, PMODEL_MSG_VAR_PCD_REQ);
	if (ret)
		return ret;

	return 0;
}
