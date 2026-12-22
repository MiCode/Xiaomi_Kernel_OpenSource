// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#include <dt-bindings/xring/platform-specific/cub_usa.h>
#include <dt-bindings/xring/common/mntn/mdr_pub.h>
#include "xring_slc_priv.h"

int slc_read_batch(u32 offset, u32 *val)
{
	int i;
	u32 reg[4];
	struct xring_slc_device *slc = get_slc_dev();

	for_each_uha_slice(i)
		reg[i] = readl(slc->ub_uha[i] + offset);

	for (int j = 1; j < NR_SLC_SLICE; j++)
		if (reg[0] != reg[j]) {
			slc_err("failed, reg: 0x%x each reg value: 0x%x 0x%x 0x%x 0x%x",
					offset, reg[0], reg[1], reg[2], reg[3]);
			WARN_ON("uha's reg value is not same.");
			return -EINVAL;
		}

	*val = reg[0];

	return 0;
}

static int slc_read_and_wait_us(int (*fp)(u32), u32 data, unsigned int retry_us, unsigned int timeout_us)
{
	int cur_cnt = 0;
	int cnt;

	if (retry_us == 0)
		return -EINVAL;

	cnt = timeout_us / retry_us;
	do {
		if (!fp(data))
			return 0;
		udelay(retry_us);

		cur_cnt++;
	} while (cur_cnt < cnt);

	return -EINVAL;
}

static inline void uha_vwdb_cmo(struct xring_slc_device *slc, bool is_open)
{
	u32 fc_tgt[] = { 0xff, 0xa6, 0x33, 0x19, 0x10, 0x4, 0x4, 0x2 };
	u32 fc_ost[] = { 0x10, 0xa, 0x3, 0x2, 0x1, 0x1, 0x1, 0x1 };

	if (is_open) {
		/* step1.2 open dirty line cnt */
		writel(1, slc->ub_uha[4] + UHA_CFG_UHA_RRPV_MAX_DIRTY_LINE_CNT_ENA);
		/* step2 cfg vwdb th level*/
		for (int i = 0; i < VWDB_TH_LVL_NUM; i++) {
			if (slc->lpddr == PLATFORM_SPECS_DDR6)
				writel(slc->lp6_vwdb_th_lvl[i], slc->ub_uha[4] + UHA_CFG_VWDB_TH_LVL(i));
			else
				writel(slc->lp5_vwdb_th_lvl[i], slc->ub_uha[4] + UHA_CFG_VWDB_TH_LVL(i));
		}

		for (int i = 0; i < ARRAY_SIZE(fc_tgt); i++)
			writel(fc_tgt[i], slc->ub_uha[4] + UHA_CFG_VWDB_URG_FC_TGT(i));

		for (int i = 0; i < ARRAY_SIZE(fc_ost); i++)
			writel(fc_ost[i], slc->ub_uha[4] + UHA_CFG_VWDB_URG_FC_OST(i));

		writel(GENMASK(3, 2), slc->ub_uha[4] + UHA_CFG_TP_VWDB_CMO_FIFO_THR);

		/* step3 cfg vwdb th sel*/
		writel(1, slc->ub_uha[4] + UHA_CFG_VWDB_TH_SEL);
		/* step4 close iso ena */
		writel(0, slc->ub_uha[4] + UHA_CFG_VWDB_TH_ISO_EN);
		/* step5 enable vwdb cmo  */
		writel(slc->vwdb_partid_bitmap, slc->ub_uha[4] + UHA_CFG_VWDB_CMO_PARTID_BITMAP);
		writel(1, slc->ub_uha[4] + UHA_CFG_VWDB_CMO_EN);

	} else {
		/* step1 disable vwdb cmo */
		writel(0, slc->ub_uha[4] +  UHA_CFG_VWDB_CMO_EN);
		/* step2 open ios ena */
		writel(1, slc->ub_uha[4] + UHA_CFG_VWDB_TH_ISO_EN);
	}
}

static inline void uha_fastwakeup(bool is_open)
{
	if (!is_open) {
		/* bit[0]: cpu_fastwake_enable */
		slc_clr_bits(BIT_MASK(0), UHA_CFG_LP_CPU_FASTWAKE);
		/* bit[4]: dmem_ds2ls_en */
		slc_clr_bits(BIT_MASK(4), UHA_CFG_LP_CPU_FASTWAKE);
	}
}

static inline u32 uha_get_partid_quota_cnt(struct xring_slc_device *slc, int slice, enum slc_partid id)
{
	return readl(slc->ub_uha[slice] + UHA_CFG_PARTIDx_QUOTA_CNT(id));
}

/**
 * @cmo_id: 0: powerdown, 1: bypass, 2: other
 * @ops_type: 0: clean shared, 1: clean invalid, 2: make invalid
 * @ops_dim: 0: way bitmap, 1: partid bitmap, 2: addr, 3: partid + way bitmap
 * @ops_sync: 1: event, 2: interrupt
 */
static int uha_send_ns_cfgcmo(struct xring_slc_device *slc, struct cfgcmo_ops_para *para, int cmo_id)
{
	u64 cmo_data = 0;

	CLR_REG_BIT(cmo_data, 0); // normal cmo
	CLR_REG_BIT(cmo_data, 1); // 1'b0: secure (sw)

	SET_REG_BITS(cmo_data, 3, 2, para->ops_type);
	SET_REG_BITS(cmo_data, 7, 4, cmo_id);
	SET_REG_BITS(cmo_data, 34, 32, para->ops_dim);
	SET_REG_BITS(cmo_data, 39, 36, cmo_id);

	switch (para->ops_dim) {
	case CMO_WAY:
		SET_REG_BITS(cmo_data, 31, 16, para->way_bitmap & slc->way_bitmap);
		SET_REG_BITS(cmo_data, 63, 48, para->way_bitmap >> 16);
		break;

	case CMO_PARTID:
		SET_REG_BITS(cmo_data, 31, 16, para->partid_bitmap & 0xFFFF);
		SET_REG_BITS(cmo_data, 63, 48, para->partid_bitmap >> 16);
		break;

	case CMO_ADDR_64:
	case CMO_ADDR_128:
		SET_REG_BITS(cmo_data, 31, 8, (para->start_addr & GENMASK_ULL(35, 12)) >> 12);
		SET_REG_BITS(cmo_data, 63, 40, (para->end_addr & GENMASK_ULL(35, 12)) >> 12);
		break;

	case CMO_WAY_PARTID:
		SET_REG_BITS(cmo_data, 31, 16, para->way_bitmap & slc->way_bitmap);
		SET_REG_BITS(cmo_data, 63, 48, para->way_bitmap >> 16);
		SET_REG_BITS(cmo_data, 47, 40, para->partid); // bit[47:45]: 3'b0 reverse
		break;

	default:
		slc_err("ops_dim error.");
		return -EINVAL;
	}

	slc_debug("norm cmo %16llx", cmo_data);
	slc_debug("	  No.1 norm cmo %8llx", cmo_data & GENMASK_ULL(31, 0));
	slc_debug("	  No.2 norm cmo %8llx", cmo_data >> 32);

	writel(cmo_data & GENMASK_ULL(31, 0), slc->ub_uha[4] + UHA_CFG_CMO_DATA);
	writel(cmo_data >> 32, slc->ub_uha[4] + UHA_CFG_CMO_DATA);

	cmo_data = 0;

	SET_REG_BIT(cmo_data, 0); // sync cmo
	SET_REG_BITS(cmo_data, 3, 2, para->ops_sync);
	SET_REG_BITS(cmo_data, 7, 4, cmo_id);
	SET_REG_BITS(cmo_data, 39, 36, cmo_id);

	slc_debug("sync cmo %16llx", cmo_data);
	slc_debug("	  No.1 sync cmo %8llx", cmo_data & GENMASK_ULL(31, 0));
	slc_debug("	  No.2 sync cmo %8llx", cmo_data >> 32);

	writel(cmo_data & GENMASK_ULL(31, 0), slc->ub_uha[4] + UHA_CFG_CMO_DATA);
	writel(cmo_data >> 32, slc->ub_uha[4] + UHA_CFG_CMO_DATA);

	return 0;
}

static noinline u64 kernel_notify_atf(u64 fid, u64 *val1, u64 *val2, u64 *val3)
{
	struct arm_smccc_res res;

	arm_smccc_smc(fid, *val1, *val2, *val3,
		0, 0, 0, 0, &res);

	*val1 = res.a1;
	*val2 = res.a2;
	*val3 = res.a3;

	return res.a0;
}
#if !IS_ENABLED(CONFIG_SLC_ROUTE_BL31)
static int uha_ffa_direct_msg(u64 fid, u64 *val1, u64 *val2, u64 *val3)
{
	struct xsp_ffa_msg msg = {0};
	int ret;

	msg.fid = fid;
	msg.data0 = *val1;
	msg.data1 = *val2;
	msg.data2 = *val3;
	ret = xrsp_ffa_direct_message(&msg);
	if (ret != 0) {
		slc_err("ffa message not arrive in respondent, ret = %d\n", ret);
		return ret;
	}
	if (msg.ret != 0) {
		slc_err("%s: error: ret = %#lx\n", __func__, msg.ret);
		return -EINVAL;
	}

	*val1 = msg.data0;
	*val2 = msg.data1;
	*val3 = msg.data2;

	return 0;
}
#endif

static int uha_secure_cfg_handle(u64 fid, u64 *val1, u64 *val2, u64 *val3)
{
#if IS_ENABLED(CONFIG_SLC_ROUTE_BL31)
	return kernel_notify_atf(fid, val1, val2, val3);
#else
	struct xring_slc_device *slc = get_slc_dev();

	if (slc->platform == PLATFORM_EMU)
		return kernel_notify_atf(fid, val1, val2, val3);
	else
		return uha_ffa_direct_msg(fid, val1, val2, val3);
#endif
}

static int slc_writel_atf(u32 offset, u8 slice_id, u32 val)
{
	int ret = 0;
	u64 tmp_offset = offset;
	u64 tmp_slice_id = (u64)slice_id;
	u64 val3 = val;

	if (offset > UHA_CFG_TAIL_VERSION) {
		slc_err("write offset 0x%x is out of range", offset);
		return -EINVAL;
	}

	ret = uha_secure_cfg_handle(FID_WRAPPER(SLC_WRITE_REG), &tmp_offset,
			&tmp_slice_id, &val3);
	if (ret) {
		slc_err("fail, return flag: 0x%x", ret);
		WARN_ON(1);
	}

	return ret;
}

static int slc_set_sec_val(u32 offset, u32 val, u32 set_mode)
{
	int ret = 0;
	u64 tmp_offset = offset;
	u64 val2 = val;
	u64 val3 = set_mode;

	if (offset > UHA_CFG_TAIL_VERSION) {
		slc_err("set offset 0x%x is out of range", offset);
		return -EINVAL;
	}

	ret = uha_secure_cfg_handle(FID_WRAPPER(SLC_SET_REG), &tmp_offset, &val2, &val3);
	if (ret) {
		slc_err("set_mode:0x%x sec val fail, return flag: 0x%x", set_mode, ret);
		WARN_ON(1);
	}

	return ret;
}

