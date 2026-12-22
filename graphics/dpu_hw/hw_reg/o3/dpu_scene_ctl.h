/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_scene_ctl
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 1024Byte
 * GenerateDate : 2024-12-19 19:28:01
 * author/date  : 2024.6.13/XZY
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_SCENE_CTL_REGIF_H__
#define __DPU_SCENE_CTL_REGIF_H__

#define DPU_SCENE_CTL_REG_DEFAULT_NS                         0x0000
#define DPU_SCENE_CTL_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                        0 /* reg_default_ns, W1P, 1 bit */
#define DPU_SCENE_CTL_REG_DEFAULT_SE                         0x0004
#define DPU_SCENE_CTL_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                        0 /* reg_default_se, W1P, 1 bit */
#define DPU_SCENE_CTL_RELOAD_EN_NS                           0x000c
#define DPU_SCENE_CTL_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                         0
#define DPU_SCENE_CTL_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                          0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_SCENE_CTL_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                         1
#define DPU_SCENE_CTL_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                          0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_SCENE_CTL_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                          2
#define DPU_SCENE_CTL_RELOAD_EN_NS_SHADOW_READ_EN_MASK                           0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_SCENE_CTL_RELOAD_EN_SE                           0x0010
#define DPU_SCENE_CTL_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT                      0
#define DPU_SCENE_CTL_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK                       0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_SCENE_CTL_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT                      1
#define DPU_SCENE_CTL_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK                       0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_SCENE_CTL_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT                       2
#define DPU_SCENE_CTL_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK                        0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_SCENE_CTL_FORCE_PULSE                            0x0014
#define DPU_SCENE_CTL_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                       0 /* force_update_pulse, W1P, 1 bit */
#define DPU_SCENE_CTL_FORCE_PULSE_SE                         0x0018
#define DPU_SCENE_CTL_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT                 0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_SCENE_CTL_LBUS_ERR_IRQ_INT_RAW                   0x0020
#define DPU_SCENE_CTL_LBUS_ERR_IRQ_INT_RAW_LBUS_ERR_INT_RAW_SHIFT                0 /* lbus_err_int_raw, W1C, 1 bit */
#define DPU_SCENE_CTL_LBUS_ERR_IRQ_INT_FORCE                 0x0024
#define DPU_SCENE_CTL_LBUS_ERR_IRQ_INT_FORCE_LBUS_ERR_INT_RAW_SHIFT              0 /* lbus_err_int_raw, W1S, 1 bit */
#define DPU_SCENE_CTL_LBUS_ERR_IRQ_INT_MASK                  0x0028
#define DPU_SCENE_CTL_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_SHIFT              0
#define DPU_SCENE_CTL_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_MASK               0x00000001 /* lbus_err_int_mask, RW, 1 bit */
#define DPU_SCENE_CTL_LBUS_ERR_IRQ_INT_STATUS                0x002c
#define DPU_SCENE_CTL_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_SHIFT          0
#define DPU_SCENE_CTL_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_MASK           0x00000001 /* lbus_err_int_status, RO, 1 bit */
#define DPU_SCENE_CTL_LBUS_ERR_INT_ADDR                      0x0030
#define DPU_SCENE_CTL_DPU_CTL_MODULE_EN                      0x0040
#define DPU_SCENE_CTL_DPU_CTL_MODULE_EN_NML_RCH_EN_SHIFT                         0
#define DPU_SCENE_CTL_DPU_CTL_MODULE_EN_NML_RCH_EN_MASK                          0x000003ff /* nml_rch_en, RW, 10 bit */
#define DPU_SCENE_CTL_DPU_CTL_MODULE_EN_NML_PRETMG_EN_SHIFT                      10
#define DPU_SCENE_CTL_DPU_CTL_MODULE_EN_NML_PRETMG_EN_MASK                       0x0000fc00 /* nml_pretmg_en, RW, 6 bit */
#define DPU_SCENE_CTL_DPU_CTL_MODULE_EN_NML_OUTCTL_EN_SHIFT                      18
#define DPU_SCENE_CTL_DPU_CTL_MODULE_EN_NML_OUTCTL_EN_MASK                       0x00040000 /* nml_outctl_en, RW, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_MODULE_EN_NML_DSCR_EN_SHIFT                        20
#define DPU_SCENE_CTL_DPU_CTL_MODULE_EN_NML_DSCR_EN_MASK                         0x00100000 /* nml_dscr_en, RW, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_MODULE_EN_NML_FRM_TIMING_EN_SHIFT                  21
#define DPU_SCENE_CTL_DPU_CTL_MODULE_EN_NML_FRM_TIMING_EN_MASK                   0x07e00000 /* nml_frm_timing_en, RW, 6 bit */
#define DPU_SCENE_CTL_DPU_CTL_UPDT_EN                        0x0044
#define DPU_SCENE_CTL_DPU_CTL_UPDT_EN_NML_CMD_UPDT_EN_SHIFT                      0
#define DPU_SCENE_CTL_DPU_CTL_UPDT_EN_NML_CMD_UPDT_EN_MASK                       0x00000001 /* nml_cmd_updt_en, RW, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_SW_CLR                         0x0048
#define DPU_SCENE_CTL_DPU_CTL_SW_CLR_SW_CLR_SHIFT                                0 /* sw_clr, W1P, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_SW_CLR_DBG_CLR_SHIFT                               1 /* dbg_clr, W1P, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_VIDEO_MOD                      0x004c
#define DPU_SCENE_CTL_DPU_CTL_VIDEO_MOD_VIDEO_MOD_SHIFT                          0
#define DPU_SCENE_CTL_DPU_CTL_VIDEO_MOD_VIDEO_MOD_MASK                           0x00000001 /* video_mod, RW, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_INTER                          0x0050
#define DPU_SCENE_CTL_DPU_CTL_INTER_TIMING_INTER0_SHIFT                          8
#define DPU_SCENE_CTL_DPU_CTL_INTER_TIMING_INTER0_MASK                           0x0000ff00 /* timing_inter0, RW, 8 bit */
#define DPU_SCENE_CTL_DPU_CTL_INTER_TIMING_INTER1_SHIFT                          16
#define DPU_SCENE_CTL_DPU_CTL_INTER_TIMING_INTER1_MASK                           0x00ff0000 /* timing_inter1, RW, 8 bit */
#define DPU_SCENE_CTL_DPU_CTL_CMD_AUTO_REF_EN                0x0054
#define DPU_SCENE_CTL_DPU_CTL_CMD_AUTO_REF_EN_CMD_AUTO_REFRESH_EN_SHIFT          0
#define DPU_SCENE_CTL_DPU_CTL_CMD_AUTO_REF_EN_CMD_AUTO_REFRESH_EN_MASK           0x00000001 /* cmd_auto_refresh_en, RW, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_SW_START                       0x0058
#define DPU_SCENE_CTL_DPU_CTL_SW_START_SW_START_SHIFT                            0 /* sw_start, W1P, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_INIT_EN_NML                    0x005c
#define DPU_SCENE_CTL_DPU_CTL_INIT_EN_NML_NML_INIT_EN_SHIFT                      0
#define DPU_SCENE_CTL_DPU_CTL_INIT_EN_NML_NML_INIT_EN_MASK                       0x00000001 /* nml_init_en, RW, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_RCH_REUSE_NML                  0x0060
#define DPU_SCENE_CTL_DPU_CTL_RCH_REUSE_NML_NML_RCH_VRT_REUSE_SHIFT              0
#define DPU_SCENE_CTL_DPU_CTL_RCH_REUSE_NML_NML_RCH_VRT_REUSE_MASK               0x000003ff /* nml_rch_vrt_reuse, RW, 10 bit */
#define DPU_SCENE_CTL_DPU_CTL_RCH_EN_REUSE_SECU              0x0064
#define DPU_SCENE_CTL_DPU_CTL_RCH_EN_REUSE_SECU_SECU_RCH_EN_SHIFT                0
#define DPU_SCENE_CTL_DPU_CTL_RCH_EN_REUSE_SECU_SECU_RCH_EN_MASK                 0x000003ff /* secu_rch_en, RW, 10 bit */
#define DPU_SCENE_CTL_DPU_CTL_RCH_EN_REUSE_SECU_SECU_RCH_VRT_REUSE_SHIFT         10
#define DPU_SCENE_CTL_DPU_CTL_RCH_EN_REUSE_SECU_SECU_RCH_VRT_REUSE_MASK          0x000ffc00 /* secu_rch_vrt_reuse, RW, 10 bit */
#define DPU_SCENE_CTL_DPU_CTL_CMD_UPDT_EN                    0x0068
#define DPU_SCENE_CTL_DPU_CTL_CMD_UPDT_EN_SECU_CMD_UPDT_EN_SHIFT                 0
#define DPU_SCENE_CTL_DPU_CTL_CMD_UPDT_EN_SECU_CMD_UPDT_EN_MASK                  0x00000001 /* secu_cmd_updt_en, RW, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_REG_DISABLE                    0x006c
#define DPU_SCENE_CTL_DPU_CTL_REG_DISABLE_SECU_DSCW_DISABLE_SHIFT                0
#define DPU_SCENE_CTL_DPU_CTL_REG_DISABLE_SECU_DSCW_DISABLE_MASK                 0x00000001 /* secu_dscw_disable, RW, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_REG_DISABLE_SECU_WB_DISABLE_SHIFT                  2
#define DPU_SCENE_CTL_DPU_CTL_REG_DISABLE_SECU_WB_DISABLE_MASK                   0x0000000c /* secu_wb_disable, RW, 2 bit */
#define DPU_SCENE_CTL_DPU_CTL_WB_DSCW_EN                     0x0070
#define DPU_SCENE_CTL_DPU_CTL_WB_DSCW_EN_NML_WB_EN_SHIFT                         16 /* nml_wb_en, W1SHS, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_WB_DSCW_EN_NML_DSCW_EN_SHIFT                       19 /* nml_dscw_en, W1SHS, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_RSVD                           0x0080
#define DPU_SCENE_CTL_DPU_CTL_DBG_MOD_EN                     0x0240
#define DPU_SCENE_CTL_DPU_CTL_DBG_MOD_EN_DBG_MOD_SHIFT                           0
#define DPU_SCENE_CTL_DPU_CTL_DBG_MOD_EN_DBG_MOD_MASK                            0x00000001 /* dbg_mod, RW, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_MOD_EN_DBG_REG_DET_SHIFT                       1
#define DPU_SCENE_CTL_DPU_CTL_DBG_MOD_EN_DBG_REG_DET_MASK                        0x00000002 /* dbg_reg_det, RW, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG0                           0x0250
#define DPU_SCENE_CTL_DPU_CTL_DBG1                           0x0254
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD0                    0x0258
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD0_RDMA_RELOAD_BEF_ACT_SHIFT              0
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD0_RDMA_RELOAD_BEF_ACT_MASK               0x000003ff /* rdma_reload_bef_act, RO, 10 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD0_PRQPQ_RELOAD_BEF_ACT_SHIFT             10
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD0_PRQPQ_RELOAD_BEF_ACT_MASK              0x000ffc00 /* prqpq_reload_bef_act, RO, 10 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD0_PRETMG_RELOAD_BEF_ACT_SHIFT            20
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD0_PRETMG_RELOAD_BEF_ACT_MASK             0x03f00000 /* pretmg_reload_bef_act, RO, 6 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD0_CMPS_NML_RELOAD_BEF_ACT_SHIFT          26
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD0_CMPS_NML_RELOAD_BEF_ACT_MASK           0x04000000 /* cmps_nml_reload_bef_act, RO, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD0_CMPS_SECU_RELOAD_BEF_ACT_SHIFT         27
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD0_CMPS_SECU_RELOAD_BEF_ACT_MASK          0x08000000 /* cmps_secu_reload_bef_act, RO, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD0_OUTCTL_RELOAD_BEF_ACT_SHIFT            28
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD0_OUTCTL_RELOAD_BEF_ACT_MASK             0x10000000 /* outctl_reload_bef_act, RO, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD0_DSCW_RELOAD_BEF_ACT_SHIFT              29
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD0_DSCW_RELOAD_BEF_ACT_MASK               0x20000000 /* dscw_reload_bef_act, RO, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD0_DSCR_RELOAD_BEF_ACT_SHIFT              30
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD0_DSCR_RELOAD_BEF_ACT_MASK               0x40000000 /* dscr_reload_bef_act, RO, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD1                    0x025c
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD1_CMDLIST_RCH_RELOAD_BEF_ACT_SHIFT       0
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD1_CMDLIST_RCH_RELOAD_BEF_ACT_MASK        0x000003ff /* cmdlist_rch_reload_bef_act, RO, 10 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD1_CMDLIST_CMPS_RELOAD_BEF_ACT_SHIFT      10
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD1_CMDLIST_CMPS_RELOAD_BEF_ACT_MASK       0x00000400 /* cmdlist_cmps_reload_bef_act, RO, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD1_WB_RELOAD_BEF_ACT_SHIFT                16
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD1_WB_RELOAD_BEF_ACT_MASK                 0x00030000 /* wb_reload_bef_act, RO, 2 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD1_TMG_RELOAD_BEF_ACT_SHIFT               18
#define DPU_SCENE_CTL_DPU_CTL_DBG_RELOAD1_TMG_RELOAD_BEF_ACT_MASK                0x00fc0000 /* tmg_reload_bef_act, RO, 6 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_START0                     0x0260
#define DPU_SCENE_CTL_DPU_CTL_DBG_START0_RDMA_START_BEF_ACT_SHIFT                0
#define DPU_SCENE_CTL_DPU_CTL_DBG_START0_RDMA_START_BEF_ACT_MASK                 0x000003ff /* rdma_start_bef_act, RO, 10 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_START0_PRQPQ_START_BEF_ACT_SHIFT               10
#define DPU_SCENE_CTL_DPU_CTL_DBG_START0_PRQPQ_START_BEF_ACT_MASK                0x000ffc00 /* prqpq_start_bef_act, RO, 10 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_START0_PRETMG_START_BEF_ACT_SHIFT              20
#define DPU_SCENE_CTL_DPU_CTL_DBG_START0_PRETMG_START_BEF_ACT_MASK               0x03f00000 /* pretmg_start_bef_act, RO, 6 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_START0_CMPS_NML_START_BEF_ACT_SHIFT            26
#define DPU_SCENE_CTL_DPU_CTL_DBG_START0_CMPS_NML_START_BEF_ACT_MASK             0x04000000 /* cmps_nml_start_bef_act, RO, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_START0_CMPS_SECU_START_BEF_ACT_SHIFT           27
#define DPU_SCENE_CTL_DPU_CTL_DBG_START0_CMPS_SECU_START_BEF_ACT_MASK            0x08000000 /* cmps_secu_start_bef_act, RO, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_START0_OUTCTL_START_BEF_ACT_SHIFT              28
#define DPU_SCENE_CTL_DPU_CTL_DBG_START0_OUTCTL_START_BEF_ACT_MASK               0x10000000 /* outctl_start_bef_act, RO, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_START0_DSCW_START_BEF_ACT_SHIFT                29
#define DPU_SCENE_CTL_DPU_CTL_DBG_START0_DSCW_START_BEF_ACT_MASK                 0x20000000 /* dscw_start_bef_act, RO, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_START0_DSCR_START_BEF_ACT_SHIFT                30
#define DPU_SCENE_CTL_DPU_CTL_DBG_START0_DSCR_START_BEF_ACT_MASK                 0x40000000 /* dscr_start_bef_act, RO, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_START1                     0x0264
#define DPU_SCENE_CTL_DPU_CTL_DBG_START1_CMDLIST_RCH_START_BEF_ACT_SHIFT         0
#define DPU_SCENE_CTL_DPU_CTL_DBG_START1_CMDLIST_RCH_START_BEF_ACT_MASK          0x000003ff /* cmdlist_rch_start_bef_act, RO, 10 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_START1_CMDLIST_CMPS_START_BEF_ACT_SHIFT        10
#define DPU_SCENE_CTL_DPU_CTL_DBG_START1_CMDLIST_CMPS_START_BEF_ACT_MASK         0x00000400 /* cmdlist_cmps_start_bef_act, RO, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_START1_WB_START_BEF_ACT_SHIFT                  16
#define DPU_SCENE_CTL_DPU_CTL_DBG_START1_WB_START_BEF_ACT_MASK                   0x00030000 /* wb_start_bef_act, RO, 2 bit */
#define DPU_SCENE_CTL_DPU_CTL_DBG_START1_UPDT_EN_BEF_ACT_SHIFT                   18
#define DPU_SCENE_CTL_DPU_CTL_DBG_START1_UPDT_EN_BEF_ACT_MASK                    0x00fc0000 /* updt_en_bef_act, RO, 6 bit */
#define DPU_SCENE_CTL_DPU_CTL_SW_CLR_ST                      0x026c
#define DPU_SCENE_CTL_DPU_CTL_SW_CLR_ST_SW_CLR_ST_SHIFT                          0
#define DPU_SCENE_CTL_DPU_CTL_SW_CLR_ST_SW_CLR_ST_MASK                           0x00000001 /* sw_clr_st, RO, 1 bit */
#define DPU_SCENE_CTL_DPU_CTL_MODULE_EN_RLD_DBG              0x0270



