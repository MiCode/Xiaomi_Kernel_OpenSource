/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#ifndef __DPM_TYPES_H__
#define __DPM_TYPES_H__

#define DPM_MISC_SCFG0(base)	((base) + 0x0)
#define DPM_DDPM_SCFG0(base)	((base) + 0x4)
#define DPM_DDPM_SCFG1(base)	((base) + 0x8)
#define DPM_LPM_SCFG0(base)	((base) + 0xC)
#define DPM_RKSM_SCFG0(base)	((base) + 0x10)
#define DPM_LPM_TEMP_CEF0(base)	((base) + 0x14)
#define DPM_LPM_TEMP_CEF1(base)	((base) + 0x18)
#define DPM_LPM_TEMP_CEF2(base)	((base) + 0x1C)
#define DPM_LPM_TEMP_CEF3(base)	((base) + 0x20)
#define DPM_DPM_FREQ_INFO(base)	((base) + 0x24)
#define DPM_DPM_TEMP_INFO(base)	((base) + 0x28)
#define DPM_DPM_VOLT_INFO(base)	((base) + 0x2C)
#define DPM_DPM_DEBG_INFO(base)	((base) + 0x30)

typedef union {
	unsigned int val;
	struct {
		unsigned int scfg_ot_trsh		: 8;
		unsigned int sw_dpm_misc_trans_mode	: 1;
		unsigned int sw_dpm_misc_cnt_trans_en	: 1;
		unsigned int sw_dpm_misc_trans_accum_en	: 1;
		unsigned int sw_dpp_req_neg_timeout_thd	: 7;
		unsigned int sw_dpm_misc_1us_cnt_thd	: 9;
		unsigned int reserved_0			: 5;
	} reg;
} dpm_misc_scfg0_t;
typedef union {
	unsigned int val;
	struct {
		unsigned int sw_ddpm_p2w_thd			: 8;
		unsigned int sw_ddpm_accum_width_ctrl		: 4;
		unsigned int sw_ddpm_volt_square_width_ctrl	: 4;
		unsigned int sw_ddpm_pwr_width_ctrl		: 5;
		unsigned int sw_ddpm_shift_en			: 1;
		unsigned int sw_ddpm_win			: 6;
		unsigned int reserved_0				: 4;
	} reg;
} ddpm_scfg0_t;
typedef union {
	unsigned int val;
	struct {
		unsigned int sw_ddpm_cons_cef	: 8;
		unsigned int reserved_0		: 24;
	} reg;
} ddpm_scfg1_t;
typedef union {
	unsigned int val;
	struct {
		unsigned int sw_lpm_volt_square_width_ctrl	: 4;
		unsigned int sw_lpm_pwr_width_ctrl		: 5;
		unsigned int sw_lpm_leak			: 8;
		unsigned int sw_lpm_linear_cef			: 8;
		unsigned int reserved_0				: 7;
	} reg;
} lpm_scfg0_t;
typedef union {
	unsigned int val;
	struct {
		unsigned int sw_rksm_recv_trans_req_period	: 4;
		unsigned int sw_rksm_recv_timeout_time		: 4;
		unsigned int sw_rksm_recv_vld_num		: 4;
		unsigned int reserved_0				: 20;
	} reg;
} rksm_scfg0_t;
typedef union {
	unsigned int val;
	struct {
		unsigned int sw_lpm_temp_cef : 32;
	} reg;
} lpm_temp_cef_t;
typedef union {
	unsigned int val;
	struct {
		unsigned int sw_dpm_freq          :  8;
		unsigned int sw_dpm_freq_pri_ctrl :  1;
		unsigned int sw_dpm_freq_vld      :  1;
		unsigned int reserved_0           :  6;
		unsigned int _bm_                 : 16;
	} reg;
} dpm_freq_info_t;
typedef union {
	unsigned int val;
	struct {
		unsigned int sw_dpm_temp          :  9;
		unsigned int sw_dpm_temp_pri_ctrl :  1;
		unsigned int sw_dpm_temp_vld      :  1;
		unsigned int reserved_0           :  5;
		unsigned int _bm_                 : 16;
	} reg;
} dpm_temp_info_t;
typedef union {
	unsigned int val;
	struct {
		unsigned int sw_dpm_volt          :  8;
		unsigned int sw_dpm_volt_pri_ctrl :  1;
		unsigned int sw_dpm_volt_vld      :  1;
		unsigned int reserved_0           :  6;
		unsigned int _bm_                 : 16;
	} reg;
} dpm_volt_info_t;
typedef union {
	unsigned int val;
	struct {
		unsigned int ro_dpm_temp   : 15;
		unsigned int ro_dpm_volt   :  8;
		unsigned int ro_dpm_freq   :  8;
		unsigned int reserved_0    :  1;
	} reg;
} dpm_debug_info_t;