static void uha_partid_hw_config(struct xring_slc_device *slc, enum slc_partid id)
{
	u32 new_quota = 0;

	new_quota |= slc->partid.info[id].quota_low / 4;
	new_quota |= (slc->partid.info[id].quota_high / 4) << 16;

	writel(new_quota, slc->ub_uha[4] + UHA_CFG_PARTIDx_QUOTA(id));

	slc->partid.info[id].bypass = 0;

	writel(slc->partid.info[id].lookup_way_bitmap,
		slc->ub_uha[4] + UHA_CFG_PARTIDx_LOOKUP_WAY_BITMAP(id));

	writel(slc->partid.info[id].alloc_way_bitmap,
		slc->ub_uha[4] + UHA_CFG_PARTIDx_ALLOC_WAY_BITMAP(id));

	if (slc->partid.info[id].prio)
		slc_set_bits(BIT_MASK(id), UHA_CFG_PARTID_PRIORITY);
	else
		slc_clr_bits(BIT_MASK(id), UHA_CFG_PARTID_PRIORITY);

	if (slc->partid.info[id].same_pri_sticky)
		slc_set_bits(BIT_MASK(id), UHA_CFG_SAME_PRI_STICKY_ENA);
	else
		slc_clr_bits(BIT_MASK(id), UHA_CFG_SAME_PRI_STICKY_ENA);

	if (slc->partid.info[id].same_partid_replace)
		slc_set_bits(BIT_MASK(id), UHA_CFG_SAME_PARTID_REPLACE_ENA);
	else
		slc_clr_bits(BIT_MASK(id), UHA_CFG_SAME_PARTID_REPLACE_ENA);

	slc_update_bits(RPL_PLC_GEN_MASK(id), slc->partid.info[id].replace_policy,
		UHA_CFG_PARTIDx_REPLACEMENT_POLICY(id));

	if (slc->partid.info[id].alloc_policy_overwrite)
		slc_clr_bits(BIT_MASK(id), UHA_CFG_PARTID_ALLOC_POLICY_SEL_ENA);
	else {
		slc_set_bits(BIT_MASK(id), UHA_CFG_PARTID_ALLOC_POLICY_SEL_ENA);

		slc_update_bits(RW_MODE_GEN_MASK(id), slc->partid.info[id].write_mode, UHA_CFG_PARTIDx_ALLOC_MODE(id));

		slc_update_bits(RW_MODE_GEN_MASK(id), slc->partid.info[id].read_mode, UHA_CFG_PARTIDx_READ_MODE(id));

		if (slc->partid.info[id].read_mode == SLC_READ_INVALID)
			slc_set_sec_val(UHA_CFG_PARTID_READ_INV_ENA, BIT_MASK(id), 1);
	}
}

/**
 * read reg, which in different slice need to sum.
 * eg: quota_cnt, pmu_counter
 */
static u32 uha_read_counter(struct xring_slc_device *slc, u32 offset)
{
	int i;
	u32 counter = 0;

	for_each_uha_slice(i)
		counter += readl(slc->ub_uha[i] + offset);

	return counter;
}

static int slc_sec_power_up(void)
{
	int ret = 0;
	u64 val1 = 0, val2 = 0, val3 = 0;

	ret = uha_secure_cfg_handle(FID_WRAPPER(SLC_POWERON), &val1, &val2, &val3);
	if (ret) {
		slc_err("fail, return flag: 0x%x", ret);
		WARN_ON(1);
	}

	return ret;
}

static int uha_config_addr_hash_mode(struct xring_slc_device *slc)
{
	int ret = 0;
	u64 val3 = 0;
	u64 platform = slc->platform;
	u64 addr_hash = slc->addr_hash;

	ret = uha_secure_cfg_handle(FID_WRAPPER(SLC_ADDR_HASH),
			&platform,
			&addr_hash,
			&val3);
	if (ret) {
		slc_err("fail, return flag: 0x%x", ret);
		WARN_ON(1);
	}

	return ret;
}

static int enable_uha_irq_mask(void)
{
	int ret = 0;
	u64 val1 = 1, val2 = 0, val3 = 0;

	ret = uha_secure_cfg_handle(FID_WRAPPER(SLC_SETUHAIRQ), &val1,
			&val2, &val3);
	if (ret) {
		slc_err("fail, return flag: 0x%x", ret);
		WARN_ON(1);
	}

	return ret;
}

static int check_lp_sta_done(u32 data)
{
	int i;
	u32 reg_val;
	struct xring_slc_device *slc = get_slc_dev();

	for_each_uha_slice(i) {
		reg_val = readl(slc->ub_uha[i] + UHA_CFG_LP_STA_DONE);
		if (reg_val == 0) {
			slc_debug("lp_state_done not ready.");
			return -EINVAL;
		}
	}

	return 0;
}

/**
 * all set 1, when power up, if needed.
 * all set 0, when power down, must.
 */
static int uha_lp_hw_dynamic_control(struct xring_slc_device  *slc, bool is_hw_ctrl, bool exit_lp)
{
	u32 reg_val;

	if (is_hw_ctrl) {
		writel(0x100, slc->ub_uha[4] + UHA_CFG_LP_DYN_EN); // hardware control
		slc->mem_lp = 1;
	} else {
		writel(0x0, slc->ub_uha[4] + UHA_CFG_LP_DYN_EN); // software control
		slc->mem_lp = 0;
		if (exit_lp) {
			if (slc_read_and_wait_us(check_lp_sta_done, 0, 1, 100000)) {
				slc_err("lp_sta_done not ready. timeout.");
				return -EINVAL;
			}

			reg_val = 0xf0ff;
			for (int i = 0; i < WAYGROUP_NUM; i++)
				if (GET_REG_BIT(slc->way_bitmap, i * 4))
					reg_val |= BIT_MASK(i + UHA_CFG_LP_STA_CFG_LP_STA_WG_SHIFT);

			writel(reg_val, slc->ub_uha[4] + UHA_CFG_LP_STA_CFG);
			writel(0x1, slc->ub_uha[4] + UHA_CFG_LP_STA_REQ);
			if (slc_read_and_wait_us(check_lp_sta_done, 0, 1, 100000)) {
				slc_err("lp_sta_done not ready. timeout.");
				return -EINVAL;
			}
		}
	}
	return 0;
}

static void uha_dmt_dwt_global_config(void)
{
	// iCfg_dodmt_ena: miss & noalloc read req dmt or not
	slc_set_bits(BIT_MASK(1), UHA_CFG_TP_DO_EN);

	// iCfg_dodwt_ena: miss & noalloc & full & dealloc write req dwt or not
	slc_set_bits(BIT_MASK(0), UHA_CFG_TP_DO_EN);
}

static int uha_power_up(struct xring_slc_device *slc)
{
	u32 reg_val;

	/* step.1~5 */
	if (slc_sec_power_up()) {
		slc_err("slc_power_up cfg at sec failed\n");
		return -EINVAL;
	}

	// step.6
	writel(REG_U32_ALL_ONE, slc->ub_uha[4] + UHA_CFG_TAG_INVALID_WAY_MAP);

	uha_dmt_dwt_global_config();

	// step.7 add pg way status
	reg_val = UHA_CFG_LP_MEM_INIT_DONE_TMEM_INIT_DONE_MASK;
	for (int i = 0; i < WAYGROUP_NUM; i++)
		if (GET_REG_BIT(slc->way_bitmap, i * 4))
			reg_val |= BIT_MASK(i + UHA_CFG_LP_MEM_INIT_DONE_DMEM_WG0_INIT_DONE_SHIFT);
	slc_set_bits(reg_val, UHA_CFG_LP_MEM_INIT_DONE);

	// step.8
	slc_set_bits(BIT_MASK(0), UHA_CFG_TAG_INVALID_EN);

	// step.9
	slc_update_bits(GENMASK(2, 0), 0, UHA_CFG_M_ECFM_CBUSY0_URG_LVL);
	slc_update_bits(GENMASK(2, 0), 1, UHA_CFG_M_ECFM_CBUSY1_URG_LVL);
	slc_update_bits(GENMASK(2, 0), 2, UHA_CFG_M_ECFM_CBUSY2_URG_LVL);
	slc_update_bits(GENMASK(2, 0), 3, UHA_CFG_M_ECFM_CBUSY3_URG_LVL);
	slc_update_bits(GENMASK(2, 0), 4, UHA_CFG_M_ECFM_CBUSY4_URG_LVL);
	slc_update_bits(GENMASK(2, 0), 5, UHA_CFG_M_ECFM_CBUSY5_URG_LVL);
	slc_update_bits(GENMASK(2, 0), 6, UHA_CFG_M_ECFM_CBUSY6_URG_LVL);
	slc_update_bits(GENMASK(2, 0), 7, UHA_CFG_M_ECFM_CBUSY7_URG_LVL);

	// set flow control for dpu
	writel(BIT_MASK(1), slc->ub_uha[4] + UHA_CFG_M_ERF_CBUSY_MODE_CFG);
	writel((GENMASK(17, 16) | GENMASK(3, 0)), slc->ub_uha[4] + UHA_CFG_M_ECFM_URG_LVL3_BW_TGT);
	writel((BIT(16) | GENMASK(2, 0)), slc->ub_uha[4] + UHA_CFG_M_ECFM_URG_LVL4_BW_TGT);
	writel(GENMASK(1, 0), slc->ub_uha[4] + UHA_CFG_M_ECFM_URG_LVL5_BW_TGT);
	writel(BIT_MASK(0), slc->ub_uha[4] + UHA_CFG_M_ECFM_URG_LVL6_BW_TGT);
	writel(BIT_MASK(0), slc->ub_uha[4] + UHA_CFG_M_ECFM_URG_LVL7_BW_TGT);
	slc_update_bits(GENMASK(3, 0), 1, UHA_CFG_UHA_EVICT_QOS);

	// step.10
	writel(0x0, slc->ub_uha[4] + UHA_CFG_DSU_RD_HIT_ACPU_ACCESS_DIS_INTR_ENA);

	// step.11 partid_config, but delay to dynamic_enable
	writel(REG_U32_ALL_ONE, slc->ub_uha[4] + UHA_CFG_PARTID_BYPASSUHA_ENA);
	writel(REG_U32_ALL_ONE, slc->ub_uha[4] + UHA_CFG_PARTID_ALLOC_POLICY_SEL_ENA);
	slc_set_bits(BIT_MASK(0), UHA_CFG_UHA_DIRTY_LINE_CNT_ENA);
	slc_set_bits(BIT_MASK(0), UHA_CFG_UHA_RRPV_MAX_DIRTY_LINE_CNT_ENA);

	// step.12 move to lpctrl clk handle
	//writel(0x0, slc->ub_uha[4] + UHA_CFG_UHA_CKG_BPS);

	// step.13: slice_id_config
	int id;
	u32 mask = GENMASK(1, 0);

	for_each_uha_slice(id) {
		reg_val = (readl(slc->ub_uha[id] + UHA_CFG_M_SLICE_ID_CFG) & ~mask) | ((id << __ffs(mask)) & mask);
		writel(reg_val, slc->ub_uha[id] + UHA_CFG_M_SLICE_ID_CFG);
	}

	// step.15 (15a or 15b, handle in atf)
	uha_config_addr_hash_mode(slc);

	// step.16
	writel(0x38f, slc->ub_uha[4] + UHA_CFG_LP_CHAIN_QUIT_DELAY);

	// step.17
	if (slc->platform == PLATFORM_FPGA) {/* fpga */
		writel(0xa, slc->ub_uha[4] + UHA_CFG_LP_DMEM_QUIT_DS_TIME);
		writel(0xa, slc->ub_uha[4] + UHA_CFG_LP_TMEM_QUIT_DS_TIME);
		writel(0x64, slc->ub_uha[4] + UHA_CFG_LP_DYN_DMEM_TIMER);
		writel(0x64, slc->ub_uha[4] + UHA_CFG_LP_DYN_TMEM_TIMER);
	} else { /* emu && asic */
		writel(0x00b002e7, slc->ub_uha[4] + UHA_CFG_LP_DMEM_QUIT_DS_TIME);
		writel(0x00b003f5, slc->ub_uha[4] + UHA_CFG_LP_TMEM_QUIT_DS_TIME);
	}
	uha_lp_hw_dynamic_control(slc, false, false);//uha_lp_hw_dynamic_control(true, false);

	/* step.18 set uha timeout cfg 4096 for fpga*/
	if (slc->platform == PLATFORM_FPGA) /* fpga */
		writel(0x1000, slc->ub_uha[4] + UHA_CFG_RAS_TIMEOUT_LINERAS_TIMEOUT_LINE);
	// step.18 default AA bypass

	/* step.19 handle in atf */
	enable_uha_irq_mask();

	/* cfg timing margin */
	writel(0xCF856158, slc->ub_uha[4] + UHA_CFG_UHA_DATA_INST0_MEM_CFG_REG_0);
	writel(0x2AC2A3, slc->ub_uha[4] + UHA_CFG_UHA_DATA_INST0_MEM_CFG_REG_1);
	writel(0xCF856158, slc->ub_uha[4] + UHA_CFG_UHA_DATA_INST1_MEM_CFG_REG_0);
	writel(0x2AC2A3, slc->ub_uha[4] + UHA_CFG_UHA_DATA_INST1_MEM_CFG_REG_1);

	/* close uha mst ost qos */
	slc_clr_bits(BIT_MASK(9), UHA_CFG_M_ECFM_FC_MODE_CFG);

	/* edfs bypass &wb rsv num set to 0 */
	writel(0x1, slc->ub_uha[4] + UHA_CFG_MST_EDFS_BYPASS_EN);
	writel(0x0, slc->ub_uha[4] + UHA_CFG_WTB_RESETVED_NUM);
	writel(0x0, slc->ub_uha[4] + UHA_CFG_WVB_RESERVED_NUM);

	/* cfg vwdb */
	if (slc->vwdb)
		slc->hw_ops.vwdb_enable(slc, true);

	return 0;
}

