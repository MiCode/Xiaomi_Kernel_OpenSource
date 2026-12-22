/*
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 *
 * Description: head file for hss2_sctrl
 *
 */

#ifndef __HSS2_SCTRL_REGIF_H__
#define __HSS2_SCTRL_REGIF_H__

#define HSS2_SCTRL_VERSION                                 0x0000
#define HSS2_SCTRL_NSFW_APB_HSS2_TOP_ERR_MID               0x0004
#define HSS2_SCTRL_NSFW_APB_HSS2_TOP_ERR_MID_HSS2_TOP_PERROR_ERROR_SHIFT  0
#define HSS2_SCTRL_NSFW_APB_HSS2_TOP_ERR_MID_HSS2_TOP_PERROR_ERROR_MASK   0x00000001
#define HSS2_SCTRL_NSFW_APB_HSS2_TOP_ERR_MID_HSS2_TOP_PERROR_MID_SHIFT    1
#define HSS2_SCTRL_NSFW_APB_HSS2_TOP_ERR_MID_HSS2_TOP_PERROR_MID_MASK     0x000001fe
#define HSS2_SCTRL_NSFW_APB_HSS2_TOP_ADDR                  0x0008
#define HSS2_SCTRL_NSFW_AHBLITE_SDIO_AHB_ERR_MID           0x000c
#define HSS2_SCTRL_NSFW_AHBLITE_SDIO_AHB_ERR_MID_SDIO_HERROR_ERROR_SHIFT  0
#define HSS2_SCTRL_NSFW_AHBLITE_SDIO_AHB_ERR_MID_SDIO_HERROR_ERROR_MASK   0x00000001
#define HSS2_SCTRL_NSFW_AHBLITE_SDIO_AHB_ERR_MID_SDIO_HERROR_MID_SHIFT    1
#define HSS2_SCTRL_NSFW_AHBLITE_SDIO_AHB_ERR_MID_SDIO_HERROR_MID_MASK     0x000001fe
#define HSS2_SCTRL_NSFW_AHBLITE_SDIO_AHB_ADDR              0x0010
#define HSS2_SCTRL_NSFW_AXI_PCIE0_CTRL_AWERR_MID           0x0014
#define HSS2_SCTRL_NSFW_AXI_PCIE0_CTRL_AWERR_MID_PCIE0_AWERROR_ERROR_SHIFT 0
#define HSS2_SCTRL_NSFW_AXI_PCIE0_CTRL_AWERR_MID_PCIE0_AWERROR_ERROR_MASK  0x00000001
#define HSS2_SCTRL_NSFW_AXI_PCIE0_CTRL_AWERR_MID_PCIE0_AWERROR_MID_SHIFT  1
#define HSS2_SCTRL_NSFW_AXI_PCIE0_CTRL_AWERR_MID_PCIE0_AWERROR_MID_MASK   0x000001fe
#define HSS2_SCTRL_NSFW_AXI_PCIE0_CTRL_AWADDR              0x0018
#define HSS2_SCTRL_NSFW_AXI_PCIE0_CTRL_ARERR_MID           0x001c
#define HSS2_SCTRL_NSFW_AXI_PCIE0_CTRL_ARERR_MID_PCIE0_ARERROR_ERROR_SHIFT 0
#define HSS2_SCTRL_NSFW_AXI_PCIE0_CTRL_ARERR_MID_PCIE0_ARERROR_ERROR_MASK  0x00000001
#define HSS2_SCTRL_NSFW_AXI_PCIE0_CTRL_ARERR_MID_PCIE0_ARERROR_MID_SHIFT  1
#define HSS2_SCTRL_NSFW_AXI_PCIE0_CTRL_ARERR_MID_PCIE0_ARERROR_MID_MASK   0x000001fe
#define HSS2_SCTRL_NSFW_AXI_PCIE0_CTRL_ARADDR              0x0020
#define HSS2_SCTRL_NSFW_AXI_PCIE1_CTRL_AWERR_MID           0x0024
#define HSS2_SCTRL_NSFW_AXI_PCIE1_CTRL_AWERR_MID_PCIE1_AWERROR_ERROR_SHIFT 0
#define HSS2_SCTRL_NSFW_AXI_PCIE1_CTRL_AWERR_MID_PCIE1_AWERROR_ERROR_MASK  0x00000001
#define HSS2_SCTRL_NSFW_AXI_PCIE1_CTRL_AWERR_MID_PCIE1_AWERROR_MID_SHIFT  1
#define HSS2_SCTRL_NSFW_AXI_PCIE1_CTRL_AWERR_MID_PCIE1_AWERROR_MID_MASK   0x000001fe
#define HSS2_SCTRL_NSFW_AXI_PCIE1_CTRL_AWADDR              0x0028
#define HSS2_SCTRL_NSFW_AXI_PCIE1_CTRL_ARERR_MID           0x002c
#define HSS2_SCTRL_NSFW_AXI_PCIE1_CTRL_ARERR_MID_PCIE1_ARERROR_ERROR_SHIFT 0
#define HSS2_SCTRL_NSFW_AXI_PCIE1_CTRL_ARERR_MID_PCIE1_ARERROR_ERROR_MASK  0x00000001
#define HSS2_SCTRL_NSFW_AXI_PCIE1_CTRL_ARERR_MID_PCIE1_ARERROR_MID_SHIFT  1
#define HSS2_SCTRL_NSFW_AXI_PCIE1_CTRL_ARERR_MID_PCIE1_ARERROR_MID_MASK   0x000001fe
#define HSS2_SCTRL_NSFW_AXI_PCIE1_CTRL_ARADDR              0x0030
#define HSS2_SCTRL_NSFW_AXI_PCIE2_CTRL_AWERR_MID           0x0034
#define HSS2_SCTRL_NSFW_AXI_PCIE2_CTRL_AWERR_MID_PCIE2_AWERROR_ERROR_SHIFT 0
#define HSS2_SCTRL_NSFW_AXI_PCIE2_CTRL_AWERR_MID_PCIE2_AWERROR_ERROR_MASK  0x00000001
#define HSS2_SCTRL_NSFW_AXI_PCIE2_CTRL_AWERR_MID_PCIE2_AWERROR_MID_SHIFT  1
#define HSS2_SCTRL_NSFW_AXI_PCIE2_CTRL_AWERR_MID_PCIE2_AWERROR_MID_MASK   0x000001fe
#define HSS2_SCTRL_NSFW_AXI_PCIE2_CTRL_AWADDR              0x0038
#define HSS2_SCTRL_NSFW_AXI_PCIE2_CTRL_ARERR_MID           0x003c
#define HSS2_SCTRL_NSFW_AXI_PCIE2_CTRL_ARERR_MID_PCIE2_ARERROR_ERROR_SHIFT 0
#define HSS2_SCTRL_NSFW_AXI_PCIE2_CTRL_ARERR_MID_PCIE2_ARERROR_ERROR_MASK  0x00000001
#define HSS2_SCTRL_NSFW_AXI_PCIE2_CTRL_ARERR_MID_PCIE2_ARERROR_MID_SHIFT  1
#define HSS2_SCTRL_NSFW_AXI_PCIE2_CTRL_ARERR_MID_PCIE2_ARERROR_MID_MASK   0x000001fe
#define HSS2_SCTRL_NSFW_AXI_PCIE2_CTRL_ARADDR              0x0040
#define HSS2_SCTRL_NSFW_AXI_PCIE3_CTRL_AWERR_MID           0x0044
#define HSS2_SCTRL_NSFW_AXI_PCIE3_CTRL_AWERR_MID_PCIE3_AWERROR_ERROR_SHIFT 0
#define HSS2_SCTRL_NSFW_AXI_PCIE3_CTRL_AWERR_MID_PCIE3_AWERROR_ERROR_MASK  0x00000001
#define HSS2_SCTRL_NSFW_AXI_PCIE3_CTRL_AWERR_MID_PCIE3_AWERROR_MID_SHIFT  1
#define HSS2_SCTRL_NSFW_AXI_PCIE3_CTRL_AWERR_MID_PCIE3_AWERROR_MID_MASK   0x000001fe
#define HSS2_SCTRL_NSFW_AXI_PCIE3_CTRL_AWADDR              0x0048
#define HSS2_SCTRL_NSFW_AXI_PCIE3_CTRL_ARERR_MID           0x004c
#define HSS2_SCTRL_NSFW_AXI_PCIE3_CTRL_ARERR_MID_PCIE3_ARERROR_ERROR_SHIFT 0
#define HSS2_SCTRL_NSFW_AXI_PCIE3_CTRL_ARERR_MID_PCIE3_ARERROR_ERROR_MASK  0x00000001
#define HSS2_SCTRL_NSFW_AXI_PCIE3_CTRL_ARERR_MID_PCIE3_ARERROR_MID_SHIFT  1
#define HSS2_SCTRL_NSFW_AXI_PCIE3_CTRL_ARERR_MID_PCIE3_ARERROR_MID_MASK   0x000001fe
#define HSS2_SCTRL_NSFW_AXI_PCIE3_CTRL_ARADDR              0x0050
#define HSS2_SCTRL_NSFW_CLEAR                              0x0054
#define HSS2_SCTRL_NSFW_CLEAR_NSFW_HSS2_TOP_CLEAR_SHIFT                   0
#define HSS2_SCTRL_NSFW_CLEAR_NSFW_SDIO_CLEAR_SHIFT                       1
#define HSS2_SCTRL_NSFW_CLEAR_NSFW_PCIE0_CLEAR_SHIFT                      2
#define HSS2_SCTRL_NSFW_CLEAR_NSFW_PCIE1_CLEAR_SHIFT                      3
#define HSS2_SCTRL_NSFW_CLEAR_NSFW_PCIE2_CLEAR_SHIFT                      4
#define HSS2_SCTRL_NSFW_CLEAR_NSFW_PCIE3_CLEAR_SHIFT                      5
#define HSS2_SCTRL_PCIE0_SID_MAP_0                         0x80014
#define HSS2_SCTRL_PCIE0_SID_MAP_1                         0x80018
#define HSS2_SCTRL_PCIE0_SID_MAP_2                         0x8001c
#define HSS2_SCTRL_PCIE0_SID_MAP_3                         0x80020
#define HSS2_SCTRL_PCIE0_SID_MAP_4                         0x80024
#define HSS2_SCTRL_PCIE0_SID_MAP_5                         0x80028
#define HSS2_SCTRL_PCIE0_SID_MAP_6                         0x8002c
#define HSS2_SCTRL_PCIE0_SID_MAP_7                         0x80030
#define HSS2_SCTRL_PCIE0_SID_MAP_8                         0x80034
#define HSS2_SCTRL_PCIE0_SID_MAP_9                         0x80038
#define HSS2_SCTRL_PCIE0_SID_MAP_10                        0x8003c
#define HSS2_SCTRL_PCIE0_SID_MAP_11                        0x80040
#define HSS2_SCTRL_PCIE0_SID_MAP_12                        0x80044
#define HSS2_SCTRL_PCIE0_SID_MAP_13                        0x80048
#define HSS2_SCTRL_PCIE0_SID_MAP_14                        0x8004c
#define HSS2_SCTRL_PCIE0_SID_MAP_15                        0x80050
#define HSS2_SCTRL_PCIE0_SID_MAP_16                        0x80054
#define HSS2_SCTRL_PCIE0_SID_MAP_17                        0x80058
#define HSS2_SCTRL_PCIE0_SID_MAP_18                        0x8005c
#define HSS2_SCTRL_PCIE0_SID_MAP_19                        0x80060
#define HSS2_SCTRL_PCIE0_SID_MAP_20                        0x80064
#define HSS2_SCTRL_PCIE0_SID_MAP_21                        0x80068
#define HSS2_SCTRL_PCIE0_SID_MAP_22                        0x8006c
#define HSS2_SCTRL_PCIE0_SID_MAP_23                        0x80070
#define HSS2_SCTRL_PCIE0_SID_MAP_24                        0x80074
#define HSS2_SCTRL_PCIE0_SID_MAP_25                        0x80078
#define HSS2_SCTRL_PCIE0_SID_MAP_26                        0x8007c
#define HSS2_SCTRL_PCIE0_SID_MAP_27                        0x80080
#define HSS2_SCTRL_PCIE0_SID_MAP_28                        0x80084
#define HSS2_SCTRL_PCIE0_SID_MAP_29                        0x80088
#define HSS2_SCTRL_PCIE0_SID_MAP_30                        0x8008c
#define HSS2_SCTRL_PCIE0_SID_MAP_31                        0x80090
#define HSS2_SCTRL_PCIE0_SID_MAP_32                        0x80094
#define HSS2_SCTRL_PCIE0_SID_MAP_33                        0x80098
#define HSS2_SCTRL_PCIE0_SID_MAP_34                        0x8009c
#define HSS2_SCTRL_PCIE0_SID_MAP_35                        0x800a0
#define HSS2_SCTRL_PCIE0_SID_MAP_36                        0x800a4
#define HSS2_SCTRL_PCIE0_SID_MAP_37                        0x800a8
#define HSS2_SCTRL_PCIE0_SID_MAP_38                        0x800ac
#define HSS2_SCTRL_PCIE0_SID_MAP_39                        0x800b0
#define HSS2_SCTRL_PCIE0_SID_MAP_40                        0x800b4
#define HSS2_SCTRL_PCIE0_SID_MAP_41                        0x800b8
#define HSS2_SCTRL_PCIE0_SID_MAP_42                        0x800bc
#define HSS2_SCTRL_PCIE0_SID_MAP_43                        0x800c0
#define HSS2_SCTRL_PCIE0_SID_MAP_44                        0x800c4
#define HSS2_SCTRL_PCIE0_SID_MAP_45                        0x800c8
#define HSS2_SCTRL_PCIE0_SID_MAP_46                        0x800cc
#define HSS2_SCTRL_PCIE0_SID_MAP_47                        0x800d0
#define HSS2_SCTRL_PCIE0_SID_MAP_48                        0x800d4
#define HSS2_SCTRL_PCIE0_SID_MAP_49                        0x800d8
#define HSS2_SCTRL_PCIE0_SID_MAP_50                        0x800dc
#define HSS2_SCTRL_PCIE0_SID_MAP_51                        0x800e0
#define HSS2_SCTRL_PCIE0_SID_MAP_52                        0x800e4
#define HSS2_SCTRL_PCIE0_SID_MAP_53                        0x800e8
#define HSS2_SCTRL_PCIE0_SID_MAP_54                        0x800ec
#define HSS2_SCTRL_PCIE0_SID_MAP_55                        0x800f0
#define HSS2_SCTRL_PCIE0_SID_MAP_56                        0x800f4
#define HSS2_SCTRL_PCIE0_SID_MAP_57                        0x800f8
#define HSS2_SCTRL_PCIE0_SID_MAP_58                        0x800fc
#define HSS2_SCTRL_PCIE0_SID_MAP_59                        0x80100
#define HSS2_SCTRL_PCIE0_SID_MAP_60                        0x80104
#define HSS2_SCTRL_PCIE0_SID_MAP_61                        0x80108
#define HSS2_SCTRL_PCIE0_SID_MAP_62                        0x8010c
#define HSS2_SCTRL_PCIE0_SID_MAP_63                        0x80110
#define HSS2_SCTRL_PCIE1_SID_MAP_0                         0x80114
#define HSS2_SCTRL_PCIE1_SID_MAP_1                         0x80118
#define HSS2_SCTRL_PCIE1_SID_MAP_2                         0x8011c
#define HSS2_SCTRL_PCIE1_SID_MAP_3                         0x80120
#define HSS2_SCTRL_PCIE1_SID_MAP_4                         0x80124
#define HSS2_SCTRL_PCIE1_SID_MAP_5                         0x80128
#define HSS2_SCTRL_PCIE1_SID_MAP_6                         0x8012c
#define HSS2_SCTRL_PCIE1_SID_MAP_7                         0x80130
#define HSS2_SCTRL_PCIE1_SID_MAP_8                         0x80134
#define HSS2_SCTRL_PCIE1_SID_MAP_9                         0x80138
#define HSS2_SCTRL_PCIE1_SID_MAP_10                        0x8013c
#define HSS2_SCTRL_PCIE1_SID_MAP_11                        0x80140
#define HSS2_SCTRL_PCIE1_SID_MAP_12                        0x80144
#define HSS2_SCTRL_PCIE1_SID_MAP_13                        0x80148
#define HSS2_SCTRL_PCIE1_SID_MAP_14                        0x8014c
#define HSS2_SCTRL_PCIE1_SID_MAP_15                        0x80150
#define HSS2_SCTRL_PCIE1_SID_MAP_16                        0x80154
#define HSS2_SCTRL_PCIE1_SID_MAP_17                        0x80158
#define HSS2_SCTRL_PCIE1_SID_MAP_18                        0x8015c
#define HSS2_SCTRL_PCIE1_SID_MAP_19                        0x80160
#define HSS2_SCTRL_PCIE1_SID_MAP_20                        0x80164
#define HSS2_SCTRL_PCIE1_SID_MAP_21                        0x80168
#define HSS2_SCTRL_PCIE1_SID_MAP_22                        0x8016c
#define HSS2_SCTRL_PCIE1_SID_MAP_23                        0x80170
#define HSS2_SCTRL_PCIE1_SID_MAP_24                        0x80174
#define HSS2_SCTRL_PCIE1_SID_MAP_25                        0x80178
#define HSS2_SCTRL_PCIE1_SID_MAP_26                        0x8017c
#define HSS2_SCTRL_PCIE1_SID_MAP_27                        0x80180
#define HSS2_SCTRL_PCIE1_SID_MAP_28                        0x80184
#define HSS2_SCTRL_PCIE1_SID_MAP_29                        0x80188
#define HSS2_SCTRL_PCIE1_SID_MAP_30                        0x8018c
#define HSS2_SCTRL_PCIE1_SID_MAP_31                        0x80190
#define HSS2_SCTRL_PCIE1_SID_MAP_32                        0x80194
#define HSS2_SCTRL_PCIE1_SID_MAP_33                        0x80198
#define HSS2_SCTRL_PCIE1_SID_MAP_34                        0x8019c
#define HSS2_SCTRL_PCIE1_SID_MAP_35                        0x801a0
#define HSS2_SCTRL_PCIE1_SID_MAP_36                        0x801a4
#define HSS2_SCTRL_PCIE1_SID_MAP_37                        0x801a8
#define HSS2_SCTRL_PCIE1_SID_MAP_38                        0x801ac
#define HSS2_SCTRL_PCIE1_SID_MAP_39                        0x801b0
#define HSS2_SCTRL_PCIE1_SID_MAP_40                        0x801b4
#define HSS2_SCTRL_PCIE1_SID_MAP_41                        0x801b8
#define HSS2_SCTRL_PCIE1_SID_MAP_42                        0x801bc
#define HSS2_SCTRL_PCIE1_SID_MAP_43                        0x801c0
#define HSS2_SCTRL_PCIE1_SID_MAP_44                        0x801c4
#define HSS2_SCTRL_PCIE1_SID_MAP_45                        0x801c8
#define HSS2_SCTRL_PCIE1_SID_MAP_46                        0x801cc
#define HSS2_SCTRL_PCIE1_SID_MAP_47                        0x801d0
#define HSS2_SCTRL_PCIE1_SID_MAP_48                        0x801d4
#define HSS2_SCTRL_PCIE1_SID_MAP_49                        0x801d8
#define HSS2_SCTRL_PCIE1_SID_MAP_50                        0x801dc
#define HSS2_SCTRL_PCIE1_SID_MAP_51                        0x801e0
#define HSS2_SCTRL_PCIE1_SID_MAP_52                        0x801e4
#define HSS2_SCTRL_PCIE1_SID_MAP_53                        0x801e8
#define HSS2_SCTRL_PCIE1_SID_MAP_54                        0x801ec
#define HSS2_SCTRL_PCIE1_SID_MAP_55                        0x801f0
#define HSS2_SCTRL_PCIE1_SID_MAP_56                        0x801f4
#define HSS2_SCTRL_PCIE1_SID_MAP_57                        0x801f8
#define HSS2_SCTRL_PCIE1_SID_MAP_58                        0x801fc
#define HSS2_SCTRL_PCIE1_SID_MAP_59                        0x80200
#define HSS2_SCTRL_PCIE1_SID_MAP_60                        0x80204
#define HSS2_SCTRL_PCIE1_SID_MAP_61                        0x80208
#define HSS2_SCTRL_PCIE1_SID_MAP_62                        0x8020c
#define HSS2_SCTRL_PCIE1_SID_MAP_63                        0x80210
#define HSS2_SCTRL_PCIE2_SID_MAP_0                         0x80214
#define HSS2_SCTRL_PCIE2_SID_MAP_1                         0x80218
#define HSS2_SCTRL_PCIE2_SID_MAP_2                         0x8021c
#define HSS2_SCTRL_PCIE2_SID_MAP_3                         0x80220
#define HSS2_SCTRL_PCIE2_SID_MAP_4                         0x80224
#define HSS2_SCTRL_PCIE2_SID_MAP_5                         0x80228
#define HSS2_SCTRL_PCIE2_SID_MAP_6                         0x8022c
#define HSS2_SCTRL_PCIE2_SID_MAP_7                         0x80230
#define HSS2_SCTRL_PCIE2_SID_MAP_8                         0x80234
#define HSS2_SCTRL_PCIE2_SID_MAP_9                         0x80238
#define HSS2_SCTRL_PCIE2_SID_MAP_10                        0x8023c
#define HSS2_SCTRL_PCIE2_SID_MAP_11                        0x80240
#define HSS2_SCTRL_PCIE2_SID_MAP_12                        0x80244
#define HSS2_SCTRL_PCIE2_SID_MAP_13                        0x80248
#define HSS2_SCTRL_PCIE2_SID_MAP_14                        0x8024c
#define HSS2_SCTRL_PCIE2_SID_MAP_15                        0x80250
#define HSS2_SCTRL_PCIE2_SID_MAP_16                        0x80254
#define HSS2_SCTRL_PCIE2_SID_MAP_17                        0x80258
#define HSS2_SCTRL_PCIE2_SID_MAP_18                        0x8025c
#define HSS2_SCTRL_PCIE2_SID_MAP_19                        0x80260
#define HSS2_SCTRL_PCIE2_SID_MAP_20                        0x80264
#define HSS2_SCTRL_PCIE2_SID_MAP_21                        0x80268
#define HSS2_SCTRL_PCIE2_SID_MAP_22                        0x8026c
#define HSS2_SCTRL_PCIE2_SID_MAP_23                        0x80270
#define HSS2_SCTRL_PCIE2_SID_MAP_24                        0x80274
#define HSS2_SCTRL_PCIE2_SID_MAP_25                        0x80278
#define HSS2_SCTRL_PCIE2_SID_MAP_26                        0x8027c
#define HSS2_SCTRL_PCIE2_SID_MAP_27                        0x80280
#define HSS2_SCTRL_PCIE2_SID_MAP_28                        0x80284
#define HSS2_SCTRL_PCIE2_SID_MAP_29                        0x80288
#define HSS2_SCTRL_PCIE2_SID_MAP_30                        0x8028c
#define HSS2_SCTRL_PCIE2_SID_MAP_31                        0x80290
#define HSS2_SCTRL_PCIE2_SID_MAP_32                        0x80294
#define HSS2_SCTRL_PCIE2_SID_MAP_33                        0x80298
#define HSS2_SCTRL_PCIE2_SID_MAP_34                        0x8029c
#define HSS2_SCTRL_PCIE2_SID_MAP_35                        0x802a0
#define HSS2_SCTRL_PCIE2_SID_MAP_36                        0x802a4
#define HSS2_SCTRL_PCIE2_SID_MAP_37                        0x802a8
#define HSS2_SCTRL_PCIE2_SID_MAP_38                        0x802ac
#define HSS2_SCTRL_PCIE2_SID_MAP_39                        0x802b0
#define HSS2_SCTRL_PCIE2_SID_MAP_40                        0x802b4
#define HSS2_SCTRL_PCIE2_SID_MAP_41                        0x802b8
#define HSS2_SCTRL_PCIE2_SID_MAP_42                        0x802bc
#define HSS2_SCTRL_PCIE2_SID_MAP_43                        0x802c0
#define HSS2_SCTRL_PCIE2_SID_MAP_44                        0x802c4
#define HSS2_SCTRL_PCIE2_SID_MAP_45                        0x802c8
#define HSS2_SCTRL_PCIE2_SID_MAP_46                        0x802cc
#define HSS2_SCTRL_PCIE2_SID_MAP_47                        0x802d0
#define HSS2_SCTRL_PCIE2_SID_MAP_48                        0x802d4
#define HSS2_SCTRL_PCIE2_SID_MAP_49                        0x802d8
#define HSS2_SCTRL_PCIE2_SID_MAP_50                        0x802dc
#define HSS2_SCTRL_PCIE2_SID_MAP_51                        0x802e0
#define HSS2_SCTRL_PCIE2_SID_MAP_52                        0x802e4
#define HSS2_SCTRL_PCIE2_SID_MAP_53                        0x802e8
#define HSS2_SCTRL_PCIE2_SID_MAP_54                        0x802ec
#define HSS2_SCTRL_PCIE2_SID_MAP_55                        0x802f0
#define HSS2_SCTRL_PCIE2_SID_MAP_56                        0x802f4
#define HSS2_SCTRL_PCIE2_SID_MAP_57                        0x802f8
#define HSS2_SCTRL_PCIE2_SID_MAP_58                        0x802fc
#define HSS2_SCTRL_PCIE2_SID_MAP_59                        0x80300
#define HSS2_SCTRL_PCIE2_SID_MAP_60                        0x80304
#define HSS2_SCTRL_PCIE2_SID_MAP_61                        0x80308
#define HSS2_SCTRL_PCIE2_SID_MAP_62                        0x8030c
#define HSS2_SCTRL_PCIE2_SID_MAP_63                        0x80310
#define HSS2_SCTRL_PCIE3_SID_MAP_0                         0x80314
#define HSS2_SCTRL_PCIE3_SID_MAP_1                         0x80318
#define HSS2_SCTRL_PCIE3_SID_MAP_2                         0x8031c
#define HSS2_SCTRL_PCIE3_SID_MAP_3                         0x80320
#define HSS2_SCTRL_PCIE3_SID_MAP_4                         0x80324
#define HSS2_SCTRL_PCIE3_SID_MAP_5                         0x80328
#define HSS2_SCTRL_PCIE3_SID_MAP_6                         0x8032c
#define HSS2_SCTRL_PCIE3_SID_MAP_7                         0x80330
#define HSS2_SCTRL_PCIE3_SID_MAP_8                         0x80334
#define HSS2_SCTRL_PCIE3_SID_MAP_9                         0x80338
#define HSS2_SCTRL_PCIE3_SID_MAP_10                        0x8033c
#define HSS2_SCTRL_PCIE3_SID_MAP_11                        0x80340
#define HSS2_SCTRL_PCIE3_SID_MAP_12                        0x80344
#define HSS2_SCTRL_PCIE3_SID_MAP_13                        0x80348
#define HSS2_SCTRL_PCIE3_SID_MAP_14                        0x8034c
#define HSS2_SCTRL_PCIE3_SID_MAP_15                        0x80350
#define HSS2_SCTRL_PCIE3_SID_MAP_16                        0x80354
#define HSS2_SCTRL_PCIE3_SID_MAP_17                        0x80358
#define HSS2_SCTRL_PCIE3_SID_MAP_18                        0x8035c
#define HSS2_SCTRL_PCIE3_SID_MAP_19                        0x80360
#define HSS2_SCTRL_PCIE3_SID_MAP_20                        0x80364
#define HSS2_SCTRL_PCIE3_SID_MAP_21                        0x80368
#define HSS2_SCTRL_PCIE3_SID_MAP_22                        0x8036c
#define HSS2_SCTRL_PCIE3_SID_MAP_23                        0x80370
#define HSS2_SCTRL_PCIE3_SID_MAP_24                        0x80374
#define HSS2_SCTRL_PCIE3_SID_MAP_25                        0x80378
#define HSS2_SCTRL_PCIE3_SID_MAP_26                        0x8037c
#define HSS2_SCTRL_PCIE3_SID_MAP_27                        0x80380
#define HSS2_SCTRL_PCIE3_SID_MAP_28                        0x80384
#define HSS2_SCTRL_PCIE3_SID_MAP_29                        0x80388
#define HSS2_SCTRL_PCIE3_SID_MAP_30                        0x8038c
#define HSS2_SCTRL_PCIE3_SID_MAP_31                        0x80390
#define HSS2_SCTRL_PCIE3_SID_MAP_32                        0x80394
#define HSS2_SCTRL_PCIE3_SID_MAP_33                        0x80398
#define HSS2_SCTRL_PCIE3_SID_MAP_34                        0x8039c
#define HSS2_SCTRL_PCIE3_SID_MAP_35                        0x803a0
#define HSS2_SCTRL_PCIE3_SID_MAP_36                        0x803a4
#define HSS2_SCTRL_PCIE3_SID_MAP_37                        0x803a8
#define HSS2_SCTRL_PCIE3_SID_MAP_38                        0x803ac
#define HSS2_SCTRL_PCIE3_SID_MAP_39                        0x803b0
#define HSS2_SCTRL_PCIE3_SID_MAP_40                        0x803b4
#define HSS2_SCTRL_PCIE3_SID_MAP_41                        0x803b8
#define HSS2_SCTRL_PCIE3_SID_MAP_42                        0x803bc
#define HSS2_SCTRL_PCIE3_SID_MAP_43                        0x803c0
#define HSS2_SCTRL_PCIE3_SID_MAP_44                        0x803c4
#define HSS2_SCTRL_PCIE3_SID_MAP_45                        0x803c8
#define HSS2_SCTRL_PCIE3_SID_MAP_46                        0x803cc
#define HSS2_SCTRL_PCIE3_SID_MAP_47                        0x803d0
#define HSS2_SCTRL_PCIE3_SID_MAP_48                        0x803d4
#define HSS2_SCTRL_PCIE3_SID_MAP_49                        0x803d8
#define HSS2_SCTRL_PCIE3_SID_MAP_50                        0x803dc
#define HSS2_SCTRL_PCIE3_SID_MAP_51                        0x803e0
#define HSS2_SCTRL_PCIE3_SID_MAP_52                        0x803e4
#define HSS2_SCTRL_PCIE3_SID_MAP_53                        0x803e8
#define HSS2_SCTRL_PCIE3_SID_MAP_54                        0x803ec
#define HSS2_SCTRL_PCIE3_SID_MAP_55                        0x803f0
#define HSS2_SCTRL_PCIE3_SID_MAP_56                        0x803f4
#define HSS2_SCTRL_PCIE3_SID_MAP_57                        0x803f8
#define HSS2_SCTRL_PCIE3_SID_MAP_58                        0x803fc
#define HSS2_SCTRL_PCIE3_SID_MAP_59                        0x80400
#define HSS2_SCTRL_PCIE3_SID_MAP_60                        0x80404
#define HSS2_SCTRL_PCIE3_SID_MAP_61                        0x80408
#define HSS2_SCTRL_PCIE3_SID_MAP_62                        0x8040c
#define HSS2_SCTRL_PCIE3_SID_MAP_63                        0x80410
#define HSS2_SCTRL_SMMU_TBU4                               0x80414
#define HSS2_SCTRL_SMMU_TBU4_SMMU_TBU4_ARMMUSID_S_SHIFT                   0
#define HSS2_SCTRL_SMMU_TBU4_SMMU_TBU4_ARMMUSID_S_MASK                    0x000000ff
#define HSS2_SCTRL_SMMU_TBU4_SMMU_TBU4_AWMMUSID_S_SHIFT                   8
#define HSS2_SCTRL_SMMU_TBU4_SMMU_TBU4_AWMMUSID_S_MASK                    0x0000ff00
#define HSS2_SCTRL_TBU0_SSID                               0x84000
#define HSS2_SCTRL_TBU0_SSID_TBU0_ARSSID_SHIFT                            0
#define HSS2_SCTRL_TBU0_SSID_TBU0_ARSSID_MASK                             0x000000ff
#define HSS2_SCTRL_TBU0_SSID_TBU0_ARSSIDV_S_SHIFT                         8
#define HSS2_SCTRL_TBU0_SSID_TBU0_ARSSIDV_S_MASK                          0x00000100
#define HSS2_SCTRL_TBU0_SSID_TBU0_AWSSID_SHIFT                            9
#define HSS2_SCTRL_TBU0_SSID_TBU0_AWSSID_MASK                             0x0001fe00
#define HSS2_SCTRL_TBU0_SSID_TBU0_AWSSIDV_S_SHIFT                         17
#define HSS2_SCTRL_TBU0_SSID_TBU0_AWSSIDV_S_MASK                          0x00020000
#define HSS2_SCTRL_TBU1_SSID                               0x84004
#define HSS2_SCTRL_TBU1_SSID_TBU1_ARSSID_SHIFT                            0
#define HSS2_SCTRL_TBU1_SSID_TBU1_ARSSID_MASK                             0x000000ff
#define HSS2_SCTRL_TBU1_SSID_TBU1_ARSSIDV_S_SHIFT                         8
#define HSS2_SCTRL_TBU1_SSID_TBU1_ARSSIDV_S_MASK                          0x00000100
#define HSS2_SCTRL_TBU1_SSID_TBU1_AWSSID_SHIFT                            9
#define HSS2_SCTRL_TBU1_SSID_TBU1_AWSSID_MASK                             0x0001fe00
#define HSS2_SCTRL_TBU1_SSID_TBU1_AWSSIDV_S_SHIFT                         17
#define HSS2_SCTRL_TBU1_SSID_TBU1_AWSSIDV_S_MASK                          0x00020000
#define HSS2_SCTRL_TBU2_SSID                               0x84008
#define HSS2_SCTRL_TBU2_SSID_TBU2_ARSSID_SHIFT                            0
#define HSS2_SCTRL_TBU2_SSID_TBU2_ARSSID_MASK                             0x000000ff
#define HSS2_SCTRL_TBU2_SSID_TBU2_ARSSIDV_S_SHIFT                         8
#define HSS2_SCTRL_TBU2_SSID_TBU2_ARSSIDV_S_MASK                          0x00000100
#define HSS2_SCTRL_TBU2_SSID_TBU2_AWSSID_SHIFT                            9
#define HSS2_SCTRL_TBU2_SSID_TBU2_AWSSID_MASK                             0x0001fe00
#define HSS2_SCTRL_TBU2_SSID_TBU2_AWSSIDV_S_SHIFT                         17
#define HSS2_SCTRL_TBU2_SSID_TBU2_AWSSIDV_S_MASK                          0x00020000
#define HSS2_SCTRL_TBU3_SSID                               0x8400c
#define HSS2_SCTRL_TBU3_SSID_TBU3_ARSSID_SHIFT                            0
#define HSS2_SCTRL_TBU3_SSID_TBU3_ARSSID_MASK                             0x000000ff
#define HSS2_SCTRL_TBU3_SSID_TBU3_ARSSIDV_S_SHIFT                         8
#define HSS2_SCTRL_TBU3_SSID_TBU3_ARSSIDV_S_MASK                          0x00000100
#define HSS2_SCTRL_TBU3_SSID_TBU3_AWSSID_SHIFT                            9
#define HSS2_SCTRL_TBU3_SSID_TBU3_AWSSID_MASK                             0x0001fe00
#define HSS2_SCTRL_TBU3_SSID_TBU3_AWSSIDV_S_SHIFT                         17
#define HSS2_SCTRL_TBU3_SSID_TBU3_AWSSIDV_S_MASK                          0x00020000
#define HSS2_SCTRL_TBU4_SSID                               0x84010
#define HSS2_SCTRL_TBU4_SSID_TBU4_ARSSID_SHIFT                            0
#define HSS2_SCTRL_TBU4_SSID_TBU4_ARSSID_MASK                             0x000000ff
#define HSS2_SCTRL_TBU4_SSID_TBU4_ARSSIDV_S_SHIFT                         8
#define HSS2_SCTRL_TBU4_SSID_TBU4_ARSSIDV_S_MASK                          0x00000100
#define HSS2_SCTRL_TBU4_SSID_TBU4_AWSSID_SHIFT                            9
#define HSS2_SCTRL_TBU4_SSID_TBU4_AWSSID_MASK                             0x0001fe00
#define HSS2_SCTRL_TBU4_SSID_TBU4_AWSSIDV_S_SHIFT                         17
#define HSS2_SCTRL_TBU4_SSID_TBU4_AWSSIDV_S_MASK                          0x00020000
#define HSS2_SCTRL_PERF_GATE_BYPASS                        0x89000
#define HSS2_SCTRL_PERF_GATE_BYPASS_PCIE0_PERF_GATE_BYPASS_SHIFT          0
#define HSS2_SCTRL_PERF_GATE_BYPASS_PCIE0_PERF_GATE_BYPASS_MASK           0x00000001
#define HSS2_SCTRL_PERF_GATE_BYPASS_PCIE1_PERF_GATE_BYPASS_SHIFT          1
#define HSS2_SCTRL_PERF_GATE_BYPASS_PCIE1_PERF_GATE_BYPASS_MASK           0x00000002
#define HSS2_SCTRL_PERF_GATE_BYPASS_PCIE2_PERF_GATE_BYPASS_SHIFT          2
#define HSS2_SCTRL_PERF_GATE_BYPASS_PCIE2_PERF_GATE_BYPASS_MASK           0x00000004
#define HSS2_SCTRL_PERF_GATE_BYPASS_PCIE3_PERF_GATE_BYPASS_SHIFT          3
#define HSS2_SCTRL_PERF_GATE_BYPASS_PCIE3_PERF_GATE_BYPASS_MASK           0x00000008
#define HSS2_SCTRL_PERF_GATE_BYPASS_TCU_PERF_GATE_BYPASS_SHIFT            4
#define HSS2_SCTRL_PERF_GATE_BYPASS_TCU_PERF_GATE_BYPASS_MASK             0x00000010
#define HSS2_SCTRL_PERF_IDLE_FLAG                          0x89004
#define HSS2_SCTRL_PERF_IDLE_FLAG_PCIE0_PERF_IDLEFLAG_SHIFT               0
#define HSS2_SCTRL_PERF_IDLE_FLAG_PCIE0_PERF_IDLEFLAG_MASK                0x00000001
#define HSS2_SCTRL_PERF_IDLE_FLAG_PCIE1_PERF_IDLEFLAG_SHIFT               1
#define HSS2_SCTRL_PERF_IDLE_FLAG_PCIE1_PERF_IDLEFLAG_MASK                0x00000002
#define HSS2_SCTRL_PERF_IDLE_FLAG_PCIE2_PERF_IDLEFLAG_SHIFT               2
#define HSS2_SCTRL_PERF_IDLE_FLAG_PCIE2_PERF_IDLEFLAG_MASK                0x00000004
#define HSS2_SCTRL_PERF_IDLE_FLAG_PCIE3_PERF_IDLEFLAG_SHIFT               3
#define HSS2_SCTRL_PERF_IDLE_FLAG_PCIE3_PERF_IDLEFLAG_MASK                0x00000008
#define HSS2_SCTRL_PERF_IDLE_FLAG_TCU_PERF_IDLEFLAG_SHIFT                 4
#define HSS2_SCTRL_PERF_IDLE_FLAG_TCU_PERF_IDLEFLAG_MASK                  0x00000010
#define HSS2_SCTRL_HSS2_CTRL_BUS_LOW                       0x8900c
#define HSS2_SCTRL_HSS2_CTRL_BUS_MIDDLE                    0x89010
#define HSS2_SCTRL_HSS2_CTRL_BUS_HIGH                      0x89014
#define HSS2_SCTRL_HSS2_TESTPIN_SEL                        0x89018
#define HSS2_SCTRL_HSS2_TESTPIN_SEL_HSS2_TESTPIN_SEL_SHIFT                0
#define HSS2_SCTRL_HSS2_TESTPIN_SEL_HSS2_TESTPIN_SEL_MASK                 0x000000ff
#define HSS2_SCTRL_SDIO_DEBUG_RO                           0x8901c
#define HSS2_SCTRL_HSS2_DOZE_MASK                          0x89020
#define HSS2_SCTRL_HSS2_DOZE_MASK_SDIO_DOZE1_MASK_SHIFT                   0
#define HSS2_SCTRL_HSS2_DOZE_MASK_SDIO_DOZE1_MASK_MASK                    0x00000001
#define HSS2_SCTRL_HSS2_DOZE_MASK_PCIE0_DOZE1_MASK_SHIFT                  1
#define HSS2_SCTRL_HSS2_DOZE_MASK_PCIE0_DOZE1_MASK_MASK                   0x00000002
#define HSS2_SCTRL_HSS2_DOZE_MASK_PCIE1_DOZE1_MASK_SHIFT                  2
#define HSS2_SCTRL_HSS2_DOZE_MASK_PCIE1_DOZE1_MASK_MASK                   0x00000004
#define HSS2_SCTRL_HSS2_DOZE_MASK_PCIE2_DOZE1_MASK_SHIFT                  3
#define HSS2_SCTRL_HSS2_DOZE_MASK_PCIE2_DOZE1_MASK_MASK                   0x00000008
#define HSS2_SCTRL_HSS2_DOZE_MASK_PCIE3_DOZE1_MASK_SHIFT                  4
#define HSS2_SCTRL_HSS2_DOZE_MASK_PCIE3_DOZE1_MASK_MASK                   0x00000010
#define HSS2_SCTRL_HSS2_DOZE_MASK_PCIE4_DOZE1_MASK_SHIFT                  5
#define HSS2_SCTRL_HSS2_DOZE_MASK_PCIE4_DOZE1_MASK_MASK                   0x00000020
#define HSS2_SCTRL_HSS2_DOZE_MASK_XGMAC_DOZE1_MASK_SHIFT                  6
#define HSS2_SCTRL_HSS2_DOZE_MASK_XGMAC_DOZE1_MASK_MASK                   0x00000040
#define HSS2_SCTRL_HSS2_DOZE_MASK_SDIO_DOZE2_MASK_SHIFT                   7
#define HSS2_SCTRL_HSS2_DOZE_MASK_SDIO_DOZE2_MASK_MASK                    0x00000080
#define HSS2_SCTRL_HSS2_DOZE_MASK_PCIE0_DOZE2_MASK_SHIFT                  8
#define HSS2_SCTRL_HSS2_DOZE_MASK_PCIE0_DOZE2_MASK_MASK                   0x00000100
#define HSS2_SCTRL_HSS2_DOZE_MASK_PCIE1_DOZE2_MASK_SHIFT                  9
#define HSS2_SCTRL_HSS2_DOZE_MASK_PCIE1_DOZE2_MASK_MASK                   0x00000200
#define HSS2_SCTRL_HSS2_DOZE_MASK_PCIE2_DOZE2_MASK_SHIFT                  10
#define HSS2_SCTRL_HSS2_DOZE_MASK_PCIE2_DOZE2_MASK_MASK                   0x00000400
#define HSS2_SCTRL_HSS2_DOZE_MASK_PCIE3_DOZE2_MASK_SHIFT                  11
#define HSS2_SCTRL_HSS2_DOZE_MASK_PCIE3_DOZE2_MASK_MASK                   0x00000800
#define HSS2_SCTRL_HSS2_DOZE_MASK_PCIE4_DOZE2_MASK_SHIFT                  12
#define HSS2_SCTRL_HSS2_DOZE_MASK_PCIE4_DOZE2_MASK_MASK                   0x00001000
#define HSS2_SCTRL_HSS2_DOZE_MASK_XGMAC_DOZE2_MASK_SHIFT                  13
#define HSS2_SCTRL_HSS2_DOZE_MASK_XGMAC_DOZE2_MASK_MASK                   0x00002000
#define HSS2_SCTRL_TESTPIN_HSS2_SUBSYS                     0x89024
#define HSS2_SCTRL_ATE_FUNCTION_SEL                        0x89028
#define HSS2_SCTRL_ATE_FUNCTION_SEL_ATE_FUNCTION_SEL_SHIFT                0
#define HSS2_SCTRL_ATE_FUNCTION_SEL_ATE_FUNCTION_SEL_MASK                 0x00000001
#define HSS2_SCTRL_ATE_FUNCTION_SEL_SUB0_MUX_SHIFT                        1
#define HSS2_SCTRL_ATE_FUNCTION_SEL_SUB0_MUX_MASK                         0x00000002
#define HSS2_SCTRL_ATE_FUNCTION_SEL_SUB0_SEL_RDATA_SHIFT                  2
#define HSS2_SCTRL_ATE_FUNCTION_SEL_SUB0_SEL_RDATA_MASK                   0x00000004
#define HSS2_SCTRL_ATE_FUNCTION_SEL_SUB1_MUX_SHIFT                        3
#define HSS2_SCTRL_ATE_FUNCTION_SEL_SUB1_MUX_MASK                         0x00000008
#define HSS2_SCTRL_ATE_FUNCTION_SEL_SUB1_SEL_RDATA_SHIFT                  4
#define HSS2_SCTRL_ATE_FUNCTION_SEL_SUB1_SEL_RDATA_MASK                   0x00000010

