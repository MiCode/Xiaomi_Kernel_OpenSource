// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/panic_notifier.h>
#include <linux/slab.h>
#include <linux/bitops.h>
#include <linux/delay.h>
#include <linux/version.h>

/* platform include */

/* public include */
#include "soc/xring/xr_huf.h"

/* internel include */
#include "ub.h"
#include "ub_exception.h"

enum usa_sc {
	USA_SC_0 = 0,
	USA_SC_1 = 1,
	USA_SC_MAX
};

static DEFINE_SPINLOCK(huf_bus_ops_lock);

static struct ub_device *g_ub_dev;
static const char * const g_ub_ns_name[] = {
	"Security",
	"Nonsecurity",
};

struct ub_reg_bit_mapping {
	u32 start;
	u32 count;
};

static const struct ub_reg_bit_mapping g_ub_reg_bitmap[UB_BUS_NUM] = {
	{0, 8},		//cpu_cub
	{8, 1},		//syscub
	{9, 2},		//sysmem01_ub
	{11, 2},	//sysmem23_ub
	{13, 6},	//dpu_cub
	{19, 3},	//m1_cub
	{22, 4},	//m2_cub
	{26, 9},	//npu_ub
	{35, 9},	//gpu_cub
};

static void set_ub(struct ub_device *ub_dev)
{
	g_ub_dev = ub_dev;
}

static struct ub_device *get_ub(void)
{
	return g_ub_dev;
}

int huf_bus_register_ops(u8 bus_num, const struct huf_bus_ops *ops)
{
	struct ub_device *huf_dev = get_ub();
	unsigned long lock_flag;

	if (!ops) {
		pr_err("[xr_dfx][huf]: invalid ops\n");
		return -EINVAL;
	}

	if (!huf_dev) {
		pr_err("[xr_dfx][huf]: invalid huf_dev\n");
		return -EINVAL;
	}

	if (bus_num >= HUF_NUM_MAX) {
		pr_err("[xr_dfx][huf]: invalid bus_num %d\n", bus_num);
		return -EINVAL;
	}

	spin_lock_irqsave(&huf_bus_ops_lock, lock_flag);
	if (huf_dev->huf_bus_ops_info[bus_num]) {
		spin_unlock_irqrestore(&huf_bus_ops_lock, lock_flag);
		pr_err("[xr_dfx][huf]: bus %d already registered\n", bus_num);
		return -EEXIST;
	}

	huf_dev->huf_bus_ops_info[bus_num] = ops;
	spin_unlock_irqrestore(&huf_bus_ops_lock, lock_flag);

	pr_err("[xr_dfx][huf]: bus %d registered success\n", bus_num);

	return 0;
}
EXPORT_SYMBOL(huf_bus_register_ops);

void huf_bus_unregister_ops(u8 bus_num)
{
	struct ub_device *huf_dev = get_ub();
	unsigned long lock_flag;

	if (!huf_dev) {
		pr_err("[xr_dfx][huf]: invalid huf_dev\n");
		return;
	}

	if (bus_num >= HUF_NUM_MAX) {
		pr_err("[xr_dfx][huf]: invalid bus_num %d\n", bus_num);
		return;
	}

	spin_lock_irqsave(&huf_bus_ops_lock, lock_flag);
	huf_dev->huf_bus_ops_info[bus_num] = NULL;
	spin_unlock_irqrestore(&huf_bus_ops_lock, lock_flag);

	pr_err("[xr_dfx][huf]: bus %d unregistered success\n", bus_num);
}
EXPORT_SYMBOL(huf_bus_unregister_ops);

static int error_mask_dt_parse(struct device_node *np, struct ub_device *ub_dev)
{
	int ret;

	ret = of_property_read_u64_array(np, "error-mask", ub_dev->bus_err_mask, NUM_BUS_ERR);
	if (ret) {
		dev_err(ub_dev->dev, "Failed to get error-mask\n");
		return ret;
	}

	pr_info("paxc_mask = 0x%llx, usa_mask = 0x%llx, aa_mask = 0x%llx\n",
			ub_dev->bus_err_mask[BUS_ERR_PAXC], ub_dev->bus_err_mask[BUS_ERR_USA], ub_dev->bus_err_mask[BUS_ERR_AA]);

	return 0;
}

static int ub_dt_parse(struct device_node *np, struct ub_device *ub_dev)
{
	int ret;
	int count;

	/* obtain the maximum number of interrupts*/
	ret = of_property_read_u32(np, "bus-num", &ub_dev->bus_num);
	if (ret) {
		dev_err(ub_dev->dev, "Failed to get bus-num.\n");
		return ret;
	}

	/*
	 * Each bus in UB needs to read multiple registers to obtain the maximum value of the UB
	 * register.
	 *
	 */
	ret = of_property_read_u32(np, "bus-reg-num", &ub_dev->bus_reg_num);
	if (ret) {
		dev_err(ub_dev->dev, "Failed to get bus-reg-num.\n");
		return ret;
	}

	count = of_property_count_u32_elems(np, "paxc-reg-addr");
	if (count < 0 || count > UB_PAXC_NUM_MAX) {
		dev_err(ub_dev->dev, "Wrong paxc reg addr found: %d\n", count);
		return count;
	}

	ret = of_property_read_u32_array(np, "paxc-reg-addr", ub_dev->paxc_addr, count);
	if (ret) {
		dev_err(ub_dev->dev, "Failed to get paxc-reg-addr.\n");
		return ret;
	}

	count = of_property_count_u32_elems(np, "usa_reg_addr");
	if (count < 0 || count > USA_NUM_MAX) {
		dev_err(ub_dev->dev, "Wrong usa reg addr found: %d\n", count);
		return count;
	}

	ret = of_property_read_u32_array(np, "usa_reg_addr", ub_dev->usa_reg, count);
	if (ret) {
		dev_err(ub_dev->dev, "Failed to get usa-reg-addr.\n");
		return ret;
	}

	count = of_property_count_u32_elems(np, "aa-reg-addr");
	if (count < 0 || count > AA_NUM_MAX) {
		dev_err(ub_dev->dev, "Wrong aa reg addr found: %d\n", count);
		return count;
	}

	ret = of_property_read_u32_array(np, "aa-reg-addr", ub_dev->aa_reg, count);
	if (ret) {
		dev_err(ub_dev->dev, "Failed to get aa-reg-addr.\n");
		return ret;
	}

	ret = of_property_read_u32(np, "usa-tmo-mask", &ub_dev->usa_tmo_mask);
	if (ret) {
		dev_err(ub_dev->dev, "Failed to get usa-tmo-mask.\n");
		return ret;
	}

	ret = of_property_read_u32(np, "paxc-tmo-mask", &ub_dev->paxc_tmo_mask);
	if (ret) {
		dev_err(ub_dev->dev, "Failed to get paxc-tmo-mask.\n");
		return ret;
	}

	pr_info("aa-err-addr: 0x%x, pd-reg-dfx0-addr: 0x%x\n"
		"aa-intr-status-addr: 0x%x, aa-intr-clr-addr: 0x%x\n",
			ub_dev->aa_reg[AA_ERR], ub_dev->aa_reg[PD_REG_DFX0],
			ub_dev->aa_reg[AA_INTR_STATUS], ub_dev->aa_reg[AA_INTR_CLR]);

	pr_info("dfx-pct-err-info0: 0x%x, dfx-pct-err-info1: 0x%x\n"
		"dfx-pct-err-info2: 0x%x, dfx-pct-err-info3: 0x%x\n",
			ub_dev->usa_reg[DFX_PCT_ERR_INFO0], ub_dev->usa_reg[DFX_PCT_ERR_INFO1],
			ub_dev->usa_reg[DFX_PCT_ERR_INFO2], ub_dev->usa_reg[DFX_PCT_ERR_INFO3]);

	pr_info("usa-mid-mask: 0x%x, usa-srcattri-mask: 0x%x, usa-srcattri-shift: 0x%x\n"
		"usa-lpid-mask: 0x%x, usa-lpid-shift: 0x%x, usa-ns-mask: 0x%x\n",
			ub_dev->usa_reg[USA_MID_MASK], ub_dev->usa_reg[USA_SRCATTRI_MASK],
			ub_dev->usa_reg[USA_SRCATTRI_SHIFT], ub_dev->usa_reg[USA_LPID_MASK],
			ub_dev->usa_reg[USA_LPID_SHIFT], ub_dev->usa_reg[USA_NS_MASK]);

	pr_info("usa-addr-mask_h: 0x%x, usa-addr-shift_h: 0x%x\n",
			ub_dev->usa_reg[USA_ADDR_MASK_H], ub_dev->usa_reg[USA_ADDR_SHIFT_H]);

	return 0;
}