static int slc_power_down_atf(void)
{
	int ret = 0;
	struct xring_slc_device *slc = get_slc_dev();
	u64 val2 = 0, val3 = 0;
	u64 platform = slc->platform;

	ret = uha_secure_cfg_handle(FID_WRAPPER(SLC_POWEROFF), &platform,
			&val2, &val3);
	if (ret) {
		slc_err("power down secure fail, return flag: 0x%x", ret);
		WARN_ON(1);
	}

	return ret;
}

static int uha_sec_get_pg_status(struct xring_slc_device *slc)
{
	int ret;
	u64 val2 = 0, val3 = 0;
	u64 way_bitmap = slc->way_bitmap;

	slc_debug("before get pg status, pg_status: %d, way_bitmap:0x%x", slc->is_pg, slc->way_bitmap);

	ret = uha_secure_cfg_handle(FID_WRAPPER(SLC_GET_PG_STATUS), &way_bitmap, &val2, &val3);
	if (ret)
		slc_err("get pg status secure fail, return flag: 0x%x", ret);

	slc->way_bitmap = way_bitmap;
	if ((slc->way_bitmap & SLC_WAY_MASK) != SLC_WAY_MASK) {
		slc->is_pg = true;
		slc->partid.max_quota = SLC_MAX_QUOTA_PG;
	}
	slc_debug("get pg status secure success, pg_status: %d, way_bitmap:0x%x", slc->is_pg, slc->way_bitmap);

	return ret;
}

static int check_uha_idle(u32 data)
{
	int i;
	u32 idle_state;
	struct xring_slc_device *slc = get_slc_dev();

	for_each_uha_slice(i) {
		idle_state = readl(slc->ub_uha[i] + UHA_CFG_UHA_IDLE_STATE);
		if (!(idle_state & BIT_MASK(0))) {
			slc_debug("check uha idle value failed");
			return -EINVAL;
		}
	}

	return 0;
}

static int uha_lp_static_control_sd(u32 data)
{
	int i;
	u32 reg_val;
	struct xring_slc_device *slc = get_slc_dev();

	for_each_uha_slice(i) {
		reg_val = readl(slc->ub_uha[i] + UHA_CFG_LP_STA_DONE);
		if (!(reg_val & BIT_MASK(0))) {
			slc_debug("uha%d's reg val: %u.", i, reg_val);
			return -EINVAL;
		}
	}

	return 0;
}

static int close_uha_transclass(u32 data)
{
	int i;
	u32 reg_val;
	struct xring_slc_device *slc = get_slc_dev();

	for (int id = 0; id < NR_TRANSCLASS; id++) {
		for_each_uha_slice(i) {
			reg_val = readl(slc->ub_uha[i] + UHA_CFG_ICQ_RTY_TRSNSCLASSx_OSD_CNT(id));
			if (GET_REG_BITS(reg_val, 15, 0)) {
				slc_debug("uha%d's transclass%d is not empty", i, id);
				return -EINVAL;
			}
		}
	}
	return 0;
}

static int config_dsu_dcc_set(bool flag)
{
	int ret = 0;
	u64 val1, val2 = 0, val3 = 0;

	val1 = flag;
	ret = uha_secure_cfg_handle(FID_WRAPPER(SLC_DSUSET), &val1,
			&val2, &val3);

	if (ret) {
		slc_err("dsu dcc set fail, return flag: 0x%x", ret);
		WARN_ON(1);
	}

	return ret;
}

static int uha_power_down(struct xring_slc_device *slc)
{
	int i;
	u32 quota_cnt, reg_val;
	struct cfgcmo_ops_para para;
	bool l3_exclusive = false;

	// step.0 close dcc
	for (i = 0; i < NR_AA_REG; i++)
		if (!(GET_REG_BITS((readl(slc->ub_aa[i] + PARTID_0_31_BYPASS_EN)), PARTID_L3_7, PARTID_L3_0))) {
			l3_exclusive = true;
			break;
		}

	if (l3_exclusive && config_dsu_dcc_set(false)) {
		slc_err("power down config dsu dcc set 0 failed.");
		return -EINVAL;
	}

	// step.1
	slc->hw_ops.cpu_fastwakeup(false);

	// step.2
	uha_lp_hw_dynamic_control(slc, false, false);

	// step.3
	writel(REG_U32_ALL_ONE, slc->ub_uha[4] + UHA_CFG_PARTID_BYPASSUHA_ENA);

	// step.4
	uha_dmt_dwt_global_config();

	// step.5 flush all cacheline by cmo_way: 0xFFFF
	para = (struct cfgcmo_ops_para) {
		.is_secure = true,
		.ops_type = CMO_CLEAN_INVALID,
		.ops_dim = CMO_WAY,
		.way_bitmap = slc->way_bitmap,
		.partid_bitmap = 0,
		.partid = 0,
		.start_addr = 0,
		.end_addr = 0,
		.ops_sync = CMO_EVENT,
	};
	if (slc->core_ops.cfgcmo_flush(slc, &para)) {
		slc_err("flush all cacheline by cmo_way: 0x%x failed.", para.way_bitmap);
		return -EINVAL;
	}

	for_each_partid(i) {
		// step.5.5
		quota_cnt = slc->hw_ops.read_counter(slc, UHA_CFG_PARTIDx_QUOTA_CNT(i));
		if (quota_cnt) {
			slc_err("why partid-%d quota_cnt is not 0? is %u", i, quota_cnt);
			return -EINVAL;
		}
		// step.5.6
		writel(REG_U32_ALL_ZERO,
			slc->ub_uha[4] + UHA_CFG_PARTIDx_LOOKUP_WAY_BITMAP(i));
	}

	// step.6.1
	slc_clr_bits(GENMASK(11, 4), UHA_CFG_M_TRANSCLASS_ENABLE);
	// Detect every 10us within 50ms
	if (slc_read_and_wait_us(close_uha_transclass, 0, 10, 50000)) {
		slc_err("close uha transclass retry failed.\n");
		return -EINVAL;
	}

	// step.6.2: bypass all partid at UB_AA_**, which has partid_0_31_bypass_en
	for (i = 0; i < NR_AA_REG; i++)
		writel(REG_U32_ALL_ONE, slc->ub_aa[i] + PARTID_0_31_BYPASS_EN);

	// step.6.3 Detect every 10us within 50ms
	if (slc_read_and_wait_us(check_uha_idle, 0, 10, 50000)) {
		slc_err("check_uha_idle timeout.");
		return -EINVAL;
	}

	// step.7
	slc_set_bits(BIT_MASK(0), UHA_CFG_LP_PWPR);

	reg_val = 0;
	for (i = 0; i < WAYGROUP_NUM; i++)
		if (GET_REG_BIT(slc->way_bitmap, i * 4))
			reg_val |= BIT_MASK(i + UHA_CFG_LP_STA_CFG_LP_STA_WG_SHIFT);
	slc_set_bits(reg_val, UHA_CFG_LP_STA_CFG);

	slc_set_bits(UHA_CFG_LP_STA_CFG_LP_STA_TMEM_MASK, UHA_CFG_LP_STA_CFG);
	slc_clr_bits(UHA_CFG_LP_STA_CFG_LP_STA_UP_MASK, UHA_CFG_LP_STA_CFG);
	slc_set_bits(BIT_MASK(0), UHA_CFG_LP_STA_REQ);

	// Detect every 10us within 100us
	if (slc_read_and_wait_us(uha_lp_static_control_sd, 0, 1, 100)) {
		slc_err("close uha low power static control sd failed.");
		return -EINVAL;
	}

	// step.8 ATF
	if (slc_power_down_atf()) {
		slc_err("slc_power_down_atf failed.");
		return -EINVAL;
	}

	// step.9
	writel(1, slc->ub_uha[4] + UHA_CFG_LP_SOFT_RESET);
	writel(0, slc->ub_uha[4] + UHA_CFG_LP_SOFT_RESET);

	return 0;
}

static int clr_uha_bypass_cnt_num(u32 bitmap)
{
	int i, id;
	u32 reg_val;
	struct xring_slc_device *slc = get_slc_dev();

	slc_update_bits(GENMASK(5, 0), 1, UHA_CFG_PCQ_ENTRY_ENTRY_ID);

	for_each_partid(id) {
		for_each_uha_slice(i) {
			if (!GET_REG_BIT(bitmap, id))
				continue;
			reg_val = readl(slc->ub_uha[i] + UHA_CFG_PARTID_BYPASS_CNT_NUM(id));
			if (GET_REG_BITS(reg_val, 6, 0)) {
				slc_debug("uha%d's BYPASS_CNT_NUM%d is not empty", i, id);
				return -EINVAL;
			}
		}
	}

	return 0;
}

