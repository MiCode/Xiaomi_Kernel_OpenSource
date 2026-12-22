/* SPDX-License-Identifier: GPL-2.0-or-later */

#ifndef _PMODEL_RPC_H_
#define _PMODEL_RPC_H_

enum pmodel_msg_cmd {
	PMODEL_MSG_CMD_VAR_GET,
	PMODEL_MSG_CMD_VAR_SET,
	PMODEL_MSG_CMD_MAX = 0xff,
};

enum pmodel_msg_ecode {
	PMODEL_MSG_ECODE_ERR,
	PMODEL_MSG_ECODE_INVALID,
	PMODEL_MSG_ECODE_NOTSUP,
	PMODEL_MSG_ECODE_DEVOFFLINE,
	PMODEL_MSG_ECODE_OK = 0xfe,
	PMODEL_MSG_ECODE_UNKNOWN = 0xff,
};

enum pmodel_rpc_dst {
	PMODEL_RPC_DST_DPM_CPU,
	PMODEL_RPC_DST_DPM_GPU,
	PMODEL_RPC_DST_DPM_NPU,
	PMODEL_RPC_DST_DPM_DDR,
	PMODEL_RPC_DST_PMHUB,
	PMODEL_RPC_DST_DPM_SOC_BW,
	PMODEL_RPC_DST_MAX,
};

enum pmodel_pcd_id {
	PMODEL_PCD_CPU_CPUB = 0,
	PMODEL_PCD_CPU_CPUM,
	PMODEL_PCD_CPU_SHARED,
	PMODEL_PCD_CPU_SOC,

	PMODEL_PCD_GPU_GPU = 0,

	PMODEL_PCD_NPU_NPU = 0,
};

enum pmodel_pcd_valid_th {
	PMODEL_PCD_ENABLE_TH = 1,
	PMODEL_PCD_MASK_TH = 2,
	PMODEL_PCD_TH_MAX,
};

enum pmodel_rpc_pcd_var_type {

	PMODEL_MSG_VAR_PCD_TPWR_POWER,
	PMODEL_MSG_VAR_PCD_DIDT_PROFILE,
	PMODEL_MSG_VAR_PCD_WIN_REQ,
	PMODEL_MSG_VAR_PCD_DIDT_MASK,

	PMODEL_MSG_VAR_PCD_COMMON,
	PMODEL_MSG_VAR_PCD_EVENT_VOT,
	PMODEL_MSG_VAR_PCD_MASK,

	PMODEL_MSG_VAR_PCD_DFX_INFO,
	PMODEL_MSG_VAR_PCD_MAX,
};

enum pmodel_rpc_sw_var_type {

	PMODEL_MSG_VAR_SW_PTH_CFG,
	PMODEL_MSG_VAR_SW_POWER_LEVEL,
	PMODEL_MSG_VAR_SW_PLMT_CFG,
	PMODEL_MSG_VAR_SW_PLMT_RSEND,
	PMODEL_MSG_VAR_SW_TOTPWR_TH,
	PMODEL_MSG_VAR_SW_MAX,
};

enum pmodel_rpc_var_type {

	PMODEL_MSG_VAR_DPM_STATE,
	PMODEL_MSG_VAR_DPM_NUM,
	PMODEL_MSG_VAR_DPM_SCENE,
	PMODEL_MSG_VAR_DPM_DDR_WINDOW,
	PMODEL_MSG_VAR_DPM_TRANS_MODE,
	PMODEL_MSG_VAR_DPM_TOTAL_ENERGY,
	PMODEL_MSG_VAR_DPM_LEAK_ENERGY,
	PMODEL_MSG_VAR_DPM_INSTANT_POWER,
	PMODEL_MSG_VAR_DPM_RESTART_VALID,

	PMODEL_MSG_VAR_PCD_REQ,
	PMODEL_MSG_VAR_PCD_SOC_BW,

	PMODEL_MSG_VAR_PMHUB_OFFLINE_IOPA,
	PMODEL_MSG_VAR_PMHUB_OFFLINE_CHEN,
	PMODEL_MSG_VAR_PMHUB_PER_CH_CFG,

	PMODEL_MSG_VAR_PMODEL_RESTART,

	PMODEL_MSG_VAR_MAX = 0xff,
};

enum pmodel_msg_param {
	PMODEL_MSG_PARAMS_P0,
	PMODEL_MSG_PARAMS_P1,
	PMODEL_MSG_PARAMS_P2,
	PMODEL_MSG_PARAMS_MAX
};

struct pmodel_msg {
	unsigned char cmd;
	unsigned char ecode;
	unsigned char dst;
	unsigned char var_type;
	unsigned int params[PMODEL_MSG_PARAMS_MAX];
};

