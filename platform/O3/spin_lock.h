/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for spin_lock
 *
 */

#ifndef __SPIN_LOCK_REGIF_H__
#define __SPIN_LOCK_REGIF_H__

#define SPIN_LOCK_LOCK0_REQ            0x0000
#define SPIN_LOCK_LOCK0_REQ_MID0_REG_SHIFT     0
#define SPIN_LOCK_LOCK0_REQ_MID0_REG_MASK      0x000000ff
#define SPIN_LOCK_LOCK0_REQ_LOCK0_REQ_SHIFT    8
#define SPIN_LOCK_LOCK0_REQ_LOCK0_CLR_SHIFT    16
#define SPIN_LOCK_LOCK0_MID_H          0x0004
#define SPIN_LOCK_LOCK0_MID_H_MID0_REQ4_SHIFT  0
#define SPIN_LOCK_LOCK0_MID_H_MID0_REQ4_MASK   0x000000ff
#define SPIN_LOCK_LOCK0_MID_H_MID0_REQ5_SHIFT  8
#define SPIN_LOCK_LOCK0_MID_H_MID0_REQ5_MASK   0x0000ff00
#define SPIN_LOCK_LOCK0_MID_H_MID0_REQ6_SHIFT  16
#define SPIN_LOCK_LOCK0_MID_H_MID0_REQ6_MASK   0x00ff0000
#define SPIN_LOCK_LOCK0_MID_H_MID0_REQ7_SHIFT  24
#define SPIN_LOCK_LOCK0_MID_H_MID0_REQ7_MASK   0xff000000
#define SPIN_LOCK_LOCK0_MID_L          0x0008
#define SPIN_LOCK_LOCK0_MID_L_MID0_REQ0_SHIFT  0
#define SPIN_LOCK_LOCK0_MID_L_MID0_REQ0_MASK   0x000000ff
#define SPIN_LOCK_LOCK0_MID_L_MID0_REQ1_SHIFT  8
#define SPIN_LOCK_LOCK0_MID_L_MID0_REQ1_MASK   0x0000ff00
#define SPIN_LOCK_LOCK0_MID_L_MID0_REQ2_SHIFT  16
#define SPIN_LOCK_LOCK0_MID_L_MID0_REQ2_MASK   0x00ff0000
#define SPIN_LOCK_LOCK0_MID_L_MID0_REQ3_SHIFT  24
#define SPIN_LOCK_LOCK0_MID_L_MID0_REQ3_MASK   0xff000000
#define SPIN_LOCK_LOCK1_REQ            0x000c
#define SPIN_LOCK_LOCK1_REQ_MID1_REG_SHIFT     0
#define SPIN_LOCK_LOCK1_REQ_MID1_REG_MASK      0x000000ff
#define SPIN_LOCK_LOCK1_REQ_LOCK1_REQ_SHIFT    8
#define SPIN_LOCK_LOCK1_REQ_LOCK1_CLR_SHIFT    16
#define SPIN_LOCK_LOCK1_MID_H          0x0010
#define SPIN_LOCK_LOCK1_MID_H_MID1_REQ4_SHIFT  0
#define SPIN_LOCK_LOCK1_MID_H_MID1_REQ4_MASK   0x000000ff
#define SPIN_LOCK_LOCK1_MID_H_MID1_REQ5_SHIFT  8
#define SPIN_LOCK_LOCK1_MID_H_MID1_REQ5_MASK   0x0000ff00
#define SPIN_LOCK_LOCK1_MID_H_MID1_REQ6_SHIFT  16
#define SPIN_LOCK_LOCK1_MID_H_MID1_REQ6_MASK   0x00ff0000
#define SPIN_LOCK_LOCK1_MID_H_MID1_REQ7_SHIFT  24
#define SPIN_LOCK_LOCK1_MID_H_MID1_REQ7_MASK   0xff000000
#define SPIN_LOCK_LOCK1_MID_L          0x0014
#define SPIN_LOCK_LOCK1_MID_L_MID1_REQ0_SHIFT  0
#define SPIN_LOCK_LOCK1_MID_L_MID1_REQ0_MASK   0x000000ff
#define SPIN_LOCK_LOCK1_MID_L_MID1_REQ1_SHIFT  8
#define SPIN_LOCK_LOCK1_MID_L_MID1_REQ1_MASK   0x0000ff00
#define SPIN_LOCK_LOCK1_MID_L_MID1_REQ2_SHIFT  16
#define SPIN_LOCK_LOCK1_MID_L_MID1_REQ2_MASK   0x00ff0000
#define SPIN_LOCK_LOCK1_MID_L_MID1_REQ3_SHIFT  24
#define SPIN_LOCK_LOCK1_MID_L_MID1_REQ3_MASK   0xff000000
#define SPIN_LOCK_LOCK2_REQ            0x0018
#define SPIN_LOCK_LOCK2_REQ_MID2_REG_SHIFT     0
#define SPIN_LOCK_LOCK2_REQ_MID2_REG_MASK      0x000000ff
#define SPIN_LOCK_LOCK2_REQ_LOCK2_REQ_SHIFT    8
#define SPIN_LOCK_LOCK2_REQ_LOCK2_CLR_SHIFT    16
#define SPIN_LOCK_LOCK2_MID_H          0x001c
#define SPIN_LOCK_LOCK2_MID_H_MID2_REQ4_SHIFT  0
#define SPIN_LOCK_LOCK2_MID_H_MID2_REQ4_MASK   0x000000ff
#define SPIN_LOCK_LOCK2_MID_H_MID2_REQ5_SHIFT  8
#define SPIN_LOCK_LOCK2_MID_H_MID2_REQ5_MASK   0x0000ff00
#define SPIN_LOCK_LOCK2_MID_H_MID2_REQ6_SHIFT  16
#define SPIN_LOCK_LOCK2_MID_H_MID2_REQ6_MASK   0x00ff0000
#define SPIN_LOCK_LOCK2_MID_H_MID2_REQ7_SHIFT  24
#define SPIN_LOCK_LOCK2_MID_H_MID2_REQ7_MASK   0xff000000
#define SPIN_LOCK_LOCK2_MID_L          0x0020
#define SPIN_LOCK_LOCK2_MID_L_MID2_REQ0_SHIFT  0
#define SPIN_LOCK_LOCK2_MID_L_MID2_REQ0_MASK   0x000000ff
#define SPIN_LOCK_LOCK2_MID_L_MID2_REQ1_SHIFT  8
#define SPIN_LOCK_LOCK2_MID_L_MID2_REQ1_MASK   0x0000ff00
#define SPIN_LOCK_LOCK2_MID_L_MID2_REQ2_SHIFT  16
#define SPIN_LOCK_LOCK2_MID_L_MID2_REQ2_MASK   0x00ff0000
#define SPIN_LOCK_LOCK2_MID_L_MID2_REQ3_SHIFT  24
#define SPIN_LOCK_LOCK2_MID_L_MID2_REQ3_MASK   0xff000000
#define SPIN_LOCK_LOCK3_REQ            0x0024
#define SPIN_LOCK_LOCK3_REQ_MID3_REG_SHIFT     0
#define SPIN_LOCK_LOCK3_REQ_MID3_REG_MASK      0x000000ff
#define SPIN_LOCK_LOCK3_REQ_LOCK3_REQ_SHIFT    8
#define SPIN_LOCK_LOCK3_REQ_LOCK3_CLR_SHIFT    16
#define SPIN_LOCK_LOCK3_MID_H          0x0028
#define SPIN_LOCK_LOCK3_MID_H_MID3_REQ4_SHIFT  0
#define SPIN_LOCK_LOCK3_MID_H_MID3_REQ4_MASK   0x000000ff
#define SPIN_LOCK_LOCK3_MID_H_MID3_REQ5_SHIFT  8
#define SPIN_LOCK_LOCK3_MID_H_MID3_REQ5_MASK   0x0000ff00
#define SPIN_LOCK_LOCK3_MID_H_MID3_REQ6_SHIFT  16
#define SPIN_LOCK_LOCK3_MID_H_MID3_REQ6_MASK   0x00ff0000
#define SPIN_LOCK_LOCK3_MID_H_MID3_REQ7_SHIFT  24
#define SPIN_LOCK_LOCK3_MID_H_MID3_REQ7_MASK   0xff000000
#define SPIN_LOCK_LOCK3_MID_L          0x002c
#define SPIN_LOCK_LOCK3_MID_L_MID3_REQ0_SHIFT  0
#define SPIN_LOCK_LOCK3_MID_L_MID3_REQ0_MASK   0x000000ff
#define SPIN_LOCK_LOCK3_MID_L_MID3_REQ1_SHIFT  8
#define SPIN_LOCK_LOCK3_MID_L_MID3_REQ1_MASK   0x0000ff00
#define SPIN_LOCK_LOCK3_MID_L_MID3_REQ2_SHIFT  16
#define SPIN_LOCK_LOCK3_MID_L_MID3_REQ2_MASK   0x00ff0000
#define SPIN_LOCK_LOCK3_MID_L_MID3_REQ3_SHIFT  24
#define SPIN_LOCK_LOCK3_MID_L_MID3_REQ3_MASK   0xff000000
#define SPIN_LOCK_LOCK4_REQ            0x0030
#define SPIN_LOCK_LOCK4_REQ_MID4_REG_SHIFT     0
#define SPIN_LOCK_LOCK4_REQ_MID4_REG_MASK      0x000000ff
#define SPIN_LOCK_LOCK4_REQ_LOCK4_REQ_SHIFT    8
#define SPIN_LOCK_LOCK4_REQ_LOCK4_CLR_SHIFT    16
#define SPIN_LOCK_LOCK4_MID_H          0x0034
#define SPIN_LOCK_LOCK4_MID_H_MID4_REQ4_SHIFT  0
#define SPIN_LOCK_LOCK4_MID_H_MID4_REQ4_MASK   0x000000ff
#define SPIN_LOCK_LOCK4_MID_H_MID4_REQ5_SHIFT  8
#define SPIN_LOCK_LOCK4_MID_H_MID4_REQ5_MASK   0x0000ff00
#define SPIN_LOCK_LOCK4_MID_H_MID4_REQ6_SHIFT  16
#define SPIN_LOCK_LOCK4_MID_H_MID4_REQ6_MASK   0x00ff0000
#define SPIN_LOCK_LOCK4_MID_H_MID4_REQ7_SHIFT  24
#define SPIN_LOCK_LOCK4_MID_H_MID4_REQ7_MASK   0xff000000
#define SPIN_LOCK_LOCK4_MID_L          0x0038
#define SPIN_LOCK_LOCK4_MID_L_MID4_REQ0_SHIFT  0
#define SPIN_LOCK_LOCK4_MID_L_MID4_REQ0_MASK   0x000000ff
#define SPIN_LOCK_LOCK4_MID_L_MID4_REQ1_SHIFT  8
#define SPIN_LOCK_LOCK4_MID_L_MID4_REQ1_MASK   0x0000ff00
#define SPIN_LOCK_LOCK4_MID_L_MID4_REQ2_SHIFT  16
#define SPIN_LOCK_LOCK4_MID_L_MID4_REQ2_MASK   0x00ff0000
#define SPIN_LOCK_LOCK4_MID_L_MID4_REQ3_SHIFT  24
#define SPIN_LOCK_LOCK4_MID_L_MID4_REQ3_MASK   0xff000000
#define SPIN_LOCK_LOCK5_REQ            0x003c
#define SPIN_LOCK_LOCK5_REQ_MID5_REG_SHIFT     0
#define SPIN_LOCK_LOCK5_REQ_MID5_REG_MASK      0x000000ff
#define SPIN_LOCK_LOCK5_REQ_LOCK5_REQ_SHIFT    8
#define SPIN_LOCK_LOCK5_REQ_LOCK5_CLR_SHIFT    16
#define SPIN_LOCK_LOCK5_MID_H          0x0040
#define SPIN_LOCK_LOCK5_MID_H_MID5_REQ4_SHIFT  0
#define SPIN_LOCK_LOCK5_MID_H_MID5_REQ4_MASK   0x000000ff
#define SPIN_LOCK_LOCK5_MID_H_MID5_REQ5_SHIFT  8
#define SPIN_LOCK_LOCK5_MID_H_MID5_REQ5_MASK   0x0000ff00
#define SPIN_LOCK_LOCK5_MID_H_MID5_REQ6_SHIFT  16
#define SPIN_LOCK_LOCK5_MID_H_MID5_REQ6_MASK   0x00ff0000
#define SPIN_LOCK_LOCK5_MID_H_MID5_REQ7_SHIFT  24
#define SPIN_LOCK_LOCK5_MID_H_MID5_REQ7_MASK   0xff000000
#define SPIN_LOCK_LOCK5_MID_L          0x0044
#define SPIN_LOCK_LOCK5_MID_L_MID5_REQ0_SHIFT  0
#define SPIN_LOCK_LOCK5_MID_L_MID5_REQ0_MASK   0x000000ff
#define SPIN_LOCK_LOCK5_MID_L_MID5_REQ1_SHIFT  8
#define SPIN_LOCK_LOCK5_MID_L_MID5_REQ1_MASK   0x0000ff00
#define SPIN_LOCK_LOCK5_MID_L_MID5_REQ2_SHIFT  16
#define SPIN_LOCK_LOCK5_MID_L_MID5_REQ2_MASK   0x00ff0000
#define SPIN_LOCK_LOCK5_MID_L_MID5_REQ3_SHIFT  24
#define SPIN_LOCK_LOCK5_MID_L_MID5_REQ3_MASK   0xff000000
#define SPIN_LOCK_LOCK6_REQ            0x0048
#define SPIN_LOCK_LOCK6_REQ_MID6_REG_SHIFT     0
#define SPIN_LOCK_LOCK6_REQ_MID6_REG_MASK      0x000000ff
#define SPIN_LOCK_LOCK6_REQ_LOCK6_REQ_SHIFT    8
#define SPIN_LOCK_LOCK6_REQ_LOCK6_CLR_SHIFT    16
#define SPIN_LOCK_LOCK6_MID_H          0x004c
#define SPIN_LOCK_LOCK6_MID_H_MID6_REQ4_SHIFT  0
#define SPIN_LOCK_LOCK6_MID_H_MID6_REQ4_MASK   0x000000ff
#define SPIN_LOCK_LOCK6_MID_H_MID6_REQ5_SHIFT  8
#define SPIN_LOCK_LOCK6_MID_H_MID6_REQ5_MASK   0x0000ff00
#define SPIN_LOCK_LOCK6_MID_H_MID6_REQ6_SHIFT  16
#define SPIN_LOCK_LOCK6_MID_H_MID6_REQ6_MASK   0x00ff0000
#define SPIN_LOCK_LOCK6_MID_H_MID6_REQ7_SHIFT  24
#define SPIN_LOCK_LOCK6_MID_H_MID6_REQ7_MASK   0xff000000
#define SPIN_LOCK_LOCK6_MID_L          0x0050
#define SPIN_LOCK_LOCK6_MID_L_MID6_REQ0_SHIFT  0
#define SPIN_LOCK_LOCK6_MID_L_MID6_REQ0_MASK   0x000000ff
#define SPIN_LOCK_LOCK6_MID_L_MID6_REQ1_SHIFT  8
#define SPIN_LOCK_LOCK6_MID_L_MID6_REQ1_MASK   0x0000ff00
#define SPIN_LOCK_LOCK6_MID_L_MID6_REQ2_SHIFT  16
#define SPIN_LOCK_LOCK6_MID_L_MID6_REQ2_MASK   0x00ff0000
#define SPIN_LOCK_LOCK6_MID_L_MID6_REQ3_SHIFT  24
#define SPIN_LOCK_LOCK6_MID_L_MID6_REQ3_MASK   0xff000000
#define SPIN_LOCK_LOCK7_REQ            0x0054
#define SPIN_LOCK_LOCK7_REQ_MID7_REG_SHIFT     0
#define SPIN_LOCK_LOCK7_REQ_MID7_REG_MASK      0x000000ff
#define SPIN_LOCK_LOCK7_REQ_LOCK7_REQ_SHIFT    8
#define SPIN_LOCK_LOCK7_REQ_LOCK7_CLR_SHIFT    16
#define SPIN_LOCK_LOCK7_MID_H          0x0058
#define SPIN_LOCK_LOCK7_MID_H_MID7_REQ4_SHIFT  0
#define SPIN_LOCK_LOCK7_MID_H_MID7_REQ4_MASK   0x000000ff
#define SPIN_LOCK_LOCK7_MID_H_MID7_REQ5_SHIFT  8
#define SPIN_LOCK_LOCK7_MID_H_MID7_REQ5_MASK   0x0000ff00
#define SPIN_LOCK_LOCK7_MID_H_MID7_REQ6_SHIFT  16
#define SPIN_LOCK_LOCK7_MID_H_MID7_REQ6_MASK   0x00ff0000
#define SPIN_LOCK_LOCK7_MID_H_MID7_REQ7_SHIFT  24
#define SPIN_LOCK_LOCK7_MID_H_MID7_REQ7_MASK   0xff000000
#define SPIN_LOCK_LOCK7_MID_L          0x005c
#define SPIN_LOCK_LOCK7_MID_L_MID7_REQ0_SHIFT  0
#define SPIN_LOCK_LOCK7_MID_L_MID7_REQ0_MASK   0x000000ff
#define SPIN_LOCK_LOCK7_MID_L_MID7_REQ1_SHIFT  8
#define SPIN_LOCK_LOCK7_MID_L_MID7_REQ1_MASK   0x0000ff00
#define SPIN_LOCK_LOCK7_MID_L_MID7_REQ2_SHIFT  16
#define SPIN_LOCK_LOCK7_MID_L_MID7_REQ2_MASK   0x00ff0000
#define SPIN_LOCK_LOCK7_MID_L_MID7_REQ3_SHIFT  24
#define SPIN_LOCK_LOCK7_MID_L_MID7_REQ3_MASK   0xff000000
#define SPIN_LOCK_LOCK8_REQ            0x0060
#define SPIN_LOCK_LOCK8_REQ_MID8_REG_SHIFT     0
#define SPIN_LOCK_LOCK8_REQ_MID8_REG_MASK      0x000000ff
#define SPIN_LOCK_LOCK8_REQ_LOCK8_REQ_SHIFT    8
#define SPIN_LOCK_LOCK8_REQ_LOCK8_CLR_SHIFT    16
#define SPIN_LOCK_LOCK8_MID_H          0x0064
#define SPIN_LOCK_LOCK8_MID_H_MID8_REQ4_SHIFT  0
#define SPIN_LOCK_LOCK8_MID_H_MID8_REQ4_MASK   0x000000ff
#define SPIN_LOCK_LOCK8_MID_H_MID8_REQ5_SHIFT  8
#define SPIN_LOCK_LOCK8_MID_H_MID8_REQ5_MASK   0x0000ff00
#define SPIN_LOCK_LOCK8_MID_H_MID8_REQ6_SHIFT  16
#define SPIN_LOCK_LOCK8_MID_H_MID8_REQ6_MASK   0x00ff0000
#define SPIN_LOCK_LOCK8_MID_H_MID8_REQ7_SHIFT  24
#define SPIN_LOCK_LOCK8_MID_H_MID8_REQ7_MASK   0xff000000
#define SPIN_LOCK_LOCK8_MID_L          0x0068
#define SPIN_LOCK_LOCK8_MID_L_MID8_REQ0_SHIFT  0
#define SPIN_LOCK_LOCK8_MID_L_MID8_REQ0_MASK   0x000000ff
#define SPIN_LOCK_LOCK8_MID_L_MID8_REQ1_SHIFT  8
#define SPIN_LOCK_LOCK8_MID_L_MID8_REQ1_MASK   0x0000ff00
#define SPIN_LOCK_LOCK8_MID_L_MID8_REQ2_SHIFT  16
#define SPIN_LOCK_LOCK8_MID_L_MID8_REQ2_MASK   0x00ff0000
#define SPIN_LOCK_LOCK8_MID_L_MID8_REQ3_SHIFT  24
#define SPIN_LOCK_LOCK8_MID_L_MID8_REQ3_MASK   0xff000000
#define SPIN_LOCK_SPINLOCK_DV          0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int mid0_reg   :  8;
        unsigned int lock0_req  :  8;
        unsigned int lock0_clr  :  8;
        unsigned int reserved_0 :  8;
    } reg;
} spin_lock_lock0_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid0_req4  :  8;
        unsigned int mid0_req5  :  8;
        unsigned int mid0_req6  :  8;
        unsigned int mid0_req7  :  8;
    } reg;
} spin_lock_lock0_mid_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid0_req0  :  8;
        unsigned int mid0_req1  :  8;
        unsigned int mid0_req2  :  8;
        unsigned int mid0_req3  :  8;
    } reg;
} spin_lock_lock0_mid_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid1_reg   :  8;
        unsigned int lock1_req  :  8;
        unsigned int lock1_clr  :  8;
        unsigned int reserved_0 :  8;
    } reg;
} spin_lock_lock1_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid1_req4  :  8;
        unsigned int mid1_req5  :  8;
        unsigned int mid1_req6  :  8;
        unsigned int mid1_req7  :  8;
    } reg;
} spin_lock_lock1_mid_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid1_req0  :  8;
        unsigned int mid1_req1  :  8;
        unsigned int mid1_req2  :  8;
        unsigned int mid1_req3  :  8;
    } reg;
} spin_lock_lock1_mid_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid2_reg   :  8;
        unsigned int lock2_req  :  8;
        unsigned int lock2_clr  :  8;
        unsigned int reserved_0 :  8;
    } reg;
} spin_lock_lock2_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid2_req4  :  8;
        unsigned int mid2_req5  :  8;
        unsigned int mid2_req6  :  8;
        unsigned int mid2_req7  :  8;
    } reg;
} spin_lock_lock2_mid_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid2_req0  :  8;
        unsigned int mid2_req1  :  8;
        unsigned int mid2_req2  :  8;
        unsigned int mid2_req3  :  8;
    } reg;
} spin_lock_lock2_mid_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid3_reg   :  8;
        unsigned int lock3_req  :  8;
        unsigned int lock3_clr  :  8;
        unsigned int reserved_0 :  8;
    } reg;
} spin_lock_lock3_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid3_req4  :  8;
        unsigned int mid3_req5  :  8;
        unsigned int mid3_req6  :  8;
        unsigned int mid3_req7  :  8;
    } reg;
} spin_lock_lock3_mid_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid3_req0  :  8;
        unsigned int mid3_req1  :  8;
        unsigned int mid3_req2  :  8;
        unsigned int mid3_req3  :  8;
    } reg;
} spin_lock_lock3_mid_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid4_reg   :  8;
        unsigned int lock4_req  :  8;
        unsigned int lock4_clr  :  8;
        unsigned int reserved_0 :  8;
    } reg;
} spin_lock_lock4_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid4_req4  :  8;
        unsigned int mid4_req5  :  8;
        unsigned int mid4_req6  :  8;
        unsigned int mid4_req7  :  8;
    } reg;
} spin_lock_lock4_mid_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid4_req0  :  8;
        unsigned int mid4_req1  :  8;
        unsigned int mid4_req2  :  8;
        unsigned int mid4_req3  :  8;
    } reg;
} spin_lock_lock4_mid_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid5_reg   :  8;
        unsigned int lock5_req  :  8;
        unsigned int lock5_clr  :  8;
        unsigned int reserved_0 :  8;
    } reg;
} spin_lock_lock5_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid5_req4  :  8;
        unsigned int mid5_req5  :  8;
        unsigned int mid5_req6  :  8;
        unsigned int mid5_req7  :  8;
    } reg;
} spin_lock_lock5_mid_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid5_req0  :  8;
        unsigned int mid5_req1  :  8;
        unsigned int mid5_req2  :  8;
        unsigned int mid5_req3  :  8;
    } reg;
} spin_lock_lock5_mid_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid6_reg   :  8;
        unsigned int lock6_req  :  8;
        unsigned int lock6_clr  :  8;
        unsigned int reserved_0 :  8;
    } reg;
} spin_lock_lock6_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid6_req4  :  8;
        unsigned int mid6_req5  :  8;
        unsigned int mid6_req6  :  8;
        unsigned int mid6_req7  :  8;
    } reg;
} spin_lock_lock6_mid_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid6_req0  :  8;
        unsigned int mid6_req1  :  8;
        unsigned int mid6_req2  :  8;
        unsigned int mid6_req3  :  8;
    } reg;
} spin_lock_lock6_mid_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid7_reg   :  8;
        unsigned int lock7_req  :  8;
        unsigned int lock7_clr  :  8;
        unsigned int reserved_0 :  8;
    } reg;
} spin_lock_lock7_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid7_req4  :  8;
        unsigned int mid7_req5  :  8;
        unsigned int mid7_req6  :  8;
        unsigned int mid7_req7  :  8;
    } reg;
} spin_lock_lock7_mid_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid7_req0  :  8;
        unsigned int mid7_req1  :  8;
        unsigned int mid7_req2  :  8;
        unsigned int mid7_req3  :  8;
    } reg;
} spin_lock_lock7_mid_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid8_reg   :  8;
        unsigned int lock8_req  :  8;
        unsigned int lock8_clr  :  8;
        unsigned int reserved_0 :  8;
    } reg;
} spin_lock_lock8_req_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid8_req4  :  8;
        unsigned int mid8_req5  :  8;
        unsigned int mid8_req6  :  8;
        unsigned int mid8_req7  :  8;
    } reg;
} spin_lock_lock8_mid_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mid8_req0  :  8;
        unsigned int mid8_req1  :  8;
        unsigned int mid8_req2  :  8;
        unsigned int mid8_req3  :  8;
    } reg;
} spin_lock_lock8_mid_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int spinlock_dv : 32;
    } reg;
} spin_lock_spinlock_dv_t;

#endif