static int uha_dynamic_bypass(struct xring_slc_device *slc, u32 bypass_bitmap, bool l3_exclusive)
{
	int id;
	u32 quota_cnt;
	struct cfgcmo_ops_para para;
	unsigned long flags;

	spin_lock_irqsave(&slc->partid.lock, flags);

	// step.0
	if (l3_exclusive && config_dsu_dcc_set(false)) {
		slc_err("config dsu dcc set 0 failed.");
		spin_unlock_irqrestore(&slc->partid.lock, flags);
		return -EINVAL;
	}

	// step.1
	for_each_partid(id) {
		if (GET_REG_BIT(bypass_bitmap, id)) {
			slc_set_bits(BIT_MASK(id), UHA_CFG_PARTID_PRIORITY);
			slc_clr_bits(BIT_MASK(id), UHA_CFG_SAME_PARTID_REPLACE_ENA);
			slc_set_bits(BIT_MASK(id), UHA_CFG_SAME_PRI_STICKY_ENA);
		}
	}

	// step.2
	slc_clr_bits(GENMASK(11, 4), UHA_CFG_M_TRANSCLASS_ENABLE);

	// step.3
	slc_set_bits(bypass_bitmap, UHA_CFG_PARTID_BYPASSUHA_ENA);

	// step.4
	uha_dmt_dwt_global_config();

	// step.5
	// flush all cacheline by partid_bitmap
	para = (struct cfgcmo_ops_para) {
		.is_secure = true,
		.ops_type = CMO_CLEAN_INVALID,
		.ops_dim = CMO_PARTID,
		.way_bitmap = 0,
		.partid_bitmap = bypass_bitmap,
		.partid = 0,
		.start_addr = 0,
		.end_addr = 0,
		.ops_sync = CMO_EVENT,
	};
	if (slc->core_ops.cfgcmo_flush(slc, &para)) {
		slc_err("flush cacheline by cmo_partid_bitmap: 0x%x failed.", para.partid_bitmap);
		goto err_rollback;
	}

	for_each_partid(id)
		if (GET_REG_BIT(bypass_bitmap, id)) {
			// step.5.6
			quota_cnt = slc->hw_ops.read_counter(slc, UHA_CFG_PARTIDx_QUOTA_CNT(id));
			if (quota_cnt) {
				slc_err("partid-%d quota_cnt: %d\n", id, quota_cnt);
				goto err_rollback;
			}
			// step.5.7
			writel(REG_U32_ALL_ZERO,
				slc->ub_uha[4] + UHA_CFG_PARTIDx_LOOKUP_WAY_BITMAP(id));
		}

	// step.6.1 Detect every 10us within 100ms
	if (slc_read_and_wait_us(clr_uha_bypass_cnt_num, bypass_bitmap, 10, 100000)) {
		slc_err("close uha transclass retry failed.\n");
		goto err_rollback;
	}

	// step.6.2 Detect every 10us within 50ms
	if (slc_read_and_wait_us(close_uha_transclass, 0, 10, 50000)) {
		slc_err("close uha transclass retry failed.\n");
		goto err_rollback;
	}

	// step.6.3 bypass all partids on AA except the 4 cpu channels.
	for (int i = l3_exclusive ? 0 : SLC_AA_GPU_INDEX; i < NR_AA_REG; i++)
		set_bits(bypass_bitmap, slc->ub_aa[i] + PARTID_0_31_BYPASS_EN);
	udelay(100);

	// step.6.4
	slc_set_bits(GENMASK(11, 4), UHA_CFG_M_TRANSCLASS_ENABLE);

	// final: update global variable
	slc->partid.bypass_bitmap |= bypass_bitmap;
	for_each_partid(id)
		if (GET_REG_BIT(bypass_bitmap, id))
			slc->partid.info[id].bypass = 1;

	spin_unlock_irqrestore(&slc->partid.lock, flags);
	return 0;

err_rollback:
	slc_clr_bits(bypass_bitmap, UHA_CFG_PARTID_BYPASSUHA_ENA);
	slc_set_bits(GENMASK(11, 4), UHA_CFG_M_TRANSCLASS_ENABLE);
	spin_unlock_irqrestore(&slc->partid.lock, flags);
	slc_err("partid bypass failed");
	return -EINVAL;
}

static int uha_sync_data2ddr(struct xring_slc_device *slc)
{
	int id;
	u32 quota_cnt;
	struct cfgcmo_ops_para para;
	unsigned long flags;
	u32 bypass_bitmap = SLC_PARTID_MASK;

	spin_lock_irqsave(&slc->partid.lock, flags);

	// step.3
	slc_set_bits(bypass_bitmap, UHA_CFG_PARTID_BYPASSUHA_ENA);

	// step.4
	uha_dmt_dwt_global_config();

	// step.5
	// flush all cacheline by partid_bitmap
	para = (struct cfgcmo_ops_para) {
		.is_secure = true,
		.ops_type = CMO_CLEAN_INVALID,
		.ops_dim = CMO_PARTID,
		.way_bitmap = 0,
		.partid_bitmap = bypass_bitmap,
		.partid = 0,
		.start_addr = 0,
		.end_addr = 0,
		.ops_sync = CMO_EVENT,
	};
	if (slc->core_ops.cfgcmo_flush(slc, &para)) {
		slc_err("flush cacheline by cmo_partid_bitmap: 0x%x failed.", para.partid_bitmap);
		goto err_rollback;
	}

	for_each_partid(id)
		if (GET_REG_BIT(bypass_bitmap, id)) {
			// step.5.6
			quota_cnt = slc->hw_ops.read_counter(slc, UHA_CFG_PARTIDx_QUOTA_CNT(id));
			if (quota_cnt) {
				slc_err("partid-%d quota_cnt: %d\n", id, quota_cnt);
				goto err_rollback;
			}
		}

	// final: update global variable
	slc->partid.bypass_bitmap |= bypass_bitmap;
	for_each_partid(id)
		if (GET_REG_BIT(bypass_bitmap, id))
			slc->partid.info[id].bypass = 1;

	spin_unlock_irqrestore(&slc->partid.lock, flags);
	return 0;

err_rollback:
	spin_unlock_irqrestore(&slc->partid.lock, flags);
	slc_err("sync data to ddr failed");
	return -EINVAL;
}

static int check_transclass_ost(u32 offset)
{
	u32 reg;
	struct xring_slc_device *slc = get_slc_dev();

	for (int i = 0; i < NR_SLC_SLICE; i++) {
		reg = readl(slc->ub_usa[i] + offset);
		reg = GET_REG_BITS(reg, 15, 0);
		if (reg) {
			slc_debug("usa%d's transclass_ost = %u", i, reg);
			return -EINVAL;
		}
	}

	return 0;
}

static int close_usa_rty_ost(u32 data)
{
	for (int id = 0; id < NR_TRANSCLASS; id++) {
		if (check_transclass_ost(USA_RTY_OST(id))) {
			slc_debug("transclass%d is not empty", id);
			return -EINVAL;
		}
	}
	return 0;
}

static int uha_dynamic_enable(struct xring_slc_device *slc, u32 enable_bitmap, bool l3_exclusive)
{
	int i, id;
	u32 usa_rty_value[NR_SLC_SLICE];
	unsigned long flags;

	spin_lock_irqsave(&slc->partid.lock, flags);

	// step.0 get usa rty ctrl
	for_each_uha_slice(i)
		usa_rty_value[i] = readl(slc->ub_usa[i] + CUB_USA_USA_RTY_CTRL);
	// step.1 close usa rty ctrl
	for_each_uha_slice(i)
		clr_bits(GENMASK(7, 0), slc->ub_usa[i] + CUB_USA_USA_RTY_CTRL);

	// step.2
	for_each_partid(id)
		if (GET_REG_BIT(enable_bitmap, id))
			slc->hw_ops.partid_config(slc, id);

	// step.3
	for (int i = 0; i < NR_SLC_SLICE; i++)
		clr_bits(GENMASK(7, 0), slc->ub_usa[i] + CUB_USA_USA_RTY_CTRL);

	// Detect every 10us within 500ms
	if (slc_read_and_wait_us(close_usa_rty_ost, 0, 10, 500000)) {
		slc_err("close usa transclass failed.");
		goto err_rollback;
	}

	// step.4
	for (int i = 0; i < NR_AA_REG; i++)
		clr_bits(enable_bitmap, slc->ub_aa[i] + PARTID_0_31_BYPASS_EN);
	slc_clr_bits(enable_bitmap, UHA_CFG_PARTID_BYPASSUHA_ENA);
	udelay(100);

	// step.5 restore usa rty ctrl
	for (int i = 0; i < NR_SLC_SLICE; i++)
		set_bits((usa_rty_value[i] & CUB_USA_USA_RTY_CTRL_RTY_TC_EN_MASK), slc->ub_usa[i] + CUB_USA_USA_RTY_CTRL);

	if (l3_exclusive && config_dsu_dcc_set(true)) {
		slc_err("config dsu dcc set 1 failed.");
		goto err_rollback;
	}

	// final: update global variable
	slc->partid.bypass_bitmap &= ~enable_bitmap;
	for_each_partid(id)
		if (GET_REG_BIT(enable_bitmap, id))
			slc->partid.info[id].bypass = 0;

	spin_unlock_irqrestore(&slc->partid.lock, flags);
	return 0;

err_rollback:
	slc_set_bits(enable_bitmap, UHA_CFG_PARTID_BYPASSUHA_ENA);
	for (int i = 0; i < NR_SLC_SLICE; i++)
		set_bits((usa_rty_value[i] & CUB_USA_USA_RTY_CTRL_RTY_TC_EN_MASK), slc->ub_usa[i] + CUB_USA_USA_RTY_CTRL);
	spin_unlock_irqrestore(&slc->partid.lock, flags);

	return -EINVAL;
}

static int uha_set_partid_alloc_way_bitmap(struct xring_slc_device *slc, enum slc_partid id, u32 alloc_bitmap)
{
	// is_pg, change alloc_way_bitmap
	if ((slc->is_pg) && (alloc_bitmap & (~(slc->way_bitmap)))) {
		alloc_bitmap &= slc->way_bitmap;
		slc_info("pg alloc_bitmap must be less than 0x%x.", slc->way_bitmap);
	}

	slc->partid.info[id].alloc_way_bitmap = alloc_bitmap;

	writel(slc->partid.info[id].alloc_way_bitmap, slc->ub_uha[4] + UHA_CFG_PARTIDx_ALLOC_WAY_BITMAP(id));

	return 0;
}

static int uha_set_partid_lookup_way_bitmap(struct xring_slc_device *slc, enum slc_partid id, u32 lookup_bitmap)
{
	if (slc->is_pg) {
		/* must set bit[11:0] 0xfff for pg uha */
		slc->partid.info[id].lookup_way_bitmap = slc->way_bitmap;
		slc_info("pg keep lookup_way_bitmap = 0x%x, dont change.", slc->way_bitmap);
	} else {
		/* must set bit[15:0] 0xffff for uha */
		slc->partid.info[id].lookup_way_bitmap = 0xffff;
		slc_info("keep lookup_way_bitmap = 0xFFFF, dont change.");
	}

	writel(slc->partid.info[id].lookup_way_bitmap, slc->ub_uha[4] + UHA_CFG_PARTIDx_LOOKUP_WAY_BITMAP(id));

	return 0;
}

static int uha_set_partid_quota_wmarks(struct xring_slc_device *slc, enum slc_partid id, u16 low, u16 high)
{
	u32 new_quota = 0;
	int re_high = high % 4;
	int re_low = low % 4;

	if (re_high || re_low) {
		slc_err("the quota must be multiple of 4.");
		return -EINVAL;
	}

	if ((low > high) || (high > QUOTA_LINE_MAX) || (low > QUOTA_LINE_MAX)) {
		slc_warn("quota_low(%d) must be less than quota_high(%d) and less than 16M.", low, high);
		return -EINVAL;
	}

	// is_pg, change quota_wmarks
	if (slc->is_pg) {
		if (low > PG_QUOTA_LINE_MAX) {
			slc_info("pg quota_low(%d) must be less than 3M.", low);
			low = PG_QUOTA_LINE_MAX;
		}
		if (high > PG_QUOTA_LINE_MAX) {
			slc_info("pg quota_high(%d) must be less than 3M.", high);
			high = PG_QUOTA_LINE_MAX;
		}
	}

	slc->partid.info[id].quota_high = high;
	slc->partid.info[id].quota_low = low;
	new_quota |= slc->partid.info[id].quota_low / 4;
	new_quota |= (slc->partid.info[id].quota_high / 4) << 16;
	writel(new_quota, slc->ub_uha[4] + UHA_CFG_PARTIDx_QUOTA(id));

	return 0;
}

