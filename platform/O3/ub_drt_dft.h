/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for ub_drt_dft
 *
 */

#ifndef __UB_DRT_DFT_REGIF_H__
#define __UB_DRT_DFT_REGIF_H__

#define UB_DRT_DFT_DRT_CTRL                     0x0000
#define UB_DRT_DFT_DRT_CTRL_IN_CKG_BYPASS_SHIFT              0
#define UB_DRT_DFT_DRT_CTRL_IN_CKG_BYPASS_MASK               0x00000001
#define UB_DRT_DFT_DRT_CTRL_IN_CKG_IDLE_DLY_SHIFT            1
#define UB_DRT_DFT_DRT_CTRL_IN_CKG_IDLE_DLY_MASK             0x0000000e
#define UB_DRT_DFT_DRT_CTRL_FM_CKG_BYPASS_SHIFT              4
#define UB_DRT_DFT_DRT_CTRL_FM_CKG_BYPASS_MASK               0x00000010
#define UB_DRT_DFT_DRT_CTRL_FM_CKG_IDLE_DLY_SHIFT            5
#define UB_DRT_DFT_DRT_CTRL_FM_CKG_IDLE_DLY_MASK             0x000000e0
#define UB_DRT_DFT_DRT_CTRL_OUT_CKG_BYPASS_SHIFT             8
#define UB_DRT_DFT_DRT_CTRL_OUT_CKG_BYPASS_MASK              0x00000100
#define UB_DRT_DFT_DRT_CTRL_OUT_CKG_IDLE_DLY_SHIFT           9
#define UB_DRT_DFT_DRT_CTRL_OUT_CKG_IDLE_DLY_MASK            0x00000e00
#define UB_DRT_DFT_DRT_CTRL_TOP_CKG_BYPASS_SHIFT             12
#define UB_DRT_DFT_DRT_CTRL_TOP_CKG_BYPASS_MASK              0x00001000
#define UB_DRT_DFT_DRT_CTRL_TOP_CKG_IDLE_DLY_SHIFT           13
#define UB_DRT_DFT_DRT_CTRL_TOP_CKG_IDLE_DLY_MASK            0x0000e000

#define SFW_FIFO_STATUS_BASE_0  0x60
#define SFW_FIFO_STATUS_BASE_1  0x64
#define SFW_FIFO_STATUS_BASE_2  0x68
#define SFW_FIFO_STATUS_BASE_3  0x6c
#define SFW_FIFO_STATUS_BASE_4  0x70
#define SFW_FIFO_STATUS_BASE_5  0x74
#define SFW_FIFO_STATUS_BASE_6  0x78
#define SFW_FIFO_STATUS_BASE_7  0x7c

#define UB_DRT_DFT_SFW_FIFO_STATUS_7(base)            base + 0x00
#define UB_DRT_DFT_SFW_FIFO_STATUS_7_SFW_FIFO_FULL_7_SHIFT 0
#define UB_DRT_DFT_SFW_FIFO_STATUS_7_SFW_FIFO_FULL_7_MASK  0x0000000f
#define UB_DRT_DFT_SFW_FIFO_STATUS_7_SFW_FIFO_EMPTY_7_SHIFT 16
#define UB_DRT_DFT_SFW_FIFO_STATUS_7_SFW_FIFO_EMPTY_7_MASK  0x000f0000

#define RS_OUT_STATUS_BASE_0  0x40
#define RS_OUT_STATUS_BASE_1  0x44
#define RS_OUT_STATUS_BASE_2  0x48
#define RS_OUT_STATUS_BASE_3  0x4c
#define RS_OUT_STATUS_BASE_4  0x50
#define RS_OUT_STATUS_BASE_5  0x54
#define RS_OUT_STATUS_BASE_6  0x58
#define RS_OUT_STATUS_BASE_7  0x5c

#define UB_DRT_DFT_RS_OUT_STATUS_1(base)            base + 0x00
#define UB_DRT_DFT_RS_OUT_STATUS_1_RS_OUT_S_BLK_1_SHIFT 0
#define UB_DRT_DFT_RS_OUT_STATUS_1_RS_OUT_S_BLK_1_MASK  0x0000000f
#define UB_DRT_DFT_RS_OUT_STATUS_1_RS_OUT_M_BLK_1_SHIFT 16
#define UB_DRT_DFT_RS_OUT_STATUS_1_RS_OUT_M_BLK_1_MASK  0x000f0000