/**
  * @union       dpu_scene_ctl_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, Write 1 clr all NS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_scene_ctl_reg_default_ns_t;
/**
  * @union       dpu_scene_ctl_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, Write 1 clr all AS/CS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_scene_ctl_reg_default_se_t;
/**
  * @union       dpu_scene_ctl_reload_en_ns_t
  * @address     0x000c
  * @brief       shadow enable reg,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en :  1; /* RW, reset: 0x0, force realod register,for debug */
        unsigned int vsync_update_en :  1; /* RW, reset: 0x1, reaload register once a frame */
        unsigned int shadow_read_en  :  1; /* RW, reset: 0x0, read shadow register sel */
        unsigned int reserved_0      : 29; /* NA, reserved */
    } reg;
} dpu_scene_ctl_reload_en_ns_t;
/**
  * @union       dpu_scene_ctl_reload_en_se_t
  * @address     0x0010
  * @brief       sdw_enable_reg,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en_se :  1; /* RW, reset: 0x0, force realod as/cs register,for debug */
        unsigned int vsync_update_en_se :  1; /* RW, reset: 0x1, reaload as/cs register once a frame */
        unsigned int shadow_read_en_se  :  1; /* RW, reset: 0x0, read as/cs shadow register sel */
        unsigned int reserved_0         : 29; /* NA, reserved */
    } reg;
} dpu_scene_ctl_reload_en_se_t;
/**
  * @union       dpu_scene_ctl_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, pulse.force reload ns register */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_scene_ctl_force_pulse_t;
