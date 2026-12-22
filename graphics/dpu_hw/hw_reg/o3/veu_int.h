/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for veu_int
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 1024Byte
 * GenerateDate : 2024-12-19 19:27:07
 * author/date  : 2024.8.9/douyang
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __VEU_INT_REGIF_H__
#define __VEU_INT_REGIF_H__

#define VEU_INT_REG_DEFAULT_NS                 0x0000
#define VEU_INT_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                               0 /* reg_default_ns, W1P, 1 bit */
#define VEU_INT_REG_DEFAULT_SE                 0x0004
#define VEU_INT_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                               0 /* reg_default_se, W1P, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_RAW           0x0040
#define VEU_INT_VEU_FUNC_IRQ_INT_RAW_CMDLIST_CH_FRM_CFG_DONE_INT_RAW_SHIFT        0 /* cmdlist_ch_frm_cfg_done_int_raw, W1C, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_RAW_CMDLIST_CH_ENTER_PEND_NML_INT_RAW_SHIFT      1 /* cmdlist_ch_enter_pend_nml_int_raw, W1C, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_RAW_CMDLIST_CH_ENTER_PEND_SEC_INT_RAW_SHIFT      2 /* cmdlist_ch_enter_pend_sec_int_raw, W1C, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_RAW_CTL_NML_CFG_RDY_CLR_INT_RAW_SHIFT            3 /* ctl_nml_cfg_rdy_clr_int_raw, W1C, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_RAW_CTL_WB_FRM_DONE_INT_RAW_SHIFT                4 /* ctl_wb_frm_done_int_raw, W1C, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_RAW_CTL_SW_CLR_DONE_INT_RAW_SHIFT                5 /* ctl_sw_clr_done_int_raw, W1C, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_RAW_WB_SLICE_DONE_INT_RAW_SHIFT                  6 /* wb_slice_done_int_raw, W1C, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_RAW_SMMU_TBU_RAS_INT_RAW_SHIFT                   7 /* smmu_tbu_ras_int_raw, W1C, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_RAW_SMMU_TBU_PMU_INT_RAW_SHIFT                   8 /* smmu_tbu_pmu_int_raw, W1C, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_FORCE         0x0044
#define VEU_INT_VEU_FUNC_IRQ_INT_FORCE_CMDLIST_CH_FRM_CFG_DONE_INT_RAW_SHIFT      0 /* cmdlist_ch_frm_cfg_done_int_raw, W1S, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_FORCE_CMDLIST_CH_ENTER_PEND_NML_INT_RAW_SHIFT    1 /* cmdlist_ch_enter_pend_nml_int_raw, W1S, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_FORCE_CMDLIST_CH_ENTER_PEND_SEC_INT_RAW_SHIFT    2 /* cmdlist_ch_enter_pend_sec_int_raw, W1S, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_FORCE_CTL_NML_CFG_RDY_CLR_INT_RAW_SHIFT          3 /* ctl_nml_cfg_rdy_clr_int_raw, W1S, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_FORCE_CTL_WB_FRM_DONE_INT_RAW_SHIFT              4 /* ctl_wb_frm_done_int_raw, W1S, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_FORCE_CTL_SW_CLR_DONE_INT_RAW_SHIFT              5 /* ctl_sw_clr_done_int_raw, W1S, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_FORCE_WB_SLICE_DONE_INT_RAW_SHIFT                6 /* wb_slice_done_int_raw, W1S, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_FORCE_SMMU_TBU_RAS_INT_RAW_SHIFT                 7 /* smmu_tbu_ras_int_raw, W1S, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_FORCE_SMMU_TBU_PMU_INT_RAW_SHIFT                 8 /* smmu_tbu_pmu_int_raw, W1S, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK          0x0048
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CMDLIST_CH_FRM_CFG_DONE_INT_MASK_SHIFT      0
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CMDLIST_CH_FRM_CFG_DONE_INT_MASK_MASK       0x00000001 /* cmdlist_ch_frm_cfg_done_int_mask, RW, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CMDLIST_CH_ENTER_PEND_NML_INT_MASK_SHIFT    1
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CMDLIST_CH_ENTER_PEND_NML_INT_MASK_MASK     0x00000002 /* cmdlist_ch_enter_pend_nml_int_mask, RW, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CMDLIST_CH_ENTER_PEND_SEC_INT_MASK_SHIFT    2
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CMDLIST_CH_ENTER_PEND_SEC_INT_MASK_MASK     0x00000004 /* cmdlist_ch_enter_pend_sec_int_mask, RW, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CTL_NML_CFG_RDY_CLR_INT_MASK_SHIFT          3
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CTL_NML_CFG_RDY_CLR_INT_MASK_MASK           0x00000008 /* ctl_nml_cfg_rdy_clr_int_mask, RW, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CTL_WB_FRM_DONE_INT_MASK_SHIFT              4
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CTL_WB_FRM_DONE_INT_MASK_MASK               0x00000010 /* ctl_wb_frm_done_int_mask, RW, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CTL_SW_CLR_DONE_INT_MASK_SHIFT              5
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CTL_SW_CLR_DONE_INT_MASK_MASK               0x00000020 /* ctl_sw_clr_done_int_mask, RW, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_WB_SLICE_DONE_INT_MASK_SHIFT                6
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_WB_SLICE_DONE_INT_MASK_MASK                 0x00000040 /* wb_slice_done_int_mask, RW, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_SMMU_TBU_RAS_INT_MASK_SHIFT                 7
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_SMMU_TBU_RAS_INT_MASK_MASK                  0x00000080 /* smmu_tbu_ras_int_mask, RW, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_SMMU_TBU_PMU_INT_MASK_SHIFT                 8
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_SMMU_TBU_PMU_INT_MASK_MASK                  0x00000100 /* smmu_tbu_pmu_int_mask, RW, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS        0x004c
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CMDLIST_CH_FRM_CFG_DONE_INT_STATUS_SHIFT  0
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CMDLIST_CH_FRM_CFG_DONE_INT_STATUS_MASK   0x00000001 /* cmdlist_ch_frm_cfg_done_int_status, RO, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CMDLIST_CH_ENTER_PEND_NML_INT_STATUS_SHIFT 1
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CMDLIST_CH_ENTER_PEND_NML_INT_STATUS_MASK  0x00000002 /* cmdlist_ch_enter_pend_nml_int_status, RO, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CMDLIST_CH_ENTER_PEND_SEC_INT_STATUS_SHIFT 2
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CMDLIST_CH_ENTER_PEND_SEC_INT_STATUS_MASK  0x00000004 /* cmdlist_ch_enter_pend_sec_int_status, RO, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CTL_NML_CFG_RDY_CLR_INT_STATUS_SHIFT      3
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CTL_NML_CFG_RDY_CLR_INT_STATUS_MASK       0x00000008 /* ctl_nml_cfg_rdy_clr_int_status, RO, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CTL_WB_FRM_DONE_INT_STATUS_SHIFT          4
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CTL_WB_FRM_DONE_INT_STATUS_MASK           0x00000010 /* ctl_wb_frm_done_int_status, RO, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CTL_SW_CLR_DONE_INT_STATUS_SHIFT          5
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CTL_SW_CLR_DONE_INT_STATUS_MASK           0x00000020 /* ctl_sw_clr_done_int_status, RO, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_WB_SLICE_DONE_INT_STATUS_SHIFT            6
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_WB_SLICE_DONE_INT_STATUS_MASK             0x00000040 /* wb_slice_done_int_status, RO, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_SMMU_TBU_RAS_INT_STATUS_SHIFT             7
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_SMMU_TBU_RAS_INT_STATUS_MASK              0x00000080 /* smmu_tbu_ras_int_status, RO, 1 bit */
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_SMMU_TBU_PMU_INT_STATUS_SHIFT             8
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_SMMU_TBU_PMU_INT_STATUS_MASK              0x00000100 /* smmu_tbu_pmu_int_status, RO, 1 bit */
#define VEU_INT_VEU_DBG_IRQ_INT_MASK           0x0050
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_RDMA_DBG_IRQ_MASK_SHIFT                      0
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_RDMA_DBG_IRQ_MASK_MASK                       0x00000001 /* rdma_dbg_irq_mask, RW, 1 bit */
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_WB_CORE_DBG_IRQ_MASK_SHIFT                   1
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_WB_CORE_DBG_IRQ_MASK_MASK                    0x00000002 /* wb_core_dbg_irq_mask, RW, 1 bit */
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_CMDLIST_DBG_IRQ_MASK_SHIFT                   2
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_CMDLIST_DBG_IRQ_MASK_MASK                    0x00000004 /* cmdlist_dbg_irq_mask, RW, 1 bit */
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_CTL_DBG_IRQ_MASK_SHIFT                       3
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_CTL_DBG_IRQ_MASK_MASK                        0x00000008 /* ctl_dbg_irq_mask, RW, 1 bit */
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_LBUS_ERR_IRQ_MASK_SHIFT                      4
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_LBUS_ERR_IRQ_MASK_MASK                       0x00000010 /* lbus_err_irq_mask, RW, 1 bit */
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_LBUS_TIMEOUT_IRQ_MASK_SHIFT                  5
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_LBUS_TIMEOUT_IRQ_MASK_MASK                   0x00000020 /* lbus_timeout_irq_mask, RW, 1 bit */
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_VEU_PQ_DBG_IRQ_MASK_SHIFT                    6
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_VEU_PQ_DBG_IRQ_MASK_MASK                     0x00000040 /* veu_pq_dbg_irq_mask, RW, 1 bit */
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS         0x0054
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_RDMA_DBG_IRQ_STATUS_SHIFT                  0
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_RDMA_DBG_IRQ_STATUS_MASK                   0x00000001 /* rdma_dbg_irq_status, RO, 1 bit */
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_WB_CORE_DBG_IRQ_STATUS_SHIFT               1
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_WB_CORE_DBG_IRQ_STATUS_MASK                0x00000002 /* wb_core_dbg_irq_status, RO, 1 bit */
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_CMDLIST_DBG_IRQ_STATUS_SHIFT               2
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_CMDLIST_DBG_IRQ_STATUS_MASK                0x00000004 /* cmdlist_dbg_irq_status, RO, 1 bit */
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_CTL_DBG_IRQ_STATUS_SHIFT                   3
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_CTL_DBG_IRQ_STATUS_MASK                    0x00000008 /* ctl_dbg_irq_status, RO, 1 bit */
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_LBUS_ERR_IRQ_STATUS_SHIFT                  4
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_LBUS_ERR_IRQ_STATUS_MASK                   0x00000010 /* lbus_err_irq_status, RO, 1 bit */
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_LBUS_TIMEOUT_IRQ_STATUS_SHIFT              5
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_LBUS_TIMEOUT_IRQ_STATUS_MASK               0x00000020 /* lbus_timeout_irq_status, RO, 1 bit */
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_VEU_PQ_DBG_IRQ_STATUS_SHIFT                6
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_VEU_PQ_DBG_IRQ_STATUS_MASK                 0x00000040 /* veu_pq_dbg_irq_status, RO, 1 bit */



