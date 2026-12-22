/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 *
 * Description: head file for urgg
 *
 */

#ifndef URGG_REGIF_H
#define URGG_REGIF_H

#define URGG_CTRL                   0x0000
#define URGG_CTRL_EN_SHIFT                              0
#define URGG_CTRL_EN_MASK                               0x00000001
#define URGG_CTRL_DYN_CKG_BYPASS_SHIFT                  4
#define URGG_CTRL_DYN_CKG_BYPASS_MASK                   0x00000010
#define URGG_PMU_CTRL               0x0004
#define URGG_PMU_CTRL_PMU_EN_SHIFT                      0
#define URGG_PMU_CTRL_PMU_EN_MASK                       0x0000000f
#define URGG_PMU_CTRL_PMU_CLR_SHIFT                     8
#define URGG_PMU_CH                 0x0008
#define URGG_PMU_CH_PMU_CH_0_SHIFT                      0
#define URGG_PMU_CH_PMU_CH_0_MASK                       0x0000003f
#define URGG_PMU_CH_PMU_CH_1_SHIFT                      8
#define URGG_PMU_CH_PMU_CH_1_MASK                       0x00003f00
#define URGG_PMU_CH_PMU_CH_2_SHIFT                      16
#define URGG_PMU_CH_PMU_CH_2_MASK                       0x003f0000
#define URGG_PMU_CH_PMU_CH_3_SHIFT                      24
#define URGG_PMU_CH_PMU_CH_3_MASK                       0x3f000000

#define PMU_CNT_BASE_0   0x20
#define PMU_CNT_BASE_1   0x24
#define PMU_CNT_BASE_2   0x28
#define PMU_CNT_BASE_3   0x2c
#define PMU_CNT_BASE_4   0x30
#define PMU_CNT_BASE_5   0x34
#define PMU_CNT_BASE_6   0x38
#define PMU_CNT_BASE_7   0x3c
#define PMU_CNT_BASE_8   0x40
#define PMU_CNT_BASE_9   0x44
#define PMU_CNT_BASE_10  0x48
#define PMU_CNT_BASE_11  0x4c
#define PMU_CNT_BASE_12  0x50
#define PMU_CNT_BASE_13  0x54
#define PMU_CNT_BASE_14  0x58
#define PMU_CNT_BASE_15  0x5c
#define PMU_CNT_BASE_16  0x60
#define PMU_CNT_BASE_17  0x64
#define PMU_CNT_BASE_18  0x68
#define PMU_CNT_BASE_19  0x6c
#define PMU_CNT_BASE_20  0x70
#define PMU_CNT_BASE_21  0x74
#define PMU_CNT_BASE_22  0x78
#define PMU_CNT_BASE_23  0x7c
#define PMU_CNT_BASE_24  0x80
#define PMU_CNT_BASE_25  0x84
#define PMU_CNT_BASE_26  0x88
#define PMU_CNT_BASE_27  0x8c
#define PMU_CNT_BASE_28  0x90
#define PMU_CNT_BASE_29  0x94
#define PMU_CNT_BASE_30  0x98
#define PMU_CNT_BASE_31  0x9c

#define URGG_PMU_CNT_4(base)      base + 0x00

