/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for media2_sid_ssid
 *
 */

#ifndef __MEDIA2_SID_SSID_REGIF_H__
#define __MEDIA2_SID_SSID_REGIF_H__

#define MEDIA2_SID_SSID_ISP_NS_SID                          0x0000
#define MEDIA2_SID_SSID_ISP_NS_SID_ISP_NS_SID0_SHIFT               0
#define MEDIA2_SID_SSID_ISP_NS_SID_ISP_NS_SID0_MASK                0x000000ff
#define MEDIA2_SID_SSID_ISP_NS_SID_ISP_NS_SID1_SHIFT               8
#define MEDIA2_SID_SSID_ISP_NS_SID_ISP_NS_SID1_MASK                0x0000ff00
#define MEDIA2_SID_SSID_ISP_NS_SID_ISP_NS_SID2_SHIFT               16
#define MEDIA2_SID_SSID_ISP_NS_SID_ISP_NS_SID2_MASK                0x00ff0000
#define MEDIA2_SID_SSID_ISP_NS_SID_ISP_NS_SID3_SHIFT               24
#define MEDIA2_SID_SSID_ISP_NS_SID_ISP_NS_SID3_MASK                0xff000000
#define MEDIA2_SID_SSID_ISP_SID_SEL_ENABLE                  0x0010
#define MEDIA2_SID_SSID_ISP_SID_SEL_ENABLE_ISP_SID_SEL_ENABLE_SHIFT 0
#define MEDIA2_SID_SSID_ISP_SID_SEL_ENABLE_ISP_SID_SEL_ENABLE_MASK  0x00000001
#define MEDIA2_SID_SSID_ISP_S_SID                           0x2000
#define MEDIA2_SID_SSID_ISP_S_SID_ISP_S_SID_SHIFT                  0
#define MEDIA2_SID_SSID_ISP_S_SID_ISP_S_SID_MASK                   0x000000ff
#define MEDIA2_SID_SSID_ISP_NS_SSID                         0x4000
#define MEDIA2_SID_SSID_ISP_NS_SSID_ISP_NS_SSID0_SHIFT             0
#define MEDIA2_SID_SSID_ISP_NS_SSID_ISP_NS_SSID0_MASK              0x000000ff
#define MEDIA2_SID_SSID_ISP_NS_SSID_ISP_NS_SSID1_SHIFT             8
#define MEDIA2_SID_SSID_ISP_NS_SSID_ISP_NS_SSID1_MASK              0x0000ff00
#define MEDIA2_SID_SSID_ISP_NS_SSID_ISP_NS_SSID2_SHIFT             16
#define MEDIA2_SID_SSID_ISP_NS_SSID_ISP_NS_SSID2_MASK              0x00ff0000
#define MEDIA2_SID_SSID_ISP_NS_SSID_ISP_NS_SSID3_SHIFT             24
#define MEDIA2_SID_SSID_ISP_NS_SSID_ISP_NS_SSID3_MASK              0xff000000
#define MEDIA2_SID_SSID_ISP_NS_SSIDV                        0x4010
#define MEDIA2_SID_SSID_ISP_NS_SSIDV_ISP_NS_SSIDV0_SHIFT           0
#define MEDIA2_SID_SSID_ISP_NS_SSIDV_ISP_NS_SSIDV0_MASK            0x00000001
#define MEDIA2_SID_SSID_ISP_NS_SSIDV_ISP_NS_SSIDV1_SHIFT           1
#define MEDIA2_SID_SSID_ISP_NS_SSIDV_ISP_NS_SSIDV1_MASK            0x00000002
#define MEDIA2_SID_SSID_ISP_NS_SSIDV_ISP_NS_SSIDV2_SHIFT           2
#define MEDIA2_SID_SSID_ISP_NS_SSIDV_ISP_NS_SSIDV2_MASK            0x00000004
#define MEDIA2_SID_SSID_ISP_NS_SSIDV_ISP_NS_SSIDV3_SHIFT           3
#define MEDIA2_SID_SSID_ISP_NS_SSIDV_ISP_NS_SSIDV3_MASK            0x00000008
#define MEDIA2_SID_SSID_ISP_S_SSID                          0x6000
#define MEDIA2_SID_SSID_ISP_S_SSID_ISP_S_SSID_SHIFT                0
#define MEDIA2_SID_SSID_ISP_S_SSID_ISP_S_SSID_MASK                 0x000000ff
#define MEDIA2_SID_SSID_ISP_S_SSIDV                         0x6010
#define MEDIA2_SID_SSID_ISP_S_SSIDV_ISP_S_SSIDV_SHIFT              0
#define MEDIA2_SID_SSID_ISP_S_SSIDV_ISP_S_SSIDV_MASK               0x00000001
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP0                  0x8000
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP0_VENC_NS_SID00_SHIFT     0
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP0_VENC_NS_SID00_MASK      0x000000ff
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP0_VENC_NS_SID01_SHIFT     8
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP0_VENC_NS_SID01_MASK      0x0000ff00
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP0_VENC_NS_SID02_SHIFT     16
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP0_VENC_NS_SID02_MASK      0x00ff0000
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP0_VENC_NS_SID03_SHIFT     24
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP0_VENC_NS_SID03_MASK      0xff000000
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP1                  0x8004
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP1_VENC_NS_SID10_SHIFT     0
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP1_VENC_NS_SID10_MASK      0x000000ff
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP1_VENC_NS_SID11_SHIFT     8
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP1_VENC_NS_SID11_MASK      0x0000ff00
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP1_VENC_NS_SID12_SHIFT     16
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP1_VENC_NS_SID12_MASK      0x00ff0000
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP1_VENC_NS_SID13_SHIFT     24
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP1_VENC_NS_SID13_MASK      0xff000000
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP2                  0x8008
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP2_VENC_NS_SID20_SHIFT     0
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP2_VENC_NS_SID20_MASK      0x000000ff
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP2_VENC_NS_SID21_SHIFT     8
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP2_VENC_NS_SID21_MASK      0x0000ff00
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP2_VENC_NS_SID22_SHIFT     16
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP2_VENC_NS_SID22_MASK      0x00ff0000
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP2_VENC_NS_SID23_SHIFT     24
#define MEDIA2_SID_SSID_VENC_NS_SID_GROUP2_VENC_NS_SID23_MASK      0xff000000
#define MEDIA2_SID_SSID_VENC_NS_SSID_GROUP0                 0xc000
#define MEDIA2_SID_SSID_VENC_NS_SSID_GROUP0_VENC_NS_SSID00_SHIFT   0
#define MEDIA2_SID_SSID_VENC_NS_SSID_GROUP0_VENC_NS_SSID00_MASK    0x000000ff
#define MEDIA2_SID_SSID_VENC_NS_SSID_GROUP0_VENC_NS_SSID01_SHIFT   8
#define MEDIA2_SID_SSID_VENC_NS_SSID_GROUP0_VENC_NS_SSID01_MASK    0x0000ff00
#define MEDIA2_SID_SSID_VENC_NS_SSID_GROUP1                 0xc004
#define MEDIA2_SID_SSID_VENC_NS_SSID_GROUP1_VENC_NS_SSID10_SHIFT   0
#define MEDIA2_SID_SSID_VENC_NS_SSID_GROUP1_VENC_NS_SSID10_MASK    0x000000ff
#define MEDIA2_SID_SSID_VENC_NS_SSID_GROUP1_VENC_NS_SSID11_SHIFT   8
#define MEDIA2_SID_SSID_VENC_NS_SSID_GROUP1_VENC_NS_SSID11_MASK    0x0000ff00
#define MEDIA2_SID_SSID_VENC_NS_SSID_GROUP2                 0xc008
#define MEDIA2_SID_SSID_VENC_NS_SSID_GROUP2_VENC_NS_SSID20_SHIFT   0
#define MEDIA2_SID_SSID_VENC_NS_SSID_GROUP2_VENC_NS_SSID20_MASK    0x000000ff
#define MEDIA2_SID_SSID_VENC_NS_SSID_GROUP2_VENC_NS_SSID21_SHIFT   8
#define MEDIA2_SID_SSID_VENC_NS_SSID_GROUP2_VENC_NS_SSID21_MASK    0x0000ff00
#define MEDIA2_SID_SSID_VENC_NS_SSIDV_GROUP0                0xc010
#define MEDIA2_SID_SSID_VENC_NS_SSIDV_GROUP0_VENC_NS_SSIDV00_SHIFT 0
#define MEDIA2_SID_SSID_VENC_NS_SSIDV_GROUP0_VENC_NS_SSIDV00_MASK  0x00000001
#define MEDIA2_SID_SSID_VENC_NS_SSIDV_GROUP0_VENC_NS_SSIDV01_SHIFT 1
#define MEDIA2_SID_SSID_VENC_NS_SSIDV_GROUP0_VENC_NS_SSIDV01_MASK  0x00000002
#define MEDIA2_SID_SSID_VENC_NS_SSIDV_GROUP1                0xc014
#define MEDIA2_SID_SSID_VENC_NS_SSIDV_GROUP1_VENC_NS_SSIDV10_SHIFT 0
#define MEDIA2_SID_SSID_VENC_NS_SSIDV_GROUP1_VENC_NS_SSIDV10_MASK  0x00000001
#define MEDIA2_SID_SSID_VENC_NS_SSIDV_GROUP1_VENC_NS_SSIDV11_SHIFT 1
#define MEDIA2_SID_SSID_VENC_NS_SSIDV_GROUP1_VENC_NS_SSIDV11_MASK  0x00000002
#define MEDIA2_SID_SSID_VENC_NS_SSIDV_GROUP2                0xc018
#define MEDIA2_SID_SSID_VENC_NS_SSIDV_GROUP2_VENC_NS_SSIDV20_SHIFT 0
#define MEDIA2_SID_SSID_VENC_NS_SSIDV_GROUP2_VENC_NS_SSIDV20_MASK  0x00000001
#define MEDIA2_SID_SSID_VENC_NS_SSIDV_GROUP2_VENC_NS_SSIDV21_SHIFT 1
#define MEDIA2_SID_SSID_VENC_NS_SSIDV_GROUP2_VENC_NS_SSIDV21_MASK  0x00000002
#define MEDIA2_SID_SSID_VERSION_TAIL                        0xfffc

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_ns_sid0 :  8;
        unsigned int isp_ns_sid1 :  8;
        unsigned int isp_ns_sid2 :  8;
        unsigned int isp_ns_sid3 :  8;
    } reg;
} media2_sid_ssid_isp_ns_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_sid_sel_enable :  1;
        unsigned int reserved_0         : 31;
    } reg;
} media2_sid_ssid_isp_sid_sel_enable_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_s_sid  :  8;
        unsigned int reserved_0 : 24;
    } reg;
} media2_sid_ssid_isp_s_sid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_ns_ssid0 :  8;
        unsigned int isp_ns_ssid1 :  8;
        unsigned int isp_ns_ssid2 :  8;
        unsigned int isp_ns_ssid3 :  8;
    } reg;
} media2_sid_ssid_isp_ns_ssid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_ns_ssidv0 :  1;
        unsigned int isp_ns_ssidv1 :  1;
        unsigned int isp_ns_ssidv2 :  1;
        unsigned int isp_ns_ssidv3 :  1;
        unsigned int reserved_0    : 28;
    } reg;
} media2_sid_ssid_isp_ns_ssidv_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_s_ssid :  8;
        unsigned int reserved_0 : 24;
    } reg;
} media2_sid_ssid_isp_s_ssid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int isp_s_ssidv :  1;
        unsigned int reserved_0  : 31;
    } reg;
} media2_sid_ssid_isp_s_ssidv_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int venc_ns_sid00 :  8;
        unsigned int venc_ns_sid01 :  8;
        unsigned int venc_ns_sid02 :  8;
        unsigned int venc_ns_sid03 :  8;
    } reg;
} media2_sid_ssid_venc_ns_sid_group0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int venc_ns_sid10 :  8;
        unsigned int venc_ns_sid11 :  8;
        unsigned int venc_ns_sid12 :  8;
        unsigned int venc_ns_sid13 :  8;
    } reg;
} media2_sid_ssid_venc_ns_sid_group1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int venc_ns_sid20 :  8;
        unsigned int venc_ns_sid21 :  8;
        unsigned int venc_ns_sid22 :  8;
        unsigned int venc_ns_sid23 :  8;
    } reg;
} media2_sid_ssid_venc_ns_sid_group2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int venc_ns_ssid00 :  8;
        unsigned int venc_ns_ssid01 :  8;
        unsigned int reserved_0     : 16;
    } reg;
} media2_sid_ssid_venc_ns_ssid_group0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int venc_ns_ssid10 :  8;
        unsigned int venc_ns_ssid11 :  8;
        unsigned int reserved_0     : 16;
    } reg;
} media2_sid_ssid_venc_ns_ssid_group1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int venc_ns_ssid20 :  8;
        unsigned int venc_ns_ssid21 :  8;
        unsigned int reserved_0     : 16;
    } reg;
} media2_sid_ssid_venc_ns_ssid_group2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int venc_ns_ssidv00 :  1;
        unsigned int venc_ns_ssidv01 :  1;
        unsigned int reserved_0      : 30;
    } reg;
} media2_sid_ssid_venc_ns_ssidv_group0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int venc_ns_ssidv10 :  1;
        unsigned int venc_ns_ssidv11 :  1;
        unsigned int reserved_0      : 30;
    } reg;
} media2_sid_ssid_venc_ns_ssidv_group1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int venc_ns_ssidv20 :  1;
        unsigned int venc_ns_ssidv21 :  1;
        unsigned int reserved_0      : 30;
    } reg;
} media2_sid_ssid_venc_ns_ssidv_group2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ver_tail   : 32;
    } reg;
} media2_sid_ssid_version_tail_t;

#endif
