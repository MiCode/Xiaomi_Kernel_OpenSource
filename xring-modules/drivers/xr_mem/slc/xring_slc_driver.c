// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#include <linux/module.h>
#include <linux/of_reserved_mem.h>
#include <linux/platform_device.h>
#include <linux/mod_devicetable.h>
#include <linux/of.h>
#include <linux/interrupt.h>
#include <linux/delay.h>
#include <linux/cpuhotplug.h>
#include <linux/panic_notifier.h>
#include <linux/vmalloc.h>
#include <linux/fs.h>
#include <linux/miscdevice.h>
#include <linux/uaccess.h>
#include <dt-bindings/xring/platform-specific/lpis_actrl.h>
#include <dt-bindings/xring/common/mntn/mdr_pub.h>
#include <soc/xring/dfx_switch.h>
#include "xring_slc_priv.h"

static struct xring_slc_device *g_slc_dev;
/*
 * Protects g_slc_dev against TOCTOU race between ioctl and remove.
 * ioctl holds read lock for the full duration of the call.
 * remove holds write lock after misc_deregister to drain in-flight ioctls
 * and then nullifies g_slc_dev before releasing resources.
 */
static DECLARE_RWSEM(g_slc_rwsem);

inline struct xring_slc_device *get_slc_dev(void)
{
	return g_slc_dev;
}

static u32 __slc_get_partid_used_bytes(struct xring_slc_device *slc, enum slc_partid id)
{
	int i;
	u32 quota_cnt = 0;

	if (slc->core_ops.is_available())
		return 0;

	for_each_uha_slice(i)
		quota_cnt += slc->hw_ops.get_quota_cnt(slc, i, id);

	return quota_cnt;
}

static bool slc_is_partid_bypass(enum slc_partid id)
{
	struct xring_slc_device *slc = get_slc_dev();

	if (id < 0 || id >= PARTID_MAX) {
		slc_err("err partid: %d, out of range.", id);
		return false;
	}
	return slc->partid.info[id].bypass;
}

union index_bits_t {
	u16 val;
	struct {
		u16 idx0 : 1;
		u16 idx1 : 1;
		u16 idx2 : 1;
		u16 idx3 : 1;
		u16 idx4 : 1;
		u16 idx5 : 1;
		u16 idx6 : 1;
		u16 idx7 : 1;
		u16 idx8 : 1;
		u16 idx9 : 1;
		u16 idx10 : 1;
		u16 idx11 : 1;
		u16 rev : 4;
	} bits;
};

static void slc_get_hash_paddr_from_paddr(u64 paddr, u16 *hash_index, u64 *hash_paddr, u8 *hash_slice)
{
	union index_bits_t index;
	u8 slice;
	u64 new_paddr;

	// get hash index
	index.bits.idx0 = GET_REG_BIT(paddr, 21) | GET_REG_BIT(paddr, 7) | GET_REG_BIT(paddr, 29);
	index.bits.idx1 = GET_REG_BIT(paddr, 22) | GET_REG_BIT(paddr, 10) | GET_REG_BIT(paddr, 30);
	index.bits.idx2 = GET_REG_BIT(paddr, 23) | GET_REG_BIT(paddr, 11) | GET_REG_BIT(paddr, 31);
	index.bits.idx3 = GET_REG_BIT(paddr, 24) | GET_REG_BIT(paddr, 12) | GET_REG_BIT(paddr, 32);
	index.bits.idx4 = GET_REG_BIT(paddr, 25) | GET_REG_BIT(paddr, 13);
	index.bits.idx5 = GET_REG_BIT(paddr, 26) | GET_REG_BIT(paddr, 14);
	index.bits.idx6 = GET_REG_BIT(paddr, 27) | GET_REG_BIT(paddr, 15);
	index.bits.idx7 = GET_REG_BIT(paddr, 28) | GET_REG_BIT(paddr, 16);
	index.bits.idx8 = GET_REG_BIT(paddr, 17);
	index.bits.idx9 = GET_REG_BIT(paddr, 18);
	index.bits.idx10 = GET_REG_BIT(paddr, 19);
	index.bits.idx11 = GET_REG_BIT(paddr, 20);
	index.bits.rev = 0;

	// get hash slice
	slice = (u8)GET_REG_BITS(paddr, 9, 8); // interleave_mode: 256B

	// get hash paddr
	new_paddr = (GET_REG_BITS(paddr, 54, 21) << 1) | GET_REG_BIT(paddr, 6);

	*hash_index = index.val;
	*hash_paddr = new_paddr;
	*hash_slice = slice;

	slc_debug("paddr: %llx, hash_index: %x, hash_paddr: %llx, hash_slice: %x", paddr, index.val, new_paddr, slice);
}