#define URG_BGRP_MAP_BASE_0   0x100
#define URG_BGRP_MAP_BASE_1   0x104
#define URG_BGRP_MAP_BASE_2   0x108
#define URG_BGRP_MAP_BASE_3   0x10c
#define URG_BGRP_MAP_BASE_4   0x110
#define URG_BGRP_MAP_BASE_5   0x114
#define URG_BGRP_MAP_BASE_6   0x118
#define URG_BGRP_MAP_BASE_7   0x11c
#define URG_BGRP_MAP_BASE_8   0x120
#define URG_BGRP_MAP_BASE_9   0x124
#define URG_BGRP_MAP_BASE_10  0x128
#define URG_BGRP_MAP_BASE_11  0x12c
#define URG_BGRP_MAP_BASE_12  0x130
#define URG_BGRP_MAP_BASE_13  0x134
#define URG_BGRP_MAP_BASE_14  0x138
#define URG_BGRP_MAP_BASE_15  0x13c
#define URG_BGRP_MAP_BASE_16  0x140
#define URG_BGRP_MAP_BASE_17  0x144
#define URG_BGRP_MAP_BASE_18  0x148
#define URG_BGRP_MAP_BASE_19  0x14c
#define URG_BGRP_MAP_BASE_20  0x150
#define URG_BGRP_MAP_BASE_21  0x154
#define URG_BGRP_MAP_BASE_22  0x158
#define URG_BGRP_MAP_BASE_23  0x15c
#define URG_BGRP_MAP_BASE_24  0x160
#define URG_BGRP_MAP_BASE_25  0x164
#define URG_BGRP_MAP_BASE_26  0x168
#define URG_BGRP_MAP_BASE_27  0x16c
#define URG_BGRP_MAP_BASE_28  0x170
#define URG_BGRP_MAP_BASE_29  0x174
#define URG_BGRP_MAP_BASE_30  0x178
#define URG_BGRP_MAP_BASE_31  0x17c
#define URG_BGRP_MAP_BASE_32  0x180
#define URG_BGRP_MAP_BASE_33  0x184
#define URG_BGRP_MAP_BASE_34  0x188
#define URG_BGRP_MAP_BASE_35  0x18c
#define URG_BGRP_MAP_BASE_36  0x190
#define URG_BGRP_MAP_BASE_37  0x194
#define URG_BGRP_MAP_BASE_38  0x198
#define URG_BGRP_MAP_BASE_39  0x19c
#define URG_BGRP_MAP_BASE_40  0x1a0
#define URG_BGRP_MAP_BASE_41  0x1a4
#define URG_BGRP_MAP_BASE_42  0x1a8
#define URG_BGRP_MAP_BASE_43  0x1ac
#define URG_BGRP_MAP_BASE_44  0x1b0
#define URG_BGRP_MAP_BASE_45  0x1b4
#define URG_BGRP_MAP_BASE_46  0x1b8
#define URG_BGRP_MAP_BASE_47  0x1bc
#define URG_BGRP_MAP_BASE_48  0x1c0
#define URG_BGRP_MAP_BASE_49  0x1c4
#define URG_BGRP_MAP_BASE_50  0x1c8
#define URG_BGRP_MAP_BASE_51  0x1cc
#define URG_BGRP_MAP_BASE_52  0x1d0
#define URG_BGRP_MAP_BASE_53  0x1d4
#define URG_BGRP_MAP_BASE_54  0x1d8
#define URG_BGRP_MAP_BASE_55  0x1dc
#define URG_BGRP_MAP_BASE_56  0x1e0
#define URG_BGRP_MAP_BASE_57  0x1e4
#define URG_BGRP_MAP_BASE_58  0x1e8
#define URG_BGRP_MAP_BASE_59  0x1ec
#define URG_BGRP_MAP_BASE_60  0x1f0
#define URG_BGRP_MAP_BASE_61  0x1f4
#define URG_BGRP_MAP_BASE_62  0x1f8
#define URG_BGRP_MAP_BASE_63  0x1fc

#define URGG_URG_BGRP_MAP_36(base)      base + 0x00
#define URGG_URG_BGRP_MAP_36_URG_BGRP_MAP_36_SHIFT 0
#define URGG_URG_BGRP_MAP_36_URG_BGRP_MAP_36_MASK  0x000000ff

