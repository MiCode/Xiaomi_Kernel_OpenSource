/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for mm_tc_128
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 10MiB
 * GenerateDate : 2024-11-25 09:45:27
 * author/date  : 2024.7.29/zhangyuexi
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __MM_TC_128_REGIF_H__
#define __MM_TC_128_REGIF_H__

#define MM_TC_128_REG_DEFAULT_NS           0x0000
#define MM_TC_128_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT   0 /* reg_default_ns, W1P, 1 bit */
#define MM_TC_128_WR_DLY                   0x0004
#define MM_TC_128_WR_DLY_SRAM_WR_CYC_SHIFT              0
#define MM_TC_128_WR_DLY_SRAM_WR_CYC_MASK               0x00000007 /* sram_wr_cyc, RW, 3 bit */
#define MM_TC_128_RD_DLY                   0x0008
#define MM_TC_128_RD_DLY_SRAM_RD_CYC_SHIFT              0
#define MM_TC_128_RD_DLY_SRAM_RD_CYC_MASK               0x00000007 /* sram_rd_cyc, RW, 3 bit */
#define MM_TC_128_TRIG_ADDR                0x000c
#define MM_TC_128_TRIG_M0                  0x0010
#define MM_TC_128_TRIG_M1                  0x0014
#define MM_TC_128_TRIG_M2                  0x0018
#define MM_TC_128_TRIG_M3                  0x001c
#define MM_TC_128_TRIG_M4                  0x0020
#define MM_TC_128_TRIG_M4_MA1_SEL_SHIFT                 0
#define MM_TC_128_TRIG_M4_MA1_SEL_MASK                  0x000000ff /* ma1_sel, RW, 8 bit */
#define MM_TC_128_TRIG_M5                  0x0024
#define MM_TC_128_TRIG_M6                  0x0028
#define MM_TC_128_TRIG_M7                  0x002c
#define MM_TC_128_TRIG_M8                  0x0030
#define MM_TC_128_TRIG_GEN0                0x0034
#define MM_TC_128_TRIG_GEN0_OPX0_SHIFT                  0
#define MM_TC_128_TRIG_GEN0_OPX0_MASK                   0x00000001 /* OPx0, RW, 1 bit */
#define MM_TC_128_TRIG_GEN0_OPX1_SHIFT                  1
#define MM_TC_128_TRIG_GEN0_OPX1_MASK                   0x00000002 /* OPx1, RW, 1 bit */
#define MM_TC_128_TRIG_GEN0_OPX2_SHIFT                  2
#define MM_TC_128_TRIG_GEN0_OPX2_MASK                   0x00000004 /* OPx2, RW, 1 bit */
#define MM_TC_128_TRIG_GEN0_OPX3_SHIFT                  3
#define MM_TC_128_TRIG_GEN0_OPX3_MASK                   0x00000008 /* OPx3, RW, 1 bit */
#define MM_TC_128_TRIG_GEN1                0x0038
#define MM_TC_128_TRIG_GEN1_OPY0_SHIFT                  0
#define MM_TC_128_TRIG_GEN1_OPY0_MASK                   0x00000003 /* OPy0, RW, 2 bit */
#define MM_TC_128_TRIG_GEN1_OPY1_SHIFT                  2
#define MM_TC_128_TRIG_GEN1_OPY1_MASK                   0x0000000c /* OPy1, RW, 2 bit */
#define MM_TC_128_TRIG_GEN1_OPY2_SHIFT                  4
#define MM_TC_128_TRIG_GEN1_OPY2_MASK                   0x00000030 /* OPy2, RW, 2 bit */
#define MM_TC_128_TRIG_GEN1_OPY3_SHIFT                  6
#define MM_TC_128_TRIG_GEN1_OPY3_MASK                   0x000000c0 /* OPy3, RW, 2 bit */
#define MM_TC_128_TRIG_GEN2                0x003c
#define MM_TC_128_TRIG_GEN2_OPZ0_SHIFT                  0
#define MM_TC_128_TRIG_GEN2_OPZ0_MASK                   0x00000003 /* OPz0, RW, 2 bit */
#define MM_TC_128_TRIG_GEN2_OPZ1_SHIFT                  2
#define MM_TC_128_TRIG_GEN2_OPZ1_MASK                   0x0000000c /* OPz1, RW, 2 bit */
#define MM_TC_128_TRIG_GEN2_OPZ2_SHIFT                  4
#define MM_TC_128_TRIG_GEN2_OPZ2_MASK                   0x00000030 /* OPz2, RW, 2 bit */
#define MM_TC_128_TRIG_GEN3                0x0040
#define MM_TC_128_TRIG_GEN4                0x0044
#define MM_TC_128_TRIG_GEN5                0x0048
#define MM_TC_128_TRIG_GEN6                0x004c
#define MM_TC_128_TRIG_GEN7                0x0050
#define MM_TC_128_TRIG_GEN8                0x0054
#define MM_TC_128_TRIG_GEN9                0x0058
#define MM_TC_128_TRIG_GENA                0x005c
#define MM_TC_128_TRIG_GENB                0x0060
#define MM_TC_128_TRIG_GENB_REL_CNT_SHIFT               0
#define MM_TC_128_TRIG_GENB_REL_CNT_MASK                0x0000ffff /* rel_cnt, RW, 16 bit */
#define MM_TC_128_CAP_M0                   0x0064
#define MM_TC_128_CAP_M0_MA2_MASK_SHIFT                 0
#define MM_TC_128_CAP_M0_MA2_MASK_MASK                  0x0000000f /* ma2_mask, RW, 4 bit */
#define MM_TC_128_CAP_M1                   0x0068
#define MM_TC_128_CAP_M2                   0x006c
#define MM_TC_128_CAP_M3                   0x0070
#define MM_TC_128_CAP_M4                   0x0074
#define MM_TC_128_CAP_M5                   0x0078
#define MM_TC_128_CAP_M6                   0x007c
#define MM_TC_128_CAP_M7                   0x0080
#define MM_TC_128_CAP_M8                   0x0084
#define MM_TC_128_CAP_M9                   0x0088
#define MM_TC_128_CAP_M9_OPN0_SHIFT                     0
#define MM_TC_128_CAP_M9_OPN0_MASK                      0x00000001 /* OPn0, RW, 1 bit */
#define MM_TC_128_CAP_M9_OPN1_SHIFT                     1
#define MM_TC_128_CAP_M9_OPN1_MASK                      0x00000002 /* OPn1, RW, 1 bit */
#define MM_TC_128_CAP_M9_OPN2_SHIFT                     2
#define MM_TC_128_CAP_M9_OPN2_MASK                      0x00000004 /* OPn2, RW, 1 bit */
#define MM_TC_128_CAP_MA                   0x008c
#define MM_TC_128_CAP_MA_CAP_EN_BYP_SHIFT               0
#define MM_TC_128_CAP_MA_CAP_EN_BYP_MASK                0x00000001 /* cap_en_byp, RW, 1 bit */
#define MM_TC_128_CAP0                     0x0090
#define MM_TC_128_CAP0_WBS_SIZE_SHIFT                   0
#define MM_TC_128_CAP0_WBS_SIZE_MASK                    0x00000003 /* wbs_size, RW, 2 bit */
#define MM_TC_128_CAP1                     0x0094
#define MM_TC_128_CAP1_WBS_BYP_SHIFT                    0
#define MM_TC_128_CAP1_WBS_BYP_MASK                     0x00000001 /* wbs_byp, RW, 1 bit */
#define MM_TC_128_CAP2                     0x0098
#define MM_TC_128_CAP3                     0x009c
#define MM_TC_128_TIMG0                    0x00a0
#define MM_TC_128_TIMG1                    0x00a4
#define MM_TC_128_M_RFIFO                  0x00a8
#define MM_TC_128_M_RDATA1                 0x00ac
#define MM_TC_128_M_RDATA2                 0x00b0
#define MM_TC_128_M_RDATA2_FIFO_RDATA2_SHIFT            0
#define MM_TC_128_M_RDATA2_FIFO_RDATA2_MASK             0x0000000f /* fifo_rdata2, RO, 4 bit */
#define MM_TC_128_INTR_INT_RAW             0x00b4
#define MM_TC_128_INTR_INT_RAW_INT_INFO0_RAW_SHIFT      0 /* int_info0_raw, W1C, 1 bit */
#define MM_TC_128_INTR_INT_RAW_INT_INFO1_RAW_SHIFT      1 /* int_info1_raw, W1C, 1 bit */
#define MM_TC_128_INTR_INT_RAW_INT_INFO2_RAW_SHIFT      2 /* int_info2_raw, W1C, 1 bit */
#define MM_TC_128_INTR_INT_RAW_INT_INFO3_RAW_SHIFT      3 /* int_info3_raw, W1C, 1 bit */
#define MM_TC_128_INTR_INT_RAW_INT_INFO4_RAW_SHIFT      4 /* int_info4_raw, W1C, 1 bit */
#define MM_TC_128_INTR_INT_RAW_INT_INFO5_RAW_SHIFT      5 /* int_info5_raw, W1C, 1 bit */
#define MM_TC_128_INTR_INT_RAW_INT_INFO6_RAW_SHIFT      6 /* int_info6_raw, W1C, 1 bit */
#define MM_TC_128_INTR_INT_RAW_INT_INFO7_RAW_SHIFT      7 /* int_info7_raw, W1C, 1 bit */
#define MM_TC_128_INTR_INT_FORCE           0x00b8
#define MM_TC_128_INTR_INT_FORCE_INT_INFO0_RAW_SHIFT    0 /* int_info0_raw, W1S, 1 bit */
#define MM_TC_128_INTR_INT_FORCE_INT_INFO1_RAW_SHIFT    1 /* int_info1_raw, W1S, 1 bit */
#define MM_TC_128_INTR_INT_FORCE_INT_INFO2_RAW_SHIFT    2 /* int_info2_raw, W1S, 1 bit */
#define MM_TC_128_INTR_INT_FORCE_INT_INFO3_RAW_SHIFT    3 /* int_info3_raw, W1S, 1 bit */
#define MM_TC_128_INTR_INT_FORCE_INT_INFO4_RAW_SHIFT    4 /* int_info4_raw, W1S, 1 bit */
#define MM_TC_128_INTR_INT_FORCE_INT_INFO5_RAW_SHIFT    5 /* int_info5_raw, W1S, 1 bit */
#define MM_TC_128_INTR_INT_FORCE_INT_INFO6_RAW_SHIFT    6 /* int_info6_raw, W1S, 1 bit */
#define MM_TC_128_INTR_INT_FORCE_INT_INFO7_RAW_SHIFT    7 /* int_info7_raw, W1S, 1 bit */
#define MM_TC_128_INTR_INT_MASK            0x00bc
#define MM_TC_128_INTR_INT_MASK_INT_INFO0_MASK_SHIFT    0
#define MM_TC_128_INTR_INT_MASK_INT_INFO0_MASK_MASK     0x00000001 /* int_info0_mask, RW, 1 bit */
#define MM_TC_128_INTR_INT_MASK_INT_INFO1_MASK_SHIFT    1
#define MM_TC_128_INTR_INT_MASK_INT_INFO1_MASK_MASK     0x00000002 /* int_info1_mask, RW, 1 bit */
#define MM_TC_128_INTR_INT_MASK_INT_INFO2_MASK_SHIFT    2
#define MM_TC_128_INTR_INT_MASK_INT_INFO2_MASK_MASK     0x00000004 /* int_info2_mask, RW, 1 bit */
#define MM_TC_128_INTR_INT_MASK_INT_INFO3_MASK_SHIFT    3
#define MM_TC_128_INTR_INT_MASK_INT_INFO3_MASK_MASK     0x00000008 /* int_info3_mask, RW, 1 bit */
#define MM_TC_128_INTR_INT_MASK_INT_INFO4_MASK_SHIFT    4
#define MM_TC_128_INTR_INT_MASK_INT_INFO4_MASK_MASK     0x00000010 /* int_info4_mask, RW, 1 bit */
#define MM_TC_128_INTR_INT_MASK_INT_INFO5_MASK_SHIFT    5
#define MM_TC_128_INTR_INT_MASK_INT_INFO5_MASK_MASK     0x00000020 /* int_info5_mask, RW, 1 bit */
#define MM_TC_128_INTR_INT_MASK_INT_INFO6_MASK_SHIFT    6
#define MM_TC_128_INTR_INT_MASK_INT_INFO6_MASK_MASK     0x00000040 /* int_info6_mask, RW, 1 bit */
#define MM_TC_128_INTR_INT_MASK_INT_INFO7_MASK_SHIFT    7
#define MM_TC_128_INTR_INT_MASK_INT_INFO7_MASK_MASK     0x00000080 /* int_info7_mask, RW, 1 bit */
#define MM_TC_128_INTR_INT_STATUS          0x00c0
#define MM_TC_128_INTR_INT_STATUS_INT_INFO0_STATUS_SHIFT 0
#define MM_TC_128_INTR_INT_STATUS_INT_INFO0_STATUS_MASK  0x00000001 /* int_info0_status, RO, 1 bit */
#define MM_TC_128_INTR_INT_STATUS_INT_INFO1_STATUS_SHIFT 1
#define MM_TC_128_INTR_INT_STATUS_INT_INFO1_STATUS_MASK  0x00000002 /* int_info1_status, RO, 1 bit */
#define MM_TC_128_INTR_INT_STATUS_INT_INFO2_STATUS_SHIFT 2
#define MM_TC_128_INTR_INT_STATUS_INT_INFO2_STATUS_MASK  0x00000004 /* int_info2_status, RO, 1 bit */
#define MM_TC_128_INTR_INT_STATUS_INT_INFO3_STATUS_SHIFT 3
#define MM_TC_128_INTR_INT_STATUS_INT_INFO3_STATUS_MASK  0x00000008 /* int_info3_status, RO, 1 bit */
#define MM_TC_128_INTR_INT_STATUS_INT_INFO4_STATUS_SHIFT 4
#define MM_TC_128_INTR_INT_STATUS_INT_INFO4_STATUS_MASK  0x00000010 /* int_info4_status, RO, 1 bit */
#define MM_TC_128_INTR_INT_STATUS_INT_INFO5_STATUS_SHIFT 5
#define MM_TC_128_INTR_INT_STATUS_INT_INFO5_STATUS_MASK  0x00000020 /* int_info5_status, RO, 1 bit */
#define MM_TC_128_INTR_INT_STATUS_INT_INFO6_STATUS_SHIFT 6
#define MM_TC_128_INTR_INT_STATUS_INT_INFO6_STATUS_MASK  0x00000040 /* int_info6_status, RO, 1 bit */
#define MM_TC_128_INTR_INT_STATUS_INT_INFO7_STATUS_SHIFT 7
#define MM_TC_128_INTR_INT_STATUS_INT_INFO7_STATUS_MASK  0x00000080 /* int_info7_status, RO, 1 bit */
#define MM_TC_128_TC_EN                    0x00c4
#define MM_TC_128_TC_EN_TC_EN_SHIFT                     0 /* tc_en, W1P, 1 bit */
#define MM_TC_128_RAM_ADDR                 0x00c8
#define MM_TC_128_RAM_ADDR_RAM_LAST_ADDR_SHIFT          0
#define MM_TC_128_RAM_ADDR_RAM_LAST_ADDR_MASK           0x0000ffff /* ram_last_addr, RO, 16 bit */