void slc_dbg_dump_addr(struct xring_slc_device *slc, u64 paddr)
{
	u64 dmem, new_paddr;
	u16 index;
	u8 slice = GET_REG_BITS(paddr, 9, 8); // interleave_mode: 256B
	char *buf;
	size_t size = PAGE_SIZE * 10;
	ssize_t sz = 0;

	/* Print each partid's info */
	buf = kzalloc(size, GFP_KERNEL);
	if (!buf)
		return;

	sz += scnprintf(buf + sz, size - sz, "dump addr start paddr: %llx\n", paddr);
	if (slc->platform == PLATFORM_FPGA) { // FPGA
		if (slc->addr_hash) {
			index = (GET_REG_BITS(paddr, 17, 10) << 1) | GET_REG_BIT(paddr, 7);
			new_paddr = (GET_REG_BITS(paddr, 53, 19) << 1) | GET_REG_BIT(paddr, 6);
		} else {
			index = (GET_REG_BITS(paddr, 17, 10) << 1) | GET_REG_BIT(paddr, 7);
			new_paddr = (GET_REG_BITS(paddr, 52, 19) << 1) | GET_REG_BIT(paddr, 6);
		}
	} else { // EMU & ASIC
		if (slc->addr_hash) {
			slc_get_hash_paddr_from_paddr(paddr, &index, &new_paddr, &slice);
		} else {
			index = (GET_REG_BITS(paddr, 20, 10) << 1) | GET_REG_BIT(paddr, 7);
			new_paddr = (GET_REG_BITS(paddr, 54, 21) << 1) | GET_REG_BIT(paddr, 6);
		}
	}

	sz += scnprintf(buf + sz, size - sz, "index: %x, slice: %x, match paddr: %llx\n", index, slice, new_paddr);

	if (slc->mem_lp)
		if (slc->hw_ops.lp_dynamic_control(slc, false, true))
			slc_info("close dynamic lp control failed, exit dump addr.");

	for (int way = 0; way < NR_SLC_WAY; way++) {     // search way, who's tag match paddr
		// add pg way; if way bad,continue;
		if (!GET_REG_BIT(slc->way_bitmap, way))
			continue;

		u64 tag = slc->hw_ops.dbg_get_tag(slc, 0x0, way, index, slice) & 0x7FFFFFFFF; // bit[34:0]

		sz += scnprintf(buf + sz, size - sz, "uha%d's search way: %d, index:%d tag: %llx\n", slice, way, index, tag);
		if (tag == new_paddr) {
			sz += scnprintf(buf + sz, size - sz, "====uha%d's cacheline===\n", slice);
			for (int chunk_id = 0; chunk_id < 8; chunk_id++) { // traverse 8 chunk
				dmem = slc->hw_ops.dbg_get_dmem(slc, chunk_id, way, index, slice);
				// print matrix of cacheline, which is 64B
				sz += scnprintf(buf + sz, size - sz, "%02llx %02llx %02llx %02llx %02llx %02llx %02llx %02llx\n",
					GET_REG_BITS(dmem,  7,  0), GET_REG_BITS(dmem, 15,  8),
					GET_REG_BITS(dmem, 23, 16), GET_REG_BITS(dmem, 31, 24),
					GET_REG_BITS(dmem, 39, 32), GET_REG_BITS(dmem, 47, 40),
					GET_REG_BITS(dmem, 55, 48), GET_REG_BITS(dmem, 63, 56));
			}
			// print tag's flag, only used idx0 chunk
			slc->hw_ops.dbg_get_flag(slc, 0, way, index, slice);
			sz += scnprintf(buf + sz, size - sz, "===============================\n");
			// slc_info("===============================");
		}
	}

	kfree(buf);

	if (slc->mem_lp)
		if (slc->hw_ops.lp_dynamic_control(slc, true, false))
			slc_info("open dynamic lp control failed, exit dump addr.");
}

static int slc_dbg_dump_all(char *buf, ssize_t len)
{
	ssize_t sz = 0, write_sz;
	int max_index;
	u64 tag;
	u64 tag_addr;
	union slc_cfg_dbg_tmem_data1_t tag_flag;
	struct xring_slc_device *slc = get_slc_dev();

	if (!buf || !len) {
		slc_err("buf is null or len is 0");
		return -EINVAL;
	}

	if (slc->platform == PLATFORM_FPGA) {/* fpga */
		max_index = NR_SLC_INDEX_FPGA;
		if (slc->is_pg)
			max_index = NR_SLC_INDEX_FPGA * 3/4;
	} else {
		max_index = NR_SLC_INDEX;
		if (slc->is_pg)
			max_index = NR_SLC_INDEX * 3/4;
	}

	if (slc->mem_lp)
		if (slc->hw_ops.lp_dynamic_control(slc, false, true))
			slc_info("close dynamic lp control failed, exit dump all addr.");

	slc_info("=============dump start==================");
	for (int slice = 0; slice < NR_SLC_SLICE; slice++) {
		for (int way = 0; way < NR_SLC_WAY; way++) {     // search way, who's tag match paddr
			if (!GET_REG_BIT(slc->way_bitmap, way))
				continue;

			for (int index = 0; index < max_index; index++) {     // search index, who's tag match paddr
				if (len - sz <= SLC_CACHELINE_SZ) {
					slc_warn("buf is full, exit dump all addr.");
					return sz;
				}

				tag = slc->hw_ops.dbg_get_tag(slc, 0x0, way, index, slice);
				tag_addr = tag & 0x7FFFFFFFF;
				tag_flag = (union slc_cfg_dbg_tmem_data1_t)(u32)(tag >> 32);

				write_sz = scnprintf(buf + sz, len - sz, "uha%d's search way: %d, index:%d tag: %llx\n", slice, way, index, tag);
				if (write_sz > 0)
					sz += write_sz;
				if (len - sz <= SLC_CACHELINE_SZ) {
					slc_warn("buf is full, exit dump all addr.");
					return sz;
				}

				write_sz = scnprintf(buf + sz, len - sz,
				"tag addr:%10llx|NS:%d|P:%d|MH:%d|RT:%d|D:%d|V:%d|E:%d\n",
					tag_addr,
					tag_flag.reg.ns,
					tag_flag.reg.partid,
					tag_flag.reg.mhit,
					tag_flag.reg.rntype,
					tag_flag.reg.dirty,
					tag_flag.reg.valid,
					tag_flag.reg.ecc);
				if (write_sz > 0)
					sz += write_sz;
				if (len - sz <= SLC_CACHELINE_SZ) {
					slc_warn("buf is full, exit dump all addr.");
					return sz;
				}

				u64 dmem0 = slc->hw_ops.dbg_get_dmem(slc, 0, way, index, slice);
				u64 dmem1 = slc->hw_ops.dbg_get_dmem(slc, 1, way, index, slice);
				u64 dmem2 = slc->hw_ops.dbg_get_dmem(slc, 2, way, index, slice);
				u64 dmem3 = slc->hw_ops.dbg_get_dmem(slc, 3, way, index, slice);
				u64 dmem4 = slc->hw_ops.dbg_get_dmem(slc, 4, way, index, slice);
				u64 dmem5 = slc->hw_ops.dbg_get_dmem(slc, 5, way, index, slice);
				u64 dmem6 = slc->hw_ops.dbg_get_dmem(slc, 6, way, index, slice);
				u64 dmem7 = slc->hw_ops.dbg_get_dmem(slc, 7, way, index, slice);
				// print matrix of cacheline, which is 64B  // 8 chunk换行


				write_sz = scnprintf(buf + sz, len - sz,
					"dmem: %08llx %08llx %08llx %08llx %08llx %08llx %08llx %08llx %08llx %08llx %08llx %08llx %08llx %08llx %08llx %08llx\n",
					GET_REG_BITS(dmem0, 31,  0), GET_REG_BITS(dmem0, 63,  32),
					GET_REG_BITS(dmem1, 31,  0), GET_REG_BITS(dmem1, 63,  32),
					GET_REG_BITS(dmem2, 31,  0), GET_REG_BITS(dmem2, 63,  32),
					GET_REG_BITS(dmem3, 31,  0), GET_REG_BITS(dmem3, 63,  32),
					GET_REG_BITS(dmem4, 31,  0), GET_REG_BITS(dmem4, 63,  32),
					GET_REG_BITS(dmem5, 31,  0), GET_REG_BITS(dmem5, 63,  32),
					GET_REG_BITS(dmem6, 31,  0), GET_REG_BITS(dmem6, 63,  32),
					GET_REG_BITS(dmem7, 31,  0), GET_REG_BITS(dmem7, 63,  32));
				if (write_sz > 0)
					sz += write_sz;
				if (len - sz <= SLC_CACHELINE_SZ) {
					slc_warn("buf is full, exit dump all addr.");
					return sz;
				}
			}
		}
	}

	slc_info("=============dump end==================");

	if (slc->mem_lp)
		if (slc->hw_ops.lp_dynamic_control(slc, true, false))
			slc_info("open dynamic lp control failed, exit dump all addr.");

	return sz;
}