#define URG_LVL_VOTE_L_BASE_0   0x400
#define URG_LVL_VOTE_L_BASE_1   0x404
#define URG_LVL_VOTE_L_BASE_2   0x408
#define URG_LVL_VOTE_L_BASE_3   0x40c
#define URG_LVL_VOTE_L_BASE_4   0x410
#define URG_LVL_VOTE_L_BASE_5   0x414
#define URG_LVL_VOTE_L_BASE_6   0x418
#define URG_LVL_VOTE_L_BASE_7   0x41c
#define URG_LVL_VOTE_L_BASE_8   0x420
#define URG_LVL_VOTE_L_BASE_9   0x424
#define URG_LVL_VOTE_L_BASE_10  0x428
#define URG_LVL_VOTE_L_BASE_11  0x42c
#define URG_LVL_VOTE_L_BASE_12  0x430
#define URG_LVL_VOTE_L_BASE_13  0x434
#define URG_LVL_VOTE_L_BASE_14  0x438
#define URG_LVL_VOTE_L_BASE_15  0x43c
#define URG_LVL_VOTE_L_BASE_16  0x440
#define URG_LVL_VOTE_L_BASE_17  0x444
#define URG_LVL_VOTE_L_BASE_18  0x448
#define URG_LVL_VOTE_L_BASE_19  0x44c
#define URG_LVL_VOTE_L_BASE_20  0x450
#define URG_LVL_VOTE_L_BASE_21  0x454
#define URG_LVL_VOTE_L_BASE_22  0x458
#define URG_LVL_VOTE_L_BASE_23  0x45c
#define URG_LVL_VOTE_L_BASE_24  0x460
#define URG_LVL_VOTE_L_BASE_25  0x464
#define URG_LVL_VOTE_L_BASE_26  0x468
#define URG_LVL_VOTE_L_BASE_27  0x46c
#define URG_LVL_VOTE_L_BASE_28  0x470
#define URG_LVL_VOTE_L_BASE_29  0x474
#define URG_LVL_VOTE_L_BASE_30  0x478
#define URG_LVL_VOTE_L_BASE_31  0x47c
#define URG_LVL_VOTE_L_BASE_32  0x480
#define URG_LVL_VOTE_L_BASE_33  0x484
#define URG_LVL_VOTE_L_BASE_34  0x488
#define URG_LVL_VOTE_L_BASE_35  0x48c
#define URG_LVL_VOTE_L_BASE_36  0x490
#define URG_LVL_VOTE_L_BASE_37  0x494
#define URG_LVL_VOTE_L_BASE_38  0x498
#define URG_LVL_VOTE_L_BASE_39  0x49c
#define URG_LVL_VOTE_L_BASE_40  0x4a0
#define URG_LVL_VOTE_L_BASE_41  0x4a4
#define URG_LVL_VOTE_L_BASE_42  0x4a8
#define URG_LVL_VOTE_L_BASE_43  0x4ac
#define URG_LVL_VOTE_L_BASE_44  0x4b0
#define URG_LVL_VOTE_L_BASE_45  0x4b4
#define URG_LVL_VOTE_L_BASE_46  0x4b8
#define URG_LVL_VOTE_L_BASE_47  0x4bc
#define URG_LVL_VOTE_L_BASE_48  0x4c0
#define URG_LVL_VOTE_L_BASE_49  0x4c4
#define URG_LVL_VOTE_L_BASE_50  0x4c8
#define URG_LVL_VOTE_L_BASE_51  0x4cc
#define URG_LVL_VOTE_L_BASE_52  0x4d0
#define URG_LVL_VOTE_L_BASE_53  0x4d4
#define URG_LVL_VOTE_L_BASE_54  0x4d8
#define URG_LVL_VOTE_L_BASE_55  0x4dc
#define URG_LVL_VOTE_L_BASE_56  0x4e0
#define URG_LVL_VOTE_L_BASE_57  0x4e4
#define URG_LVL_VOTE_L_BASE_58  0x4e8
#define URG_LVL_VOTE_L_BASE_59  0x4ec
#define URG_LVL_VOTE_L_BASE_60  0x4f0
#define URG_LVL_VOTE_L_BASE_61  0x4f4
#define URG_LVL_VOTE_L_BASE_62  0x4f8
#define URG_LVL_VOTE_L_BASE_63  0x4fc

#define URGG_URG_LVL_VOTE_L_24(base)      base + 0x00