#define RS_IN_STATUS_BASE_0  0x20
#define RS_IN_STATUS_BASE_1  0x24
#define RS_IN_STATUS_BASE_2  0x28
#define RS_IN_STATUS_BASE_3  0x2c
#define RS_IN_STATUS_BASE_4  0x30
#define RS_IN_STATUS_BASE_5  0x34
#define RS_IN_STATUS_BASE_6  0x38
#define RS_IN_STATUS_BASE_7  0x3c

#define UB_DRT_DFT_RS_IN_STATUS_4(base)            base + 0x00
#define UB_DRT_DFT_RS_IN_STATUS_4_RS_IN_S_BLK_4_SHIFT 0
#define UB_DRT_DFT_RS_IN_STATUS_4_RS_IN_S_BLK_4_MASK  0x0000000f
#define UB_DRT_DFT_RS_IN_STATUS_4_RS_IN_M_BLK_4_SHIFT 16
#define UB_DRT_DFT_RS_IN_STATUS_4_RS_IN_M_BLK_4_MASK  0x000f0000

#define FM_FIFO_STATUS_BASE_0   0x80
#define FM_FIFO_STATUS_BASE_1   0x84
#define FM_FIFO_STATUS_BASE_2   0x88
#define FM_FIFO_STATUS_BASE_3   0x8c
#define FM_FIFO_STATUS_BASE_4   0x90
#define FM_FIFO_STATUS_BASE_5   0x94
#define FM_FIFO_STATUS_BASE_6   0x98
#define FM_FIFO_STATUS_BASE_7   0x9c
#define FM_FIFO_STATUS_BASE_8   0xa0
#define FM_FIFO_STATUS_BASE_9   0xa4
#define FM_FIFO_STATUS_BASE_10  0xa8
#define FM_FIFO_STATUS_BASE_11  0xac
#define FM_FIFO_STATUS_BASE_12  0xb0
#define FM_FIFO_STATUS_BASE_13  0xb4
#define FM_FIFO_STATUS_BASE_14  0xb8
#define FM_FIFO_STATUS_BASE_15  0xbc
#define FM_FIFO_STATUS_BASE_16  0xc0
#define FM_FIFO_STATUS_BASE_17  0xc4
#define FM_FIFO_STATUS_BASE_18  0xc8
#define FM_FIFO_STATUS_BASE_19  0xcc
#define FM_FIFO_STATUS_BASE_20  0xd0
#define FM_FIFO_STATUS_BASE_21  0xd4
#define FM_FIFO_STATUS_BASE_22  0xd8
#define FM_FIFO_STATUS_BASE_23  0xdc
#define FM_FIFO_STATUS_BASE_24  0xe0
#define FM_FIFO_STATUS_BASE_25  0xe4
#define FM_FIFO_STATUS_BASE_26  0xe8
#define FM_FIFO_STATUS_BASE_27  0xec
#define FM_FIFO_STATUS_BASE_28  0xf0
#define FM_FIFO_STATUS_BASE_29  0xf4
#define FM_FIFO_STATUS_BASE_30  0xf8
#define FM_FIFO_STATUS_BASE_31  0xfc
#define FM_FIFO_STATUS_BASE_32  0x100
#define FM_FIFO_STATUS_BASE_33  0x104
#define FM_FIFO_STATUS_BASE_34  0x108
#define FM_FIFO_STATUS_BASE_35  0x10c
#define FM_FIFO_STATUS_BASE_36  0x110
#define FM_FIFO_STATUS_BASE_37  0x114
#define FM_FIFO_STATUS_BASE_38  0x118
#define FM_FIFO_STATUS_BASE_39  0x11c
#define FM_FIFO_STATUS_BASE_40  0x120
#define FM_FIFO_STATUS_BASE_41  0x124
#define FM_FIFO_STATUS_BASE_42  0x128
#define FM_FIFO_STATUS_BASE_43  0x12c
#define FM_FIFO_STATUS_BASE_44  0x130
#define FM_FIFO_STATUS_BASE_45  0x134
#define FM_FIFO_STATUS_BASE_46  0x138
#define FM_FIFO_STATUS_BASE_47  0x13c
#define FM_FIFO_STATUS_BASE_48  0x140
#define FM_FIFO_STATUS_BASE_49  0x144
#define FM_FIFO_STATUS_BASE_50  0x148
#define FM_FIFO_STATUS_BASE_51  0x14c
#define FM_FIFO_STATUS_BASE_52  0x150
#define FM_FIFO_STATUS_BASE_53  0x154
#define FM_FIFO_STATUS_BASE_54  0x158
#define FM_FIFO_STATUS_BASE_55  0x15c
#define FM_FIFO_STATUS_BASE_56  0x160
#define FM_FIFO_STATUS_BASE_57  0x164
#define FM_FIFO_STATUS_BASE_58  0x168
#define FM_FIFO_STATUS_BASE_59  0x16c
#define FM_FIFO_STATUS_BASE_60  0x170
#define FM_FIFO_STATUS_BASE_61  0x174
#define FM_FIFO_STATUS_BASE_62  0x178
#define FM_FIFO_STATUS_BASE_63  0x17c

