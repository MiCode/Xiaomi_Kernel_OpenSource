#include "dpu_hw_outctrl.h"
#include "dpu_comp_mgr.h"

static const struct dsc_crossbar_cfg crossbar_table[] = {
	[MIXER0_DSC0P0_PQ0] = {
		"mixer0_dsc0p0_pq0",
		MIXERID_0,
		DSC0_PORT0,
		PQ_0,
	},
	[MIXER0_DSC0P1_PQ1] = {
		"mixer0_dsc0p1_pq1",
		MIXERID_0,
		DSC0_PORT1,
		PQ_1,
	},
	[MIXER1_DSC0P0_PQ0] = {
		"mixer1_dsc0p0_pq0",
		MIXERID_1,
		DSC0_PORT0,
		PQ_0,
	},
	[MIXER1_DSC0P1_PQ1] = {
		"mixer1_dsc0p1_pq1",
		MIXERID_1,
		DSC0_PORT1,
		PQ_1,
	},
	[MIXER1_DSC1_PQ2] = {
		"mixer1_dsc1_pq2",
		MIXERID_1,
		DSC1_PORT0,
		PQ_2,
	},
	[MIXER2_DSC1_PQ2] = {
		"mixer2_dsc1_pq2",
		MIXERID_2,
		DSC1_PORT0,
		PQ_2,
	},
	[MIXER3_PQ3] = {
		"mixer3_pq3",
		MIXERID_3,
		DSC_PORT_NONE,
		PQ_3,
	},
	[MIXER4_PQ4] = {
		"mixer4_pq4",
		MIXERID_4,
		DSC_PORT_NONE,
		PQ_4,
	},
	[MIXER5_PQ5] = {
		"mixer5_pq5",
		MIXERID_5,
		DSC_PORT_NONE,
		PQ_5,
	},
};

void dpu_outctrl_config(struct composer *comp, struct post_pipe_cfg *cfg)
{
	struct dpu_hw_pre_cmps_special *pre0_cmps0_special;
	struct dpu_hw_pre_cmps_special *pre1_cmps1_special;
	struct dpu_hw_pre_cmps *pre_cmps;
	struct dpu_hw_blk *hw_blk;

	hw_blk = get_hw_blk(BLK_PRE_CMPS, comp->id);
	comp->hw_outctrl_conn.hw_pre_cmps = to_dpu_hw_pre_cmps(hw_blk);

	hw_blk = get_hw_blk(BLK_PRE_CMPS_SPECIAL, PRE_CMPS_SPECIAL_0);
	comp->hw_outctrl_conn.hw_pre0_cmps0_special = to_dpu_hw_pre_cmps_special(hw_blk);

	hw_blk = get_hw_blk(BLK_PRE_CMPS_SPECIAL, PRE_CMPS_SPECIAL_1);
	comp->hw_outctrl_conn.hw_pre1_cmps1_special = to_dpu_hw_pre_cmps_special(hw_blk);

	pre_cmps = comp->hw_outctrl_conn.hw_pre_cmps;
	pre0_cmps0_special = comp->hw_outctrl_conn.hw_pre0_cmps0_special;
	pre1_cmps1_special = comp->hw_outctrl_conn.hw_pre1_cmps1_special;

	if (pre_cmps)
		pre_cmps->ops.port_config(&pre_cmps->hw, cfg);

	if (cfg->debug_ctrl.split_en) {
		pre0_cmps0_special->ops.sbs_cfg(&pre0_cmps0_special->hw, cfg);
		pre0_cmps0_special->ops.dsc_enable(&pre0_cmps0_special->hw, cfg);
		return;
	}

	/* TODO : fix from real pipe */
	switch (comp->id) {
		case MIXERID_0:
			cfg->dsc_crossbar_cfg = crossbar_table[MIXER0_DSC0P0_PQ0];
			if (pre0_cmps0_special) {
				pre0_cmps0_special->ops.dsc_crossbar_config(&pre0_cmps0_special->hw, cfg);
				pre0_cmps0_special->ops.dsc_enable(&pre0_cmps0_special->hw, cfg);
			}

			break;
		case MIXERID_1:
			cfg->dsc_crossbar_cfg = crossbar_table[MIXER1_DSC0P1_PQ1];

			if (cfg->dsc_crossbar_cfg.dsc_port_type == DSC1_PORT0) {
				if (pre1_cmps1_special) {
					pre1_cmps1_special->ops.dsc_crossbar_config(&pre1_cmps1_special->hw, cfg);
					pre1_cmps1_special->ops.dsc_enable(&pre1_cmps1_special->hw, cfg);
				}
			} else {
				if (pre0_cmps0_special) {
					pre0_cmps0_special->ops.dsc_crossbar_config(&pre0_cmps0_special->hw, cfg);
					pre0_cmps0_special->ops.dsc_enable(&pre0_cmps0_special->hw, cfg);
				}
			}

			break;
		case MIXERID_2:
			cfg->dsc_crossbar_cfg = crossbar_table[MIXER2_DSC1_PQ2];
			if (pre1_cmps1_special) {
				pre1_cmps1_special->ops.dsc_crossbar_config(&pre1_cmps1_special->hw, cfg);
				pre1_cmps1_special->ops.dsc_enable(&pre1_cmps1_special->hw, cfg);
			}
			break;
		case MIXERID_3:
			cfg->dsc_crossbar_cfg = crossbar_table[MIXER3_PQ3];
			break;
		case MIXERID_4:
			cfg->dsc_crossbar_cfg = crossbar_table[MIXER4_PQ4];
			break;
		case MIXERID_5:
			cfg->dsc_crossbar_cfg = crossbar_table[MIXER5_PQ5];
			break;
		default:
			DPU_ERROR("invalid crtc type for dsc crossbar\n");
			break;
	}

	if (pre0_cmps0_special)
		pre0_cmps0_special->ops.obuf_crossbar_config(&pre0_cmps0_special->hw, cfg);
}