#define URG_BGRP_VOTE_H_BASE_0   0x300
#define URG_BGRP_VOTE_H_BASE_1   0x304
#define URG_BGRP_VOTE_H_BASE_2   0x308
#define URG_BGRP_VOTE_H_BASE_3   0x30c
#define URG_BGRP_VOTE_H_BASE_4   0x310
#define URG_BGRP_VOTE_H_BASE_5   0x314
#define URG_BGRP_VOTE_H_BASE_6   0x318
#define URG_BGRP_VOTE_H_BASE_7   0x31c
#define URG_BGRP_VOTE_H_BASE_8   0x320
#define URG_BGRP_VOTE_H_BASE_9   0x324
#define URG_BGRP_VOTE_H_BASE_10  0x328
#define URG_BGRP_VOTE_H_BASE_11  0x32c
#define URG_BGRP_VOTE_H_BASE_12  0x330
#define URG_BGRP_VOTE_H_BASE_13  0x334
#define URG_BGRP_VOTE_H_BASE_14  0x338
#define URG_BGRP_VOTE_H_BASE_15  0x33c
#define URG_BGRP_VOTE_H_BASE_16  0x340
#define URG_BGRP_VOTE_H_BASE_17  0x344
#define URG_BGRP_VOTE_H_BASE_18  0x348
#define URG_BGRP_VOTE_H_BASE_19  0x34c
#define URG_BGRP_VOTE_H_BASE_20  0x350
#define URG_BGRP_VOTE_H_BASE_21  0x354
#define URG_BGRP_VOTE_H_BASE_22  0x358
#define URG_BGRP_VOTE_H_BASE_23  0x35c
#define URG_BGRP_VOTE_H_BASE_24  0x360
#define URG_BGRP_VOTE_H_BASE_25  0x364
#define URG_BGRP_VOTE_H_BASE_26  0x368
#define URG_BGRP_VOTE_H_BASE_27  0x36c
#define URG_BGRP_VOTE_H_BASE_28  0x370
#define URG_BGRP_VOTE_H_BASE_29  0x374
#define URG_BGRP_VOTE_H_BASE_30  0x378
#define URG_BGRP_VOTE_H_BASE_31  0x37c
#define URG_BGRP_VOTE_H_BASE_32  0x380
#define URG_BGRP_VOTE_H_BASE_33  0x384
#define URG_BGRP_VOTE_H_BASE_34  0x388
#define URG_BGRP_VOTE_H_BASE_35  0x38c
#define URG_BGRP_VOTE_H_BASE_36  0x390
#define URG_BGRP_VOTE_H_BASE_37  0x394
#define URG_BGRP_VOTE_H_BASE_38  0x398
#define URG_BGRP_VOTE_H_BASE_39  0x39c
#define URG_BGRP_VOTE_H_BASE_40  0x3a0
#define URG_BGRP_VOTE_H_BASE_41  0x3a4
#define URG_BGRP_VOTE_H_BASE_42  0x3a8
#define URG_BGRP_VOTE_H_BASE_43  0x3ac
#define URG_BGRP_VOTE_H_BASE_44  0x3b0
#define URG_BGRP_VOTE_H_BASE_45  0x3b4
#define URG_BGRP_VOTE_H_BASE_46  0x3b8
#define URG_BGRP_VOTE_H_BASE_47  0x3bc
#define URG_BGRP_VOTE_H_BASE_48  0x3c0
#define URG_BGRP_VOTE_H_BASE_49  0x3c4
#define URG_BGRP_VOTE_H_BASE_50  0x3c8
#define URG_BGRP_VOTE_H_BASE_51  0x3cc
#define URG_BGRP_VOTE_H_BASE_52  0x3d0
#define URG_BGRP_VOTE_H_BASE_53  0x3d4
#define URG_BGRP_VOTE_H_BASE_54  0x3d8
#define URG_BGRP_VOTE_H_BASE_55  0x3dc
#define URG_BGRP_VOTE_H_BASE_56  0x3e0
#define URG_BGRP_VOTE_H_BASE_57  0x3e4
#define URG_BGRP_VOTE_H_BASE_58  0x3e8
#define URG_BGRP_VOTE_H_BASE_59  0x3ec
#define URG_BGRP_VOTE_H_BASE_60  0x3f0
#define URG_BGRP_VOTE_H_BASE_61  0x3f4
#define URG_BGRP_VOTE_H_BASE_62  0x3f8
#define URG_BGRP_VOTE_H_BASE_63  0x3fc

#define URGG_URG_BGRP_VOTE_H_9(base)      base + 0x00

