/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */

#ifndef __DPM_OPS_H__
#define __DPM_OPS_H__

#define reg_wr(addr, val)		(*(volatile unsigned int *)(addr) = (val))

static void __dpm_wrap_cluster_init(struct dpm_wrap_subsys *dev, unsigned int dpm_cluster_id)
{
	unsigned int i;
	unsigned int addr;
	struct dpm_wrap_cluster *dpm = &(dev->dpm_clusters[dpm_cluster_id]);

	dpm->clk_en(1);

	for (i = 0; i < dpm->nr_cluster_ddpm_cefs; i++)
		reg_wr(dev->base + dpm->off_addr_ddpm_cefs + (i * 0x4), dpm->cluster_ddpm_cefs[i]);

	reg_wr(DPM_MISC_SCFG0(dev->base + dpm->off_addr_scfg), dpm->dpm_misc_scfg0.val);
	reg_wr(DPM_DDPM_SCFG0(dev->base + dpm->off_addr_scfg), dpm->ddpm_scfg0.val);
	reg_wr(DPM_DDPM_SCFG1(dev->base + dpm->off_addr_scfg), dpm->ddpm_scfg1.val);
	reg_wr(DPM_LPM_SCFG0(dev->base + dpm->off_addr_scfg), dpm->lpm_scfg0.val);
	reg_wr(DPM_RKSM_SCFG0(dev->base + dpm->off_addr_scfg), dpm->rskm_scfg0.val);

	reg_wr(DPM_LPM_TEMP_CEF0(dev->base + dpm->off_addr_scfg), dpm->lpm_temp_cef0.val);
	reg_wr(DPM_LPM_TEMP_CEF1(dev->base + dpm->off_addr_scfg), dpm->lpm_temp_cef1.val);
	reg_wr(DPM_LPM_TEMP_CEF2(dev->base + dpm->off_addr_scfg), dpm->lpm_temp_cef2.val);
	reg_wr(DPM_LPM_TEMP_CEF3(dev->base + dpm->off_addr_scfg), dpm->lpm_temp_cef3.val);

	reg_wr(DPM_DPM_FREQ_INFO(dev->base + dpm->off_addr_scfg), dpm->dpm_freq_info.val);
	reg_wr(DPM_DPM_TEMP_INFO(dev->base + dpm->off_addr_scfg), dpm->dpm_temp_info.val);
	reg_wr(DPM_DPM_VOLT_INFO(dev->base + dpm->off_addr_scfg), dpm->dpm_volt_info.val);

	for (i = 0; i < dpm->nr_dpm_instance; i++) {
		addr = dev->base + dev->off_addr_muti_ctrl + (dpm->childs[i].instance_id_in_subsys * 4);
		reg_wr(addr, dpm->childs[i].muti_dpm_ctrl.val);
	}

	dpm->dpm_en(1);
}

static void __dpm_wrap_cluster_deinit(struct dpm_wrap_subsys *dev, unsigned int dpm_cluster_id)
{
	struct dpm_wrap_cluster *dpm = &(dev->dpm_clusters[dpm_cluster_id]);

	dpm->dpm_en(0);
}

static void __dpm_pcd_dev_init(struct dpm_wrap_subsys *dev, unsigned int pcd_id)
{
	unsigned int i;
	struct pcd_dev *pcd = &(dev->pcds[pcd_id]);
	unsigned int base = dev->base + pcd->offset_addr;

	pcd->clk_en(1);

	reg_wr(DPM_PCD_INPUT_ENABLE(base), pcd->cfg_input_sel);

	reg_wr(DPM_PCD_EVENT_ENABLE0(base), pcd->event_cfg.vals[0]);
	reg_wr(DPM_PCD_EVENT_ENABLE1(base), pcd->event_cfg.vals[1]);

	for (i = 0; i < DPM_PCD_GEER_MAX; i++) {
		reg_wr(DPM_PCD_GEER_TH(base) + 0x0 + (i << 2), pcd->geer_cfg.tpwr_threshold_lo_mw[i]);
		reg_wr(DPM_PCD_GEER_TH(base) + 0xc + (i << 2), pcd->geer_cfg.tpwr_threshold_hi_mw[i]);
		reg_wr(DPM_PCD_GEER_TH(base) + 0x18 + (i << 2), pcd->geer_cfg.didt_threshold_lo_mw[i]);
		reg_wr(DPM_PCD_GEER_TH(base) + 0x24 + (i << 2), pcd->geer_cfg.didt_threshold_hi_mw[i]);
	}

	reg_wr(DPM_PCD_OP_WND(base) + 0x0, pcd->duration_cfg.sw_lo_duration.val);
	reg_wr(DPM_PCD_OP_WND(base) + 0x4, pcd->duration_cfg.sw_hi_duration.val);
	reg_wr(DPM_PCD_OP_WND(base) + 0x8, pcd->duration_cfg.mwnd_duration.val);
	reg_wr(DPM_PCD_OP_WND(base) + 0xc, pcd->duration_cfg.overbound_num_lo.val);
	reg_wr(DPM_PCD_OP_WND(base) + 0x10, pcd->duration_cfg.overbound_num_hi.val);
	reg_wr(DPM_PCD_OP_WND(base) + 0x14, pcd->duration_cfg.underbound_num_lo.val);
	reg_wr(DPM_PCD_OP_WND(base) + 0x18, pcd->duration_cfg.underbound_num_hi.val);

	reg_wr(DPM_PCD_CTRL1(base), pcd->ctrl1.val);

	reg_wr(DPM_PCD_COMM_CFG(base), pcd->comm.val);

	reg_wr(DPM_PCD_CTRL(base), pcd->ctrl0.val);
}