/**
  * @union       dpu_scene_ctl_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, pulse.force reload cs/as register */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_scene_ctl_force_pulse_se_t;
/**
  * @union       dpu_scene_ctl_lbus_err_irq_int_raw_t
  * @address     0x0020
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1C, reset: 0x0, 非安全访问安全寄存器的lbus error中断 raw, default 0 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_scene_ctl_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_scene_ctl_lbus_err_irq_int_force_t
  * @address     0x0024
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1S, reset: 0x0, 非安全访问安全寄存器的lbus error中断 force, write 1 set, debug use */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_scene_ctl_lbus_err_irq_int_force_t;
/**
  * @union       dpu_scene_ctl_lbus_err_irq_int_mask_t
  * @address     0x0028
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_mask :  1; /* RW, reset: 0x1, 非安全访问安全寄存器的lbus error中断 mask, default 1, int off */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_scene_ctl_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_scene_ctl_lbus_err_irq_int_status_t
  * @address     0x002c
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_status :  1; /* RO, reset: 0x0, 非安全访问安全寄存器的lbus error中断 stauts default 0 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dpu_scene_ctl_lbus_err_irq_int_status_t;
/**
  * @union       dpu_scene_ctl_lbus_err_int_addr_t
  * @address     0x0030
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, reserved */
    } reg;
} dpu_scene_ctl_lbus_err_int_addr_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_module_en_t
  * @address     0x0040
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int nml_rch_en        : 10; /* RW, reset: 0x000, bit9…0: rch9…rch0，rchX挂到ctl上 */
        unsigned int nml_pretmg_en     :  6; /* RW, reset: 0x00, bit5..bit0: pretmg5-0挂在ctl上 */
        unsigned int reserved_0        :  2; /* NA, Reserved */
        unsigned int nml_outctl_en     :  1; /* RW, reset: 0x0, outctl挂到ctl上online模式必须配置； */
        unsigned int reserved_1        :  1; /* NA, Reserved */
        unsigned int nml_dscr_en       :  1; /* RW, reset: 0x0, dsc_rdX挂在ctl上 */
        unsigned int nml_frm_timing_en :  6; /* RW, reset: 0x00, bit5..bit0: frm_timing5..frm_timing0, frm_timingX挂在ctl上 */
        unsigned int reserved_2        :  5; /* NA, reserved */
    } reg;
} dpu_scene_ctl_dpu_ctl_module_en_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_updt_en_t
  * @address     0x0044
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int nml_cmd_updt_en :  1; /* RW, reset: 0x0, cmd mode配置\n1:当帧刷新使能\n0:当前帧不刷新\n在纯offline(包含VEU)正常工作时需要配置为1，需要卸载模块时配为0(VEU不卸载) */
        unsigned int reserved_0      : 31; /* NA, reserved */
    } reg;
} dpu_scene_ctl_dpu_ctl_updt_en_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_sw_clr_t
  * @address     0x0048
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sw_clr     :  1; /* W1P, reset: 0x0, 软件下达清除命令，硬件对ctl上的模块进行clear */
        unsigned int dbg_clr    :  1; /* W1P, reset: 0x0, debug模式下，退出dbg模式，并清除当前完问题帧undeflow */
        unsigned int reserved_0 : 30; /* NA, reserved */
    } reg;
} dpu_scene_ctl_dpu_ctl_sw_clr_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_video_mod_t
  * @address     0x004c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int video_mod  :  1; /* RW, reset: 0x0, 0：command模式；(离线时配置为cmd模式)\n1：video模式 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_scene_ctl_dpu_ctl_video_mod_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_inter_t
  * @address     0x0050
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0    :  8; /* NA, Reserved */
        unsigned int timing_inter0 :  8; /* RW, reset: 0x0a, clr_ack到reload的间隔周期，单位：mclk周期。\n建议配置：2*向上取整(max_freq/min_freq)+1,\nmax_freq是所有clock（除pclk）的最高频率；min_freq是所有clock（除pclk）的最低频率 */
        unsigned int timing_inter1 :  8; /* RW, reset: 0x0a, reload到start的间隔周期，单位：mclk周期。\n建议配置：2*向上取整(max_freq/min_freq)+1,\nmax_freq是所有clock（除pclk）的最高频率；min_freq是所有clock（除pclk）的最低频率 */
        unsigned int reserved_1    :  8; /* NA, reserved */
    } reg;
} dpu_scene_ctl_dpu_ctl_inter_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_cmd_auto_ref_en_t
  * @address     0x0054
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmd_auto_refresh_en :  1; /* RW, reset: 0x0, cmd模式下auto_refresh使能 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dpu_scene_ctl_dpu_ctl_cmd_auto_ref_en_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_sw_start_t
  * @address     0x0058
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sw_start   :  1; /* W1P, reset: 0x0, 第0帧sw start，仅用于online */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_scene_ctl_dpu_ctl_sw_start_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_init_en_nml_t
  * @address     0x005c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int nml_init_en :  1; /* RW, reset: 0x0, 初始化使能。使用cmdlist_cmpsx_ch(对应通路的cmps)进行初始化配置\n可以不需要配置cmdlist_cmps_top/other_en通路使能 */
        unsigned int reserved_0  : 31; /* NA, reserved */
    } reg;
} dpu_scene_ctl_dpu_ctl_init_en_nml_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_rch_reuse_nml_t
  * @address     0x0060
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int nml_rch_vrt_reuse : 10; /* RW, reset: 0x000, 0： rchX不做上下复用；\n1： rchX做上下复用 */
        unsigned int reserved_0        : 22; /* NA, reserved */
    } reg;
} dpu_scene_ctl_dpu_ctl_rch_reuse_nml_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_rch_en_reuse_secu_t
  * @address     0x0064
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_rch_en        : 10; /* RW, reset: 0x000, bit9…0: rch9…rch0，rchX挂到ctl上 */
        unsigned int secu_rch_vrt_reuse : 10; /* RW, reset: 0x000, 0： rchX不做上下复用；\n1： rchX做上下复用 */
        unsigned int reserved_0         : 12; /* NA, reserved */
    } reg;
} dpu_scene_ctl_dpu_ctl_rch_en_reuse_secu_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_cmd_updt_en_t
  * @address     0x0068
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_cmd_updt_en :  1; /* RW, reset: 0x0, 当帧刷新使能（仅command模式有效）,security only */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_scene_ctl_dpu_ctl_cmd_updt_en_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_reg_disable_t
  * @address     0x006c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_dscw_disable :  1; /* RW, reset: 0x0, dscw0 disable（用于TUI）\n此bit配置为1表示限制回写，现在只有TUI场景时限制数据回写,TUI场景时必须配置 */
        unsigned int reserved_0        :  1; /* NA, Reserved */
        unsigned int secu_wb_disable   :  2; /* RW, reset: 0x0, bit1,0: wb0,wb1 disable（用于TUI）\n此bit配置为1表示限制回写，现在只有TUI场景时限制数据回写,TUI场景时必须配置 */
        unsigned int reserved_1        : 28; /* NA, reserved */
    } reg;
} dpu_scene_ctl_dpu_ctl_reg_disable_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_wb_dscw_en_t
  * @address     0x0070
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0  : 16; /* NA, Reserved */
        unsigned int nml_wb_en   :  2; /* W1SHS, reset: 0x0, bit1..0： wb1，wb0，wbX挂到ctl上 */
        unsigned int reserved_1  :  1; /* NA, Reserved */
        unsigned int nml_dscw_en :  1; /* W1SHS, reset: 0x0, dsc_wrX挂在ctl上 */
        unsigned int reserved_2  : 12; /* NA, reserved */
    } reg;
} dpu_scene_ctl_dpu_ctl_wb_dscw_en_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_rsvd_t
  * @address     0x0080
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ctl_rsvd   : 32; /* RW, reset: 0x00000000,  */
    } reg;
} dpu_scene_ctl_dpu_ctl_rsvd_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_dbg_mod_en_t
  * @address     0x0240
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_mod     :  1; /* RW, reset: 0x0, 0：工作模式；\n1：debug模式。该模式下，underflow不进行clear */
        unsigned int dbg_reg_det :  1; /* RW, reset: 0x0, 1：使能可以查看reload和start 是否发生过的dbg寄存器 */
        unsigned int reserved_0  : 30; /* NA, reserved */
    } reg;
} dpu_scene_ctl_dpu_ctl_dbg_mod_en_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_dbg0_t
  * @address     0x0250
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int scene_ctl_dbg0 : 32; /* RO, reset: 0x1fffffc1, {[31:29]rsvd\n[28]cmdlist_cfg_cmps_idle,\n[27:26]cmdlist_cfg_wb_idle,\n[25:16]cmdlist_cfg_prepq_idle,\n[15:6] cmdlist_cfg_rdma_idle,\n[5:0]  ctl_cs：\n              1 IDLE\n             10 CLR\n            100 RLD\n           1000 START\n          10000 CLR_WT\n         100000 RESUE_WT\n }, */
    } reg;
} dpu_scene_ctl_dpu_ctl_dbg0_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_dbg1_t
  * @address     0x0254
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int scene_ctl_dbg1 : 32; /* RO, reset: 0x01ff8000, {[31:26]rsvd\n[25]cmdlist_ctl_clr_ack,\n[24:15]cmdlist_rch_clr_ack，\n[14:13]wb_clr_ack,\n[12]dscr_clr_ack,\n[11]dscw_clr_ack,\n[10]outctl_clr_ack,\n[9:0]rdma_clr_ack} */
    } reg;
} dpu_scene_ctl_dpu_ctl_dbg1_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_dbg_reload0_t
  * @address     0x0258
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_reload_bef_act      : 10; /* RO, reset: 0x000, tmg active区到来前是否发出过reload，离线模式不支持 */
        unsigned int prqpq_reload_bef_act     : 10; /* RO, reset: 0x000, tmg active区到来前是否发出过reload，离线模式不支持 */
        unsigned int pretmg_reload_bef_act    :  6; /* RO, reset: 0x00, tmg active区到来前是否发出过reload，离线模式不支持 */
        unsigned int cmps_nml_reload_bef_act  :  1; /* RO, reset: 0x0, tmg active区到来前是否发出过reload，离线模式不支持 */
        unsigned int cmps_secu_reload_bef_act :  1; /* RO, reset: 0x0, tmg active区到来前是否发出过reload，离线模式不支持 */
        unsigned int outctl_reload_bef_act    :  1; /* RO, reset: 0x0, tmg active区到来前是否发出过reload，离线模式不支持 */
        unsigned int dscw_reload_bef_act      :  1; /* RO, reset: 0x0, tmg active区到来前是否发出过reload，离线模式不支持 */
        unsigned int dscr_reload_bef_act      :  1; /* RO, reset: 0x0, tmg active区到来前是否发出过reload，离线模式不支持 */
        unsigned int reserved_0               :  1; /* NA, reserved */
    } reg;
} dpu_scene_ctl_dpu_ctl_dbg_reload0_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_dbg_reload1_t
  * @address     0x025c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_rch_reload_bef_act  : 10; /* RO, reset: 0x000, tmg active区到来前是否发出过reload，离线模式不支持 */
        unsigned int cmdlist_cmps_reload_bef_act :  1; /* RO, reset: 0x0,  */
        unsigned int reserved_0                  :  5; /* NA, Reserved */
        unsigned int wb_reload_bef_act           :  2; /* RO, reset: 0x0, tmg active区到来前是否发出过reload，离线模式不支持 */
        unsigned int tmg_reload_bef_act          :  6; /* RO, reset: 0x00, tmg vsync区到来前是否发出过reload，离线模式不支持 */
        unsigned int reserved_1                  :  8; /* NA, reserved */
    } reg;
} dpu_scene_ctl_dpu_ctl_dbg_reload1_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_dbg_start0_t
  * @address     0x0260
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_start_bef_act      : 10; /* RO, reset: 0x000, tmg active区到来前是否发出过start，离线模式不支持 */
        unsigned int prqpq_start_bef_act     : 10; /* RO, reset: 0x000, tmg active区到来前是否发出过start，离线模式不支持 */
        unsigned int pretmg_start_bef_act    :  6; /* RO, reset: 0x00, tmg active区到来前是否发出过start，离线模式不支持 */
        unsigned int cmps_nml_start_bef_act  :  1; /* RO, reset: 0x0, tmg active区到来前是否发出过start，离线模式不支持 */
        unsigned int cmps_secu_start_bef_act :  1; /* RO, reset: 0x0, 不支持tid0 */
        unsigned int outctl_start_bef_act    :  1; /* RO, reset: 0x0, tmg active区到来前是否发出过start，离线模式不支持 */
        unsigned int dscw_start_bef_act      :  1; /* RO, reset: 0x0, tmg active区到来前是否发出过start，离线模式不支持 */
        unsigned int dscr_start_bef_act      :  1; /* RO, reset: 0x0, tmg active区到来前是否发出过start，离线模式不支持 */
        unsigned int reserved_0              :  1; /* NA, reserved */
    } reg;
} dpu_scene_ctl_dpu_ctl_dbg_start0_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_dbg_start1_t
  * @address     0x0264
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_rch_start_bef_act  : 10; /* RO, reset: 0x000, tmg active区到来前是否发出过start，离线模式不支持 */
        unsigned int cmdlist_cmps_start_bef_act :  1; /* RO, reset: 0x0, tmg active区到来前是否发出过start，离线模式不支持 */
        unsigned int reserved_0                 :  5; /* NA, Reserved */
        unsigned int wb_start_bef_act           :  2; /* RO, reset: 0x0, tmg active区到来前是否发出过start，离线模式不支持 */
        unsigned int updt_en_bef_act            :  6; /* RO, reset: 0x00, tmg vsync区到来前，是否向tmg发出的updt_en=1，即是否发出过刷新新数据 */
        unsigned int reserved_1                 :  8; /* NA, reserved */
    } reg;
} dpu_scene_ctl_dpu_ctl_dbg_start1_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_sw_clr_st_t
  * @address     0x026c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sw_clr_st  :  1; /* RO, reset: 0x0, SW写sw_clr为1置1，HW完成clear清零 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_scene_ctl_dpu_ctl_sw_clr_st_t;
/**
  * @union       dpu_scene_ctl_dpu_ctl_module_en_rld_dbg_t
  * @address     0x0270
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int scene_ctl_module_en_rld_dbg : 32; /* RO, reset: 0x00000000, [26:21] nml_frm_timing_en_rld\n[20] nml_dscr_en_rld\n[19] nml_dscw_en_rld\n[18] nml_outctl_en_rld\n[17:16] nml_wb_en_rld\n[15:10] nml_pretmg_en_rld\n[9:0] nml_rch_en_rld */
    } reg;
} dpu_scene_ctl_dpu_ctl_module_en_rld_dbg_t;