static int slc_get_partid_status(struct xring_slc_device *slc, char *buf, size_t len, unsigned int bitmap)
{
	int i;
	size_t sz = 0;

	sz = scnprintf(buf + sz, len - sz - 2,
		"ID bypass | quota_h quota_l quota_cnt | lookup alloc | replace sticky prio | policy | read write gpu | vwdb\n");
	for_each_partid(i) {
		if (!GET_REG_BIT(bitmap, i))
			continue;
		if (sz >= len) {
			slc_err("buffer overflow: %zu %zu", sz, len);
			break;
		}
		sz += scnprintf(buf + sz, len - sz - 2,
			"%2d %6u | %7u %7u %9u | %6x %5x | %7x %6x %4x | %6x | %4x %5x %s | %4llu\n",
			slc->partid.info[i].id,
			slc->partid.info[i].bypass,
			slc->partid.info[i].quota_high,
			slc->partid.info[i].quota_low,
			slc->hw_ops.read_counter(slc, UHA_CFG_PARTIDx_QUOTA_CNT(i)),
			slc->partid.info[i].lookup_way_bitmap,
			slc->partid.info[i].alloc_way_bitmap,
			slc->partid.info[i].same_partid_replace,
			slc->partid.info[i].same_pri_sticky,
			slc->partid.info[i].prio,
			slc->partid.info[i].replace_policy,
			slc->partid.info[i].read_mode,
			slc->partid.info[i].write_mode,
			slc->partid.info[i].alloc_policy_overwrite ? "yes" : " --",
			GET_REG_BIT(slc->vwdb_partid_bitmap, i));
	}

	return sz;
}

static int slc_dfx_info(struct xring_slc_device *slc, unsigned int bitmap)
{
	char *buf;
	size_t size = PAGE_SIZE * 30;
	u32 data_len;
	bool is_detail = ((bitmap & slc->way_bitmap) == slc->way_bitmap) ? true : false;
	int ret = 0;

	/* Print each partid's info */
	buf = vmalloc(size);
	if (!buf)
		return -ENOMEM;

	slc_get_partid_status(slc, buf, size, bitmap);
	slc_info("%s", buf);
	vfree(buf);
	buf = NULL;

	/* dump err irq state */
	slc->hw_ops.dump_all_err_register(slc, is_detail);

	/* dump tag&data mem via netlink to savelog */
	if (is_detail) {
		size = 64 * 1024 * 1024;
		buf = vmalloc(size);
		if (!buf)
			return 0;
		ret = slc_dbg_dump_all(buf, size);

		if (ret > 0 && ret < size)
			data_len = ret;
		else
			data_len = size;

		/* store dump data to proc node buffer */
		slc_info("dump dfx data len %u\n", data_len);
	}

	return ret;
}

static void reset_cmo_id(int cmo_id)
{
	unsigned long flags;

	spin_lock_irqsave(&g_slc_dev->cmo_send_lock, flags);
	g_slc_dev->cmo_ready[cmo_id] = 1;
	spin_unlock_irqrestore(&g_slc_dev->cmo_send_lock, flags);
}


static int check_each_cfgcmo_state(struct xring_slc_device *slc, u8 slice, u8 cmo_id, u32 reg_val)
{
	u8 status, details;
	bool is_half, is_cfg_done, is_exe_done;
	int offset = ((cmo_id) % 4) * 8;

	status = GET_REG_BITS(reg_val, offset + 8, offset);
	is_half     = GET_REG_BIT(status, 0);
	is_cfg_done = GET_REG_BIT(status, 1);
	is_exe_done = GET_REG_BIT(status, 2);
	details     = GET_REG_BITS(status, 4, 3);

	if (status == CFGCMO_STATE_SUCCESS)
		return 0;

	if (details) {
		slc_info("uha%d's cmo_state: is_half(0):%d, is_cfg_done(0):%d, is_exe_done(1):%d, err_code(0):%d case3",
				slice, is_half, is_cfg_done, is_exe_done, details);
		slc->hw_ops.clear_irq_raw(slc, UHA_CFGCMO_ERR_INTR_IRQ, 4, cmo_id);
		reset_cmo_id(cmo_id); // err cmo by event
		return -EINVAL;
	}

	slc_debug("uha%d's cmo_state: is_half(0):%d, is_cfg_done(0):%d, is_exe_done(1):%d, err_code(0):%d case1",
		slice, is_half, is_cfg_done, is_exe_done, details);

	return -EAGAIN;
}

static int check_all_cfgcmo_state(struct xring_slc_device *slc, u8 cmo_id)
{
	int slice_id;
	u32 reg_val;
	int ret = 0;

	for_each_uha_slice(slice_id) {
		reg_val  = slc->hw_ops.get_irq_status(slc, UHA_CFGCMO_ERR_INTR_IRQ, slice_id, 0x4 * (cmo_id / 4));
		slc_debug("state:%x, slice:%x, cmod id:%d", reg_val, slice_id, cmo_id);
		ret = check_each_cfgcmo_state(slc, slice_id, cmo_id, reg_val);
		if (ret)
			break;
	}

	return ret;
}

