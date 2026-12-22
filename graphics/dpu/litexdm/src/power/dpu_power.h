#ifndef __DPU_POWER_H__
#define __DPU_POWER_H__
#include "dpu_hw_power_ops_extra.h"
#include "dpu_common_info.h"
#include "dpu_hw_power_ops.h"
#include "dpu_power_platform.h"

struct dpu_power_mgr *dpu_get_power_mgr();
int32_t dpu_power_on(struct dpu_power_mgr *mgr);
int32_t dpu_power_off(struct dpu_power_mgr *mgr);
int32_t dsi_power_on(struct dpu_power_mgr *mgr);
int32_t dsi_power_off(struct dpu_power_mgr *mgr);
int32_t dpu_ipi_clk_enable(struct dpu_power_mgr *mgr);
void dpu_power_init(void);
uint32_t dpu_get_profile_id(uint32_t bootup_profile);
int32_t dsi_minimal_power_on(struct dpu_power_mgr *mgr, uint32_t scene_id);
int32_t dsi_minimal_power_off(struct dpu_power_mgr *mgr);
#endif
