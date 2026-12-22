#include "mipi_dsi_dev.h"
#include "dpu_flow_ctrl.h"

static struct dpu_hw_blk *get_conn_hw_blk(enum CONN_BLK_TYPE blk_type, struct connector *connector)
{
	struct dpu_hw_blk *hw_blk = NULL;
	uint32_t dsi_index = connector->id;

	switch(blk_type) {
		case BLK_PHY:
			hw_blk = &connector->dsi_hw_res.phy_blk;
			hw_blk->blk_id = dsi_index;
			if (dsi_index == 0)
				dpu_get_dsi_iomem_base(hw_blk, BLK_PHY, PHY_DTS_PATH);
			else
				dpu_get_dsi_iomem_base(hw_blk, BLK_PHY, PHY1_DTS_PATH);
			break;
		case BLK_DSI_SCTRL_WRAP:
			hw_blk = &connector->dsi_hw_res.sctrl_blk;
			hw_blk->blk_id = dsi_index;
			if (dsi_index == 0)
				dpu_get_dsi_iomem_base(hw_blk, BLK_DSI_SCTRL_WRAP, DSI_CTRL_DTS_PATH);
			else
				dpu_get_dsi_iomem_base(hw_blk, BLK_DSI_SCTRL_WRAP, DSI_CTRL1_DTS_PATH);
			break;
		case BLK_DSI_CTRL:
			hw_blk = &connector->dsi_hw_res.ctrl_blk;
			hw_blk->blk_id = dsi_index;
			if (dsi_index == 0)
				dpu_get_dsi_iomem_base(hw_blk, BLK_DSI_CTRL, DSI_CTRL_DTS_PATH);
			else
				dpu_get_dsi_iomem_base(hw_blk, BLK_DSI_CTRL, DSI_CTRL1_DTS_PATH);
			break;
		case BLK_DSI_SCTRL_TOP:
			hw_blk = &connector->dsi_hw_res.sctrl_top_blk;
			hw_blk->blk_id = dsi_index;
			if (dsi_index == 0)
				dpu_get_dsi_iomem_base(hw_blk, BLK_DSI_SCTRL_TOP, DSI_CTRL_DTS_PATH);
			else
				dpu_get_dsi_iomem_base(hw_blk, BLK_DSI_SCTRL_TOP, DSI_CTRL1_DTS_PATH);
			break;
			break;
		case BLK_TMG:
			hw_blk = &connector->tmg_hw_res.tmg_blk;
			hw_blk->blk_id = dsi_index;
			if (dsi_index == 0)
				dpu_get_dsi_iomem_base(hw_blk, BLK_TMG, DSI_TMG_DTS_PATH);
			else
				dpu_get_dsi_iomem_base(hw_blk, BLK_TMG, DSI_TMG1_DTS_PATH);
			break;
		case BLK_OBUF:
			hw_blk = &connector->tmg_hw_res.obuf_blk;
			hw_blk->blk_id = dsi_index;
			dpu_get_dsi_iomem_base(hw_blk, BLK_OBUF, OBUF_DTS_PATH);
			dsi_flow_obuf_mem_layout_get(OBUF_DTS_PATH);
			break;
		default:
			break;
		}
		DPU_DEBUG("blk_type:%u base:0x%x id:%u len:%u\n",
			blk_type, hw_blk->iomem_base, hw_blk->blk_id, hw_blk->blk_len);
	if (hw_blk)
		DPU_DEBUG("blk_type:%u base:0x%x id:%u len:%u\n",
			blk_type, hw_blk->iomem_base, hw_blk->blk_id, hw_blk->blk_len);

	return hw_blk;
}

void get_dsi_ctrl_hw(struct connector *connector, struct dsi_ctrl_hw_blk *hw)
{
	hw->ctrl_blk = &connector->dsi_hw_res.ctrl_blk;
	hw->dctrl_blk = &connector->dsi_hw_res.ctrl_blk;
	hw->sctrl_blk = &connector->dsi_hw_res.sctrl_blk;
	hw->sctrl_top_blk = &connector->dsi_hw_res.sctrl_top_blk;
	hw->dsctrl_blk = &connector->dsi_hw_res.sctrl_blk;
	hw->phy_blk = &connector->dsi_hw_res.phy_blk;
}

void get_mipi_hw_res(struct connector *connector)
{
	struct dpu_hw_blk *hw_blk = NULL;

	hw_blk = get_conn_hw_blk(BLK_PHY, connector);
	dpu_check_and_no_retval(!hw_blk, "get phy hw_blk failed\n");
	connector->dsi_hw_res.phy_blk = *hw_blk;

	hw_blk = get_conn_hw_blk(BLK_DSI_SCTRL_WRAP, connector);
	dpu_check_and_no_retval(!hw_blk, "get dsi sctrl hw_blk failed\n");
	connector->dsi_hw_res.sctrl_blk = *hw_blk;

	hw_blk = get_conn_hw_blk(BLK_DSI_SCTRL_TOP, connector);
	dpu_check_and_no_retval(!hw_blk, "get dsi sctrl hw_blk failed\n");
	connector->dsi_hw_res.sctrl_top_blk = *hw_blk;

	hw_blk = get_conn_hw_blk(BLK_DSI_CTRL, connector);
	dpu_check_and_no_retval(!hw_blk, "get dsi ctl hw_blk failed\n");
	connector->dsi_hw_res.ctrl_blk = *hw_blk;

	hw_blk = get_conn_hw_blk(BLK_TMG, connector);
	dpu_check_and_no_retval(!hw_blk, "get tmg hw_blk failed\n");
	connector->tmg_hw_res.tmg_blk = *hw_blk;

	hw_blk = get_conn_hw_blk(BLK_OBUF, connector);
	dpu_check_and_no_retval(!hw_blk, "get obuf hw_blk failed\n");
	connector->tmg_hw_res.obuf_blk = *hw_blk;

	if (get_conn_phy_info(connector))
		DPU_ERROR("failed to get phy info\n");

	if (connector->bind_connector)
		get_mipi_hw_res(connector->bind_connector);

	connector->status_dump = dsi_hw_tmg_status_dump;
}

inline bool dsi_ctrl_need_auto_cal(enum dsi_ctrl_mode ctrl_mode)
{
	if (ctrl_mode == DSI_VIDEO_MODE)
		return true;
	else
		return false;
}
