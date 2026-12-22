// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 * Description: EL2 DISPLAY dpu sid config
 * Create time: 2025-10-21
 */

#include "display_def.h"
#include "display_sid.h"
#include "display_utils.h"

#define SID_REG_PRE_OFFSET    0x04

void dpu_rch_sid_config(unsigned long dpu_sid_config_start_addr,
		uint32_t rch_id, bool flag)
{
	void *baseaddr;
	uint32_t sid;

	switch (rch_id) {
	case DPU_RCH_G_0:
		baseaddr = (void *)dpu_sid_config_start_addr + DPU_RCH0_SID_REG_OFFSET;
		sid = flag ? DPU_RDMA0_DRM_SID : DPU_RDMA0_NML_SID;
		break;
	case DPU_RCH_V_0:
		baseaddr = (void *)dpu_sid_config_start_addr + DPU_RCH1_SID_REG_OFFSET;
		sid = flag ? DPU_RDMA1_DRM_SID : DPU_RDMA1_NML_SID;
		break;
	case DPU_RCH_G_1:
		baseaddr = (void *)dpu_sid_config_start_addr + DPU_RCH2_SID_REG_OFFSET;
		sid = flag ? DPU_RDMA2_DRM_SID : DPU_RDMA2_NML_SID;
		break;
	case DPU_RCH_V_1:
		baseaddr = (void *)dpu_sid_config_start_addr + DPU_RCH3_SID_REG_OFFSET;
		sid = flag ? DPU_RDMA3_DRM_SID : DPU_RDMA3_NML_SID;
		break;
	case DPU_RCH_G_2:
		baseaddr = (void *)dpu_sid_config_start_addr + DPU_RCH4_SID_REG_OFFSET;
		sid = flag ? DPU_RDMA4_DRM_SID : DPU_RDMA4_NML_SID;
		break;
	case DPU_RCH_G_3:
		baseaddr = (void *)dpu_sid_config_start_addr + DPU_RCH5_SID_REG_OFFSET;
		sid = flag ? DPU_RDMA5_DRM_SID : DPU_RDMA5_NML_SID;
		break;
	case DPU_RCH_G_4:
		baseaddr = (void *)dpu_sid_config_start_addr + DPU_RCH6_SID_REG_OFFSET;
		sid = flag ? DPU_RDMA6_DRM_SID : DPU_RDMA6_NML_SID;
		break;
	case DPU_RCH_V_2:
		baseaddr = (void *)dpu_sid_config_start_addr + DPU_RCH7_SID_REG_OFFSET;
		sid = flag ? DPU_RDMA7_DRM_SID : DPU_RDMA7_NML_SID;
		break;
	case DPU_RCH_V_3:
		baseaddr = (void *)dpu_sid_config_start_addr + DPU_RCH8_SID_REG_OFFSET;
		sid = flag ? DPU_RDMA8_DRM_SID : DPU_RDMA8_NML_SID;
		break;
	case DPU_RCH_G_5:
		baseaddr = (void *)dpu_sid_config_start_addr + DPU_RCH9_SID_REG_OFFSET;
		sid = flag ? DPU_RDMA9_DRM_SID : DPU_RDMA9_NML_SID;
		break;
	default:
		return;
	}

	__hyp_writew(sid, baseaddr);
}

void dpu_wb_sid_config(unsigned long dpu_sid_config_start_addr,
		uint32_t wb_id, bool flag)
{
	void *baseaddr;
	uint32_t sid;

	switch (wb_id) {
	case DPU_WB_CORE_0:
		baseaddr = (void *)dpu_sid_config_start_addr + DPU_WB0_SID_REG_OFFSET;
		sid = flag ? DPU_WB0_DRM_SID : DPU_WB0_NML_SID;
		break;
	case DPU_WB_CORE_1:
		baseaddr = (void *)dpu_sid_config_start_addr + DPU_WB1_SID_REG_OFFSET;
		sid = flag ? DPU_WB1_DRM_SID : DPU_WB1_NML_SID;
		break;
	default:
		return;
	}

	__hyp_writew(sid, baseaddr);
}

void veu_sid_config(unsigned long dpu_sid_config_start_addr, bool flag)
{
	void *bypass_baseaddr;
	void *rch_baseaddr;
	void *wb_baseaddr;
	uint32_t rch_sid;
	uint32_t wb_sid;

	bypass_baseaddr = (void *)dpu_sid_config_start_addr + VEU_BYPASS_SID_REG_OFFSET;
	rch_baseaddr = (void *)dpu_sid_config_start_addr + VEU_RCH_SID_REG_OFFSET;
	wb_baseaddr = (void *)dpu_sid_config_start_addr + VEU_WB_SID_REG_OFFSET;

	if (!flag) {
		rch_sid = VEU_RDMA_NML_SID;
		wb_sid = VEU_WB_NML_SID;
	} else {
		rch_sid = VEU_RDMA_DRM_SID;
		wb_sid = VEU_WB_DRM_SID;
	}

	__hyp_writew(VEU_BYPASS_SID, bypass_baseaddr);
	__hyp_writew(rch_sid, rch_baseaddr);
	__hyp_writew(wb_sid, wb_baseaddr);
}

static void dpu_stage_two_nml_sid_config(unsigned long dpu_sid_config_start_addr)
{
	void *baseaddr;
	uint32_t sid;
	int i, j;

	for (i = DPU_NML_SID_START, j = 0; i <= DPU_NML_SID_END; i++, j++) {
		sid  = DPU_RDMA0_NML_SID + j;
		baseaddr = (void *)dpu_sid_config_start_addr + (j * SID_REG_PRE_OFFSET);
		__hyp_writew(sid, baseaddr);
	}

	baseaddr = (void *)dpu_sid_config_start_addr + (j * SID_REG_PRE_OFFSET);
	__hyp_writew(DPU_BYPASS_SID, baseaddr);
}

static void dpu_stream_bypass_sid_config(unsigned long dpu_sid_config_start_addr)
{
	void *baseaddr;
	uint32_t sid;
	int i, j;

	sid  = DPU_BYPASS_SID;

	for (i = DPU_NML_SID_START, j = 0; i <= DPU_NML_SID_END; i++, j++) {
		baseaddr = (void *)dpu_sid_config_start_addr + (j * SID_REG_PRE_OFFSET);
		__hyp_writew(sid, baseaddr);
	}
}

void dpu_sid_config(const struct pkvm_module_ops *ops,
		    unsigned long dpu_sid_config_start_addr, uint32_t type)
{

	switch (type) {
	case INIT_NML_STAGE_TWO:
		dpu_stage_two_nml_sid_config(dpu_sid_config_start_addr);
		break;
	case STREAM_BYPASS:
		dpu_stream_bypass_sid_config(dpu_sid_config_start_addr);
		break;
	default:
		ops->puts("invalid sid type");
		break;
	}

	if (__hyp_readw((void *)dpu_sid_config_start_addr) != DPU_RDMA0_NML_SID)
		ops->puts("sid config failed");

}
