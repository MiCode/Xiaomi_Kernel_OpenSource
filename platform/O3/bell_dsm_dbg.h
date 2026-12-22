/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 *
 * Description: head file for bell_dsm_dbg
 *
 */

#ifndef BELL_DSM_DBG_REGIF_H
#define BELL_DSM_DBG_REGIF_H

#define BELL_DSM_DBG_HEAD                  0x0000
#define BELL_DSM_DBG_DBG0_DSM              0x0004
#define BELL_DSM_DBG_DBG0_DSM_DSM_AIE_0_SHIFT  0
#define BELL_DSM_DBG_DBG0_DSM_DSM_AIE_0_MASK   0x00000001
#define BELL_DSM_DBG_DBG0_DSM_DSM_RSV0_SHIFT   1
#define BELL_DSM_DBG_DBG0_DSM_DSM_RSV0_MASK    0xfffffffe
#define BELL_DSM_DBG_DBG1_DSM              0x0008
#define BELL_DSM_DBG_DBG1_DSM_DSM_AIE_1_SHIFT  0
#define BELL_DSM_DBG_DBG1_DSM_DSM_AIE_1_MASK   0x00000001
#define BELL_DSM_DBG_DBG1_DSM_DSM_RSV1_SHIFT   1
#define BELL_DSM_DBG_DBG1_DSM_DSM_RSV1_MASK    0xfffffffe
#define BELL_DSM_DBG_DBG2_DSM              0x000c
#define BELL_DSM_DBG_DBG2_DSM_DSM_AIE_2_SHIFT  0
#define BELL_DSM_DBG_DBG2_DSM_DSM_AIE_2_MASK   0x00000001
#define BELL_DSM_DBG_DBG2_DSM_DSM_RSV2_SHIFT   1
#define BELL_DSM_DBG_DBG2_DSM_DSM_RSV2_MASK    0xfffffffe
#define BELL_DSM_DBG_DBG3_DSM              0x0010
#define BELL_DSM_DBG_DBG3_DSM_DSM_VEC_0_SHIFT  0
#define BELL_DSM_DBG_DBG3_DSM_DSM_VEC_0_MASK   0x00000001
#define BELL_DSM_DBG_DBG3_DSM_DSM_RSV3_SHIFT   1
#define BELL_DSM_DBG_DBG3_DSM_DSM_RSV3_MASK    0xfffffffe
#define BELL_DSM_DBG_DBG4_DSM              0x0014
#define BELL_DSM_DBG_DBG4_DSM_DSM_VEC_1_SHIFT  0
#define BELL_DSM_DBG_DBG4_DSM_DSM_VEC_1_MASK   0x00000001
#define BELL_DSM_DBG_DBG4_DSM_DSM_RSV4_SHIFT   1
#define BELL_DSM_DBG_DBG4_DSM_DSM_RSV4_MASK    0xfffffffe
#define BELL_DSM_DBG_DBG5_DSM              0x0018
#define BELL_DSM_DBG_DBG5_DSM_DSM_VEC_2_SHIFT  0
#define BELL_DSM_DBG_DBG5_DSM_DSM_VEC_2_MASK   0x00000001
#define BELL_DSM_DBG_DBG5_DSM_DSM_RSV5_SHIFT   1
#define BELL_DSM_DBG_DBG5_DSM_DSM_RSV5_MASK    0xfffffffe
#define BELL_DSM_DBG_DBG6_DSM              0x001c
#define BELL_DSM_DBG_DBG6_DSM_DSM_VEC_3_SHIFT  0
#define BELL_DSM_DBG_DBG6_DSM_DSM_VEC_3_MASK   0x00000001
#define BELL_DSM_DBG_DBG6_DSM_DSM_RSV6_SHIFT   1
#define BELL_DSM_DBG_DBG6_DSM_DSM_RSV6_MASK    0xfffffffe
#define BELL_DSM_DBG_DBG7_DSM              0x0020
#define BELL_DSM_DBG_DBG7_DSM_DSM_RD_SHIFT     0
#define BELL_DSM_DBG_DBG7_DSM_DSM_RD_MASK      0x00000001
#define BELL_DSM_DBG_DBG7_DSM_DSM_RD_RSV_SHIFT 1
#define BELL_DSM_DBG_DBG7_DSM_DSM_RD_RSV_MASK  0xfffffffe
#define BELL_DSM_DBG_DBG8_DSM              0x0024
#define BELL_DSM_DBG_DBG8_DSM_DSM_WR_SHIFT     0
#define BELL_DSM_DBG_DBG8_DSM_DSM_WR_MASK      0x00000001
#define BELL_DSM_DBG_DBG8_DSM_DSM_WR_RSV_SHIFT 1
#define BELL_DSM_DBG_DBG8_DSM_DSM_WR_RSV_MASK  0xfffffffe
#define BELL_DSM_DBG_DBG9_DSM              0x0028
#define BELL_DSM_DBG_DBG10_DSM             0x002c
#define BELL_DSM_DBG_DBG11_DSM             0x0030
#define BELL_DSM_DBG_DBG12_DSM             0x0034
#define BELL_DSM_DBG_DBG13_DSM             0x0038
#define BELL_DSM_DBG_DBG14_DSM             0x003c
#define BELL_DSM_DBG_DBG15_DSM             0x0040
#define BELL_DSM_DBG_DBG16_DSM             0x0044
#define BELL_DSM_DBG_DBG17_DSM             0x0048
#define BELL_DSM_DBG_DBG18_DSM             0x004c
#define BELL_DSM_DBG_DBG19_DSM             0x0050
#define BELL_DSM_DBG_DBG20_DSM             0x0054
#define BELL_DSM_DBG_DBG21_DSM             0x0058
#define BELL_DSM_DBG_DBG22_DSM             0x005c
#define BELL_DSM_DBG_DBG23_DSM             0x0060
#define BELL_DSM_DBG_DBG24_DSM             0x0064
#define BELL_DSM_DBG_DBG25_DSM             0x0068
#define BELL_DSM_DBG_DBG26_DSM             0x006c
#define BELL_DSM_DBG_DBG27_DSM             0x0070
#define BELL_DSM_DBG_DBG28_DSM             0x0074
#define BELL_DSM_DBG_DBG29_DSM             0x0078
#define BELL_DSM_DBG_DBG30_DSM             0x007c
#define BELL_DSM_DBG_DBG31_DSM             0x0080
#define BELL_DSM_DBG_DBG32_DSM             0x0084
#define BELL_DSM_DBG_DBG33_DSM             0x0088
#define BELL_DSM_DBG_DBG34_DSM             0x008c
#define BELL_DSM_DBG_DBG35_DSM             0x0090
#define BELL_DSM_DBG_DBG36_DSM             0x0094
#define BELL_DSM_DBG_DBG37_DSM             0x0098
#define BELL_DSM_DBG_TAIL                  0x009c

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bell_dsm_dbg_head_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_aie_0  :  1;
        unsigned int dsm_rsv0   : 31;
    } reg;
} bell_dsm_dbg_dbg0_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_aie_1  :  1;
        unsigned int dsm_rsv1   : 31;
    } reg;
} bell_dsm_dbg_dbg1_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_aie_2  :  1;
        unsigned int dsm_rsv2   : 31;
    } reg;
} bell_dsm_dbg_dbg2_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_vec_0  :  1;
        unsigned int dsm_rsv3   : 31;
    } reg;
} bell_dsm_dbg_dbg3_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_vec_1  :  1;
        unsigned int dsm_rsv4   : 31;
    } reg;
} bell_dsm_dbg_dbg4_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_vec_2  :  1;
        unsigned int dsm_rsv5   : 31;
    } reg;
} bell_dsm_dbg_dbg5_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_vec_3  :  1;
        unsigned int dsm_rsv6   : 31;
    } reg;
} bell_dsm_dbg_dbg6_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rd     :  1;
        unsigned int dsm_rd_rsv : 31;
    } reg;
} bell_dsm_dbg_dbg7_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_wr     :  1;
        unsigned int dsm_wr_rsv : 31;
    } reg;
} bell_dsm_dbg_dbg8_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv9   : 32;
    } reg;
} bell_dsm_dbg_dbg9_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv10  : 32;
    } reg;
} bell_dsm_dbg_dbg10_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv11  : 32;
    } reg;
} bell_dsm_dbg_dbg11_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv12  : 32;
    } reg;
} bell_dsm_dbg_dbg12_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv13  : 32;
    } reg;
} bell_dsm_dbg_dbg13_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv14  : 32;
    } reg;
} bell_dsm_dbg_dbg14_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv15  : 32;
    } reg;
} bell_dsm_dbg_dbg15_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv16  : 32;
    } reg;
} bell_dsm_dbg_dbg16_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv17  : 32;
    } reg;
} bell_dsm_dbg_dbg17_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv18  : 32;
    } reg;
} bell_dsm_dbg_dbg18_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv19  : 32;
    } reg;
} bell_dsm_dbg_dbg19_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv20  : 32;
    } reg;
} bell_dsm_dbg_dbg20_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv21  : 32;
    } reg;
} bell_dsm_dbg_dbg21_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv22  : 32;
    } reg;
} bell_dsm_dbg_dbg22_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv23  : 32;
    } reg;
} bell_dsm_dbg_dbg23_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv24  : 32;
    } reg;
} bell_dsm_dbg_dbg24_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv25  : 32;
    } reg;
} bell_dsm_dbg_dbg25_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv26  : 32;
    } reg;
} bell_dsm_dbg_dbg26_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv27  : 32;
    } reg;
} bell_dsm_dbg_dbg27_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv28  : 32;
    } reg;
} bell_dsm_dbg_dbg28_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv29  : 32;
    } reg;
} bell_dsm_dbg_dbg29_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv30  : 32;
    } reg;
} bell_dsm_dbg_dbg30_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv31  : 32;
    } reg;
} bell_dsm_dbg_dbg31_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv32  : 32;
    } reg;
} bell_dsm_dbg_dbg32_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv33  : 32;
    } reg;
} bell_dsm_dbg_dbg33_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv34  : 32;
    } reg;
} bell_dsm_dbg_dbg34_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv35  : 32;
    } reg;
} bell_dsm_dbg_dbg35_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv36  : 32;
    } reg;
} bell_dsm_dbg_dbg36_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dsm_rsv37  : 32;
    } reg;
} bell_dsm_dbg_dbg37_dsm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} bell_dsm_dbg_tail_t;

#endif
