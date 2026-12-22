/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for service
 *
 */

#ifndef __SERVICE_REGIF_H__
#define __SERVICE_REGIF_H__

#define SERVICE_ERR_SUB_0_ID_COREID            0x0000
#define SERVICE_ERR_SUB_0_ID_COREID_CORETYPEID_SHIFT    0
#define SERVICE_ERR_SUB_0_ID_COREID_CORETYPEID_MASK     0x000000ff
#define SERVICE_ERR_SUB_0_ID_COREID_CORECHECKSUM_SHIFT  8
#define SERVICE_ERR_SUB_0_ID_COREID_CORECHECKSUM_MASK   0xffffff00
#define SERVICE_ERR_SUB_0_ID_REVISIONID        0x0004
#define SERVICE_ERR_SUB_0_ID_REVISIONID_USERID_SHIFT    0
#define SERVICE_ERR_SUB_0_ID_REVISIONID_USERID_MASK     0x000000ff
#define SERVICE_ERR_SUB_0_ID_REVISIONID_FLEXNOCID_SHIFT 8
#define SERVICE_ERR_SUB_0_ID_REVISIONID_FLEXNOCID_MASK  0xffffff00
#define SERVICE_ERR_SUB_0_FAULTEN              0x0008
#define SERVICE_ERR_SUB_0_FAULTEN_FAULTEN_SHIFT         0
#define SERVICE_ERR_SUB_0_FAULTEN_FAULTEN_MASK          0x00000001
#define SERVICE_ERR_SUB_0_ERRVLD               0x000c
#define SERVICE_ERR_SUB_0_ERRVLD_ERRVLD_SHIFT           0
#define SERVICE_ERR_SUB_0_ERRVLD_ERRVLD_MASK            0x00000001
#define SERVICE_ERR_SUB_0_ERRCLR               0x0010
#define SERVICE_ERR_SUB_0_ERRCLR_ERRCLR_SHIFT           0
#define SERVICE_ERR_SUB_0_ERRCLR_ERRCLR_MASK            0x00000001
#define SERVICE_ERR_SUB_0_ERRLOG0              0x0014
#define SERVICE_ERR_SUB_0_ERRLOG0_LOCK_SHIFT            0
#define SERVICE_ERR_SUB_0_ERRLOG0_LOCK_MASK             0x00000001
#define SERVICE_ERR_SUB_0_ERRLOG0_OPC_SHIFT             1
#define SERVICE_ERR_SUB_0_ERRLOG0_OPC_MASK              0x0000001e
#define SERVICE_ERR_SUB_0_ERRLOG0_ERRCODE_SHIFT         8
#define SERVICE_ERR_SUB_0_ERRLOG0_ERRCODE_MASK          0x00000700
#define SERVICE_ERR_SUB_0_ERRLOG0_LEN1_SHIFT            16
#define SERVICE_ERR_SUB_0_ERRLOG0_LEN1_MASK             0x0fff0000
#define SERVICE_ERR_SUB_0_ERRLOG0_FORMAT_SHIFT          31
#define SERVICE_ERR_SUB_0_ERRLOG0_FORMAT_MASK           0x80000000
#define SERVICE_ERR_SUB_0_ERRLOG1              0x0018
#define SERVICE_ERR_SUB_0_ERRLOG1_ERRLOG1_SHIFT         0
#define SERVICE_ERR_SUB_0_ERRLOG1_ERRLOG1_MASK          0x0003ffff
#define SERVICE_ERR_SUB_0_ERRLOG3              0x0020
#define SERVICE_ERR_SUB_0_ERRLOG4              0x0024
#define SERVICE_ERR_SUB_0_ERRLOG4_ERRLOG4_SHIFT         0
#define SERVICE_ERR_SUB_0_ERRLOG4_ERRLOG4_MASK          0x0000007f
#define SERVICE_ERR_SUB_0_ERRLOG5              0x0028
#define SERVICE_ERR_SUB_0_ERRLOG5_ERRLOG5_SHIFT         0
#define SERVICE_ERR_SUB_0_ERRLOG5_ERRLOG5_MASK          0x00003fff
#define SERVICE_ERR_SUB_0_ERRLOG7              0x0030
#define SERVICE_ERR_SUB_0_ERRLOG7_ERRLOG7_SHIFT         0
#define SERVICE_ERR_SUB_0_ERRLOG7_ERRLOG7_MASK          0x00000001
#define SERVICE_ERR_SUB_0_STALLEN              0x004c
#define SERVICE_ERR_SUB_0_STALLEN_STALLEN_SHIFT         0
#define SERVICE_ERR_SUB_0_STALLEN_STALLEN_MASK          0x00000001

typedef union {
    unsigned int val;
    struct {
        unsigned int coretypeid   :  8;
        unsigned int corechecksum : 24;
    } reg;
} service_err_sub_0_id_coreid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int userid     :  8;
        unsigned int flexnocid  : 24;
    } reg;
} service_err_sub_0_id_revisionid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int faulten    :  1;
        unsigned int reserved_0 : 31;
    } reg;
} service_err_sub_0_faulten_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int errvld     :  1;
        unsigned int reserved_0 : 31;
    } reg;
} service_err_sub_0_errvld_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int errclr     :  1;
        unsigned int reserved_0 : 31;
    } reg;
} service_err_sub_0_errclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int lock       :  1;
        unsigned int opc        :  4;
        unsigned int reserved_0 :  3;
        unsigned int errcode    :  3;
        unsigned int reserved_1 :  5;
        unsigned int len1       : 12;
        unsigned int reserved_2 :  3;
        unsigned int format     :  1;
    } reg;
} service_err_sub_0_errlog0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int errlog1    : 18;
        unsigned int reserved_0 : 14;
    } reg;
} service_err_sub_0_errlog1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int errlog3    : 32;
    } reg;
} service_err_sub_0_errlog3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int errlog4    :  7;
        unsigned int reserved_0 : 25;
    } reg;
} service_err_sub_0_errlog4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int errlog5    : 14;
        unsigned int reserved_0 : 18;
    } reg;
} service_err_sub_0_errlog5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int errlog7    :  1;
        unsigned int reserved_0 : 31;
    } reg;
} service_err_sub_0_errlog7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int stallen    :  1;
        unsigned int reserved_0 : 31;
    } reg;
} service_err_sub_0_stallen_t;

#endif