#define SLC_WAIT_CFGCMO_STATE_TIMEOUT 100000
#define CFGCMO_STATE_RTY_TIME 10
static int check_cfgcmo_state(struct xring_slc_device *slc, u8 cmo_id)
{
	int retry_cnt = SLC_WAIT_CFGCMO_STATE_TIMEOUT / CFGCMO_STATE_RTY_TIME; // 100ms/10us = 10000 times
	int state;
	bool err_flag = true;

	while (retry_cnt-- > 0) {
		udelay(CFGCMO_STATE_RTY_TIME); // wait 10us for next check
		state = check_all_cfgcmo_state(slc, cmo_id);
		if (!state) {
			err_flag = false;
			break;
		}
	}
	if (err_flag) {
		slc_err("cfgcmo timeout after %dus, cmo_id=%d", SLC_WAIT_CFGCMO_STATE_TIMEOUT, cmo_id);
		return -ETIMEDOUT;
	}

	reset_cmo_id(cmo_id); // success cmo
	return 0;
}

static int pick_cmo_id(struct xring_slc_device *slc)
{
	int retry_cnt = 0, cnt = 0, cmo_id = 0;
	bool picked = false;
	unsigned long flags;

pick_again:
	spin_lock_irqsave(&slc->cmo_send_lock, flags);
	for (cmo_id = 0; cmo_id < CMO_MAX; cmo_id++) {
		if (slc->cmo_ready[cmo_id]) {
			slc->cmo_ready[cmo_id] = 0;
			picked = true;
			break;
		}
	}
	spin_unlock_irqrestore(&slc->cmo_send_lock, flags);

	if (picked) {
		slc_debug("pick cmo_id: %d", cmo_id);
		return cmo_id;
	}

	// slowpath: re-check all cmo_state
	for (cmo_id = 0; cmo_id < CMO_MAX; cmo_id++) {
		if (!check_cfgcmo_state(slc, cmo_id)) {
			slc_info("slowpath: cmo_id-%d is ready again.", cmo_id);
			cnt++;
		}
	}

	if (cnt && ++retry_cnt < 3)
		goto pick_again;

	slc_err("all cmo_id not available.");
	return -EINVAL;
}

static int slc_check_available(void)
{
	if (!atomic_read(&g_slc_dev->is_available)) {
		slc_err("slc is not available.");
		return -ENODEV;
	}
	return 0;
}

static int slc_dynamic_bypass(struct xring_slc_device *slc, u32 bypass_bitmap, bool l3_exclusive)
{
	return slc->hw_ops.dynamic_bypass(slc, bypass_bitmap, l3_exclusive);
}

static int slc_dynamic_enable(struct xring_slc_device *slc, u32 enable_bitmap, bool l3_exclusive)
{
	return slc->hw_ops.dynamic_enable(slc, enable_bitmap, l3_exclusive);
}

static int slc_power_up(struct xring_slc_device *slc)
{
	int ret;

	if (atomic_read(&slc->is_available)) {
		slc_info("slc is already available");
		return 0;
	}

	ret = slc->hw_ops.power_up(slc);
	if (ret) {
		slc_err("power up failed.");
		return ret;
	}

	atomic_set(&slc->is_available, 1);
	slc_info("power up success. pg_status: 0x%x, way_bitmap:0x%x.", slc->is_pg, slc->way_bitmap);

	return 0;
}

static int slc_power_down(struct xring_slc_device *slc)
{
	int ret;
	int i;

	// avaid power down again
	if (slc->core_ops.is_available()) /* Return 0 if already powered down */
		return 0;

	ret = slc->hw_ops.power_down(slc);
	if (ret) {
		slc_err("power down failed.");
		return ret;
	}

	atomic_set(&slc->is_available, 0);
	slc->partid.bypass_bitmap = 0xFFFFFFFF;/* all partid default bypass*/
	for_each_partid(i)
		slc->partid.info[i].bypass = 1;

	slc_info("power down success.");

	return 0;
}

static int slc_get_pg_status(struct xring_slc_device *slc)
{
	int bad_counts;
	int ret = slc->hw_ops.get_uha_pg_status(slc);

	if (ret) {
		slc_err("get slc pg statsus failed.");
		return ret;
	}

	// all good or only one waygroups bad can power on
	bad_counts = 0;
	for (int i = 0; i < WAYGROUP_NUM; i++)
		if (!GET_REG_BIT(slc->way_bitmap, i * 4))
			bad_counts++;
	if (bad_counts > 1)
		ret = -EINVAL;

	slc_info("get slc pg status:0x%0x, way_bitmap:0x%x, badcounts: %d success.", slc->is_pg, slc->way_bitmap, bad_counts);

	return ret;
}

static int slc_sync_data2ddr(struct xring_slc_device *slc)
{
	int ret;

	ret = slc->hw_ops.sync_data2ddr(slc);
	if (ret) {
		slc_err("sync data to ddr failed.");
		return ret;
	}

	return 0;
}

/**
 * @is_secure: sw run in xsp when is_secure is true
 * @ops_type: 0: clean shared, 1: clean invalid, 2: make invalid
 * @ops_dim: 0: way bitmap, 1: partid bitmap, 2: addr, 3: partid + way bitmap
 * @ops_sync: 1: event, 2: interrupt
 */
static int slc_cfgcmo_flush_cacheline(struct xring_slc_device *slc, struct cfgcmo_ops_para *para)
{
	int ret, cmo_id;
	u64 x1 = 0, x2 = 0, x3 = 0;
	unsigned long flags;

	if (!slc || !para) {
		slc_err("slc or para is NULL.");
		return -EINVAL;
	}

	if (slc->core_ops.is_available()) {
		slc_err("slc is not available.");
		return -EINVAL;
	}

	cmo_id = pick_cmo_id(slc);

	if (cmo_id < 0) {
		slc_err("pick cmo_id failed.");
		return -EINVAL;
	}

	if (!para->is_secure) {
		spin_lock_irqsave(&slc->cmo_send_lock, flags);
		ret = slc->hw_ops.send_cmo_data(slc, para, cmo_id);
		spin_unlock_irqrestore(&slc->cmo_send_lock, flags);
	} else {
		x1 = (cmo_id & 0xFF) | ((para->ops_type << 8) & 0xff00) | ((para->ops_dim << 16) & 0xff0000);
		switch (para->ops_dim) {
		case CMO_WAY:
			x2 = para->way_bitmap;
			break;
		case CMO_PARTID:
			x2 = para->partid_bitmap;
			break;
		case CMO_ADDR_64:
		case CMO_ADDR_128:
			x2 = para->start_addr;
			x3 = para->end_addr;
			break;
		case CMO_WAY_PARTID:
			x2 = para->way_bitmap;
			x3 = para->partid;
			break;
		default:
			slc_err("ops dim[%d] is not availble.", para->ops_dim);
			return -EINVAL;
		}

		// send secure cfgcmo
		spin_lock_irqsave(&g_slc_dev->cmo_send_lock, flags);
		ret = slc->hw_ops.secure_cfg_handle(FID_WRAPPER(SLC_CFGCMO_FLUSH), &x1, &x2, &x3);
		spin_unlock_irqrestore(&g_slc_dev->cmo_send_lock, flags);
	}

	if (ret) {
		slc_err("send cfgcmo fail, is_secure: %d", para->is_secure);
		return -EINVAL;
	}

	if (check_cfgcmo_state(slc, cmo_id)) {
		slc_err("send failed.");
		return -EINVAL;
	}

	return 0;
}