static int ub_name_parse(struct ub_device *ub_dev)
{
	u32 i;
	int ret;
	int count;
	struct ub_platdata *parseddata = &ub_dev->parseddata;
	struct usa_platdata_str *usa_data_str = &ub_dev->usa_data_str;

	u32 bus_name_max = of_property_count_strings(ub_dev->dev->of_node, "bus-name");

	if (bus_name_max > UB_BUS_REG_NUM) {
		dev_err(ub_dev->dev, "bus_name_max is error\n");
		return -ENXIO;
	}

	ret = of_property_read_string_array(ub_dev->dev->of_node, "bus-name",
				(const char **)parseddata->bus_name, bus_name_max);
	if (ret < 0) {
		pr_err("[xr_dfx][ub]: Cannot parse data\n");
		return ret;
	}

	count = of_property_count_strings(ub_dev->dev->of_node, "mid-name");
	if (count < 0 || count > UB_MID_MAX) {
		dev_err(ub_dev->dev, "mid-name property found\n");
		return -ENXIO;
	}
	ub_dev->mid_max = count;

	ret = of_property_read_string_array(ub_dev->dev->of_node, "mid-name",
				(const char **)parseddata->mid_name, ub_dev->mid_max);
	if (ret < 0) {
		pr_err("[xr_dfx][ub]: Cannot parse data\n");
		return ret;
	}

	count = of_property_count_strings(ub_dev->dev->of_node, "usa-errcode-name");
	if (count != USA_ERRCODE_MAX) {
		dev_err(ub_dev->dev, "usa_errcode_max is error\n");
		return -ENXIO;
	}
	usa_data_str->usa_errcode_max = count;

	ret = of_property_read_string_array(ub_dev->dev->of_node, "usa-errcode-name",
				(const char **)usa_data_str->usa_errcode_name, usa_data_str->usa_errcode_max);
	if (ret < 0) {
		pr_err("[xr_dfx][ub]: Cannot parse data\n");
		return ret;
	}

	count = of_property_count_strings(ub_dev->dev->of_node, "usa-opc-name");
	if (count != USA_OPC_NAME_MAX) {
		dev_err(ub_dev->dev, "usa_errcode_max is error\n");
		return -ENXIO;
	}
	usa_data_str->usa_opc_max = count;

	ret = of_property_read_string_array(ub_dev->dev->of_node, "usa-opc-name",
				(const char **)usa_data_str->usa_opc_name, usa_data_str->usa_opc_max);
	if (ret < 0) {
		pr_err("[xr_dfx][ub]: Cannot parse data\n");
		return ret;
	}

	count = of_property_count_u32_elems(ub_dev->dev->of_node, "id");
	if (count < 0 || count > UB_ID_MAX) {
		dev_err(ub_dev->dev, "Wrong id cnt found: %d\n", count);
		return count;
	}
	parseddata->id_cnt = count;

	ret = of_property_read_u32_array(ub_dev->dev->of_node, "id", parseddata->id_arr, count);
	if (ret) {
		dev_err(ub_dev->dev, "Failed to id.\n");
		return ret;
	}

	count = of_property_count_strings(ub_dev->dev->of_node, "id-name");
	if (count != parseddata->id_cnt) {
		dev_err(ub_dev->dev, "id-name is error\n");
		return -ENXIO;
	}

	ret = of_property_read_string_array(ub_dev->dev->of_node, "id-name",
				(const char **)parseddata->id_name, count);
	if (ret < 0) {
		pr_err("[xr_dfx][ub]: Cannot parse id-name\n");
		return ret;
	}

	for (i = 0; i < bus_name_max; ++i)
		pr_info("bus_num:0x%x, bus_name:%s\n", i, parseddata->bus_name[i]);

	return 0;
}

static void __iomem *
devm_ioremap_resource_byname_no_req_region(struct platform_device *pdev, const char *name)
{
	struct resource *res = NULL;

	if (!pdev || !name)
		return NULL;

	res = platform_get_resource_byname(pdev, IORESOURCE_MEM, name);
	if (!res) {
		dev_err(&pdev->dev, "failed to get \"%s\" memory property\n",
				name);
		return NULL;
	}

	return devm_ioremap(&pdev->dev, res->start, resource_size(res));
}

static void __iomem *
devm_ioremap_resource_no_req_region(struct platform_device *pdev,
		unsigned int index)
{
	struct resource *res = NULL;

	res = platform_get_resource(pdev, IORESOURCE_MEM, index);
	if (!res) {
		dev_err(&pdev->dev, "failed to get index %u memory property\n",
				index);
		return NULL;
	}

	return devm_ioremap(&pdev->dev, res->start, resource_size(res));
}


static enum ub_bustype get_bus_err_type(struct ub_device *ub_dev, u32 bus_reg_num)
{
	u64 value_mask = BIT(bus_reg_num);

	for (enum ub_bustype bustype = BUS_ERR_PAXC; bustype < NUM_BUS_ERR; bustype++) {
		if (ub_dev->bus_err_mask[bustype] & value_mask)
			return bustype;
	}

	return NUM_BUS_ERR;
}

static const char *get_id_name(struct ub_device *ub_dev, u32 id)
{
	u32 i;
	struct ub_platdata *parseddata = &ub_dev->parseddata;

	for (i = 0; i < parseddata->id_cnt; i++) {
		if (parseddata->id_arr[i] == id)
			return parseddata->id_name[i];
	}

	return "NA";
}

