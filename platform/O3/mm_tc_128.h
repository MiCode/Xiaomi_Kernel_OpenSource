/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for mm_tc_128
 *
 */

#ifndef __MM_TC_128_REGIF_H__
#define __MM_TC_128_REGIF_H__

#define MM_TC_128_REG_DEFAULT_NS           0x0000
#define MM_TC_128_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT   0
#define MM_TC_128_WR_DLY                   0x0004
#define MM_TC_128_WR_DLY_SRAM_WR_CYC_SHIFT              0
#define MM_TC_128_WR_DLY_SRAM_WR_CYC_MASK               0x00000007
#define MM_TC_128_RD_DLY                   0x0008
#define MM_TC_128_RD_DLY_SRAM_RD_CYC_SHIFT              0
#define MM_TC_128_RD_DLY_SRAM_RD_CYC_MASK               0x00000007
#define MM_TC_128_TRIG_ADDR                0x000c
#define MM_TC_128_TRIG_M0                  0x0010
#define MM_TC_128_TRIG_M1                  0x0014
#define MM_TC_128_TRIG_M2                  0x0018
#define MM_TC_128_TRIG_M3                  0x001c
#define MM_TC_128_TRIG_M4                  0x0020
#define MM_TC_128_TRIG_M4_MA1_SEL_SHIFT                 0
#define MM_TC_128_TRIG_M4_MA1_SEL_MASK                  0x000000ff
#define MM_TC_128_TRIG_M5                  0x0024
#define MM_TC_128_TRIG_M6                  0x0028
#define MM_TC_128_TRIG_M7                  0x002c
#define MM_TC_128_TRIG_M8                  0x0030
#define MM_TC_128_TRIG_GEN0                0x0034
#define MM_TC_128_TRIG_GEN0_OPX0_SHIFT                  0
#define MM_TC_128_TRIG_GEN0_OPX0_MASK                   0x00000001
#define MM_TC_128_TRIG_GEN0_OPX1_SHIFT                  1
#define MM_TC_128_TRIG_GEN0_OPX1_MASK                   0x00000002
#define MM_TC_128_TRIG_GEN0_OPX2_SHIFT                  2
#define MM_TC_128_TRIG_GEN0_OPX2_MASK                   0x00000004
#define MM_TC_128_TRIG_GEN0_OPX3_SHIFT                  3
#define MM_TC_128_TRIG_GEN0_OPX3_MASK                   0x00000008
#define MM_TC_128_TRIG_GEN1                0x0038
#define MM_TC_128_TRIG_GEN1_OPY0_SHIFT                  0
#define MM_TC_128_TRIG_GEN1_OPY0_MASK                   0x00000003
#define MM_TC_128_TRIG_GEN1_OPY1_SHIFT                  2
#define MM_TC_128_TRIG_GEN1_OPY1_MASK                   0x0000000c
#define MM_TC_128_TRIG_GEN1_OPY2_SHIFT                  4
#define MM_TC_128_TRIG_GEN1_OPY2_MASK                   0x00000030
#define MM_TC_128_TRIG_GEN1_OPY3_SHIFT                  6
#define MM_TC_128_TRIG_GEN1_OPY3_MASK                   0x000000c0
#define MM_TC_128_TRIG_GEN2                0x003c
#define MM_TC_128_TRIG_GEN2_OPZ0_SHIFT                  0
#define MM_TC_128_TRIG_GEN2_OPZ0_MASK                   0x00000003
#define MM_TC_128_TRIG_GEN2_OPZ1_SHIFT                  2
#define MM_TC_128_TRIG_GEN2_OPZ1_MASK                   0x0000000c
#define MM_TC_128_TRIG_GEN2_OPZ2_SHIFT                  4
#define MM_TC_128_TRIG_GEN2_OPZ2_MASK                   0x00000030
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
#define MM_TC_128_TRIG_GENB_REL_CNT_MASK                0x0000ffff
#define MM_TC_128_CAP_M0                   0x0064
#define MM_TC_128_CAP_M0_MA2_MASK_SHIFT                 0
#define MM_TC_128_CAP_M0_MA2_MASK_MASK                  0x0000000f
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
#define MM_TC_128_CAP_M9_OPN0_MASK                      0x00000001
#define MM_TC_128_CAP_M9_OPN1_SHIFT                     1
#define MM_TC_128_CAP_M9_OPN1_MASK                      0x00000002
#define MM_TC_128_CAP_M9_OPN2_SHIFT                     2
#define MM_TC_128_CAP_M9_OPN2_MASK                      0x00000004
#define MM_TC_128_CAP_MA                   0x008c
#define MM_TC_128_CAP_MA_CAP_EN_BYP_SHIFT               0
#define MM_TC_128_CAP_MA_CAP_EN_BYP_MASK                0x00000001
#define MM_TC_128_CAP0                     0x0090
#define MM_TC_128_CAP0_WBS_SIZE_SHIFT                   0
#define MM_TC_128_CAP0_WBS_SIZE_MASK                    0x00000003
#define MM_TC_128_CAP1                     0x0094
#define MM_TC_128_CAP1_WBS_BYP_SHIFT                    0
#define MM_TC_128_CAP1_WBS_BYP_MASK                     0x00000001
#define MM_TC_128_CAP2                     0x0098
#define MM_TC_128_CAP3                     0x009c
#define MM_TC_128_TIMG0                    0x00a0
#define MM_TC_128_TIMG1                    0x00a4
#define MM_TC_128_M_RFIFO                  0x00a8
#define MM_TC_128_M_RDATA1                 0x00ac
#define MM_TC_128_M_RDATA2                 0x00b0
#define MM_TC_128_M_RDATA2_FIFO_RDATA2_SHIFT            0
#define MM_TC_128_M_RDATA2_FIFO_RDATA2_MASK             0x0000000f
#define MM_TC_128_INTR_INT_RAW             0x00b4
#define MM_TC_128_INTR_INT_RAW_INT_INFO0_RAW_SHIFT      0
#define MM_TC_128_INTR_INT_RAW_INT_INFO1_RAW_SHIFT      1
#define MM_TC_128_INTR_INT_RAW_INT_INFO2_RAW_SHIFT      2
#define MM_TC_128_INTR_INT_RAW_INT_INFO3_RAW_SHIFT      3
#define MM_TC_128_INTR_INT_RAW_INT_INFO4_RAW_SHIFT      4
#define MM_TC_128_INTR_INT_RAW_INT_INFO5_RAW_SHIFT      5
#define MM_TC_128_INTR_INT_RAW_INT_INFO6_RAW_SHIFT      6
#define MM_TC_128_INTR_INT_RAW_INT_INFO7_RAW_SHIFT      7
#define MM_TC_128_INTR_INT_FORCE           0x00b8
#define MM_TC_128_INTR_INT_FORCE_INT_INFO0_RAW_SHIFT    0
#define MM_TC_128_INTR_INT_FORCE_INT_INFO1_RAW_SHIFT    1
#define MM_TC_128_INTR_INT_FORCE_INT_INFO2_RAW_SHIFT    2
#define MM_TC_128_INTR_INT_FORCE_INT_INFO3_RAW_SHIFT    3
#define MM_TC_128_INTR_INT_FORCE_INT_INFO4_RAW_SHIFT    4
#define MM_TC_128_INTR_INT_FORCE_INT_INFO5_RAW_SHIFT    5
#define MM_TC_128_INTR_INT_FORCE_INT_INFO6_RAW_SHIFT    6
#define MM_TC_128_INTR_INT_FORCE_INT_INFO7_RAW_SHIFT    7
#define MM_TC_128_INTR_INT_MASK            0x00bc
#define MM_TC_128_INTR_INT_MASK_INT_INFO0_MASK_SHIFT    0
#define MM_TC_128_INTR_INT_MASK_INT_INFO0_MASK_MASK     0x00000001
#define MM_TC_128_INTR_INT_MASK_INT_INFO1_MASK_SHIFT    1
#define MM_TC_128_INTR_INT_MASK_INT_INFO1_MASK_MASK     0x00000002
#define MM_TC_128_INTR_INT_MASK_INT_INFO2_MASK_SHIFT    2
#define MM_TC_128_INTR_INT_MASK_INT_INFO2_MASK_MASK     0x00000004
#define MM_TC_128_INTR_INT_MASK_INT_INFO3_MASK_SHIFT    3
#define MM_TC_128_INTR_INT_MASK_INT_INFO3_MASK_MASK     0x00000008
#define MM_TC_128_INTR_INT_MASK_INT_INFO4_MASK_SHIFT    4
#define MM_TC_128_INTR_INT_MASK_INT_INFO4_MASK_MASK     0x00000010
#define MM_TC_128_INTR_INT_MASK_INT_INFO5_MASK_SHIFT    5
#define MM_TC_128_INTR_INT_MASK_INT_INFO5_MASK_MASK     0x00000020
#define MM_TC_128_INTR_INT_MASK_INT_INFO6_MASK_SHIFT    6
#define MM_TC_128_INTR_INT_MASK_INT_INFO6_MASK_MASK     0x00000040
#define MM_TC_128_INTR_INT_MASK_INT_INFO7_MASK_SHIFT    7
#define MM_TC_128_INTR_INT_MASK_INT_INFO7_MASK_MASK     0x00000080
#define MM_TC_128_INTR_INT_STATUS          0x00c0
#define MM_TC_128_INTR_INT_STATUS_INT_INFO0_STATUS_SHIFT 0
#define MM_TC_128_INTR_INT_STATUS_INT_INFO0_STATUS_MASK  0x00000001
#define MM_TC_128_INTR_INT_STATUS_INT_INFO1_STATUS_SHIFT 1
#define MM_TC_128_INTR_INT_STATUS_INT_INFO1_STATUS_MASK  0x00000002
#define MM_TC_128_INTR_INT_STATUS_INT_INFO2_STATUS_SHIFT 2
#define MM_TC_128_INTR_INT_STATUS_INT_INFO2_STATUS_MASK  0x00000004
#define MM_TC_128_INTR_INT_STATUS_INT_INFO3_STATUS_SHIFT 3
#define MM_TC_128_INTR_INT_STATUS_INT_INFO3_STATUS_MASK  0x00000008
#define MM_TC_128_INTR_INT_STATUS_INT_INFO4_STATUS_SHIFT 4
#define MM_TC_128_INTR_INT_STATUS_INT_INFO4_STATUS_MASK  0x00000010
#define MM_TC_128_INTR_INT_STATUS_INT_INFO5_STATUS_SHIFT 5
#define MM_TC_128_INTR_INT_STATUS_INT_INFO5_STATUS_MASK  0x00000020
#define MM_TC_128_INTR_INT_STATUS_INT_INFO6_STATUS_SHIFT 6
#define MM_TC_128_INTR_INT_STATUS_INT_INFO6_STATUS_MASK  0x00000040
#define MM_TC_128_INTR_INT_STATUS_INT_INFO7_STATUS_SHIFT 7
#define MM_TC_128_INTR_INT_STATUS_INT_INFO7_STATUS_MASK  0x00000080
#define MM_TC_128_TC_EN                    0x00c4
#define MM_TC_128_TC_EN_TC_EN_SHIFT                     0
#define MM_TC_128_RAM_ADDR                 0x00c8
#define MM_TC_128_RAM_ADDR_RAM_LAST_ADDR_SHIFT          0
#define MM_TC_128_RAM_ADDR_RAM_LAST_ADDR_MASK           0x0000ffff

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1;
        unsigned int reserved_0     : 31;
    } reg;
} mm_tc_128_reg_default_ns_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sram_wr_cyc :  3;
        unsigned int reserved_0  : 29;
    } reg;
} mm_tc_128_wr_dly_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sram_rd_cyc :  3;
        unsigned int reserved_0  : 29;
    } reg;
} mm_tc_128_rd_dly_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int trig_addr  : 32;
    } reg;
} mm_tc_128_trig_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ma1_mask0  : 32;
    } reg;
} mm_tc_128_trig_m0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ma1_mask1  : 32;
    } reg;
} mm_tc_128_trig_m1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ma1_mask2  : 32;
    } reg;
} mm_tc_128_trig_m2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ma1_mask3  : 32;
    } reg;
} mm_tc_128_trig_m3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ma1_sel    :  8;
        unsigned int reserved_0 : 24;
    } reg;
} mm_tc_128_trig_m4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int opm0       : 32;
    } reg;
} mm_tc_128_trig_m5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int opm1       : 32;
    } reg;
} mm_tc_128_trig_m6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int opm2       : 32;
    } reg;
} mm_tc_128_trig_m7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int opm3       : 32;
    } reg;
} mm_tc_128_trig_m8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int opx0       :  1;
        unsigned int opx1       :  1;
        unsigned int opx2       :  1;
        unsigned int opx3       :  1;
        unsigned int reserved_0 : 28;
    } reg;
} mm_tc_128_trig_gen0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int opy0       :  2;
        unsigned int opy1       :  2;
        unsigned int opy2       :  2;
        unsigned int opy3       :  2;
        unsigned int reserved_0 : 24;
    } reg;
} mm_tc_128_trig_gen1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int opz0       :  2;
        unsigned int opz1       :  2;
        unsigned int opz2       :  2;
        unsigned int reserved_0 : 26;
    } reg;
} mm_tc_128_trig_gen2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int op_data0   : 32;
    } reg;
} mm_tc_128_trig_gen3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int op_data1   : 32;
    } reg;
} mm_tc_128_trig_gen4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int op_data2   : 32;
    } reg;
} mm_tc_128_trig_gen5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int op_data3   : 32;
    } reg;
} mm_tc_128_trig_gen6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int op_pre_data0 : 32;
    } reg;
} mm_tc_128_trig_gen7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int op_pre_data1 : 32;
    } reg;
} mm_tc_128_trig_gen8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int op_pre_data2 : 32;
    } reg;
} mm_tc_128_trig_gen9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int op_pre_data3 : 32;
    } reg;
} mm_tc_128_trig_gena_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rel_cnt    : 16;
        unsigned int reserved_0 : 16;
    } reg;
} mm_tc_128_trig_genb_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ma2_mask   :  4;
        unsigned int reserved_0 : 28;
    } reg;
} mm_tc_128_cap_m0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ma2_en_mask0 : 32;
    } reg;
} mm_tc_128_cap_m1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ma2_en_mask1 : 32;
    } reg;
} mm_tc_128_cap_m2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ma2_en_mask2 : 32;
    } reg;
} mm_tc_128_cap_m3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ma2_en_mask3 : 32;
    } reg;
} mm_tc_128_cap_m4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ma2_en_not0 : 32;
    } reg;
} mm_tc_128_cap_m5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ma2_en_not1 : 32;
    } reg;
} mm_tc_128_cap_m6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ma2_en_not2 : 32;
    } reg;
} mm_tc_128_cap_m7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ma2_en_not3 : 32;
    } reg;
} mm_tc_128_cap_m8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int opn0       :  1;
        unsigned int opn1       :  1;
        unsigned int opn2       :  1;
        unsigned int reserved_0 : 29;
    } reg;
} mm_tc_128_cap_m9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cap_en_byp :  1;
        unsigned int reserved_0 : 31;
    } reg;
} mm_tc_128_cap_ma_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wbs_size   :  2;
        unsigned int reserved_0 : 30;
    } reg;
} mm_tc_128_cap0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int wbs_byp    :  1;
        unsigned int reserved_0 : 31;
    } reg;
} mm_tc_128_cap1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_timeout0 : 32;
    } reg;
} mm_tc_128_cap2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_timeout1 : 32;
    } reg;
} mm_tc_128_cap3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_timestamp0 : 32;
    } reg;
} mm_tc_128_timg0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_timestamp1 : 32;
    } reg;
} mm_tc_128_timg1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int fifo_rdata0 : 32;
    } reg;
} mm_tc_128_m_rfifo_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int fifo_rdata1 : 32;
    } reg;
} mm_tc_128_m_rdata1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int fifo_rdata2 :  4;
        unsigned int reserved_0  : 28;
    } reg;
} mm_tc_128_m_rdata2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int int_info0_raw :  1;
        unsigned int int_info1_raw :  1;
        unsigned int int_info2_raw :  1;
        unsigned int int_info3_raw :  1;
        unsigned int int_info4_raw :  1;
        unsigned int int_info5_raw :  1;
        unsigned int int_info6_raw :  1;
        unsigned int int_info7_raw :  1;
        unsigned int reserved_0    : 24;
    } reg;
} mm_tc_128_intr_int_raw_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int int_info0_raw :  1;
        unsigned int int_info1_raw :  1;
        unsigned int int_info2_raw :  1;
        unsigned int int_info3_raw :  1;
        unsigned int int_info4_raw :  1;
        unsigned int int_info5_raw :  1;
        unsigned int int_info6_raw :  1;
        unsigned int int_info7_raw :  1;
        unsigned int reserved_0    : 24;
    } reg;
} mm_tc_128_intr_int_force_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int int_info0_mask :  1;
        unsigned int int_info1_mask :  1;
        unsigned int int_info2_mask :  1;
        unsigned int int_info3_mask :  1;
        unsigned int int_info4_mask :  1;
        unsigned int int_info5_mask :  1;
        unsigned int int_info6_mask :  1;
        unsigned int int_info7_mask :  1;
        unsigned int reserved_0     : 24;
    } reg;
} mm_tc_128_intr_int_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int int_info0_status :  1;
        unsigned int int_info1_status :  1;
        unsigned int int_info2_status :  1;
        unsigned int int_info3_status :  1;
        unsigned int int_info4_status :  1;
        unsigned int int_info5_status :  1;
        unsigned int int_info6_status :  1;
        unsigned int int_info7_status :  1;
        unsigned int reserved_0       : 24;
    } reg;
} mm_tc_128_intr_int_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tc_en      :  1;
        unsigned int reserved_0 : 31;
    } reg;
} mm_tc_128_tc_en_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ram_last_addr : 16;
        unsigned int reserved_0    : 16;
    } reg;
} mm_tc_128_ram_addr_t;

#endif