static irqreturn_t slc_err_irq_handle(int irq, void *p)
{
	int slice_id;
	u32 reg_val;
	bool is_triggered = false;
	struct xring_slc_device *slc = p;
	int ret = 0;

	for_each_uha_slice(slice_id) {
		reg_val = slc->hw_ops.get_irq_status(slc, UHA_ERR_IRQ, slice_id, 0);
		for (int bit = 0; bit < NR_ERR_IRQ_BIT; ++bit)
			if (GET_REG_BIT(reg_val, bit)) {
				is_triggered = true;
				slc_info("uha%d's err-irq-%d is triggered.", slice_id, bit);

				ret = slc->hw_ops.dump_err_irq_info(slc, slice_id, bit);

				if (ret == 2)
					slc->is_exception = true;
				slc->hw_ops.clear_irq_raw(slc, UHA_ERR_IRQ, slice_id, bit);
			}
	}

	if (slc->is_exception) {
		mdr_syserr_process_for_ap(MODID_XR_AP_SLC_FAULT, 0, 0);
		slc->is_exception = false;
		return IRQ_HANDLED;
	}
	if (is_triggered)
		return IRQ_HANDLED;

	return IRQ_NONE;
}

static irqreturn_t slc_func_irq_handle(int irq, void *p)
{
	int slice_id;
	u32 reg_val;
	bool is_triggered = false;
	struct xring_slc_device *slc = p;

	for_each_uha_slice(slice_id) {
		reg_val = slc->hw_ops.get_irq_status(slc, UHA_FUNC_IRQ, slice_id, 0);
		for (int bit = 0; bit < NR_FUNC_IRQ_BIT; ++bit)
			if (GET_REG_BIT(reg_val, bit)) {
				is_triggered = true;
				slc_info("uha%d's func-irq-%d is triggered.", slice_id, bit);
				slc->hw_ops.clear_irq_raw(slc, UHA_FUNC_IRQ, slice_id, bit);
			}
	}

	if (is_triggered)
		return IRQ_HANDLED;

	return IRQ_NONE;
}

static int partid_init_from_dts(struct platform_device *pdev, struct xring_slc_device *slc)
{
	int i = 0;
	int ret;
	u32 prot;
	const struct device_node *dt_node = pdev->dev.of_node;
	struct device_node *np = NULL;

	spin_lock_init(&slc->partid.lock);
	slc->partid.bypass_bitmap = REG_U32_ALL_ONE;/* all partid default bypass*/

	ret = of_property_read_u32(dt_node, "nr_partid", &prot);
	if (ret < 0) {
		slc_err("can't read dts prot: nr_partid");
		return -EINVAL;
	}
	slc_debug("nr_partid: %d", prot);
	slc->partid.nr = prot;

	slc->partid.info = devm_kzalloc(&pdev->dev, sizeof(struct partid_info) * slc->partid.nr, GFP_KERNEL);
	if (!slc->partid.info)
		return -ENOMEM;

	for_each_child_of_node(dt_node, np) {
		if (!of_node_name_eq(np, "partid"))
			continue;

		if (i >= slc->partid.nr) {
			slc_warn("The number of partid nodes is greater than nr_partid.");
			return 0;
		}
		slc->partid.info[i].bypass = 1;/* all partid default bypass*/
		slc->partid.info[i].dts_enabled = of_device_is_available(np) ? 1 : 0;

		ret = of_property_read_u32(np, "id", &prot);
		if (ret < 0)
			slc_err("can't read dts prot: id, use default value.");
		else
			slc->partid.info[i].id = prot;

		ret = of_property_read_u32(np, "quota_high", &prot);
		if (ret < 0) {
			slc_err("can't read dts prot: quota_high, use default value.");
		} else {
			if (slc->is_pg)
				prot = prot > PG_QUOTA_LINE_MAX ? PG_QUOTA_LINE_MAX : prot;
			slc->partid.info[i].quota_high = prot;
		}

		ret = of_property_read_u32(np, "quota_low", &prot);
		if (ret < 0) {
			slc_err("can't read dts prot: quota_low, use default value.");
		} else {
			if (slc->is_pg)
				prot = prot > PG_QUOTA_LINE_MAX ? PG_QUOTA_LINE_MAX : prot;
			slc->partid.info[i].quota_low = prot;
		}

		ret = of_property_read_u32(np, "lookup_way_bitmap", &prot);
		if (ret < 0) {
			slc_err("can't read dts prot: lookup_way_bitmap, use default value.");
		} else {
			prot &= slc->way_bitmap;
			slc->partid.info[i].lookup_way_bitmap = prot;
		}

		ret = of_property_read_u32(np, "alloc_way_bitmap", &prot);
		if (ret < 0) {
			slc_err("can't read dts prot: alloc_way_bitmap, use default value.");
		} else {
			prot &= slc->way_bitmap;
			slc->partid.info[i].alloc_way_bitmap = prot;
		}

		ret = of_property_read_u32(np, "same_partid_replace", &prot);
		if (ret < 0)
			slc_err("can't read dts prot: same_partid_replace, use default value.");
		else
			slc->partid.info[i].same_partid_replace = prot;

		ret = of_property_read_u32(np, "same_pri_sticky", &prot);
		if (ret < 0)
			slc_err("can't read dts prot: same_pri_sticky, use default value.");
		else
			slc->partid.info[i].same_pri_sticky = prot;

		ret = of_property_read_u32(np, "prio", &prot);
		if (ret < 0)
			slc_err("can't read dts prot: prio, use default value.");
		else
			slc->partid.info[i].prio = prot;

		ret = of_property_read_u32(np, "replace_policy", &prot);
		if (ret < 0)
			slc_err("can't read dts prot: replace_policy, use default value.");
		else
			slc->partid.info[i].replace_policy = prot;

		ret = of_property_read_u32(np, "read_mode", &prot);
		if (ret < 0)
			slc_err("can't read dts prot: read_mode, use default value.");
		else
			slc->partid.info[i].read_mode = prot;

		ret = of_property_read_u32(np, "write_mode", &prot);
		if (ret < 0)
			slc_err("can't read dts prot: write_mode, use default value.");
		else
			slc->partid.info[i].write_mode = prot;

		ret = of_property_read_u32(np, "alloc_policy_sel", &prot);
		if (ret < 0)
			slc_err("can't read dts prot: alloc_policy_sel, use default value.");
		else
			slc->partid.info[i].alloc_policy_overwrite = prot;

		i++;
	}

	return 0;
}