static void paxc_logging_parse_route(struct ub_device *ub_dev, u32 bus_reg_num)
{
	u32 i;
	u32 paxc[UB_PAXC_NUM_MAX];

	for (i = 0; i < UB_PAXC_NUM_MAX; ++i)
		paxc[i] = readl(ub_dev->regs[bus_reg_num] + ub_dev->paxc_addr[i]);

	if (!paxc[PCT_TMO_STATUS]) {
		dev_err(ub_dev->dev, "bus 0x%x no paxc err\n", bus_reg_num);
		return;
	}

	dev_err(ub_dev->dev, "ub error\n===============================\n"
			" bus_num:0x%x, bus_name:%s\n", bus_reg_num,
			ub_dev->parseddata.bus_name[bus_reg_num]);

	pr_err("pct_tmo_status: 0x%x\n", paxc[PCT_TMO_STATUS]);

	if (paxc[PCT_TMO_STATUS] & ub_dev->paxc_tmo_mask)
		set_ub_tmo_flag(ub_dev);

	pr_err("nup_err_srcid:  0x%x\n"
			"nup_err_tgtid:  0x%x\n"
			"nup_err_addr:   0x%x\n"
			"nup_err_addrh:  0x%x\n"
			"nup_err_opc:    0x%x\n"
			"nup_err_user:   0x%x\n"
			"nup_err_user_h: 0x%x\n"
			"nup_err_sf:     0x%x\n",
			paxc[NUP_ERR_SRCID], paxc[NUP_ERR_TGTID], paxc[NUP_ERR_ADDRL], paxc[NUP_ERR_ADDRH],
			paxc[NUP_ERR_OPC], paxc[NUP_ERR_USER], paxc[NUP_ERR_USER_H], paxc[NUP_ERR_SF]);

	pr_err("nup_err_mmidx:  0x%x\n"
			"nup_err_mattr:  0x%x\n"
			"nup_err_txnid:  0x%x\n"
			"nup_err_sts:    0x%x\n"
			"nup_err_tsize:  0x%x\n"
			"nup_err_excl:   0x%x\n"
			"nup_err_exclid: 0x%x\n",
			paxc[NUP_ERR_MMIDX], paxc[NUP_ERR_MATTR], paxc[NUP_ERR_TXNID], paxc[NUP_ERR_STS],
			paxc[NUP_ERR_TSIZE], paxc[NUP_ERR_EXCL], paxc[NUP_ERR_EXCLID]);

	pr_err("cup_err_srcid:   0x%x\n"
			"cup_err_tgtid:   0x%x\n"
			"cup_err_opc:     0x%x\n"
			"cup_err_rsvdc:   0x%x\n"
			"cup_err_rsvdc_h: 0x%x\n"
			"cup_err_resperr: 0x%x\n"
			"cup_err_txnid:   0x%x\n",
			paxc[CUP_ERR_SRCID], paxc[CUP_ERR_TGTID], paxc[CUP_ERR_OPC], paxc[CUP_ERR_RSVDC],
			paxc[CUP_ERR_RSVDC_H], paxc[CUP_ERR_RESPERR], paxc[CUP_ERR_TXNID]);

	pr_err("vcc_req_dfx0:0x%x, vcc_req_dfx1:0x%x\n", paxc[VCC_REQ_DFX0], paxc[VCC_REQ_DFX1]);

	pr_err("pcq_dfx0:0x%x, pcq_dfx1:0x%x, pcq_dfx2:0x%x, pcq_dfx3:0x%x, pcq_dfx4:0x%x\n"
		"pcq_dfx5:0x%x, pcq_dfx6:0x%x, pcq_dfx7:0x%x, pcq_dfx8:0x%x, pcq_dfx9:0x%x\n"
		"pcq_dfx10:0x%x, pcq_dfx11:0x%x, pcq_dfx12:0x%x\n",
		paxc[PCQ_DFX0], paxc[PCQ_DFX1], paxc[PCQ_DFX2], paxc[PCQ_DFX3], paxc[PCQ_DFX4],
		paxc[PCQ_DFX5], paxc[PCQ_DFX6], paxc[PCQ_DFX7], paxc[PCQ_DFX8], paxc[PCQ_DFX9],
		paxc[PCQ_DFX10], paxc[PCQ_DFX11], paxc[PCQ_DFX12]);

	pr_err("pct_dfx0:0x%x, pct_dfx1:0x%x, pct_dfx2:0x%x, pct_dfx3:0x%x, pct_dfx4:0x%x\n"
		"pct_dfx5:0x%x, pct_dfx6:0x%x, pct_dfx7:0x%x, pct_dfx8:0x%x, pct_dfx9:0x%x\n"
		"pct_dfx10:0x%x, pct_dfx11:0x%x, pct_dfx12:0x%x\n",
		paxc[PCT_DFX0], paxc[PCT_DFX1], paxc[PCT_DFX2], paxc[PCT_DFX3], paxc[PCT_DFX4],
		paxc[PCT_DFX5], paxc[PCT_DFX6], paxc[PCT_DFX7], paxc[PCT_DFX8], paxc[PCT_DFX9],
		paxc[PCT_DFX10], paxc[PCT_DFX11], paxc[PCT_DFX12]);

	pr_err("wdb_dfx0:0x%x, wdb_dfx1:0x%x, wdb_dfx2:0x%x\n", paxc[WDB_DFX0], paxc[WDB_DFX1], paxc[WDB_DFX2]);

	pr_err("rsp_dfx0:0x%x, rsp_dfx1:0x%x, rsp_dfx2:0x%x, rsp_dfx3:0x%x, rsp_dfx4:0x%x\n"
		"rsp_dfx5:0x%x, rsp_dfx6:0x%x, rsp_dfx7:0x%x, rsp_dfx8:0x%x, rsp_dfx9:0x%x\n"
		"rsp_dfx10:0x%x, rsp_dfx11:0x%x, rsp_dfx12:0x%x, rsp_dfx13:0x%x, rsp_dfx14:0x%x\n"
		"rsp_dfx15:0x%x, rsp_dfx20:0x%x, rsp_dfx21:0x%x, rsp_dfx22:0x%x, rsp_dfx23:0x%x\n",
		paxc[RSP_DFX0], paxc[RSP_DFX1], paxc[RSP_DFX2], paxc[RSP_DFX3], paxc[RSP_DFX4],
		paxc[RSP_DFX5], paxc[RSP_DFX6], paxc[RSP_DFX7], paxc[RSP_DFX8], paxc[RSP_DFX9],
		paxc[RSP_DFX10], paxc[RSP_DFX11], paxc[RSP_DFX12], paxc[RSP_DFX13], paxc[RSP_DFX14],
		paxc[RSP_DFX15], paxc[RSP_DFX20], paxc[RSP_DFX21], paxc[RSP_DFX22], paxc[RSP_DFX23]);

	writel(paxc[PCT_TMO_STATUS], ub_dev->regs[bus_reg_num] + ub_dev->paxc_addr[PCT_TMO_CLR]);
}

static long ub_get_bits(u64 value, int start, int end)
{
	u64 mask;

	mask = (1ULL << (end - start + 1)) - 1;

	return (value >> start) & mask;
}

/* lpddr6 subchannel scrb calc*/
static long ub_subchn_scrb_fetch(struct ub_device *ub_dev, u32 mask1, u32 mask0, u64 addr, u32 id)
{
	u64 sub_scrb_mask;
	u64 addr_scrb_high;
	u64 addr_scrb_low;
	u32 sub_scrb_bit;
	u64 addr_subchn_scrb;

	sub_scrb_mask = (mask1 << SUBCHN_MASKH_SHIFT) | mask0;

	addr_scrb_high = ub_get_bits(addr, id + BIT_SHIFT, ADDR_MAX_BIT) &
		ub_get_bits(sub_scrb_mask, id + BIT_SHIFT, ADDR_MAX_BIT);

	if (hweight64(addr_scrb_high) % 2)
		sub_scrb_bit = ub_get_bits(addr, id, id) ^ 1;
	else
		sub_scrb_bit = ub_get_bits(addr, id, id) ^ 0;

	addr_scrb_low = ub_get_bits(addr, SUBCHN_MASKL_BIT, id - BIT_SHIFT) &
		ub_get_bits(sub_scrb_mask, SUBCHN_MASKL_BIT, id - BIT_SHIFT);

	if (hweight64(addr_scrb_low) % 2)
		sub_scrb_bit = sub_scrb_bit ^ 1;
	else
		sub_scrb_bit = sub_scrb_bit ^ 0;

	if (ub_dev->usa_state <= USA_ST_FAIL_2 && ub_dev->usa_state >= USA_ST_FAIL_0)
		addr_subchn_scrb = (((ub_get_bits(addr, id + BIT_SHIFT, ADDR_MAX_VTM_BIT) << BIT_SHIFT) | sub_scrb_bit) << id) |
			ub_get_bits(addr, 0, id - BIT_SHIFT);
	else {
		addr_subchn_scrb = ((((ub_get_bits(addr, id + BIT_SHIFT, ADDR_MAX_BIT)) << BIT_SHIFT) | sub_scrb_bit) << id) |
			ub_get_bits(addr, 0, id - BIT_SHIFT);
		addr_subchn_scrb = addr_subchn_scrb & ADDR_SUB_SCRB_MASK;
	}
	pr_info("addr_subchn_scrb=0x%llx\n", addr_subchn_scrb);

	return addr_subchn_scrb;
}

/* ddr scrb calc*/
static long ub_scrb_fetch(u32 mask1, u32 mask0, u32 itlv_mode, u64 addr)
{
	u64 addr0_low;
	u64 addr0_high;
	u32 addr1_low;
	u32 addr1_high;
	int ddr_scrb_mask_low = DMC_ITLV_SHIFT + itlv_mode;
	int ddr_scrb_mask_high = ddr_scrb_mask_low + BIT_SHIFT;
	u64 res_bitwise_end;
	u64 res_bitwise_start;
	u64 addr_sys_high;
	u64 addr_sys_low;
	u64 addr_sys;

	addr0_low = ub_get_bits(addr, ddr_scrb_mask_low, ddr_scrb_mask_high) & 0x1;
	addr0_high = ub_get_bits(addr, ddr_scrb_mask_low, ddr_scrb_mask_high) >> BIT_SHIFT;

	res_bitwise_end = ub_get_bits(addr, ddr_scrb_mask_high, ADDR_MAX_BIT) &
			ub_get_bits((u64)mask0 << ADDR_MASK_SHIFT, ddr_scrb_mask_high, ADDR_MAX_BIT);

	if (hweight64(res_bitwise_end) % 2)
		addr1_low = addr0_low ^ 1;
	else
		addr1_low = addr0_low ^ 0;

	res_bitwise_start = ub_get_bits(addr, ddr_scrb_mask_high + BIT_SHIFT, ADDR_MAX_BIT) &
			ub_get_bits((u64)mask1 << ADDR_MASK_SHIFT, ddr_scrb_mask_high + BIT_SHIFT, ADDR_MAX_BIT);

	if (hweight64(res_bitwise_start) % 2)
		addr1_high = addr0_high ^ 1;
	else
		addr1_high = addr0_high ^ 0;

	addr_sys_high = ub_get_bits(addr, ddr_scrb_mask_high + BIT_SHIFT, ADDR_MAX_BIT);
	addr_sys_low = ub_get_bits(addr, 0, ddr_scrb_mask_low - BIT_SHIFT);
	addr_sys = (((addr_sys_high << BIT_SHIFT) | addr1_high) << BIT_SHIFT) | addr1_low;
	addr_sys = (addr_sys << ddr_scrb_mask_low) | addr_sys_low;
	pr_info("addr0_low=%llx, addr0_high=%llx, addr1_low=%d, addr1_high=%d, addr_sys=0x%llx\n",
		addr0_low, addr0_high, addr1_low, addr1_high, addr_sys);

	return addr_sys;
}