static inline u32 uha_get_partid_quota_wmarks(struct xring_slc_device *slc, enum slc_partid id)
{
	u32 quota_wmarks;

	slc_read_batch(UHA_CFG_PARTIDx_QUOTA(id), &quota_wmarks);

	return quota_wmarks;
}

static inline u32 uha_get_priority(struct xring_slc_device *slc, enum slc_partid id)
{
	u32 prio_bitmap;

	slc_read_batch(UHA_CFG_PARTID_PRIORITY, &prio_bitmap);
	return prio_bitmap & BIT(id) ? 1 : 0;
}

static inline int uha_set_priority(struct xring_slc_device *slc, enum slc_partid id, unsigned int is_high_prio)
{
	if (is_high_prio) {
		slc->partid.info[id].prio = 1;
		slc_set_bits(BIT_MASK(id), UHA_CFG_PARTID_PRIORITY);
	} else {
		slc->partid.info[id].prio = 0;
		slc_clr_bits(BIT_MASK(id), UHA_CFG_PARTID_PRIORITY);
	}

	return 0;
}

static int uha_set_partid_sticky(struct xring_slc_device *slc, enum slc_partid id, u32 sticky)
{
	if (sticky) {
		slc->partid.info[id].same_pri_sticky = 1;
		slc_set_bits(BIT_MASK(id), UHA_CFG_SAME_PRI_STICKY_ENA);
	} else {
		slc->partid.info[id].same_pri_sticky = 0;
		slc_clr_bits(BIT_MASK(id), UHA_CFG_SAME_PRI_STICKY_ENA);
	}

	return 0;
}

static int uha_set_same_partid_replace(struct xring_slc_device *slc, enum slc_partid id, u32 replace)
{
	if (replace) {
		slc->partid.info[id].same_partid_replace = 1;
		slc_set_bits(BIT_MASK(id), UHA_CFG_SAME_PARTID_REPLACE_ENA);
	} else {
		slc->partid.info[id].same_partid_replace = 0;
		slc_clr_bits(BIT_MASK(id), UHA_CFG_SAME_PARTID_REPLACE_ENA);
	}

	return 0;
}

static inline u32 uha_get_partid_replace_policy(struct xring_slc_device *slc, enum slc_partid id)
{
	u32 reg_val;
	int offset = 4 * ((id) % 8);

	slc_read_batch(UHA_CFG_PARTIDx_REPLACEMENT_POLICY(id), &reg_val);
	return GET_REG_BITS(reg_val, offset + 2, offset);
}

static int uha_set_partid_replace_policy(struct xring_slc_device *slc, enum slc_partid id, u32 mode)
{
	if (mode >= NR_SLC_REPLACE) {
		slc_err("partid replacement policies out of range, id:%d, mode:%d\n", id, mode);
		return -EINVAL;
	}

	slc->partid.info[id].replace_policy = mode;

	slc_update_bits(RPL_PLC_GEN_MASK(id), mode,
		UHA_CFG_PARTIDx_REPLACEMENT_POLICY(id));

	return 0;
}

static inline u32 uha_get_partid_read_alloc_mode(struct xring_slc_device *slc, enum slc_partid id)
{
	u32 reg_val;
	int offset = 4 * ((id) % 8);

	slc_read_batch(UHA_CFG_PARTIDx_READ_MODE(id), &reg_val);
	return GET_REG_BITS(reg_val, offset + 3, offset);
}

static int uha_set_partid_read_alloc_mode(struct xring_slc_device *slc, enum slc_partid id, u32 mode)
{
	if (mode >= SLC_READ_MODE_MAX) {
		slc_err("partid read alloc mode out of range, id:%d, mode:%d\n", id, mode);
		return -EINVAL;
	}

	slc->partid.info[id].read_mode = mode;

	slc_update_bits(RW_MODE_GEN_MASK(id), mode, UHA_CFG_PARTIDx_READ_MODE(id));

	if (slc->partid.info[id].read_mode == SLC_READ_INVALID)
		slc_set_sec_val(UHA_CFG_PARTID_READ_INV_ENA, BIT_MASK(id), 1);
	else
		slc_set_sec_val(UHA_CFG_PARTID_READ_INV_ENA, BIT_MASK(id), 0);

	return 0;
}

static inline u32 uha_get_partid_write_alloc_mode(struct xring_slc_device *slc, enum slc_partid id)
{
	u32 reg_val;
	int offset = 4 * ((id) % 8);

	slc_read_batch(UHA_CFG_PARTIDx_ALLOC_MODE(id), &reg_val);
	return GET_REG_BITS(reg_val, offset + 3, offset);
}

static int uha_set_partid_write_alloc_mode(struct xring_slc_device *slc, enum slc_partid id, unsigned int mode)
{
	if (mode >= SLC_WRITE_MODE_MAX) {
		slc_err("partid write alloc mode out of range, id:%d, mode:%d\n", id, mode);
		return -EINVAL;
	}

	slc->partid.info[id].write_mode = mode;

	slc_update_bits(RW_MODE_GEN_MASK(id), mode, UHA_CFG_PARTIDx_ALLOC_MODE(id));

	return 0;
}

static inline u32 uha_get_partid_gpu_overwrite(struct xring_slc_device *slc, enum slc_partid id)
{
	u32 alloc_policy_sel_bitmap;

	slc_read_batch(UHA_CFG_PARTID_ALLOC_POLICY_SEL_ENA, &alloc_policy_sel_bitmap);

	return alloc_policy_sel_bitmap & BIT(id) ? 0 : 1;
}

static inline int uha_set_partid_gpu_overwrite(struct xring_slc_device *slc, enum slc_partid id, u32 is_overwrite)
{
	if (is_overwrite) {
		slc->partid.info[id].alloc_policy_overwrite = 1;
		slc_clr_bits(BIT_MASK(id), UHA_CFG_PARTID_ALLOC_POLICY_SEL_ENA);
	} else {
		slc->partid.info[id].alloc_policy_overwrite = 0;
		slc_set_bits(BIT_MASK(id), UHA_CFG_PARTID_ALLOC_POLICY_SEL_ENA);
	}

	return 0;
}

static void uha_ecc_trigger(struct xring_slc_device *slc, u32 type, u32 index, u32 way)
{
	switch (type) {
	case ECC_1BIT_TRIGGER:
	case ECC_2BIT_TRIGGER:
		writel(1, slc->ub_uha[4] + UHA_CFG_TAG_SINGLE_ERR_WATERLVL);
		writel(type - 1, slc->ub_uha[4] + UHA_CFG_SW_ECC_ERR_INSERT_TYPE);
		writel(index, slc->ub_uha[4] + UHA_CFG_SW_ECC_ERR_INSERT_SET);
		writel(way, slc->ub_uha[4] + UHA_CFG_SW_ECC_ERR_INSERT_WAY_MAP);
		writel(1, slc->ub_uha[4] + UHA_CFG_SW_ECC_ERR_INSERT_EN);
		break;
	case ECC_DMEM_1BIT_TRIGGER:
		writel(1, slc->ub_uha[4] + UHA_CFG_DRAMC_ECCERROR_INJECT);
		break;
	case ECC_DMEM_2BIT_TRIGGER:
		writel(2, slc->ub_uha[4] + UHA_CFG_DRAMC_ECCERROR_INJECT);
		break;
	case ECC_DBMEM_1BIT_TRIGGER:
		writel(1, slc->ub_uha[4] + UHA_CFG_DB_ECCERROR_INJECT);
		break;
	case ECC_DBMEM_2BIT_TRIGGER:
		writel(2, slc->ub_uha[4] + UHA_CFG_DB_ECCERROR_INJECT);
		break;
	case ECC_ERR_CLR:
		writel(0, slc->ub_uha[4] + UHA_CFG_SW_ECC_ERR_INSERT_EN);
		writel(0, slc->ub_uha[4] + UHA_CFG_DRAMC_ECCERROR_INJECT);
		writel(0, slc->ub_uha[4] + UHA_CFG_DB_ECCERROR_INJECT);
		break;
	default:
		slc_err("ECC trigger type out of range, type:%d\n", type);
		break;
	}
}

static u32 uha_read_1bit_ecc_cnt(struct xring_slc_device *slc)
{
	u32 reg_val;
	u32 cnt = 0;

	for (int slice_id = 0 ; slice_id < NR_SLC_SLICE; slice_id++) {
		reg_val = readl(slc->ub_uha[slice_id] + UHA_CFG_TAG_SINGLE_ERR_CNT);
		cnt += reg_val;
		slc_info("uha%d's 1bit ecc cnt: %u", slice_id, reg_val);
	}

	slc_info("total 1bit ecc cnt: %u", cnt);
	return cnt;
}

static void parse_tmem1(u32 reg_val)
{
	slc_info("tag-ecc: 0x%llx", GET_REG_BITS(reg_val, 31, 13));
	slc_info("tag-valid: %llu", GET_REG_BIT(reg_val, 12));
	slc_info("tag-dirty: %llu", GET_REG_BIT(reg_val, 11));
	slc_info("tag-rntnype: %llu", GET_REG_BIT(reg_val, 10));
	slc_info("tag-mhit: %llu", GET_REG_BIT(reg_val, 9));
	slc_info("tag-partid: %llu", GET_REG_BITS(reg_val, 8, 4));
	slc_info("tag-ns: %llu", GET_REG_BIT(reg_val, 3));
}

static int uha_dbg_work(
	struct xring_slc_device *slc,
	u32 dbg_chunk_sel,
	u32 dbg_way,
	u32 dbg_index)
{
	u32 reg_val;

	if (slc_read_batch(UHA_CFG_DBG_DONE, &reg_val) || reg_val != 1) {
		slc_err("dbg_done is not 1:0x%x", reg_val);
		return -EINVAL;
	}

	if (slc_read_batch(UHA_CFG_LP_DYN_EN, &reg_val) || reg_val != 0) {
		slc_err("lp_dyn_en is not 0:0x%x", reg_val);
		return -EINVAL;
	}

	if (slc_read_batch(UHA_CFG_LP_DMEM_WG_STATE, &reg_val) || reg_val != 0) {
		slc_err("lp_dmem_wg_state is not 0:0x%x", reg_val);
		return -EINVAL;
	}

	if (slc_read_batch(UHA_CFG_LP_TMEM_STATE, &reg_val) || reg_val != 0) {
		slc_err("lp_tmem_state is not 0:0x%x", reg_val);
		return -EINVAL;
	}

	slc_writel_atf(UHA_CFG_DBG_SEC_EN, 4, 1);

	slc_update_bits(GENMASK(4, 0), dbg_chunk_sel, UHA_CFG_DBG_CTL);
	slc_update_bits(GENMASK(9, 5), dbg_way, UHA_CFG_DBG_CTL);
	slc_update_bits(GENMASK(22, 10), dbg_index, UHA_CFG_DBG_CTL);

	writel(0x1, slc->ub_uha[4] + UHA_CFG_DBG_START_EN);

	if (slc_read_batch(UHA_CFG_DBG_ERR, &reg_val) || reg_val != 0) {
		slc_err("dbg_err is not 0");
		return -EINVAL;
	}

	if (slc_read_batch(UHA_CFG_DBG_GLOBAL_EN, &reg_val) || reg_val != 1) {
		slc_err("dbg_global_en is not 1");
		return -EINVAL;
	}

	return 0;
}