#define UB_DRT_DFT_FM_FIFO_STATUS_44(base)            base + 0x00
#define UB_DRT_DFT_FM_FIFO_STATUS_44_FM_FIFO_FULL_44_SHIFT 0
#define UB_DRT_DFT_FM_FIFO_STATUS_44_FM_FIFO_FULL_44_MASK  0x0000000f
#define UB_DRT_DFT_FM_FIFO_STATUS_44_FM_FIFO_EMPTY_44_SHIFT 16
#define UB_DRT_DFT_FM_FIFO_STATUS_44_FM_FIFO_EMPTY_44_MASK  0x000f0000

#define RT_ERR_STATUS_BASE_0  0x280
#define RT_ERR_STATUS_BASE_1  0x284
#define RT_ERR_STATUS_BASE_2  0x288
#define RT_ERR_STATUS_BASE_3  0x28c
#define RT_ERR_STATUS_BASE_4  0x290
#define RT_ERR_STATUS_BASE_5  0x294
#define RT_ERR_STATUS_BASE_6  0x298
#define RT_ERR_STATUS_BASE_7  0x29c

#define UB_DRT_DFT_RT_ERR_STATUS(base)            base + 0x00
#define UB_DRT_DFT_RT_ERR_STATUS_RT_ERR_SHIFT    0
#define UB_DRT_DFT_RT_ERR_STATUS_RT_ERR_MASK     0x000000ff

#define ELM_FIFO_STATUS_BASE_0   0x180
#define ELM_FIFO_STATUS_BASE_1   0x184
#define ELM_FIFO_STATUS_BASE_2   0x188
#define ELM_FIFO_STATUS_BASE_3   0x18c
#define ELM_FIFO_STATUS_BASE_4   0x190
#define ELM_FIFO_STATUS_BASE_5   0x194
#define ELM_FIFO_STATUS_BASE_6   0x198
#define ELM_FIFO_STATUS_BASE_7   0x19c
#define ELM_FIFO_STATUS_BASE_8   0x1a0
#define ELM_FIFO_STATUS_BASE_9   0x1a4
#define ELM_FIFO_STATUS_BASE_10  0x1a8
#define ELM_FIFO_STATUS_BASE_11  0x1ac
#define ELM_FIFO_STATUS_BASE_12  0x1b0
#define ELM_FIFO_STATUS_BASE_13  0x1b4
#define ELM_FIFO_STATUS_BASE_14  0x1b8
#define ELM_FIFO_STATUS_BASE_15  0x1bc
#define ELM_FIFO_STATUS_BASE_16  0x1c0
#define ELM_FIFO_STATUS_BASE_17  0x1c4
#define ELM_FIFO_STATUS_BASE_18  0x1c8
#define ELM_FIFO_STATUS_BASE_19  0x1cc
#define ELM_FIFO_STATUS_BASE_20  0x1d0
#define ELM_FIFO_STATUS_BASE_21  0x1d4
#define ELM_FIFO_STATUS_BASE_22  0x1d8
#define ELM_FIFO_STATUS_BASE_23  0x1dc
#define ELM_FIFO_STATUS_BASE_24  0x1e0
#define ELM_FIFO_STATUS_BASE_25  0x1e4
#define ELM_FIFO_STATUS_BASE_26  0x1e8
#define ELM_FIFO_STATUS_BASE_27  0x1ec
#define ELM_FIFO_STATUS_BASE_28  0x1f0
#define ELM_FIFO_STATUS_BASE_29  0x1f4
#define ELM_FIFO_STATUS_BASE_30  0x1f8
#define ELM_FIFO_STATUS_BASE_31  0x1fc
#define ELM_FIFO_STATUS_BASE_32  0x200
#define ELM_FIFO_STATUS_BASE_33  0x204
#define ELM_FIFO_STATUS_BASE_34  0x208
#define ELM_FIFO_STATUS_BASE_35  0x20c
#define ELM_FIFO_STATUS_BASE_36  0x210
#define ELM_FIFO_STATUS_BASE_37  0x214
#define ELM_FIFO_STATUS_BASE_38  0x218
#define ELM_FIFO_STATUS_BASE_39  0x21c
#define ELM_FIFO_STATUS_BASE_40  0x220
#define ELM_FIFO_STATUS_BASE_41  0x224
#define ELM_FIFO_STATUS_BASE_42  0x228
#define ELM_FIFO_STATUS_BASE_43  0x22c
#define ELM_FIFO_STATUS_BASE_44  0x230
#define ELM_FIFO_STATUS_BASE_45  0x234
#define ELM_FIFO_STATUS_BASE_46  0x238
#define ELM_FIFO_STATUS_BASE_47  0x23c
#define ELM_FIFO_STATUS_BASE_48  0x240
#define ELM_FIFO_STATUS_BASE_49  0x244
#define ELM_FIFO_STATUS_BASE_50  0x248
#define ELM_FIFO_STATUS_BASE_51  0x24c
#define ELM_FIFO_STATUS_BASE_52  0x250
#define ELM_FIFO_STATUS_BASE_53  0x254
#define ELM_FIFO_STATUS_BASE_54  0x258
#define ELM_FIFO_STATUS_BASE_55  0x25c
#define ELM_FIFO_STATUS_BASE_56  0x260
#define ELM_FIFO_STATUS_BASE_57  0x264
#define ELM_FIFO_STATUS_BASE_58  0x268
#define ELM_FIFO_STATUS_BASE_59  0x26c
#define ELM_FIFO_STATUS_BASE_60  0x270
#define ELM_FIFO_STATUS_BASE_61  0x274
#define ELM_FIFO_STATUS_BASE_62  0x278
#define ELM_FIFO_STATUS_BASE_63  0x27c