/* In scrambling mode, USA real address calculation */
static u64 get_usa_addr(struct ub_device *ub_dev, struct usa_platdata *usa_data)
{
	u64 usa_addr_org = usa_data->usa_addr_org;
	u64 addr_sub_scrb;
	u64 addr_sys;
	u8 ddr_type = ub_dev->ddr_type;
	u32 sub_scrb_en = 0;
	u64 sub_scrb_mask1 = 0;
	u32 sub_scrb_mask0 = 0;
	u64 addr_sub_vtm = 0;
	u64 addr_vtm_calc = 0;
	u64 addr_scrb = 0;
	u32 sub_bit_id;
	u32 scrb_en;
	u32 itlv_size;
	u32 scrb_mask0;
	u32 scrb_mask1;
	void __iomem *usa_addr_reg = ub_dev->usa_addr_reg;

	sub_scrb_en = readl(usa_addr_reg + ub_dev->usa_reg[SUB_SCRB_EN]);
	sub_scrb_mask0 = readl(usa_addr_reg + ub_dev->usa_reg[SUB_SCRB_MASK0]);
	sub_scrb_mask1 = readl(usa_addr_reg + ub_dev->usa_reg[SUB_SCRB_MASK1]);
	sub_bit_id = readl(usa_addr_reg + ub_dev->usa_reg[SUB_BIT_ID]);
	scrb_en = readl(usa_addr_reg + ub_dev->usa_reg[SCRB_EN]);
	itlv_size = readl(usa_addr_reg + ub_dev->usa_reg[ITLV_SIZE]);
	scrb_mask0 = readl(usa_addr_reg + ub_dev->usa_reg[SCRB_MASK0]);
	scrb_mask1 = readl(usa_addr_reg + ub_dev->usa_reg[SCRB_MASK1]);

	pr_err("ddr_type:  0x%x\n"
		"sub_scrb_en: 0x%x\n"
		"sub_scrb_mask0: 0x%x\n"
		"sub_scrb_mask1: 0x%llx\n",
			ddr_type, sub_scrb_en, sub_scrb_mask0, sub_scrb_mask1);

	pr_err("sub_bit_id:  0x%x\n"
		"scrb_en: 0x%x\n"
		"itlv_size: 0x%x\n"
		"scrb_mask0: 0x%x\n"
		"scrb_mask1: 0x%x\n",
			sub_bit_id, scrb_en, itlv_size, scrb_mask0, scrb_mask1);

	/* calc addr_sub_scrb */
	if (ub_dev->usa_state <= USA_ST_FAIL_2 && ub_dev->usa_state >= USA_ST_FAIL_0)
		addr_sub_scrb = usa_addr_org & ADDR_SUB_SCRB_MASK;
	else
		addr_sub_scrb = usa_addr_org;
	pr_err("addr_sub_scrb=0x%llx\n", addr_sub_scrb);

	/* calc addr_sub_vtm */
	if (ddr_type == UB_DDR_TYPE_LP6 && sub_scrb_en)
		addr_sub_vtm = ub_subchn_scrb_fetch(ub_dev, sub_scrb_mask1, sub_scrb_mask0, addr_sub_scrb, sub_bit_id);
	else
		addr_sub_vtm = addr_sub_scrb;
	pr_err("addr_sub_vtm=0x%llx\n", addr_sub_vtm);

	/* calc addr_scrb */
	if (ub_dev->usa_state <= USA_ST_FAIL_2 && ub_dev->usa_state >= USA_ST_FAIL_0) {
		addr_vtm_calc = ub_get_bits(addr_sub_vtm, 0, ADDR_MAX_VTM_BIT);
		addr_scrb = (addr_vtm_calc < DDR_VTM_END && addr_vtm_calc >= DDR_VTM_START) ?
			(addr_vtm_calc + DDR_VTM_OFFSET) : addr_sub_vtm;
		addr_scrb = (usa_addr_org & ADDR_SCRB_MASK) | addr_scrb;
	} else {
		addr_scrb = (addr_sub_vtm < DDR_VTM_END && addr_sub_vtm >= DDR_VTM_START) ?
			(addr_sub_vtm + DDR_VTM_OFFSET) : addr_sub_vtm;
	}
	pr_err("addr_scrb=0x%llx\n", addr_scrb);

	/* calc addr_sys */
	if (scrb_en)
		addr_sys = ub_scrb_fetch(scrb_mask1, scrb_mask0, itlv_size, addr_scrb);
	else
		addr_sys = addr_scrb;
	pr_err("addr_sys=0x%llx\n", addr_sys);

	return addr_sys;
}

