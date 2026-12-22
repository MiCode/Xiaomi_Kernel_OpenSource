/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for veu_int
 *
 */

#ifndef __VEU_INT_REGIF_H__
#define __VEU_INT_REGIF_H__

#define VEU_INT_REG_DEFAULT_NS                 0x0000
#define VEU_INT_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                               0
#define VEU_INT_REG_DEFAULT_SE                 0x0004
#define VEU_INT_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                               0
#define VEU_INT_VEU_FUNC_IRQ_INT_RAW           0x0040
#define VEU_INT_VEU_FUNC_IRQ_INT_RAW_CMDLIST_CH_FRM_CFG_DONE_INT_RAW_SHIFT        0
#define VEU_INT_VEU_FUNC_IRQ_INT_RAW_CMDLIST_CH_ENTER_PEND_NML_INT_RAW_SHIFT      1
#define VEU_INT_VEU_FUNC_IRQ_INT_RAW_CMDLIST_CH_ENTER_PEND_SEC_INT_RAW_SHIFT      2
#define VEU_INT_VEU_FUNC_IRQ_INT_RAW_CTL_NML_CFG_RDY_CLR_INT_RAW_SHIFT            3
#define VEU_INT_VEU_FUNC_IRQ_INT_RAW_CTL_WB_FRM_DONE_INT_RAW_SHIFT                4
#define VEU_INT_VEU_FUNC_IRQ_INT_RAW_CTL_SW_CLR_DONE_INT_RAW_SHIFT                5
#define VEU_INT_VEU_FUNC_IRQ_INT_RAW_WB_SLICE_DONE_INT_RAW_SHIFT                  6
#define VEU_INT_VEU_FUNC_IRQ_INT_RAW_SMMU_TBU_RAS_INT_RAW_SHIFT                   7
#define VEU_INT_VEU_FUNC_IRQ_INT_RAW_SMMU_TBU_PMU_INT_RAW_SHIFT                   8
#define VEU_INT_VEU_FUNC_IRQ_INT_FORCE         0x0044
#define VEU_INT_VEU_FUNC_IRQ_INT_FORCE_CMDLIST_CH_FRM_CFG_DONE_INT_RAW_SHIFT      0
#define VEU_INT_VEU_FUNC_IRQ_INT_FORCE_CMDLIST_CH_ENTER_PEND_NML_INT_RAW_SHIFT    1
#define VEU_INT_VEU_FUNC_IRQ_INT_FORCE_CMDLIST_CH_ENTER_PEND_SEC_INT_RAW_SHIFT    2
#define VEU_INT_VEU_FUNC_IRQ_INT_FORCE_CTL_NML_CFG_RDY_CLR_INT_RAW_SHIFT          3
#define VEU_INT_VEU_FUNC_IRQ_INT_FORCE_CTL_WB_FRM_DONE_INT_RAW_SHIFT              4
#define VEU_INT_VEU_FUNC_IRQ_INT_FORCE_CTL_SW_CLR_DONE_INT_RAW_SHIFT              5
#define VEU_INT_VEU_FUNC_IRQ_INT_FORCE_WB_SLICE_DONE_INT_RAW_SHIFT                6
#define VEU_INT_VEU_FUNC_IRQ_INT_FORCE_SMMU_TBU_RAS_INT_RAW_SHIFT                 7
#define VEU_INT_VEU_FUNC_IRQ_INT_FORCE_SMMU_TBU_PMU_INT_RAW_SHIFT                 8
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK          0x0048
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CMDLIST_CH_FRM_CFG_DONE_INT_MASK_SHIFT      0
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CMDLIST_CH_FRM_CFG_DONE_INT_MASK_MASK       0x00000001
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CMDLIST_CH_ENTER_PEND_NML_INT_MASK_SHIFT    1
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CMDLIST_CH_ENTER_PEND_NML_INT_MASK_MASK     0x00000002
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CMDLIST_CH_ENTER_PEND_SEC_INT_MASK_SHIFT    2
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CMDLIST_CH_ENTER_PEND_SEC_INT_MASK_MASK     0x00000004
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CTL_NML_CFG_RDY_CLR_INT_MASK_SHIFT          3
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CTL_NML_CFG_RDY_CLR_INT_MASK_MASK           0x00000008
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CTL_WB_FRM_DONE_INT_MASK_SHIFT              4
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CTL_WB_FRM_DONE_INT_MASK_MASK               0x00000010
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CTL_SW_CLR_DONE_INT_MASK_SHIFT              5
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_CTL_SW_CLR_DONE_INT_MASK_MASK               0x00000020
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_WB_SLICE_DONE_INT_MASK_SHIFT                6
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_WB_SLICE_DONE_INT_MASK_MASK                 0x00000040
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_SMMU_TBU_RAS_INT_MASK_SHIFT                 7
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_SMMU_TBU_RAS_INT_MASK_MASK                  0x00000080
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_SMMU_TBU_PMU_INT_MASK_SHIFT                 8
#define VEU_INT_VEU_FUNC_IRQ_INT_MASK_SMMU_TBU_PMU_INT_MASK_MASK                  0x00000100
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS        0x004c
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CMDLIST_CH_FRM_CFG_DONE_INT_STATUS_SHIFT  0
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CMDLIST_CH_FRM_CFG_DONE_INT_STATUS_MASK   0x00000001
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CMDLIST_CH_ENTER_PEND_NML_INT_STATUS_SHIFT 1
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CMDLIST_CH_ENTER_PEND_NML_INT_STATUS_MASK  0x00000002
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CMDLIST_CH_ENTER_PEND_SEC_INT_STATUS_SHIFT 2
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CMDLIST_CH_ENTER_PEND_SEC_INT_STATUS_MASK  0x00000004
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CTL_NML_CFG_RDY_CLR_INT_STATUS_SHIFT      3
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CTL_NML_CFG_RDY_CLR_INT_STATUS_MASK       0x00000008
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CTL_WB_FRM_DONE_INT_STATUS_SHIFT          4
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CTL_WB_FRM_DONE_INT_STATUS_MASK           0x00000010
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CTL_SW_CLR_DONE_INT_STATUS_SHIFT          5
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_CTL_SW_CLR_DONE_INT_STATUS_MASK           0x00000020
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_WB_SLICE_DONE_INT_STATUS_SHIFT            6
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_WB_SLICE_DONE_INT_STATUS_MASK             0x00000040
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_SMMU_TBU_RAS_INT_STATUS_SHIFT             7
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_SMMU_TBU_RAS_INT_STATUS_MASK              0x00000080
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_SMMU_TBU_PMU_INT_STATUS_SHIFT             8
#define VEU_INT_VEU_FUNC_IRQ_INT_STATUS_SMMU_TBU_PMU_INT_STATUS_MASK              0x00000100
#define VEU_INT_VEU_DBG_IRQ_INT_MASK           0x0050
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_RDMA_DBG_IRQ_MASK_SHIFT                      0
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_RDMA_DBG_IRQ_MASK_MASK                       0x00000001
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_WB_CORE_DBG_IRQ_MASK_SHIFT                   1
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_WB_CORE_DBG_IRQ_MASK_MASK                    0x00000002
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_CMDLIST_DBG_IRQ_MASK_SHIFT                   2
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_CMDLIST_DBG_IRQ_MASK_MASK                    0x00000004
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_CTL_DBG_IRQ_MASK_SHIFT                       3
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_CTL_DBG_IRQ_MASK_MASK                        0x00000008
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_LBUS_ERR_IRQ_MASK_SHIFT                      4
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_LBUS_ERR_IRQ_MASK_MASK                       0x00000010
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_LBUS_TIMEOUT_IRQ_MASK_SHIFT                  5
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_LBUS_TIMEOUT_IRQ_MASK_MASK                   0x00000020
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_VEU_PQ_DBG_IRQ_MASK_SHIFT                    6
#define VEU_INT_VEU_DBG_IRQ_INT_MASK_VEU_PQ_DBG_IRQ_MASK_MASK                     0x00000040
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS         0x0054
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_RDMA_DBG_IRQ_STATUS_SHIFT                  0
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_RDMA_DBG_IRQ_STATUS_MASK                   0x00000001
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_WB_CORE_DBG_IRQ_STATUS_SHIFT               1
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_WB_CORE_DBG_IRQ_STATUS_MASK                0x00000002
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_CMDLIST_DBG_IRQ_STATUS_SHIFT               2
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_CMDLIST_DBG_IRQ_STATUS_MASK                0x00000004
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_CTL_DBG_IRQ_STATUS_SHIFT                   3
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_CTL_DBG_IRQ_STATUS_MASK                    0x00000008
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_LBUS_ERR_IRQ_STATUS_SHIFT                  4
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_LBUS_ERR_IRQ_STATUS_MASK                   0x00000010
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_LBUS_TIMEOUT_IRQ_STATUS_SHIFT              5
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_LBUS_TIMEOUT_IRQ_STATUS_MASK               0x00000020
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_VEU_PQ_DBG_IRQ_STATUS_SHIFT                6
#define VEU_INT_VEU_DBG_IRQ_INT_STATUS_VEU_PQ_DBG_IRQ_STATUS_MASK                 0x00000040

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1;
        unsigned int reserved_0     : 31;
    } reg;
} veu_int_reg_default_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1;
        unsigned int reserved_0     : 31;
    } reg;
} veu_int_reg_default_se_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_ch_frm_cfg_done_int_raw   :  1;
        unsigned int cmdlist_ch_enter_pend_nml_int_raw :  1;
        unsigned int cmdlist_ch_enter_pend_sec_int_raw :  1;
        unsigned int ctl_nml_cfg_rdy_clr_int_raw       :  1;
        unsigned int ctl_wb_frm_done_int_raw           :  1;
        unsigned int ctl_sw_clr_done_int_raw           :  1;
        unsigned int wb_slice_done_int_raw             :  1;
        unsigned int smmu_tbu_ras_int_raw              :  1;
        unsigned int smmu_tbu_pmu_int_raw              :  1;
        unsigned int reserved_0                        : 23;
    } reg;
} veu_int_veu_func_irq_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_ch_frm_cfg_done_int_raw   :  1;
        unsigned int cmdlist_ch_enter_pend_nml_int_raw :  1;
        unsigned int cmdlist_ch_enter_pend_sec_int_raw :  1;
        unsigned int ctl_nml_cfg_rdy_clr_int_raw       :  1;
        unsigned int ctl_wb_frm_done_int_raw           :  1;
        unsigned int ctl_sw_clr_done_int_raw           :  1;
        unsigned int wb_slice_done_int_raw             :  1;
        unsigned int smmu_tbu_ras_int_raw              :  1;
        unsigned int smmu_tbu_pmu_int_raw              :  1;
        unsigned int reserved_0                        : 23;
    } reg;
} veu_int_veu_func_irq_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_ch_frm_cfg_done_int_mask   :  1;
        unsigned int cmdlist_ch_enter_pend_nml_int_mask :  1;
        unsigned int cmdlist_ch_enter_pend_sec_int_mask :  1;
        unsigned int ctl_nml_cfg_rdy_clr_int_mask       :  1;
        unsigned int ctl_wb_frm_done_int_mask           :  1;
        unsigned int ctl_sw_clr_done_int_mask           :  1;
        unsigned int wb_slice_done_int_mask             :  1;
        unsigned int smmu_tbu_ras_int_mask              :  1;
        unsigned int smmu_tbu_pmu_int_mask              :  1;
        unsigned int reserved_0                         : 23;
    } reg;
} veu_int_veu_func_irq_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cmdlist_ch_frm_cfg_done_int_status   :  1;
        unsigned int cmdlist_ch_enter_pend_nml_int_status :  1;
        unsigned int cmdlist_ch_enter_pend_sec_int_status :  1;
        unsigned int ctl_nml_cfg_rdy_clr_int_status       :  1;
        unsigned int ctl_wb_frm_done_int_status           :  1;
        unsigned int ctl_sw_clr_done_int_status           :  1;
        unsigned int wb_slice_done_int_status             :  1;
        unsigned int smmu_tbu_ras_int_status              :  1;
        unsigned int smmu_tbu_pmu_int_status              :  1;
        unsigned int reserved_0                           : 23;
    } reg;
} veu_int_veu_func_irq_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_dbg_irq_mask     :  1;
        unsigned int wb_core_dbg_irq_mask  :  1;
        unsigned int cmdlist_dbg_irq_mask  :  1;
        unsigned int ctl_dbg_irq_mask      :  1;
        unsigned int lbus_err_irq_mask     :  1;
        unsigned int lbus_timeout_irq_mask :  1;
        unsigned int veu_pq_dbg_irq_mask   :  1;
        unsigned int reserved_0            : 25;
    } reg;
} veu_int_veu_dbg_irq_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_dbg_irq_status     :  1;
        unsigned int wb_core_dbg_irq_status  :  1;
        unsigned int cmdlist_dbg_irq_status  :  1;
        unsigned int ctl_dbg_irq_status      :  1;
        unsigned int lbus_err_irq_status     :  1;
        unsigned int lbus_timeout_irq_status :  1;
        unsigned int veu_pq_dbg_irq_status   :  1;
        unsigned int reserved_0              : 25;
    } reg;
} veu_int_veu_dbg_irq_int_status_t;

#endif