typedef union {
	unsigned int val;
	struct {
		unsigned int Intr_dpp_req_neg_timeout_mask   :  1;
		unsigned int intr_data2dpp_overflow_mask     :  1;
		unsigned int intr_dpm_le_overflow_mask       :  1;
		unsigned int intr_rksm_samp_vld_timeout_mask :  1;
		unsigned int sw_dpm_misc_eng_rd_en           :  1;
		unsigned int sw_dpm_misc_pwr_rd_en           :  1;
		unsigned int sw_dpm_rts_idx                  :  6;
		unsigned int sw_dpm_misc_data_clr            :  1;
		unsigned int reserved_0                      :  3;
		unsigned int _bm_                            : 16;
	} reg;
} muti_dpm_ctrl_t;

typedef union {
	unsigned int val;
	struct {
		unsigned int sw_ddpm_en     :  1;
		unsigned int sw_lpm_en      :  1;
		unsigned int sw_dpm_misc_en :  1;
		unsigned int dpm_clk_div    :  1;
		unsigned int intr_dpm_clr   :  1;
		unsigned int reserved_0     : 11;
		unsigned int _bm_           : 16;
	} reg;
} dpm_dcfg0_t;

struct pcd_dev;

struct dpm_instance {
	unsigned short instance_id_in_subsys;
	muti_dpm_ctrl_t muti_dpm_ctrl;
};

struct dpm_wrap_cluster {
	const char *name;
	struct dpm_wrap_subsys *parent;

	unsigned int nr_dpm_instance;
	struct dpm_instance *childs;

	unsigned int nr_cluster_ddpm_cefs;
	unsigned int *cluster_ddpm_cefs;

	unsigned short off_addr_ddpm_cefs;
	unsigned short off_addr_scfg;

	dpm_misc_scfg0_t dpm_misc_scfg0;
	ddpm_scfg0_t ddpm_scfg0;
	ddpm_scfg1_t ddpm_scfg1;
	lpm_scfg0_t lpm_scfg0;
	rksm_scfg0_t rskm_scfg0;
	lpm_temp_cef_t lpm_temp_cef0;
	lpm_temp_cef_t lpm_temp_cef1;
	lpm_temp_cef_t lpm_temp_cef2;
	lpm_temp_cef_t lpm_temp_cef3;
	dpm_freq_info_t dpm_freq_info;
	dpm_temp_info_t dpm_temp_info;
	dpm_volt_info_t dpm_volt_info;

	void (*clk_en)(unsigned char enable);
	void (*dpm_en)(unsigned char enable);
};

struct dpm_wrap_subsys {

	unsigned short off_addr_muti_accum_hi;
	unsigned short off_addr_muti_accum_lo;
	unsigned short off_addr_muti_pwr;
	unsigned short off_addr_muti_te_hi;
	unsigned short off_addr_muti_te_lo;
	unsigned short off_addr_muti_le;
	unsigned short off_addr_muti_ppwer;

	unsigned short off_addr_muti_ctrl;
	unsigned short off_addr_dcfg0;

	unsigned int base;

	unsigned int nr_dpm_cluster;
	unsigned int nr_pcd;
	struct dpm_wrap_cluster *dpm_clusters;
	struct pcd_dev *pcds;

	dpm_dcfg0_t dcfg0;

	void (*dpm_subsys_en)(unsigned char enable);
};

struct dpm_wrap_ops {
	void (*init)(struct dpm_wrap_subsys *dev);
	void (*deinit)(struct dpm_wrap_subsys *dev);
	unsigned int (*get_dpm_num)(struct dpm_wrap_subsys *dev);
	unsigned int (*get_pcd_num)(struct dpm_wrap_subsys *dev);

	unsigned int (*get_misc_cfg)(struct dpm_wrap_subsys *dev, unsigned int dpm_cluster_id);
	void (*pcd_mask)(struct dpm_wrap_subsys *dev, unsigned int pcd_id, unsigned int mask_type, unsigned char enable);
};

#define DPM_PCD_CTRL(base) (base + 0x00)
#define DPM_PCD_CTRL1(base) (base + 0x04)
#define DPM_PCD_INPUT_ENABLE(base) (base + 0x08)
#define DPM_PCD_EVENT_ENABLE0(base) (base + 0x0c)
#define DPM_PCD_EVENT_ENABLE1(base) (base + 0x10)
#define DPM_PCD_GEER_TH(base) (base + 0x30)
#define DPM_PCD_OP_WND(base) (base + 0x14)
#define DPM_PCD_COMM_CFG(base) (base + 0x60)