static void usa_tmo_regs_parse(struct ub_device *ub_dev, struct usa_platdata *usa_data, struct usa_platdata_str *usa_data_str, u32 *usa, u32 *usa_tmo)
{
	usa_data->ent_vld = usa_tmo[DFX_PCT_TMO_INFO0_NUM] & ub_dev->usa_reg[ENT_VLD_MASK];
	usa_data->ent_tmo_lock = (usa_tmo[DFX_PCT_TMO_INFO0_NUM] & ub_dev->usa_reg[ENT_TMO_LOCK_MASK]) >>
		ub_dev->usa_reg[ENT_TMO_LOCK_SHIFT];
	usa_data->ent_gem_done = (usa_tmo[DFX_PCT_TMO_INFO0_NUM] & ub_dev->usa_reg[ENT_GEM_DONE_MASK]) >>
		ub_dev->usa_reg[ENT_GEM_DONE_SHIFT];
	usa_data->ent_sec_done = (usa_tmo[DFX_PCT_TMO_INFO0_NUM] & ub_dev->usa_reg[ENT_SEC_DONE_MASK]) >>
		ub_dev->usa_reg[ENT_SEC_DONE_SHIFT];
	usa_data->ent_rlast_done = (usa_tmo[DFX_PCT_TMO_INFO0_NUM] & ub_dev->usa_reg[ENT_GEM_RLAST_MASK]) >>
		ub_dev->usa_reg[ENT_GEM_RLAST_SHIFT];
	usa_data->ent_rsp_done = (usa_tmo[DFX_PCT_TMO_INFO0_NUM] & ub_dev->usa_reg[ENT_RSP_DONE_MASK]) >>
		ub_dev->usa_reg[ENT_RSP_DONE_SHIFT];
	usa_data->ent_cpk_done = (usa_tmo[DFX_PCT_TMO_INFO0_NUM] & ub_dev->usa_reg[ENT_CPK_DONE_MASK]) >>
		ub_dev->usa_reg[ENT_CPK_DONE_SHIFT];
	usa_data->usa_srcid = (usa_tmo[DFX_PCT_TMO_INFO2_NUM] & ub_dev->usa_reg[USA_TMO_SRCID_MASK]) >>
		ub_dev->usa_reg[USA_TMO_SRCID_SHIFT];
	usa_data->usa_tgtid = ((usa_tmo[DFX_PCT_TMO_INFO1_NUM] & ub_dev->usa_reg[USA_TMO_TGTID_MASK_L]) >> ub_dev->usa_reg[USA_TMO_TGTID_SHIFT_L]) +
		((usa_tmo[DFX_PCT_TMO_INFO2_NUM] & ub_dev->usa_reg[USA_TMO_TGTID_MASK_H]) << ub_dev->usa_reg[USA_TMO_TGTID_SHIFT_H]);
	usa_data->usa_addr_org = ((usa_tmo[DFX_PCT_TMO_INFO2_NUM] & ub_dev->usa_reg[USA_TMO_ADDR_MASK_L]) >> ub_dev->usa_reg[USA_TMO_ADDR_SHIFT_L]) +
		((usa_tmo[DFX_PCT_TMO_INFO3_NUM] & ub_dev->usa_reg[USA_TMO_ADDR_MASK_H]) << ub_dev->usa_reg[USA_TMO_ADDR_SHIFT_H]);
	usa_data->usa_addr = get_usa_addr(ub_dev, usa_data);
	usa_data->usa_opc = (usa_tmo[DFX_PCT_TMO_INFO1_NUM] & ub_dev->usa_reg[USA_TMO_OPC_MASK]) >> ub_dev->usa_reg[USA_TMO_OPC_SHIFT];
	ub_dev->parseddata.mid_num = (usa_tmo[DFX_PCT_TMO_INFO0_NUM] & ub_dev->usa_reg[USA_TMO_MID_MASK]) >>
				ub_dev->usa_reg[USA_TMO_MID_SHIFT];

	pr_err("usa_err: 0x%x Errcodebit: 0x%x: %s\n", usa[USA_ERR_ST], usa_data->usa_errcode_bit,
		usa_data_str->usa_errcode_name[usa_data->usa_errcode_bit]);
	pr_err("        ent_vld: 0x%x, ent_tmo_lock: 0x%x, ent_gem_done: 0x%x, ent_sec_done: 0x%x\n"
		"        ent_rlast_done: 0x%x, ent_rsp_done: 0x%x, ent_cpk_done: 0x%x",
		usa_data->ent_vld, usa_data->ent_tmo_lock, usa_data->ent_gem_done, usa_data->ent_sec_done,
		usa_data->ent_rlast_done, usa_data->ent_rsp_done, usa_data->ent_cpk_done);

	pr_err("        Initid: 0x%x: %s\n"
		"        Targetid: 0x%x: %s\n"
		"        addr_org: 0x%llx\n"
		"        addr: 0x%llx\n",
		usa_data->usa_srcid, get_id_name(ub_dev, usa_data->usa_srcid), usa_data->usa_tgtid,
		get_id_name(ub_dev, usa_data->usa_tgtid), usa_data->usa_addr_org, usa_data->usa_addr);

	if (ub_dev->parseddata.mid_num >= ub_dev->mid_max) {
		dev_err(ub_dev->dev, "usa mid 0x%x err.\n", ub_dev->parseddata.mid_num);
	} else {
		pr_err("        mid: 0x%x: %s\n",
			ub_dev->parseddata.mid_num, ub_dev->parseddata.mid_name[ub_dev->parseddata.mid_num]);
	}

	if (usa_data->usa_opc >= usa_data_str->usa_opc_max) {
		dev_err(ub_dev->dev, "usa opc 0x%x err.\n", usa_data->usa_opc);
	} else {
		pr_err("        opc: 0x%x: %s\n",
			usa_data->usa_opc, usa_data_str->usa_opc_name[usa_data->usa_opc]);
	}

	pr_err("================================\n");
}

static void usa_tmo_regs_sc_dump(struct ub_device *ub_dev, struct usa_platdata *usa_data, u32 bus_reg_num,
				u32 tmo_ent_idx, enum usa_sc sc)
{
	u32 entry_en;
	u32 usa_tmo[USA_TMO_NUM_MAX];

	entry_en = (tmo_ent_idx << TMO_ENT_IDX_SHIFT) | ENT_EN_MASK;

	if (sc == USA_SC_1)
		entry_en |= USA_SC_1 << TMO_PCT_SC_SHIFT;

	writel(entry_en, ub_dev->regs[bus_reg_num] + ub_dev->usa_reg[DFX_PCT_TMO_EN]);
	usa_tmo[DFX_PCT_TMO_INFO0_NUM] = readl(ub_dev->regs[bus_reg_num] + ub_dev->usa_reg[DFX_PCT_TMO_INFO0]);
	usa_tmo[DFX_PCT_TMO_INFO1_NUM] = readl(ub_dev->regs[bus_reg_num] + ub_dev->usa_reg[DFX_PCT_TMO_INFO1]);
	usa_tmo[DFX_PCT_TMO_INFO2_NUM] = readl(ub_dev->regs[bus_reg_num] + ub_dev->usa_reg[DFX_PCT_TMO_INFO2]);
	usa_tmo[DFX_PCT_TMO_INFO3_NUM] = readl(ub_dev->regs[bus_reg_num] + ub_dev->usa_reg[DFX_PCT_TMO_INFO3]);
	writel(USA_TMO_EN_CLR, ub_dev->regs[bus_reg_num] + ub_dev->usa_reg[DFX_PCT_TMO_EN]);

	usa_data->ent_vld = usa_tmo[DFX_PCT_TMO_INFO0_NUM] & ub_dev->usa_reg[ENT_VLD_MASK];
	usa_data->ent_tmo_lock = (usa_tmo[DFX_PCT_TMO_INFO0_NUM] & ub_dev->usa_reg[ENT_TMO_LOCK_MASK]) >>
		ub_dev->usa_reg[ENT_TMO_LOCK_SHIFT];

	if ((usa_data->ent_vld == ENT_VLD_VALUE) && usa_data->ent_tmo_lock == ENT_TMO_LOCK_VALUE) {
		pr_err("tmo_ent = 0x%x\n"
			"usa_tmo_info0 = 0x%x\n"
			"usa_tmo_info1 = 0x%x\n"
			"usa_tmo_info2 = 0x%x\n"
			"usa_tmo_info3 = 0x%x\n",
			tmo_ent_idx, usa_tmo[DFX_PCT_TMO_INFO0_NUM], usa_tmo[DFX_PCT_TMO_INFO1_NUM],
			usa_tmo[DFX_PCT_TMO_INFO2_NUM], usa_tmo[DFX_PCT_TMO_INFO3_NUM]);
	}
}

static void usa_tmo_logging_parse_route(struct ub_device *ub_dev, struct usa_platdata *usa_data, u32 *usa, u32 bus_reg_num)
{
	u32 entry_en;
	u32 tmo_ent;
	int tmo_ent_all;
	u32 usa_tmo[USA_TMO_NUM_MAX];
	struct usa_platdata_str *usa_data_str = &ub_dev->usa_data_str;

	writel(USA_TMO_CLOSE, ub_dev->usa_tmo_en);
	/*
	 * 1. Print the first scene of TMO err. read the value that should be written to the timeout entry from err_info0,
	 * and write the entry index and entry en to the tmo en register.
	 * 2. Traverse all entries, if ent-vld and ent_tmo-lock are 1, it indicates that this entry tmo has been completed,
	 * and print the information for this entry.
	 *
	 */
	tmo_ent = usa[DFX_PCT_ERR_INFO0] & TMO_ENT_MASK;

	entry_en = (tmo_ent << TMO_ENT_IDX_SHIFT) | ENT_EN_MASK;

	if (ub_dev->ddr_type == UB_DDR_TYPE_LP6)
		entry_en |= ((usa[DFX_PCT_ERR_INFO0] & TMO_SC_MASK) >> TMO_SC_SHIFT) << TMO_PCT_SC_SHIFT;

	writel(entry_en, ub_dev->regs[bus_reg_num] + ub_dev->usa_reg[DFX_PCT_TMO_EN]);
	usa_tmo[DFX_PCT_TMO_INFO0_NUM] = readl(ub_dev->regs[bus_reg_num] + ub_dev->usa_reg[DFX_PCT_TMO_INFO0]);
	usa_tmo[DFX_PCT_TMO_INFO1_NUM] = readl(ub_dev->regs[bus_reg_num] + ub_dev->usa_reg[DFX_PCT_TMO_INFO1]);
	usa_tmo[DFX_PCT_TMO_INFO2_NUM] = readl(ub_dev->regs[bus_reg_num] + ub_dev->usa_reg[DFX_PCT_TMO_INFO2]);
	usa_tmo[DFX_PCT_TMO_INFO3_NUM] = readl(ub_dev->regs[bus_reg_num] + ub_dev->usa_reg[DFX_PCT_TMO_INFO3]);
	writel(USA_TMO_EN_CLR, ub_dev->regs[bus_reg_num] + ub_dev->usa_reg[DFX_PCT_TMO_EN]);

	pr_err("tmo first, tmo_ent = 0x%x\n"
		"usa_tmo_info0 = 0x%x\n"
		"usa_tmo_info1 = 0x%x\n"
		"usa_tmo_info2 = 0x%x\n"
		"usa_tmo_info3 = 0x%x\n",
			tmo_ent, usa_tmo[DFX_PCT_TMO_INFO0_NUM], usa_tmo[DFX_PCT_TMO_INFO1_NUM],
			usa_tmo[DFX_PCT_TMO_INFO2_NUM], usa_tmo[DFX_PCT_TMO_INFO3_NUM]);

	usa_tmo_regs_parse(ub_dev, usa_data, usa_data_str, usa, usa_tmo);

	tmo_ent_all = TMO_ENT_MAX;

	while (tmo_ent_all >= TMO_ENT_MIN_VALUE) {
		if (tmo_ent_all == tmo_ent) {
			tmo_ent_all--;
			continue;
		}

		usa_tmo_regs_sc_dump(ub_dev, usa_data, bus_reg_num, tmo_ent_all, USA_SC_0);

		if (ub_dev->ddr_type == UB_DDR_TYPE_LP6)
			usa_tmo_regs_sc_dump(ub_dev, usa_data, bus_reg_num, tmo_ent_all, USA_SC_1);

		tmo_ent_all--;
	}

	writel(USA_TMO_OPEN, ub_dev->usa_tmo_en);
}