static int slc_irq_init(struct platform_device *pdev, struct xring_slc_device *slc)
{
	int ret;
	int func_irq, err_irq;

	/* register func intr */
	func_irq = platform_get_irq_byname(pdev, "uha-func-irq");
	if (func_irq < 0) {
		slc_err("get uha-func-irq failed.");
		return -EINVAL;
	}
	slc->func_irq = func_irq;

	/* register err intr */
	err_irq = platform_get_irq_byname(pdev, "uha-err-irq");
	if (err_irq < 0) {
		slc_err("get uha-err-irq failed.");
		return -EINVAL;
	}
	slc->err_irq = err_irq;

	ret = devm_request_threaded_irq(slc->dev, slc->func_irq, NULL,
		slc_func_irq_handle, IRQF_ONESHOT, "uha-func-intr", slc);
	if (ret) {
		slc_err("failed to enable uha func irq\n");
		return -EINVAL;
	}

	ret = devm_request_threaded_irq(slc->dev, slc->err_irq, NULL,
		slc_err_irq_handle, IRQF_ONESHOT, "uha-err-intr", slc);
	if (ret) {
		slc_err("failed to enable uha err irq\n");
		return -EINVAL;
	}

	return 0;
}

static int get_lpddr_specs_from_actrl_rsv(struct xring_slc_device *slc, const struct device_node *dt_node)
{
	void __iomem *actrl_va_base;
	int ret;
	u32 base;
	u32 sz;
	u32 val;

	ret = of_property_read_u32_index(dt_node, "acpu_lpis_actrl", 0, &base);
	if (ret) {
		slc_err("can't read dts prot: addr_hash.");
		goto err;
	}
	ret = of_property_read_u32_index(dt_node, "acpu_lpis_actrl", 1, &sz);
	if (ret) {
		slc_err("can't read dts prot: addr_hash.");
		goto err;
	}
	actrl_va_base = ioremap(base, sz);
	if (!actrl_va_base) {
		slc_err("can't map actrl va.");
		goto err;
	}
	val = readl(actrl_va_base + SC_RSV_NS_BASE_5);
	if (GET_REG_BIT(val, 15))
		slc->lpddr = PLATFORM_SPECS_DDR6; /* lpddr6 */
	else
		slc->lpddr = PLATFORM_SPECS_DDR5; /* lpddr5 */
	iounmap(actrl_va_base);

	return 0;

err:
	slc->lpddr = PLATFORM_SPECS_DDR5; /* defualt lpddr5 */
	return -EINVAL;

}

struct dts_regs {
	void __iomem **regs;
	int base_index;
	int count;
};

static int slc_parse_dts(struct platform_device *pdev, struct xring_slc_device *slc)
{
	int ret;
	u32 prot;
	struct resource *res;
	struct device *dev = &pdev->dev;
	const struct device_node *dt_node = pdev->dev.of_node;
	struct dts_regs reg_groups[] = {
		{ slc->ub_uha, 0, NR_UB },
		{ slc->ub_usa, NR_UB, NR_UB },
		{ slc->ub_aa, NR_UB * 2, NR_AA_REG },
	};

	for (int i = 0; i < ARRAY_SIZE(reg_groups); i++) {
		struct dts_regs *group = &reg_groups[i];

		for (int j = 0; j < group->count; j++) {
			int index = group->base_index + j;

			res = platform_get_resource(pdev, IORESOURCE_MEM, index);
			if (!res) {
				slc_err("Failed to get resource at index %d\n", index);
				return -EINVAL;
			}

			group->regs[j] = devm_ioremap(dev, res->start, resource_size(res));
			if (IS_ERR(group->regs[j])) {
				slc_err("Failed to map resource at index %d\n", index);
				return -ENOMEM;
			}
		}
	}

	if (slc_irq_init(pdev, slc)) {
		slc_err("uha (irq) init failed.");
		return -EINVAL;
	}

	/* get partid info from dts */
	if (partid_init_from_dts(pdev, slc)) {
		slc_err("partid_init_from_dts failed.");
		return -EINVAL;
	}

	ret = of_property_read_u32(dt_node, "platform", &prot);
	if (ret < 0)
		slc_err("can't read dts prot: platform.");
	else
		slc->platform = prot;

	ret = of_property_read_u32(dt_node, "addr_hash", &prot);
	if (ret < 0)
		slc_err("can't read dts prot: addr_hash.");
	else
		slc->addr_hash = prot;

	ret = get_lpddr_specs_from_actrl_rsv(slc, dt_node);
	if (ret < 0)
		slc_err("can't read dts prot: lpddr.");

	ret = of_property_read_u32(dt_node, "vwdb", &prot);
	if (ret < 0)
		slc_err("can't read dts prot: vwdb.");
	else
		slc->vwdb = prot;

	ret = of_property_read_u32(dt_node, "vwdb_partid_bitmap", &prot);
	if (ret < 0)
		slc_err("can't read dts prot: vwdb_partid_bitmap.");
	else
		slc->vwdb_partid_bitmap = prot;

	ret = of_property_read_u32_array(dt_node, "lp5_vwdb_th_levels",
		slc->lp5_vwdb_th_lvl, VWDB_TH_LVL_NUM);
	if (ret < 0)
		slc_err("can't read dts prot: vwdb_partid_bitmap.");

	ret = of_property_read_u32_array(dt_node, "lp6_vwdb_th_levels",
		slc->lp6_vwdb_th_lvl, VWDB_TH_LVL_NUM);
	if (ret < 0)
		slc_err("can't read dts prot: vwdb_partid_bitmap.");

	return 0;
}
static int slc_l3_exclusive_enable(struct xring_slc_device *slc, bool enable)
{
	int ret;

	if (enable) {
		if (slc->policy.en)
			slc->policy.ops.add_q(slc, SLC_L3_EXCLUSIVE_PARTID_MASK);

		ret = slc->core_ops.dynamic_enable(slc, SLC_L3_EXCLUSIVE_PARTID_MASK, true);
		if (ret) {
			slc_err("slc_l3_exclusive enable failed.");
			return ret;
		}
	} else {
		if (slc->policy.en)
			slc->policy.ops.del_q(slc, SLC_L3_EXCLUSIVE_PARTID_MASK);

		ret = slc->core_ops.dynamic_bypass(slc, SLC_L3_EXCLUSIVE_PARTID_MASK, true);
		if (ret) {
			slc_err("slc_l3_exclusive bypass failed.");
			return ret;
		}
	}

	return 0;
}