static int dpu_hw_pre_cmps_res_init(struct dpu_hw_pre_cmps *hw_pre_cmps,
		struct dpu_pre_cmps_cap *pre_cmps_cap,
		struct dpu_iomem *base_mem)
{
	struct dpu_pre_cmps_cap *blk_cap = pre_cmps_cap;
	uint32_t base_end, blk_end;

	base_end = base_mem->addr + base_mem->len;
	blk_end = base_mem->addr + blk_cap->base.addr + blk_cap->base.len;

	if (blk_end > base_end) {
		DPU_ERROR("wrong wb hw info 0x%x, %d, 0x%x, %d\n",
				blk_cap->base.addr, blk_cap->base.len,
				base_mem->addr, base_mem->len);
		return -1;
	}

	hw_pre_cmps->blk_cap = blk_cap;

	hw_pre_cmps->hw.iomem_base = base_mem->base;
	hw_pre_cmps->hw.base_addr = base_mem->addr;
	hw_pre_cmps->hw.blk_id = blk_cap->base.id;
	hw_pre_cmps->hw.blk_offset = blk_cap->base.addr;
	hw_pre_cmps->hw.blk_len = blk_cap->base.len;
	hw_pre_cmps->hw.features = blk_cap->base.features;

	return 0;
}

static int dpu_hw_pre_cmps_special_res_init(
		struct dpu_hw_pre_cmps_special *pre_cmps_special,
		struct dpu_pre_cmps_special_cap *pre_cmps_special_cap,
		struct dpu_iomem *base_mem)
{
	struct dpu_pre_cmps_special_cap *blk_cap = pre_cmps_special_cap;
	uint32_t base_end, blk_end;

	base_end = base_mem->addr + base_mem->len;
	blk_end = base_mem->addr + blk_cap->base.addr + blk_cap->base.len;