enum dpm_pcd_geer {
	DPM_PCD_GEER_0 = 0,
	DPM_PCD_GEER_1,
	DPM_PCD_GEER_2,
	DPM_PCD_GEER_MAX,
};
enum dpm_pcd_throttle_level_e {
	DPM_PCD_THROTTLE_LEVEL0,
	DPM_PCD_THROTTLE_LEVEL1,
	DPM_PCD_THROTTLE_LEVEL_MAX,
};
enum dpm_pcd_defs_type {
	DPM_PCD_DEFS_TYPE_TPWR = 0,
	DPM_PCD_DEFS_TYPE_DIDT,
	DPM_PCD_DEFS_TYPE_MAX,
};
enum dpm_pcd_events {
	DPM_PCD_EVENT_TPWR_SWND_LOW = 0,
	DPM_PCD_EVENT_DIDT_SWND_LOW,
	DPM_PCD_EVENT_TPWR_MWND_LOW,
	DPM_PCD_EVENT_DIDT_MWND_LOW,
	DPM_PCD_EVENT_TPWR_MVWD_LOW,
	DPM_PCD_EVENT_DIDT_MVWD_LOW,
	DPM_PCD_EVENT_TPWR_SWND_HIG,
	DPM_PCD_EVENT_DIDT_SWND_HIG,
	DPM_PCD_EVENT_TPWR_MWND_HIG,
	DPM_PCD_EVENT_DIDT_MWND_HIG,
	DPM_PCD_EVENT_TPWR_MVWD_HIG,
	DPM_PCD_EVENT_DIDT_MVWD_HIG,
	DPM_PCD_EVENT_MAX
};

typedef union {
	unsigned int val;
	struct {
		unsigned int tpwr : 16;
		unsigned int didt : 16;
	} reg;
} pcd_swnd_t;

typedef union {
	unsigned int val;
	struct {
		unsigned int tpwr_lo : 8;
		unsigned int didt_lo : 8;
		unsigned int tpwr_hi : 8;
		unsigned int didt_hi : 8;
	} reg;
} pcd_mwnd_t;

typedef union {
	unsigned int val;
	struct {
		unsigned int tpwr : 16;
		unsigned int didt : 16;
	} reg;
} pcd_power_sapmle_times_t;

typedef union {
	unsigned int val;
	struct {
		unsigned int throttle0_req_mask : 1;
		unsigned int throttle1_req_mask : 1;
		unsigned int debug_info_en : 1;
		unsigned int calc_delay : 11;
		unsigned int acc_mode : 1;
		unsigned int lp_bypass : 1;
		unsigned int _mask :16;
	} reg;
} pcd_ctrl1_t;

typedef union {
	unsigned int val;
	struct {
		unsigned int dfs_assert_time : 8;
		unsigned int dfs_assert_en : 1;
		unsigned int tpwr_throttle0_wnd_num : 2;
		unsigned int didt_throttle0_wnd_num : 2;
		unsigned int tpwr_throttle1_wnd_num : 2;
		unsigned int didt_throttle1_wnd_num : 2;
		unsigned int debug_info_sel : 1;
	} reg;
} pcd_comm_cfg_t;

typedef union {
	unsigned int val;
	struct {
		unsigned int en : 1;
		unsigned int throttle_event_en : DPM_PCD_EVENT_MAX;
		unsigned int volt_miss_opt : 1;
		unsigned int throttle_intr_mask : 1;
		unsigned int throttle_intr_clr : 1;
		unsigned int _mask :16;
	} reg;
} pcd_ctrl0_t;

typedef union {
	struct {
		unsigned long long event_intr_en : 12;
		unsigned long long event_throttle0_req : 12;
		unsigned long long event_throttle1_req : 12;
		unsigned long long profile_volt_margin : 4;
		unsigned long long profile_volt_step1_code : 8;
		unsigned long long profile_volt_step2_code : 8;
		unsigned long long profile_volt_step3_code : 8;
	} reg;
	unsigned int vals[2];
} pcd_event_en_cfg_t;

struct pcd_geer_cfg {
	unsigned int tpwr_threshold_lo_mw[DPM_PCD_GEER_MAX];
	unsigned int tpwr_threshold_hi_mw[DPM_PCD_GEER_MAX];
	unsigned int didt_threshold_lo_mw[DPM_PCD_GEER_MAX];
	unsigned int didt_threshold_hi_mw[DPM_PCD_GEER_MAX];
};

struct pcd_duration_cfg {

	pcd_swnd_t sw_lo_duration;
	pcd_swnd_t sw_hi_duration;

	pcd_mwnd_t mwnd_duration;

	pcd_power_sapmle_times_t overbound_num_lo;
	pcd_power_sapmle_times_t overbound_num_hi;
	pcd_power_sapmle_times_t underbound_num_lo;
	pcd_power_sapmle_times_t underbound_num_hi;
};

struct pcd_dev {
	const char *name;
	struct dpm_wrap_subsys *parent;

	unsigned int offset_addr;
	unsigned int cfg_input_sel;

	pcd_ctrl1_t ctrl1;
	pcd_comm_cfg_t comm;
	pcd_ctrl0_t ctrl0;
	pcd_event_en_cfg_t event_cfg;

	void (*clk_en)(unsigned char enable);

	struct pcd_geer_cfg geer_cfg;
	struct pcd_duration_cfg duration_cfg;
};

#endif
