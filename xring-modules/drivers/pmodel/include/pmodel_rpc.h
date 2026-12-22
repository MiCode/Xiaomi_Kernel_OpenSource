/* SPDX-License-Identifier: GPL-2.0-or-later */
/**
 * Copyright (C) 2026 XiaoMi, Inc.
 */

#ifndef __PMODEL_PPC_H__
#define __PMODEL_PPC_H__

#include <dt-bindings/xring/common/pmodel/rpc.h>
#include <dt-bindings/xring/common/pmodel/type.h>

struct pmodel_rpc_dev;

int pmodel_rpc_dpm_per_ch_cfg_get(struct pmodel_dpm_dev *dpm_dev, uint32_t ch_id, struct pmodel_msg *msg);
int pmodel_rpc_dpm_per_ch_cfg_set(struct pmodel_dpm_dev *dpm_dev, uint32_t ch_id, struct pmodel_msg *msg);

int pmodel_rpc_dpm_trans_mode_get(struct pmodel_dpm_dev *dpm_dev, uint32_t dpm_ch, struct pmodel_msg *msg);
int pmodel_rpc_dpm_trans_mode_set(struct pmodel_dpm_dev *dpm_dev, uint32_t dpm_ch, struct pmodel_msg *msg);

int pmodel_rpc_dpm_total_energy_get(struct pmodel_dpm_dev *dpm_dev, uint32_t dpm_ch, uint64_t *total_energy);
int pmodel_rpc_dpm_leak_energy_get(struct pmodel_dpm_dev *dpm_dev, uint32_t dpm_ch, uint64_t *leak_energy);
int pmodel_rpc_dpm_power_get(struct pmodel_dpm_dev *dpm_dev, uint32_t dpm_ch, struct pmodel_msg *msg);

int pmodel_rpc_pmhub_io_cfg(struct pmhub_dev *pmhub, uint64_t pa, uint32_t size);
int pmodel_rpc_pmhub_offline_cfg(struct pmhub_dev *pmhub, uint64_t offline_ch_mask);
int pmodel_rpc_req_pmhub_restart(struct pmhub_dev *pmhub);

int pmodel_rpc_req_dpm_restart(struct pmodel_dpm_dev *dpm_dev);
bool pmodel_rpc_dpm_restart_valid(struct pmodel_dpm_dev *dpm_dev);
int pmodel_rpc_dpm_bw_cfg(struct pmodel_dpm_dev *dpm_dev, struct pmodel_msg *msg, uint32_t cmd, uint32_t var_type);


int pmodel_rpc_pcd_get(struct pmodel_pcd_dev *pcd_dev, struct pmodel_msg *msg, uint32_t req_type, uint32_t enable);
int pmodel_rpc_pcd_set(struct pmodel_pcd_dev *pcd_dev, struct pmodel_msg *msg);


static inline int pmodel_rpc_pcd_tpwr_didt_get(struct pmodel_pcd_dev *pcd_dev, struct pmodel_msg *msg,
								const char *attr_name, int var_type)
{
	uint32_t req_type;

	if (strcmp(attr_name, "WIN_CFG") == 0)
		req_type = PMODEL_MSG_VAR_PCD_WIN_REQ;
	else if (strcmp(attr_name, "TPWR_POWER") == 0)
		req_type = PMODEL_MSG_VAR_PCD_TPWR_POWER;
	else
		req_type = PMODEL_MSG_VAR_PCD_DIDT_PROFILE;

	return pmodel_rpc_pcd_get(pcd_dev, msg, req_type, var_type);
}

static inline int pmodel_rpc_pcd_info_set(struct pmodel_pcd_dev *pcd_dev, struct pmodel_msg *msg)
{
	return pmodel_rpc_pcd_set(pcd_dev, msg);
}

static inline int pmodel_rpc_pcd_tpwr_didt_mask_get(struct pmodel_pcd_dev *pcd_dev, struct pmodel_msg *msg)
{
	return pmodel_rpc_pcd_get(pcd_dev, msg, PMODEL_MSG_VAR_PCD_DIDT_MASK, 0);
}

static inline int pmodel_rpc_pcd_common_cfg_get(struct pmodel_pcd_dev *pcd_dev, struct pmodel_msg *msg)
{
	return pmodel_rpc_pcd_get(pcd_dev, msg, PMODEL_MSG_VAR_PCD_COMMON, 0);
}

static inline int pmodel_rpc_pcd_event_vot_get(struct pmodel_pcd_dev *pcd_dev,
							    struct pmodel_msg *msg)
{
	return pmodel_rpc_pcd_get(pcd_dev, msg, PMODEL_MSG_VAR_PCD_EVENT_VOT, 0);
}

static inline int pmodel_rpc_pcd_base_cfs_get(struct pmodel_pcd_dev *pcd_dev, struct pmodel_msg *msg)
{
	return pmodel_rpc_pcd_get(pcd_dev, msg, PMODEL_MSG_VAR_PCD_COMMON, 0);
}

static inline int pmodel_rpc_pcd_dfx_get(struct pmodel_pcd_dev *pcd_dev, struct pmodel_msg *msg, int var_type)
{
	return pmodel_rpc_pcd_get(pcd_dev, msg, PMODEL_MSG_VAR_PCD_DFX_INFO, var_type);
}

#endif /* __PMODEL_PPC_H__ */
