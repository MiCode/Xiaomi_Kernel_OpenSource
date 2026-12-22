/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for IPC
 *
 */

#ifndef __IPC_REGIF_H__
#define __IPC_REGIF_H__

#define IPC_IPCM0_SR           0x0000
#define IPC_IPCM0_DSET         0x0004
#define IPC_IPCM0_DCLR         0x0008
#define IPC_IPCM0_DSTATUS      0x000c
#define IPC_IPCM0_MODE         0x0010
#define IPC_IPCM0_MODE_IPCM0_AUTO_ACK_SHIFT      0
#define IPC_IPCM0_MODE_IPCM0_AUTO_ACK_MASK       0x00000001
#define IPC_IPCM0_MODE_IPCM0_AUTO_LINK_SHIFT     1
#define IPC_IPCM0_MODE_IPCM0_AUTO_LINK_MASK      0x00000002
#define IPC_IPCM0_MSET         0x0014
#define IPC_IPCM0_MCLR         0x0018
#define IPC_IPCM0_MSTATUS      0x001c
#define IPC_IPCM0_SEND         0x0020
#define IPC_IPCM0_SEND_IPCM0_SEND_SHIFT          0
#define IPC_IPCM0_SEND_IPCM0_SEND_MASK           0x00000003
#define IPC_IPCM0_DAT_0        0x0024
#define IPC_IPCM0_DAT_1        0x0028
#define IPC_IPCM0_DAT_2        0x002c
#define IPC_IPCM0_DAT_3        0x0030
#define IPC_IPCM0_DAT_4        0x0034
#define IPC_IPCM0_DAT_5        0x0038
#define IPC_IPCM0_DAT_6        0x003c
#define IPC_IPCM1_SR           0x0040
#define IPC_IPCM1_DSET         0x0044
#define IPC_IPCM1_DCLR         0x0048
#define IPC_IPCM1_DSTATUS      0x004c
#define IPC_IPCM1_MODE         0x0050
#define IPC_IPCM1_MODE_IPCM1_AUTO_ACK_SHIFT      0
#define IPC_IPCM1_MODE_IPCM1_AUTO_ACK_MASK       0x00000001
#define IPC_IPCM1_MODE_IPCM1_AUTO_LINK_SHIFT     1
#define IPC_IPCM1_MODE_IPCM1_AUTO_LINK_MASK      0x00000002
#define IPC_IPCM1_MSET         0x0054
#define IPC_IPCM1_MCLR         0x0058
#define IPC_IPCM1_MSTATUS      0x005c
#define IPC_IPCM1_SEND         0x0060
#define IPC_IPCM1_SEND_IPCM1_SEND_SHIFT          0
#define IPC_IPCM1_SEND_IPCM1_SEND_MASK           0x00000003
#define IPC_IPCM1_DAT_0        0x0064
#define IPC_IPCM1_DAT_1        0x0068
#define IPC_IPCM1_DAT_2        0x006c
#define IPC_IPCM1_DAT_3        0x0070
#define IPC_IPCM1_DAT_4        0x0074
#define IPC_IPCM1_DAT_5        0x0078
#define IPC_IPCM1_DAT_6        0x007c
#define IPC_IPCM2_SR           0x0080
#define IPC_IPCM2_DSET         0x0084
#define IPC_IPCM2_DCLR         0x0088
#define IPC_IPCM2_DSTATUS      0x008c
#define IPC_IPCM2_MODE         0x0090
#define IPC_IPCM2_MODE_IPCM2_AUTO_ACK_SHIFT      0
#define IPC_IPCM2_MODE_IPCM2_AUTO_ACK_MASK       0x00000001
#define IPC_IPCM2_MODE_IPCM2_AUTO_LINK_SHIFT     1
#define IPC_IPCM2_MODE_IPCM2_AUTO_LINK_MASK      0x00000002
#define IPC_IPCM2_MSET         0x0094
#define IPC_IPCM2_MCLR         0x0098
#define IPC_IPCM2_MSTATUS      0x009c
#define IPC_IPCM2_SEND         0x00a0
#define IPC_IPCM2_SEND_IPCM2_SEND_SHIFT          0
#define IPC_IPCM2_SEND_IPCM2_SEND_MASK           0x00000003
#define IPC_IPCM2_DAT_0        0x00a4
#define IPC_IPCM2_DAT_1        0x00a8
#define IPC_IPCM2_DAT_2        0x00ac
#define IPC_IPCM2_DAT_3        0x00b0
#define IPC_IPCM2_DAT_4        0x00b4
#define IPC_IPCM2_DAT_5        0x00b8
#define IPC_IPCM2_DAT_6        0x00bc
#define IPC_IPCM3_SR           0x00c0
#define IPC_IPCM3_DSET         0x00c4
#define IPC_IPCM3_DCLR         0x00c8
#define IPC_IPCM3_DSTATUS      0x00cc
#define IPC_IPCM3_MODE         0x00d0
#define IPC_IPCM3_MODE_IPCM3_AUTO_ACK_SHIFT      0
#define IPC_IPCM3_MODE_IPCM3_AUTO_ACK_MASK       0x00000001
#define IPC_IPCM3_MODE_IPCM3_AUTO_LINK_SHIFT     1
#define IPC_IPCM3_MODE_IPCM3_AUTO_LINK_MASK      0x00000002
#define IPC_IPCM3_MSET         0x00d4
#define IPC_IPCM3_MCLR         0x00d8
#define IPC_IPCM3_MSTATUS      0x00dc
#define IPC_IPCM3_SEND         0x00e0
#define IPC_IPCM3_SEND_IPCM3_SEND_SHIFT          0
#define IPC_IPCM3_SEND_IPCM3_SEND_MASK           0x00000003
#define IPC_IPCM3_DAT_0        0x00e4
#define IPC_IPCM3_DAT_1        0x00e8
#define IPC_IPCM3_DAT_2        0x00ec
#define IPC_IPCM3_DAT_3        0x00f0
#define IPC_IPCM3_DAT_4        0x00f4
#define IPC_IPCM3_DAT_5        0x00f8
#define IPC_IPCM3_DAT_6        0x00fc
#define IPC_IPCM4_SR           0x0100
#define IPC_IPCM4_DSET         0x0104
#define IPC_IPCM4_DCLR         0x0108
#define IPC_IPCM4_DSTATUS      0x010c
#define IPC_IPCM4_MODE         0x0110
#define IPC_IPCM4_MODE_IPCM4_AUTO_ACK_SHIFT      0
#define IPC_IPCM4_MODE_IPCM4_AUTO_ACK_MASK       0x00000001
#define IPC_IPCM4_MODE_IPCM4_AUTO_LINK_SHIFT     1
#define IPC_IPCM4_MODE_IPCM4_AUTO_LINK_MASK      0x00000002
#define IPC_IPCM4_MSET         0x0114
#define IPC_IPCM4_MCLR         0x0118
#define IPC_IPCM4_MSTATUS      0x011c
#define IPC_IPCM4_SEND         0x0120
#define IPC_IPCM4_SEND_IPCM4_SEND_SHIFT          0
#define IPC_IPCM4_SEND_IPCM4_SEND_MASK           0x00000003
#define IPC_IPCM4_DAT_0        0x0124
#define IPC_IPCM4_DAT_1        0x0128
#define IPC_IPCM4_DAT_2        0x012c
#define IPC_IPCM4_DAT_3        0x0130
#define IPC_IPCM4_DAT_4        0x0134
#define IPC_IPCM4_DAT_5        0x0138
#define IPC_IPCM4_DAT_6        0x013c
#define IPC_IPCM5_SR           0x0140
#define IPC_IPCM5_DSET         0x0144
#define IPC_IPCM5_DCLR         0x0148
#define IPC_IPCM5_DSTATUS      0x014c
#define IPC_IPCM5_MODE         0x0150
#define IPC_IPCM5_MODE_IPCM5_AUTO_ACK_SHIFT      0
#define IPC_IPCM5_MODE_IPCM5_AUTO_ACK_MASK       0x00000001
#define IPC_IPCM5_MODE_IPCM5_AUTO_LINK_SHIFT     1
#define IPC_IPCM5_MODE_IPCM5_AUTO_LINK_MASK      0x00000002
#define IPC_IPCM5_MSET         0x0154
#define IPC_IPCM5_MCLR         0x0158
#define IPC_IPCM5_MSTATUS      0x015c
#define IPC_IPCM5_SEND         0x0160
#define IPC_IPCM5_SEND_IPCM5_SEND_SHIFT          0
#define IPC_IPCM5_SEND_IPCM5_SEND_MASK           0x00000003
#define IPC_IPCM5_DAT_0        0x0164
#define IPC_IPCM5_DAT_1        0x0168
#define IPC_IPCM5_DAT_2        0x016c
#define IPC_IPCM5_DAT_3        0x0170
#define IPC_IPCM5_DAT_4        0x0174
#define IPC_IPCM5_DAT_5        0x0178
#define IPC_IPCM5_DAT_6        0x017c
#define IPC_IPCM6_SR           0x0180
#define IPC_IPCM6_DSET         0x0184
#define IPC_IPCM6_DCLR         0x0188
#define IPC_IPCM6_DSTATUS      0x018c
#define IPC_IPCM6_MODE         0x0190
#define IPC_IPCM6_MODE_IPCM6_AUTO_ACK_SHIFT      0
#define IPC_IPCM6_MODE_IPCM6_AUTO_ACK_MASK       0x00000001
#define IPC_IPCM6_MODE_IPCM6_AUTO_LINK_SHIFT     1
#define IPC_IPCM6_MODE_IPCM6_AUTO_LINK_MASK      0x00000002
#define IPC_IPCM6_MSET         0x0194
#define IPC_IPCM6_MCLR         0x0198
#define IPC_IPCM6_MSTATUS      0x019c
#define IPC_IPCM6_SEND         0x01a0
#define IPC_IPCM6_SEND_IPCM6_SEND_SHIFT          0
#define IPC_IPCM6_SEND_IPCM6_SEND_MASK           0x00000003
#define IPC_IPCM6_DAT_0        0x01a4
#define IPC_IPCM6_DAT_1        0x01a8
#define IPC_IPCM6_DAT_2        0x01ac
#define IPC_IPCM6_DAT_3        0x01b0
#define IPC_IPCM6_DAT_4        0x01b4
#define IPC_IPCM6_DAT_5        0x01b8
#define IPC_IPCM6_DAT_6        0x01bc
#define IPC_IPCM7_SR           0x01c0
#define IPC_IPCM7_DSET         0x01c4
#define IPC_IPCM7_DCLR         0x01c8
#define IPC_IPCM7_DSTATUS      0x01cc
#define IPC_IPCM7_MODE         0x01d0
#define IPC_IPCM7_MODE_IPCM7_AUTO_ACK_SHIFT      0
#define IPC_IPCM7_MODE_IPCM7_AUTO_ACK_MASK       0x00000001
#define IPC_IPCM7_MODE_IPCM7_AUTO_LINK_SHIFT     1
#define IPC_IPCM7_MODE_IPCM7_AUTO_LINK_MASK      0x00000002
#define IPC_IPCM7_MSET         0x01d4
#define IPC_IPCM7_MCLR         0x01d8
#define IPC_IPCM7_MSTATUS      0x01dc
#define IPC_IPCM7_SEND         0x01e0
#define IPC_IPCM7_SEND_IPCM7_SEND_SHIFT          0
#define IPC_IPCM7_SEND_IPCM7_SEND_MASK           0x00000003
#define IPC_IPCM7_DAT_0        0x01e4
#define IPC_IPCM7_DAT_1        0x01e8
#define IPC_IPCM7_DAT_2        0x01ec
#define IPC_IPCM7_DAT_3        0x01f0
#define IPC_IPCM7_DAT_4        0x01f4
#define IPC_IPCM7_DAT_5        0x01f8
#define IPC_IPCM7_DAT_6        0x01fc
#define IPC_IPCM8_SR           0x0200
#define IPC_IPCM8_DSET         0x0204
#define IPC_IPCM8_DCLR         0x0208
#define IPC_IPCM8_DSTATUS      0x020c
#define IPC_IPCM8_MODE         0x0210
#define IPC_IPCM8_MODE_IPCM8_AUTO_ACK_SHIFT      0
#define IPC_IPCM8_MODE_IPCM8_AUTO_ACK_MASK       0x00000001
#define IPC_IPCM8_MODE_IPCM8_AUTO_LINK_SHIFT     1
#define IPC_IPCM8_MODE_IPCM8_AUTO_LINK_MASK      0x00000002
#define IPC_IPCM8_MSET         0x0214
#define IPC_IPCM8_MCLR         0x0218
#define IPC_IPCM8_MSTATUS      0x021c
#define IPC_IPCM8_SEND         0x0220
#define IPC_IPCM8_SEND_IPCM8_SEND_SHIFT          0
#define IPC_IPCM8_SEND_IPCM8_SEND_MASK           0x00000003
#define IPC_IPCM8_DAT_0        0x0224
#define IPC_IPCM8_DAT_1        0x0228
#define IPC_IPCM8_DAT_2        0x022c
#define IPC_IPCM8_DAT_3        0x0230
#define IPC_IPCM8_DAT_4        0x0234
#define IPC_IPCM8_DAT_5        0x0238
#define IPC_IPCM8_DAT_6        0x023c
#define IPC_IPCM9_SR           0x0240
#define IPC_IPCM9_DSET         0x0244
#define IPC_IPCM9_DCLR         0x0248
#define IPC_IPCM9_DSTATUS      0x024c
#define IPC_IPCM9_MODE         0x0250
#define IPC_IPCM9_MODE_IPCM9_AUTO_ACK_SHIFT      0
#define IPC_IPCM9_MODE_IPCM9_AUTO_ACK_MASK       0x00000001
#define IPC_IPCM9_MODE_IPCM9_AUTO_LINK_SHIFT     1
#define IPC_IPCM9_MODE_IPCM9_AUTO_LINK_MASK      0x00000002
#define IPC_IPCM9_MSET         0x0254
#define IPC_IPCM9_MCLR         0x0258
#define IPC_IPCM9_MSTATUS      0x025c
#define IPC_IPCM9_SEND         0x0260
#define IPC_IPCM9_SEND_IPCM9_SEND_SHIFT          0
#define IPC_IPCM9_SEND_IPCM9_SEND_MASK           0x00000003
#define IPC_IPCM9_DAT_0        0x0264
#define IPC_IPCM9_DAT_1        0x0268
#define IPC_IPCM9_DAT_2        0x026c
#define IPC_IPCM9_DAT_3        0x0270
#define IPC_IPCM9_DAT_4        0x0274
#define IPC_IPCM9_DAT_5        0x0278
#define IPC_IPCM9_DAT_6        0x027c
#define IPC_IPCM10_SR          0x0280
#define IPC_IPCM10_DSET        0x0284
#define IPC_IPCM10_DCLR        0x0288
#define IPC_IPCM10_DSTATUS     0x028c
#define IPC_IPCM10_MODE        0x0290
#define IPC_IPCM10_MODE_IPCM10_AUTO_ACK_SHIFT    0
#define IPC_IPCM10_MODE_IPCM10_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM10_MODE_IPCM10_AUTO_LINK_SHIFT   1
#define IPC_IPCM10_MODE_IPCM10_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM10_MSET        0x0294
#define IPC_IPCM10_MCLR        0x0298
#define IPC_IPCM10_MSTATUS     0x029c
#define IPC_IPCM10_SEND        0x02a0
#define IPC_IPCM10_SEND_IPCM10_SEND_SHIFT        0
#define IPC_IPCM10_SEND_IPCM10_SEND_MASK         0x00000003
#define IPC_IPCM10_DAT_0       0x02a4
#define IPC_IPCM10_DAT_1       0x02a8
#define IPC_IPCM10_DAT_2       0x02ac
#define IPC_IPCM10_DAT_3       0x02b0
#define IPC_IPCM10_DAT_4       0x02b4
#define IPC_IPCM10_DAT_5       0x02b8
#define IPC_IPCM10_DAT_6       0x02bc
#define IPC_IPCM11_SR          0x02c0
#define IPC_IPCM11_DSET        0x02c4
#define IPC_IPCM11_DCLR        0x02c8
#define IPC_IPCM11_DSTATUS     0x02cc
#define IPC_IPCM11_MODE        0x02d0
#define IPC_IPCM11_MODE_IPCM11_AUTO_ACK_SHIFT    0
#define IPC_IPCM11_MODE_IPCM11_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM11_MODE_IPCM11_AUTO_LINK_SHIFT   1
#define IPC_IPCM11_MODE_IPCM11_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM11_MSET        0x02d4
#define IPC_IPCM11_MCLR        0x02d8
#define IPC_IPCM11_MSTATUS     0x02dc
#define IPC_IPCM11_SEND        0x02e0
#define IPC_IPCM11_SEND_IPCM11_SEND_SHIFT        0
#define IPC_IPCM11_SEND_IPCM11_SEND_MASK         0x00000003
#define IPC_IPCM11_DAT_0       0x02e4
#define IPC_IPCM11_DAT_1       0x02e8
#define IPC_IPCM11_DAT_2       0x02ec
#define IPC_IPCM11_DAT_3       0x02f0
#define IPC_IPCM11_DAT_4       0x02f4
#define IPC_IPCM11_DAT_5       0x02f8
#define IPC_IPCM11_DAT_6       0x02fc
#define IPC_IPCM12_SR          0x0300
#define IPC_IPCM12_DSET        0x0304
#define IPC_IPCM12_DCLR        0x0308
#define IPC_IPCM12_DSTATUS     0x030c
#define IPC_IPCM12_MODE        0x0310
#define IPC_IPCM12_MODE_IPCM12_AUTO_ACK_SHIFT    0
#define IPC_IPCM12_MODE_IPCM12_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM12_MODE_IPCM12_AUTO_LINK_SHIFT   1
#define IPC_IPCM12_MODE_IPCM12_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM12_MSET        0x0314
#define IPC_IPCM12_MCLR        0x0318
#define IPC_IPCM12_MSTATUS     0x031c
#define IPC_IPCM12_SEND        0x0320
#define IPC_IPCM12_SEND_IPCM12_SEND_SHIFT        0
#define IPC_IPCM12_SEND_IPCM12_SEND_MASK         0x00000003
#define IPC_IPCM12_DAT_0       0x0324
#define IPC_IPCM12_DAT_1       0x0328
#define IPC_IPCM12_DAT_2       0x032c
#define IPC_IPCM12_DAT_3       0x0330
#define IPC_IPCM12_DAT_4       0x0334
#define IPC_IPCM12_DAT_5       0x0338
#define IPC_IPCM12_DAT_6       0x033c
#define IPC_IPCM13_SR          0x0340
#define IPC_IPCM13_DSET        0x0344
#define IPC_IPCM13_DCLR        0x0348
#define IPC_IPCM13_DSTATUS     0x034c
#define IPC_IPCM13_MODE        0x0350
#define IPC_IPCM13_MODE_IPCM13_AUTO_ACK_SHIFT    0
#define IPC_IPCM13_MODE_IPCM13_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM13_MODE_IPCM13_AUTO_LINK_SHIFT   1
#define IPC_IPCM13_MODE_IPCM13_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM13_MSET        0x0354
#define IPC_IPCM13_MCLR        0x0358
#define IPC_IPCM13_MSTATUS     0x035c
#define IPC_IPCM13_SEND        0x0360
#define IPC_IPCM13_SEND_IPCM13_SEND_SHIFT        0
#define IPC_IPCM13_SEND_IPCM13_SEND_MASK         0x00000003
#define IPC_IPCM13_DAT_0       0x0364
#define IPC_IPCM13_DAT_1       0x0368
#define IPC_IPCM13_DAT_2       0x036c
#define IPC_IPCM13_DAT_3       0x0370
#define IPC_IPCM13_DAT_4       0x0374
#define IPC_IPCM13_DAT_5       0x0378
#define IPC_IPCM13_DAT_6       0x037c
#define IPC_IPCM14_SR          0x0380
#define IPC_IPCM14_DSET        0x0384
#define IPC_IPCM14_DCLR        0x0388
#define IPC_IPCM14_DSTATUS     0x038c
#define IPC_IPCM14_MODE        0x0390
#define IPC_IPCM14_MODE_IPCM14_AUTO_ACK_SHIFT    0
#define IPC_IPCM14_MODE_IPCM14_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM14_MODE_IPCM14_AUTO_LINK_SHIFT   1
#define IPC_IPCM14_MODE_IPCM14_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM14_MSET        0x0394
#define IPC_IPCM14_MCLR        0x0398
#define IPC_IPCM14_MSTATUS     0x039c
#define IPC_IPCM14_SEND        0x03a0
#define IPC_IPCM14_SEND_IPCM14_SEND_SHIFT        0
#define IPC_IPCM14_SEND_IPCM14_SEND_MASK         0x00000003
#define IPC_IPCM14_DAT_0       0x03a4
#define IPC_IPCM14_DAT_1       0x03a8
#define IPC_IPCM14_DAT_2       0x03ac
#define IPC_IPCM14_DAT_3       0x03b0
#define IPC_IPCM14_DAT_4       0x03b4
#define IPC_IPCM14_DAT_5       0x03b8
#define IPC_IPCM14_DAT_6       0x03bc
#define IPC_IPCM15_SR          0x03c0
#define IPC_IPCM15_DSET        0x03c4
#define IPC_IPCM15_DCLR        0x03c8
#define IPC_IPCM15_DSTATUS     0x03cc
#define IPC_IPCM15_MODE        0x03d0
#define IPC_IPCM15_MODE_IPCM15_AUTO_ACK_SHIFT    0
#define IPC_IPCM15_MODE_IPCM15_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM15_MODE_IPCM15_AUTO_LINK_SHIFT   1
#define IPC_IPCM15_MODE_IPCM15_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM15_MSET        0x03d4
#define IPC_IPCM15_MCLR        0x03d8
#define IPC_IPCM15_MSTATUS     0x03dc
#define IPC_IPCM15_SEND        0x03e0
#define IPC_IPCM15_SEND_IPCM15_SEND_SHIFT        0
#define IPC_IPCM15_SEND_IPCM15_SEND_MASK         0x00000003
#define IPC_IPCM15_DAT_0       0x03e4
#define IPC_IPCM15_DAT_1       0x03e8
#define IPC_IPCM15_DAT_2       0x03ec
#define IPC_IPCM15_DAT_3       0x03f0
#define IPC_IPCM15_DAT_4       0x03f4
#define IPC_IPCM15_DAT_5       0x03f8
#define IPC_IPCM15_DAT_6       0x03fc
#define IPC_IPCM16_SR          0x0400
#define IPC_IPCM16_DSET        0x0404
#define IPC_IPCM16_DCLR        0x0408
#define IPC_IPCM16_DSTATUS     0x040c
#define IPC_IPCM16_MODE        0x0410
#define IPC_IPCM16_MODE_IPCM16_AUTO_ACK_SHIFT    0
#define IPC_IPCM16_MODE_IPCM16_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM16_MODE_IPCM16_AUTO_LINK_SHIFT   1
#define IPC_IPCM16_MODE_IPCM16_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM16_MSET        0x0414
#define IPC_IPCM16_MCLR        0x0418
#define IPC_IPCM16_MSTATUS     0x041c
#define IPC_IPCM16_SEND        0x0420
#define IPC_IPCM16_SEND_IPCM16_SEND_SHIFT        0
#define IPC_IPCM16_SEND_IPCM16_SEND_MASK         0x00000003
#define IPC_IPCM16_DAT_0       0x0424
#define IPC_IPCM16_DAT_1       0x0428
#define IPC_IPCM16_DAT_2       0x042c
#define IPC_IPCM16_DAT_3       0x0430
#define IPC_IPCM16_DAT_4       0x0434
#define IPC_IPCM16_DAT_5       0x0438
#define IPC_IPCM16_DAT_6       0x043c
#define IPC_IPCM17_SR          0x0440
#define IPC_IPCM17_DSET        0x0444
#define IPC_IPCM17_DCLR        0x0448
#define IPC_IPCM17_DSTATUS     0x044c
#define IPC_IPCM17_MODE        0x0450
#define IPC_IPCM17_MODE_IPCM17_AUTO_ACK_SHIFT    0
#define IPC_IPCM17_MODE_IPCM17_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM17_MODE_IPCM17_AUTO_LINK_SHIFT   1
#define IPC_IPCM17_MODE_IPCM17_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM17_MSET        0x0454
#define IPC_IPCM17_MCLR        0x0458
#define IPC_IPCM17_MSTATUS     0x045c
#define IPC_IPCM17_SEND        0x0460
#define IPC_IPCM17_SEND_IPCM17_SEND_SHIFT        0
#define IPC_IPCM17_SEND_IPCM17_SEND_MASK         0x00000003
#define IPC_IPCM17_DAT_0       0x0464
#define IPC_IPCM17_DAT_1       0x0468
#define IPC_IPCM17_DAT_2       0x046c
#define IPC_IPCM17_DAT_3       0x0470
#define IPC_IPCM17_DAT_4       0x0474
#define IPC_IPCM17_DAT_5       0x0478
#define IPC_IPCM17_DAT_6       0x047c
#define IPC_IPCM18_SR          0x0480
#define IPC_IPCM18_DSET        0x0484
#define IPC_IPCM18_DCLR        0x0488
#define IPC_IPCM18_DSTATUS     0x048c
#define IPC_IPCM18_MODE        0x0490
#define IPC_IPCM18_MODE_IPCM18_AUTO_ACK_SHIFT    0
#define IPC_IPCM18_MODE_IPCM18_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM18_MODE_IPCM18_AUTO_LINK_SHIFT   1
#define IPC_IPCM18_MODE_IPCM18_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM18_MSET        0x0494
#define IPC_IPCM18_MCLR        0x0498
#define IPC_IPCM18_MSTATUS     0x049c
#define IPC_IPCM18_SEND        0x04a0
#define IPC_IPCM18_SEND_IPCM18_SEND_SHIFT        0
#define IPC_IPCM18_SEND_IPCM18_SEND_MASK         0x00000003
#define IPC_IPCM18_DAT_0       0x04a4
#define IPC_IPCM18_DAT_1       0x04a8
#define IPC_IPCM18_DAT_2       0x04ac
#define IPC_IPCM18_DAT_3       0x04b0
#define IPC_IPCM18_DAT_4       0x04b4
#define IPC_IPCM18_DAT_5       0x04b8
#define IPC_IPCM18_DAT_6       0x04bc
#define IPC_IPCM19_SR          0x04c0
#define IPC_IPCM19_DSET        0x04c4
#define IPC_IPCM19_DCLR        0x04c8
#define IPC_IPCM19_DSTATUS     0x04cc
#define IPC_IPCM19_MODE        0x04d0
#define IPC_IPCM19_MODE_IPCM19_AUTO_ACK_SHIFT    0
#define IPC_IPCM19_MODE_IPCM19_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM19_MODE_IPCM19_AUTO_LINK_SHIFT   1
#define IPC_IPCM19_MODE_IPCM19_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM19_MSET        0x04d4
#define IPC_IPCM19_MCLR        0x04d8
#define IPC_IPCM19_MSTATUS     0x04dc
#define IPC_IPCM19_SEND        0x04e0
#define IPC_IPCM19_SEND_IPCM19_SEND_SHIFT        0
#define IPC_IPCM19_SEND_IPCM19_SEND_MASK         0x00000003
#define IPC_IPCM19_DAT_0       0x04e4
#define IPC_IPCM19_DAT_1       0x04e8
#define IPC_IPCM19_DAT_2       0x04ec
#define IPC_IPCM19_DAT_3       0x04f0
#define IPC_IPCM19_DAT_4       0x04f4
#define IPC_IPCM19_DAT_5       0x04f8
#define IPC_IPCM19_DAT_6       0x04fc
#define IPC_IPCM20_SR          0x0500
#define IPC_IPCM20_DSET        0x0504
#define IPC_IPCM20_DCLR        0x0508
#define IPC_IPCM20_DSTATUS     0x050c
#define IPC_IPCM20_MODE        0x0510
#define IPC_IPCM20_MODE_IPCM20_AUTO_ACK_SHIFT    0
#define IPC_IPCM20_MODE_IPCM20_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM20_MODE_IPCM20_AUTO_LINK_SHIFT   1
#define IPC_IPCM20_MODE_IPCM20_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM20_MSET        0x0514
#define IPC_IPCM20_MCLR        0x0518
#define IPC_IPCM20_MSTATUS     0x051c
#define IPC_IPCM20_SEND        0x0520
#define IPC_IPCM20_SEND_IPCM20_SEND_SHIFT        0
#define IPC_IPCM20_SEND_IPCM20_SEND_MASK         0x00000003
#define IPC_IPCM20_DAT_0       0x0524
#define IPC_IPCM20_DAT_1       0x0528
#define IPC_IPCM20_DAT_2       0x052c
#define IPC_IPCM20_DAT_3       0x0530
#define IPC_IPCM20_DAT_4       0x0534
#define IPC_IPCM20_DAT_5       0x0538
#define IPC_IPCM20_DAT_6       0x053c
#define IPC_IPCM21_SR          0x0540
#define IPC_IPCM21_DSET        0x0544
#define IPC_IPCM21_DCLR        0x0548
#define IPC_IPCM21_DSTATUS     0x054c
#define IPC_IPCM21_MODE        0x0550
#define IPC_IPCM21_MODE_IPCM21_AUTO_ACK_SHIFT    0
#define IPC_IPCM21_MODE_IPCM21_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM21_MODE_IPCM21_AUTO_LINK_SHIFT   1
#define IPC_IPCM21_MODE_IPCM21_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM21_MSET        0x0554
#define IPC_IPCM21_MCLR        0x0558
#define IPC_IPCM21_MSTATUS     0x055c
#define IPC_IPCM21_SEND        0x0560
#define IPC_IPCM21_SEND_IPCM21_SEND_SHIFT        0
#define IPC_IPCM21_SEND_IPCM21_SEND_MASK         0x00000003
#define IPC_IPCM21_DAT_0       0x0564
#define IPC_IPCM21_DAT_1       0x0568
#define IPC_IPCM21_DAT_2       0x056c
#define IPC_IPCM21_DAT_3       0x0570
#define IPC_IPCM21_DAT_4       0x0574
#define IPC_IPCM21_DAT_5       0x0578
#define IPC_IPCM21_DAT_6       0x057c
#define IPC_IPCM22_SR          0x0580
#define IPC_IPCM22_DSET        0x0584
#define IPC_IPCM22_DCLR        0x0588
#define IPC_IPCM22_DSTATUS     0x058c
#define IPC_IPCM22_MODE        0x0590
#define IPC_IPCM22_MODE_IPCM22_AUTO_ACK_SHIFT    0
#define IPC_IPCM22_MODE_IPCM22_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM22_MODE_IPCM22_AUTO_LINK_SHIFT   1
#define IPC_IPCM22_MODE_IPCM22_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM22_MSET        0x0594
#define IPC_IPCM22_MCLR        0x0598
#define IPC_IPCM22_MSTATUS     0x059c
#define IPC_IPCM22_SEND        0x05a0
#define IPC_IPCM22_SEND_IPCM22_SEND_SHIFT        0
#define IPC_IPCM22_SEND_IPCM22_SEND_MASK         0x00000003
#define IPC_IPCM22_DAT_0       0x05a4
#define IPC_IPCM22_DAT_1       0x05a8
#define IPC_IPCM22_DAT_2       0x05ac
#define IPC_IPCM22_DAT_3       0x05b0
#define IPC_IPCM22_DAT_4       0x05b4
#define IPC_IPCM22_DAT_5       0x05b8
#define IPC_IPCM22_DAT_6       0x05bc
#define IPC_IPCM23_SR          0x05c0
#define IPC_IPCM23_DSET        0x05c4
#define IPC_IPCM23_DCLR        0x05c8
#define IPC_IPCM23_DSTATUS     0x05cc
#define IPC_IPCM23_MODE        0x05d0
#define IPC_IPCM23_MODE_IPCM23_AUTO_ACK_SHIFT    0
#define IPC_IPCM23_MODE_IPCM23_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM23_MODE_IPCM23_AUTO_LINK_SHIFT   1
#define IPC_IPCM23_MODE_IPCM23_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM23_MSET        0x05d4
#define IPC_IPCM23_MCLR        0x05d8
#define IPC_IPCM23_MSTATUS     0x05dc
#define IPC_IPCM23_SEND        0x05e0
#define IPC_IPCM23_SEND_IPCM23_SEND_SHIFT        0
#define IPC_IPCM23_SEND_IPCM23_SEND_MASK         0x00000003
#define IPC_IPCM23_DAT_0       0x05e4
#define IPC_IPCM23_DAT_1       0x05e8
#define IPC_IPCM23_DAT_2       0x05ec
#define IPC_IPCM23_DAT_3       0x05f0
#define IPC_IPCM23_DAT_4       0x05f4
#define IPC_IPCM23_DAT_5       0x05f8
#define IPC_IPCM23_DAT_6       0x05fc
#define IPC_IPCM24_SR          0x0600
#define IPC_IPCM24_DSET        0x0604
#define IPC_IPCM24_DCLR        0x0608
#define IPC_IPCM24_DSTATUS     0x060c
#define IPC_IPCM24_MODE        0x0610
#define IPC_IPCM24_MODE_IPCM24_AUTO_ACK_SHIFT    0
#define IPC_IPCM24_MODE_IPCM24_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM24_MODE_IPCM24_AUTO_LINK_SHIFT   1
#define IPC_IPCM24_MODE_IPCM24_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM24_MSET        0x0614
#define IPC_IPCM24_MCLR        0x0618
#define IPC_IPCM24_MSTATUS     0x061c
#define IPC_IPCM24_SEND        0x0620
#define IPC_IPCM24_SEND_IPCM24_SEND_SHIFT        0
#define IPC_IPCM24_SEND_IPCM24_SEND_MASK         0x00000003
#define IPC_IPCM24_DAT_0       0x0624
#define IPC_IPCM24_DAT_1       0x0628
#define IPC_IPCM24_DAT_2       0x062c
#define IPC_IPCM24_DAT_3       0x0630
#define IPC_IPCM24_DAT_4       0x0634
#define IPC_IPCM24_DAT_5       0x0638
#define IPC_IPCM24_DAT_6       0x063c
#define IPC_IPCM25_SR          0x0640
#define IPC_IPCM25_DSET        0x0644
#define IPC_IPCM25_DCLR        0x0648
#define IPC_IPCM25_DSTATUS     0x064c
#define IPC_IPCM25_MODE        0x0650
#define IPC_IPCM25_MODE_IPCM25_AUTO_ACK_SHIFT    0
#define IPC_IPCM25_MODE_IPCM25_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM25_MODE_IPCM25_AUTO_LINK_SHIFT   1
#define IPC_IPCM25_MODE_IPCM25_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM25_MSET        0x0654
#define IPC_IPCM25_MCLR        0x0658
#define IPC_IPCM25_MSTATUS     0x065c
#define IPC_IPCM25_SEND        0x0660
#define IPC_IPCM25_SEND_IPCM25_SEND_SHIFT        0
#define IPC_IPCM25_SEND_IPCM25_SEND_MASK         0x00000003
#define IPC_IPCM25_DAT_0       0x0664
#define IPC_IPCM25_DAT_1       0x0668
#define IPC_IPCM25_DAT_2       0x066c
#define IPC_IPCM25_DAT_3       0x0670
#define IPC_IPCM25_DAT_4       0x0674
#define IPC_IPCM25_DAT_5       0x0678
#define IPC_IPCM25_DAT_6       0x067c
#define IPC_IPCM26_SR          0x0680
#define IPC_IPCM26_DSET        0x0684
#define IPC_IPCM26_DCLR        0x0688
#define IPC_IPCM26_DSTATUS     0x068c
#define IPC_IPCM26_MODE        0x0690
#define IPC_IPCM26_MODE_IPCM26_AUTO_ACK_SHIFT    0
#define IPC_IPCM26_MODE_IPCM26_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM26_MODE_IPCM26_AUTO_LINK_SHIFT   1
#define IPC_IPCM26_MODE_IPCM26_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM26_MSET        0x0694
#define IPC_IPCM26_MCLR        0x0698
#define IPC_IPCM26_MSTATUS     0x069c
#define IPC_IPCM26_SEND        0x06a0
#define IPC_IPCM26_SEND_IPCM26_SEND_SHIFT        0
#define IPC_IPCM26_SEND_IPCM26_SEND_MASK         0x00000003
#define IPC_IPCM26_DAT_0       0x06a4
#define IPC_IPCM26_DAT_1       0x06a8
#define IPC_IPCM26_DAT_2       0x06ac
#define IPC_IPCM26_DAT_3       0x06b0
#define IPC_IPCM26_DAT_4       0x06b4
#define IPC_IPCM26_DAT_5       0x06b8
#define IPC_IPCM26_DAT_6       0x06bc
#define IPC_IPCM27_SR          0x06c0
#define IPC_IPCM27_DSET        0x06c4
#define IPC_IPCM27_DCLR        0x06c8
#define IPC_IPCM27_DSTATUS     0x06cc
#define IPC_IPCM27_MODE        0x06d0
#define IPC_IPCM27_MODE_IPCM27_AUTO_ACK_SHIFT    0
#define IPC_IPCM27_MODE_IPCM27_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM27_MODE_IPCM27_AUTO_LINK_SHIFT   1
#define IPC_IPCM27_MODE_IPCM27_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM27_MSET        0x06d4
#define IPC_IPCM27_MCLR        0x06d8
#define IPC_IPCM27_MSTATUS     0x06dc
#define IPC_IPCM27_SEND        0x06e0
#define IPC_IPCM27_SEND_IPCM27_SEND_SHIFT        0
#define IPC_IPCM27_SEND_IPCM27_SEND_MASK         0x00000003
#define IPC_IPCM27_DAT_0       0x06e4
#define IPC_IPCM27_DAT_1       0x06e8
#define IPC_IPCM27_DAT_2       0x06ec
#define IPC_IPCM27_DAT_3       0x06f0
#define IPC_IPCM27_DAT_4       0x06f4
#define IPC_IPCM27_DAT_5       0x06f8
#define IPC_IPCM27_DAT_6       0x06fc
#define IPC_IPCM28_SR          0x0700
#define IPC_IPCM28_DSET        0x0704
#define IPC_IPCM28_DCLR        0x0708
#define IPC_IPCM28_DSTATUS     0x070c
#define IPC_IPCM28_MODE        0x0710
#define IPC_IPCM28_MODE_IPCM28_AUTO_ACK_SHIFT    0
#define IPC_IPCM28_MODE_IPCM28_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM28_MODE_IPCM28_AUTO_LINK_SHIFT   1
#define IPC_IPCM28_MODE_IPCM28_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM28_MSET        0x0714
#define IPC_IPCM28_MCLR        0x0718
#define IPC_IPCM28_MSTATUS     0x071c
#define IPC_IPCM28_SEND        0x0720
#define IPC_IPCM28_SEND_IPCM28_SEND_SHIFT        0
#define IPC_IPCM28_SEND_IPCM28_SEND_MASK         0x00000003
#define IPC_IPCM28_DAT_0       0x0724
#define IPC_IPCM28_DAT_1       0x0728
#define IPC_IPCM28_DAT_2       0x072c
#define IPC_IPCM28_DAT_3       0x0730
#define IPC_IPCM28_DAT_4       0x0734
#define IPC_IPCM28_DAT_5       0x0738
#define IPC_IPCM28_DAT_6       0x073c
#define IPC_IPCM29_SR          0x0740
#define IPC_IPCM29_DSET        0x0744
#define IPC_IPCM29_DCLR        0x0748
#define IPC_IPCM29_DSTATUS     0x074c
#define IPC_IPCM29_MODE        0x0750
#define IPC_IPCM29_MODE_IPCM29_AUTO_ACK_SHIFT    0
#define IPC_IPCM29_MODE_IPCM29_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM29_MODE_IPCM29_AUTO_LINK_SHIFT   1
#define IPC_IPCM29_MODE_IPCM29_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM29_MSET        0x0754
#define IPC_IPCM29_MCLR        0x0758
#define IPC_IPCM29_MSTATUS     0x075c
#define IPC_IPCM29_SEND        0x0760
#define IPC_IPCM29_SEND_IPCM29_SEND_SHIFT        0
#define IPC_IPCM29_SEND_IPCM29_SEND_MASK         0x00000003
#define IPC_IPCM29_DAT_0       0x0764
#define IPC_IPCM29_DAT_1       0x0768
#define IPC_IPCM29_DAT_2       0x076c
#define IPC_IPCM29_DAT_3       0x0770
#define IPC_IPCM29_DAT_4       0x0774
#define IPC_IPCM29_DAT_5       0x0778
#define IPC_IPCM29_DAT_6       0x077c
#define IPC_IPCM30_SR          0x0780
#define IPC_IPCM30_DSET        0x0784
#define IPC_IPCM30_DCLR        0x0788
#define IPC_IPCM30_DSTATUS     0x078c
#define IPC_IPCM30_MODE        0x0790
#define IPC_IPCM30_MODE_IPCM30_AUTO_ACK_SHIFT    0
#define IPC_IPCM30_MODE_IPCM30_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM30_MODE_IPCM30_AUTO_LINK_SHIFT   1
#define IPC_IPCM30_MODE_IPCM30_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM30_MSET        0x0794
#define IPC_IPCM30_MCLR        0x0798
#define IPC_IPCM30_MSTATUS     0x079c
#define IPC_IPCM30_SEND        0x07a0
#define IPC_IPCM30_SEND_IPCM30_SEND_SHIFT        0
#define IPC_IPCM30_SEND_IPCM30_SEND_MASK         0x00000003
#define IPC_IPCM30_DAT_0       0x07a4
#define IPC_IPCM30_DAT_1       0x07a8
#define IPC_IPCM30_DAT_2       0x07ac
#define IPC_IPCM30_DAT_3       0x07b0
#define IPC_IPCM30_DAT_4       0x07b4
#define IPC_IPCM30_DAT_5       0x07b8
#define IPC_IPCM30_DAT_6       0x07bc
#define IPC_IPCM31_SR          0x07c0
#define IPC_IPCM31_DSET        0x07c4
#define IPC_IPCM31_DCLR        0x07c8
#define IPC_IPCM31_DSTATUS     0x07cc
#define IPC_IPCM31_MODE        0x07d0
#define IPC_IPCM31_MODE_IPCM31_AUTO_ACK_SHIFT    0
#define IPC_IPCM31_MODE_IPCM31_AUTO_ACK_MASK     0x00000001
#define IPC_IPCM31_MODE_IPCM31_AUTO_LINK_SHIFT   1
#define IPC_IPCM31_MODE_IPCM31_AUTO_LINK_MASK    0x00000002
#define IPC_IPCM31_MSET        0x07d4
#define IPC_IPCM31_MCLR        0x07d8
#define IPC_IPCM31_MSTATUS     0x07dc
#define IPC_IPCM31_SEND        0x07e0
#define IPC_IPCM31_SEND_IPCM31_SEND_SHIFT        0
#define IPC_IPCM31_SEND_IPCM31_SEND_MASK         0x00000003
#define IPC_IPCM31_DAT_0       0x07e4
#define IPC_IPCM31_DAT_1       0x07e8
#define IPC_IPCM31_DAT_2       0x07ec
#define IPC_IPCM31_DAT_3       0x07f0
#define IPC_IPCM31_DAT_4       0x07f4
#define IPC_IPCM31_DAT_5       0x07f8
#define IPC_IPCM31_DAT_6       0x07fc
#define IPC_IPCM_MIS0          0x0800
#define IPC_IPCM_RIS0          0x0804
#define IPC_IPCM_MIS1          0x0808
#define IPC_IPCM_RIS1          0x080c
#define IPC_IPCM_MIS2          0x0810
#define IPC_IPCM_RIS2          0x0814
#define IPC_IPCM_MIS3          0x0818
#define IPC_IPCM_RIS3          0x081c
#define IPC_IPCM_MIS4          0x0820
#define IPC_IPCM_RIS4          0x0824
#define IPC_IPCM_MIS5          0x0828
#define IPC_IPCM_RIS5          0x082c
#define IPC_IPCM_MIS6          0x0830
#define IPC_IPCM_RIS6          0x0834
#define IPC_IPCM_MIS7          0x0838
#define IPC_IPCM_RIS7          0x083c
#define IPC_IPCM_MIS8          0x0840
#define IPC_IPCM_RIS8          0x0844
#define IPC_IPCM_MIS9          0x0848
#define IPC_IPCM_RIS9          0x084c
#define IPC_IPCM_MIS10         0x0850
#define IPC_IPCM_RIS10         0x0854
#define IPC_IPCM_MIS11         0x0858
#define IPC_IPCM_RIS11         0x085c
#define IPC_IPCM_MIS12         0x0860
#define IPC_IPCM_RIS12         0x0864
#define IPC_IPCM_MIS13         0x0868
#define IPC_IPCM_RIS13         0x086c
#define IPC_IPCM_MIS14         0x0870
#define IPC_IPCM_RIS14         0x0874
#define IPC_IPCM_MIS15         0x0878
#define IPC_IPCM_RIS15         0x087c
#define IPC_IPCM_MIS16         0x0880
#define IPC_IPCM_RIS16         0x0884
#define IPC_IPCM_MIS17         0x0888
#define IPC_IPCM_RIS17         0x088c
#define IPC_IPCM_MIS18         0x0890
#define IPC_IPCM_RIS18         0x0894
#define IPC_IPCM_MIS19         0x0898
#define IPC_IPCM_RIS19         0x089c
#define IPC_IPCM_MIS20         0x08a0
#define IPC_IPCM_RIS20         0x08a4
#define IPC_IPCM_MIS21         0x08a8
#define IPC_IPCM_RIS21         0x08ac
#define IPC_IPCM_MIS22         0x08b0
#define IPC_IPCM_RIS22         0x08b4
#define IPC_IPCM_MIS23         0x08b8
#define IPC_IPCM_RIS23         0x08bc
#define IPC_IPCM_MIS24         0x08c0
#define IPC_IPCM_RIS24         0x08c4
#define IPC_IPCM_MIS25         0x08c8
#define IPC_IPCM_RIS25         0x08cc
#define IPC_IPCM_MIS26         0x08d0
#define IPC_IPCM_RIS26         0x08d4
#define IPC_IPCM_MIS27         0x08d8
#define IPC_IPCM_RIS27         0x08dc
#define IPC_IPCM_MIS28         0x08e0
#define IPC_IPCM_RIS28         0x08e4
#define IPC_IPCM_MIS29         0x08e8
#define IPC_IPCM_RIS29         0x08ec
#define IPC_IPCM_MIS30         0x08f0
#define IPC_IPCM_RIS30         0x08f4
#define IPC_IPCM_MIS31         0x08f8
#define IPC_IPCM_RIS31         0x08fc
#define IPC_IPCM_CFG_STAT      0x0900
#define IPC_IPCM_CFG_STAT_DATA_WORDS_SHIFT       0
#define IPC_IPCM_CFG_STAT_DATA_WORDS_MASK        0x0000000f
#define IPC_IPCM_CFG_STAT_INTERRUPTS_SHIFT       8
#define IPC_IPCM_CFG_STAT_INTERRUPTS_MASK        0x00003f00
#define IPC_IPCM_CFG_STAT_MAILBOXES_SHIFT        16
#define IPC_IPCM_CFG_STAT_MAILBOXES_MASK         0x003f0000
#define IPC_SEC_BYPASS_LOW     0x0904
#define IPC_SEC_BYPASS_LOW_BYPASS_LOW_SHIFT      0
#define IPC_SEC_BYPASS_LOW_BYPASS_LOW_MASK       0x0000ffff
#define IPC_SEC_BYPASS_HIGH    0x0908
#define IPC_SEC_BYPASS_HIGH_BYPASS_HIGH_SHIFT    0
#define IPC_SEC_BYPASS_HIGH_BYPASS_HIGH_MASK     0x0000ffff
#define IPC_SEC_MID_CFG        0x090c
#define IPC_SEC_MID_CFG_SEC_MID_CFG0_SHIFT       0
#define IPC_SEC_MID_CFG_SEC_MID_CFG0_MASK        0x000000ff
#define IPC_SEC_MID_CFG_SEC_MID_CFG1_SHIFT       8
#define IPC_SEC_MID_CFG_SEC_MID_CFG1_MASK        0x0000ff00
#define IPC_SEC_MID_CFG_SEC_MID_CFG2_SHIFT       16
#define IPC_SEC_MID_CFG_SEC_MID_CFG2_MASK        0x00ff0000
#define IPC_SEC_MID_CFG_SEC_MID_CFG3_SHIFT       24
#define IPC_SEC_MID_CFG_SEC_MID_CFG3_MASK        0xff000000
#define IPC_SEC_BEST           0x0910
#define IPC_SEC_BEST_SEC_BEST_SHIFT              0
#define IPC_SEC_BEST_SEC_BEST_MASK               0x000000ff
#define IPC_IPCM0_DATA_0       0x0a00
#define IPC_IPCM0_DATA_1       0x0a04
#define IPC_IPCM0_DATA_2       0x0a08
#define IPC_IPCM0_DATA_3       0x0a0c
#define IPC_IPCM0_DATA_4       0x0a10
#define IPC_IPCM0_DATA_5       0x0a14
#define IPC_IPCM0_DATA_6       0x0a18
#define IPC_IPCM0_DATA_7       0x0a1c
#define IPC_IPCM1_DATA_0       0x0a20
#define IPC_IPCM1_DATA_1       0x0a24
#define IPC_IPCM1_DATA_2       0x0a28
#define IPC_IPCM1_DATA_3       0x0a2c
#define IPC_IPCM1_DATA_4       0x0a30
#define IPC_IPCM1_DATA_5       0x0a34
#define IPC_IPCM1_DATA_6       0x0a38
#define IPC_IPCM1_DATA_7       0x0a3c
#define IPC_IPCM2_DATA_0       0x0a40
#define IPC_IPCM2_DATA_1       0x0a44
#define IPC_IPCM2_DATA_2       0x0a48
#define IPC_IPCM2_DATA_3       0x0a4c
#define IPC_IPCM2_DATA_4       0x0a50
#define IPC_IPCM2_DATA_5       0x0a54
#define IPC_IPCM2_DATA_6       0x0a58
#define IPC_IPCM2_DATA_7       0x0a5c
#define IPC_IPCM3_DATA_0       0x0a60
#define IPC_IPCM3_DATA_1       0x0a64
#define IPC_IPCM3_DATA_2       0x0a68
#define IPC_IPCM3_DATA_3       0x0a6c
#define IPC_IPCM3_DATA_4       0x0a70
#define IPC_IPCM3_DATA_5       0x0a74
#define IPC_IPCM3_DATA_6       0x0a78
#define IPC_IPCM3_DATA_7       0x0a7c
#define IPC_IPCM4_DATA_0       0x0a80
#define IPC_IPCM4_DATA_1       0x0a84
#define IPC_IPCM4_DATA_2       0x0a88
#define IPC_IPCM4_DATA_3       0x0a8c
#define IPC_IPCM4_DATA_4       0x0a90
#define IPC_IPCM4_DATA_5       0x0a94
#define IPC_IPCM4_DATA_6       0x0a98
#define IPC_IPCM4_DATA_7       0x0a9c
#define IPC_IPCM5_DATA_0       0x0aa0
#define IPC_IPCM5_DATA_1       0x0aa4
#define IPC_IPCM5_DATA_2       0x0aa8
#define IPC_IPCM5_DATA_3       0x0aac
#define IPC_IPCM5_DATA_4       0x0ab0
#define IPC_IPCM5_DATA_5       0x0ab4
#define IPC_IPCM5_DATA_6       0x0ab8
#define IPC_IPCM5_DATA_7       0x0abc
#define IPC_IPCM6_DATA_0       0x0ac0
#define IPC_IPCM6_DATA_1       0x0ac4
#define IPC_IPCM6_DATA_2       0x0ac8
#define IPC_IPCM6_DATA_3       0x0acc
#define IPC_IPCM6_DATA_4       0x0ad0
#define IPC_IPCM6_DATA_5       0x0ad4
#define IPC_IPCM6_DATA_6       0x0ad8
#define IPC_IPCM6_DATA_7       0x0adc
#define IPC_IPCM7_DATA_0       0x0ae0
#define IPC_IPCM7_DATA_1       0x0ae4
#define IPC_IPCM7_DATA_2       0x0ae8
#define IPC_IPCM7_DATA_3       0x0aec
#define IPC_IPCM7_DATA_4       0x0af0
#define IPC_IPCM7_DATA_5       0x0af4
#define IPC_IPCM7_DATA_6       0x0af8
#define IPC_IPCM7_DATA_7       0x0afc
#define IPC_IPCM8_DATA_0       0x0b00
#define IPC_IPCM8_DATA_1       0x0b04
#define IPC_IPCM8_DATA_2       0x0b08
#define IPC_IPCM8_DATA_3       0x0b0c
#define IPC_IPCM8_DATA_4       0x0b10
#define IPC_IPCM8_DATA_5       0x0b14
#define IPC_IPCM8_DATA_6       0x0b18
#define IPC_IPCM8_DATA_7       0x0b1c
#define IPC_IPCM9_DATA_0       0x0b20
#define IPC_IPCM9_DATA_1       0x0b24
#define IPC_IPCM9_DATA_2       0x0b28
#define IPC_IPCM9_DATA_3       0x0b2c
#define IPC_IPCM9_DATA_4       0x0b30
#define IPC_IPCM9_DATA_5       0x0b34
#define IPC_IPCM9_DATA_6       0x0b38
#define IPC_IPCM9_DATA_7       0x0b3c
#define IPC_IPCM10_DATA_0      0x0b40
#define IPC_IPCM10_DATA_1      0x0b44
#define IPC_IPCM10_DATA_2      0x0b48
#define IPC_IPCM10_DATA_3      0x0b4c
#define IPC_IPCM10_DATA_4      0x0b50
#define IPC_IPCM10_DATA_5      0x0b54
#define IPC_IPCM10_DATA_6      0x0b58
#define IPC_IPCM10_DATA_7      0x0b5c
#define IPC_IPCM11_DATA_0      0x0b60
#define IPC_IPCM11_DATA_1      0x0b64
#define IPC_IPCM11_DATA_2      0x0b68
#define IPC_IPCM11_DATA_3      0x0b6c
#define IPC_IPCM11_DATA_4      0x0b70
#define IPC_IPCM11_DATA_5      0x0b74
#define IPC_IPCM11_DATA_6      0x0b78
#define IPC_IPCM11_DATA_7      0x0b7c
#define IPC_IPCM12_DATA_0      0x0b80
#define IPC_IPCM12_DATA_1      0x0b84
#define IPC_IPCM12_DATA_2      0x0b88
#define IPC_IPCM12_DATA_3      0x0b8c
#define IPC_IPCM12_DATA_4      0x0b90
#define IPC_IPCM12_DATA_5      0x0b94
#define IPC_IPCM12_DATA_6      0x0b98
#define IPC_IPCM12_DATA_7      0x0b9c
#define IPC_IPCM13_DATA_0      0x0ba0
#define IPC_IPCM13_DATA_1      0x0ba4
#define IPC_IPCM13_DATA_2      0x0ba8
#define IPC_IPCM13_DATA_3      0x0bac
#define IPC_IPCM13_DATA_4      0x0bb0
#define IPC_IPCM13_DATA_5      0x0bb4
#define IPC_IPCM13_DATA_6      0x0bb8
#define IPC_IPCM13_DATA_7      0x0bbc
#define IPC_IPCM14_DATA_0      0x0bc0
#define IPC_IPCM14_DATA_1      0x0bc4
#define IPC_IPCM14_DATA_2      0x0bc8
#define IPC_IPCM14_DATA_3      0x0bcc
#define IPC_IPCM14_DATA_4      0x0bd0
#define IPC_IPCM14_DATA_5      0x0bd4
#define IPC_IPCM14_DATA_6      0x0bd8
#define IPC_IPCM14_DATA_7      0x0bdc
#define IPC_IPCM15_DATA_0      0x0be0
#define IPC_IPCM15_DATA_1      0x0be4
#define IPC_IPCM15_DATA_2      0x0be8
#define IPC_IPCM15_DATA_3      0x0bec
#define IPC_IPCM15_DATA_4      0x0bf0
#define IPC_IPCM15_DATA_5      0x0bf4
#define IPC_IPCM15_DATA_6      0x0bf8
#define IPC_IPCM15_DATA_7      0x0bfc
#define IPC_IPCM16_DATA_0      0x0c00
#define IPC_IPCM16_DATA_1      0x0c04
#define IPC_IPCM16_DATA_2      0x0c08
#define IPC_IPCM16_DATA_3      0x0c0c
#define IPC_IPCM16_DATA_4      0x0c10
#define IPC_IPCM16_DATA_5      0x0c14
#define IPC_IPCM16_DATA_6      0x0c18
#define IPC_IPCM16_DATA_7      0x0c1c
#define IPC_IPCM17_DATA_0      0x0c20
#define IPC_IPCM17_DATA_1      0x0c24
#define IPC_IPCM17_DATA_2      0x0c28
#define IPC_IPCM17_DATA_3      0x0c2c
#define IPC_IPCM17_DATA_4      0x0c30
#define IPC_IPCM17_DATA_5      0x0c34
#define IPC_IPCM17_DATA_6      0x0c38
#define IPC_IPCM17_DATA_7      0x0c3c
#define IPC_IPCM18_DATA_0      0x0c40
#define IPC_IPCM18_DATA_1      0x0c44
#define IPC_IPCM18_DATA_2      0x0c48
#define IPC_IPCM18_DATA_3      0x0c4c
#define IPC_IPCM18_DATA_4      0x0c50
#define IPC_IPCM18_DATA_5      0x0c54
#define IPC_IPCM18_DATA_6      0x0c58
#define IPC_IPCM18_DATA_7      0x0c5c
#define IPC_IPCM19_DATA_0      0x0c60
#define IPC_IPCM19_DATA_1      0x0c64
#define IPC_IPCM19_DATA_2      0x0c68
#define IPC_IPCM19_DATA_3      0x0c6c
#define IPC_IPCM19_DATA_4      0x0c70
#define IPC_IPCM19_DATA_5      0x0c74
#define IPC_IPCM19_DATA_6      0x0c78
#define IPC_IPCM19_DATA_7      0x0c7c
#define IPC_IPCM20_DATA_0      0x0c80
#define IPC_IPCM20_DATA_1      0x0c84
#define IPC_IPCM20_DATA_2      0x0c88
#define IPC_IPCM20_DATA_3      0x0c8c
#define IPC_IPCM20_DATA_4      0x0c90
#define IPC_IPCM20_DATA_5      0x0c94
#define IPC_IPCM20_DATA_6      0x0c98
#define IPC_IPCM20_DATA_7      0x0c9c
#define IPC_IPCM21_DATA_0      0x0ca0
#define IPC_IPCM21_DATA_1      0x0ca4
#define IPC_IPCM21_DATA_2      0x0ca8
#define IPC_IPCM21_DATA_3      0x0cac
#define IPC_IPCM21_DATA_4      0x0cb0
#define IPC_IPCM21_DATA_5      0x0cb4
#define IPC_IPCM21_DATA_6      0x0cb8
#define IPC_IPCM21_DATA_7      0x0cbc
#define IPC_IPCM22_DATA_0      0x0cc0
#define IPC_IPCM22_DATA_1      0x0cc4
#define IPC_IPCM22_DATA_2      0x0cc8
#define IPC_IPCM22_DATA_3      0x0ccc
#define IPC_IPCM22_DATA_4      0x0cd0
#define IPC_IPCM22_DATA_5      0x0cd4
#define IPC_IPCM22_DATA_6      0x0cd8
#define IPC_IPCM22_DATA_7      0x0cdc
#define IPC_IPCM23_DATA_0      0x0ce0
#define IPC_IPCM23_DATA_1      0x0ce4
#define IPC_IPCM23_DATA_2      0x0ce8
#define IPC_IPCM23_DATA_3      0x0cec
#define IPC_IPCM23_DATA_4      0x0cf0
#define IPC_IPCM23_DATA_5      0x0cf4
#define IPC_IPCM23_DATA_6      0x0cf8
#define IPC_IPCM23_DATA_7      0x0cfc
#define IPC_IPCM24_DATA_0      0x0d00
#define IPC_IPCM24_DATA_1      0x0d04
#define IPC_IPCM24_DATA_2      0x0d08
#define IPC_IPCM24_DATA_3      0x0d0c
#define IPC_IPCM24_DATA_4      0x0d10
#define IPC_IPCM24_DATA_5      0x0d14
#define IPC_IPCM24_DATA_6      0x0d18
#define IPC_IPCM24_DATA_7      0x0d1c
#define IPC_IPCM25_DATA_0      0x0d20
#define IPC_IPCM25_DATA_1      0x0d24
#define IPC_IPCM25_DATA_2      0x0d28
#define IPC_IPCM25_DATA_3      0x0d2c
#define IPC_IPCM25_DATA_4      0x0d30
#define IPC_IPCM25_DATA_5      0x0d34
#define IPC_IPCM25_DATA_6      0x0d38
#define IPC_IPCM25_DATA_7      0x0d3c
#define IPC_IPCM26_DATA_0      0x0d40
#define IPC_IPCM26_DATA_1      0x0d44
#define IPC_IPCM26_DATA_2      0x0d48
#define IPC_IPCM26_DATA_3      0x0d4c
#define IPC_IPCM26_DATA_4      0x0d50
#define IPC_IPCM26_DATA_5      0x0d54
#define IPC_IPCM26_DATA_6      0x0d58
#define IPC_IPCM26_DATA_7      0x0d5c
#define IPC_IPCM27_DATA_0      0x0d60
#define IPC_IPCM27_DATA_1      0x0d64
#define IPC_IPCM27_DATA_2      0x0d68
#define IPC_IPCM27_DATA_3      0x0d6c
#define IPC_IPCM27_DATA_4      0x0d70
#define IPC_IPCM27_DATA_5      0x0d74
#define IPC_IPCM27_DATA_6      0x0d78
#define IPC_IPCM27_DATA_7      0x0d7c
#define IPC_IPCM28_DATA_0      0x0d80
#define IPC_IPCM28_DATA_1      0x0d84
#define IPC_IPCM28_DATA_2      0x0d88
#define IPC_IPCM28_DATA_3      0x0d8c
#define IPC_IPCM28_DATA_4      0x0d90
#define IPC_IPCM28_DATA_5      0x0d94
#define IPC_IPCM28_DATA_6      0x0d98
#define IPC_IPCM28_DATA_7      0x0d9c
#define IPC_IPCM29_DATA_0      0x0da0
#define IPC_IPCM29_DATA_1      0x0da4
#define IPC_IPCM29_DATA_2      0x0da8
#define IPC_IPCM29_DATA_3      0x0dac
#define IPC_IPCM29_DATA_4      0x0db0
#define IPC_IPCM29_DATA_5      0x0db4
#define IPC_IPCM29_DATA_6      0x0db8
#define IPC_IPCM29_DATA_7      0x0dbc
#define IPC_IPCM30_DATA_0      0x0dc0
#define IPC_IPCM30_DATA_1      0x0dc4
#define IPC_IPCM30_DATA_2      0x0dc8
#define IPC_IPCM30_DATA_3      0x0dcc
#define IPC_IPCM30_DATA_4      0x0dd0
#define IPC_IPCM30_DATA_5      0x0dd4
#define IPC_IPCM30_DATA_6      0x0dd8
#define IPC_IPCM30_DATA_7      0x0ddc
#define IPC_IPCM31_DATA_0      0x0de0
#define IPC_IPCM31_DATA_1      0x0de4
#define IPC_IPCM31_DATA_2      0x0de8
#define IPC_IPCM31_DATA_3      0x0dec
#define IPC_IPCM31_DATA_4      0x0df0
#define IPC_IPCM31_DATA_5      0x0df4
#define IPC_IPCM31_DATA_6      0x0df8
#define IPC_IPCM31_DATA_7      0x0dfc
#define IPC_IPCM0_SRC_MID      0x0e00
#define IPC_IPCM0_SRC_MID_IPCM0_SRC_MID_SHIFT    0
#define IPC_IPCM0_SRC_MID_IPCM0_SRC_MID_MASK     0x000000ff
#define IPC_IPCM1_SRC_MID      0x0e04
#define IPC_IPCM1_SRC_MID_IPCM1_SRC_MID_SHIFT    0
#define IPC_IPCM1_SRC_MID_IPCM1_SRC_MID_MASK     0x000000ff
#define IPC_IPCM2_SRC_MID      0x0e08
#define IPC_IPCM2_SRC_MID_IPCM2_SRC_MID_SHIFT    0
#define IPC_IPCM2_SRC_MID_IPCM2_SRC_MID_MASK     0x000000ff
#define IPC_IPCM3_SRC_MID      0x0e0c
#define IPC_IPCM3_SRC_MID_IPCM3_SRC_MID_SHIFT    0
#define IPC_IPCM3_SRC_MID_IPCM3_SRC_MID_MASK     0x000000ff
#define IPC_IPCM4_SRC_MID      0x0e10
#define IPC_IPCM4_SRC_MID_IPCM4_SRC_MID_SHIFT    0
#define IPC_IPCM4_SRC_MID_IPCM4_SRC_MID_MASK     0x000000ff
#define IPC_IPCM5_SRC_MID      0x0e14
#define IPC_IPCM5_SRC_MID_IPCM5_SRC_MID_SHIFT    0
#define IPC_IPCM5_SRC_MID_IPCM5_SRC_MID_MASK     0x000000ff
#define IPC_IPCM6_SRC_MID      0x0e18
#define IPC_IPCM6_SRC_MID_IPCM6_SRC_MID_SHIFT    0
#define IPC_IPCM6_SRC_MID_IPCM6_SRC_MID_MASK     0x000000ff
#define IPC_IPCM7_SRC_MID      0x0e1c
#define IPC_IPCM7_SRC_MID_IPCM7_SRC_MID_SHIFT    0
#define IPC_IPCM7_SRC_MID_IPCM7_SRC_MID_MASK     0x000000ff
#define IPC_IPCM8_SRC_MID      0x0e20
#define IPC_IPCM8_SRC_MID_IPCM8_SRC_MID_SHIFT    0
#define IPC_IPCM8_SRC_MID_IPCM8_SRC_MID_MASK     0x000000ff
#define IPC_IPCM9_SRC_MID      0x0e24
#define IPC_IPCM9_SRC_MID_IPCM9_SRC_MID_SHIFT    0
#define IPC_IPCM9_SRC_MID_IPCM9_SRC_MID_MASK     0x000000ff
#define IPC_IPCM10_SRC_MID     0x0e28
#define IPC_IPCM10_SRC_MID_IPCM10_SRC_MID_SHIFT  0
#define IPC_IPCM10_SRC_MID_IPCM10_SRC_MID_MASK   0x000000ff
#define IPC_IPCM11_SRC_MID     0x0e2c
#define IPC_IPCM11_SRC_MID_IPCM11_SRC_MID_SHIFT  0
#define IPC_IPCM11_SRC_MID_IPCM11_SRC_MID_MASK   0x000000ff
#define IPC_IPCM12_SRC_MID     0x0e30
#define IPC_IPCM12_SRC_MID_IPCM12_SRC_MID_SHIFT  0
#define IPC_IPCM12_SRC_MID_IPCM12_SRC_MID_MASK   0x000000ff
#define IPC_IPCM13_SRC_MID     0x0e34
#define IPC_IPCM13_SRC_MID_IPCM13_SRC_MID_SHIFT  0
#define IPC_IPCM13_SRC_MID_IPCM13_SRC_MID_MASK   0x000000ff
#define IPC_IPCM14_SRC_MID     0x0e38
#define IPC_IPCM14_SRC_MID_IPCM14_SRC_MID_SHIFT  0
#define IPC_IPCM14_SRC_MID_IPCM14_SRC_MID_MASK   0x000000ff
#define IPC_IPCM15_SRC_MID     0x0e3c
#define IPC_IPCM15_SRC_MID_IPCM15_SRC_MID_SHIFT  0
#define IPC_IPCM15_SRC_MID_IPCM15_SRC_MID_MASK   0x000000ff
#define IPC_IPCM16_SRC_MID     0x0e40
#define IPC_IPCM16_SRC_MID_IPCM16_SRC_MID_SHIFT  0
#define IPC_IPCM16_SRC_MID_IPCM16_SRC_MID_MASK   0x000000ff
#define IPC_IPCM17_SRC_MID     0x0e44
#define IPC_IPCM17_SRC_MID_IPCM17_SRC_MID_SHIFT  0
#define IPC_IPCM17_SRC_MID_IPCM17_SRC_MID_MASK   0x000000ff
#define IPC_IPCM18_SRC_MID     0x0e48
#define IPC_IPCM18_SRC_MID_IPCM18_SRC_MID_SHIFT  0
#define IPC_IPCM18_SRC_MID_IPCM18_SRC_MID_MASK   0x000000ff
#define IPC_IPCM19_SRC_MID     0x0e4c
#define IPC_IPCM19_SRC_MID_IPCM19_SRC_MID_SHIFT  0
#define IPC_IPCM19_SRC_MID_IPCM19_SRC_MID_MASK   0x000000ff
#define IPC_IPCM20_SRC_MID     0x0e50
#define IPC_IPCM20_SRC_MID_IPCM20_SRC_MID_SHIFT  0
#define IPC_IPCM20_SRC_MID_IPCM20_SRC_MID_MASK   0x000000ff
#define IPC_IPCM21_SRC_MID     0x0e54
#define IPC_IPCM21_SRC_MID_IPCM21_SRC_MID_SHIFT  0
#define IPC_IPCM21_SRC_MID_IPCM21_SRC_MID_MASK   0x000000ff
#define IPC_IPCM22_SRC_MID     0x0e58
#define IPC_IPCM22_SRC_MID_IPCM22_SRC_MID_SHIFT  0
#define IPC_IPCM22_SRC_MID_IPCM22_SRC_MID_MASK   0x000000ff
#define IPC_IPCM23_SRC_MID     0x0e5c
#define IPC_IPCM23_SRC_MID_IPCM23_SRC_MID_SHIFT  0
#define IPC_IPCM23_SRC_MID_IPCM23_SRC_MID_MASK   0x000000ff
#define IPC_IPCM24_SRC_MID     0x0e60
#define IPC_IPCM24_SRC_MID_IPCM24_SRC_MID_SHIFT  0
#define IPC_IPCM24_SRC_MID_IPCM24_SRC_MID_MASK   0x000000ff
#define IPC_IPCM25_SRC_MID     0x0e64
#define IPC_IPCM25_SRC_MID_IPCM25_SRC_MID_SHIFT  0
#define IPC_IPCM25_SRC_MID_IPCM25_SRC_MID_MASK   0x000000ff
#define IPC_IPCM26_SRC_MID     0x0e68
#define IPC_IPCM26_SRC_MID_IPCM26_SRC_MID_SHIFT  0
#define IPC_IPCM26_SRC_MID_IPCM26_SRC_MID_MASK   0x000000ff
#define IPC_IPCM27_SRC_MID     0x0e6c
#define IPC_IPCM27_SRC_MID_IPCM27_SRC_MID_SHIFT  0
#define IPC_IPCM27_SRC_MID_IPCM27_SRC_MID_MASK   0x000000ff
#define IPC_IPCM28_SRC_MID     0x0e70
#define IPC_IPCM28_SRC_MID_IPCM28_SRC_MID_SHIFT  0
#define IPC_IPCM28_SRC_MID_IPCM28_SRC_MID_MASK   0x000000ff
#define IPC_IPCM29_SRC_MID     0x0e74
#define IPC_IPCM29_SRC_MID_IPCM29_SRC_MID_SHIFT  0
#define IPC_IPCM29_SRC_MID_IPCM29_SRC_MID_MASK   0x000000ff
#define IPC_IPCM30_SRC_MID     0x0e78
#define IPC_IPCM30_SRC_MID_IPCM30_SRC_MID_SHIFT  0
#define IPC_IPCM30_SRC_MID_IPCM30_SRC_MID_MASK   0x000000ff
#define IPC_IPCM31_SRC_MID     0x0e7c
#define IPC_IPCM31_SRC_MID_IPCM31_SRC_MID_SHIFT  0
#define IPC_IPCM31_SRC_MID_IPCM31_SRC_MID_MASK   0x000000ff
#define IPC_IPCM0_DEST_MID     0x0e80
#define IPC_IPCM0_DEST_MID_IPCM0_DEST_MID_SHIFT  0
#define IPC_IPCM0_DEST_MID_IPCM0_DEST_MID_MASK   0x000000ff
#define IPC_IPCM1_DEST_MID     0x0e84
#define IPC_IPCM1_DEST_MID_IPCM1_DEST_MID_SHIFT  0
#define IPC_IPCM1_DEST_MID_IPCM1_DEST_MID_MASK   0x000000ff
#define IPC_IPCM2_DEST_MID     0x0e88
#define IPC_IPCM2_DEST_MID_IPCM2_DEST_MID_SHIFT  0
#define IPC_IPCM2_DEST_MID_IPCM2_DEST_MID_MASK   0x000000ff
#define IPC_IPCM3_DEST_MID     0x0e8c
#define IPC_IPCM3_DEST_MID_IPCM3_DEST_MID_SHIFT  0
#define IPC_IPCM3_DEST_MID_IPCM3_DEST_MID_MASK   0x000000ff
#define IPC_IPCM4_DEST_MID     0x0e90
#define IPC_IPCM4_DEST_MID_IPCM4_DEST_MID_SHIFT  0
#define IPC_IPCM4_DEST_MID_IPCM4_DEST_MID_MASK   0x000000ff
#define IPC_IPCM5_DEST_MID     0x0e94
#define IPC_IPCM5_DEST_MID_IPCM5_DEST_MID_SHIFT  0
#define IPC_IPCM5_DEST_MID_IPCM5_DEST_MID_MASK   0x000000ff
#define IPC_IPCM6_DEST_MID     0x0e98
#define IPC_IPCM6_DEST_MID_IPCM6_DEST_MID_SHIFT  0
#define IPC_IPCM6_DEST_MID_IPCM6_DEST_MID_MASK   0x000000ff
#define IPC_IPCM7_DEST_MID     0x0e9c
#define IPC_IPCM7_DEST_MID_IPCM7_DEST_MID_SHIFT  0
#define IPC_IPCM7_DEST_MID_IPCM7_DEST_MID_MASK   0x000000ff
#define IPC_IPCM8_DEST_MID     0x0ea0
#define IPC_IPCM8_DEST_MID_IPCM8_DEST_MID_SHIFT  0
#define IPC_IPCM8_DEST_MID_IPCM8_DEST_MID_MASK   0x000000ff
#define IPC_IPCM9_DEST_MID     0x0ea4
#define IPC_IPCM9_DEST_MID_IPCM9_DEST_MID_SHIFT  0
#define IPC_IPCM9_DEST_MID_IPCM9_DEST_MID_MASK   0x000000ff
#define IPC_IPCM10_DEST_MID    0x0ea8
#define IPC_IPCM10_DEST_MID_IPCM10_DEST_MID_SHIFT 0
#define IPC_IPCM10_DEST_MID_IPCM10_DEST_MID_MASK  0x000000ff
#define IPC_IPCM11_DEST_MID    0x0eac
#define IPC_IPCM11_DEST_MID_IPCM11_DEST_MID_SHIFT 0
#define IPC_IPCM11_DEST_MID_IPCM11_DEST_MID_MASK  0x000000ff
#define IPC_IPCM12_DEST_MID    0x0eb0
#define IPC_IPCM12_DEST_MID_IPCM12_DEST_MID_SHIFT 0
#define IPC_IPCM12_DEST_MID_IPCM12_DEST_MID_MASK  0x000000ff
#define IPC_IPCM13_DEST_MID    0x0eb4
#define IPC_IPCM13_DEST_MID_IPCM13_DEST_MID_SHIFT 0
#define IPC_IPCM13_DEST_MID_IPCM13_DEST_MID_MASK  0x000000ff
#define IPC_IPCM14_DEST_MID    0x0eb8
#define IPC_IPCM14_DEST_MID_IPCM14_DEST_MID_SHIFT 0
#define IPC_IPCM14_DEST_MID_IPCM14_DEST_MID_MASK  0x000000ff
#define IPC_IPCM15_DEST_MID    0x0ebc
#define IPC_IPCM15_DEST_MID_IPCM15_DEST_MID_SHIFT 0
#define IPC_IPCM15_DEST_MID_IPCM15_DEST_MID_MASK  0x000000ff
#define IPC_IPCM16_DEST_MID    0x0ec0
#define IPC_IPCM16_DEST_MID_IPCM16_DEST_MID_SHIFT 0
#define IPC_IPCM16_DEST_MID_IPCM16_DEST_MID_MASK  0x000000ff
#define IPC_IPCM17_DEST_MID    0x0ec4
#define IPC_IPCM17_DEST_MID_IPCM17_DEST_MID_SHIFT 0
#define IPC_IPCM17_DEST_MID_IPCM17_DEST_MID_MASK  0x000000ff
#define IPC_IPCM18_DEST_MID    0x0ec8
#define IPC_IPCM18_DEST_MID_IPCM18_DEST_MID_SHIFT 0
#define IPC_IPCM18_DEST_MID_IPCM18_DEST_MID_MASK  0x000000ff
#define IPC_IPCM19_DEST_MID    0x0ecc
#define IPC_IPCM19_DEST_MID_IPCM19_DEST_MID_SHIFT 0
#define IPC_IPCM19_DEST_MID_IPCM19_DEST_MID_MASK  0x000000ff
#define IPC_IPCM20_DEST_MID    0x0ed0
#define IPC_IPCM20_DEST_MID_IPCM20_DEST_MID_SHIFT 0
#define IPC_IPCM20_DEST_MID_IPCM20_DEST_MID_MASK  0x000000ff
#define IPC_IPCM21_DEST_MID    0x0ed4
#define IPC_IPCM21_DEST_MID_IPCM21_DEST_MID_SHIFT 0
#define IPC_IPCM21_DEST_MID_IPCM21_DEST_MID_MASK  0x000000ff
#define IPC_IPCM22_DEST_MID    0x0ed8
#define IPC_IPCM22_DEST_MID_IPCM22_DEST_MID_SHIFT 0
#define IPC_IPCM22_DEST_MID_IPCM22_DEST_MID_MASK  0x000000ff
#define IPC_IPCM23_DEST_MID    0x0edc
#define IPC_IPCM23_DEST_MID_IPCM23_DEST_MID_SHIFT 0
#define IPC_IPCM23_DEST_MID_IPCM23_DEST_MID_MASK  0x000000ff
#define IPC_IPCM24_DEST_MID    0x0ee0
#define IPC_IPCM24_DEST_MID_IPCM24_DEST_MID_SHIFT 0
#define IPC_IPCM24_DEST_MID_IPCM24_DEST_MID_MASK  0x000000ff
#define IPC_IPCM25_DEST_MID    0x0ee4
#define IPC_IPCM25_DEST_MID_IPCM25_DEST_MID_SHIFT 0
#define IPC_IPCM25_DEST_MID_IPCM25_DEST_MID_MASK  0x000000ff
#define IPC_IPCM26_DEST_MID    0x0ee8
#define IPC_IPCM26_DEST_MID_IPCM26_DEST_MID_SHIFT 0
#define IPC_IPCM26_DEST_MID_IPCM26_DEST_MID_MASK  0x000000ff
#define IPC_IPCM27_DEST_MID    0x0eec
#define IPC_IPCM27_DEST_MID_IPCM27_DEST_MID_SHIFT 0
#define IPC_IPCM27_DEST_MID_IPCM27_DEST_MID_MASK  0x000000ff
#define IPC_IPCM28_DEST_MID    0x0ef0
#define IPC_IPCM28_DEST_MID_IPCM28_DEST_MID_SHIFT 0
#define IPC_IPCM28_DEST_MID_IPCM28_DEST_MID_MASK  0x000000ff
#define IPC_IPCM29_DEST_MID    0x0ef4
#define IPC_IPCM29_DEST_MID_IPCM29_DEST_MID_SHIFT 0
#define IPC_IPCM29_DEST_MID_IPCM29_DEST_MID_MASK  0x000000ff
#define IPC_IPCM30_DEST_MID    0x0ef8
#define IPC_IPCM30_DEST_MID_IPCM30_DEST_MID_SHIFT 0
#define IPC_IPCM30_DEST_MID_IPCM30_DEST_MID_MASK  0x000000ff
#define IPC_IPCM31_DEST_MID    0x0efc
#define IPC_IPCM31_DEST_MID_IPCM31_DEST_MID_SHIFT 0
#define IPC_IPCM31_DEST_MID_IPCM31_DEST_MID_MASK  0x000000ff
#define IPC_IPCM_TCR           0x0f00
#define IPC_IPCM_TCR_ITEN_SHIFT                  0
#define IPC_IPCM_TCR_ITEN_MASK                   0x00000001
#define IPC_IPCM_TOR           0x0f04
#define IPC_MAIL0_DATA_NUM     0x0f10
#define IPC_MAIL0_DATA_NUM_MAIL0_DATA_NUM_SHIFT  0
#define IPC_MAIL0_DATA_NUM_MAIL0_DATA_NUM_MASK   0x0000000f
#define IPC_MAIL1_DATA_NUM     0x0f14
#define IPC_MAIL1_DATA_NUM_MAIL1_DATA_NUM_SHIFT  0
#define IPC_MAIL1_DATA_NUM_MAIL1_DATA_NUM_MASK   0x0000000f
#define IPC_MAIL2_DATA_NUM     0x0f18
#define IPC_MAIL2_DATA_NUM_MAIL2_DATA_NUM_SHIFT  0
#define IPC_MAIL2_DATA_NUM_MAIL2_DATA_NUM_MASK   0x0000000f
#define IPC_MAIL3_DATA_NUM     0x0f1c
#define IPC_MAIL3_DATA_NUM_MAIL3_DATA_NUM_SHIFT  0
#define IPC_MAIL3_DATA_NUM_MAIL3_DATA_NUM_MASK   0x0000000f
#define IPC_MAIL4_DATA_NUM     0x0f20
#define IPC_MAIL4_DATA_NUM_MAIL4_DATA_NUM_SHIFT  0
#define IPC_MAIL4_DATA_NUM_MAIL4_DATA_NUM_MASK   0x0000000f
#define IPC_MAIL5_DATA_NUM     0x0f24
#define IPC_MAIL5_DATA_NUM_MAIL5_DATA_NUM_SHIFT  0
#define IPC_MAIL5_DATA_NUM_MAIL5_DATA_NUM_MASK   0x0000000f
#define IPC_MAIL6_DATA_NUM     0x0f28
#define IPC_MAIL6_DATA_NUM_MAIL6_DATA_NUM_SHIFT  0
#define IPC_MAIL6_DATA_NUM_MAIL6_DATA_NUM_MASK   0x0000000f
#define IPC_MAIL7_DATA_NUM     0x0f2c
#define IPC_MAIL7_DATA_NUM_MAIL7_DATA_NUM_SHIFT  0
#define IPC_MAIL7_DATA_NUM_MAIL7_DATA_NUM_MASK   0x0000000f
#define IPC_MAIL8_DATA_NUM     0x0f30
#define IPC_MAIL8_DATA_NUM_MAIL8_DATA_NUM_SHIFT  0
#define IPC_MAIL8_DATA_NUM_MAIL8_DATA_NUM_MASK   0x0000000f
#define IPC_MAIL9_DATA_NUM     0x0f34
#define IPC_MAIL9_DATA_NUM_MAIL9_DATA_NUM_SHIFT  0
#define IPC_MAIL9_DATA_NUM_MAIL9_DATA_NUM_MASK   0x0000000f
#define IPC_MAIL10_DATA_NUM    0x0f38
#define IPC_MAIL10_DATA_NUM_MAIL10_DATA_NUM_SHIFT 0
#define IPC_MAIL10_DATA_NUM_MAIL10_DATA_NUM_MASK  0x0000000f
#define IPC_MAIL11_DATA_NUM    0x0f3c
#define IPC_MAIL11_DATA_NUM_MAIL11_DATA_NUM_SHIFT 0
#define IPC_MAIL11_DATA_NUM_MAIL11_DATA_NUM_MASK  0x0000000f
#define IPC_MAIL12_DATA_NUM    0x0f40
#define IPC_MAIL12_DATA_NUM_MAIL12_DATA_NUM_SHIFT 0
#define IPC_MAIL12_DATA_NUM_MAIL12_DATA_NUM_MASK  0x0000000f
#define IPC_MAIL13_DATA_NUM    0x0f44
#define IPC_MAIL13_DATA_NUM_MAIL13_DATA_NUM_SHIFT 0
#define IPC_MAIL13_DATA_NUM_MAIL13_DATA_NUM_MASK  0x0000000f
#define IPC_MAIL14_DATA_NUM    0x0f48
#define IPC_MAIL14_DATA_NUM_MAIL14_DATA_NUM_SHIFT 0
#define IPC_MAIL14_DATA_NUM_MAIL14_DATA_NUM_MASK  0x0000000f
#define IPC_MAIL15_DATA_NUM    0x0f4c
#define IPC_MAIL15_DATA_NUM_MAIL15_DATA_NUM_SHIFT 0
#define IPC_MAIL15_DATA_NUM_MAIL15_DATA_NUM_MASK  0x0000000f
#define IPC_MAIL16_DATA_NUM    0x0f50
#define IPC_MAIL16_DATA_NUM_MAIL16_DATA_NUM_SHIFT 0
#define IPC_MAIL16_DATA_NUM_MAIL16_DATA_NUM_MASK  0x0000000f
#define IPC_MAIL17_DATA_NUM    0x0f54
#define IPC_MAIL17_DATA_NUM_MAIL17_DATA_NUM_SHIFT 0
#define IPC_MAIL17_DATA_NUM_MAIL17_DATA_NUM_MASK  0x0000000f
#define IPC_MAIL18_DATA_NUM    0x0f58
#define IPC_MAIL18_DATA_NUM_MAIL18_DATA_NUM_SHIFT 0
#define IPC_MAIL18_DATA_NUM_MAIL18_DATA_NUM_MASK  0x0000000f
#define IPC_MAIL19_DATA_NUM    0x0f5c
#define IPC_MAIL19_DATA_NUM_MAIL19_DATA_NUM_SHIFT 0
#define IPC_MAIL19_DATA_NUM_MAIL19_DATA_NUM_MASK  0x0000000f
#define IPC_MAIL20_DATA_NUM    0x0f60
#define IPC_MAIL20_DATA_NUM_MAIL20_DATA_NUM_SHIFT 0
#define IPC_MAIL20_DATA_NUM_MAIL20_DATA_NUM_MASK  0x0000000f
#define IPC_MAIL21_DATA_NUM    0x0f64
#define IPC_MAIL21_DATA_NUM_MAIL21_DATA_NUM_SHIFT 0
#define IPC_MAIL21_DATA_NUM_MAIL21_DATA_NUM_MASK  0x0000000f
#define IPC_MAIL22_DATA_NUM    0x0f68
#define IPC_MAIL22_DATA_NUM_MAIL22_DATA_NUM_SHIFT 0
#define IPC_MAIL22_DATA_NUM_MAIL22_DATA_NUM_MASK  0x0000000f
#define IPC_MAIL23_DATA_NUM    0x0f6c
#define IPC_MAIL23_DATA_NUM_MAIL23_DATA_NUM_SHIFT 0
#define IPC_MAIL23_DATA_NUM_MAIL23_DATA_NUM_MASK  0x0000000f
#define IPC_MAIL24_DATA_NUM    0x0f70
#define IPC_MAIL24_DATA_NUM_MAIL24_DATA_NUM_SHIFT 0
#define IPC_MAIL24_DATA_NUM_MAIL24_DATA_NUM_MASK  0x0000000f
#define IPC_MAIL25_DATA_NUM    0x0f74
#define IPC_MAIL25_DATA_NUM_MAIL25_DATA_NUM_SHIFT 0
#define IPC_MAIL25_DATA_NUM_MAIL25_DATA_NUM_MASK  0x0000000f
#define IPC_MAIL26_DATA_NUM    0x0f78
#define IPC_MAIL26_DATA_NUM_MAIL26_DATA_NUM_SHIFT 0
#define IPC_MAIL26_DATA_NUM_MAIL26_DATA_NUM_MASK  0x0000000f
#define IPC_MAIL27_DATA_NUM    0x0f7c
#define IPC_MAIL27_DATA_NUM_MAIL27_DATA_NUM_SHIFT 0
#define IPC_MAIL27_DATA_NUM_MAIL27_DATA_NUM_MASK  0x0000000f
#define IPC_MAIL28_DATA_NUM    0x0f80
#define IPC_MAIL28_DATA_NUM_MAIL28_DATA_NUM_SHIFT 0
#define IPC_MAIL28_DATA_NUM_MAIL28_DATA_NUM_MASK  0x0000000f
#define IPC_MAIL29_DATA_NUM    0x0f84
#define IPC_MAIL29_DATA_NUM_MAIL29_DATA_NUM_SHIFT 0
#define IPC_MAIL29_DATA_NUM_MAIL29_DATA_NUM_MASK  0x0000000f
#define IPC_MAIL30_DATA_NUM    0x0f88
#define IPC_MAIL30_DATA_NUM_MAIL30_DATA_NUM_SHIFT 0
#define IPC_MAIL30_DATA_NUM_MAIL30_DATA_NUM_MASK  0x0000000f
#define IPC_MAIL31_DATA_NUM    0x0f8c
#define IPC_MAIL31_DATA_NUM_MAIL31_DATA_NUM_SHIFT 0
#define IPC_MAIL31_DATA_NUM_MAIL31_DATA_NUM_MASK  0x0000000f
#define IPC_IPCMPERIPHID0      0x0fe0
#define IPC_IPCMPERIPHID0_PARTNUMBER0_SHIFT      0
#define IPC_IPCMPERIPHID0_PARTNUMBER0_MASK       0x000000ff
#define IPC_IPCMPERIPHID1      0x0fe4
#define IPC_IPCMPERIPHID1_PARTNUMBER1_SHIFT      0
#define IPC_IPCMPERIPHID1_PARTNUMBER1_MASK       0x0000000f
#define IPC_IPCMPERIPHID1_DESIGNER0_SHIFT        4
#define IPC_IPCMPERIPHID1_DESIGNER0_MASK         0x000000f0
#define IPC_IPCMPERIPHID2      0x0fe8
#define IPC_IPCMPERIPHID2_DESIGNER1_SHIFT        0
#define IPC_IPCMPERIPHID2_DESIGNER1_MASK         0x0000000f
#define IPC_IPCMPERIPHID2_REVISION_SHIFT         4
#define IPC_IPCMPERIPHID2_REVISION_MASK          0x000000f0
#define IPC_IPCMPERIPHID3      0x0fec
#define IPC_IPCMPERIPHID3_CFG_SHIFT              0
#define IPC_IPCMPERIPHID3_CFG_MASK               0x000000ff
#define IPC_IPCMPCELLID0       0x0ff0
#define IPC_IPCMPCELLID0_IPCMPCELLID0_SHIFT      0
#define IPC_IPCMPCELLID0_IPCMPCELLID0_MASK       0x000000ff
#define IPC_IPCMPCELLID1       0x0ff4
#define IPC_IPCMPCELLID1_IPCMPCELLID1_SHIFT      0
#define IPC_IPCMPCELLID1_IPCMPCELLID1_MASK       0x000000ff
#define IPC_IPCMPCELLID2       0x0ff8
#define IPC_IPCMPCELLID2_IPCMPCELLID2_SHIFT      0
#define IPC_IPCMPCELLID2_IPCMPCELLID2_MASK       0x000000ff
#define IPC_IPCMPCELLID3       0x0ffc
#define IPC_IPCMPCELLID3_IPCMPCELLID3_SHIFT      0
#define IPC_IPCMPCELLID3_IPCMPCELLID3_MASK       0x000000ff

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0source : 32;
    } reg;
} ipc_ipcm0_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0dset  : 32;
    } reg;
} ipc_ipcm0_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0dclear : 32;
    } reg;
} ipc_ipcm0_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0dstatus : 32;
    } reg;
} ipc_ipcm0_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0_auto_ack  :  1;
        unsigned int ipcm0_auto_link :  1;
        unsigned int reserved_0      : 30;
    } reg;
} ipc_ipcm0_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0mset  : 32;
    } reg;
} ipc_ipcm0_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0mclear : 32;
    } reg;
} ipc_ipcm0_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0mstatus : 32;
    } reg;
} ipc_ipcm0_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0_send :  2;
        unsigned int reserved_0 : 30;
    } reg;
} ipc_ipcm0_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0_dr   : 32;
    } reg;
} ipc_ipcm0_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0_dr_1 : 32;
    } reg;
} ipc_ipcm0_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0_dr_2 : 32;
    } reg;
} ipc_ipcm0_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0_dr_3 : 32;
    } reg;
} ipc_ipcm0_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0_dr_4 : 32;
    } reg;
} ipc_ipcm0_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0_dr_5 : 32;
    } reg;
} ipc_ipcm0_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0_dr_6 : 32;
    } reg;
} ipc_ipcm0_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1source : 32;
    } reg;
} ipc_ipcm1_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1dset  : 32;
    } reg;
} ipc_ipcm1_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1dclear : 32;
    } reg;
} ipc_ipcm1_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1dstatus : 32;
    } reg;
} ipc_ipcm1_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1_auto_ack  :  1;
        unsigned int ipcm1_auto_link :  1;
        unsigned int reserved_0      : 30;
    } reg;
} ipc_ipcm1_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1mset  : 32;
    } reg;
} ipc_ipcm1_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1mclear : 32;
    } reg;
} ipc_ipcm1_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1mstatus : 32;
    } reg;
} ipc_ipcm1_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1_send :  2;
        unsigned int reserved_0 : 30;
    } reg;
} ipc_ipcm1_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1_dr   : 32;
    } reg;
} ipc_ipcm1_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1_dr_1 : 32;
    } reg;
} ipc_ipcm1_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1_dr_2 : 32;
    } reg;
} ipc_ipcm1_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1_dr_3 : 32;
    } reg;
} ipc_ipcm1_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1_dr_4 : 32;
    } reg;
} ipc_ipcm1_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1_dr_5 : 32;
    } reg;
} ipc_ipcm1_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1_dr_6 : 32;
    } reg;
} ipc_ipcm1_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2source : 32;
    } reg;
} ipc_ipcm2_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2dset  : 32;
    } reg;
} ipc_ipcm2_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2dclear : 32;
    } reg;
} ipc_ipcm2_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2dstatus : 32;
    } reg;
} ipc_ipcm2_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2_auto_ack  :  1;
        unsigned int ipcm2_auto_link :  1;
        unsigned int reserved_0      : 30;
    } reg;
} ipc_ipcm2_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2mset  : 32;
    } reg;
} ipc_ipcm2_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2mclear : 32;
    } reg;
} ipc_ipcm2_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2mstatus : 32;
    } reg;
} ipc_ipcm2_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2_send :  2;
        unsigned int reserved_0 : 30;
    } reg;
} ipc_ipcm2_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2_dr   : 32;
    } reg;
} ipc_ipcm2_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2_dr_1 : 32;
    } reg;
} ipc_ipcm2_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2_dr_2 : 32;
    } reg;
} ipc_ipcm2_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2_dr_3 : 32;
    } reg;
} ipc_ipcm2_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2_dr_4 : 32;
    } reg;
} ipc_ipcm2_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2_dr_5 : 32;
    } reg;
} ipc_ipcm2_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2_dr_6 : 32;
    } reg;
} ipc_ipcm2_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3source : 32;
    } reg;
} ipc_ipcm3_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3dset  : 32;
    } reg;
} ipc_ipcm3_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3dclear : 32;
    } reg;
} ipc_ipcm3_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3dstatus : 32;
    } reg;
} ipc_ipcm3_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3_auto_ack  :  1;
        unsigned int ipcm3_auto_link :  1;
        unsigned int reserved_0      : 30;
    } reg;
} ipc_ipcm3_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3mset  : 32;
    } reg;
} ipc_ipcm3_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3mclear : 32;
    } reg;
} ipc_ipcm3_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3mstatus : 32;
    } reg;
} ipc_ipcm3_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3_send :  2;
        unsigned int reserved_0 : 30;
    } reg;
} ipc_ipcm3_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3_dr   : 32;
    } reg;
} ipc_ipcm3_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3_dr_1 : 32;
    } reg;
} ipc_ipcm3_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3_dr_2 : 32;
    } reg;
} ipc_ipcm3_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3_dr_3 : 32;
    } reg;
} ipc_ipcm3_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3_dr_4 : 32;
    } reg;
} ipc_ipcm3_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3_dr_5 : 32;
    } reg;
} ipc_ipcm3_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3_dr_6 : 32;
    } reg;
} ipc_ipcm3_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4source : 32;
    } reg;
} ipc_ipcm4_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4dset  : 32;
    } reg;
} ipc_ipcm4_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4dclear : 32;
    } reg;
} ipc_ipcm4_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4dstatus : 32;
    } reg;
} ipc_ipcm4_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4_auto_ack  :  1;
        unsigned int ipcm4_auto_link :  1;
        unsigned int reserved_0      : 30;
    } reg;
} ipc_ipcm4_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4mset  : 32;
    } reg;
} ipc_ipcm4_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4mclear : 32;
    } reg;
} ipc_ipcm4_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4mstatus : 32;
    } reg;
} ipc_ipcm4_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4_send :  2;
        unsigned int reserved_0 : 30;
    } reg;
} ipc_ipcm4_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4_dr   : 32;
    } reg;
} ipc_ipcm4_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4_dr_1 : 32;
    } reg;
} ipc_ipcm4_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4_dr_2 : 32;
    } reg;
} ipc_ipcm4_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4_dr_3 : 32;
    } reg;
} ipc_ipcm4_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4_dr_4 : 32;
    } reg;
} ipc_ipcm4_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4_dr_5 : 32;
    } reg;
} ipc_ipcm4_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4_dr_6 : 32;
    } reg;
} ipc_ipcm4_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5source : 32;
    } reg;
} ipc_ipcm5_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5dset  : 32;
    } reg;
} ipc_ipcm5_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5dclear : 32;
    } reg;
} ipc_ipcm5_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5dstatus : 32;
    } reg;
} ipc_ipcm5_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5_auto_ack  :  1;
        unsigned int ipcm5_auto_link :  1;
        unsigned int reserved_0      : 30;
    } reg;
} ipc_ipcm5_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5mset  : 32;
    } reg;
} ipc_ipcm5_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5mclear : 32;
    } reg;
} ipc_ipcm5_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5mstatus : 32;
    } reg;
} ipc_ipcm5_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5_send :  2;
        unsigned int reserved_0 : 30;
    } reg;
} ipc_ipcm5_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5_dr   : 32;
    } reg;
} ipc_ipcm5_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5_dr_1 : 32;
    } reg;
} ipc_ipcm5_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5_dr_2 : 32;
    } reg;
} ipc_ipcm5_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5_dr_3 : 32;
    } reg;
} ipc_ipcm5_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5_dr_4 : 32;
    } reg;
} ipc_ipcm5_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5_dr_5 : 32;
    } reg;
} ipc_ipcm5_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5_dr_6 : 32;
    } reg;
} ipc_ipcm5_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6source : 32;
    } reg;
} ipc_ipcm6_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6dset  : 32;
    } reg;
} ipc_ipcm6_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6dclear : 32;
    } reg;
} ipc_ipcm6_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6dstatus : 32;
    } reg;
} ipc_ipcm6_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6_auto_ack  :  1;
        unsigned int ipcm6_auto_link :  1;
        unsigned int reserved_0      : 30;
    } reg;
} ipc_ipcm6_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6mset  : 32;
    } reg;
} ipc_ipcm6_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6mclear : 32;
    } reg;
} ipc_ipcm6_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6mstatus : 32;
    } reg;
} ipc_ipcm6_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6_send :  2;
        unsigned int reserved_0 : 30;
    } reg;
} ipc_ipcm6_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6_dr   : 32;
    } reg;
} ipc_ipcm6_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6_dr_1 : 32;
    } reg;
} ipc_ipcm6_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6_dr_2 : 32;
    } reg;
} ipc_ipcm6_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6_dr_3 : 32;
    } reg;
} ipc_ipcm6_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6_dr_4 : 32;
    } reg;
} ipc_ipcm6_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6_dr_5 : 32;
    } reg;
} ipc_ipcm6_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6_dr_6 : 32;
    } reg;
} ipc_ipcm6_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7source : 32;
    } reg;
} ipc_ipcm7_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7dset  : 32;
    } reg;
} ipc_ipcm7_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7dclear : 32;
    } reg;
} ipc_ipcm7_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7dstatus : 32;
    } reg;
} ipc_ipcm7_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7_auto_ack  :  1;
        unsigned int ipcm7_auto_link :  1;
        unsigned int reserved_0      : 30;
    } reg;
} ipc_ipcm7_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7mset  : 32;
    } reg;
} ipc_ipcm7_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7mclear : 32;
    } reg;
} ipc_ipcm7_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7mstatus : 32;
    } reg;
} ipc_ipcm7_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7_send :  2;
        unsigned int reserved_0 : 30;
    } reg;
} ipc_ipcm7_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7_dr   : 32;
    } reg;
} ipc_ipcm7_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7_dr_1 : 32;
    } reg;
} ipc_ipcm7_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7_dr_2 : 32;
    } reg;
} ipc_ipcm7_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7_dr_3 : 32;
    } reg;
} ipc_ipcm7_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7_dr_4 : 32;
    } reg;
} ipc_ipcm7_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7_dr_5 : 32;
    } reg;
} ipc_ipcm7_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7_dr_6 : 32;
    } reg;
} ipc_ipcm7_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8source : 32;
    } reg;
} ipc_ipcm8_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8dset  : 32;
    } reg;
} ipc_ipcm8_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8dclear : 32;
    } reg;
} ipc_ipcm8_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8dstatus : 32;
    } reg;
} ipc_ipcm8_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8_auto_ack  :  1;
        unsigned int ipcm8_auto_link :  1;
        unsigned int reserved_0      : 30;
    } reg;
} ipc_ipcm8_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8mset  : 32;
    } reg;
} ipc_ipcm8_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8mclear : 32;
    } reg;
} ipc_ipcm8_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8mstatus : 32;
    } reg;
} ipc_ipcm8_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8_send :  2;
        unsigned int reserved_0 : 30;
    } reg;
} ipc_ipcm8_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8_dr   : 32;
    } reg;
} ipc_ipcm8_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8_dr_1 : 32;
    } reg;
} ipc_ipcm8_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8_dr_2 : 32;
    } reg;
} ipc_ipcm8_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8_dr_3 : 32;
    } reg;
} ipc_ipcm8_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8_dr_4 : 32;
    } reg;
} ipc_ipcm8_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8_dr_5 : 32;
    } reg;
} ipc_ipcm8_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8_dr_6 : 32;
    } reg;
} ipc_ipcm8_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9source : 32;
    } reg;
} ipc_ipcm9_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9dset  : 32;
    } reg;
} ipc_ipcm9_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9dclear : 32;
    } reg;
} ipc_ipcm9_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9dstatus : 32;
    } reg;
} ipc_ipcm9_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9_auto_ack  :  1;
        unsigned int ipcm9_auto_link :  1;
        unsigned int reserved_0      : 30;
    } reg;
} ipc_ipcm9_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9mset  : 32;
    } reg;
} ipc_ipcm9_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9mclear : 32;
    } reg;
} ipc_ipcm9_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9mstatus : 32;
    } reg;
} ipc_ipcm9_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9_send :  2;
        unsigned int reserved_0 : 30;
    } reg;
} ipc_ipcm9_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9_dr   : 32;
    } reg;
} ipc_ipcm9_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9_dr_1 : 32;
    } reg;
} ipc_ipcm9_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9_dr_2 : 32;
    } reg;
} ipc_ipcm9_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9_dr_3 : 32;
    } reg;
} ipc_ipcm9_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9_dr_4 : 32;
    } reg;
} ipc_ipcm9_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9_dr_5 : 32;
    } reg;
} ipc_ipcm9_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9_dr_6 : 32;
    } reg;
} ipc_ipcm9_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10source : 32;
    } reg;
} ipc_ipcm10_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10dset : 32;
    } reg;
} ipc_ipcm10_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10dclear : 32;
    } reg;
} ipc_ipcm10_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10dstatus : 32;
    } reg;
} ipc_ipcm10_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10_auto_ack  :  1;
        unsigned int ipcm10_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm10_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10mset : 32;
    } reg;
} ipc_ipcm10_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10mclear : 32;
    } reg;
} ipc_ipcm10_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10mstatus : 32;
    } reg;
} ipc_ipcm10_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm10_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10_dr  : 32;
    } reg;
} ipc_ipcm10_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10_dr_1 : 32;
    } reg;
} ipc_ipcm10_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10_dr_2 : 32;
    } reg;
} ipc_ipcm10_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10_dr_3 : 32;
    } reg;
} ipc_ipcm10_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10_dr_4 : 32;
    } reg;
} ipc_ipcm10_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10_dr_5 : 32;
    } reg;
} ipc_ipcm10_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10_dr_6 : 32;
    } reg;
} ipc_ipcm10_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11source : 32;
    } reg;
} ipc_ipcm11_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11dset : 32;
    } reg;
} ipc_ipcm11_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11dclear : 32;
    } reg;
} ipc_ipcm11_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11dstatus : 32;
    } reg;
} ipc_ipcm11_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11_auto_ack  :  1;
        unsigned int ipcm11_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm11_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11mset : 32;
    } reg;
} ipc_ipcm11_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11mclear : 32;
    } reg;
} ipc_ipcm11_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11mstatus : 32;
    } reg;
} ipc_ipcm11_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm11_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11_dr  : 32;
    } reg;
} ipc_ipcm11_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11_dr_1 : 32;
    } reg;
} ipc_ipcm11_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11_dr_2 : 32;
    } reg;
} ipc_ipcm11_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11_dr_3 : 32;
    } reg;
} ipc_ipcm11_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11_dr_4 : 32;
    } reg;
} ipc_ipcm11_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11_dr_5 : 32;
    } reg;
} ipc_ipcm11_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11_dr_6 : 32;
    } reg;
} ipc_ipcm11_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12source : 32;
    } reg;
} ipc_ipcm12_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12dset : 32;
    } reg;
} ipc_ipcm12_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12dclear : 32;
    } reg;
} ipc_ipcm12_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12dstatus : 32;
    } reg;
} ipc_ipcm12_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12_auto_ack  :  1;
        unsigned int ipcm12_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm12_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12mset : 32;
    } reg;
} ipc_ipcm12_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12mclear : 32;
    } reg;
} ipc_ipcm12_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12mstatus : 32;
    } reg;
} ipc_ipcm12_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm12_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12_dr  : 32;
    } reg;
} ipc_ipcm12_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12_dr_1 : 32;
    } reg;
} ipc_ipcm12_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12_dr_2 : 32;
    } reg;
} ipc_ipcm12_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12_dr_3 : 32;
    } reg;
} ipc_ipcm12_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12_dr_4 : 32;
    } reg;
} ipc_ipcm12_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12_dr_5 : 32;
    } reg;
} ipc_ipcm12_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12_dr_6 : 32;
    } reg;
} ipc_ipcm12_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13source : 32;
    } reg;
} ipc_ipcm13_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13dset : 32;
    } reg;
} ipc_ipcm13_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13dclear : 32;
    } reg;
} ipc_ipcm13_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13dstatus : 32;
    } reg;
} ipc_ipcm13_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13_auto_ack  :  1;
        unsigned int ipcm13_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm13_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13mset : 32;
    } reg;
} ipc_ipcm13_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13mclear : 32;
    } reg;
} ipc_ipcm13_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13mstatus : 32;
    } reg;
} ipc_ipcm13_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm13_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13_dr  : 32;
    } reg;
} ipc_ipcm13_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13_dr_1 : 32;
    } reg;
} ipc_ipcm13_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13_dr_2 : 32;
    } reg;
} ipc_ipcm13_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13_dr_3 : 32;
    } reg;
} ipc_ipcm13_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13_dr_4 : 32;
    } reg;
} ipc_ipcm13_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13_dr_5 : 32;
    } reg;
} ipc_ipcm13_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13_dr_6 : 32;
    } reg;
} ipc_ipcm13_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14source : 32;
    } reg;
} ipc_ipcm14_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14dset : 32;
    } reg;
} ipc_ipcm14_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14dclear : 32;
    } reg;
} ipc_ipcm14_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14dstatus : 32;
    } reg;
} ipc_ipcm14_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14_auto_ack  :  1;
        unsigned int ipcm14_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm14_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14mset : 32;
    } reg;
} ipc_ipcm14_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14mclear : 32;
    } reg;
} ipc_ipcm14_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14mstatus : 32;
    } reg;
} ipc_ipcm14_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm14_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14_dr  : 32;
    } reg;
} ipc_ipcm14_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14_dr_1 : 32;
    } reg;
} ipc_ipcm14_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14_dr_2 : 32;
    } reg;
} ipc_ipcm14_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14_dr_3 : 32;
    } reg;
} ipc_ipcm14_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14_dr_4 : 32;
    } reg;
} ipc_ipcm14_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14_dr_5 : 32;
    } reg;
} ipc_ipcm14_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14_dr_6 : 32;
    } reg;
} ipc_ipcm14_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15source : 32;
    } reg;
} ipc_ipcm15_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15dset : 32;
    } reg;
} ipc_ipcm15_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15dclear : 32;
    } reg;
} ipc_ipcm15_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15dstatus : 32;
    } reg;
} ipc_ipcm15_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15_auto_ack  :  1;
        unsigned int ipcm15_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm15_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15mset : 32;
    } reg;
} ipc_ipcm15_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15mclear : 32;
    } reg;
} ipc_ipcm15_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15mstatus : 32;
    } reg;
} ipc_ipcm15_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm15_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15_dr  : 32;
    } reg;
} ipc_ipcm15_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15_dr_1 : 32;
    } reg;
} ipc_ipcm15_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15_dr_2 : 32;
    } reg;
} ipc_ipcm15_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15_dr_3 : 32;
    } reg;
} ipc_ipcm15_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15_dr_4 : 32;
    } reg;
} ipc_ipcm15_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15_dr_5 : 32;
    } reg;
} ipc_ipcm15_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15_dr_6 : 32;
    } reg;
} ipc_ipcm15_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16source : 32;
    } reg;
} ipc_ipcm16_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16dset : 32;
    } reg;
} ipc_ipcm16_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16dclear : 32;
    } reg;
} ipc_ipcm16_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16dstatus : 32;
    } reg;
} ipc_ipcm16_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16_auto_ack  :  1;
        unsigned int ipcm16_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm16_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16mset : 32;
    } reg;
} ipc_ipcm16_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16mclear : 32;
    } reg;
} ipc_ipcm16_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16mstatus : 32;
    } reg;
} ipc_ipcm16_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm16_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16_dr  : 32;
    } reg;
} ipc_ipcm16_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16_dr_1 : 32;
    } reg;
} ipc_ipcm16_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16_dr_2 : 32;
    } reg;
} ipc_ipcm16_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16_dr_3 : 32;
    } reg;
} ipc_ipcm16_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16_dr_4 : 32;
    } reg;
} ipc_ipcm16_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16_dr_5 : 32;
    } reg;
} ipc_ipcm16_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16_dr_6 : 32;
    } reg;
} ipc_ipcm16_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17source : 32;
    } reg;
} ipc_ipcm17_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17dset : 32;
    } reg;
} ipc_ipcm17_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17dclear : 32;
    } reg;
} ipc_ipcm17_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17dstatus : 32;
    } reg;
} ipc_ipcm17_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17_auto_ack  :  1;
        unsigned int ipcm17_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm17_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17mset : 32;
    } reg;
} ipc_ipcm17_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17mclear : 32;
    } reg;
} ipc_ipcm17_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17mstatus : 32;
    } reg;
} ipc_ipcm17_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm17_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17_dr  : 32;
    } reg;
} ipc_ipcm17_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17_dr_1 : 32;
    } reg;
} ipc_ipcm17_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17_dr_2 : 32;
    } reg;
} ipc_ipcm17_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17_dr_3 : 32;
    } reg;
} ipc_ipcm17_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17_dr_4 : 32;
    } reg;
} ipc_ipcm17_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17_dr_5 : 32;
    } reg;
} ipc_ipcm17_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17_dr_6 : 32;
    } reg;
} ipc_ipcm17_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18source : 32;
    } reg;
} ipc_ipcm18_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18dset : 32;
    } reg;
} ipc_ipcm18_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18dclear : 32;
    } reg;
} ipc_ipcm18_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18dstatus : 32;
    } reg;
} ipc_ipcm18_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18_auto_ack  :  1;
        unsigned int ipcm18_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm18_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18mset : 32;
    } reg;
} ipc_ipcm18_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18mclear : 32;
    } reg;
} ipc_ipcm18_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18mstatus : 32;
    } reg;
} ipc_ipcm18_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm18_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18_dr  : 32;
    } reg;
} ipc_ipcm18_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18_dr_1 : 32;
    } reg;
} ipc_ipcm18_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18_dr_2 : 32;
    } reg;
} ipc_ipcm18_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18_dr_3 : 32;
    } reg;
} ipc_ipcm18_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18_dr_4 : 32;
    } reg;
} ipc_ipcm18_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18_dr_5 : 32;
    } reg;
} ipc_ipcm18_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18_dr_6 : 32;
    } reg;
} ipc_ipcm18_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19source : 32;
    } reg;
} ipc_ipcm19_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19dset : 32;
    } reg;
} ipc_ipcm19_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19dclear : 32;
    } reg;
} ipc_ipcm19_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19dstatus : 32;
    } reg;
} ipc_ipcm19_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19_auto_ack  :  1;
        unsigned int ipcm19_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm19_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19mset : 32;
    } reg;
} ipc_ipcm19_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19mclear : 32;
    } reg;
} ipc_ipcm19_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19mstatus : 32;
    } reg;
} ipc_ipcm19_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm19_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19_dr  : 32;
    } reg;
} ipc_ipcm19_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19_dr_1 : 32;
    } reg;
} ipc_ipcm19_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19_dr_2 : 32;
    } reg;
} ipc_ipcm19_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19_dr_3 : 32;
    } reg;
} ipc_ipcm19_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19_dr_4 : 32;
    } reg;
} ipc_ipcm19_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19_dr_5 : 32;
    } reg;
} ipc_ipcm19_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19_dr_6 : 32;
    } reg;
} ipc_ipcm19_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20source : 32;
    } reg;
} ipc_ipcm20_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20dset : 32;
    } reg;
} ipc_ipcm20_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20dclear : 32;
    } reg;
} ipc_ipcm20_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20dstatus : 32;
    } reg;
} ipc_ipcm20_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20_auto_ack  :  1;
        unsigned int ipcm20_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm20_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20mset : 32;
    } reg;
} ipc_ipcm20_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20mclear : 32;
    } reg;
} ipc_ipcm20_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20mstatus : 32;
    } reg;
} ipc_ipcm20_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm20_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20_dr  : 32;
    } reg;
} ipc_ipcm20_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20_dr_1 : 32;
    } reg;
} ipc_ipcm20_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20_dr_2 : 32;
    } reg;
} ipc_ipcm20_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20_dr_3 : 32;
    } reg;
} ipc_ipcm20_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20_dr_4 : 32;
    } reg;
} ipc_ipcm20_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20_dr_5 : 32;
    } reg;
} ipc_ipcm20_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20_dr_6 : 32;
    } reg;
} ipc_ipcm20_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21source : 32;
    } reg;
} ipc_ipcm21_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21dset : 32;
    } reg;
} ipc_ipcm21_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21dclear : 32;
    } reg;
} ipc_ipcm21_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21dstatus : 32;
    } reg;
} ipc_ipcm21_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21_auto_ack  :  1;
        unsigned int ipcm21_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm21_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21mset : 32;
    } reg;
} ipc_ipcm21_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21mclear : 32;
    } reg;
} ipc_ipcm21_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21mstatus : 32;
    } reg;
} ipc_ipcm21_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm21_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21_dr  : 32;
    } reg;
} ipc_ipcm21_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21_dr_1 : 32;
    } reg;
} ipc_ipcm21_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21_dr_2 : 32;
    } reg;
} ipc_ipcm21_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21_dr_3 : 32;
    } reg;
} ipc_ipcm21_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21_dr_4 : 32;
    } reg;
} ipc_ipcm21_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21_dr_5 : 32;
    } reg;
} ipc_ipcm21_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21_dr_6 : 32;
    } reg;
} ipc_ipcm21_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22source : 32;
    } reg;
} ipc_ipcm22_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22dset : 32;
    } reg;
} ipc_ipcm22_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22dclear : 32;
    } reg;
} ipc_ipcm22_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22dstatus : 32;
    } reg;
} ipc_ipcm22_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22_auto_ack  :  1;
        unsigned int ipcm22_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm22_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22mset : 32;
    } reg;
} ipc_ipcm22_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22mclear : 32;
    } reg;
} ipc_ipcm22_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22mstatus : 32;
    } reg;
} ipc_ipcm22_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm22_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22_dr  : 32;
    } reg;
} ipc_ipcm22_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22_dr_1 : 32;
    } reg;
} ipc_ipcm22_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22_dr_2 : 32;
    } reg;
} ipc_ipcm22_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22_dr_3 : 32;
    } reg;
} ipc_ipcm22_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22_dr_4 : 32;
    } reg;
} ipc_ipcm22_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22_dr_5 : 32;
    } reg;
} ipc_ipcm22_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22_dr_6 : 32;
    } reg;
} ipc_ipcm22_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23source : 32;
    } reg;
} ipc_ipcm23_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23dset : 32;
    } reg;
} ipc_ipcm23_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23dclear : 32;
    } reg;
} ipc_ipcm23_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23dstatus : 32;
    } reg;
} ipc_ipcm23_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23_auto_ack  :  1;
        unsigned int ipcm23_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm23_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23mset : 32;
    } reg;
} ipc_ipcm23_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23mclear : 32;
    } reg;
} ipc_ipcm23_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23mstatus : 32;
    } reg;
} ipc_ipcm23_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm23_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23_dr  : 32;
    } reg;
} ipc_ipcm23_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23_dr_1 : 32;
    } reg;
} ipc_ipcm23_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23_dr_2 : 32;
    } reg;
} ipc_ipcm23_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23_dr_3 : 32;
    } reg;
} ipc_ipcm23_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23_dr_4 : 32;
    } reg;
} ipc_ipcm23_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23_dr_5 : 32;
    } reg;
} ipc_ipcm23_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23_dr_6 : 32;
    } reg;
} ipc_ipcm23_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24source : 32;
    } reg;
} ipc_ipcm24_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24dset : 32;
    } reg;
} ipc_ipcm24_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24dclear : 32;
    } reg;
} ipc_ipcm24_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24dstatus : 32;
    } reg;
} ipc_ipcm24_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24_auto_ack  :  1;
        unsigned int ipcm24_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm24_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24mset : 32;
    } reg;
} ipc_ipcm24_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24mclear : 32;
    } reg;
} ipc_ipcm24_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24mstatus : 32;
    } reg;
} ipc_ipcm24_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm24_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24_dr  : 32;
    } reg;
} ipc_ipcm24_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24_dr_1 : 32;
    } reg;
} ipc_ipcm24_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24_dr_2 : 32;
    } reg;
} ipc_ipcm24_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24_dr_3 : 32;
    } reg;
} ipc_ipcm24_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24_dr_4 : 32;
    } reg;
} ipc_ipcm24_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24_dr_5 : 32;
    } reg;
} ipc_ipcm24_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24_dr_6 : 32;
    } reg;
} ipc_ipcm24_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25source : 32;
    } reg;
} ipc_ipcm25_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25dset : 32;
    } reg;
} ipc_ipcm25_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25dclear : 32;
    } reg;
} ipc_ipcm25_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25dstatus : 32;
    } reg;
} ipc_ipcm25_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25_auto_ack  :  1;
        unsigned int ipcm25_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm25_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25mset : 32;
    } reg;
} ipc_ipcm25_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25mclear : 32;
    } reg;
} ipc_ipcm25_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25mstatus : 32;
    } reg;
} ipc_ipcm25_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm25_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25_dr  : 32;
    } reg;
} ipc_ipcm25_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25_dr_1 : 32;
    } reg;
} ipc_ipcm25_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25_dr_2 : 32;
    } reg;
} ipc_ipcm25_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25_dr_3 : 32;
    } reg;
} ipc_ipcm25_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25_dr_4 : 32;
    } reg;
} ipc_ipcm25_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25_dr_5 : 32;
    } reg;
} ipc_ipcm25_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25_dr_6 : 32;
    } reg;
} ipc_ipcm25_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26source : 32;
    } reg;
} ipc_ipcm26_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26dset : 32;
    } reg;
} ipc_ipcm26_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26dclear : 32;
    } reg;
} ipc_ipcm26_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26dstatus : 32;
    } reg;
} ipc_ipcm26_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26_auto_ack  :  1;
        unsigned int ipcm26_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm26_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26mset : 32;
    } reg;
} ipc_ipcm26_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26mclear : 32;
    } reg;
} ipc_ipcm26_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26mstatus : 32;
    } reg;
} ipc_ipcm26_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm26_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26_dr  : 32;
    } reg;
} ipc_ipcm26_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26_dr_1 : 32;
    } reg;
} ipc_ipcm26_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26_dr_2 : 32;
    } reg;
} ipc_ipcm26_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26_dr_3 : 32;
    } reg;
} ipc_ipcm26_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26_dr_4 : 32;
    } reg;
} ipc_ipcm26_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26_dr_5 : 32;
    } reg;
} ipc_ipcm26_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26_dr_6 : 32;
    } reg;
} ipc_ipcm26_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27source : 32;
    } reg;
} ipc_ipcm27_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27dset : 32;
    } reg;
} ipc_ipcm27_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27dclear : 32;
    } reg;
} ipc_ipcm27_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27dstatus : 32;
    } reg;
} ipc_ipcm27_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27_auto_ack  :  1;
        unsigned int ipcm27_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm27_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27mset : 32;
    } reg;
} ipc_ipcm27_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27mclear : 32;
    } reg;
} ipc_ipcm27_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27mstatus : 32;
    } reg;
} ipc_ipcm27_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm27_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27_dr  : 32;
    } reg;
} ipc_ipcm27_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27_dr_1 : 32;
    } reg;
} ipc_ipcm27_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27_dr_2 : 32;
    } reg;
} ipc_ipcm27_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27_dr_3 : 32;
    } reg;
} ipc_ipcm27_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27_dr_4 : 32;
    } reg;
} ipc_ipcm27_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27_dr_5 : 32;
    } reg;
} ipc_ipcm27_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27_dr_6 : 32;
    } reg;
} ipc_ipcm27_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28source : 32;
    } reg;
} ipc_ipcm28_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28dset : 32;
    } reg;
} ipc_ipcm28_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28dclear : 32;
    } reg;
} ipc_ipcm28_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28dstatus : 32;
    } reg;
} ipc_ipcm28_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28_auto_ack  :  1;
        unsigned int ipcm28_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm28_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28mset : 32;
    } reg;
} ipc_ipcm28_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28mclear : 32;
    } reg;
} ipc_ipcm28_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28mstatus : 32;
    } reg;
} ipc_ipcm28_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm28_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28_dr  : 32;
    } reg;
} ipc_ipcm28_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28_dr_1 : 32;
    } reg;
} ipc_ipcm28_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28_dr_2 : 32;
    } reg;
} ipc_ipcm28_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28_dr_3 : 32;
    } reg;
} ipc_ipcm28_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28_dr_4 : 32;
    } reg;
} ipc_ipcm28_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28_dr_5 : 32;
    } reg;
} ipc_ipcm28_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28_dr_6 : 32;
    } reg;
} ipc_ipcm28_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29source : 32;
    } reg;
} ipc_ipcm29_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29dset : 32;
    } reg;
} ipc_ipcm29_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29dclear : 32;
    } reg;
} ipc_ipcm29_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29dstatus : 32;
    } reg;
} ipc_ipcm29_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29_auto_ack  :  1;
        unsigned int ipcm29_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm29_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29mset : 32;
    } reg;
} ipc_ipcm29_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29mclear : 32;
    } reg;
} ipc_ipcm29_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29mstatus : 32;
    } reg;
} ipc_ipcm29_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm29_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29_dr  : 32;
    } reg;
} ipc_ipcm29_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29_dr_1 : 32;
    } reg;
} ipc_ipcm29_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29_dr_2 : 32;
    } reg;
} ipc_ipcm29_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29_dr_3 : 32;
    } reg;
} ipc_ipcm29_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29_dr_4 : 32;
    } reg;
} ipc_ipcm29_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29_dr_5 : 32;
    } reg;
} ipc_ipcm29_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29_dr_6 : 32;
    } reg;
} ipc_ipcm29_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30source : 32;
    } reg;
} ipc_ipcm30_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30dset : 32;
    } reg;
} ipc_ipcm30_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30dclear : 32;
    } reg;
} ipc_ipcm30_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30dstatus : 32;
    } reg;
} ipc_ipcm30_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30_auto_ack  :  1;
        unsigned int ipcm30_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm30_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30mset : 32;
    } reg;
} ipc_ipcm30_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30mclear : 32;
    } reg;
} ipc_ipcm30_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30mstatus : 32;
    } reg;
} ipc_ipcm30_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm30_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30_dr  : 32;
    } reg;
} ipc_ipcm30_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30_dr_1 : 32;
    } reg;
} ipc_ipcm30_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30_dr_2 : 32;
    } reg;
} ipc_ipcm30_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30_dr_3 : 32;
    } reg;
} ipc_ipcm30_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30_dr_4 : 32;
    } reg;
} ipc_ipcm30_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30_dr_5 : 32;
    } reg;
} ipc_ipcm30_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30_dr_6 : 32;
    } reg;
} ipc_ipcm30_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31source : 32;
    } reg;
} ipc_ipcm31_sr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31dset : 32;
    } reg;
} ipc_ipcm31_dset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31dclear : 32;
    } reg;
} ipc_ipcm31_dclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31dstatus : 32;
    } reg;
} ipc_ipcm31_dstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31_auto_ack  :  1;
        unsigned int ipcm31_auto_link :  1;
        unsigned int reserved_0       : 30;
    } reg;
} ipc_ipcm31_mode_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31mset : 32;
    } reg;
} ipc_ipcm31_mset_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31mclear : 32;
    } reg;
} ipc_ipcm31_mclr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31mstatus : 32;
    } reg;
} ipc_ipcm31_mstatus_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31_send :  2;
        unsigned int reserved_0  : 30;
    } reg;
} ipc_ipcm31_send_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31_dr  : 32;
    } reg;
} ipc_ipcm31_dat_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31_dr_1 : 32;
    } reg;
} ipc_ipcm31_dat_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31_dr_2 : 32;
    } reg;
} ipc_ipcm31_dat_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31_dr_3 : 32;
    } reg;
} ipc_ipcm31_dat_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31_dr_4 : 32;
    } reg;
} ipc_ipcm31_dat_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31_dr_5 : 32;
    } reg;
} ipc_ipcm31_dat_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31_dr_6 : 32;
    } reg;
} ipc_ipcm31_dat_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis0   : 32;
    } reg;
} ipc_ipcm_mis0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris0   : 32;
    } reg;
} ipc_ipcm_ris0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis1   : 32;
    } reg;
} ipc_ipcm_mis1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris1   : 32;
    } reg;
} ipc_ipcm_ris1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis2   : 32;
    } reg;
} ipc_ipcm_mis2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris2   : 32;
    } reg;
} ipc_ipcm_ris2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis3   : 32;
    } reg;
} ipc_ipcm_mis3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris3   : 32;
    } reg;
} ipc_ipcm_ris3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis4   : 32;
    } reg;
} ipc_ipcm_mis4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris4   : 32;
    } reg;
} ipc_ipcm_ris4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis5   : 32;
    } reg;
} ipc_ipcm_mis5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris5   : 32;
    } reg;
} ipc_ipcm_ris5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis6   : 32;
    } reg;
} ipc_ipcm_mis6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris6   : 32;
    } reg;
} ipc_ipcm_ris6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis7   : 32;
    } reg;
} ipc_ipcm_mis7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris7   : 32;
    } reg;
} ipc_ipcm_ris7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis8   : 32;
    } reg;
} ipc_ipcm_mis8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris8   : 32;
    } reg;
} ipc_ipcm_ris8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis9   : 32;
    } reg;
} ipc_ipcm_mis9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris9   : 32;
    } reg;
} ipc_ipcm_ris9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis10  : 32;
    } reg;
} ipc_ipcm_mis10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris10  : 32;
    } reg;
} ipc_ipcm_ris10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis11  : 32;
    } reg;
} ipc_ipcm_mis11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris11  : 32;
    } reg;
} ipc_ipcm_ris11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis12  : 32;
    } reg;
} ipc_ipcm_mis12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris12  : 32;
    } reg;
} ipc_ipcm_ris12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis13  : 32;
    } reg;
} ipc_ipcm_mis13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris13  : 32;
    } reg;
} ipc_ipcm_ris13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis14  : 32;
    } reg;
} ipc_ipcm_mis14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris14  : 32;
    } reg;
} ipc_ipcm_ris14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis15  : 32;
    } reg;
} ipc_ipcm_mis15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris15  : 32;
    } reg;
} ipc_ipcm_ris15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis16  : 32;
    } reg;
} ipc_ipcm_mis16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris16  : 32;
    } reg;
} ipc_ipcm_ris16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis17  : 32;
    } reg;
} ipc_ipcm_mis17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris17  : 32;
    } reg;
} ipc_ipcm_ris17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis18  : 32;
    } reg;
} ipc_ipcm_mis18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris18  : 32;
    } reg;
} ipc_ipcm_ris18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis19  : 32;
    } reg;
} ipc_ipcm_mis19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris19  : 32;
    } reg;
} ipc_ipcm_ris19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis20  : 32;
    } reg;
} ipc_ipcm_mis20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris20  : 32;
    } reg;
} ipc_ipcm_ris20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis21  : 32;
    } reg;
} ipc_ipcm_mis21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris21  : 32;
    } reg;
} ipc_ipcm_ris21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis22  : 32;
    } reg;
} ipc_ipcm_mis22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris22  : 32;
    } reg;
} ipc_ipcm_ris22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis23  : 32;
    } reg;
} ipc_ipcm_mis23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris23  : 32;
    } reg;
} ipc_ipcm_ris23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis24  : 32;
    } reg;
} ipc_ipcm_mis24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris24  : 32;
    } reg;
} ipc_ipcm_ris24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis25  : 32;
    } reg;
} ipc_ipcm_mis25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris25  : 32;
    } reg;
} ipc_ipcm_ris25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis26  : 32;
    } reg;
} ipc_ipcm_mis26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris26  : 32;
    } reg;
} ipc_ipcm_ris26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis27  : 32;
    } reg;
} ipc_ipcm_mis27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris27  : 32;
    } reg;
} ipc_ipcm_ris27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis28  : 32;
    } reg;
} ipc_ipcm_mis28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris28  : 32;
    } reg;
} ipc_ipcm_ris28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis29  : 32;
    } reg;
} ipc_ipcm_mis29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris29  : 32;
    } reg;
} ipc_ipcm_ris29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis30  : 32;
    } reg;
} ipc_ipcm_mis30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris30  : 32;
    } reg;
} ipc_ipcm_ris30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmmis31  : 32;
    } reg;
} ipc_ipcm_mis31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmris31  : 32;
    } reg;
} ipc_ipcm_ris31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int data_words :  4;
        unsigned int reserved_0 :  4;
        unsigned int interrupts :  6;
        unsigned int reserved_1 :  2;
        unsigned int mailboxes  :  6;
        unsigned int reserved_2 : 10;
    } reg;
} ipc_ipcm_cfg_stat_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bypass_low : 16;
        unsigned int _bm_       : 16;
    } reg;
} ipc_sec_bypass_low_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int bypass_high : 16;
        unsigned int _bm_        : 16;
    } reg;
} ipc_sec_bypass_high_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sec_mid_cfg0 :  8;
        unsigned int sec_mid_cfg1 :  8;
        unsigned int sec_mid_cfg2 :  8;
        unsigned int sec_mid_cfg3 :  8;
    } reg;
} ipc_sec_mid_cfg_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int sec_best   :  8;
        unsigned int reserved_0 : 24;
    } reg;
} ipc_sec_best_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0_dr_new : 32;
    } reg;
} ipc_ipcm0_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0_dr_new_1 : 32;
    } reg;
} ipc_ipcm0_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0_dr_new_2 : 32;
    } reg;
} ipc_ipcm0_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0_dr_new_3 : 32;
    } reg;
} ipc_ipcm0_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0_dr_new_4 : 32;
    } reg;
} ipc_ipcm0_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0_dr_new_5 : 32;
    } reg;
} ipc_ipcm0_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0_dr_new_6 : 32;
    } reg;
} ipc_ipcm0_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0_dr_new_7 : 32;
    } reg;
} ipc_ipcm0_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1_dr_new : 32;
    } reg;
} ipc_ipcm1_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1_dr_new_1 : 32;
    } reg;
} ipc_ipcm1_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1_dr_new_2 : 32;
    } reg;
} ipc_ipcm1_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1_dr_new_3 : 32;
    } reg;
} ipc_ipcm1_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1_dr_new_4 : 32;
    } reg;
} ipc_ipcm1_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1_dr_new_5 : 32;
    } reg;
} ipc_ipcm1_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1_dr_new_6 : 32;
    } reg;
} ipc_ipcm1_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1_dr_new_7 : 32;
    } reg;
} ipc_ipcm1_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2_dr_new : 32;
    } reg;
} ipc_ipcm2_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2_dr_new_1 : 32;
    } reg;
} ipc_ipcm2_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2_dr_new_2 : 32;
    } reg;
} ipc_ipcm2_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2_dr_new_3 : 32;
    } reg;
} ipc_ipcm2_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2_dr_new_4 : 32;
    } reg;
} ipc_ipcm2_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2_dr_new_5 : 32;
    } reg;
} ipc_ipcm2_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2_dr_new_6 : 32;
    } reg;
} ipc_ipcm2_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2_dr_new_7 : 32;
    } reg;
} ipc_ipcm2_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3_dr_new : 32;
    } reg;
} ipc_ipcm3_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3_dr_new_1 : 32;
    } reg;
} ipc_ipcm3_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3_dr_new_2 : 32;
    } reg;
} ipc_ipcm3_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3_dr_new_3 : 32;
    } reg;
} ipc_ipcm3_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3_dr_new_4 : 32;
    } reg;
} ipc_ipcm3_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3_dr_new_5 : 32;
    } reg;
} ipc_ipcm3_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3_dr_new_6 : 32;
    } reg;
} ipc_ipcm3_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3_dr_new_7 : 32;
    } reg;
} ipc_ipcm3_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4_dr_new : 32;
    } reg;
} ipc_ipcm4_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4_dr_new_1 : 32;
    } reg;
} ipc_ipcm4_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4_dr_new_2 : 32;
    } reg;
} ipc_ipcm4_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4_dr_new_3 : 32;
    } reg;
} ipc_ipcm4_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4_dr_new_4 : 32;
    } reg;
} ipc_ipcm4_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4_dr_new_5 : 32;
    } reg;
} ipc_ipcm4_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4_dr_new_6 : 32;
    } reg;
} ipc_ipcm4_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4_dr_new_7 : 32;
    } reg;
} ipc_ipcm4_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5_dr_new : 32;
    } reg;
} ipc_ipcm5_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5_dr_new_1 : 32;
    } reg;
} ipc_ipcm5_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5_dr_new_2 : 32;
    } reg;
} ipc_ipcm5_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5_dr_new_3 : 32;
    } reg;
} ipc_ipcm5_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5_dr_new_4 : 32;
    } reg;
} ipc_ipcm5_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5_dr_new_5 : 32;
    } reg;
} ipc_ipcm5_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5_dr_new_6 : 32;
    } reg;
} ipc_ipcm5_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5_dr_new_7 : 32;
    } reg;
} ipc_ipcm5_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6_dr_new : 32;
    } reg;
} ipc_ipcm6_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6_dr_new_1 : 32;
    } reg;
} ipc_ipcm6_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6_dr_new_2 : 32;
    } reg;
} ipc_ipcm6_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6_dr_new_3 : 32;
    } reg;
} ipc_ipcm6_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6_dr_new_4 : 32;
    } reg;
} ipc_ipcm6_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6_dr_new_5 : 32;
    } reg;
} ipc_ipcm6_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6_dr_new_6 : 32;
    } reg;
} ipc_ipcm6_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6_dr_new_7 : 32;
    } reg;
} ipc_ipcm6_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7_dr_new : 32;
    } reg;
} ipc_ipcm7_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7_dr_new_1 : 32;
    } reg;
} ipc_ipcm7_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7_dr_new_2 : 32;
    } reg;
} ipc_ipcm7_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7_dr_new_3 : 32;
    } reg;
} ipc_ipcm7_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7_dr_new_4 : 32;
    } reg;
} ipc_ipcm7_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7_dr_new_5 : 32;
    } reg;
} ipc_ipcm7_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7_dr_new_6 : 32;
    } reg;
} ipc_ipcm7_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7_dr_new_7 : 32;
    } reg;
} ipc_ipcm7_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8_dr_new : 32;
    } reg;
} ipc_ipcm8_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8_dr_new_1 : 32;
    } reg;
} ipc_ipcm8_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8_dr_new_2 : 32;
    } reg;
} ipc_ipcm8_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8_dr_new_3 : 32;
    } reg;
} ipc_ipcm8_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8_dr_new_4 : 32;
    } reg;
} ipc_ipcm8_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8_dr_new_5 : 32;
    } reg;
} ipc_ipcm8_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8_dr_new_6 : 32;
    } reg;
} ipc_ipcm8_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8_dr_new_7 : 32;
    } reg;
} ipc_ipcm8_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9_dr_new : 32;
    } reg;
} ipc_ipcm9_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9_dr_new_1 : 32;
    } reg;
} ipc_ipcm9_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9_dr_new_2 : 32;
    } reg;
} ipc_ipcm9_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9_dr_new_3 : 32;
    } reg;
} ipc_ipcm9_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9_dr_new_4 : 32;
    } reg;
} ipc_ipcm9_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9_dr_new_5 : 32;
    } reg;
} ipc_ipcm9_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9_dr_new_6 : 32;
    } reg;
} ipc_ipcm9_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9_dr_new_7 : 32;
    } reg;
} ipc_ipcm9_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10_dr_new : 32;
    } reg;
} ipc_ipcm10_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10_dr_new_1 : 32;
    } reg;
} ipc_ipcm10_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10_dr_new_2 : 32;
    } reg;
} ipc_ipcm10_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10_dr_new_3 : 32;
    } reg;
} ipc_ipcm10_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10_dr_new_4 : 32;
    } reg;
} ipc_ipcm10_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10_dr_new_5 : 32;
    } reg;
} ipc_ipcm10_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10_dr_new_6 : 32;
    } reg;
} ipc_ipcm10_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10_dr_new_7 : 32;
    } reg;
} ipc_ipcm10_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11_dr_new : 32;
    } reg;
} ipc_ipcm11_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11_dr_new_1 : 32;
    } reg;
} ipc_ipcm11_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11_dr_new_2 : 32;
    } reg;
} ipc_ipcm11_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11_dr_new_3 : 32;
    } reg;
} ipc_ipcm11_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11_dr_new_4 : 32;
    } reg;
} ipc_ipcm11_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11_dr_new_5 : 32;
    } reg;
} ipc_ipcm11_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11_dr_new_6 : 32;
    } reg;
} ipc_ipcm11_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11_dr_new_7 : 32;
    } reg;
} ipc_ipcm11_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12_dr_new : 32;
    } reg;
} ipc_ipcm12_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12_dr_new_1 : 32;
    } reg;
} ipc_ipcm12_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12_dr_new_2 : 32;
    } reg;
} ipc_ipcm12_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12_dr_new_3 : 32;
    } reg;
} ipc_ipcm12_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12_dr_new_4 : 32;
    } reg;
} ipc_ipcm12_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12_dr_new_5 : 32;
    } reg;
} ipc_ipcm12_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12_dr_new_6 : 32;
    } reg;
} ipc_ipcm12_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12_dr_new_7 : 32;
    } reg;
} ipc_ipcm12_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13_dr_new : 32;
    } reg;
} ipc_ipcm13_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13_dr_new_1 : 32;
    } reg;
} ipc_ipcm13_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13_dr_new_2 : 32;
    } reg;
} ipc_ipcm13_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13_dr_new_3 : 32;
    } reg;
} ipc_ipcm13_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13_dr_new_4 : 32;
    } reg;
} ipc_ipcm13_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13_dr_new_5 : 32;
    } reg;
} ipc_ipcm13_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13_dr_new_6 : 32;
    } reg;
} ipc_ipcm13_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13_dr_new_7 : 32;
    } reg;
} ipc_ipcm13_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14_dr_new : 32;
    } reg;
} ipc_ipcm14_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14_dr_new_1 : 32;
    } reg;
} ipc_ipcm14_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14_dr_new_2 : 32;
    } reg;
} ipc_ipcm14_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14_dr_new_3 : 32;
    } reg;
} ipc_ipcm14_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14_dr_new_4 : 32;
    } reg;
} ipc_ipcm14_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14_dr_new_5 : 32;
    } reg;
} ipc_ipcm14_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14_dr_new_6 : 32;
    } reg;
} ipc_ipcm14_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14_dr_new_7 : 32;
    } reg;
} ipc_ipcm14_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15_dr_new : 32;
    } reg;
} ipc_ipcm15_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15_dr_new_1 : 32;
    } reg;
} ipc_ipcm15_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15_dr_new_2 : 32;
    } reg;
} ipc_ipcm15_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15_dr_new_3 : 32;
    } reg;
} ipc_ipcm15_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15_dr_new_4 : 32;
    } reg;
} ipc_ipcm15_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15_dr_new_5 : 32;
    } reg;
} ipc_ipcm15_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15_dr_new_6 : 32;
    } reg;
} ipc_ipcm15_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15_dr_new_7 : 32;
    } reg;
} ipc_ipcm15_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16_dr_new : 32;
    } reg;
} ipc_ipcm16_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16_dr_new_1 : 32;
    } reg;
} ipc_ipcm16_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16_dr_new_2 : 32;
    } reg;
} ipc_ipcm16_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16_dr_new_3 : 32;
    } reg;
} ipc_ipcm16_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16_dr_new_4 : 32;
    } reg;
} ipc_ipcm16_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16_dr_new_5 : 32;
    } reg;
} ipc_ipcm16_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16_dr_new_6 : 32;
    } reg;
} ipc_ipcm16_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16_dr_new_7 : 32;
    } reg;
} ipc_ipcm16_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17_dr_new : 32;
    } reg;
} ipc_ipcm17_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17_dr_new_1 : 32;
    } reg;
} ipc_ipcm17_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17_dr_new_2 : 32;
    } reg;
} ipc_ipcm17_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17_dr_new_3 : 32;
    } reg;
} ipc_ipcm17_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17_dr_new_4 : 32;
    } reg;
} ipc_ipcm17_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17_dr_new_5 : 32;
    } reg;
} ipc_ipcm17_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17_dr_new_6 : 32;
    } reg;
} ipc_ipcm17_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17_dr_new_7 : 32;
    } reg;
} ipc_ipcm17_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18_dr_new : 32;
    } reg;
} ipc_ipcm18_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18_dr_new_1 : 32;
    } reg;
} ipc_ipcm18_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18_dr_new_2 : 32;
    } reg;
} ipc_ipcm18_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18_dr_new_3 : 32;
    } reg;
} ipc_ipcm18_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18_dr_new_4 : 32;
    } reg;
} ipc_ipcm18_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18_dr_new_5 : 32;
    } reg;
} ipc_ipcm18_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18_dr_new_6 : 32;
    } reg;
} ipc_ipcm18_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18_dr_new_7 : 32;
    } reg;
} ipc_ipcm18_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19_dr_new : 32;
    } reg;
} ipc_ipcm19_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19_dr_new_1 : 32;
    } reg;
} ipc_ipcm19_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19_dr_new_2 : 32;
    } reg;
} ipc_ipcm19_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19_dr_new_3 : 32;
    } reg;
} ipc_ipcm19_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19_dr_new_4 : 32;
    } reg;
} ipc_ipcm19_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19_dr_new_5 : 32;
    } reg;
} ipc_ipcm19_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19_dr_new_6 : 32;
    } reg;
} ipc_ipcm19_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19_dr_new_7 : 32;
    } reg;
} ipc_ipcm19_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20_dr_new : 32;
    } reg;
} ipc_ipcm20_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20_dr_new_1 : 32;
    } reg;
} ipc_ipcm20_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20_dr_new_2 : 32;
    } reg;
} ipc_ipcm20_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20_dr_new_3 : 32;
    } reg;
} ipc_ipcm20_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20_dr_new_4 : 32;
    } reg;
} ipc_ipcm20_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20_dr_new_5 : 32;
    } reg;
} ipc_ipcm20_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20_dr_new_6 : 32;
    } reg;
} ipc_ipcm20_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20_dr_new_7 : 32;
    } reg;
} ipc_ipcm20_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21_dr_new : 32;
    } reg;
} ipc_ipcm21_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21_dr_new_1 : 32;
    } reg;
} ipc_ipcm21_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21_dr_new_2 : 32;
    } reg;
} ipc_ipcm21_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21_dr_new_3 : 32;
    } reg;
} ipc_ipcm21_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21_dr_new_4 : 32;
    } reg;
} ipc_ipcm21_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21_dr_new_5 : 32;
    } reg;
} ipc_ipcm21_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21_dr_new_6 : 32;
    } reg;
} ipc_ipcm21_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21_dr_new_7 : 32;
    } reg;
} ipc_ipcm21_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22_dr_new : 32;
    } reg;
} ipc_ipcm22_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22_dr_new_1 : 32;
    } reg;
} ipc_ipcm22_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22_dr_new_2 : 32;
    } reg;
} ipc_ipcm22_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22_dr_new_3 : 32;
    } reg;
} ipc_ipcm22_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22_dr_new_4 : 32;
    } reg;
} ipc_ipcm22_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22_dr_new_5 : 32;
    } reg;
} ipc_ipcm22_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22_dr_new_6 : 32;
    } reg;
} ipc_ipcm22_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22_dr_new_7 : 32;
    } reg;
} ipc_ipcm22_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23_dr_new : 32;
    } reg;
} ipc_ipcm23_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23_dr_new_1 : 32;
    } reg;
} ipc_ipcm23_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23_dr_new_2 : 32;
    } reg;
} ipc_ipcm23_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23_dr_new_3 : 32;
    } reg;
} ipc_ipcm23_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23_dr_new_4 : 32;
    } reg;
} ipc_ipcm23_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23_dr_new_5 : 32;
    } reg;
} ipc_ipcm23_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23_dr_new_6 : 32;
    } reg;
} ipc_ipcm23_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23_dr_new_7 : 32;
    } reg;
} ipc_ipcm23_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24_dr_new : 32;
    } reg;
} ipc_ipcm24_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24_dr_new_1 : 32;
    } reg;
} ipc_ipcm24_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24_dr_new_2 : 32;
    } reg;
} ipc_ipcm24_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24_dr_new_3 : 32;
    } reg;
} ipc_ipcm24_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24_dr_new_4 : 32;
    } reg;
} ipc_ipcm24_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24_dr_new_5 : 32;
    } reg;
} ipc_ipcm24_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24_dr_new_6 : 32;
    } reg;
} ipc_ipcm24_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24_dr_new_7 : 32;
    } reg;
} ipc_ipcm24_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25_dr_new : 32;
    } reg;
} ipc_ipcm25_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25_dr_new_1 : 32;
    } reg;
} ipc_ipcm25_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25_dr_new_2 : 32;
    } reg;
} ipc_ipcm25_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25_dr_new_3 : 32;
    } reg;
} ipc_ipcm25_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25_dr_new_4 : 32;
    } reg;
} ipc_ipcm25_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25_dr_new_5 : 32;
    } reg;
} ipc_ipcm25_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25_dr_new_6 : 32;
    } reg;
} ipc_ipcm25_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25_dr_new_7 : 32;
    } reg;
} ipc_ipcm25_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26_dr_new : 32;
    } reg;
} ipc_ipcm26_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26_dr_new_1 : 32;
    } reg;
} ipc_ipcm26_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26_dr_new_2 : 32;
    } reg;
} ipc_ipcm26_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26_dr_new_3 : 32;
    } reg;
} ipc_ipcm26_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26_dr_new_4 : 32;
    } reg;
} ipc_ipcm26_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26_dr_new_5 : 32;
    } reg;
} ipc_ipcm26_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26_dr_new_6 : 32;
    } reg;
} ipc_ipcm26_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26_dr_new_7 : 32;
    } reg;
} ipc_ipcm26_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27_dr_new : 32;
    } reg;
} ipc_ipcm27_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27_dr_new_1 : 32;
    } reg;
} ipc_ipcm27_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27_dr_new_2 : 32;
    } reg;
} ipc_ipcm27_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27_dr_new_3 : 32;
    } reg;
} ipc_ipcm27_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27_dr_new_4 : 32;
    } reg;
} ipc_ipcm27_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27_dr_new_5 : 32;
    } reg;
} ipc_ipcm27_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27_dr_new_6 : 32;
    } reg;
} ipc_ipcm27_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27_dr_new_7 : 32;
    } reg;
} ipc_ipcm27_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28_dr_new : 32;
    } reg;
} ipc_ipcm28_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28_dr_new_1 : 32;
    } reg;
} ipc_ipcm28_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28_dr_new_2 : 32;
    } reg;
} ipc_ipcm28_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28_dr_new_3 : 32;
    } reg;
} ipc_ipcm28_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28_dr_new_4 : 32;
    } reg;
} ipc_ipcm28_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28_dr_new_5 : 32;
    } reg;
} ipc_ipcm28_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28_dr_new_6 : 32;
    } reg;
} ipc_ipcm28_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28_dr_new_7 : 32;
    } reg;
} ipc_ipcm28_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29_dr_new : 32;
    } reg;
} ipc_ipcm29_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29_dr_new_1 : 32;
    } reg;
} ipc_ipcm29_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29_dr_new_2 : 32;
    } reg;
} ipc_ipcm29_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29_dr_new_3 : 32;
    } reg;
} ipc_ipcm29_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29_dr_new_4 : 32;
    } reg;
} ipc_ipcm29_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29_dr_new_5 : 32;
    } reg;
} ipc_ipcm29_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29_dr_new_6 : 32;
    } reg;
} ipc_ipcm29_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29_dr_new_7 : 32;
    } reg;
} ipc_ipcm29_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30_dr_new : 32;
    } reg;
} ipc_ipcm30_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30_dr_new_1 : 32;
    } reg;
} ipc_ipcm30_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30_dr_new_2 : 32;
    } reg;
} ipc_ipcm30_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30_dr_new_3 : 32;
    } reg;
} ipc_ipcm30_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30_dr_new_4 : 32;
    } reg;
} ipc_ipcm30_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30_dr_new_5 : 32;
    } reg;
} ipc_ipcm30_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30_dr_new_6 : 32;
    } reg;
} ipc_ipcm30_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30_dr_new_7 : 32;
    } reg;
} ipc_ipcm30_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31_dr_new : 32;
    } reg;
} ipc_ipcm31_data_0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31_dr_new_1 : 32;
    } reg;
} ipc_ipcm31_data_1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31_dr_new_2 : 32;
    } reg;
} ipc_ipcm31_data_2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31_dr_new_3 : 32;
    } reg;
} ipc_ipcm31_data_3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31_dr_new_4 : 32;
    } reg;
} ipc_ipcm31_data_4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31_dr_new_5 : 32;
    } reg;
} ipc_ipcm31_data_5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31_dr_new_6 : 32;
    } reg;
} ipc_ipcm31_data_6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31_dr_new_7 : 32;
    } reg;
} ipc_ipcm31_data_7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0_src_mid :  8;
        unsigned int reserved_0    : 24;
    } reg;
} ipc_ipcm0_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1_src_mid :  8;
        unsigned int reserved_0    : 24;
    } reg;
} ipc_ipcm1_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2_src_mid :  8;
        unsigned int reserved_0    : 24;
    } reg;
} ipc_ipcm2_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3_src_mid :  8;
        unsigned int reserved_0    : 24;
    } reg;
} ipc_ipcm3_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4_src_mid :  8;
        unsigned int reserved_0    : 24;
    } reg;
} ipc_ipcm4_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5_src_mid :  8;
        unsigned int reserved_0    : 24;
    } reg;
} ipc_ipcm5_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6_src_mid :  8;
        unsigned int reserved_0    : 24;
    } reg;
} ipc_ipcm6_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7_src_mid :  8;
        unsigned int reserved_0    : 24;
    } reg;
} ipc_ipcm7_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8_src_mid :  8;
        unsigned int reserved_0    : 24;
    } reg;
} ipc_ipcm8_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9_src_mid :  8;
        unsigned int reserved_0    : 24;
    } reg;
} ipc_ipcm9_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm10_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm11_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm12_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm13_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm14_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm15_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm16_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm17_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm18_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm19_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm20_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm21_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm22_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm23_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm24_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm25_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm26_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm27_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm28_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm29_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm30_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31_src_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm31_src_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm0_dest_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm0_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm1_dest_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm1_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm2_dest_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm2_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm3_dest_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm3_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm4_dest_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm4_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm5_dest_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm5_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm6_dest_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm6_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm7_dest_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm7_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm8_dest_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm8_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm9_dest_mid :  8;
        unsigned int reserved_0     : 24;
    } reg;
} ipc_ipcm9_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm10_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm10_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm11_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm11_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm12_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm12_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm13_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm13_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm14_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm14_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm15_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm15_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm16_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm16_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm17_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm17_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm18_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm18_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm19_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm19_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm20_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm20_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm21_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm21_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm22_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm22_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm23_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm23_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm24_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm24_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm25_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm25_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm26_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm26_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm27_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm27_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm28_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm28_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm29_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm29_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm30_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm30_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcm31_dest_mid :  8;
        unsigned int reserved_0      : 24;
    } reg;
} ipc_ipcm31_dest_mid_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int iten       :  1;
        unsigned int reserved_0 : 31;
    } reg;
} ipc_ipcm_tcr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int inttest    : 32;
    } reg;
} ipc_ipcm_tor_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail0_data_num :  4;
        unsigned int reserved_0     : 28;
    } reg;
} ipc_mail0_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail1_data_num :  4;
        unsigned int reserved_0     : 28;
    } reg;
} ipc_mail1_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail2_data_num :  4;
        unsigned int reserved_0     : 28;
    } reg;
} ipc_mail2_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail3_data_num :  4;
        unsigned int reserved_0     : 28;
    } reg;
} ipc_mail3_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail4_data_num :  4;
        unsigned int reserved_0     : 28;
    } reg;
} ipc_mail4_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail5_data_num :  4;
        unsigned int reserved_0     : 28;
    } reg;
} ipc_mail5_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail6_data_num :  4;
        unsigned int reserved_0     : 28;
    } reg;
} ipc_mail6_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail7_data_num :  4;
        unsigned int reserved_0     : 28;
    } reg;
} ipc_mail7_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail8_data_num :  4;
        unsigned int reserved_0     : 28;
    } reg;
} ipc_mail8_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail9_data_num :  4;
        unsigned int reserved_0     : 28;
    } reg;
} ipc_mail9_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail10_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail10_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail11_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail11_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail12_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail12_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail13_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail13_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail14_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail14_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail15_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail15_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail16_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail16_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail17_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail17_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail18_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail18_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail19_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail19_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail20_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail20_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail21_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail21_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail22_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail22_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail23_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail23_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail24_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail24_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail25_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail25_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail26_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail26_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail27_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail27_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail28_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail28_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail29_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail29_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail30_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail30_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int mail31_data_num :  4;
        unsigned int reserved_0      : 28;
    } reg;
} ipc_mail31_data_num_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partnumber0 :  8;
        unsigned int reserved_0  : 24;
    } reg;
} ipc_ipcmperiphid0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int partnumber1 :  4;
        unsigned int designer0   :  4;
        unsigned int reserved_0  : 24;
    } reg;
} ipc_ipcmperiphid1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int designer1  :  4;
        unsigned int revision   :  4;
        unsigned int reserved_0 : 24;
    } reg;
} ipc_ipcmperiphid2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int cfg        :  8;
        unsigned int reserved_0 : 24;
    } reg;
} ipc_ipcmperiphid3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmpcellid0 :  8;
        unsigned int reserved_0   : 24;
    } reg;
} ipc_ipcmpcellid0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmpcellid1 :  8;
        unsigned int reserved_0   : 24;
    } reg;
} ipc_ipcmpcellid1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmpcellid2 :  8;
        unsigned int reserved_0   : 24;
    } reg;
} ipc_ipcmpcellid2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int ipcmpcellid3 :  8;
        unsigned int reserved_0   : 24;
    } reg;
} ipc_ipcmpcellid3_t;

#endif
