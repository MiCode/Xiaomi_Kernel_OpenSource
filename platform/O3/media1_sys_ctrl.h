/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for media1_sys_ctrl
 *
 */

#ifndef __MEDIA1_SYS_CTRL_REGIF_H__
#define __MEDIA1_SYS_CTRL_REGIF_H__

#define MEDIA1_SYS_CTRL_M1_PERF_GATE_BYPASS                0x0000
#define MEDIA1_SYS_CTRL_M1_PERF_GATE_BYPASS_PERF_GATE_BYPASS_SHIFT    0
#define MEDIA1_SYS_CTRL_M1_PERF_GATE_BYPASS_PERF_GATE_BYPASS_MASK     0x00000001
#define MEDIA1_SYS_CTRL_M1_PERF_GATE_BYPASS_PERF_CUP_CLKG_BYPASS_SHIFT 1
#define MEDIA1_SYS_CTRL_M1_PERF_GATE_BYPASS_PERF_CUP_CLKG_BYPASS_MASK  0x00000002
#define MEDIA1_SYS_CTRL_VDEC_TC_CLEAR                      0x0004
#define MEDIA1_SYS_CTRL_VDEC_TC_CLEAR_VDEC_TC_CLEAR_SHIFT             0
#define MEDIA1_SYS_CTRL_VDEC_TC_CLEAR_VDEC_TC_CLEAR_MASK              0x00000001
#define MEDIA1_SYS_CTRL_M1_TCU_BIST_MUX                    0x2000
#define MEDIA1_SYS_CTRL_M1_TCU_BIST_MUX_SC_MEDIA1_AXI_MUX_SHIFT       0
#define MEDIA1_SYS_CTRL_M1_TCU_BIST_MUX_SC_MEDIA1_AXI_MUX_MASK        0x00000001
#define MEDIA1_SYS_CTRL_VERSION_REG                        0x3ffc
#define MEDIA1_SYS_CTRL_DPU_RDMA0_SID                      0x4000
#define MEDIA1_SYS_CTRL_DPU_RDMA0_SID_DPU_RDMA0_SID_SHIFT             0
#define MEDIA1_SYS_CTRL_DPU_RDMA0_SID_DPU_RDMA0_SID_MASK              0x000000ff
#define MEDIA1_SYS_CTRL_DPU_RDMA1_SID                      0x4004
#define MEDIA1_SYS_CTRL_DPU_RDMA1_SID_DPU_RDMA1_SID_SHIFT             0
#define MEDIA1_SYS_CTRL_DPU_RDMA1_SID_DPU_RDMA1_SID_MASK              0x000000ff
#define MEDIA1_SYS_CTRL_DPU_RDMA2_SID                      0x4008
#define MEDIA1_SYS_CTRL_DPU_RDMA2_SID_DPU_RDMA2_SID_SHIFT             0
#define MEDIA1_SYS_CTRL_DPU_RDMA2_SID_DPU_RDMA2_SID_MASK              0x000000ff
#define MEDIA1_SYS_CTRL_DPU_RDMA3_SID                      0x400c
#define MEDIA1_SYS_CTRL_DPU_RDMA3_SID_DPU_RDMA3_SID_SHIFT             0
#define MEDIA1_SYS_CTRL_DPU_RDMA3_SID_DPU_RDMA3_SID_MASK              0x000000ff
#define MEDIA1_SYS_CTRL_DPU_RDMA4_SID                      0x4010
#define MEDIA1_SYS_CTRL_DPU_RDMA4_SID_DPU_RDMA4_SID_SHIFT             0
#define MEDIA1_SYS_CTRL_DPU_RDMA4_SID_DPU_RDMA4_SID_MASK              0x000000ff
#define MEDIA1_SYS_CTRL_DPU_RDMA5_SID                      0x4014
#define MEDIA1_SYS_CTRL_DPU_RDMA5_SID_DPU_RDMA5_SID_SHIFT             0
#define MEDIA1_SYS_CTRL_DPU_RDMA5_SID_DPU_RDMA5_SID_MASK              0x000000ff
#define MEDIA1_SYS_CTRL_DPU_RDMA6_SID                      0x4018
#define MEDIA1_SYS_CTRL_DPU_RDMA6_SID_DPU_RDMA6_SID_SHIFT             0
#define MEDIA1_SYS_CTRL_DPU_RDMA6_SID_DPU_RDMA6_SID_MASK              0x000000ff
#define MEDIA1_SYS_CTRL_DPU_RDMA7_SID                      0x401c
#define MEDIA1_SYS_CTRL_DPU_RDMA7_SID_DPU_RDMA7_SID_SHIFT             0
#define MEDIA1_SYS_CTRL_DPU_RDMA7_SID_DPU_RDMA7_SID_MASK              0x000000ff
#define MEDIA1_SYS_CTRL_DPU_RDMA8_SID                      0x4020
#define MEDIA1_SYS_CTRL_DPU_RDMA8_SID_DPU_RDMA8_SID_SHIFT             0
#define MEDIA1_SYS_CTRL_DPU_RDMA8_SID_DPU_RDMA8_SID_MASK              0x000000ff
#define MEDIA1_SYS_CTRL_DPU_RDMA9_SID                      0x4024
#define MEDIA1_SYS_CTRL_DPU_RDMA9_SID_DPU_RDMA9_SID_SHIFT             0
#define MEDIA1_SYS_CTRL_DPU_RDMA9_SID_DPU_RDMA9_SID_MASK              0x000000ff
#define MEDIA1_SYS_CTRL_DPU_WB0_SID                        0x4028
#define MEDIA1_SYS_CTRL_DPU_WB0_SID_DPU_WB0_SID_SHIFT                 0
#define MEDIA1_SYS_CTRL_DPU_WB0_SID_DPU_WB0_SID_MASK                  0x000000ff
#define MEDIA1_SYS_CTRL_DPU_WB1_SID                        0x402c
#define MEDIA1_SYS_CTRL_DPU_WB1_SID_DPU_WB1_SID_SHIFT                 0
#define MEDIA1_SYS_CTRL_DPU_WB1_SID_DPU_WB1_SID_MASK                  0x000000ff
#define MEDIA1_SYS_CTRL_DPU_DSCW_SID                       0x4030
#define MEDIA1_SYS_CTRL_DPU_DSCW_SID_DPU_DSCW_SID_SHIFT               0
#define MEDIA1_SYS_CTRL_DPU_DSCW_SID_DPU_DSCW_SID_MASK                0x000000ff
#define MEDIA1_SYS_CTRL_DPU_DEBURNIN_W_SID                 0x4034
#define MEDIA1_SYS_CTRL_DPU_DEBURNIN_W_SID_DPU_DEBURNIN_W_SID_SHIFT   0
#define MEDIA1_SYS_CTRL_DPU_DEBURNIN_W_SID_DPU_DEBURNIN_W_SID_MASK    0x000000ff
#define MEDIA1_SYS_CTRL_DPU_DSCR_SID                       0x4038
#define MEDIA1_SYS_CTRL_DPU_DSCR_SID_DPU_DSCR_SID_SHIFT               0
#define MEDIA1_SYS_CTRL_DPU_DSCR_SID_DPU_DSCR_SID_MASK                0x000000ff
#define MEDIA1_SYS_CTRL_DPU_DEBURNIN_R_SID                 0x403c
#define MEDIA1_SYS_CTRL_DPU_DEBURNIN_R_SID_DPU_DEBURNIN_R_SID_SHIFT   0
#define MEDIA1_SYS_CTRL_DPU_DEBURNIN_R_SID_DPU_DEBURNIN_R_SID_MASK    0x000000ff
#define MEDIA1_SYS_CTRL_DPU_DEMURA_SID                     0x4040
#define MEDIA1_SYS_CTRL_DPU_DEMURA_SID_DPU_DEMURA_SID_SHIFT           0
#define MEDIA1_SYS_CTRL_DPU_DEMURA_SID_DPU_DEMURA_SID_MASK            0x000000ff
#define MEDIA1_SYS_CTRL_DPU_BYPASS_SID                     0x4044
#define MEDIA1_SYS_CTRL_DPU_BYPASS_SID_DPU_BYPASS_SID_SHIFT           0
#define MEDIA1_SYS_CTRL_DPU_BYPASS_SID_DPU_BYPASS_SID_MASK            0x000000ff
#define MEDIA1_SYS_CTRL_VEU_RDMA_SID                       0x4048
#define MEDIA1_SYS_CTRL_VEU_RDMA_SID_VEU_RDMA_SID_SHIFT               0
#define MEDIA1_SYS_CTRL_VEU_RDMA_SID_VEU_RDMA_SID_MASK                0x000000ff
#define MEDIA1_SYS_CTRL_VEU_WB_SID                         0x404c
#define MEDIA1_SYS_CTRL_VEU_WB_SID_VEU_WB_SID_SHIFT                   0
#define MEDIA1_SYS_CTRL_VEU_WB_SID_VEU_WB_SID_MASK                    0x000000ff
#define MEDIA1_SYS_CTRL_VDEC_SID0_0                        0x4050
#define MEDIA1_SYS_CTRL_VDEC_SID0_0_SC_VDEC_SID0_0_SHIFT              0
#define MEDIA1_SYS_CTRL_VDEC_SID0_0_SC_VDEC_SID0_0_MASK               0x000000ff
#define MEDIA1_SYS_CTRL_VDEC_SID0_1                        0x4054
#define MEDIA1_SYS_CTRL_VDEC_SID0_1_SC_VDEC_SID0_1_SHIFT              0
#define MEDIA1_SYS_CTRL_VDEC_SID0_1_SC_VDEC_SID0_1_MASK               0x000000ff
#define MEDIA1_SYS_CTRL_VDEC_SID0_2                        0x4058
#define MEDIA1_SYS_CTRL_VDEC_SID0_2_SC_VDEC_SID0_2_SHIFT              0
#define MEDIA1_SYS_CTRL_VDEC_SID0_2_SC_VDEC_SID0_2_MASK               0x000000ff
#define MEDIA1_SYS_CTRL_VDEC_SID0_3                        0x405c
#define MEDIA1_SYS_CTRL_VDEC_SID0_3_SC_VDEC_SID0_3_SHIFT              0
#define MEDIA1_SYS_CTRL_VDEC_SID0_3_SC_VDEC_SID0_3_MASK               0x000000ff
#define MEDIA1_SYS_CTRL_VDEC_SID1_0                        0x4060
#define MEDIA1_SYS_CTRL_VDEC_SID1_0_SC_VDEC_SID1_0_SHIFT              0
#define MEDIA1_SYS_CTRL_VDEC_SID1_0_SC_VDEC_SID1_0_MASK               0x000000ff
#define MEDIA1_SYS_CTRL_VDEC_SID1_1                        0x4064
#define MEDIA1_SYS_CTRL_VDEC_SID1_1_SC_VDEC_SID1_1_SHIFT              0
#define MEDIA1_SYS_CTRL_VDEC_SID1_1_SC_VDEC_SID1_1_MASK               0x000000ff
#define MEDIA1_SYS_CTRL_VDEC_SID1_2                        0x4068
#define MEDIA1_SYS_CTRL_VDEC_SID1_2_SC_VDEC_SID1_2_SHIFT              0
#define MEDIA1_SYS_CTRL_VDEC_SID1_2_SC_VDEC_SID1_2_MASK               0x000000ff
#define MEDIA1_SYS_CTRL_VDEC_SID1_3                        0x406c
#define MEDIA1_SYS_CTRL_VDEC_SID1_3_SC_VDEC_SID1_3_SHIFT              0
#define MEDIA1_SYS_CTRL_VDEC_SID1_3_SC_VDEC_SID1_3_MASK               0x000000ff
#define MEDIA1_SYS_CTRL_VDEC_SID2_0                        0x4070
#define MEDIA1_SYS_CTRL_VDEC_SID2_0_SC_VDEC_SID2_0_SHIFT              0
#define MEDIA1_SYS_CTRL_VDEC_SID2_0_SC_VDEC_SID2_0_MASK               0x000000ff
#define MEDIA1_SYS_CTRL_VDEC_SID2_1                        0x4074
#define MEDIA1_SYS_CTRL_VDEC_SID2_1_SC_VDEC_SID2_1_SHIFT              0
#define MEDIA1_SYS_CTRL_VDEC_SID2_1_SC_VDEC_SID2_1_MASK               0x000000ff
#define MEDIA1_SYS_CTRL_VDEC_SID2_2                        0x4078
#define MEDIA1_SYS_CTRL_VDEC_SID2_2_SC_VDEC_SID2_2_SHIFT              0
#define MEDIA1_SYS_CTRL_VDEC_SID2_2_SC_VDEC_SID2_2_MASK               0x000000ff
#define MEDIA1_SYS_CTRL_VDEC_SID2_3                        0x407c
#define MEDIA1_SYS_CTRL_VDEC_SID2_3_SC_VDEC_SID2_3_SHIFT              0
#define MEDIA1_SYS_CTRL_VDEC_SID2_3_SC_VDEC_SID2_3_MASK               0x000000ff
#define MEDIA1_SYS_CTRL_VDEC_SSID0_0                       0x8000
#define MEDIA1_SYS_CTRL_VDEC_SSID0_0_SC_VDEC_SSID0_0_SHIFT            0
#define MEDIA1_SYS_CTRL_VDEC_SSID0_0_SC_VDEC_SSID0_0_MASK             0x000000ff
#define MEDIA1_SYS_CTRL_VDEC_SSID0_1                       0x8004
#define MEDIA1_SYS_CTRL_VDEC_SSID0_1_SC_VDEC_SSID0_1_SHIFT            0
#define MEDIA1_SYS_CTRL_VDEC_SSID0_1_SC_VDEC_SSID0_1_MASK             0x000000ff
#define MEDIA1_SYS_CTRL_VDEC_SSID1_0                       0x8008
#define MEDIA1_SYS_CTRL_VDEC_SSID1_0_SC_VDEC_SSID1_0_SHIFT            0
#define MEDIA1_SYS_CTRL_VDEC_SSID1_0_SC_VDEC_SSID1_0_MASK             0x000000ff
#define MEDIA1_SYS_CTRL_VDEC_SSID1_1                       0x800c
#define MEDIA1_SYS_CTRL_VDEC_SSID1_1_SC_VDEC_SSID1_1_SHIFT            0
#define MEDIA1_SYS_CTRL_VDEC_SSID1_1_SC_VDEC_SSID1_1_MASK             0x000000ff
#define MEDIA1_SYS_CTRL_VDEC_SSID2_0                       0x8010
#define MEDIA1_SYS_CTRL_VDEC_SSID2_0_SC_VDEC_SSID2_0_SHIFT            0
#define MEDIA1_SYS_CTRL_VDEC_SSID2_0_SC_VDEC_SSID2_0_MASK             0x000000ff
#define MEDIA1_SYS_CTRL_VDEC_SSID2_1                       0x8014
#define MEDIA1_SYS_CTRL_VDEC_SSID2_1_SC_VDEC_SSID2_1_SHIFT            0
#define MEDIA1_SYS_CTRL_VDEC_SSID2_1_SC_VDEC_SSID2_1_MASK             0x000000ff
#define MEDIA1_SYS_CTRL_VDEC_SSIDV0_0                      0x8018
#define MEDIA1_SYS_CTRL_VDEC_SSIDV0_0_SC_VDEC_SSIDV0_0_SHIFT          0
#define MEDIA1_SYS_CTRL_VDEC_SSIDV0_0_SC_VDEC_SSIDV0_0_MASK           0x00000001
#define MEDIA1_SYS_CTRL_VDEC_SSIDV0_1                      0x801c
#define MEDIA1_SYS_CTRL_VDEC_SSIDV0_1_SC_VDEC_SSIDV0_1_SHIFT          0
#define MEDIA1_SYS_CTRL_VDEC_SSIDV0_1_SC_VDEC_SSIDV0_1_MASK           0x00000001
#define MEDIA1_SYS_CTRL_VDEC_SSIDV1_0                      0x8020
#define MEDIA1_SYS_CTRL_VDEC_SSIDV1_0_SC_VDEC_SSIDV1_0_SHIFT          0
#define MEDIA1_SYS_CTRL_VDEC_SSIDV1_0_SC_VDEC_SSIDV1_0_MASK           0x00000001
#define MEDIA1_SYS_CTRL_VDEC_SSIDV1_1                      0x8024
#define MEDIA1_SYS_CTRL_VDEC_SSIDV1_1_SC_VDEC_SSIDV1_1_SHIFT          0
#define MEDIA1_SYS_CTRL_VDEC_SSIDV1_1_SC_VDEC_SSIDV1_1_MASK           0x00000001
#define MEDIA1_SYS_CTRL_VDEC_SSIDV2_0                      0x8028
#define MEDIA1_SYS_CTRL_VDEC_SSIDV2_0_SC_VDEC_SSIDV2_0_SHIFT          0
#define MEDIA1_SYS_CTRL_VDEC_SSIDV2_0_SC_VDEC_SSIDV2_0_MASK           0x00000001
#define MEDIA1_SYS_CTRL_VDEC_SSIDV2_1                      0x802c
#define MEDIA1_SYS_CTRL_VDEC_SSIDV2_1_SC_VDEC_SSIDV2_1_SHIFT          0
#define MEDIA1_SYS_CTRL_VDEC_SSIDV2_1_SC_VDEC_SSIDV2_1_MASK           0x00000001