static void usa_org_dump(struct ub_device *ub_dev, u32 *usa, u32 bus_reg_num)
{
	dev_err(ub_dev->dev, "ub error\n===============================\n"
			"bus_num:0x%x, bus_name:%s\n", bus_reg_num, ub_dev->parseddata.bus_name[bus_reg_num]);

	pr_err("usa_err_info0 = 0x%x, usa_err_info1 = 0x%x, usa_err_info2 = 0x%x, usa_err_info3 = 0x%x\n"
		"pct_st:0x%x, pcq_st:0x%x, dfx_st0:0x%x, dfx_st1:0x%x, dfx_st2:0x%x\n"
		"dfx_st3:0x%x, dfx_st4:0x%x, dfx_st5:0x%x, dfx_st6:0x%x, dfx_st7:0x%x\n"
		"usa_err = 0x%x\n",
		usa[DFX_PCT_ERR_INFO0], usa[DFX_PCT_ERR_INFO1], usa[DFX_PCT_ERR_INFO2], usa[DFX_PCT_ERR_INFO3],
		usa[USA_DFX_PCT_ST], usa[USA_DFX_PCQ_ST], usa[USA_DFX_ST0], usa[USA_DFX_ST1], usa[USA_DFX_ST2],
		usa[USA_DFX_ST3], usa[USA_DFX_ST4], usa[USA_DFX_ST5], usa[USA_DFX_ST6], usa[USA_DFX_ST7],
		usa[USA_ERR_ST]);
}

static void usa_logging_dump(struct ub_device *ub_dev, struct usa_platdata *usa_data, u32 *usa)
{
	struct usa_platdata_str *usa_data_str = &ub_dev->usa_data_str;

	pr_err("usa_err: 0x%x Errcodebit: 0x%x: %s\n", usa[USA_ERR_ST], usa_data->usa_errcode_bit,
			usa_data_str->usa_errcode_name[usa_data->usa_errcode_bit]);

	pr_err("        Initid: 0x%x: %s\n"
		"        Targetid: 0x%x: %s\n"
		"        addr_org: 0x%llx\n"
		"        addr: 0x%llx\n",
		usa_data->usa_srcid, get_id_name(ub_dev, usa_data->usa_srcid), usa_data->usa_tgtid,
		get_id_name(ub_dev, usa_data->usa_tgtid), usa_data->usa_addr_org, usa_data->usa_addr);

	pr_err("        cpuid: 0x%x\n"
	       "        ns: 0x%x: %s\n",
			usa_data->usa_lpid, usa_data->usa_ns, g_ub_ns_name[usa_data->usa_ns]);

	pr_err("        srcattri: 0x%x\n"
	       "        memattr: 0x%x\n"
	       "        Tsize 0x%x\n",
			usa_data->usa_srcattri, usa_data->usa_memattr, usa_data->usa_tsize);

	if (ub_dev->parseddata.mid_num >= ub_dev->mid_max)
		dev_err(ub_dev->dev, "usa mid 0x%x err.\n", ub_dev->parseddata.mid_num);
	else
		pr_err("        mid: 0x%x: %s\n", ub_dev->parseddata.mid_num, ub_dev->parseddata.mid_name[ub_dev->parseddata.mid_num]);

	if (usa_data->usa_opc >= usa_data_str->usa_opc_max)
		dev_err(ub_dev->dev, "usa opc 0x%x err.\n", usa_data->usa_opc);
	else
		pr_err("        opc: 0x%x: %s\n", usa_data->usa_opc, usa_data_str->usa_opc_name[usa_data->usa_opc]);

	pr_err("================================\n");
}

static void usa_logging_parse(struct ub_device *ub_dev, struct usa_platdata *usa_data, u32 *usa)
{
	ub_dev->parseddata.mid_num = usa[DFX_PCT_ERR_INFO0] & ub_dev->usa_reg[USA_MID_MASK];
	usa_data->usa_srcattri = (usa[DFX_PCT_ERR_INFO0] & ub_dev->usa_reg[USA_SRCATTRI_MASK]) >> ub_dev->usa_reg[USA_SRCATTRI_SHIFT];
	usa_data->usa_lpid = (usa[DFX_PCT_ERR_INFO0] & ub_dev->usa_reg[USA_LPID_MASK]) >> ub_dev->usa_reg[USA_LPID_SHIFT];
	usa_data->usa_memattr = ((usa[DFX_PCT_ERR_INFO0] & ub_dev->usa_reg[USA_MEMATTR_MASK_L]) >> ub_dev->usa_reg[USA_MEMATTR_SHIFT_L]) +
		((usa[DFX_PCT_ERR_INFO1] & ub_dev->usa_reg[USA_MEMATTR_MASK_H]) << ub_dev->usa_reg[USA_MEMATTR_SHIFT_H]);
	usa_data->usa_ns = (usa[DFX_PCT_ERR_INFO1] & ub_dev->usa_reg[USA_NS_MASK]) >> ub_dev->usa_reg[USA_NS_SHIFT];
	usa_data->usa_tsize = (usa[DFX_PCT_ERR_INFO1] & ub_dev->usa_reg[USA_TSIZE_MASK]) >> ub_dev->usa_reg[USA_TSIZE_SHIFT];
	usa_data->usa_opc = (usa[DFX_PCT_ERR_INFO1] & ub_dev->usa_reg[USA_OPC_MASK]) >> ub_dev->usa_reg[USA_OPC_SHIFT];
	usa_data->usa_tgtid = ((usa[DFX_PCT_ERR_INFO1] & ub_dev->usa_reg[USA_TGID_MASK_L]) >> ub_dev->usa_reg[USA_TGID_SHIFT_L]) +
		((usa[DFX_PCT_ERR_INFO2] & ub_dev->usa_reg[USA_TGID_MASK_H]) << ub_dev->usa_reg[USA_TGID_SHIFT_H]);
	usa_data->usa_srcid = (usa[DFX_PCT_ERR_INFO2] & ub_dev->usa_reg[USA_SRCID_MASK]) >> ub_dev->usa_reg[USA_SRCID_SHIFT];
	ub_dev->usa_state = (usa[DFX_PCT_ERR_INFO1] & ub_dev->usa_reg[USA_STATE_MASK]) >> ub_dev->usa_reg[USA_STATE_SHIFT];
	usa_data->usa_addr_org = ((usa[DFX_PCT_ERR_INFO2] & ub_dev->usa_reg[USA_ADDR_MASK_L]) >> ub_dev->usa_reg[USA_ADDR_SHIFT_L]) +
		(((u64)usa[DFX_PCT_ERR_INFO3] & ub_dev->usa_reg[USA_ADDR_MASK_H]) << ub_dev->usa_reg[USA_ADDR_SHIFT_H]);
	usa_data->usa_addr = get_usa_addr(ub_dev, usa_data);
}