void uha_dbg_read(struct xring_slc_device *slc, u32 chunk, u32 way, u32 index)
{
	int i;
	u32 reg_val;

	if (uha_dbg_work(slc, chunk, way, index))
		return;

	slc_info("===== DBG DATA =====");

	for_each_uha_slice(i) { /* DRAMC low 4B */
		reg_val = readl(slc->ub_uha[i] + UHA_CFG_DBG_DMEM_DATA0);
		slc_info("uha%d's DBG_DMEM0: %x", i, reg_val);
	}

	for_each_uha_slice(i) { /* DRAMC high 4B */
		reg_val = readl(slc->ub_uha[i] + UHA_CFG_DBG_DMEM_DATA1);
		slc_info("uha%d's DBG_DMEM1: %x", i, reg_val);
	}

	for_each_uha_slice(i) {
		reg_val = readl(slc->ub_uha[i] + UHA_CFG_DBG_TMEM_DATA0);
		slc_info("uha%d's DBG_TMEM0: %x", i, reg_val);
	}

	for_each_uha_slice(i) {
		reg_val = readl(slc->ub_uha[i] + UHA_CFG_DBG_TMEM_DATA1);
		slc_info("uha%d's DBG_TMEM1: %d", i, reg_val);
		parse_tmem1(reg_val);
	}

	slc_info("===== end =====");
}

static void uha_dbg_get_flag(
	struct xring_slc_device *slc,
	u32 dbg_chunk_sel,
	u32 dbg_way,
	u32 dbg_index,
	u32 dbg_slice_id)
{
	u32 data;

	if (uha_dbg_work(slc, dbg_chunk_sel, dbg_way, dbg_index))
		return;

	data = readl(slc->ub_uha[dbg_slice_id] + UHA_CFG_DBG_TMEM_DATA1);

	parse_tmem1(data);
}

static u64 uha_dbg_get_tag(
	struct xring_slc_device *slc,
	u32 dbg_chunk_sel,
	u32 dbg_way,
	u32 dbg_index,
	u32 dbg_slice_id)
{
	if (uha_dbg_work(slc, dbg_chunk_sel, dbg_way, dbg_index))
		return 0;

	u64 low_32 = readl(slc->ub_uha[dbg_slice_id] + UHA_CFG_DBG_TMEM_DATA0);
	u64 high_32 = readl(slc->ub_uha[dbg_slice_id] + UHA_CFG_DBG_TMEM_DATA1);
	u64 tag = (high_32 << 32) | low_32;

	return tag;
}

static u64 uha_dbg_get_dmem(
	struct xring_slc_device *slc,
	u32 dbg_chunk_sel,
	u32 dbg_way,
	u32 dbg_index,
	u32 dbg_slice_id)
{
	if (uha_dbg_work(slc, dbg_chunk_sel, dbg_way, dbg_index))
		return 0;

	u32 data_low = readl(slc->ub_uha[dbg_slice_id] + UHA_CFG_DBG_DMEM_DATA0);
	u64 data_high = readl(slc->ub_uha[dbg_slice_id] + UHA_CFG_DBG_DMEM_DATA1);

	return (data_high << 32) | data_low;
}

#define ABN_ERR_BIT                (16)

#define ERR_NONE                   0x00 // 00000: no err
#define ERR_OVERPKG                0x01 // 00001: overpkg err
#define ERR_BUS                    0x02 // 00010: bus err
#define ERR_TIMEOUT                0x03 // 00011: timeout err
#define ERR_TAG_SINGLE_ECC         0x04 // 00100: tag single ecc err
#define ERR_TAG_DOUBLE_ECC         0x05 // 00101: tag double ecc err
#define ERR_DMEM_SINGLE_ECC        0x06 // 00110: dmem single ecc err
#define ERR_DMEM_DOUBLE_ECC        0x07 // 00111: dmem double ecc err
#define ERR_DBMEM_SINGLE_ECC       0x08 // 01000: dbmem single ecc err
#define ERR_DBMEM_DOUBLE_ECC       0x09 // 01001: dbmem double ecc err
#define ERR_NON_DSU_HIT            0x0A // 01010: icfg_partid_acpu_access_ena=0, Non-DSU Req Hit DSU cacheline
#define ERR_DSU_WRITEEVICT_HIT     0x0B // 01011: DSU WriteEvit* Req Hit icfg_partid_acpu_access_ena=0 cacheline
#define ERR_DSU_READ_HIT           0x0C // 01100: DSU read type cmd Hit icfg_partid_acpu_access_ena=0 cacheline
#define ERR_DSU_WRITE_HIT          0x0D // 01101: DSU write type cmd Hit icfg_partid_acpu_access_ena=0 cacheline
#define ERR_DSU_WRITEEVICT_HIT_2   0x0E // 01110: DSU WriteEvit* Req Hit icfg_partid_acpu_access_ena=1 cacheline
#define ERR_PARTID_CROSS_ACCESS    0x0F // 01111: partid-x hit other partid's cacheline
#define ERR_NS_DIFF                0x10 // 10000: the same address but ns difference

#define CFGMO_ERR_NONE             0x00 // 0000: no err
#define CFGMO_ERR_NORMAL_CMD       0x01 // 0001: normal cmd
#define CFGMO_ERR_SYNC_CMD         0x10 // 0010: sync cmd
#define CFGMO_ERR_CFG_CMD          0x11 // 0011: cfg cmd

#define LP_ERR_NONE                0x00 // 0000000: no err
#define LP_ERR_1                   0x01 // 0000001: Error when software initiates a new static low-power mode transition to LP while the previous transition is incomplete.
#define LP_ERR_2                   0x02 // 0000010: Error when software requests static entry into ds/ls mode for a waygroup already in sd state (LP controls MEM power).
#define LP_ERR_3                   0x04 // 0000100: Error when software requests static entry into ls mode for a waygroup already in ds state (LP controls MEM power).
#define LP_ERR_4                   0x08 // 0001000: Error when software initiates a new static low-power mode transition to LP while uha receives the cpufastwakeup request.
#define LP_ERR_5                   0x10 // 0010000: Error When the low-power control of memory is controlled by PCTRL, the software initiates a static low-power transition to LP.
#define LP_ERR_6                   0x20 // 0100000: Error when The software notifies the LP that UHA is about to enter the retention scenario. The LP detects that WG0 of DMem has not entered DS WY1~2 of DMem has entered SD and TMEM has not entered DS.
#define LP_ERR_7                   0x40 // 1000000: Error when the low-power control of the memory is controlled by the PCTR, if ICQ/PCQ/DRAMC sends a wake-up request to the LP at this time.

#define DBG_ERR_COMP 0x01
#define DBG_ERR_SD 0x02

#define QUE_ERR_NONE 0x00
#define QUE_ERR_PARTID 0x01
#define QUE_ERR_SLICEID 0x02

enum clr_type {
	BY_ID,
	BY_ERR_BIT,
	BY_ZERO_BIT,
};

struct err_info {
	u32 err_type;
	u32 err_bitmask;
	char *err_str;
};

struct irq_info {
	u32 type;
	u32 bitmask;
	u32 sec_offset;
};

struct err_irq_info {
	u32 err_type;
	u32 sta_offs;
	u32 sta_mask;
	u32 state_max;
	u32 state_type;
	u32 clr_offs;
	u32 clr_type;
	u32 bitmask;
	struct err_info *err_info;
	u32 err_info_sz;
	char *err_str;
};

struct irq_type_info {
	char *name;
	u32 type;
	u32 sta_offs;
	u32 clr_offs;
};

struct detail_info {
	char *name;
	u32 reg;
};

struct err_detail_info {
	u32 err_type;
	u32 detail_info_sz;
	struct detail_info *detail_info;
	char *err_str;
};

struct err_info dbg_err_info[] = {
	{DBG_ERR_COMP, DBG_ERR_COMP, "last dbg not complete"},
	{DBG_ERR_SD, DBG_ERR_SD, "not dynamic close ls/ds or dbg opration when in lowpower state"},
};

struct err_info lp_err_info[] = {
	{LP_ERR_NONE, 0x7f, "No error"},
	{LP_ERR_1, LP_ERR_1, "Error when software initiates a new static low-power mode transition to LP while the previous transition is incomplete."},
	{LP_ERR_2, LP_ERR_2, "Error when software requests static entry into ds/ls mode for a waygroup already in sd state (LP controls MEM power)."},
	{LP_ERR_3, LP_ERR_3, "Error when software requests static entry into ls mode for a waygroup already in ds state (LP controls MEM power)."},
	{LP_ERR_4, LP_ERR_4, "Error when software initiates a new static low-power mode transition to LP while uha receives the cpufastwakeup request."},
	{LP_ERR_5, LP_ERR_5, "Error When the low-power control of memory is controlled by PCTRL, the software initiates a static low-power transition to LP."},
	{LP_ERR_6, LP_ERR_6, "Error when The software notifies the LP that UHA is about to enter the retention scenario. The LP detects that WG0 of DMem has not entered DS WY1~2 of DMem has entered SD and TMEM has not entered DS."},
	{LP_ERR_7, LP_ERR_7, "Error when the low-power control of the memory is controlled by the PCTR, if ICQ/PCQ/DRAMC sends a wake-up request to the LP at this time."},
};

struct err_info abnormal_err_info[] = {
	{ERR_NONE, 0x1f, "No error"},
	{ERR_OVERPKG, 0x1f, "Overpackage error"},
	{ERR_BUS, 0x1f, "Bus error"},
	{ERR_TIMEOUT, 0x1f, "Timeout error"},
	{ERR_TAG_SINGLE_ECC, 0x1f, "Tag single ECC error"},
	{ERR_TAG_DOUBLE_ECC, 0x1f, "Tag double ECC error"},
	{ERR_DMEM_SINGLE_ECC, 0x1f, "Dmem single ECC error"},
	{ERR_DMEM_DOUBLE_ECC, 0x1f, "Dmem double ECC error"},
	{ERR_DBMEM_SINGLE_ECC, 0x1f, "Dbmem single ECC error"},
	{ERR_DBMEM_DOUBLE_ECC, 0x1f, "Dbmem double ECC error"},
	{ERR_NON_DSU_HIT, 0x1f, "Non-DSU request hit DSU cacheline icfg_partid_acpu_access_ena=0"},
	{ERR_DSU_WRITEEVICT_HIT, 0x1f, "DSU WriteEvict request hit icfg_partid_acpu_access_ena=0"},
	{ERR_DSU_READ_HIT, 0x1f, "DSU read command hit icfg_partid_acpu_access_ena=0"},
	{ERR_DSU_WRITE_HIT, 0x1f, "DSU write command hit icfg_partid_acpu_access_ena=0"},
	{ERR_DSU_WRITEEVICT_HIT_2, 0x1f, "DSU WriteEvict request hit icfg_partid_acpu_access_ena=1"},
	{ERR_PARTID_CROSS_ACCESS, 0x1f, "PARTID cross-access: hit other PARTID's cacheline"},
	{ERR_NS_DIFF, 0x1f, "Same address with NS difference"},
};

