/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#ifndef __LINUX_XRING_SLC_PRIV_H
#define __LINUX_XRING_SLC_PRIV_H

#include <linux/version.h>
#include <linux/mutex.h>
#include <asm/pgtable.h>
#include <linux/dev_printk.h>
#include <linux/page-flags.h>
#include <linux/delay.h>
#include <linux/io.h>
#include <linux/platform_device.h>
#include <linux/kobject.h>
#include <linux/perf_event.h>
#include <linux/kernel.h>
#include <dt-bindings/xring/platform-specific/uha_cfg.h>
#include <dt-bindings/xring/platform-specific/slc_common.h>
#include "xring_slc_internal.h"
#if IS_ENABLED(CONFIG_SLC_ROUTE_BL31)
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>
#include <linux/arm-smccc.h> // kernel_notify_atf
#define FID_WRAPPER(name) FID_BL31_##name
#else
#include <dt-bindings/xring/common/xsp_fid/xrsp_fid.h>
#include "xsp_ffa.h"
#define FID_WRAPPER(name) FID_##name
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>
#include <linux/arm-smccc.h> // kernel_notify_atf
#endif

/* SLC dump magic */
#define SLC_DUMP_MAGIC	0x636c7373	/*slc dump*/
#define SLC_DFX_INFO_MAGIC	0x66647873	/*slc dfx info*/

#define VWDB_TH_LVL_NUM 8
#define NR_SLC_WAY 16
#define NR_SLC_CHUNK 8
#define NR_SLC_INDEX 4096
#define NR_SLC_INDEX_FPGA 512
#define NR_UB (NR_SLC_SLICE + 1)
#define NR_AA_REG 17
#define CMO_MAX (16-1)
#define QUOTA_LINE_MAX (0x4000)
#define PG_QUOTA_LINE_MAX (0x3000)
#define SLC_MAX_QUOTA (16 * 1024 * 1024)
#define SLC_MAX_QUOTA_PG (12 * 1024 * 1024)
#define SLC_CACHELINE_SZ 64
#define SLC_AA_GPU_INDEX 4

#define REG_U32_ALL_ONE  0xFFFFFFFF
#define REG_U32_ALL_ZERO 0x00000000
#define DDR_ADDR_2_5G 0xA0000000
#define DDR_ADDR_64G  0x1000000000ULL

#define PARTID_0_31_BYPASS_EN 0x008 /* 需要改成头文件宏 */
#define SLC_PARTID_MASK 0xFFFFFF
#define SLC_WAY_MASK 0xFFFF
#define SLC_L3_EXCLUSIVE_PARTID_MASK 0xFF0001
#define WAYGROUP_NUM 4

#define NR_FUNC_IRQ_BIT (18)
#define NR_ERR_IRQ_BIT (20)
#define CFGCMO_STATE_SUCCESS 0x4

#define PLATFORM_ASIC 0
#define PLATFORM_FPGA 1
#define PLATFORM_EMU 2

#define PLATFORM_SPECS_DDR5 5
#define PLATFORM_SPECS_DDR6 6