static void update_tcr_on_cpu(void *info)
{
	uint64_t tcr;

	tcr = read_sysreg(tcr_el1);
	tcr |= GENMASK_ULL(50, 41);
	write_sysreg(tcr, tcr_el1);
	isb();
}

static int slc_cpu_online(unsigned int cpu)
{
	slc_info("cpu %d online", cpu);
	update_tcr_on_cpu(NULL);

	return 0;
}


static long slc_ioctl_get_quota(unsigned long arg)
{
	struct slc_ioctl_param param;
	struct xring_slc_device *slc = get_slc_dev();
	int id;

	if (copy_from_user(&param, (void __user *)arg, sizeof(param)))
		return -EFAULT;

	if (!param.partid_bitmap || param.partid_bitmap >= (1U << slc->partid.nr)) {
		slc_err("invalid partid_bitmap: 0x%x", param.partid_bitmap);
		return -EINVAL;
	}

	/* return the value of the lowest set partid */
	id = __ffs(param.partid_bitmap);
	param.quota_l = slc->partid.info[id].quota_low;
	param.quota_h = slc->partid.info[id].quota_high;
	param.prio = slc->partid.info[id].prio;

	if (copy_to_user((void __user *)arg, &param, sizeof(param)))
		return -EFAULT;

	return 0;
}

static long slc_ioctl_set_quota(unsigned long arg)
{
	int ret, id;
	unsigned long flags;
	struct slc_ioctl_param param;
	struct xring_slc_device *slc = get_slc_dev();

	if (copy_from_user(&param, (void __user *)arg, sizeof(param)))
		return -EFAULT;

	if (!param.partid_bitmap || param.partid_bitmap >= (1U << slc->partid.nr)) {
		slc_err("invalid partid_bitmap: 0x%x", param.partid_bitmap);
		return -EINVAL;
	}

	for_each_set_bit(id, (unsigned long *)&param.partid_bitmap, slc->partid.nr) {
		if (slc->policy.en) {
			spin_lock_irqsave(&slc->policy.lock, flags);
			ret = slc->hw_ops.set_quota_wmarks(slc, id,
							   (u16)param.quota_l, (u16)param.quota_h);
			if (!ret) {
				slc->policy.quota[id].low = param.quota_l;
				slc->policy.quota[id].high = param.quota_h;
			}
			spin_unlock_irqrestore(&slc->policy.lock, flags);
		} else {
			ret = slc->hw_ops.set_quota_wmarks(slc, id,
							   (u16)param.quota_l, (u16)param.quota_h);
		}

		if (ret) {
			slc_err("set quota wmarks for partid %d failed", id);
			return ret;
		}
	}

	return 0;
}

static long slc_ioctl_get_prio(unsigned long arg)
{
	struct slc_ioctl_param param;
	struct xring_slc_device *slc = get_slc_dev();
	int id;

	if (copy_from_user(&param, (void __user *)arg, sizeof(param)))
		return -EFAULT;

	if (!param.partid_bitmap || param.partid_bitmap >= (1U << slc->partid.nr)) {
		slc_err("invalid partid_bitmap: 0x%x", param.partid_bitmap);
		return -EINVAL;
	}

	/* return the value of the lowest set partid */
	id = __ffs(param.partid_bitmap);
	param.prio = slc->partid.info[id].prio;

	if (copy_to_user((void __user *)arg, &param, sizeof(param)))
		return -EFAULT;

	return 0;
}

static long slc_ioctl_set_prio(unsigned long arg)
{
	int ret, id;
	struct slc_ioctl_param param;
	struct xring_slc_device *slc = get_slc_dev();

	if (copy_from_user(&param, (void __user *)arg, sizeof(param)))
		return -EFAULT;

	if (!param.partid_bitmap || param.partid_bitmap >= (1U << slc->partid.nr)) {
		slc_err("invalid partid_bitmap: 0x%x", param.partid_bitmap);
		return -EINVAL;
	}

	for_each_set_bit(id, (unsigned long *)&param.partid_bitmap, slc->partid.nr) {
		ret = slc->hw_ops.priority.set_val(slc, id, param.prio);
		if (ret) {
			slc_err("set prio for partid %d failed", id);
			return ret;
		}
	}

	return 0;
}

static long slc_misc_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	struct xring_slc_device *slc;
	long ret;

	/*
	 * Hold the read lock for the full duration of the call to prevent
	 * slc_remove from freeing resources while we are using them.
	 */
	down_read(&g_slc_rwsem);

	slc = get_slc_dev();
	if (!slc) {
		slc_err("slc device not ready");
		ret = -ENODEV;
		goto out_unlock;
	}

	if (slc->core_ops.is_available()) {
		slc_err("slc not available");
		ret = -ENODEV;
		goto out_unlock;
	}

	switch (cmd) {
	case SLC_IOC_GET_QUOTA:
		ret = slc_ioctl_get_quota(arg);
		break;
	case SLC_IOC_SET_QUOTA:
		ret = slc_ioctl_set_quota(arg);
		break;
	case SLC_IOC_GET_PRIO:
		ret = slc_ioctl_get_prio(arg);
		break;
	case SLC_IOC_SET_PRIO:
		ret = slc_ioctl_set_prio(arg);
		break;
	default:
		slc_err("unknown ioctl cmd: 0x%x", cmd);
		ret = -ENOTTY;
	}