/**
  * @union       mm_tc_128_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, Write 1 clr all NS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} mm_tc_128_reg_default_ns_t;
/**
  * @union       mm_tc_128_wr_dly_t
  * @address     0x0004
  * @brief       sram write delay
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sram_wr_cyc :  3; /* RW, reset: 0x0, sram write delay */
        unsigned int reserved_0  : 29; /* NA, reserved */
    } reg;
} mm_tc_128_wr_dly_t;
/**
  * @union       mm_tc_128_rd_dly_t
  * @address     0x0008
  * @brief       sram read delay
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sram_rd_cyc :  3; /* RW, reset: 0x0, sram read delay */
        unsigned int reserved_0  : 29; /* NA, reserved */
    } reg;
} mm_tc_128_rd_dly_t;
/**
  * @union       mm_tc_128_trig_addr_t
  * @address     0x000c
  * @brief       trig addr
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int trig_addr  : 32; /* RO, reset: 0x00000000, add ram_addr when trigger */
    } reg;
} mm_tc_128_trig_addr_t;
/**
  * @union       mm_tc_128_trig_m0_t
  * @address     0x0010
  * @brief       matrix1 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ma1_mask0  : 32; /* RW, reset: 0x00000000, ma1_mask:  1:mask,0:nop */
    } reg;
} mm_tc_128_trig_m0_t;
/**
  * @union       mm_tc_128_trig_m1_t
  * @address     0x0014
  * @brief       matrix1 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ma1_mask1  : 32; /* RW, reset: 0x00000000, ma1_mask:  1:mask,0:nop */
    } reg;
} mm_tc_128_trig_m1_t;
/**
  * @union       mm_tc_128_trig_m2_t
  * @address     0x0018
  * @brief       marix1 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ma1_mask2  : 32; /* RW, reset: 0x00000000, ma1_mask:  1:mask,0:nop */
    } reg;
} mm_tc_128_trig_m2_t;
/**
  * @union       mm_tc_128_trig_m3_t
  * @address     0x001c
  * @brief       marix1 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ma1_mask3  : 32; /* RW, reset: 0x00000000, ma1_mask:  1:mask,0:nop */
    } reg;
} mm_tc_128_trig_m3_t;
/**
  * @union       mm_tc_128_trig_m4_t
  * @address     0x0020
  * @brief       matrix1 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ma1_sel    :  8; /* RW, reset: 0xe4, selet 32bit group signal */
        unsigned int reserved_0 : 24; /* NA, reserved */
    } reg;
} mm_tc_128_trig_m4_t;
/**
  * @union       mm_tc_128_trig_m5_t
  * @address     0x0024
  * @brief       marix1 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int opm0       : 32; /* RW, reset: 0x00000000, OPm:  1:not,0:nop */
    } reg;
} mm_tc_128_trig_m5_t;
/**
  * @union       mm_tc_128_trig_m6_t
  * @address     0x0028
  * @brief       marix1 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int opm1       : 32; /* RW, reset: 0x00000000, OPm:  1:not,0:nop */
    } reg;
} mm_tc_128_trig_m6_t;
/**
  * @union       mm_tc_128_trig_m7_t
  * @address     0x002c
  * @brief       marix1 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int opm2       : 32; /* RW, reset: 0x00000000, OPm:  1:not,0:nop */
    } reg;
} mm_tc_128_trig_m7_t;
/**
  * @union       mm_tc_128_trig_m8_t
  * @address     0x0030
  * @brief       marix1 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int opm3       : 32; /* RW, reset: 0x00000000, OPm:  1:not,0:nop */
    } reg;
} mm_tc_128_trig_m8_t;
/**
  * @union       mm_tc_128_trig_gen0_t
  * @address     0x0034
  * @brief       trigger gen reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int opx0       :  1; /* RW, reset: 0x0, Opx: 0:NOP 1:not */
        unsigned int opx1       :  1; /* RW, reset: 0x0, Opx: 0:NOP 1:not */
        unsigned int opx2       :  1; /* RW, reset: 0x0, Opx: 0:NOP 1:not */
        unsigned int opx3       :  1; /* RW, reset: 0x0, Opx: 0:NOP 1:not */
        unsigned int reserved_0 : 28; /* NA, reserved */
    } reg;
} mm_tc_128_trig_gen0_t;
/**
  * @union       mm_tc_128_trig_gen1_t
  * @address     0x0038
  * @brief       trigger gen reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int opy0       :  2; /* RW, reset: 0x0, Opy:00: ==, 01:single edge,10:both edge */
        unsigned int opy1       :  2; /* RW, reset: 0x0, Opy:00: ==, 01:single edge,10:both edge */
        unsigned int opy2       :  2; /* RW, reset: 0x0, Opy:00: ==, 01:single edge,10:both edge */
        unsigned int opy3       :  2; /* RW, reset: 0x0, Opy:00: ==, 01:single edge,10:both edge */
        unsigned int reserved_0 : 24; /* NA, reserved */
    } reg;
} mm_tc_128_trig_gen1_t;
/**
  * @union       mm_tc_128_trig_gen2_t
  * @address     0x003c
  * @brief       trigger gen reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int opz0       :  2; /* RW, reset: 0x0, Opz: 00: |, 01: &,10:^ */
        unsigned int opz1       :  2; /* RW, reset: 0x0, Opz: 00: |, 01: &,10:^ */
        unsigned int opz2       :  2; /* RW, reset: 0x0, Opz: 00: |, 01: &,10:^ ,11:force */
        unsigned int reserved_0 : 26; /* NA, reserved */
    } reg;
} mm_tc_128_trig_gen2_t;
/**
  * @union       mm_tc_128_trig_gen3_t
  * @address     0x0040
  * @brief       trigger gen reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int op_data0   : 32; /* RW, reset: 0x00000000, curr_data */
    } reg;
} mm_tc_128_trig_gen3_t;
/**
  * @union       mm_tc_128_trig_gen4_t
  * @address     0x0044
  * @brief       trigger gen reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int op_data1   : 32; /* RW, reset: 0x00000000, curr_data */
    } reg;
} mm_tc_128_trig_gen4_t;
/**
  * @union       mm_tc_128_trig_gen5_t
  * @address     0x0048
  * @brief       trigger gen reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int op_data2   : 32; /* RW, reset: 0x00000000, curr_data */
    } reg;
} mm_tc_128_trig_gen5_t;
/**
  * @union       mm_tc_128_trig_gen6_t
  * @address     0x004c
  * @brief       trigger gen reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int op_data3   : 32; /* RW, reset: 0x00000000, curr_data */
    } reg;
} mm_tc_128_trig_gen6_t;
/**
  * @union       mm_tc_128_trig_gen7_t
  * @address     0x0050
  * @brief       trigger gen reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int op_pre_data0 : 32; /* RW, reset: 0x00000000, pre_data */
    } reg;
} mm_tc_128_trig_gen7_t;
/**
  * @union       mm_tc_128_trig_gen8_t
  * @address     0x0054
  * @brief       trigger gen reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int op_pre_data1 : 32; /* RW, reset: 0x00000000, pre_data */
    } reg;
} mm_tc_128_trig_gen8_t;
/**
  * @union       mm_tc_128_trig_gen9_t
  * @address     0x0058
  * @brief       trigger gen reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int op_pre_data2 : 32; /* RW, reset: 0x00000000, pre_data */
    } reg;
} mm_tc_128_trig_gen9_t;
/**
  * @union       mm_tc_128_trig_gena_t
  * @address     0x005c
  * @brief       trigger gen reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int op_pre_data3 : 32; /* RW, reset: 0x00000000, pre_data */
    } reg;
} mm_tc_128_trig_gena_t;
/**
  * @union       mm_tc_128_trig_genb_t
  * @address     0x0060
  * @brief       trigger gen reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rel_cnt    : 16; /* RW, reset: 0x0010, trigger level cnt */
        unsigned int reserved_0 : 16; /* NA, reserved */
    } reg;
} mm_tc_128_trig_genb_t;
/**
  * @union       mm_tc_128_cap_m0_t
  * @address     0x0064
  * @brief       matrix2 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ma2_mask   :  4; /* RW, reset: 0x3, ma2_mask:  1:mask,0:nop */
        unsigned int reserved_0 : 28; /* NA, reserved */
    } reg;
} mm_tc_128_cap_m0_t;
/**
  * @union       mm_tc_128_cap_m1_t
  * @address     0x0068
  * @brief       matrix2 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ma2_en_mask0 : 32; /* RW, reset: 0xffffffff, ma2_en_mask:  1:mask,0:nop */
    } reg;
} mm_tc_128_cap_m1_t;
/**
  * @union       mm_tc_128_cap_m2_t
  * @address     0x006c
  * @brief       matrix2 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ma2_en_mask1 : 32; /* RW, reset: 0xffffffff, ma2_en_mask:  1:mask,0:nop */
    } reg;
} mm_tc_128_cap_m2_t;
/**
  * @union       mm_tc_128_cap_m3_t
  * @address     0x0070
  * @brief       matrix2 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ma2_en_mask2 : 32; /* RW, reset: 0xffffffff, ma2_en_mask:  1:mask,0:nop */
    } reg;
} mm_tc_128_cap_m3_t;
/**
  * @union       mm_tc_128_cap_m4_t
  * @address     0x0074
  * @brief       matrix2 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ma2_en_mask3 : 32; /* RW, reset: 0xffffffff, ma2_en_mask:  1:mask,0:nop */
    } reg;
} mm_tc_128_cap_m4_t;
/**
  * @union       mm_tc_128_cap_m5_t
  * @address     0x0078
  * @brief       matrix2 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ma2_en_not0 : 32; /* RW, reset: 0xffffffff, ma2_en_not: 1:not,0:NOP */
    } reg;
} mm_tc_128_cap_m5_t;
/**
  * @union       mm_tc_128_cap_m6_t
  * @address     0x007c
  * @brief       matrix2 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ma2_en_not1 : 32; /* RW, reset: 0xffffffff, ma2_en_not: 1:not,0:NOP */
    } reg;
} mm_tc_128_cap_m6_t;
/**
  * @union       mm_tc_128_cap_m7_t
  * @address     0x0080
  * @brief       matrix2 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ma2_en_not2 : 32; /* RW, reset: 0xffffffff, ma2_en_not: 1:not,0:NOP */
    } reg;
} mm_tc_128_cap_m7_t;
/**
  * @union       mm_tc_128_cap_m8_t
  * @address     0x0084
  * @brief       matrix2 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ma2_en_not3 : 32; /* RW, reset: 0xffffffff, ma2_en_not: 1:not,0:NOP */
    } reg;
} mm_tc_128_cap_m8_t;
/**
  * @union       mm_tc_128_cap_m9_t
  * @address     0x0088
  * @brief       matrix2 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int opn0       :  1; /* RW, reset: 0x0, Opn */
        unsigned int opn1       :  1; /* RW, reset: 0x0, Opn */
        unsigned int opn2       :  1; /* RW, reset: 0x0, Opn */
        unsigned int reserved_0 : 29; /* NA, reserved */
    } reg;
} mm_tc_128_cap_m9_t;
/**
  * @union       mm_tc_128_cap_ma_t
  * @address     0x008c
  * @brief       matrix2 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int cap_en_byp :  1; /* RW, reset: 0x0, cap_en_byp: 1:en byp,0:en */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} mm_tc_128_cap_ma_t;
