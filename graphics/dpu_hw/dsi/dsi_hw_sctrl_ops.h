#ifndef _DSI_HW_SCTRL_OPS_H_
#define _DSI_HW_SCTRL_OPS_H_

void __reset(struct dpu_hw_blk *hw);
void __clear_reset(struct dpu_hw_blk *hw);
void dsi_hw_sctrl_top_init(struct dpu_hw_blk *top_hw, struct dsi_ctrl_cfg *cfg);
void dsi_hw_sctrl_top_phy_preset(struct dpu_hw_blk *top_hw);
void dsi_hw_sctrl_top_phy_reset(struct dpu_hw_blk *top_hw);
void dsi_hw_sctrl_phy_pclk_en(struct dpu_hw_blk *hw, bool enable);
int dsi_hw_sctrl_wait_phy_ready(struct dpu_hw_blk *hw, struct dsi_phy_cfg *cfg);
int dsi_hw_sctrl_deep_lp11_check(struct dpu_hw_blk *hw, bool enter);
int dsi_hw_sctrl_ohsync_set(struct dpu_hw_blk *wrap_hw, struct ohsync_parms *ohsync);
int dsi_hw_sctrl_deep_lp11_status(struct dpu_hw_blk *hw);
int dsi_hw_sctrl_phy_pclk_check(struct dpu_hw_blk *hw);

#endif /* _DSI_HW_SCTRL_OPS_H_  */