/**
  * @union       veu_int_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} veu_int_reg_default_ns_t;
/**
  * @union       veu_int_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, 写1，所有安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} veu_int_reg_default_se_t;
/**
  * @union       veu_int_veu_func_irq_int_raw_t
  * @address     0x0040
  * @brief        RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_ch_frm_cfg_done_int_raw   :  1; /* W1C, reset: 0x0, 每个通道配置完毕中断 raw, default 0 */
        unsigned int cmdlist_ch_enter_pend_nml_int_raw :  1; /* W1C, reset: 0x0, 非安全节点进入pending状态 raw, default 0 */
        unsigned int cmdlist_ch_enter_pend_sec_int_raw :  1; /* W1C, reset: 0x0, 安全节点进入pending状态 raw, default 0 */
        unsigned int ctl_nml_cfg_rdy_clr_int_raw       :  1; /* W1C, reset: 0x0, 非安全端cfg_rdy清除中断 raw, default 0 */
        unsigned int ctl_wb_frm_done_int_raw           :  1; /* W1C, reset: 0x0, wb一帧完成中断 raw, default 0 */
        unsigned int ctl_sw_clr_done_int_raw           :  1; /* W1C, reset: 0x0, 清除完毕中断 raw, default 0 */
        unsigned int wb_slice_done_int_raw             :  1; /* W1C, reset: 0x0, wb切slice结束中断 raw, default 0 */
        unsigned int smmu_tbu_ras_int_raw              :  1; /* W1C, reset: 0x0, smmu tbu ras中断 raw, default 0 */
        unsigned int smmu_tbu_pmu_int_raw              :  1; /* W1C, reset: 0x0, smmu tbu pmu中断 raw, default 0 */
        unsigned int reserved_0                        : 23; /* NA, reserved */
    } reg;
} veu_int_veu_func_irq_int_raw_t;
/**
  * @union       veu_int_veu_func_irq_int_force_t
  * @address     0x0044
  * @brief        RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_ch_frm_cfg_done_int_raw   :  1; /* W1S, reset: 0x0, 每个通道配置完毕中断 force, write 1 set, debug use */
        unsigned int cmdlist_ch_enter_pend_nml_int_raw :  1; /* W1S, reset: 0x0, 非安全节点进入pending状态 force, write 1 set, debug use */
        unsigned int cmdlist_ch_enter_pend_sec_int_raw :  1; /* W1S, reset: 0x0, 安全节点进入pending状态 force, write 1 set, debug use */
        unsigned int ctl_nml_cfg_rdy_clr_int_raw       :  1; /* W1S, reset: 0x0, 非安全端cfg_rdy清除中断 force, write 1 set, debug use */
        unsigned int ctl_wb_frm_done_int_raw           :  1; /* W1S, reset: 0x0, wb一帧完成中断 force, write 1 set, debug use */
        unsigned int ctl_sw_clr_done_int_raw           :  1; /* W1S, reset: 0x0, 清除完毕中断 force, write 1 set, debug use */
        unsigned int wb_slice_done_int_raw             :  1; /* W1S, reset: 0x0, wb切slice结束中断 force, write 1 set, debug use */
        unsigned int smmu_tbu_ras_int_raw              :  1; /* W1S, reset: 0x0, smmu tbu ras中断 force, write 1 set, debug use */
        unsigned int smmu_tbu_pmu_int_raw              :  1; /* W1S, reset: 0x0, smmu tbu pmu中断 force, write 1 set, debug use */
        unsigned int reserved_0                        : 23; /* NA, reserved */
    } reg;
} veu_int_veu_func_irq_int_force_t;
/**
  * @union       veu_int_veu_func_irq_int_mask_t
  * @address     0x0048
  * @brief        RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_ch_frm_cfg_done_int_mask   :  1; /* RW, reset: 0x1, 每个通道配置完毕中断 mask, default 1, int off */
        unsigned int cmdlist_ch_enter_pend_nml_int_mask :  1; /* RW, reset: 0x1, 非安全节点进入pending状态 mask, default 1, int off */
        unsigned int cmdlist_ch_enter_pend_sec_int_mask :  1; /* RW, reset: 0x1, 安全节点进入pending状态 mask, default 1, int off */
        unsigned int ctl_nml_cfg_rdy_clr_int_mask       :  1; /* RW, reset: 0x1, 非安全端cfg_rdy清除中断 mask, default 1, int off */
        unsigned int ctl_wb_frm_done_int_mask           :  1; /* RW, reset: 0x1, wb一帧完成中断 mask, default 1, int off */
        unsigned int ctl_sw_clr_done_int_mask           :  1; /* RW, reset: 0x1, 清除完毕中断 mask, default 1, int off */
        unsigned int wb_slice_done_int_mask             :  1; /* RW, reset: 0x1, wb切slice结束中断 mask, default 1, int off */
        unsigned int smmu_tbu_ras_int_mask              :  1; /* RW, reset: 0x1, smmu tbu ras中断 mask, default 1, int off */
        unsigned int smmu_tbu_pmu_int_mask              :  1; /* RW, reset: 0x1, smmu tbu pmu中断 mask, default 1, int off */
        unsigned int reserved_0                         : 23; /* NA, reserved */
    } reg;
} veu_int_veu_func_irq_int_mask_t;
/**
  * @union       veu_int_veu_func_irq_int_status_t
  * @address     0x004c
  * @brief        RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_ch_frm_cfg_done_int_status   :  1; /* RO, reset: 0x0, 每个通道配置完毕中断 stauts default 0 */
        unsigned int cmdlist_ch_enter_pend_nml_int_status :  1; /* RO, reset: 0x0, 非安全节点进入pending状态 stauts default 0 */
        unsigned int cmdlist_ch_enter_pend_sec_int_status :  1; /* RO, reset: 0x0, 安全节点进入pending状态 stauts default 0 */
        unsigned int ctl_nml_cfg_rdy_clr_int_status       :  1; /* RO, reset: 0x0, 非安全端cfg_rdy清除中断 stauts default 0 */
        unsigned int ctl_wb_frm_done_int_status           :  1; /* RO, reset: 0x0, wb一帧完成中断 stauts default 0 */
        unsigned int ctl_sw_clr_done_int_status           :  1; /* RO, reset: 0x0, 清除完毕中断 stauts default 0 */
        unsigned int wb_slice_done_int_status             :  1; /* RO, reset: 0x0, wb切slice结束中断 stauts default 0 */
        unsigned int smmu_tbu_ras_int_status              :  1; /* RO, reset: 0x0, smmu tbu ras中断 stauts default 0 */
        unsigned int smmu_tbu_pmu_int_status              :  1; /* RO, reset: 0x0, smmu tbu pmu中断 stauts default 0 */
        unsigned int reserved_0                           : 23; /* NA, reserved */
    } reg;
} veu_int_veu_func_irq_int_status_t;
/**
  * @union       veu_int_veu_dbg_irq_int_mask_t
  * @address     0x0050
  * @brief        MS2-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_dbg_irq_mask     :  1; /* RW, reset: 0x1, rdma debug中断，电平 mask, default 1, int off */
        unsigned int wb_core_dbg_irq_mask  :  1; /* RW, reset: 0x1, wb core debug中断，电平 mask, default 1, int off */
        unsigned int cmdlist_dbg_irq_mask  :  1; /* RW, reset: 0x1, cmdlist debug中断，电平 mask, default 1, int off */
        unsigned int ctl_dbg_irq_mask      :  1; /* RW, reset: 0x1, veu ctrl debug中断，电平 mask, default 1, int off */
        unsigned int lbus_err_irq_mask     :  1; /* RW, reset: 0x1, localbus err中断，电平 mask, default 1, int off */
        unsigned int lbus_timeout_irq_mask :  1; /* RW, reset: 0x1, localbus超时中断，电平 mask, default 1, int off */
        unsigned int veu_pq_dbg_irq_mask   :  1; /* RW, reset: 0x1, veu pipe debug中断，电平 mask, default 1, int off */
        unsigned int reserved_0            : 25; /* NA, reserved */
    } reg;
} veu_int_veu_dbg_irq_int_mask_t;
/**
  * @union       veu_int_veu_dbg_irq_int_status_t
  * @address     0x0054
  * @brief        MS2-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_dbg_irq_status     :  1; /* RO, reset: 0x0, rdma debug中断，电平 stauts default 0 */
        unsigned int wb_core_dbg_irq_status  :  1; /* RO, reset: 0x0, wb core debug中断，电平 stauts default 0 */
        unsigned int cmdlist_dbg_irq_status  :  1; /* RO, reset: 0x0, cmdlist debug中断，电平 stauts default 0 */
        unsigned int ctl_dbg_irq_status      :  1; /* RO, reset: 0x0, veu ctrl debug中断，电平 stauts default 0 */
        unsigned int lbus_err_irq_status     :  1; /* RO, reset: 0x0, localbus err中断，电平 stauts default 0 */
        unsigned int lbus_timeout_irq_status :  1; /* RO, reset: 0x0, localbus超时中断，电平 stauts default 0 */
        unsigned int veu_pq_dbg_irq_status   :  1; /* RO, reset: 0x0, veu pipe debug中断，电平 stauts default 0 */
        unsigned int reserved_0              : 25; /* NA, reserved */
    } reg;
} veu_int_veu_dbg_irq_int_status_t;

struct dpu_hw_veu_int_common {
  veu_int_reg_default_ns_t def_ns;
  veu_int_reg_default_se_t def_se;
};

struct dpu_hw_veu_int_func_irq {
  veu_int_veu_func_irq_int_raw_t int_raw;
  veu_int_veu_func_irq_int_force_t int_force;
  veu_int_veu_func_irq_int_mask_t int_mask;
  veu_int_veu_func_irq_int_status_t int_status;
};

struct dpu_hw_veu_int_dbg_irq {
  veu_int_veu_dbg_irq_int_mask_t int_mask;
  veu_int_veu_dbg_irq_int_status_t int_status;
};

struct dpu_hw_veu_int_config {
  struct dpu_hw_veu_int_common common;

  struct dpu_hw_veu_int_func_irq func_irq;
  struct dpu_hw_veu_int_dbg_irq dbg_irq;

  struct dpu_hw_blk *hw;
};
#endif /* __VEU_INT_REGIF_H__ */