#define URG_BGRP_VOTE_L_BASE_0   0x200
#define URG_BGRP_VOTE_L_BASE_1   0x204
#define URG_BGRP_VOTE_L_BASE_2   0x208
#define URG_BGRP_VOTE_L_BASE_3   0x20c
#define URG_BGRP_VOTE_L_BASE_4   0x210
#define URG_BGRP_VOTE_L_BASE_5   0x214
#define URG_BGRP_VOTE_L_BASE_6   0x218
#define URG_BGRP_VOTE_L_BASE_7   0x21c
#define URG_BGRP_VOTE_L_BASE_8   0x220
#define URG_BGRP_VOTE_L_BASE_9   0x224
#define URG_BGRP_VOTE_L_BASE_10  0x228
#define URG_BGRP_VOTE_L_BASE_11  0x22c
#define URG_BGRP_VOTE_L_BASE_12  0x230
#define URG_BGRP_VOTE_L_BASE_13  0x234
#define URG_BGRP_VOTE_L_BASE_14  0x238
#define URG_BGRP_VOTE_L_BASE_15  0x23c
#define URG_BGRP_VOTE_L_BASE_16  0x240
#define URG_BGRP_VOTE_L_BASE_17  0x244
#define URG_BGRP_VOTE_L_BASE_18  0x248
#define URG_BGRP_VOTE_L_BASE_19  0x24c
#define URG_BGRP_VOTE_L_BASE_20  0x250
#define URG_BGRP_VOTE_L_BASE_21  0x254
#define URG_BGRP_VOTE_L_BASE_22  0x258
#define URG_BGRP_VOTE_L_BASE_23  0x25c
#define URG_BGRP_VOTE_L_BASE_24  0x260
#define URG_BGRP_VOTE_L_BASE_25  0x264
#define URG_BGRP_VOTE_L_BASE_26  0x268
#define URG_BGRP_VOTE_L_BASE_27  0x26c
#define URG_BGRP_VOTE_L_BASE_28  0x270
#define URG_BGRP_VOTE_L_BASE_29  0x274
#define URG_BGRP_VOTE_L_BASE_30  0x278
#define URG_BGRP_VOTE_L_BASE_31  0x27c
#define URG_BGRP_VOTE_L_BASE_32  0x280
#define URG_BGRP_VOTE_L_BASE_33  0x284
#define URG_BGRP_VOTE_L_BASE_34  0x288
#define URG_BGRP_VOTE_L_BASE_35  0x28c
#define URG_BGRP_VOTE_L_BASE_36  0x290
#define URG_BGRP_VOTE_L_BASE_37  0x294
#define URG_BGRP_VOTE_L_BASE_38  0x298
#define URG_BGRP_VOTE_L_BASE_39  0x29c
#define URG_BGRP_VOTE_L_BASE_40  0x2a0
#define URG_BGRP_VOTE_L_BASE_41  0x2a4
#define URG_BGRP_VOTE_L_BASE_42  0x2a8
#define URG_BGRP_VOTE_L_BASE_43  0x2ac
#define URG_BGRP_VOTE_L_BASE_44  0x2b0
#define URG_BGRP_VOTE_L_BASE_45  0x2b4
#define URG_BGRP_VOTE_L_BASE_46  0x2b8
#define URG_BGRP_VOTE_L_BASE_47  0x2bc
#define URG_BGRP_VOTE_L_BASE_48  0x2c0
#define URG_BGRP_VOTE_L_BASE_49  0x2c4
#define URG_BGRP_VOTE_L_BASE_50  0x2c8
#define URG_BGRP_VOTE_L_BASE_51  0x2cc
#define URG_BGRP_VOTE_L_BASE_52  0x2d0
#define URG_BGRP_VOTE_L_BASE_53  0x2d4
#define URG_BGRP_VOTE_L_BASE_54  0x2d8
#define URG_BGRP_VOTE_L_BASE_55  0x2dc
#define URG_BGRP_VOTE_L_BASE_56  0x2e0
#define URG_BGRP_VOTE_L_BASE_57  0x2e4
#define URG_BGRP_VOTE_L_BASE_58  0x2e8
#define URG_BGRP_VOTE_L_BASE_59  0x2ec
#define URG_BGRP_VOTE_L_BASE_60  0x2f0
#define URG_BGRP_VOTE_L_BASE_61  0x2f4
#define URG_BGRP_VOTE_L_BASE_62  0x2f8
#define URG_BGRP_VOTE_L_BASE_63  0x2fc

#define URGG_URG_BGRP_VOTE_L_41(base)      base + 0x00