#define slc_err(fmt, ...) \
	pr_err("[SLC][ERR] %s:%d: "fmt, __func__, __LINE__, ##__VA_ARGS__)

#define slc_warn(fmt, ...) \
	pr_warn("[SLC][WARN] %s:%d: "fmt, __func__, __LINE__, ##__VA_ARGS__)

#define slc_info(fmt, ...) \
	pr_info("[SLC] %s:%d: "fmt, __func__, __LINE__, ##__VA_ARGS__)

#define slc_debug(fmt, ...)


#define UHA_CFG_PARTID_RD_SW_INITIAL_RRPV(id) (UHA_CFG_PARTID_RD_SW_INITIAL_RRPV0 + 0x04 * (id))

#define UHA_CFG_VWDB_TH_LVL(id) (UHA_CFG_VWDB_TH_LVL0 + 0x04 * (id))
#define UHA_CFG_VWDB_URG_FC_TGT(id) (UHA_CFG_VWDB_CMO_URG_LVL_FC_TGT0 + 0x04 * (id))
#define UHA_CFG_VWDB_URG_FC_OST(id) (UHA_CFG_VWDBCMO_URG_LVL_FC_OST0 + 0x04 * (id))

#define UHA_CFG_PARTID_BYPASS_CNT_NUM(id) (UHA_CFG_PARTID0_BYPASS_CNT_NUM + 0x04 * (id))

#define UHA_CFG_APP_FILTER_EVT(id) (UHA_CFG_APP_FILTER_EVT0 + 0x04 * (id))
#define UHA_CFG_APP_FILTER_CNT_MAP(id) (UHA_CFG_APP_FILTER_CNT_MAP0 + 0x04 * (id))
#define UHA_CFG_APP_FILTER_BITMASK(id) (UHA_CFG_APP_FILTER_BITMASK0 + 0x04 * (id))
#define UHA_CFG_APP_FILTER_PARTID_BITMAP(id) (UHA_CFG_APP_FILTER_PARTID_BITMAP0 + 0x04 * (id))
#define UHA_CFG_APP_FILTER_TRANS_TYPE(id) (UHA_CFG_APP_FILTER_TRANS_TYPE0 + 0x04 * (id))

#define UHA_CFG_PFM_FILTER_EVT(id) (UHA_CFG_PFM_FILTER_EVT0 + 0x04 * (id))
#define UHA_CFG_PFM_FILTER_CNT_MAP(id) (UHA_CFG_PFM_FILTER_CNT_MAP0 + 0x04 * (id))
#define UHA_CFG_PFM_FILTER_BITMASK(id) (UHA_CFG_PFM_FILTER_BITMASK0 + 0x04 * (id))
#define UHA_CFG_PFM_FILTER_PARTID_BITMAP(id) (UHA_CFG_PFM_FILTER_PARTID_BITMAP0 + 0x04 * (id))
#define UHA_CFG_PFM_FILTER_TRANS_TYPE(id) (UHA_CFG_PFM_FILTER_TRANS_TYPE0 + 0x04 * (id))
#define UHA_CFG_PFM_FILTER_SRCID(id) (UHA_CFG_PFM_FILTER_SRCID0 + 0x04 * (id))
#define UHA_CFG_PFM_FILTER_START_ADDR(id) (UHA_CFG_PFM_FILTER_START_ADDR0 + 0x04 * (id))
#define UHA_CFG_PFM_FILTER_END_ADDR(id) (UHA_CFG_PFM_FILTER_END_ADDR0 + 0x04 * (id))
#define UHA_CFG_PFM_FILTER_QOS(id) (UHA_CFG_PFM_FILTER_QOS0 + 0x04 * (id))

#define UHA_CFG_DRAMC_FILTER_EVT(id) (UHA_CFG_DRAMC_FILTER_EVT0 + 0x04 * (id))
#define UHA_CFG_DB_FILTER_EVT(id) (UHA_CFG_DB_FILTER_EVT0 + 0x04 * (id))
#define UHA_CFG_DB_FILTER_CNT_MAP(id) (UHA_CFG_DB_FILTER_CNT_MAP0 + 0x04 * (id))

#define UHA_CFG_EVT_CNT(id) (UHA_CFG_EVT_CNT0 + 0x04 * (id))

#define UHA_CFG_EVT_THR(id) (UHA_CFG_EVT_THR0 + 0x04 * (id))

#define UHA_CFG_CFGCMO_STATE(id) (UHA_CFG_CFGCMO_STATE0 + 0x04 * ((id) / 4))

#define USA_RTY_OST(id) (0x0080 + 0x04 * (id))
#define NR_TRANSCLASS	(8)
#define UHA_CFG_ICQ_RTY_TRSNSCLASSx_OSD_CNT(id) \
	(UHA_CFG_ICQ_RTY_TRSNSCLASS0_OSD_CNT + 0x04 * (id))

/* General Macros */
#define CLR_REG_BIT(reg, bit) ((reg) &= ~(1ULL << (bit)))
#define SET_REG_BIT(reg, bit) ((reg) |= (1ULL << (bit)))
#define GET_REG_BIT(reg, bit) (((reg) >> (bit)) & 1ULL)

#define SET_REG_BITS(reg, high_bit, low_bit, val) \
	do { \
		(reg) &= ~(((1ULL << ((high_bit) - (low_bit) + 1)) - 1) << (low_bit)); \
		(reg) |= (((val) & ((1ULL << ((high_bit) - (low_bit) + 1)) - 1)) << (low_bit)); \
	} while (0)

#define GET_REG_BITS(reg, high_bit, low_bit) \
	(((reg) >> (low_bit)) & ((1ULL << ((high_bit) - (low_bit) + 1)) - 1))

#define UHA_CFG_PARTIDx_QUOTA(id) \
	(UHA_CFG_PARTID_QUOTA0 + 0x04 * (id))

#define UHA_CFG_PARTIDx_QUOTA_CNT(id) \
	(UHA_CFG_PARTID_QUOTA_CNT0 + 0x04 * (id))

#define UHA_CFG_PARTIDx_ALLOC_WAY_BITMAP(id) \
	(UHA_CFG_PARTID0_ALLOC_WAY_BITMAP + 0x04 * (id))

#define UHA_CFG_PARTIDx_LOOKUP_WAY_BITMAP(id) \
	(UHA_CFG_PARTID0_LOOKUP_WAY_BITMAP + 0x04 * (id))

#define UHA_CFG_PARTIDx_REPLACEMENT_POLICY(id) \
	(UHA_CFG_PARTID_REPLACEMENT_POLICY0 + (id)/8 * 0x04)

#define RPL_PLC_GEN_MASK(id) (GENMASK(2, 0) << (4 * ((id) % 8)))

#define UHA_CFG_PARTIDx_READ_MODE(id) \
	(UHA_CFG_PARTID_READ_ALLOC_MODE0 + (id)/8 * 0x04)

#define UHA_CFG_PARTIDx_ALLOC_MODE(id) \
	(UHA_CFG_PARTID_WRITE_ALLOC_MODE0 + (id)/8 * 0x04)

#define RW_MODE_GEN_MASK(id) \
	(GENMASK(3, 0) << (4 * ((id) % 8)))

#define for_each_uha_slice(slice_idx)	\
	for (slice_idx = 0; slice_idx < NR_SLC_SLICE; slice_idx++)

#define for_each_partid(id)	\
	for (id = 0; id < get_slc_dev()->partid.nr; id++)

/* General reg set */
#define clr_bits(mask, reg) writel(((~(mask)) & (readl(reg))), (reg))
#define set_bits(mask, reg) writel(((mask) | (readl(reg))), (reg))

#define slc_set_regs(mask, slice, reg) \
	set_bits(mask, get_slc_dev()->ub_uha[slice] + reg)

#define slc_clr_regs(mask, slice, reg) \
	clr_bits(mask, get_slc_dev()->ub_uha[slice] + reg)

#define slc_clr_bits(mask, reg) \
	do { \
		int i; \
		for (i = 0; i < NR_SLC_SLICE; i++) \
			clr_bits(mask, get_slc_dev()->ub_uha[i] + reg); \
	} while (0)

#define slc_set_bits(mask, reg) \
	do { \
		int i; \
		for (i = 0; i < NR_SLC_SLICE; i++) \
			set_bits(mask, get_slc_dev()->ub_uha[i] + reg); \
	} while (0)

#define slc_update_bits(mask, value, reg) \
	do { \
		int i; \
		for (i = 0; i < NR_SLC_SLICE; i++) { \
			u32 reg_val = (readl(get_slc_dev()->ub_uha[i] + reg) & ~(mask)) | (((unsigned long)(value) << __ffs(mask)) & (mask)); \
			writel(reg_val, get_slc_dev()->ub_uha[i] + reg); \
		} \
	} while (0)

enum irq_type {
	UHA_FUNC_IRQ = 0,
	UHA_ERR_IRQ,
	UHA_CFGCMO_ERR_INTR_IRQ,
};

enum irq_err_type {
	UHA_CFGCMO_ERR_INTR = 0,
	UHA_ABNORMAL_ERR_INTR,
	UHA_LP_ERR_INTR,
	UHA_DBG_ERR_INTR,
	UHA_QUE_ERR_INTR,
};

enum bit_err_type {
	NON_ERR = 0,
	SINGLE_BIT_ERR,
	MULTI_BIT_ERR,
	OTHER_ERR,
};

struct partid_info {
	u32 lookup_way_bitmap;
	u32 alloc_way_bitmap;
	u16 quota_high;
	u16 quota_low;
	u32 id:5;
	u32 replace_policy:2;
	u32 read_mode:2;
	u32 write_mode:2;
	u32 same_partid_replace:1;
	u32 same_pri_sticky:1;
	u32 prio:1;
	u32 alloc_policy_overwrite:1;
	u32 bypass:1;
	u32 dts_enabled:1;
};

struct partid_t {
	spinlock_t lock;
	struct partid_info *info;
	u32 bypass_bitmap;
	u32 max_quota;
	u8 nr;
};

struct xring_slc_device;

struct slc_policy_queue {
	u32 policy_id;
	u32 partid;
	u32 prio;
};
struct slc_policy_info {
	const char *name;
	u32 policy_id;
	u32 partid_bitmap;
	u32 prio;
	u32 quota_low;
	u32 quota_high;
};
struct slc_policy_ops {
	int (*add_q)(struct xring_slc_device *slc, unsigned int partid_bitmap);
	int (*del_q)(struct xring_slc_device *slc, unsigned int partid_bitmap);
	int (*enable)(struct xring_slc_device *slc);
	int (*bypass)(struct xring_slc_device *slc);
	int (*info_update)(struct xring_slc_device *slc, struct slc_policy_info *info);
	ssize_t (*show_status)(struct xring_slc_device *slc, char *buf, ssize_t sz);
	ssize_t (*show_queue)(struct xring_slc_device *slc, char *buf, ssize_t sz);
};
#define MAX_QUEUE_CNT 32

struct slc_partid_quota {
	u32 low;
	u32 high;
};

struct slc_policy_data {
	struct slc_policy_info *tbl;
	unsigned int nr;
	struct slc_policy_queue queue[MAX_QUEUE_CNT];
	unsigned int q_cnt;
	unsigned int max_quota;
	unsigned int en;
	/* Static per-partid quota reference snapshotted from DTS at probe.
	 * Indexed by partid (size = slc->partid.nr). Used by update_quota()
	 * for deterministic priority-based adjustment. Distinct from
	 * slc->partid.info[].quota_low/high which is mutated by sysfs/ioctl.
	 */
	struct slc_partid_quota *quota;
	struct slc_policy_ops ops;
	spinlock_t lock;
};

struct reg_ops_t {
	u32 (*get_val)(struct xring_slc_device *slc, enum slc_partid);
	int (*set_val)(struct xring_slc_device *slc, enum slc_partid, u32 val);
};

struct cfgcmo_ops_para {
	bool is_secure;
	enum cmo_ops_type ops_type;
	enum cmo_ops_dim ops_dim;
	u32 way_bitmap;
	u32 partid_bitmap;
	u8 partid;
	u64 start_addr;
	u64 end_addr;
	enum cmo_sync_type ops_sync;
};
struct slc_hw_ops {
	void (*vwdb_enable)(struct xring_slc_device *slc, bool is_open);
	void (*cpu_fastwakeup)(bool is_open);
	int (*set_quota_wmarks)(struct xring_slc_device *slc, enum slc_partid id, u16 low, u16 high);
	u32 (*get_quota_cnt)(struct xring_slc_device *slc, int slice, enum slc_partid id);
	int (*send_cmo_data)(struct xring_slc_device *slc, struct cfgcmo_ops_para *para, int cmo_id);
	void (*partid_config)(struct xring_slc_device *slc, enum slc_partid id);
	u32 (*read_counter)(struct xring_slc_device *slc, u32 offset);
	int (*power_up)(struct xring_slc_device *slc);
	int (*power_down)(struct xring_slc_device *slc);
	int (*dynamic_bypass)(struct xring_slc_device *slc, u32 bypass_bitmap, bool l3_exclusive);
	int (*dynamic_enable)(struct xring_slc_device *slc, u32 bypass_bitmap, bool l3_exclusive);
	u32 (*get_irq_status)(struct xring_slc_device *slc, enum irq_type type, u32 slice, u32 offset);
	void (*clear_irq_raw)(struct xring_slc_device *slc, enum irq_type type, u32 slice, u32 bit);
	int (*dump_err_irq_info)(struct xring_slc_device *slc, u32 slice, u32 bit);
	void (*dump_abnormal_err_register)(struct xring_slc_device *slc);
	void (*dump_all_err_register)(struct xring_slc_device *slc, bool is_detail);
	void (*dbg_get_flag)(struct xring_slc_device *slc, u32 dbg_chunk_sel, u32 dbg_way, u32 dbg_index, u32 dbg_slice_id);
	u64 (*dbg_get_tag)(struct xring_slc_device *slc, u32 dbg_chunk_sel, u32 dbg_way, u32 dbg_index, u32 dbg_slice_id);
	u64 (*dbg_get_dmem)(struct xring_slc_device *slc, u32 dbg_chunk_sel, u32 dbg_way, u32 dbg_index, u32 dbg_slice_id);
	int (*secure_cfg_handle)(u64 fid, u64 *val1, u64 *val2, u64 *val3);
	int (*lp_dynamic_control)(struct xring_slc_device *slc, bool is_hw_ctrl, bool exit_lp);
	u32 (*read_1bit_ecc_cnt)(struct xring_slc_device *slc);
	void (*ecc_trigger)(struct xring_slc_device *slc, u32 type, u32 index, u32 way);
	void (*dbg_read)(struct xring_slc_device *slc, u32 chunk, u32 way, u32 index);
	int (*config_addr_hash_mode)(struct xring_slc_device *slc);
	int (*get_uha_pg_status)(struct xring_slc_device *slc);
	int (*sync_data2ddr)(struct xring_slc_device *slc);

	struct reg_ops_t quota;
	struct reg_ops_t alloc_way_bitmap;
	struct reg_ops_t lookup_way_bitmap;
	struct reg_ops_t sticky;
	struct reg_ops_t same_partid_replace;
	struct reg_ops_t replace_policy;
	struct reg_ops_t priority;
	struct reg_ops_t read_alloc_mode;
	struct reg_ops_t write_alloc_mode;
	struct reg_ops_t gpu_overwrite;
	struct reg_ops_t quota_wmarks;
};

struct slc_core_ops {
	int (*is_available)(void);
	int (*dynamic_bypass)(struct xring_slc_device *slc, u32 bypass_bitmap, bool l3_exclusive);
	int (*dynamic_enable)(struct xring_slc_device *slc, u32 bypass_bitmap, bool l3_exclusive);
	int (*power_up)(struct xring_slc_device *slc);
	int (*power_down)(struct xring_slc_device *slc);
	int (*dfx_info)(struct xring_slc_device *slc, unsigned int bitmap);
	void (*dbg_dump_addr)(struct xring_slc_device *slc, u64 pa);
	int (*dbg_dump_all)(char *buf, ssize_t len);
	u32 (*get_partid_used_bytes)(struct xring_slc_device *slc, enum slc_partid id);
	int (*cfgcmo_flush)(struct xring_slc_device *slc, struct cfgcmo_ops_para *para);
	int (*get_partid_status)(struct xring_slc_device *slc, char *buf, size_t len, unsigned int bitmap);
	bool (*is_partid_bypass)(enum slc_partid id);
	int (*get_pg_status)(struct xring_slc_device *slc);
	int (*l3_excl_en)(struct xring_slc_device *slc, bool enable);
	int (*sync_slc2ddr)(struct xring_slc_device *slc);
};

struct xring_slc_device {
	struct device *dev;
	struct platform_device *pdev;

	void __iomem *ub_uha[NR_UB];
	void __iomem *ub_usa[NR_UB];
	void __iomem *ub_aa[NR_AA_REG];

	int func_irq;
	int err_irq;

	atomic_t is_available;

	int cmo_ready[CMO_MAX];
	spinlock_t cmo_pick_lock;
	spinlock_t cmo_send_lock;

	unsigned int platform;
	unsigned int addr_hash;
	unsigned int mem_lp;
	unsigned int lpddr;
	bool is_exception;

	bool is_pg;
	bool vwdb;
	unsigned int lp5_vwdb_th_lvl[VWDB_TH_LVL_NUM];
	unsigned int lp6_vwdb_th_lvl[VWDB_TH_LVL_NUM];
	u32 vwdb_partid_bitmap;
	u32 way_bitmap;

	enum cpuhp_state cpuhp_state;

	struct partid_t partid;

	struct slc_policy_data policy;

	struct slc_core_ops core_ops;
	struct slc_hw_ops hw_ops;

	struct kobject kobj;
	struct pmu pmu;
};

union slc_cfg_dbg_tmem_data1_t {
	u32 val;
	struct {
		u32 addr_h:3;/* bit4 tag addr h */
		u32 ns:1;/* bit3 tag ns */
		u32 partid:5;/* bit4~8 tag partid*/
		u32 mhit:1;/* bit9 tag partid*/
		u32 rntype:1;/* bit10 rntype*/
		u32 dirty:1;/* bit11 dirty*/
		u32 valid:1;/* bit12 valid*/
		u32 ecc:18;/* bit13~31 valid*/
	} reg;
};

/* use PG_oem_reserved_3 */
static __always_inline bool folio_test_slc(struct folio *folio)
{
	return test_bit(PG_oem_reserved_3, folio_flags(folio, FOLIO_PF_ANY));
}

static __always_inline bool PageSLC(struct page *page)
{
	return folio_test_slc(page_folio(page));
}

static __always_inline void folio_clear_slc(struct folio *folio)
{
	clear_bit(PG_oem_reserved_3, folio_flags(folio, FOLIO_PF_ANY));
}

static __always_inline void ClearPageSLC(struct page *page)
{
	folio_clear_slc(page_folio(page));
}

static __always_inline void folio_set_slc(struct folio *folio)
{
	set_bit(PG_oem_reserved_3, folio_flags(folio, FOLIO_PF_ANY));
}

static __always_inline void SetPageSLC(struct page *page)
{
	folio_set_slc(page_folio(page));
}

struct xring_slc_device *get_slc_dev(void);
int slc_hw_ops_register(struct xring_slc_device *slc);

int slc_read_batch(u32 offset, u32 *val);

#endif // __LINUX_XRING_SLC_PRIV_H
