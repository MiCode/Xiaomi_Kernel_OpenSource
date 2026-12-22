/* SPDX-License-Identifier: GPL-2.0-only */
/* Copyright (C) 2022-2023 XiaoMi, Inc.
 */
#ifndef __UFS_XRING_H__
#define __UFS_XRING_H__

#include <linux/clk.h>
#include <linux/reset-controller.h>
#include <linux/reset.h>
#include <linux/mfd/syscon.h>
#include <linux/regmap.h>
#include <linux/version.h>
#include <ufs/ufshcd.h>

#define UFS_HW_VER_MAJOR_SHIFT	(8)
#define UFS_HW_VER_MAJOR_MASK	(0x00FF << UFS_HW_VER_MAJOR_SHIFT)
#define UFS_HW_VER_MINOR_SHIFT	(4)
#define UFS_HW_VER_MINOR_MASK	(0x000F << UFS_HW_VER_MINOR_SHIFT)
#define UFS_HW_VER_STEP_SHIFT	(0)
#define UFS_HW_VER_STEP_MASK	(0x000F << UFS_HW_VER_STEP_SHIFT)

#define UFS_WAIT_FOR_REG_TIMEOUT 500 /* timeout 500ms */
#define UFS_UIC_CMD_TIMEOUT_DEFAULT	5000	/* timeout 5000ms */
#define UFS_CLK_DIV_READY (HSS1_CRG_PERISTAT0_DIV_DONE_CLK_HSS1_BUS_CFG_MASK |\
			HSS1_CRG_PERISTAT0_DIV_DONE_CLK_UFS_CORE_MASK |\
			HSS1_CRG_PERISTAT0_DIV_DONE_CLK_UFS_MPHY_CFG_MASK)

#define BUSTHRTL_CGE_MASK BIT(12)
#define BUSTHRTL_CGE_SHIFT 12

#define UFS_DEBUG 0
#define UFS_LOG_DEBUG(fmt, args...) do {  \
		if (UFS_DEBUG) { \
			pr_info("[UFSHCD] "fmt, ##args); \
		} \
	} while (0)

/* Clock Divider Values: Hex equivalent of frequency in MHz */
enum ufs_clk_div_values {
	DWC_UFS_REG_HCLKDIV_DIV_62_5	= 0x3e,
	DWC_UFS_REG_HCLKDIV_DIV_125	= 0x7d,
	DWC_UFS_REG_HCLKDIV_DIV_200	= 0xc8,
};

/* Selector Index */
enum selector_index {
	SELIND_LN0_TX		= 0x00,
	SELIND_LN1_TX		= 0x01,
	SELIND_LN0_RX		= 0x04,
	SELIND_LN1_RX		= 0x05,
};

/* mphy pro calibration */
enum mphy_pro_status {
	MPHY_PRO_UNCALIBRATION = 0x00,
	MPHY_PRO_CALIBRATION_STEP1 = 0x01,
	MPHY_PRO_CALIBRATION_STEP2 = 0x02,
	MPHY_PRO_CALIBRATIONED = 0x03,
	MPHY_PRO_MAX,
};

enum mphy_refclk {
	REF_CLK_EXTERNAL = 0,
	REF_CLK_INTERNAL = 1,
};

enum ufs_linkstartup_mode {
	LS_LSS_MODE = 0,
	HS_LSS_MODE = 1,
};

enum ufs_fpga_calibration_mode {
	FPGA_UNCALIBRATION = 0,
	FPGA_CALIBRATIONED = 1,
};

enum ufs_savecfgtime_mode {
	SLEEP_NO_CONFIG_TIME = 0,
	SAVE_CONFIG_TIME = 1,
};

#define CALIBRATION_DATA_COUNT 72
struct ufs_reserved_memory {
	u32 refclk;
	u16 calibration_data[CALIBRATION_DATA_COUNT];
	u32 need_full_calibration;
	u32 hs_lss;
	u32 fpga_ufs_calibration;
	u32 ufs_save_cfg_time_mode;
	u32 calibration_data_valid;
	u32 ufs_use_rom_fw;
	u32 board_id;
	u32 hsLss_fail_count;		/* xloader: bit0~bit7, uefi: bit8~bit15, kernel: bit16~bit31 */
};

struct ufs_xring_clk {
	struct clk *clk_ufs_mphy_cfg;
	struct clk *pclk_ufs_apb;
	struct clk *clk_ufs_core;
	/* only used in F1 */
	struct clk *aclk_ufsctrl_abrg_slv;
	struct clk *aclk_ufsesi_abrg_slv;
	struct clk *aclk_ufsctrl_tpc;
	/* only used in F3 */
	struct clk *pclk_ufs_perf_stat;
	struct clk *clk_hss1_noc_ufs;
	struct clk *pclk_ufsctrl_tpc;
	struct clk *clk_hss1_noc_cfg;
};