static void usa_logging_parse_route(struct ub_device *ub_dev, u32 bus_reg_num)
{
	u32 i;
	u32 usa[USA_INTR_CLR];
	bool tmo_err;
	struct usa_platdata usa_data = { 0 };
	struct usa_platdata_str *usa_data_str = &ub_dev->usa_data_str;

	for (i = 0; i < USA_INTR_CLR; ++i)
		usa[i] = readl(ub_dev->regs[bus_reg_num] + ub_dev->usa_reg[i]);

	usa_data.usa_errcode = usa[USA_ERR_ST] & ub_dev->usa_reg[USA_ERRCODE_MASK];
	if (usa_data.usa_errcode == USA_NO_ERR) {
		dev_err(ub_dev->dev, "bus 0x%x no usa err\n", bus_reg_num);
		return;
	}

	/*
	 * 1. dump usa org regs
	 * 2. parse pct_err_info regs
	 * 3. if it is not a tmo exception, print the parsed pct_err_info register information.
	 * if it is a tmo exception, parse the pct_tmo_info register.
	 *
	 */

	usa_org_dump(ub_dev, usa, bus_reg_num);

	/*
	 * Find the bit that caused the error, expect one of the bits [0:5] to be set to 1.
	 * If bits outside of bit [0:5] are set to 1, or if no bits are set to 1, output abnormal printing.
	 *
	 */
	usa_data.usa_errcode_bit = usa_data_str->usa_errcode_max;
	for_each_set_bit(i, (unsigned long *)&(usa_data.usa_errcode), sizeof(usa_data.usa_errcode) * BITS_PER_BYTE) {
		usa_data.usa_errcode_bit = i;
	}

	if (usa_data.usa_errcode_bit >= usa_data_str->usa_errcode_max) {
		dev_err(ub_dev->dev, "chip error, errcode %u is err.\n", usa_data.usa_errcode_bit);
		goto exit;
	}

	tmo_err = usa[USA_ERR_ST] & ub_dev->usa_tmo_mask;
	if (!tmo_err) {
		usa_logging_parse(ub_dev, &usa_data, usa);
		usa_logging_dump(ub_dev, &usa_data, usa);
	} else {
		set_ub_tmo_flag(ub_dev);
		usa_tmo_logging_parse_route(ub_dev, &usa_data, usa, bus_reg_num);
	}

exit:
	/* clear usa_intr_st, dfx_pct_err_st*/
	writel(INTRCLR, ub_dev->regs[bus_reg_num] + ub_dev->usa_reg[USA_INTR_CLR]);

	usa[USA_ERR_ST] |= (INTRCLR << ub_dev->usa_reg[DFX_PCT_ERR_CLR]);
	writel(usa[USA_ERR_ST], ub_dev->regs[bus_reg_num] + ub_dev->usa_reg[USA_ERR_ST]);
}

static void aa_logging_parse_route(struct ub_device *ub_dev, u32 bus_reg_num)
{
	u32 i;
	u32 aa[AA_NUM_MAX];

	for (i = 0; i < AA_NUM_MAX; ++i)
		aa[i] = readl(ub_dev->regs[bus_reg_num] + ub_dev->aa_reg[i]);

	if (!aa[AA_INTR_STATUS]) {
		dev_err(ub_dev->dev, "bus 0x%x no aa err\n", bus_reg_num);
		return;
	}

	dev_err(ub_dev->dev, "ub error\n===============================\n"
			"bus_num:0x%x, bus_name:%s\n", bus_reg_num,
				ub_dev->parseddata.bus_name[bus_reg_num]);
	pr_err("aa_err: 0x%x, aa_intr_status: 0x%x\n", aa[AA_ERR], aa[AA_INTR_STATUS]);
	pr_err("pd_reg_dfx0: 0x%x\n"
		"pd_reg_dfx1: 0x%x\n"
		"pd_reg_dfx2: 0x%x\n"
		"pd_reg_dfx3: 0x%x\n",
			aa[PD_REG_DFX0], aa[PD_REG_DFX1], aa[PD_REG_DFX2], aa[PD_REG_DFX3]);

	pr_err("pd_reg_dfx4: 0x%x\n"
		"pd_reg_dfx5: 0x%x\n"
		"pd_reg_dfx6: 0x%x\n"
		"pd_reg_dfx7: 0x%x\n",
			aa[PD_REG_DFX4], aa[PD_REG_DFX5], aa[PD_REG_DFX6], aa[PD_REG_DFX7]);

	pr_err("pd_crsp_dfx0: 0x%x\n"
		"pd_crsp_dfx1: 0x%x\n"
		"pd_crsp_dfx2: 0x%x\n",
			aa[PD_CRSP_DFX0], aa[PD_CRSP_DFX1], aa[PD_CRSP_DFX2]);

	pr_err("pd_srsp_dfx0: 0x%x\n"
		"pd_srsp_dfx1: 0x%x\n"
		"pd_srsp_dfx2: 0x%x\n",
			aa[PD_SRSP_DFX0], aa[PD_SRSP_DFX1], aa[PD_SRSP_DFX2]);

	pr_err("pd_wdat_dfx0: 0x%x\n"
		"pd_wdat_dfx1: 0x%x\n"
		"pd_wdat_dfx2: 0x%x\n",
			aa[PD_WDAT_DFX0], aa[PD_WDAT_DFX1], aa[PD_WDAT_DFX2]);

	pr_err("pd_rdat_dfx0: 0x%x\n"
		"pd_rdat_dfx1: 0x%x\n"
		"pd_rdat_dfx2: 0x%x\n",
			aa[PD_RDAT_DFX0], aa[PD_RDAT_DFX1], aa[PD_RDAT_DFX2]);

	pr_err("pd_slv_pwr_dfx: 0x%x\n", aa[PD_SLV_PWR_DFX]);

	writel(aa[AA_INTR_STATUS], ub_dev->regs[bus_reg_num] + ub_dev->aa_reg[AA_INTR_CLR]);
}

static void ub_logging_dump(struct ub_device *ub_dev, u32 bus_reg_num)
{

	enum ub_bustype bustype = get_bus_err_type(ub_dev, bus_reg_num);

	switch (bustype) {
	case BUS_ERR_PAXC:
		paxc_logging_parse_route(ub_dev, bus_reg_num);
		break;
	case BUS_ERR_USA:
		usa_logging_parse_route(ub_dev, bus_reg_num);
		break;
	case BUS_ERR_AA:
		aa_logging_parse_route(ub_dev, bus_reg_num);
		break;
	default:
		dev_err(ub_dev->dev, "no matching bustype\n");
		break;
	}
}

#if IS_ENABLED(CONFIG_XRING_UB_TMO_WORKAROUND)
static bool is_ub_tmo_err(struct ub_device *ub_dev, u32 bus_reg_num)
{
	u64 bus_mask = BIT(bus_reg_num);
	u32 stat = 0;

	if (ub_dev->bus_err_mask[BUS_ERR_PAXC] & bus_mask) {
		stat = readl(ub_dev->regs[bus_reg_num] + ub_dev->paxc_addr[PCT_TMO_STATUS]);
		/* check whether it is paxc tmo */
		if (stat & ub_dev->paxc_tmo_mask) {
			dev_err(ub_dev->dev, "paxc tmo err\n");
			return true;
		}
	} else if (ub_dev->bus_err_mask[BUS_ERR_USA] & bus_mask) {
		stat = readl(ub_dev->regs[bus_reg_num] + ub_dev->usa_reg[USA_ERR_ST]);
		/* check whether it is usa tmo */
		if (stat & ub_dev->usa_tmo_mask) {
			dev_err(ub_dev->dev, "usa tmo err\n");
			return true;
		}
	}

	return false;
}

#define UB_TMO_WORKAROUND_DELAY		512
static void ub_tmo_workaround(struct ub_device *ub_dev)
{
	u32 i;
	u32 j;
	u32 intr_max = (1 << ub_dev->bus_num) - 1;
	const struct ub_reg_bit_mapping *map = NULL;
	u32 intr = readl(ub_dev->err_irq_reg + UB_INTR_ST);

	if (intr > intr_max) {
		dev_err(ub_dev->dev, "ub error index is out of range: 0x%x\n", intr);
		return;
	}

	for (i = 0; i < ub_dev->bus_num; i++) {
		if (intr & BIT(i)) {
			map = &g_ub_reg_bitmap[i];

			for (j = map->start; j < map->start + map->count; j++) {
				if (is_ub_tmo_err(ub_dev, j)) {
					dev_err(ub_dev->dev, "ub tmo delay\n");
					mdelay(UB_TMO_WORKAROUND_DELAY);
					return;
				}
			}
		}
	}
}
#endif