#define UB_DRT_DFT_ELM_FIFO_STATUS_49(base)            base + 0x00
#define UB_DRT_DFT_ELM_FIFO_STATUS_49_ELM_FIFO_FULL_49_SHIFT 0
#define UB_DRT_DFT_ELM_FIFO_STATUS_49_ELM_FIFO_FULL_49_MASK  0x0000ffff
#define UB_DRT_DFT_ELM_FIFO_STATUS_49_ELM_FIFO_EMPTY_49_SHIFT 16
#define UB_DRT_DFT_ELM_FIFO_STATUS_49_ELM_FIFO_EMPTY_49_MASK  0xffff0000

typedef union {
    unsigned int val;
    struct {
        unsigned int in_ckg_bypass    :  1;
        unsigned int in_ckg_idle_dly  :  3;
        unsigned int fm_ckg_bypass    :  1;
        unsigned int fm_ckg_idle_dly  :  3;
        unsigned int out_ckg_bypass   :  1;
        unsigned int out_ckg_idle_dly :  3;
        unsigned int top_ckg_bypass   :  1;
        unsigned int top_ckg_idle_dly :  3;
        unsigned int reserved_0       : 16;
    } reg;
} ub_drt_dft_drt_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sfw_fifo_full  :  4;
        unsigned int reserved_0     : 12;
        unsigned int sfw_fifo_empty :  4;
        unsigned int reserved_1     : 12;
    } reg;
} ub_drt_dft_sfw_fifo_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rs_out_s_blk :  4;
        unsigned int reserved_0   : 12;
        unsigned int rs_out_m_blk :  4;
        unsigned int reserved_1   : 12;
    } reg;
} ub_drt_dft_rs_out_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rs_in_s_blk :  4;
        unsigned int reserved_0  : 12;
        unsigned int rs_in_m_blk :  4;
        unsigned int reserved_1  : 12;
    } reg;
} ub_drt_dft_rs_in_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int fm_fifo_full  :  4;
        unsigned int reserved_0    : 12;
        unsigned int fm_fifo_empty :  4;
        unsigned int reserved_1    : 12;
    } reg;
} ub_drt_dft_fm_fifo_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rt_err     :  8;
        unsigned int reserved_0 : 24;
    } reg;
} ub_drt_dft_rt_err_status_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int elm_fifo_full  : 16;
        unsigned int elm_fifo_empty : 16;
    } reg;
} ub_drt_dft_elm_fifo_status_t;

#endif