	if (blk_end > base_end) {
		DPU_ERROR("wrong outctrl_pre_cmps hw info 0x%x, %d, 0x%x, %d\n",
				blk_cap->base.addr, blk_cap->base.len,
				base_mem->addr, base_mem->len);
		return -1;
	}

	pre_cmps_special->blk_cap = blk_cap;

	pre_cmps_special->hw.iomem_base = base_mem->base;
	pre_cmps_special->hw.base_addr = base_mem->addr;
	pre_cmps_special->hw.blk_id = blk_cap->base.id;
	pre_cmps_special->hw.blk_offset = blk_cap->base.addr;
	pre_cmps_special->hw.blk_len = blk_cap->base.len;
	pre_cmps_special->hw.features = blk_cap->base.features;

	return 0;
}

static void dpu_hw_pre_cmps_ops_init(unsigned long features,
		struct dpu_pre_cmps_ops *ops)
{
	ops->port_config = dpu_hw_outctrl_pre_cmps_port_config;
}

static void dpu_hw_pre_cmps_special_ops_init(unsigned long features,
		struct dpu_pre_cmps_special_ops *ops)
{
	ops->obuf_crossbar_config = dpu_hw_outctrl_obuf_crossbar_config;
	ops->dsc_crossbar_config = dpu_hw_outctrl_dsc_crossbar_config;
	ops->dsc_enable = dpu_hw_outctrl_dsc_enable;
	ops->sbs_cfg = dpu_hw_outctrl_sbs_cfg;
}

struct dpu_hw_blk *dpu_hw_pre_cmps_init(
		struct dpu_cap *dpu_cap, uint32_t cap_idx)
{
	struct dpu_hw_pre_cmps *pre_cmps;
	struct dpu_pre_cmps_cap *pre_cmps_cap;
	int ret;

	pre_cmps_cap = &dpu_cap->pre_cmps[cap_idx];
	pre_cmps = dpu_mem_alloc(sizeof(*pre_cmps));
	if (!pre_cmps)
		return NULL;

	ret = dpu_hw_pre_cmps_res_init(pre_cmps, pre_cmps_cap, &dpu_cap->dpu_mem);
	if (ret) {
		DPU_ERROR("failed to init wb hw blk %d\n",
				pre_cmps_cap->base.id);
		dpu_mem_free(pre_cmps);
		return NULL;
	}

	dpu_hw_pre_cmps_ops_init(pre_cmps_cap->base.features, &pre_cmps->ops);

	return &pre_cmps->hw;

}

struct dpu_hw_blk *dpu_hw_pre_cmps_inspecial_init(
		struct dpu_cap *dpu_cap, uint32_t cap_idx)
{
	struct dpu_hw_pre_cmps_special *pre_cmps_inspecial;
	struct dpu_pre_cmps_special_cap *pre_cmps_inspecial_cap;
	int ret;

	pre_cmps_inspecial_cap = &dpu_cap->pre_cmps_special[cap_idx];
	pre_cmps_inspecial = dpu_mem_alloc(sizeof(*pre_cmps_inspecial));
	if (!pre_cmps_inspecial)
		return NULL;

	ret = dpu_hw_pre_cmps_special_res_init(pre_cmps_inspecial, pre_cmps_inspecial_cap, &dpu_cap->dpu_mem);
	if (ret) {
		DPU_ERROR("failed to init wb hw blk %d\n",
				pre_cmps_inspecial_cap->base.id);
		dpu_mem_free(pre_cmps_inspecial);
		return NULL;
	}

	dpu_hw_pre_cmps_special_ops_init(pre_cmps_inspecial_cap->base.features, &pre_cmps_inspecial->ops);

	return &pre_cmps_inspecial->hw;
}

void dpu_hw_pre_cmps_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		dpu_mem_free(to_dpu_hw_pre_cmps(hw));
}

void dpu_hw_pre_cmps_special_deinit(struct dpu_hw_blk *hw)
{
	if (hw)
		dpu_mem_free(to_dpu_hw_pre_cmps_special(hw));
}