typedef union {
    unsigned int val;
    struct {
        unsigned int perf_gate_bypass     :  1;
        unsigned int perf_cup_clkg_bypass :  1;
        unsigned int reserved_0           : 30;
    } reg;
} media1_sys_ctrl_m1_perf_gate_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int vdec_tc_clear :  1;
        unsigned int reserved_0    : 31;
    } reg;
} media1_sys_ctrl_vdec_tc_clear_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_media1_axi_mux :  1;
        unsigned int reserved_0        : 31;
    } reg;
} media1_sys_ctrl_m1_tcu_bist_mux_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} media1_sys_ctrl_version_reg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_rdma0_sid :  8;
        unsigned int reserved_0    : 24;
    } reg;
} media1_sys_ctrl_dpu_rdma0_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_rdma1_sid :  8;
        unsigned int reserved_0    : 24;
    } reg;
} media1_sys_ctrl_dpu_rdma1_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_rdma2_sid :  8;
        unsigned int reserved_0    : 24;
    } reg;
} media1_sys_ctrl_dpu_rdma2_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_rdma3_sid :  8;
        unsigned int reserved_0    : 24;
    } reg;
} media1_sys_ctrl_dpu_rdma3_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_rdma4_sid :  8;
        unsigned int reserved_0    : 24;
    } reg;
} media1_sys_ctrl_dpu_rdma4_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_rdma5_sid :  8;
        unsigned int reserved_0    : 24;
    } reg;
} media1_sys_ctrl_dpu_rdma5_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_rdma6_sid :  8;
        unsigned int reserved_0    : 24;
    } reg;
} media1_sys_ctrl_dpu_rdma6_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_rdma7_sid :  8;
        unsigned int reserved_0    : 24;
    } reg;
} media1_sys_ctrl_dpu_rdma7_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_rdma8_sid :  8;
        unsigned int reserved_0    : 24;
    } reg;
} media1_sys_ctrl_dpu_rdma8_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_rdma9_sid :  8;
        unsigned int reserved_0    : 24;
    } reg;
} media1_sys_ctrl_dpu_rdma9_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_wb0_sid :  8;
        unsigned int reserved_0  : 24;
    } reg;
} media1_sys_ctrl_dpu_wb0_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_wb1_sid :  8;
        unsigned int reserved_0  : 24;
    } reg;
} media1_sys_ctrl_dpu_wb1_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dscw_sid :  8;
        unsigned int reserved_0   : 24;
    } reg;
} media1_sys_ctrl_dpu_dscw_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_deburnin_w_sid :  8;
        unsigned int reserved_0         : 24;
    } reg;
} media1_sys_ctrl_dpu_deburnin_w_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_dscr_sid :  8;
        unsigned int reserved_0   : 24;
    } reg;
} media1_sys_ctrl_dpu_dscr_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_deburnin_r_sid :  8;
        unsigned int reserved_0         : 24;
    } reg;
} media1_sys_ctrl_dpu_deburnin_r_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_demura_sid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} media1_sys_ctrl_dpu_demura_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dpu_bypass_sid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} media1_sys_ctrl_dpu_bypass_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int veu_rdma_sid :  8;
        unsigned int reserved_0   : 24;
    } reg;
} media1_sys_ctrl_veu_rdma_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int veu_wb_sid :  8;
        unsigned int reserved_0 : 24;
    } reg;
} media1_sys_ctrl_veu_wb_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_sid0_0 :  8;
        unsigned int reserved_0     : 24;
    } reg;
} media1_sys_ctrl_vdec_sid0_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_sid0_1 :  8;
        unsigned int reserved_0     : 24;
    } reg;
} media1_sys_ctrl_vdec_sid0_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_sid0_2 :  8;
        unsigned int reserved_0     : 24;
    } reg;
} media1_sys_ctrl_vdec_sid0_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_sid0_3 :  8;
        unsigned int reserved_0     : 24;
    } reg;
} media1_sys_ctrl_vdec_sid0_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_sid1_0 :  8;
        unsigned int reserved_0     : 24;
    } reg;
} media1_sys_ctrl_vdec_sid1_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_sid1_1 :  8;
        unsigned int reserved_0     : 24;
    } reg;
} media1_sys_ctrl_vdec_sid1_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_sid1_2 :  8;
        unsigned int reserved_0     : 24;
    } reg;
} media1_sys_ctrl_vdec_sid1_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_sid1_3 :  8;
        unsigned int reserved_0     : 24;
    } reg;
} media1_sys_ctrl_vdec_sid1_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_sid2_0 :  8;
        unsigned int reserved_0     : 24;
    } reg;
} media1_sys_ctrl_vdec_sid2_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_sid2_1 :  8;
        unsigned int reserved_0     : 24;
    } reg;
} media1_sys_ctrl_vdec_sid2_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_sid2_2 :  8;
        unsigned int reserved_0     : 24;
    } reg;
} media1_sys_ctrl_vdec_sid2_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_sid2_3 :  8;
        unsigned int reserved_0     : 24;
    } reg;
} media1_sys_ctrl_vdec_sid2_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_ssid0_0 :  8;
        unsigned int reserved_0      : 24;
    } reg;
} media1_sys_ctrl_vdec_ssid0_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_ssid0_1 :  8;
        unsigned int reserved_0      : 24;
    } reg;
} media1_sys_ctrl_vdec_ssid0_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_ssid1_0 :  8;
        unsigned int reserved_0      : 24;
    } reg;
} media1_sys_ctrl_vdec_ssid1_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_ssid1_1 :  8;
        unsigned int reserved_0      : 24;
    } reg;
} media1_sys_ctrl_vdec_ssid1_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_ssid2_0 :  8;
        unsigned int reserved_0      : 24;
    } reg;
} media1_sys_ctrl_vdec_ssid2_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_ssid2_1 :  8;
        unsigned int reserved_0      : 24;
    } reg;
} media1_sys_ctrl_vdec_ssid2_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_ssidv0_0 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} media1_sys_ctrl_vdec_ssidv0_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_ssidv0_1 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} media1_sys_ctrl_vdec_ssidv0_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_ssidv1_0 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} media1_sys_ctrl_vdec_ssidv1_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_ssidv1_1 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} media1_sys_ctrl_vdec_ssidv1_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_ssidv2_0 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} media1_sys_ctrl_vdec_ssidv2_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sc_vdec_ssidv2_1 :  1;
        unsigned int reserved_0       : 31;
    } reg;
} media1_sys_ctrl_vdec_ssidv2_1_t;

#endif