struct err_info cfgcmo_err_info[] = {
	{CFGMO_ERR_NONE, 0x3, "No error"},
	{CFGMO_ERR_NORMAL_CMD, CFGMO_ERR_NORMAL_CMD, "Normal command fail"},
	{CFGMO_ERR_SYNC_CMD, CFGMO_ERR_SYNC_CMD, "Sync command fail"},
	{CFGMO_ERR_CFG_CMD, CFGMO_ERR_CFG_CMD, "Config command same cmoid again after sync cmd "},
};

struct err_info que_err_info[] = {
	{QUE_ERR_NONE, 0x3, "No error"},
	{QUE_ERR_PARTID, QUE_ERR_PARTID, "Partid exceeded 23"},
	{QUE_ERR_SLICEID, QUE_ERR_SLICEID, "Sliceid does not match the cup request."},
};

struct err_irq_info err_irq_info[] = {
	{
		.err_type = UHA_CFGCMO_ERR_INTR,
		.bitmask = 0xFFFF,
		.sta_offs = UHA_CFG_CFGCMO_STATE0,
		.sta_mask = 0xff,
		.clr_offs = UHA_CFG_CFGCMO_INTR_CLR,
		.clr_type = BY_ID,
		.err_info = cfgcmo_err_info,
		.err_info_sz = ARRAY_SIZE(cfgcmo_err_info),
		.err_str = "cfgmo error"
	}, {
		.err_type = UHA_ABNORMAL_ERR_INTR,
		.bitmask = BIT(16),
		.sta_offs = UHA_CFG_UHA_ABNRMAL_REQ_TYPE,
		.sta_mask = UHA_CFG_UHA_ABNRMAL_REQ_TYPE_UHA_ABNRML_REQ_TYPE_MASK,
		.clr_offs = UHA_CFG_UHA_ABNRMAL_INFO_CLR,
		.clr_type = BY_ZERO_BIT,
		.err_info = abnormal_err_info,
		.err_info_sz = ARRAY_SIZE(abnormal_err_info),
		.err_str = "abnormal error"
	}, {
		.err_type = UHA_LP_ERR_INTR,
		.bitmask = BIT(17),
		.sta_offs = UHA_CFG_LP_ERR_STATUS,
		.sta_mask = UHA_CFG_LP_ERR_STATUS_LP_ERR_MASK,
		.clr_offs = UHA_CFG_LP_ERR_CLR,
		.clr_type = BY_ERR_BIT,
		.err_info = lp_err_info,
		.err_info_sz = ARRAY_SIZE(lp_err_info),
		.err_str = "lp error"
	}, {
		.err_type = UHA_DBG_ERR_INTR,
		.bitmask = BIT(18),
		.sta_offs = UHA_CFG_DBG_ERR,
		.sta_mask = UHA_CFG_DBG_ERR_DBG_COMP_ERR_MASK,
		.clr_offs = UHA_CFG_DBG_ERR_CLR,
		.clr_type = BY_ZERO_BIT,
		.err_info = dbg_err_info,
		.err_info_sz = ARRAY_SIZE(dbg_err_info),
		.err_str = "dbg error"
	}, {
		.err_type = UHA_QUE_ERR_INTR,
		.bitmask = BIT(19),
		.sta_offs = UHA_CFG_ICQ_RCV_STATE,
		.sta_mask = UHA_CFG_ICQ_RCV_STATE_ICQ_IRQ_ERR_INFO_MASK,
		.clr_offs = UHA_CFG_ICQ_RCV_ADDR_CLR,
		.clr_type = BY_ZERO_BIT,
		.err_info = que_err_info,
		.err_info_sz = ARRAY_SIZE(que_err_info),
		.err_str = "queue error"
	}
};

struct irq_type_info irq_type_info[] = {
	{
		.type = UHA_FUNC_IRQ,
		.name = "uha_func_irq",
		.sta_offs = UHA_CFG_UHA_FUNC_IRQ_INT_STATUS,
		.clr_offs = UHA_CFG_UHA_FUNC_IRQ_INT_RAW,
	}, {
		.type = UHA_ERR_IRQ,
		.name = "uha_err_irq",
		.sta_offs = UHA_CFG_UHA_ERR_IRQ_INT_STATUS,
		.clr_offs = UHA_CFG_UHA_ERR_IRQ_INT_RAW,
	}, {
		.type = UHA_CFGCMO_ERR_INTR_IRQ,
		.name = "uha_cfgcmo_state",
		.sta_offs = UHA_CFG_CFGCMO_STATE0,
		.clr_offs = UHA_CFG_CFGCMO_INTR_CLR,
	}
};

#define ICQ_RTY_OSD_CNT_REG UHA_CFG_ICQ_RTY_TRSNSCLASS0_OSD_CNT

struct detail_info abnormal_detail_info[] = {
	{"req_state", UHA_CFG_UHA_ABNRMAL_REQ_STATE},
	{"req_memattr", UHA_CFG_UHA_ABNRMAL_REQ_MEMATTR},
	{"req_ns", UHA_CFG_UHA_ABNRMAL_REQ_NS},
	{"req_addr_l", UHA_CFG_UHA_ABNRMAL_REQ_ADDR_L},
	{"req_addr_h", UHA_CFG_UHA_ABNRMAL_REQ_ADDR_H},
	{"req_opcode", UHA_CFG_UHA_ABNRMAL_REQ_OPCODE},
	{"req_tsize", UHA_CFG_UHA_ABNRMAL_REQ_TSIZE},
	{"req_srcid", UHA_CFG_UHA_ABNRMAL_REQ_SRCID},
	{"req_tgtid", UHA_CFG_UHA_ABNRMAL_REQ_TGTID},
	{"req_rsvdc0", UHA_CFG_UHA_ABNRMAL_REQ_RSVDC0},
	{"req_rsvdc1", UHA_CFG_UHA_ABNRMAL_REQ_RSVDC1},
	{"req_rsvdc2", UHA_CFG_UHA_ABNRMAL_REQ_RSVDC2},
	{"req_rsvdc3", UHA_CFG_UHA_ABNRMAL_REQ_RSVDC3},
	{"req_rsvdc4", UHA_CFG_UHA_ABNRMAL_REQ_RSVDC4},
	{"req_rsvdc5", UHA_CFG_UHA_ABNRMAL_REQ_RSVDC5},
	{"req_rsvdc6", UHA_CFG_UHA_ABNRMAL_REQ_RSVDC6},
	{"req_rsvdc7", UHA_CFG_UHA_ABNRMAL_REQ_RSVDC7},
	{"req_excl", UHA_CFG_UHA_ABNRMAL_REQ_EXCL},
	{"req_qos", UHA_CFG_UHA_ABNRMAL_REQ_QOS},
	{"req_lpid", UHA_CFG_UHA_ABNRMAL_REQ_LPID},
	{"req_snpattr or dodwt", UHA_CFG_UHA_ABNRMAL_REQ_DODWT_OR_SNPATTR},
	{"req_burst", UHA_CFG_UHA_ABNRMAL_REQ_BURST},
	{"req_pbha", UHA_CFG_UHA_ABNRMAL_REQ_PBHA},
	{"req_mpam", UHA_CFG_UHA_ABNRMAL_REQ_MPAM},
	{"resp_err", UHA_CFG_UHA_ABNRMAL_RESPERR},
	{"icq_buf_state", UHA_CFG_ICQ_BUF_STATE},
	{"icq_buf_busy", UHA_CFG_ICQ_BUF_BUSY},
	{"icq_buf_cnt", UHA_CFG_ICQ_BUF_CNT},
	{"icq_rty_tc_osd_cnt", ICQ_RTY_OSD_CNT_REG},
	{"way", UHA_CFG_UHA_ABNRMAL_WAY},
	{"set_index", UHA_CFG_UHA_ABNRMAL_SET_INDEX},
	{"dbmem_addr", UHA_CFG_UHA_ABNRMAL_MEM_ADDR},
};

struct detail_info que_detail_info[] = {
	{"cubinfo status", UHA_CFG_ICQ_RCV_STATUS},
	{"cubinfo memattrs", UHA_CFG_ICQ_RCV_MEMATTR},
	{"cubinfo ns", UHA_CFG_ICQ_RCV_NS},
	{"cubinfo addr_l", UHA_CFG_ICQ_RCV_ADDR0},
	{"cubinfo addr_h", UHA_CFG_ICQ_RCV_ADDR1},
	{"cubinfo opcode", UHA_CFG_ICQ_RCV_OPCODE},
	{"cubinfo tsize", UHA_CFG_ICQ_RCV_TSIZE},
	{"cubinfo srcid", UHA_CFG_ICQ_RCV_SRCID},
	{"cubinfo tgtid", UHA_CFG_ICQ_RCV_TGTID},
	{"cubinfo rsvdc", UHA_CFG_ICQ_RCV_RSVDC},
	{"cubinfo excl", UHA_CFG_ICQ_RCV_EXCL},
	{"cubinfo partid", UHA_CFG_ICQ_RCV_PARTID},
};

struct detail_info dbg_detail_info[] = {
	{"dbgerr done", UHA_CFG_DBG_DONE},
};

struct detail_info lp_detail_info[] = {
	{"static done", UHA_CFG_LP_STA_DONE},
	{"dmem state", UHA_CFG_LP_DMEM_WG_STATE},
	{"tagmem state", UHA_CFG_LP_TMEM_STATE},
};

struct err_detail_info err_detail_info[] = {
	{
		.err_type = UHA_ABNORMAL_ERR_INTR,
		.detail_info_sz = ARRAY_SIZE(abnormal_detail_info),
		.detail_info = abnormal_detail_info,
		.err_str = "abnormal_detail_info",
	},
	{
		.err_type = UHA_QUE_ERR_INTR,
		.detail_info_sz = ARRAY_SIZE(que_detail_info),
		.detail_info = que_detail_info,
		.err_str = "que_detail_info",
	},
	{
		.err_type = UHA_DBG_ERR_INTR,
		.detail_info_sz = ARRAY_SIZE(dbg_detail_info),
		.detail_info = dbg_detail_info,
		.err_str = "dbg_detail_info",
	},
	{
		.err_type = UHA_LP_ERR_INTR,
		.detail_info_sz = ARRAY_SIZE(lp_detail_info),
		.detail_info = lp_detail_info,
		.err_str = "lp_detail_info",
	},
};

static u32 uha_get_irq_status(struct xring_slc_device *slc, enum irq_type type, u32 slice, u32 offset)
{
	u32 val;

	val = readl(slc->ub_uha[slice] + irq_type_info[type].sta_offs + offset);
	slc_debug("slice[%d] %s:0x%x 0x%08x\n", slice, irq_type_info[type].name, irq_type_info[type].sta_offs + offset, val);
	return val;
}

static void uha_clear_irq_raw(struct xring_slc_device *slc, enum irq_type type, u32 slice, u32 bit)
{
	writel(BIT_MASK(bit), slc->ub_uha[slice] + irq_type_info[type].clr_offs);
}