out_unlock:
	up_read(&g_slc_rwsem);
	return ret;
}

static const struct file_operations slc_misc_fops = {
	.owner		= THIS_MODULE,
	.unlocked_ioctl	= slc_misc_ioctl,
	.compat_ioctl	= slc_misc_ioctl,
};

static struct miscdevice slc_miscdev = {
	.minor	= MISC_DYNAMIC_MINOR,
	.name	= "xring_slc",
	.fops	= &slc_misc_fops,
};

static int slc_ioctl_init(void)
{
	int ret;

	ret = misc_register(&slc_miscdev);
	if (ret) {
		slc_err("failed to register misc device: %d", ret);
		return ret;
	}

	slc_info("misc device registered: /dev/xring_slc");
	return 0;
}

static void slc_ioctl_exit(void)
{
	misc_deregister(&slc_miscdev);
	slc_info("misc device unregistered");
}

static int slc_probe(struct platform_device *pdev)
{
	int ret;
	struct xring_slc_device *slc;

	slc_info("++");
	slc = devm_kzalloc(&pdev->dev, sizeof(struct xring_slc_device), GFP_KERNEL);
	if (!slc)
		return -ENOMEM;

	platform_set_drvdata(pdev, slc);
	slc->dev = &pdev->dev;
	slc->pdev = pdev;
	g_slc_dev = slc;

	// init cmo
	for (int i = 0; i < CMO_MAX; i++)
		slc->cmo_ready[i] = 1;

	// init pg status
	slc->is_pg = false;
	slc->way_bitmap = SLC_WAY_MASK;
	slc->partid.max_quota = SLC_MAX_QUOTA;

	spin_lock_init(&slc->cmo_pick_lock);
	spin_lock_init(&slc->cmo_send_lock);

	slc->is_exception = false;

	atomic_set(&slc->is_available, 0);

	slc->core_ops = (struct slc_core_ops) {
		.is_available = slc_check_available,
		.dynamic_bypass = slc_dynamic_bypass,
		.dynamic_enable = slc_dynamic_enable,
		.power_up = slc_power_up,
		.power_down = slc_power_down,
		.dfx_info = slc_dfx_info,
		.dbg_dump_addr = slc_dbg_dump_addr,
		.dbg_dump_all = slc_dbg_dump_all,
		.get_partid_used_bytes = __slc_get_partid_used_bytes,
		.cfgcmo_flush = slc_cfgcmo_flush_cacheline,
		.get_partid_status = slc_get_partid_status,
		.is_partid_bypass = slc_is_partid_bypass,
		.get_pg_status = slc_get_pg_status,
		.l3_excl_en = slc_l3_exclusive_enable,
		.sync_slc2ddr = slc_sync_data2ddr,
	};

	slc_hw_ops_register(slc);

	if (!is_switch_on(SWITCH_SLC)) {
		slc_err("slc is off by nv");
		ret = 0;
		goto err_out;
	}

	if (slc->core_ops.get_pg_status(slc)) {
		slc_err("get pg status failed\n");
		ret = -EINVAL;
		goto err_out;
	}

	ret = slc_parse_dts(pdev, slc);
	if (ret) {
		slc_err("parse dts fail\n");
		ret = -EINVAL;
		goto err_out;
	}

	on_each_cpu(update_tcr_on_cpu, NULL, 1);

	if (slc->core_ops.power_up(slc)) {
		slc_err("power_up failed\n");
		ret = -EINVAL;
		goto err_out;
	}

	/* open L3_exclusive default */
	ret = slc->core_ops.l3_excl_en(slc, true);
	if (ret) {
		slc_err("slc_l3_exclusive_enable failed.");
		goto err_out;
	}

	ret = slc_ioctl_init();
	if (ret) {
		slc_err("slc ioctl init fail.");
		goto err_out;
	}

	/* register hotplug callback for slc */
	ret = cpuhp_setup_state_nocalls(CPUHP_AP_ONLINE_DYN, "xring-slc:online",
					slc_cpu_online, NULL);
	if (ret < 0) {
		slc_err("fail to register cpu hotplug callback: %d\n", ret);
		ret = -EINVAL;
		goto err_exit_ioctl;
	}
	slc->cpuhp_state = ret;

	slc_info("--");
	return 0;

err_exit_ioctl:
	slc_ioctl_exit();
err_out:
	g_slc_dev = NULL;
	slc_info("--");
	return ret;
}

#if KERNEL_VERSION(6, 12, 0) > LINUX_VERSION_CODE
static int slc_remove(struct platform_device *pdev)
{
	struct xring_slc_device *slc;

	slc = platform_get_drvdata(pdev);
	if (!slc) {
		slc_err("slc is null\n");
		return -EINVAL;
	}

	if (slc->core_ops.power_down(slc)) {
		slc_err("power_down failed.");
		return -EINVAL;
	}

	cpuhp_remove_state_nocalls(slc->cpuhp_state);
	slc_ioctl_exit();
	/* Drain in-flight ioctls, then nullify before releasing resources */
	down_write(&g_slc_rwsem);
	g_slc_dev = NULL;
	up_write(&g_slc_rwsem);

	return 0;
}
#else
static void slc_remove(struct platform_device *pdev)
{
	struct xring_slc_device *slc;

	slc = platform_get_drvdata(pdev);
	if (!slc) {
		slc_err("slc is null\n");
		return;
	}

	if (slc->core_ops.power_down(slc)) {
		slc_err("power_down failed.");
		return;
	}

	cpuhp_remove_state_nocalls(slc->cpuhp_state);
	slc_ioctl_exit();
	/* Drain in-flight ioctls, then nullify before releasing resources */
	down_write(&g_slc_rwsem);
	g_slc_dev = NULL;
	up_write(&g_slc_rwsem);
}
#endif

static const struct of_device_id slc_match_table[] = {
	{.compatible = "xring,uha-xring" },
	{},
};

static struct platform_driver slc_driver = {
	.probe = slc_probe,
	.remove = slc_remove,
	.suspend = NULL,
	.driver = {
		.name = "uha-xring",
		.owner = THIS_MODULE,
		.of_match_table = slc_match_table,
	},
};

module_platform_driver(slc_driver);

MODULE_DESCRIPTION("X-Ring SLC Driver");
MODULE_LICENSE("GPL v2");