/**
  * @union       mm_tc_128_cap0_t
  * @address     0x0090
  * @brief       capture engine reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wbs_size   :  2; /* RW, reset: 0x0, wbs size: 00:16,01:32,10:64 */
        unsigned int reserved_0 : 30; /* NA, reserved */
    } reg;
} mm_tc_128_cap0_t;
/**
  * @union       mm_tc_128_cap1_t
  * @address     0x0094
  * @brief       capture engine reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wbs_byp    :  1; /* RW, reset: 0x0, wbs byp: 1:non compress, 0:compress */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} mm_tc_128_cap1_t;
/**
  * @union       mm_tc_128_cap2_t
  * @address     0x0098
  * @brief       capture engine reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_timeout0 : 32; /* RW, reset: 0xffffffff, timeout */
    } reg;
} mm_tc_128_cap2_t;
/**
  * @union       mm_tc_128_cap3_t
  * @address     0x009c
  * @brief       capture engine reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_timeout1 : 32; /* RW, reset: 0xffffffff, timeout */
    } reg;
} mm_tc_128_cap3_t;
/**
  * @union       mm_tc_128_timg0_t
  * @address     0x00a0
  * @brief       timestamp
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_timestamp0 : 32; /* RO, reset: 0x00000000, timestamp when trigger */
    } reg;
} mm_tc_128_timg0_t;
/**
  * @union       mm_tc_128_timg1_t
  * @address     0x00a4
  * @brief       timestamp
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_timestamp1 : 32; /* RO, reset: 0x00000000, timestamp when trigger */
    } reg;
} mm_tc_128_timg1_t;
/**
  * @union       mm_tc_128_m_rfifo_t
  * @address     0x00a8
  * @brief       read fifo
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int fifo_rdata0 : 32; /* RO, reset: 0x00000000, read data[31:0] */
    } reg;
} mm_tc_128_m_rfifo_t;
/**
  * @union       mm_tc_128_m_rdata1_t
  * @address     0x00ac
  * @brief       read fifo
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int fifo_rdata1 : 32; /* RO, reset: 0x00000000, read data[63:32] */
    } reg;
} mm_tc_128_m_rdata1_t;
/**
  * @union       mm_tc_128_m_rdata2_t
  * @address     0x00b0
  * @brief       read fifo
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int fifo_rdata2 :  4; /* RO, reset: 0x0, read data[67:64] */
        unsigned int reserved_0  : 28; /* NA, reserved */
    } reg;
} mm_tc_128_m_rdata2_t;
/**
  * @union       mm_tc_128_intr_int_raw_t
  * @address     0x00b4
  * @brief       Intr status_int reset value is intr mask value RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int int_info0_raw :  1; /* W1C, reset: 0x0, Trigger=1 raw, default 0 */
        unsigned int int_info1_raw :  1; /* W1C, reset: 0x0, sram_full raw, default 0 */
        unsigned int int_info2_raw :  1; /* W1C, reset: 0x0, ma2_mask err raw, default 0 */
        unsigned int int_info3_raw :  1; /* W1C, reset: 0x0, fifo err raw, default 0 */
        unsigned int int_info4_raw :  1; /* W1C, reset: 0x0, Read sram when empty raw, default 0 */
        unsigned int int_info5_raw :  1; /* W1C, reset: 0x0, sram overwrite raw, default 0 */
        unsigned int int_info6_raw :  1; /* W1C, reset: 0x0, timeout raw, default 0 */
        unsigned int int_info7_raw :  1; /* W1C, reset: 0x0, apb err raw, default 0 */
        unsigned int reserved_0    : 24; /* NA, reserved */
    } reg;
} mm_tc_128_intr_int_raw_t;
/**
  * @union       mm_tc_128_intr_int_force_t
  * @address     0x00b8
  * @brief       Intr status_int reset value is intr mask value RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int int_info0_raw :  1; /* W1S, reset: 0x0, Trigger=1 force, write 1 set, debug use */
        unsigned int int_info1_raw :  1; /* W1S, reset: 0x0, sram_full force, write 1 set, debug use */
        unsigned int int_info2_raw :  1; /* W1S, reset: 0x0, ma2_mask err force, write 1 set, debug use */
        unsigned int int_info3_raw :  1; /* W1S, reset: 0x0, fifo err force, write 1 set, debug use */
        unsigned int int_info4_raw :  1; /* W1S, reset: 0x0, Read sram when empty force, write 1 set, debug use */
        unsigned int int_info5_raw :  1; /* W1S, reset: 0x0, sram overwrite force, write 1 set, debug use */
        unsigned int int_info6_raw :  1; /* W1S, reset: 0x0, timeout force, write 1 set, debug use */
        unsigned int int_info7_raw :  1; /* W1S, reset: 0x0, apb err force, write 1 set, debug use */
        unsigned int reserved_0    : 24; /* NA, reserved */
    } reg;
} mm_tc_128_intr_int_force_t;
/**
  * @union       mm_tc_128_intr_int_mask_t
  * @address     0x00bc
  * @brief       Intr status_int reset value is intr mask value RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int int_info0_mask :  1; /* RW, reset: 0x0, Trigger=1 mask, default 1, int off */
        unsigned int int_info1_mask :  1; /* RW, reset: 0x0, sram_full mask, default 1, int off */
        unsigned int int_info2_mask :  1; /* RW, reset: 0x0, ma2_mask err mask, default 1, int off */
        unsigned int int_info3_mask :  1; /* RW, reset: 0x0, fifo err mask, default 1, int off */
        unsigned int int_info4_mask :  1; /* RW, reset: 0x0, Read sram when empty mask, default 1, int off */
        unsigned int int_info5_mask :  1; /* RW, reset: 0x0, sram overwrite mask, default 1, int off */
        unsigned int int_info6_mask :  1; /* RW, reset: 0x0, timeout mask, default 1, int off */
        unsigned int int_info7_mask :  1; /* RW, reset: 0x0, apb err mask, default 1, int off */
        unsigned int reserved_0     : 24; /* NA, reserved */
    } reg;
} mm_tc_128_intr_int_mask_t;
/**
  * @union       mm_tc_128_intr_int_status_t
  * @address     0x00c0
  * @brief       Intr status_int reset value is intr mask value RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int int_info0_status :  1; /* RO, reset: 0x0, Trigger=1 stauts default 0 */
        unsigned int int_info1_status :  1; /* RO, reset: 0x0, sram_full stauts default 0 */
        unsigned int int_info2_status :  1; /* RO, reset: 0x0, ma2_mask err stauts default 0 */
        unsigned int int_info3_status :  1; /* RO, reset: 0x0, fifo err stauts default 0 */
        unsigned int int_info4_status :  1; /* RO, reset: 0x0, Read sram when empty stauts default 0 */
        unsigned int int_info5_status :  1; /* RO, reset: 0x0, sram overwrite stauts default 0 */
        unsigned int int_info6_status :  1; /* RO, reset: 0x0, timeout stauts default 0 */
        unsigned int int_info7_status :  1; /* RO, reset: 0x0, apb err stauts default 0 */
        unsigned int reserved_0       : 24; /* NA, reserved */
    } reg;
} mm_tc_128_intr_int_status_t;
/**
  * @union       mm_tc_128_tc_en_t
  * @address     0x00c4
  * @brief       mm_tc enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tc_en      :  1; /* W1P, reset: 0x0, tc enable */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} mm_tc_128_tc_en_t;
/**
  * @union       mm_tc_128_ram_addr_t
  * @address     0x00c8
  * @brief       ram addr
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int ram_last_addr : 16; /* RO, reset: 0x0000, ram last addr */
        unsigned int reserved_0    : 16; /* NA, reserved */
    } reg;
} mm_tc_128_ram_addr_t;


#endif /* __MM_TC_128_REGIF_H__ */