static void uha_dump_detail_info(struct xring_slc_device *slc, u32 slice, struct detail_info detail_info[], u32 start, u32 end)
{
	u32 i, val;
	char *buf;
	size_t size = PAGE_SIZE * 2;
	ssize_t sz = 0;

	buf = kzalloc(size, GFP_KERNEL);
	if (!buf)
		return;

	sz += scnprintf(buf + sz, size - sz, "slice[%d]", slice);

	for (i = 0; i < end; i++) {
		if (i < start)
			continue;
		if (detail_info[i].reg == ICQ_RTY_OSD_CNT_REG) {
			sz += scnprintf(buf + sz, size - sz, " %s[0-%d]:", detail_info[i].name, NR_TRANSCLASS - 1);
			for (int tc = 0; tc < NR_TRANSCLASS; tc++) {
				val = readl(slc->ub_uha[slice] + UHA_CFG_ICQ_RTY_TRSNSCLASSx_OSD_CNT(tc));
				sz += scnprintf(buf + sz, size - sz, "0x%x,", val);
			}
		} else {
			val = readl(slc->ub_uha[slice] + detail_info[i].reg);
			sz += scnprintf(buf + sz, size - sz, " %s: 0x%x,", detail_info[i].name, val);
		}
	}
	slc_info("%s\n", buf);
	kfree(buf);
}

static int slc_check_ecc_info(struct err_irq_info err_irq_info, u32 val)
{
	int ret = 0;

	/* check for single/double ECC */
	if (err_irq_info.err_type == UHA_ABNORMAL_ERR_INTR) {
		if ((val == ERR_TAG_SINGLE_ECC) || (val == ERR_DMEM_SINGLE_ECC) || (val == ERR_DBMEM_SINGLE_ECC))
			ret = 1;
		else if ((val == ERR_TIMEOUT) || (val == ERR_TAG_DOUBLE_ECC) || (val == ERR_DMEM_DOUBLE_ECC) || (val == ERR_DBMEM_DOUBLE_ECC))
			ret = 2;
	}

	return ret;
}

static void slc_dump_err_detail_info(struct xring_slc_device *slc, u32 slice, u32 val, u32 err_type)
{
	u32 start;

	/* dump err detail info */
	for (int k = 0; k < ARRAY_SIZE(err_detail_info); k++)
		if (err_type == err_detail_info[k].err_type) {
			start = 0;
			if ((strcmp(err_detail_info[k].err_str, err_detail_info[0].err_str) == 0) && (val >= ERR_TAG_SINGLE_ECC) &&
			    (val <= ERR_DBMEM_DOUBLE_ECC))
				start = err_detail_info[k].detail_info_sz - 3;

			uha_dump_detail_info(slc, slice, err_detail_info[k].detail_info, start, err_detail_info[k].detail_info_sz);
		}

	/* dump PCQ and INARB state for abnormal error */
	if (err_type == UHA_ABNORMAL_ERR_INTR) {
		u32 pcq_busy_entry0, pcq_busy_entry1;
		u32 entry_id, pcq_fsm_state, pcq_state0;
		u64 busy_bitmap;
		char *buf;
		size_t size = PAGE_SIZE;
		ssize_t sz = 0;

		pcq_busy_entry0 = readl(slc->ub_uha[slice] + UHA_CFG_PCQ_BUSY_ENTRY0);
		pcq_busy_entry1 = readl(slc->ub_uha[slice] + UHA_CFG_PCQ_BUSY_ENTRY1);
		busy_bitmap = ((u64)pcq_busy_entry1 << 32) | pcq_busy_entry0;

		buf = kzalloc(size, GFP_KERNEL);
		if (buf) {
			sz += scnprintf(buf + sz, size - sz, "slice[%d] PCQ busy:0x%llx", slice, busy_bitmap);
			for (entry_id = 0; entry_id < 64; entry_id++) {
				if (!(busy_bitmap & (1ULL << entry_id)))
					continue;
				writel(entry_id & UHA_CFG_PCQ_ENTRY_ENTRY_ID_PCQ_ENTRY_ID_MASK,
				       slc->ub_uha[slice] + UHA_CFG_PCQ_ENTRY_ENTRY_ID);
				pcq_fsm_state = readl(slc->ub_uha[slice] + UHA_CFG_PCQ_FSM_STATE);
				pcq_state0 = readl(slc->ub_uha[slice] + UHA_CFG_PCQ_STATE0);
				sz += scnprintf(buf + sz, size - sz, " [%u]:%x,%x",
						entry_id, pcq_fsm_state, pcq_state0);
			}
			slc_info("%s\n", buf);
			kfree(buf);
		}

		writel(1, slc->ub_uha[slice] + UHA_CFG_TP_DFX_INARB_SEL);
		slc_info("slice[%d] TP_DFX_INARB_INFO:0x%x\n",
			 slice, readl(slc->ub_uha[slice] + UHA_CFG_TP_DFX_INARB_INFO));
	}
}

static int uha_dump_err_irq_info(struct xring_slc_device *slc, u32 slice, u32 bit)
{
	u32 i, j;
	u32 val;
	u32 offset;
	u32 status;
	int ret = 0;

	for (i = 0; i < ARRAY_SIZE(err_irq_info); i++) {
		if (err_irq_info[i].bitmask & BIT(bit)) {
			if (!err_irq_info[i].err_info)
				continue;
			if (err_irq_info[i].err_type == UHA_CFGCMO_ERR_INTR) {
				offset = 0x4 * (bit / 4);
				status = readl(slc->ub_uha[slice] + err_irq_info[i].sta_offs + offset);
				val = (status >> (bit % 4)) & err_irq_info[i].sta_mask;
				val = GET_REG_BITS(val, 4, 3);
			} else {
				offset = 0;
				status = readl(slc->ub_uha[slice] + err_irq_info[i].sta_offs + offset);
				val = status & err_irq_info[i].sta_mask;
			}
			for (j = 0; j < err_irq_info[i].err_info_sz; j++) {
				if ((val & err_irq_info[i].err_info[j].err_bitmask) == err_irq_info[i].err_info[j].err_type) {
					u32 clr = 0;

					/* dump err info */
					slc_info("slice[%d] id[%d] val:0x%0x: %s\n", slice, bit, val, err_irq_info[i].err_info[j].err_str);

					/* dump err detail info */
					slc_dump_err_detail_info(slc, slice, val, err_irq_info[i].err_type);

					/* check for single/double ECC */
					ret = slc_check_ecc_info(err_irq_info[i], val);

					/* clear irq */
					if (err_irq_info[i].clr_type == BY_ID)
						clr = BIT_MASK(bit);
					else if (err_irq_info[i].clr_type == BY_ZERO_BIT)
						clr = BIT_MASK(0);
					else if (err_irq_info[i].clr_type == BY_ERR_BIT)
						clr = BIT_MASK(j);
					writel(clr, slc->ub_uha[slice] + err_irq_info[i].clr_offs);
				}
			}
		}
	}

	return ret;
}

static void uha_dump_abnormal_err_register(struct xring_slc_device *slc)
{
	u32 val;
	u32 slice;

	for (slice = 0; slice < NR_SLC_SLICE; slice++) {
		val = readl(slc->ub_uha[slice] + irq_type_info[UHA_ERR_IRQ].sta_offs);
		slc_info("slice[%d] %s status: 0x%0x\n", slice, irq_type_info[UHA_ERR_IRQ].name, val);
		mdr_ip_mntn_slc_save_reg(slice * 2 * 4, val);

		val = readl(slc->ub_uha[slice] + err_irq_info[UHA_ABNORMAL_ERR_INTR].sta_offs);
		slc_info("slice[%d] %s state: 0x%0x\n", slice, err_irq_info[UHA_ABNORMAL_ERR_INTR].err_str, val);
		mdr_ip_mntn_slc_save_reg(slice * 2 * 4 + 4, val);
	}
}

static void uha_dump_all_err_register(struct xring_slc_device *slc, bool is_detail)
{
	u32 i;
	u32 val;
	u32 slice;
	size_t size = PAGE_SIZE;
	ssize_t sz = 0;
	char *buf = kzalloc(size, GFP_KERNEL);

	if (!buf)
		return;

	for (slice = 0; slice < NR_SLC_SLICE; slice++) {
		for (i = 0; i < ARRAY_SIZE(irq_type_info); i++) {
			val = readl(slc->ub_uha[slice] + irq_type_info[i].sta_offs);
			sz += scnprintf(buf + sz, size - sz, "slice[%d] %s status: 0x%0x\n", slice, irq_type_info[i].name, val);
		}
		for (i = 0; i < ARRAY_SIZE(err_irq_info); i++) {
			val = readl(slc->ub_uha[slice] + err_irq_info[i].sta_offs);
			sz += scnprintf(buf + sz, size - sz, "slice[%d] %s state: 0x%0x\n", slice, err_irq_info[i].err_str, val);
		}

		// dump err detail info
		if (is_detail)
			for (i = 0; i < ARRAY_SIZE(err_detail_info); i++)
				uha_dump_detail_info(slc, slice, err_detail_info[i].detail_info, 0, err_detail_info[i].detail_info_sz);
	}

	slc_info("%s\n", buf);
	kfree(buf);
}

int slc_hw_ops_register(struct xring_slc_device *slc)
{
	slc->hw_ops = (struct slc_hw_ops) {
		.vwdb_enable = uha_vwdb_cmo,
		.cpu_fastwakeup = uha_fastwakeup,
		.get_quota_cnt = uha_get_partid_quota_cnt,
		.set_quota_wmarks = uha_set_partid_quota_wmarks,
		.send_cmo_data = uha_send_ns_cfgcmo,
		.partid_config = uha_partid_hw_config,
		.read_counter = uha_read_counter,
		.power_up = uha_power_up,
		.power_down = uha_power_down,
		.dynamic_bypass = uha_dynamic_bypass,
		.dynamic_enable = uha_dynamic_enable,
		.get_irq_status = uha_get_irq_status,
		.clear_irq_raw = uha_clear_irq_raw,
		.dump_err_irq_info = uha_dump_err_irq_info,
		.dump_all_err_register = uha_dump_all_err_register,
		.dump_abnormal_err_register = uha_dump_abnormal_err_register,
		.dbg_get_flag = uha_dbg_get_flag,
		.dbg_get_tag = uha_dbg_get_tag,
		.dbg_get_dmem = uha_dbg_get_dmem,
		.secure_cfg_handle = uha_secure_cfg_handle,
		.lp_dynamic_control = uha_lp_hw_dynamic_control,
		.dbg_read = uha_dbg_read,
		.read_1bit_ecc_cnt = uha_read_1bit_ecc_cnt,
		.ecc_trigger = uha_ecc_trigger,
		.config_addr_hash_mode = uha_config_addr_hash_mode,
		.get_uha_pg_status = uha_sec_get_pg_status,
		.sync_data2ddr = uha_sync_data2ddr,
		.alloc_way_bitmap = {
			.set_val = uha_set_partid_alloc_way_bitmap,
		},
		.lookup_way_bitmap = {
			.set_val = uha_set_partid_lookup_way_bitmap,
		},
		.priority = {
			.get_val = uha_get_priority,
			.set_val = uha_set_priority,
		},
		.sticky = {
			.set_val = uha_set_partid_sticky,
		},
		.same_partid_replace = {
			.set_val = uha_set_same_partid_replace,
		},
		.replace_policy = {
			.get_val = uha_get_partid_replace_policy,
			.set_val = uha_set_partid_replace_policy,
		},
		.read_alloc_mode = {
			.get_val = uha_get_partid_read_alloc_mode,
			.set_val = uha_set_partid_read_alloc_mode,
		},
		.write_alloc_mode = {
			.get_val = uha_get_partid_write_alloc_mode,
			.set_val = uha_set_partid_write_alloc_mode,
		},
		.gpu_overwrite = {
			.get_val = uha_get_partid_gpu_overwrite,
			.set_val = uha_set_partid_gpu_overwrite,
		},
		.quota_wmarks = {
			.get_val = uha_get_partid_quota_wmarks,
		},
	};

	return 0;
}