struct dpu_hw_scene_ctl_common {
  dpu_scene_ctl_reg_default_ns_t def_ns;
  dpu_scene_ctl_reg_default_se_t def_se;
  dpu_scene_ctl_reload_en_ns_t reload_en_ns;
  dpu_scene_ctl_reload_en_se_t reload_en_se;
  dpu_scene_ctl_force_pulse_t force_pulse;
  dpu_scene_ctl_force_pulse_se_t force_pulse_se;
};

struct dpu_hw_scene_ctl_func {
  dpu_scene_ctl_dpu_ctl_module_en_t module_en;
  dpu_scene_ctl_dpu_ctl_updt_en_t updt_en;
  dpu_scene_ctl_dpu_ctl_sw_clr_t sw_clr;
  dpu_scene_ctl_dpu_ctl_video_mod_t video_mod;
  dpu_scene_ctl_dpu_ctl_inter_t inter;
  dpu_scene_ctl_dpu_ctl_cmd_auto_ref_en_t cmd_auto_ref_en;
  dpu_scene_ctl_dpu_ctl_sw_start_t sw_start;
  dpu_scene_ctl_dpu_ctl_init_en_nml_t init_en_nml;
  dpu_scene_ctl_dpu_ctl_rch_reuse_nml_t rch_reuse_nml;
  dpu_scene_ctl_dpu_ctl_rch_en_reuse_secu_t rch_en_reuse_secu;
  dpu_scene_ctl_dpu_ctl_cmd_updt_en_t cmd_updt_en;
  dpu_scene_ctl_dpu_ctl_reg_disable_t reg_disable;
  dpu_scene_ctl_dpu_ctl_wb_dscw_en_t wb_dscw_en;
  dpu_scene_ctl_dpu_ctl_rsvd_t rsvd;
};

struct dpu_hw_scene_ctl_dbg {
  dpu_scene_ctl_dpu_ctl_dbg_mod_en_t dbg_mod_en;

  dpu_scene_ctl_dpu_ctl_dbg0_t dbg0;
  dpu_scene_ctl_dpu_ctl_dbg1_t dbg1;
  dpu_scene_ctl_dpu_ctl_dbg_reload0_t dbg_reload0;
  dpu_scene_ctl_dpu_ctl_dbg_reload1_t dbg_reload1;
  dpu_scene_ctl_dpu_ctl_dbg_start0_t dbg_start0;
  dpu_scene_ctl_dpu_ctl_dbg_start1_t dbg_start1;

  dpu_scene_ctl_dpu_ctl_sw_clr_st_t sw_clr_st;

  dpu_scene_ctl_dpu_ctl_module_en_rld_dbg_t module_en_rld_dbg;
};

struct dpu_hw_scene_ctl_config {
  struct dpu_hw_scene_ctl_common common;

  struct dpu_hw_scene_ctl_func func;

  struct dpu_hw_scene_ctl_dbg debug;
};
#endif /* __DPU_SCENE_CTL_REGIF_H__ */
