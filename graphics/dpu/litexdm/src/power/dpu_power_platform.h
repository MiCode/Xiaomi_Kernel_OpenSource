#ifndef __DPU_POWER_PLATFORM_H__
#define __DPU_POWER_PLATFORM_H__

#include "dpu_platform_pipeline.h"
struct dpu_power_mgr;

struct dpu_power_platform_ops {
	int32_t (*clk_set_rate)(uint32_t profile_id);
	int32_t (*clk_vote)(uint32_t volt_level);
	void (*clk_ctrl)(uint32_t part_id, bool enable);
	uint64_t (*clk_ctrl_by_id)(bool enable, int clk_id);
	uint64_t (*clk_set_by_id)(int clk_id, int rate_level);
	int32_t (*dpu_power_on)(struct dpu_power_mgr *mgr);
	int32_t (*dpu_power_off)(struct dpu_power_mgr *mgr);
	int32_t (*dsi_power_on)(struct dpu_power_mgr *mgr);
	int32_t (*dsi_power_off)(struct dpu_power_mgr *mgr);
	void (*dpu_ipi_clk_enable)(struct dpu_power_mgr *mgr);
};

struct dpu_power_panel_info {
	bool dsc_en;
	bool spr_en;
	bool dual_port;
	uint32_t connector_id;
	uint32_t ipi_pll_sel;
	uint32_t pixel_clk_rate;
	uint32_t lowpower_ctrl;
};

struct dpu_power_mgr {
	struct dpu_power_panel_info power_pinfo;
	struct dpu_power_platform_ops *platform_ops;
	uint32_t profile_id;
	uint32_t volt_level;
	uint32_t volt_val; /* slt avs use */
	int conn_power_cnt_list[CONNECTOR_MAX];
	int dsi_power_cnt;
	int dpu_power_cnt;
};

int32_t dpu_power_platform_init(struct dpu_power_mgr *mgr);
void dpu_power_platform_deinit(struct dpu_power_mgr *mgr);
#endif