#define URG_LVL_VOTE_H_BASE_0   0x500
#define URG_LVL_VOTE_H_BASE_1   0x504
#define URG_LVL_VOTE_H_BASE_2   0x508
#define URG_LVL_VOTE_H_BASE_3   0x50c
#define URG_LVL_VOTE_H_BASE_4   0x510
#define URG_LVL_VOTE_H_BASE_5   0x514
#define URG_LVL_VOTE_H_BASE_6   0x518
#define URG_LVL_VOTE_H_BASE_7   0x51c
#define URG_LVL_VOTE_H_BASE_8   0x520
#define URG_LVL_VOTE_H_BASE_9   0x524
#define URG_LVL_VOTE_H_BASE_10  0x528
#define URG_LVL_VOTE_H_BASE_11  0x52c
#define URG_LVL_VOTE_H_BASE_12  0x530
#define URG_LVL_VOTE_H_BASE_13  0x534
#define URG_LVL_VOTE_H_BASE_14  0x538
#define URG_LVL_VOTE_H_BASE_15  0x53c
#define URG_LVL_VOTE_H_BASE_16  0x540
#define URG_LVL_VOTE_H_BASE_17  0x544
#define URG_LVL_VOTE_H_BASE_18  0x548
#define URG_LVL_VOTE_H_BASE_19  0x54c
#define URG_LVL_VOTE_H_BASE_20  0x550
#define URG_LVL_VOTE_H_BASE_21  0x554
#define URG_LVL_VOTE_H_BASE_22  0x558
#define URG_LVL_VOTE_H_BASE_23  0x55c
#define URG_LVL_VOTE_H_BASE_24  0x560
#define URG_LVL_VOTE_H_BASE_25  0x564
#define URG_LVL_VOTE_H_BASE_26  0x568
#define URG_LVL_VOTE_H_BASE_27  0x56c
#define URG_LVL_VOTE_H_BASE_28  0x570
#define URG_LVL_VOTE_H_BASE_29  0x574
#define URG_LVL_VOTE_H_BASE_30  0x578
#define URG_LVL_VOTE_H_BASE_31  0x57c
#define URG_LVL_VOTE_H_BASE_32  0x580
#define URG_LVL_VOTE_H_BASE_33  0x584
#define URG_LVL_VOTE_H_BASE_34  0x588
#define URG_LVL_VOTE_H_BASE_35  0x58c
#define URG_LVL_VOTE_H_BASE_36  0x590
#define URG_LVL_VOTE_H_BASE_37  0x594
#define URG_LVL_VOTE_H_BASE_38  0x598
#define URG_LVL_VOTE_H_BASE_39  0x59c
#define URG_LVL_VOTE_H_BASE_40  0x5a0
#define URG_LVL_VOTE_H_BASE_41  0x5a4
#define URG_LVL_VOTE_H_BASE_42  0x5a8
#define URG_LVL_VOTE_H_BASE_43  0x5ac
#define URG_LVL_VOTE_H_BASE_44  0x5b0
#define URG_LVL_VOTE_H_BASE_45  0x5b4
#define URG_LVL_VOTE_H_BASE_46  0x5b8
#define URG_LVL_VOTE_H_BASE_47  0x5bc
#define URG_LVL_VOTE_H_BASE_48  0x5c0
#define URG_LVL_VOTE_H_BASE_49  0x5c4
#define URG_LVL_VOTE_H_BASE_50  0x5c8
#define URG_LVL_VOTE_H_BASE_51  0x5cc
#define URG_LVL_VOTE_H_BASE_52  0x5d0
#define URG_LVL_VOTE_H_BASE_53  0x5d4
#define URG_LVL_VOTE_H_BASE_54  0x5d8
#define URG_LVL_VOTE_H_BASE_55  0x5dc
#define URG_LVL_VOTE_H_BASE_56  0x5e0
#define URG_LVL_VOTE_H_BASE_57  0x5e4
#define URG_LVL_VOTE_H_BASE_58  0x5e8
#define URG_LVL_VOTE_H_BASE_59  0x5ec
#define URG_LVL_VOTE_H_BASE_60  0x5f0
#define URG_LVL_VOTE_H_BASE_61  0x5f4
#define URG_LVL_VOTE_H_BASE_62  0x5f8
#define URG_LVL_VOTE_H_BASE_63  0x5fc

#define URGG_URG_LVL_VOTE_H_58(base)      base + 0x00

typedef union {
    unsigned int val;
    struct {
        unsigned int urgg_en        :  1;
        unsigned int reserved_0     :  3;
        unsigned int dyn_ckg_bypass :  1;
        unsigned int reserved_1     : 27;
    } reg;
} urgg_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu_en     :  4;
        unsigned int reserved_0 :  4;
        unsigned int pmu_clr    :  4;
        unsigned int reserved_1 : 20;
    } reg;
} urgg_pmu_ctrl_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu_ch_0   :  6;
        unsigned int reserved_0 :  2;
        unsigned int pmu_ch_1   :  6;
        unsigned int reserved_1 :  2;
        unsigned int pmu_ch_2   :  6;
        unsigned int reserved_2 :  2;
        unsigned int pmu_ch_3   :  6;
        unsigned int reserved_3 :  2;
    } reg;
} urgg_pmu_ch_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int pmu_cnt    : 32;
    } reg;
} urgg_pmu_cnt_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int urg_bgrp_map :  8;
        unsigned int reserved_0   : 24;
    } reg;
} urgg_urg_bgrp_map_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int urg_lvl_vote_l : 32;
    } reg;
} urgg_urg_lvl_vote_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int urg_bgrp_vote_h : 32;
    } reg;
} urgg_urg_bgrp_vote_h_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int urg_bgrp_vote_l : 32;
    } reg;
} urgg_urg_bgrp_vote_l_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int urg_lvl_vote_h : 32;
    } reg;
} urgg_urg_lvl_vote_h_t;

#endif