#define pmsg_p0(msg)	((msg)->params[PMODEL_MSG_PARAMS_P0])
#define pmsg_p1(msg)	((msg)->params[PMODEL_MSG_PARAMS_P1])
#define pmsg_p2(msg)	((msg)->params[PMODEL_MSG_PARAMS_P2])

#define pmsg_send(__msg, __cmd, __dst)	do {	\
	__msg->cmd = __cmd;			\
	__msg->dsts = __dst;			\
} while (0)

#define pmsg_send_p1(__msg, __cmd, __dst, __p1)	do {	\
	__msg->cmd = __cmd;				\
	__msg->dsts = __dst;				\
	__msg->params[0] = __p1;			\
} while (0)

#define pmsg_send_p2(__msg, __cmd, __dst, __p1, __p2)	do {	\
	__msg->cmd = __cmd;					\
	__msg->dsts = __dst;					\
	__msg->params[0] = __p1;				\
	__msg->params[1] = __p2;				\
} while (0)

#define pmsg_send_p3(__msg, __cmd, __dst, __p1, __p2, __p3) do {	\
	__msg->cmd = __cmd;						\
	__msg->dsts = __dst;						\
	__msg->params[0] = __p1;					\
	__msg->params[1] = __p2;					\
	__msg->params[2] = __p3;					\
} while (0)

struct pmhub_ch_mask {
	unsigned int ch_l;
	unsigned int ch_h;
};

struct pmhub_iopa {
	unsigned int iopa_l;
	unsigned int iopa_h;
	unsigned int iopa_size;
};

struct pmhub_per_ch_cfg {
	unsigned int ch : 8;
	unsigned int samp_mode : 2;
	unsigned int samp_times : 14;
	unsigned int samp_duty : 12;
};

struct pcd_req {
	unsigned int pcd_id : 8;
	unsigned int req_type : 8;
	unsigned int enable : 8;
	unsigned int mask : 8;
	unsigned int set_val0;
	unsigned int set_val1;
};

struct dpm_sw_pth_cfg {
	unsigned int sw_pth0_cfg : 16;
	unsigned int sw_pth1_cfg : 16;
	unsigned int sw_pth2_cfg : 16;
	unsigned int sw_pth3_cfg : 16;
	unsigned int sw_pth_en_mask : 2;
	unsigned int reserved : 30;
};

struct dpm_sw_glv_cfg {
	unsigned int sw_g1_set : 14;
	unsigned int sw_g2_set : 14;
	unsigned int sw_glv_en_mask : 2;
	unsigned int reserved : 2;
	unsigned int sw_g3_set : 14;
	unsigned int sw_g4_set : 14;
	unsigned int reserved1 : 4;
};

struct dpm_sw_plmt_cfg {
	unsigned int sw_plmt_en : 1;
	unsigned int sw_win_set : 14;
	unsigned int sw_plmt_en_mask : 2;
	unsigned int reserved  : 15;
};

struct dpm_sw_totpwr_th {
	unsigned int totpwr_th0;
	unsigned int totpwr_th1;
	unsigned int totpwr_th2;
};

struct dpm_trans_mode {
	unsigned int ch : 8;
	unsigned int power_mode : 1;
	unsigned int acc_mode  : 1;
};

struct dpm_energy {
	unsigned int ch : 8;
	unsigned int energy_nj_lo;
	unsigned int energy_nj_hi;
};

struct pcd_debug_info {
	unsigned int pcd_debug_info0;
	unsigned int pcd_debug_info1;
	unsigned int pcd_debug_info2;
};

struct dpm_power {
	unsigned int ch : 8;
	unsigned int total_power_mw;
	unsigned int leak_power_mw;
};

union _cmd_param {
	unsigned int scene;
	unsigned int state;
	unsigned int statistic_time_us;
	unsigned int restart_pending;

	struct dpm_trans_mode dpm_mode;

	struct dpm_energy energy;
	struct dpm_power power;

	struct pmhub_ch_mask chs;
	struct pmhub_iopa iopa;
	struct pmhub_per_ch_cfg per_ch_cfg;

	struct pcd_req pcd_enable;

	struct pcd_debug_info pcd_debug_info;

	struct dpm_sw_pth_cfg sw_pth_cfg;
	struct dpm_sw_glv_cfg sw_glv_cfg;
	struct dpm_sw_plmt_cfg sw_plmt_cfg;
	struct dpm_sw_totpwr_th totpwr_th;

	unsigned int params[PMODEL_MSG_PARAMS_MAX];
};

#endif