typedef union {
    unsigned int val;
    struct {
        unsigned int rov_0      : 32;
    } reg;
} hss2_sctrl_version_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_top_perror_error :  1;
        unsigned int hss2_top_perror_mid   :  8;
        unsigned int reserved_0            : 23;
    } reg;
} hss2_sctrl_nsfw_apb_hss2_top_err_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_top_perror_addr : 32;
    } reg;
} hss2_sctrl_nsfw_apb_hss2_top_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sdio_herror_error :  1;
        unsigned int sdio_herror_mid   :  8;
        unsigned int reserved_0        : 23;
    } reg;
} hss2_sctrl_nsfw_ahblite_sdio_ahb_err_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sdio_herror_addr : 32;
    } reg;
} hss2_sctrl_nsfw_ahblite_sdio_ahb_addr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_awerror_error :  1;
        unsigned int pcie0_awerror_mid   :  8;
        unsigned int reserved_0          : 23;
    } reg;
} hss2_sctrl_nsfw_axi_pcie0_ctrl_awerr_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_awerror_addr : 32;
    } reg;
} hss2_sctrl_nsfw_axi_pcie0_ctrl_awaddr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_arerror_error :  1;
        unsigned int pcie0_arerror_mid   :  8;
        unsigned int reserved_0          : 23;
    } reg;
} hss2_sctrl_nsfw_axi_pcie0_ctrl_arerr_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_arerror_addr : 32;
    } reg;
} hss2_sctrl_nsfw_axi_pcie0_ctrl_araddr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_awerror_error :  1;
        unsigned int pcie1_awerror_mid   :  8;
        unsigned int reserved_0          : 23;
    } reg;
} hss2_sctrl_nsfw_axi_pcie1_ctrl_awerr_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_awerror_addr : 32;
    } reg;
} hss2_sctrl_nsfw_axi_pcie1_ctrl_awaddr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_arerror_error :  1;
        unsigned int pcie1_arerror_mid   :  8;
        unsigned int reserved_0          : 23;
    } reg;
} hss2_sctrl_nsfw_axi_pcie1_ctrl_arerr_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_arerror_addr : 32;
    } reg;
} hss2_sctrl_nsfw_axi_pcie1_ctrl_araddr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_awerror_error :  1;
        unsigned int pcie2_awerror_mid   :  8;
        unsigned int reserved_0          : 23;
    } reg;
} hss2_sctrl_nsfw_axi_pcie2_ctrl_awerr_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_awerror_addr : 32;
    } reg;
} hss2_sctrl_nsfw_axi_pcie2_ctrl_awaddr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_arerror_error :  1;
        unsigned int pcie2_arerror_mid   :  8;
        unsigned int reserved_0          : 23;
    } reg;
} hss2_sctrl_nsfw_axi_pcie2_ctrl_arerr_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_arerror_addr : 32;
    } reg;
} hss2_sctrl_nsfw_axi_pcie2_ctrl_araddr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_awerror_error :  1;
        unsigned int pcie3_awerror_mid   :  8;
        unsigned int reserved_0          : 23;
    } reg;
} hss2_sctrl_nsfw_axi_pcie3_ctrl_awerr_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_awerror_addr : 32;
    } reg;
} hss2_sctrl_nsfw_axi_pcie3_ctrl_awaddr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_arerror_error :  1;
        unsigned int pcie3_arerror_mid   :  8;
        unsigned int reserved_0          : 23;
    } reg;
} hss2_sctrl_nsfw_axi_pcie3_ctrl_arerr_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_arerror_addr : 32;
    } reg;
} hss2_sctrl_nsfw_axi_pcie3_ctrl_araddr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int nsfw_hss2_top_clear :  1;
        unsigned int nsfw_sdio_clear     :  1;
        unsigned int nsfw_pcie0_clear    :  1;
        unsigned int nsfw_pcie1_clear    :  1;
        unsigned int nsfw_pcie2_clear    :  1;
        unsigned int nsfw_pcie3_clear    :  1;
        unsigned int reserved_0          : 26;
    } reg;
} hss2_sctrl_nsfw_clear_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_0 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_1 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_2 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_3 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_4 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_5 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_6 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_7 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_8 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_9 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_10 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_11 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_12 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_13 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_14 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_15 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_16 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_17 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_18 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_19 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_20 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_21 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_22 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_23 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_24 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_25 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_26 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_27 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_28 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_29 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_30 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_31 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_32 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_32_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_33 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_33_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_34 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_34_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_35 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_35_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_36 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_36_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_37 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_37_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_38 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_38_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_39 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_39_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_40 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_40_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_41 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_41_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_42 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_42_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_43 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_43_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_44 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_44_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_45 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_45_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_46 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_46_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_47 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_47_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_48 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_48_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_49 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_49_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_50 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_50_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_51 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_51_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_52 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_52_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_53 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_53_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_54 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_54_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_55 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_55_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_56 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_56_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_57 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_57_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_58 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_58_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_59 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_59_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_60 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_60_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_61 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_61_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_62 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_62_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_sid_map_63 : 32;
    } reg;
} hss2_sctrl_pcie0_sid_map_63_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_0 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_1 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_2 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_3 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_4 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_5 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_6 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_7 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_8 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_9 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_10 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_11 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_12 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_13 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_14 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_15 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_16 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_17 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_18 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_19 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_20 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_21 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_22 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_23 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_24 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_25 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_26 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_27 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_28 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_29 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_30 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_31 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_32 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_32_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_33 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_33_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_34 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_34_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_35 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_35_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_36 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_36_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_37 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_37_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_38 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_38_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_39 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_39_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_40 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_40_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_41 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_41_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_42 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_42_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_43 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_43_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_44 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_44_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_45 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_45_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_46 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_46_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_47 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_47_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_48 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_48_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_49 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_49_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_50 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_50_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_51 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_51_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_52 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_52_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_53 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_53_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_54 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_54_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_55 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_55_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_56 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_56_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_57 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_57_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_58 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_58_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_59 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_59_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_60 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_60_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_61 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_61_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_62 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_62_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie1_sid_map_63 : 32;
    } reg;
} hss2_sctrl_pcie1_sid_map_63_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_0 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_1 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_2 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_3 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_4 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_5 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_6 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_7 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_8 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_9 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_10 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_11 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_12 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_13 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_14 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_15 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_16 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_17 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_18 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_19 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_20 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_21 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_22 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_23 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_24 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_25 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_26 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_27 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_28 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_29 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_30 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_31 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_32 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_32_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_33 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_33_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_34 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_34_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_35 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_35_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_36 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_36_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_37 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_37_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_38 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_38_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_39 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_39_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_40 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_40_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_41 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_41_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_42 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_42_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_43 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_43_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_44 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_44_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_45 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_45_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_46 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_46_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_47 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_47_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_48 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_48_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_49 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_49_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_50 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_50_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_51 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_51_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_52 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_52_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_53 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_53_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_54 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_54_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_55 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_55_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_56 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_56_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_57 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_57_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_58 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_58_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_59 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_59_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_60 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_60_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_61 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_61_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_62 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_62_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie2_sid_map_63 : 32;
    } reg;
} hss2_sctrl_pcie2_sid_map_63_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_0 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_1 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_2 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_3 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_4 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_5 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_6 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_7 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_8 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_9 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_10 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_11 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_12 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_13 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_14 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_15 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_16 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_17 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_18 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_19 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_20 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_21 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_22 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_23 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_24 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_25 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_26 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_27 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_28 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_29 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_30 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_31 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_32 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_32_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_33 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_33_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_34 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_34_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_35 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_35_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_36 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_36_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_37 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_37_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_38 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_38_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_39 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_39_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_40 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_40_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_41 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_41_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_42 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_42_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_43 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_43_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_44 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_44_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_45 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_45_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_46 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_46_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_47 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_47_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_48 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_48_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_49 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_49_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_50 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_50_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_51 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_51_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_52 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_52_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_53 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_53_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_54 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_54_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_55 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_55_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_56 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_56_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_57 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_57_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_58 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_58_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_59 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_59_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_60 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_60_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_61 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_61_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_62 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_62_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie3_sid_map_63 : 32;
    } reg;
} hss2_sctrl_pcie3_sid_map_63_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int smmu_tbu4_armmusid_s :  8;
        unsigned int smmu_tbu4_awmmusid_s :  8;
        unsigned int reserved_0           : 16;
    } reg;
} hss2_sctrl_smmu_tbu4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tbu0_arssid    :  8;
        unsigned int tbu0_arssidv_s :  1;
        unsigned int tbu0_awssid    :  8;
        unsigned int tbu0_awssidv_s :  1;
        unsigned int reserved_0     : 14;
    } reg;
} hss2_sctrl_tbu0_ssid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tbu1_arssid    :  8;
        unsigned int tbu1_arssidv_s :  1;
        unsigned int tbu1_awssid    :  8;
        unsigned int tbu1_awssidv_s :  1;
        unsigned int reserved_0     : 14;
    } reg;
} hss2_sctrl_tbu1_ssid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tbu2_arssid    :  8;
        unsigned int tbu2_arssidv_s :  1;
        unsigned int tbu2_awssid    :  8;
        unsigned int tbu2_awssidv_s :  1;
        unsigned int reserved_0     : 14;
    } reg;
} hss2_sctrl_tbu2_ssid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tbu3_arssid    :  8;
        unsigned int tbu3_arssidv_s :  1;
        unsigned int tbu3_awssid    :  8;
        unsigned int tbu3_awssidv_s :  1;
        unsigned int reserved_0     : 14;
    } reg;
} hss2_sctrl_tbu3_ssid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int tbu4_arssid    :  8;
        unsigned int tbu4_arssidv_s :  1;
        unsigned int tbu4_awssid    :  8;
        unsigned int tbu4_awssidv_s :  1;
        unsigned int reserved_0     : 14;
    } reg;
} hss2_sctrl_tbu4_ssid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_perf_gate_bypass :  1;
        unsigned int pcie1_perf_gate_bypass :  1;
        unsigned int pcie2_perf_gate_bypass :  1;
        unsigned int pcie3_perf_gate_bypass :  1;
        unsigned int tcu_perf_gate_bypass   :  1;
        unsigned int reserved_0             : 27;
    } reg;
} hss2_sctrl_perf_gate_bypass_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pcie0_perf_idleflag :  1;
        unsigned int pcie1_perf_idleflag :  1;
        unsigned int pcie2_perf_idleflag :  1;
        unsigned int pcie3_perf_idleflag :  1;
        unsigned int tcu_perf_idleflag   :  1;
        unsigned int reserved_0          : 27;
    } reg;
} hss2_sctrl_perf_idle_flag_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_mem_ctrlbus_low : 32;
    } reg;
} hss2_sctrl_hss2_ctrl_bus_low_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_mem_ctrlbus_middle : 32;
    } reg;
} hss2_sctrl_hss2_ctrl_bus_middle_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_mem_ctrlbus_high : 32;
    } reg;
} hss2_sctrl_hss2_ctrl_bus_high_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int hss2_testpin_sel :  8;
        unsigned int reserved_0       : 24;
    } reg;
} hss2_sctrl_hss2_testpin_sel_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int dbg_sdio_ro : 32;
    } reg;
} hss2_sctrl_sdio_debug_ro_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sdio_doze1_mask  :  1;
        unsigned int pcie0_doze1_mask :  1;
        unsigned int pcie1_doze1_mask :  1;
        unsigned int pcie2_doze1_mask :  1;
        unsigned int pcie3_doze1_mask :  1;
        unsigned int pcie4_doze1_mask :  1;
        unsigned int xgmac_doze1_mask :  1;
        unsigned int sdio_doze2_mask  :  1;
        unsigned int pcie0_doze2_mask :  1;
        unsigned int pcie1_doze2_mask :  1;
        unsigned int pcie2_doze2_mask :  1;
        unsigned int pcie3_doze2_mask :  1;
        unsigned int pcie4_doze2_mask :  1;
        unsigned int xgmac_doze2_mask :  1;
        unsigned int reserved_0       : 18;
    } reg;
} hss2_sctrl_hss2_doze_mask_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int testpin_hss2_subsys : 32;
    } reg;
} hss2_sctrl_testpin_hss2_subsys_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ate_function_sel :  1;
        unsigned int sub0_mux         :  1;
        unsigned int sub0_sel_rdata   :  1;
        unsigned int sub1_mux         :  1;
        unsigned int sub1_sel_rdata   :  1;
        unsigned int reserved_0       : 27;
    } reg;
} hss2_sctrl_ate_function_sel_t;

#endif