static void __dpm_pcd_dev_deinit(struct dpm_wrap_subsys *dev, unsigned int pcd_id)
{
	struct pcd_dev *pcd = &(dev->pcds[pcd_id]);
	unsigned int base = dev->base + pcd->offset_addr;

	reg_wr(DPM_PCD_CTRL(base), 0);
}

static void _dpm_wrap_subsys_init(struct dpm_wrap_subsys *dev)
{
	unsigned int i;

	if (!dev)
		return;

	dev->dpm_subsys_en(1);

	for (i = 0; i < dev->nr_dpm_cluster; i++)
		__dpm_wrap_cluster_init(dev, i);

	dev->dcfg0.reg.sw_ddpm_en = 1;
	dev->dcfg0.reg.sw_lpm_en = 1;
	dev->dcfg0.reg.sw_dpm_misc_en = 1;
	reg_wr(dev->base + dev->off_addr_dcfg0, dev->dcfg0.val);

	for (i = 0; i < dev->nr_pcd; i++)
		__dpm_pcd_dev_init(dev, i);
}

static void _dpm_wrap_subsys_deinit(struct dpm_wrap_subsys *dev)
{
	unsigned int i;

	if (!dev)
		return;

	for (i = 0; i < dev->nr_pcd; i++)
		__dpm_pcd_dev_deinit(dev, i);

	dev->dcfg0.reg.sw_ddpm_en = 0;
	dev->dcfg0.reg.sw_lpm_en = 0;
	dev->dcfg0.reg.sw_dpm_misc_en = 0;
	reg_wr(dev->base + dev->off_addr_dcfg0, dev->dcfg0.val);

	for (i = 0; i < dev->nr_dpm_cluster; i++)
		__dpm_wrap_cluster_deinit(dev, i);

	dev->dpm_subsys_en(0);

	return;
}

static unsigned int _dpm_wrap_subsys_dpm_num(struct dpm_wrap_subsys *dev)
{
	unsigned int i;
	unsigned int num = 0;

	for (i = 0; i < dev->nr_dpm_cluster; i++)
		num += dev->dpm_clusters[i].nr_dpm_instance;

	return num;
}

static unsigned int _dpm_wrap_subsys_pcd_num(struct dpm_wrap_subsys *dev)
{
	return dev->nr_pcd;
}

static void _dpm_wrap_subsys_pcd_mask(struct dpm_wrap_subsys *dev, unsigned int pcd_id,
					unsigned int mask_type, unsigned char enable)
{
	struct pcd_dev *pcd = &(dev->pcds[pcd_id]);
	unsigned int base = dev->base + pcd->offset_addr;

	switch (mask_type) {
	case PMODEL_PCD_REQ0_MASK:
		pcd->ctrl1.reg.throttle0_req_mask = enable ? 1 : 0;
		reg_wr(DPM_PCD_CTRL1(base), pcd->ctrl1.val);
		break;
	case PMODEL_PCD_REQ1_MASK:
		pcd->ctrl1.reg.throttle1_req_mask = enable ? 1 : 0;
		reg_wr(DPM_PCD_CTRL1(base), pcd->ctrl1.val);
		break;
	case PMODEL_PCD_INTR_MASK:
		pcd->ctrl0.reg.throttle_intr_mask = enable ? 1 : 0;
		reg_wr(DPM_PCD_CTRL(base), pcd->ctrl0.val);
		break;
	default:
		break;
	}
}

static unsigned int _dpm_wrap_subsys_get_misc_cfg(struct dpm_wrap_subsys *dev, unsigned int dpm_cluster_id)
{
	struct dpm_wrap_cluster *dpm = &(dev->dpm_clusters[dpm_cluster_id]);

	return *((unsigned int *)(DPM_MISC_SCFG0(dev->base + dpm->off_addr_scfg)));
}

static struct dpm_wrap_ops comm_dpm_wrap_ops = {
	.init     = _dpm_wrap_subsys_init,
	.deinit   = _dpm_wrap_subsys_deinit,
	.get_dpm_num = _dpm_wrap_subsys_dpm_num,
	.get_pcd_num = _dpm_wrap_subsys_pcd_num,

	.get_misc_cfg = _dpm_wrap_subsys_get_misc_cfg,
	.pcd_mask = _dpm_wrap_subsys_pcd_mask,
};

static struct dpm_wrap_ops* get_dpm_wrap_ops(void)
{
	return &comm_dpm_wrap_ops;
}

#endif
