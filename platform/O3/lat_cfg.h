/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for lat_cfg
 *
 */

#ifndef __LAT_CFG_REGIF_H__
#define __LAT_CFG_REGIF_H__

#define LAT_CFG_CDE               0x0000
#define LAT_CFG_CDE_CDE_SHIFT              0
#define LAT_CFG_CDE_CDE_MASK               0x00000001
#define LAT_CFG_CFE               0x0004
#define LAT_CFG_CFE_CFE_SHIFT              0
#define LAT_CFG_CFE_CFE_MASK               0x0000ffff
#define LAT_CFG_CTSS              0x0008
#define LAT_CFG_CTSS_CTSS_SHIFT            0
#define LAT_CFG_CTSS_CTSS_MASK             0x0000003f
#define LAT_CFG_CTS               0x000c
#define LAT_CFG_CTS_CTS_SHIFT              0
#define LAT_CFG_CTS_CTS_MASK               0x000000ff
#define LAT_CFG_CTLS              0x0014
#define LAT_CFG_CTLS_CTLS_SHIFT            0
#define LAT_CFG_CTLS_CTLS_MASK             0x00000fff
#define LAT_CFG_CTOSL             0x0020
#define LAT_CFG_CTOSM             0x0024
#define LAT_CFG_CTOSH             0x0028
#define LAT_CFG_CTOSH_CTOSH_SHIFT          0
#define LAT_CFG_CTOSH_CTOSH_MASK           0x00000007
#define LAT_CFG_CTPM              0x0030
#define LAT_CFG_CTPM_CTPS_SHIFT            0
#define LAT_CFG_CTPM_CTPS_MASK             0x000001ff
#define LAT_CFG_CRDS              0x003c
#define LAT_CFG_CRDS_CRDS_SHIFT            0
#define LAT_CFG_CRDS_CRDS_MASK             0x001fffff
#define LAT_CFG_CLE               0x0040
#define LAT_CFG_CLE_CLE_SHIFT              0
#define LAT_CFG_CLE_CLE_MASK               0x00000001
#define LAT_CFG_CLC               0x0044
#define LAT_CFG_CLC_CLC_HIS_SHIFT          0
#define LAT_CFG_CLC_CLC_LAT_SHIFT          1
#define LAT_CFG_CGM0              0x0048
#define LAT_CFG_CGM0_CGM0_SHIFT            0
#define LAT_CFG_CGM0_CGM0_MASK             0x007fffff
#define LAT_CFG_CGM1              0x004c
#define LAT_CFG_CGM1_CGM1_SHIFT            0
#define LAT_CFG_CGM1_CGM1_MASK             0x007fffff
#define LAT_CFG_CGM2              0x0050
#define LAT_CFG_CGM2_CGM2_SHIFT            0
#define LAT_CFG_CGM2_CGM2_MASK             0x007fffff
#define LAT_CFG_CLS               0x0054
#define LAT_CFG_CAS               0x0058
#define LAT_CFG_CAS_CAS_SHIFT              0
#define LAT_CFG_CAS_CAS_MASK               0x003fffff
#define LAT_CFG_CGS0              0x005c
#define LAT_CFG_CGS0_CGS0_SHIFT            0
#define LAT_CFG_CGS0_CGS0_MASK             0x003fffff
#define LAT_CFG_CGS1              0x0060
#define LAT_CFG_CGS1_CGS1_SHIFT            0
#define LAT_CFG_CGS1_CGS1_MASK             0x003fffff
#define LAT_CFG_CGS2              0x0064
#define LAT_CFG_CGS2_CGS2_SHIFT            0
#define LAT_CFG_CGS2_CGS2_MASK             0x003fffff
#define LAT_CFG_CGS3              0x0068
#define LAT_CFG_CGS3_CGS3_SHIFT            0
#define LAT_CFG_CGS3_CGS3_MASK             0x003fffff
#define LAT_CFG_CNT_RSC_EN        0x006c

typedef union {
    unsigned int val;
    struct {
        unsigned int cde        :  1;
        unsigned int reserved_0 : 31;
    } reg;
} lat_cfg_cde_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfe        : 16;
        unsigned int _bm_       : 16;
    } reg;
} lat_cfg_cfe_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctss       :  6;
        unsigned int reserved_0 : 26;
    } reg;
} lat_cfg_ctss_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cts        :  8;
        unsigned int reserved_0 : 24;
    } reg;
} lat_cfg_cts_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctls       : 12;
        unsigned int reserved_0 : 20;
    } reg;
} lat_cfg_ctls_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctosl      : 32;
    } reg;
} lat_cfg_ctosl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctosm      : 32;
    } reg;
} lat_cfg_ctosm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctosh      :  3;
        unsigned int reserved_0 : 29;
    } reg;
} lat_cfg_ctosh_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ctps       :  9;
        unsigned int reserved_0 : 23;
    } reg;
} lat_cfg_ctpm_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int crds       : 21;
        unsigned int reserved_0 : 11;
    } reg;
} lat_cfg_crds_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cle        :  1;
        unsigned int reserved_0 : 31;
    } reg;
} lat_cfg_cle_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int clc_his    :  1;
        unsigned int clc_lat    :  1;
        unsigned int reserved_0 : 30;
    } reg;
} lat_cfg_clc_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cgm0       : 23;
        unsigned int reserved_0 :  9;
    } reg;
} lat_cfg_cgm0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cgm1       : 23;
        unsigned int reserved_0 :  9;
    } reg;
} lat_cfg_cgm1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cgm2       : 23;
        unsigned int reserved_0 :  9;
    } reg;
} lat_cfg_cgm2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cls        : 32;
    } reg;
} lat_cfg_cls_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cas        : 22;
        unsigned int reserved_0 : 10;
    } reg;
} lat_cfg_cas_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cgs0       : 22;
        unsigned int reserved_0 : 10;
    } reg;
} lat_cfg_cgs0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cgs1       : 22;
        unsigned int reserved_0 : 10;
    } reg;
} lat_cfg_cgs1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cgs2       : 22;
        unsigned int reserved_0 : 10;
    } reg;
} lat_cfg_cgs2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cgs3       : 22;
        unsigned int reserved_0 : 10;
    } reg;
} lat_cfg_cgs3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cnt_rsc_en : 32;
    } reg;
} lat_cfg_cnt_rsc_en_t;

#endif