static int huf_logging_cb(struct ub_device *huf_dev, u32 bus_num)
{
	int ret;

	if (bus_num >= HUF_NUM_MAX) {
		pr_err("[xr_dfx][huf]: invalid bus_num %d\n", bus_num);
		return -EINVAL;
	}

	spin_lock(&huf_bus_ops_lock);
	if (!huf_dev->huf_bus_ops_info[bus_num] || !huf_dev->huf_bus_ops_info[bus_num]->cb) {
		spin_unlock(&huf_bus_ops_lock);
		return -ENXIO;
	}

	/* if bus callback registed, call bus callback */
	dev_err(huf_dev->dev, "%d huf callback exist", bus_num);
	ret = huf_dev->huf_bus_ops_info[bus_num]->cb(huf_dev->huf_bus_ops_info[bus_num]->data);
	spin_unlock(&huf_bus_ops_lock);

	if (ret < 0)
		dev_err(huf_dev->dev, "%d huf callback failed", bus_num);

	return ret;
}

static void ub_error(struct ub_device *ub_dev)
{
	u32 i;
	u32 bus_num = 0;
	u32 index;
	u32 index_max = (1 << ub_dev->bus_num) - 1;

#if IS_ENABLED(CONFIG_XRING_UB_TMO_WORKAROUND)
	ub_tmo_workaround(ub_dev);
#endif

	/* readl interrupt aggregation register */
	index = readl(ub_dev->err_irq_reg + UB_INTR_ST);

	if (index > index_max) {
		dev_err(ub_dev->dev, "ub error index is out of range.\n");
		return;
	}

	dev_err(ub_dev->dev, "ub intr = 0x%x\n", index);

	/* Traverse each bit of the index. If the current bit is 1,
	 * print the register information. Otherwise, determine whether
	 * the value of the next bit in the segment is 1.
	 */

	for_each_set_bit(bus_num, (unsigned long *)&index, sizeof(index) * BITS_PER_BYTE) {
		const struct ub_reg_bit_mapping *map = NULL;
		u32 start;
		u32 count;

		if (bus_num >= UB_BUS_NUM) {
			pr_err("bus_num %u exceeds max\n", bus_num);
			break;
		}

		map = &g_ub_reg_bitmap[bus_num];
		start = map->start;
		count = map->count;

		if (huf_logging_cb(ub_dev, bus_num) >= 0)
			continue;

		pr_err("bus_num=0x%x, start:0x%x, count:0x%x\n", bus_num, start, count);
		for (i = start; i < start + count; i++)
			ub_logging_dump(ub_dev, i);
	}

}

static int ub_error_notify(struct notifier_block *nb, unsigned long event, void *buf)
{
	struct ub_device *ub_dev = get_ub();

	ub_error(ub_dev);

	return 0;
}

static struct notifier_block ub_error_block = {
	.notifier_call = ub_error_notify,
	.priority = INT_MAX,
};

static irqreturn_t ub_error_irq(int irq, void *data)
{
	struct ub_device *ub_dev = (struct ub_device *)data;

	ub_error(ub_dev);

	ub_exception_process(ub_dev);

	return IRQ_HANDLED;
}

static int ub_irq_parse(struct platform_device *pdev, struct ub_device *ub_dev)
{
	int ret;
	int irq_num;

	/* remap interrupt aggregation register ** remap interrupt aggregation register */
	ub_dev->err_irq_reg = devm_ioremap_resource_byname_no_req_region(pdev, "bus-intr-reg");
	if (!ub_dev->err_irq_reg) {
		dev_err(&pdev->dev, "Cannot map device memory\n");
		return -ENOMEM;
	}

	irq_num = platform_get_irq(pdev, 0);
	if (irq_num <= 0) {
		dev_err(&pdev->dev, "IRQ index %u not found\n", irq_num);
		return -ENXIO;
	}

	ret = devm_request_irq(&pdev->dev, irq_num, ub_error_irq, IRQF_SHARED, pdev->name, ub_dev);
	if (ret) {
		dev_err(&pdev->dev, "failed to request irq\n");
		return ret;
	}

	writel(UB_INTR_MERGE_UNMASK, ub_dev->err_irq_reg);

	return 0;
}

static int ub_probe(struct platform_device *pdev)
{
	int ret;
	int i;
	struct ub_device *ub_dev = NULL;

	ub_dev = devm_kzalloc(&pdev->dev, sizeof(struct ub_device), GFP_KERNEL);
	if (!ub_dev)
		return -ENOMEM;
	ub_dev->dev = &pdev->dev;

	ret = ub_dt_parse(pdev->dev.of_node, ub_dev);
	if (ret) {
		dev_err(&pdev->dev, "failed to assign device tree parsing\n");
		return ret;
	}

	ret = ub_name_parse(ub_dev);
	if (ret) {
		dev_err(&pdev->dev, "failed to parse ub name\n");
		return ret;
	}

	ret = error_mask_dt_parse(pdev->dev.of_node, ub_dev);
	if (ret) {
		dev_err(&pdev->dev, "failed to parse error mask\n");
		return ret;
	}

	/* ub bus has 44 dfx regs base addrs */
	for (i = 0; i < ub_dev->bus_reg_num; ++i) {
		ub_dev->regs[i] = devm_ioremap_resource_no_req_region(pdev, i);

		if (ub_dev->regs[i] == NULL) {
			dev_err(&pdev->dev, "failed to claim register region\n");
			return -ENOENT;
		}
	}

	ub_dev->usa_addr_reg = devm_ioremap_resource_byname_no_req_region(pdev, "usa-addr-reg");
	if (!ub_dev->usa_addr_reg) {
		dev_err(ub_dev->dev, "Cannot map usa-addr-reg\n");
		return -ENOMEM;
	}

	ub_dev->ddr_type = readl(ub_dev->usa_addr_reg + ub_dev->usa_reg[DDR_TYPE]);

	ub_dev->usa_tmo_en = devm_ioremap_resource_byname_no_req_region(pdev, "usa-tmo-en");
	if (!ub_dev->usa_tmo_en) {
		dev_err(ub_dev->dev, "Cannot map usa-tmo-en\n");
		return -ENOMEM;
	}

	dev_info(&pdev->dev, "%d\n", __LINE__);

	set_ub(ub_dev);

	ret = atomic_notifier_chain_register(&panic_notifier_list, &ub_error_block);
	if (ret) {
		dev_err(&pdev->dev, "Fail to register ub notifier\n");
		g_ub_dev = NULL;
		return ret;
	}

	ret = ub_exception_init(ub_dev);
	if (ret) {
		dev_err(&pdev->dev, "ub_exception_init failed\n");
		return ret;
	}

	ret = ub_irq_parse(pdev, ub_dev);
	if (ret) {
		dev_err(&pdev->dev, "failed to parse irq\n");
		atomic_notifier_chain_unregister(&panic_notifier_list, &ub_error_block);
		g_ub_dev = NULL;
		return ret;
	}

	dev_info(&pdev->dev, "success %d\n", __LINE__);
	return 0;
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
static int ub_remove(struct platform_device *pdev)
#else
static void ub_remove(struct platform_device *pdev)
#endif
{
	atomic_notifier_chain_unregister(&panic_notifier_list, &ub_error_block);
	ub_exception_remove(g_ub_dev);
	g_ub_dev = NULL;

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 12, 0))
	return 0;
#endif
}

static const struct of_device_id ub_of_match[] = {
	{ .compatible = "xring,o3,unifybus" },
	{},
};

static struct platform_driver ub_driver = {
	.probe     = ub_probe,
	.remove    = ub_remove,
	.driver    = {
		.name  = "unifybus",
		.of_match_table = of_match_ptr(ub_of_match),
	},
};

module_platform_driver(ub_driver);

MODULE_AUTHOR("Ren Jie");
MODULE_DESCRIPTION("ub Driver");
MODULE_LICENSE("GPL");