struct ufs_xring_host {
	u32 caps;
	struct ufs_hba *hba;
	struct ufs_pa_layer_attr dev_req_params;
	struct ufs_xring_clk *clk;
	void __iomem *ufs_sctrl_mmio;
	void __iomem *ufs_mphy_mmio;
	void __iomem *dev_ref_clk_ctrl_mmio;
	struct regmap *hss1_regmap;
	struct regmap *peri_crg_regmap;
	struct regmap *lms_crg_regmap;
	struct regmap *lpis_actrl_regmap;
	struct regmap *sys_ctrl_regmap;
	bool is_dev_ref_clk_enabled;
	bool is_fpga;
	bool is_emu;
	bool is_mphy_fw_sram_init;
	struct ufs_reserved_memory *resv_mm;
	u32 dev_ref_clk_en_mask;
	/* Reset control of HCI */
	struct reset_control *core_reset;
	struct reset_controller_dev *rcdev;

	/* FPGA platform M-PHY PRO Calibration */
	u32 mphy_pro_calibration_status;
	bool esi_supported;
	bool esi_is_requested;
	bool is_esi_intr_enabled;
	u32 mcq_queue_depth;
	unsigned int esi_base;

	/* SMMU configs */
	u32 smmu_sid;
	u32 smmu_ssid;
	bool smmu_enabled;

	bool dl_err_reset;
	/* Tracks progress through the DL error recovery sequence */
	u8 dl_err_seq_idx;
	/* jiffies of the last DL error that advanced the sequence */
	unsigned long dl_err_last_jiffies;
};

struct ufs_xring_dme_attr_val {
	u32 attr_sel;
	u32 mib_val;
	u8 peer;
};

#define ufs_xring_is_link_off(hba) ufshcd_is_link_off(hba)
#define ufs_xring_is_link_active(hba) ufshcd_is_link_active(hba)
#define ufs_xring_is_link_hibern8(hba) ufshcd_is_link_hibern8(hba)

unsigned int xr_ufs_readl(void __iomem *base, unsigned int offset);
void xr_ufs_writel(void __iomem *base, unsigned int value, unsigned int offset);
void xr_ufs_rmwl(void __iomem *base, u32 mask, u32 val, u32 offset);
int xr_ufs_wait_for_reg_timeout(void __iomem *base, unsigned int offset, u32 mask, u32 val,
				unsigned long interval_us, unsigned long timeout_ms);
unsigned int xr_ufs_syscon_readl(struct regmap *base, unsigned int offset);
void xr_ufs_syscon_writel(struct regmap *base, u32 val, unsigned int offset);
int xr_ufs_syscon_wait_for_reg_timeout(struct regmap *base, unsigned int offset, u32 mask,
				u32 val, unsigned long interval_us,
				unsigned long timeout_ms);
int ufs_sysctrl_dump_regs(struct ufs_hba *hba, size_t offset, size_t len, const char *prefix);
void ufs_xring_mcq_dump_register(struct ufs_hba *hba);

enum UFS_MPHY_ATTR {
	CBATTR2APBCTRL				= 0x8115,
	RX_CDR_ACTIVE_LATENCY_ADJUST		= 0x8019,
	VS_MPHYRST				= 0xd0c3,
	VS_MPHYDISABLE				= 0xd0c1,
	MPHY_RX0_ASYNC_FILTER		= 0x8013,
	VS_MPHYCBULPH8				= 0x8118,
};
#define MPHY_LATENCY_ADJUST_RX0_SELECTOR	0x4
#define MPHY_LATENCY_ADJUST_RX1_SELECTOR	0x5

#define MCQ_QCFGPTR_MASK	GENMASK(23, 16)
#define MCQ_QCFGPTR_UNIT	0x200
#define MCQ_QCFG_SIZE		0x40

#define CQ_TEPS_OFFSET 4

#define UFS_ESI_DEVICE_ID_MASK GENMASK(31, 16)

/* Attribute idn for Query requests */
#define QUERY_ATTR_IDN_THROTTING_STATUS  0x1B

/* ufs_sys_ctrl register */
enum {
	UFS_ESI_MASK_0_OFFSET = 0x70,
	UFS_ESI_MASK_1_OFFSET = 0x74,
	UFS_ESI_MASK_2_OFFSET = 0x78,
	UFS_ESI_GITS_ADDR = 0x88,
	UFS_ESI_DEVICE_ID_OFFSET = 0x8c,
};


/* xring MCQ configuration */
#define UFS_XRING_MCQCAP_QCFGPTR     24  /* 0x18 in hex */
#define UFS_XRING_MCQ_CONFIG_OFFSET  (UFS_XRING_MCQCAP_QCFGPTR * 0x200)  /* 0x3000 */

/* Calculated doorbell address offsets (relative to mmio_base) */
#define UFS_XRING_SQD_ADDR_OFFSET     0x4000
#define UFS_XRING_SQIS_ADDR_OFFSET    0x4040
#define UFS_XRING_CQD_ADDR_OFFSET     0x4080
#define UFS_XRING_CQIS_ADDR_OFFSET    0x40C0
#define UFS_XRING_MCQ_STRIDE         0x100

#endif
