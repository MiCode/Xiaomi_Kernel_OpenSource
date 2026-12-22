/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for key_resume
 *
 */

#ifndef __KEY_RESUME_REGIF_H__
#define __KEY_RESUME_REGIF_H__

#define KEY_RESUME_C_EFUSE_VER                    0x0000
#define KEY_RESUME_DONE                           0x0004
#define KEY_RESUME_DONE_SND_DONE_SHIFT                              0
#define KEY_RESUME_DONE_SND_DONE_MASK                               0x00000001
#define KEY_RESUME_DONE_RCV_DONE_SHIFT                              1
#define KEY_RESUME_DONE_RCV_DONE_MASK                               0x00000002
#define KEY_RESUME_DONE_CLR                       0x0008
#define KEY_RESUME_DONE_CLR_SND_DONE_CLR_SHIFT                      0
#define KEY_RESUME_DONE_CLR_RCV_DONE_CLR_SHIFT                      1
#define KEY_RESUME_KEY_STORE0                     0x0020
#define KEY_RESUME_KEY_STORE1                     0x0024
#define KEY_RESUME_KEY_STORE2                     0x0028
#define KEY_RESUME_KEY_STORE3                     0x002c
#define KEY_RESUME_KEY_STORE4                     0x0030
#define KEY_RESUME_KEY_STORE5                     0x0034
#define KEY_RESUME_KEY_STORE6                     0x0038
#define KEY_RESUME_KEY_STORE7                     0x003c
#define KEY_RESUME_KEY_STORE8                     0x0040
#define KEY_RESUME_KEY_STORE9                     0x0044
#define KEY_RESUME_KEY_STORE10                    0x0048
#define KEY_RESUME_KEY_STORE11                    0x004c
#define KEY_RESUME_KEY_STORE12                    0x0050
#define KEY_RESUME_KEY_STORE13                    0x0054
#define KEY_RESUME_KEY_STORE14                    0x0058
#define KEY_RESUME_KEY_STORE15                    0x005c
#define KEY_RESUME_KEY_STORE16                    0x0060
#define KEY_RESUME_KEY_STORE17                    0x0064
#define KEY_RESUME_KEY_STORE18                    0x0068
#define KEY_RESUME_KEY_STORE19                    0x006c
#define KEY_RESUME_KEY_STORE20                    0x0070
#define KEY_RESUME_KEY_STORE21                    0x0074
#define KEY_RESUME_KEY_STORE22                    0x0078
#define KEY_RESUME_KEY_STORE23                    0x007c
#define KEY_RESUME_KEY_STORE24                    0x0080
#define KEY_RESUME_KEY_STORE25                    0x0084
#define KEY_RESUME_KEY_STORE26                    0x0088
#define KEY_RESUME_KEY_STORE27                    0x008c
#define KEY_RESUME_KEY_STORE28                    0x0090
#define KEY_RESUME_KEY_STORE29                    0x0094
#define KEY_RESUME_KEY_STORE30                    0x0098
#define KEY_RESUME_KEY_STORE31                    0x009c
#define KEY_RESUME_KEY_STORE32                    0x00a0
#define KEY_RESUME_KEY_STORE33                    0x00a4
#define KEY_RESUME_KEY_STORE34                    0x00a8
#define KEY_RESUME_KEY_STORE35                    0x00ac
#define KEY_RESUME_KEY_STORE36                    0x00b0
#define KEY_RESUME_KEY_STORE37                    0x00b4
#define KEY_RESUME_KEY_STORE38                    0x00b8
#define KEY_RESUME_KEY_STORE39                    0x00bc
#define KEY_RESUME_KEY_STORE40                    0x00c0
#define KEY_RESUME_KEY_STORE41                    0x00c4
#define KEY_RESUME_KEY_STORE42                    0x00c8
#define KEY_RESUME_KEY_STORE43                    0x00cc
#define KEY_RESUME_KEY_STORE44                    0x00d0
#define KEY_RESUME_KEY_STORE45                    0x00d4
#define KEY_RESUME_KEY_STORE46                    0x00d8
#define KEY_RESUME_KEY_STORE47                    0x00dc
#define KEY_RESUME_KEY_STORE48                    0x00e0
#define KEY_RESUME_KEY_STORE49                    0x00e4
#define KEY_RESUME_KEY_STORE50                    0x00e8
#define KEY_RESUME_KEY_STORE51                    0x00ec
#define KEY_RESUME_KEY_STORE52                    0x00f0
#define KEY_RESUME_KEY_STORE53                    0x00f4
#define KEY_RESUME_KEY_STORE54                    0x00f8
#define KEY_RESUME_KEY_STORE55                    0x00fc
#define KEY_RESUME_KEY_STORE56                    0x0100
#define KEY_RESUME_KEY_STORE57                    0x0104
#define KEY_RESUME_KEY_STORE58                    0x0108
#define KEY_RESUME_KEY_STORE59                    0x010c
#define KEY_RESUME_KEY_STORE60                    0x0110
#define KEY_RESUME_KEY_STORE61                    0x0114
#define KEY_RESUME_KEY_STORE62                    0x0118
#define KEY_RESUME_KEY_STORE63                    0x011c
#define KEY_RESUME_KEY_STORE64                    0x0120
#define KEY_RESUME_KEY_STORE65                    0x0124
#define KEY_RESUME_KEY_STORE66                    0x0128
#define KEY_RESUME_KEY_STORE67                    0x012c
#define KEY_RESUME_KEY_STORE68                    0x0130
#define KEY_RESUME_KEY_STORE69                    0x0134
#define KEY_RESUME_KEY_STORE70                    0x0138
#define KEY_RESUME_KEY_STORE71                    0x013c
#define KEY_RESUME_KEY_STORE72                    0x0140
#define KEY_RESUME_KEY_STORE73                    0x0144
#define KEY_RESUME_KEY_STORE74                    0x0148
#define KEY_RESUME_KEY_STORE75                    0x014c
#define KEY_RESUME_KEY_STORE76                    0x0150
#define KEY_RESUME_KEY_STORE77                    0x0154
#define KEY_RESUME_KEY_STORE78                    0x0158
#define KEY_RESUME_KEY_STORE79                    0x015c
#define KEY_RESUME_KEY_STORE80                    0x0160
#define KEY_RESUME_KEY_STORE81                    0x0164
#define KEY_RESUME_KEY_STORE82                    0x0168
#define KEY_RESUME_KEY_STORE83                    0x016c
#define KEY_RESUME_KEY_STORE84                    0x0170
#define KEY_RESUME_KEY_STORE85                    0x0174
#define KEY_RESUME_KEY_STORE86                    0x0178
#define KEY_RESUME_KEY_STORE87                    0x017c
#define KEY_RESUME_KEY_STORE88                    0x0180
#define KEY_RESUME_KEY_STORE89                    0x0184
#define KEY_RESUME_KEY_STORE90                    0x0188
#define KEY_RESUME_KEY_STORE91                    0x018c
#define KEY_RESUME_KEY_STORE92                    0x0190
#define KEY_RESUME_KEY_STORE93                    0x0194
#define KEY_RESUME_KEY_STORE94                    0x0198
#define KEY_RESUME_KEY_STORE95                    0x019c
#define KEY_RESUME_KEY_STORE96                    0x01a0
#define KEY_RESUME_KEY_STORE97                    0x01a4
#define KEY_RESUME_KEY_STORE98                    0x01a8
#define KEY_RESUME_KEY_STORE99                    0x01ac
#define KEY_RESUME_KEY_STORE100                   0x01b0
#define KEY_RESUME_KEY_STORE101                   0x01b4
#define KEY_RESUME_KEY_STORE102                   0x01b8
#define KEY_RESUME_KEY_STORE103                   0x01bc
#define KEY_RESUME_KEY_STORE104                   0x01c0
#define KEY_RESUME_KEY_STORE105                   0x01c4
#define KEY_RESUME_KEY_STORE106                   0x01c8
#define KEY_RESUME_KEY_STORE107                   0x01cc
#define KEY_RESUME_KEY_STORE108                   0x01d0
#define KEY_RESUME_KEY_STORE109                   0x01d4
#define KEY_RESUME_KEY_STORE110                   0x01d8
#define KEY_RESUME_KEY_STORE111                   0x01dc
#define KEY_RESUME_KEY_STORE112                   0x01e0
#define KEY_RESUME_KEY_STORE113                   0x01e4
#define KEY_RESUME_KEY_STORE114                   0x01e8
#define KEY_RESUME_KEY_STORE115                   0x01ec
#define KEY_RESUME_KEY_STORE116                   0x01f0
#define KEY_RESUME_KEY_STORE117                   0x01f4
#define KEY_RESUME_KEY_STORE118                   0x01f8
#define KEY_RESUME_KEY_STORE119                   0x01fc
#define KEY_RESUME_KEY_STORE120                   0x0200
#define KEY_RESUME_KEY_STORE121                   0x0204
#define KEY_RESUME_KEY_STORE122                   0x0208
#define KEY_RESUME_KEY_STORE123                   0x020c
#define KEY_RESUME_KEY_STORE124                   0x0210
#define KEY_RESUME_KEY_STORE125                   0x0214
#define KEY_RESUME_KEY_STORE126                   0x0218
#define KEY_RESUME_KEY_STORE127                   0x021c
#define KEY_RESUME_KEY_STORE128                   0x0220
#define KEY_RESUME_KEY_STORE129                   0x0224
#define KEY_RESUME_KEY_STORE130                   0x0228
#define KEY_RESUME_KEY_STORE131                   0x022c
#define KEY_RESUME_KEY_STORE132                   0x0230
#define KEY_RESUME_KEY_STORE133                   0x0234
#define KEY_RESUME_KEY_STORE134                   0x0238
#define KEY_RESUME_KEY_STORE135                   0x023c
#define KEY_RESUME_KEY_STORE136                   0x0240
#define KEY_RESUME_KEY_STORE137                   0x0244
#define KEY_RESUME_KEY_STORE138                   0x0248
#define KEY_RESUME_KEY_STORE139                   0x024c
#define KEY_RESUME_KEY_STORE140                   0x0250
#define KEY_RESUME_KEY_STORE141                   0x0254
#define KEY_RESUME_KEY_STORE142                   0x0258
#define KEY_RESUME_KEY_STORE143                   0x025c
#define KEY_RESUME_KEY_STORE144                   0x0260
#define KEY_RESUME_KEY_STORE145                   0x0264
#define KEY_RESUME_KEY_STORE146                   0x0268
#define KEY_RESUME_KEY_STORE147                   0x026c
#define KEY_RESUME_KEY_STORE148                   0x0270
#define KEY_RESUME_KEY_STORE149                   0x0274
#define KEY_RESUME_KEY_STORE150                   0x0278
#define KEY_RESUME_KEY_STORE151                   0x027c
#define KEY_RESUME_KEY_STORE152                   0x0280
#define KEY_RESUME_KEY_STORE153                   0x0284
#define KEY_RESUME_KEY_STORE154                   0x0288
#define KEY_RESUME_KEY_STORE155                   0x028c
#define KEY_RESUME_KEY_STORE156                   0x0290
#define KEY_RESUME_KEY_STORE157                   0x0294
#define KEY_RESUME_KEY_STORE158                   0x0298
#define KEY_RESUME_KEY_STORE159                   0x029c
#define KEY_RESUME_KEY_STORE160                   0x02a0
#define KEY_RESUME_KEY_STORE161                   0x02a4
#define KEY_RESUME_KEY_STORE162                   0x02a8
#define KEY_RESUME_KEY_STORE163                   0x02ac
#define KEY_RESUME_KEY_STORE164                   0x02b0
#define KEY_RESUME_KEY_STORE165                   0x02b4
#define KEY_RESUME_KEY_STORE166                   0x02b8
#define KEY_RESUME_KEY_STORE167                   0x02bc
#define KEY_RESUME_KEY_STORE168                   0x02c0
#define KEY_RESUME_KEY_STORE169                   0x02c4
#define KEY_RESUME_KEY_STORE170                   0x02c8
#define KEY_RESUME_KEY_STORE171                   0x02cc
#define KEY_RESUME_KEY_STORE172                   0x02d0
#define KEY_RESUME_KEY_STORE173                   0x02d4
#define KEY_RESUME_KEY_STORE174                   0x02d8
#define KEY_RESUME_KEY_STORE175                   0x02dc
#define KEY_RESUME_KEY_STORE176                   0x02e0
#define KEY_RESUME_KEY_STORE177                   0x02e4
#define KEY_RESUME_KEY_STORE178                   0x02e8
#define KEY_RESUME_KEY_STORE179                   0x02ec
#define KEY_RESUME_KEY_STORE180                   0x02f0
#define KEY_RESUME_KEY_STORE181                   0x02f4
#define KEY_RESUME_KEY_STORE182                   0x02f8
#define KEY_RESUME_KEY_STORE183                   0x02fc
#define KEY_RESUME_KEY_STORE184                   0x0300
#define KEY_RESUME_KEY_STORE185                   0x0304
#define KEY_RESUME_KEY_STORE186                   0x0308
#define KEY_RESUME_KEY_STORE187                   0x030c
#define KEY_RESUME_KEY_STORE188                   0x0310
#define KEY_RESUME_KEY_STORE189                   0x0314
#define KEY_RESUME_KEY_STORE190                   0x0318
#define KEY_RESUME_KEY_STORE191                   0x031c
#define KEY_RESUME_KEY_STORE192                   0x0320
#define KEY_RESUME_KEY_STORE193                   0x0324
#define KEY_RESUME_KEY_STORE194                   0x0328
#define KEY_RESUME_KEY_STORE195                   0x032c
#define KEY_RESUME_KEY_STORE196                   0x0330
#define KEY_RESUME_KEY_STORE197                   0x0334
#define KEY_RESUME_KEY_STORE198                   0x0338
#define KEY_RESUME_KEY_STORE199                   0x033c
#define KEY_RESUME_KEY_STORE200                   0x0340
#define KEY_RESUME_KEY_STORE201                   0x0344
#define KEY_RESUME_KEY_STORE202                   0x0348
#define KEY_RESUME_KEY_STORE203                   0x034c
#define KEY_RESUME_KEY_STORE204                   0x0350
#define KEY_RESUME_KEY_STORE205                   0x0354
#define KEY_RESUME_KEY_STORE206                   0x0358
#define KEY_RESUME_KEY_STORE207                   0x035c
#define KEY_RESUME_KEY_STORE208                   0x0360
#define KEY_RESUME_KEY_STORE209                   0x0364
#define KEY_RESUME_KEY_STORE210                   0x0368
#define KEY_RESUME_KEY_STORE211                   0x036c
#define KEY_RESUME_KEY_STORE212                   0x0370
#define KEY_RESUME_KEY_STORE213                   0x0374
#define KEY_RESUME_KEY_STORE214                   0x0378
#define KEY_RESUME_KEY_STORE215                   0x037c
#define KEY_RESUME_KEY_STORE216                   0x0380
#define KEY_RESUME_KEY_STORE217                   0x0384
#define KEY_RESUME_KEY_STORE218                   0x0388
#define KEY_RESUME_KEY_STORE219                   0x038c
#define KEY_RESUME_KEY_STORE220                   0x0390
#define KEY_RESUME_KEY_STORE221                   0x0394
#define KEY_RESUME_KEY_STORE222                   0x0398
#define KEY_RESUME_KEY_STORE223                   0x039c
#define KEY_RESUME_KEY_STORE224                   0x03a0
#define KEY_RESUME_KEY_STORE225                   0x03a4
#define KEY_RESUME_KEY_STORE226                   0x03a8
#define KEY_RESUME_KEY_STORE227                   0x03ac
#define KEY_RESUME_KEY_STORE228                   0x03b0
#define KEY_RESUME_KEY_STORE229                   0x03b4
#define KEY_RESUME_KEY_STORE230                   0x03b8
#define KEY_RESUME_KEY_STORE231                   0x03bc
#define KEY_RESUME_KEY_STORE232                   0x03c0
#define KEY_RESUME_KEY_STORE233                   0x03c4
#define KEY_RESUME_KEY_STORE234                   0x03c8
#define KEY_RESUME_KEY_STORE235                   0x03cc
#define KEY_RESUME_KEY_STORE236                   0x03d0
#define KEY_RESUME_KEY_STORE237                   0x03d4
#define KEY_RESUME_KEY_STORE238                   0x03d8
#define KEY_RESUME_KEY_STORE239                   0x03dc
#define KEY_RESUME_KEY_STORE240                   0x03e0
#define KEY_RESUME_KEY_STORE241                   0x03e4
#define KEY_RESUME_KEY_STORE242                   0x03e8
#define KEY_RESUME_KEY_STORE243                   0x03ec
#define KEY_RESUME_KEY_STORE244                   0x03f0
#define KEY_RESUME_KEY_STORE245                   0x03f4
#define KEY_RESUME_KEY_STORE246                   0x03f8
#define KEY_RESUME_KEY_STORE247                   0x03fc
#define KEY_RESUME_KEY_STORE248                   0x0400
#define KEY_RESUME_KEY_STORE249                   0x0404
#define KEY_RESUME_KEY_STORE250                   0x0408
#define KEY_RESUME_KEY_STORE251                   0x040c
#define KEY_RESUME_KEY_STORE252                   0x0410
#define KEY_RESUME_KEY_STORE253                   0x0414
#define KEY_RESUME_KEY_STORE254                   0x0418
#define KEY_RESUME_KEY_STORE255                   0x041c
#define KEY_RESUME_KEY_STORE256                   0x0420
#define KEY_RESUME_KEY_STORE257                   0x0424
#define KEY_RESUME_KEY_STORE258                   0x0428
#define KEY_RESUME_KEY_STORE259                   0x042c
#define KEY_RESUME_KEY_STORE260                   0x0430
#define KEY_RESUME_KEY_STORE261                   0x0434
#define KEY_RESUME_KEY_STORE262                   0x0438
#define KEY_RESUME_KEY_STORE263                   0x043c
#define KEY_RESUME_KEY_STORE264                   0x0440
#define KEY_RESUME_KEY_STORE265                   0x0444
#define KEY_RESUME_KEY_STORE266                   0x0448
#define KEY_RESUME_KEY_STORE267                   0x044c
#define KEY_RESUME_KEY_STORE268                   0x0450
#define KEY_RESUME_KEY_STORE269                   0x0454
#define KEY_RESUME_KEY_STORE270                   0x0458
#define KEY_RESUME_KEY_STORE271                   0x045c
#define KEY_RESUME_KEY_STORE272                   0x0460
#define KEY_RESUME_KEY_STORE273                   0x0464
#define KEY_RESUME_KEY_STORE274                   0x0468
#define KEY_RESUME_KEY_STORE275                   0x046c
#define KEY_RESUME_KEY_STORE276                   0x0470
#define KEY_RESUME_KEY_STORE277                   0x0474
#define KEY_RESUME_KEY_STORE278                   0x0478
#define KEY_RESUME_KEY_STORE279                   0x047c
#define KEY_RESUME_KEY_STORE280                   0x0480
#define KEY_RESUME_KEY_STORE281                   0x0484
#define KEY_RESUME_KEY_STORE282                   0x0488
#define KEY_RESUME_KEY_STORE283                   0x048c
#define KEY_RESUME_KEY_STORE284                   0x0490
#define KEY_RESUME_KEY_STORE285                   0x0494
#define KEY_RESUME_KEY_STORE286                   0x0498
#define KEY_RESUME_KEY_STORE287                   0x049c
#define KEY_RESUME_KEY_STORE288                   0x04a0
#define KEY_RESUME_KEY_STORE289                   0x04a4
#define KEY_RESUME_RESUME_TEST_REGISTER           0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int version    : 32;
    } reg;
} key_resume_c_efuse_ver_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_resume_snd_done :  1;
        unsigned int key_resume_rcv_done :  1;
        unsigned int reserved_0          : 30;
    } reg;
} key_resume_done_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_resume_snd_done_clr :  1;
        unsigned int key_resume_rcv_done_clr :  1;
        unsigned int reserved_0              : 30;
    } reg;
} key_resume_done_clr_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store0 : 32;
    } reg;
} key_resume_key_store0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store1 : 32;
    } reg;
} key_resume_key_store1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store2 : 32;
    } reg;
} key_resume_key_store2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store3 : 32;
    } reg;
} key_resume_key_store3_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store4 : 32;
    } reg;
} key_resume_key_store4_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store5 : 32;
    } reg;
} key_resume_key_store5_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store6 : 32;
    } reg;
} key_resume_key_store6_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store7 : 32;
    } reg;
} key_resume_key_store7_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store8 : 32;
    } reg;
} key_resume_key_store8_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store9 : 32;
    } reg;
} key_resume_key_store9_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store10 : 32;
    } reg;
} key_resume_key_store10_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store11 : 32;
    } reg;
} key_resume_key_store11_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store12 : 32;
    } reg;
} key_resume_key_store12_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store13 : 32;
    } reg;
} key_resume_key_store13_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store14 : 32;
    } reg;
} key_resume_key_store14_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store15 : 32;
    } reg;
} key_resume_key_store15_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store16 : 32;
    } reg;
} key_resume_key_store16_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store17 : 32;
    } reg;
} key_resume_key_store17_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store18 : 32;
    } reg;
} key_resume_key_store18_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store19 : 32;
    } reg;
} key_resume_key_store19_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store20 : 32;
    } reg;
} key_resume_key_store20_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store21 : 32;
    } reg;
} key_resume_key_store21_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store22 : 32;
    } reg;
} key_resume_key_store22_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store23 : 32;
    } reg;
} key_resume_key_store23_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store24 : 32;
    } reg;
} key_resume_key_store24_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store25 : 32;
    } reg;
} key_resume_key_store25_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store26 : 32;
    } reg;
} key_resume_key_store26_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store27 : 32;
    } reg;
} key_resume_key_store27_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store28 : 32;
    } reg;
} key_resume_key_store28_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store29 : 32;
    } reg;
} key_resume_key_store29_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store30 : 32;
    } reg;
} key_resume_key_store30_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store31 : 32;
    } reg;
} key_resume_key_store31_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store32 : 32;
    } reg;
} key_resume_key_store32_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store33 : 32;
    } reg;
} key_resume_key_store33_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store34 : 32;
    } reg;
} key_resume_key_store34_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store35 : 32;
    } reg;
} key_resume_key_store35_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store36 : 32;
    } reg;
} key_resume_key_store36_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store37 : 32;
    } reg;
} key_resume_key_store37_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store38 : 32;
    } reg;
} key_resume_key_store38_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store39 : 32;
    } reg;
} key_resume_key_store39_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store40 : 32;
    } reg;
} key_resume_key_store40_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store41 : 32;
    } reg;
} key_resume_key_store41_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store42 : 32;
    } reg;
} key_resume_key_store42_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store43 : 32;
    } reg;
} key_resume_key_store43_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store44 : 32;
    } reg;
} key_resume_key_store44_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store45 : 32;
    } reg;
} key_resume_key_store45_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store46 : 32;
    } reg;
} key_resume_key_store46_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store47 : 32;
    } reg;
} key_resume_key_store47_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store48 : 32;
    } reg;
} key_resume_key_store48_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store49 : 32;
    } reg;
} key_resume_key_store49_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store50 : 32;
    } reg;
} key_resume_key_store50_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store51 : 32;
    } reg;
} key_resume_key_store51_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store52 : 32;
    } reg;
} key_resume_key_store52_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store53 : 32;
    } reg;
} key_resume_key_store53_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store54 : 32;
    } reg;
} key_resume_key_store54_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store55 : 32;
    } reg;
} key_resume_key_store55_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store56 : 32;
    } reg;
} key_resume_key_store56_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store57 : 32;
    } reg;
} key_resume_key_store57_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store58 : 32;
    } reg;
} key_resume_key_store58_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store59 : 32;
    } reg;
} key_resume_key_store59_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store60 : 32;
    } reg;
} key_resume_key_store60_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store61 : 32;
    } reg;
} key_resume_key_store61_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store62 : 32;
    } reg;
} key_resume_key_store62_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store63 : 32;
    } reg;
} key_resume_key_store63_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store64 : 32;
    } reg;
} key_resume_key_store64_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store65 : 32;
    } reg;
} key_resume_key_store65_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store66 : 32;
    } reg;
} key_resume_key_store66_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store67 : 32;
    } reg;
} key_resume_key_store67_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store68 : 32;
    } reg;
} key_resume_key_store68_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store69 : 32;
    } reg;
} key_resume_key_store69_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store70 : 32;
    } reg;
} key_resume_key_store70_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store71 : 32;
    } reg;
} key_resume_key_store71_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store72 : 32;
    } reg;
} key_resume_key_store72_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store73 : 32;
    } reg;
} key_resume_key_store73_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store74 : 32;
    } reg;
} key_resume_key_store74_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store75 : 32;
    } reg;
} key_resume_key_store75_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store76 : 32;
    } reg;
} key_resume_key_store76_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store77 : 32;
    } reg;
} key_resume_key_store77_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store78 : 32;
    } reg;
} key_resume_key_store78_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store79 : 32;
    } reg;
} key_resume_key_store79_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store80 : 32;
    } reg;
} key_resume_key_store80_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store81 : 32;
    } reg;
} key_resume_key_store81_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store82 : 32;
    } reg;
} key_resume_key_store82_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store83 : 32;
    } reg;
} key_resume_key_store83_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store84 : 32;
    } reg;
} key_resume_key_store84_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store85 : 32;
    } reg;
} key_resume_key_store85_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store86 : 32;
    } reg;
} key_resume_key_store86_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store87 : 32;
    } reg;
} key_resume_key_store87_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store88 : 32;
    } reg;
} key_resume_key_store88_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store89 : 32;
    } reg;
} key_resume_key_store89_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store90 : 32;
    } reg;
} key_resume_key_store90_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store91 : 32;
    } reg;
} key_resume_key_store91_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store92 : 32;
    } reg;
} key_resume_key_store92_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store93 : 32;
    } reg;
} key_resume_key_store93_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store94 : 32;
    } reg;
} key_resume_key_store94_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store95 : 32;
    } reg;
} key_resume_key_store95_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store96 : 32;
    } reg;
} key_resume_key_store96_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store97 : 32;
    } reg;
} key_resume_key_store97_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store98 : 32;
    } reg;
} key_resume_key_store98_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store99 : 32;
    } reg;
} key_resume_key_store99_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store100 : 32;
    } reg;
} key_resume_key_store100_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store101 : 32;
    } reg;
} key_resume_key_store101_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store102 : 32;
    } reg;
} key_resume_key_store102_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store103 : 32;
    } reg;
} key_resume_key_store103_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store104 : 32;
    } reg;
} key_resume_key_store104_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store105 : 32;
    } reg;
} key_resume_key_store105_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store106 : 32;
    } reg;
} key_resume_key_store106_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store107 : 32;
    } reg;
} key_resume_key_store107_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store108 : 32;
    } reg;
} key_resume_key_store108_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store109 : 32;
    } reg;
} key_resume_key_store109_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store110 : 32;
    } reg;
} key_resume_key_store110_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store111 : 32;
    } reg;
} key_resume_key_store111_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store112 : 32;
    } reg;
} key_resume_key_store112_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store113 : 32;
    } reg;
} key_resume_key_store113_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store114 : 32;
    } reg;
} key_resume_key_store114_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store115 : 32;
    } reg;
} key_resume_key_store115_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store116 : 32;
    } reg;
} key_resume_key_store116_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store117 : 32;
    } reg;
} key_resume_key_store117_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store118 : 32;
    } reg;
} key_resume_key_store118_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store119 : 32;
    } reg;
} key_resume_key_store119_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store120 : 32;
    } reg;
} key_resume_key_store120_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store121 : 32;
    } reg;
} key_resume_key_store121_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store122 : 32;
    } reg;
} key_resume_key_store122_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store123 : 32;
    } reg;
} key_resume_key_store123_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store124 : 32;
    } reg;
} key_resume_key_store124_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store125 : 32;
    } reg;
} key_resume_key_store125_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store126 : 32;
    } reg;
} key_resume_key_store126_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store127 : 32;
    } reg;
} key_resume_key_store127_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store128 : 32;
    } reg;
} key_resume_key_store128_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store129 : 32;
    } reg;
} key_resume_key_store129_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store130 : 32;
    } reg;
} key_resume_key_store130_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store131 : 32;
    } reg;
} key_resume_key_store131_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store132 : 32;
    } reg;
} key_resume_key_store132_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store133 : 32;
    } reg;
} key_resume_key_store133_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store134 : 32;
    } reg;
} key_resume_key_store134_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store135 : 32;
    } reg;
} key_resume_key_store135_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store136 : 32;
    } reg;
} key_resume_key_store136_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store137 : 32;
    } reg;
} key_resume_key_store137_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store138 : 32;
    } reg;
} key_resume_key_store138_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store139 : 32;
    } reg;
} key_resume_key_store139_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store140 : 32;
    } reg;
} key_resume_key_store140_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store141 : 32;
    } reg;
} key_resume_key_store141_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store142 : 32;
    } reg;
} key_resume_key_store142_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store143 : 32;
    } reg;
} key_resume_key_store143_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store144 : 32;
    } reg;
} key_resume_key_store144_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store145 : 32;
    } reg;
} key_resume_key_store145_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store146 : 32;
    } reg;
} key_resume_key_store146_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store147 : 32;
    } reg;
} key_resume_key_store147_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store148 : 32;
    } reg;
} key_resume_key_store148_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store149 : 32;
    } reg;
} key_resume_key_store149_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store150 : 32;
    } reg;
} key_resume_key_store150_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store151 : 32;
    } reg;
} key_resume_key_store151_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store152 : 32;
    } reg;
} key_resume_key_store152_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store153 : 32;
    } reg;
} key_resume_key_store153_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store154 : 32;
    } reg;
} key_resume_key_store154_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store155 : 32;
    } reg;
} key_resume_key_store155_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store156 : 32;
    } reg;
} key_resume_key_store156_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store157 : 32;
    } reg;
} key_resume_key_store157_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store158 : 32;
    } reg;
} key_resume_key_store158_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store159 : 32;
    } reg;
} key_resume_key_store159_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store160 : 32;
    } reg;
} key_resume_key_store160_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store161 : 32;
    } reg;
} key_resume_key_store161_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store162 : 32;
    } reg;
} key_resume_key_store162_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store163 : 32;
    } reg;
} key_resume_key_store163_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store164 : 32;
    } reg;
} key_resume_key_store164_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store165 : 32;
    } reg;
} key_resume_key_store165_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store166 : 32;
    } reg;
} key_resume_key_store166_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store167 : 32;
    } reg;
} key_resume_key_store167_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store168 : 32;
    } reg;
} key_resume_key_store168_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store169 : 32;
    } reg;
} key_resume_key_store169_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store170 : 32;
    } reg;
} key_resume_key_store170_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store171 : 32;
    } reg;
} key_resume_key_store171_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store172 : 32;
    } reg;
} key_resume_key_store172_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store173 : 32;
    } reg;
} key_resume_key_store173_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store174 : 32;
    } reg;
} key_resume_key_store174_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store175 : 32;
    } reg;
} key_resume_key_store175_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store176 : 32;
    } reg;
} key_resume_key_store176_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store177 : 32;
    } reg;
} key_resume_key_store177_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store178 : 32;
    } reg;
} key_resume_key_store178_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store179 : 32;
    } reg;
} key_resume_key_store179_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store180 : 32;
    } reg;
} key_resume_key_store180_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store181 : 32;
    } reg;
} key_resume_key_store181_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store182 : 32;
    } reg;
} key_resume_key_store182_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store183 : 32;
    } reg;
} key_resume_key_store183_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store184 : 32;
    } reg;
} key_resume_key_store184_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store185 : 32;
    } reg;
} key_resume_key_store185_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store186 : 32;
    } reg;
} key_resume_key_store186_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store187 : 32;
    } reg;
} key_resume_key_store187_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store188 : 32;
    } reg;
} key_resume_key_store188_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store189 : 32;
    } reg;
} key_resume_key_store189_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store190 : 32;
    } reg;
} key_resume_key_store190_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store191 : 32;
    } reg;
} key_resume_key_store191_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store192 : 32;
    } reg;
} key_resume_key_store192_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store193 : 32;
    } reg;
} key_resume_key_store193_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store194 : 32;
    } reg;
} key_resume_key_store194_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store195 : 32;
    } reg;
} key_resume_key_store195_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store196 : 32;
    } reg;
} key_resume_key_store196_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store197 : 32;
    } reg;
} key_resume_key_store197_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store198 : 32;
    } reg;
} key_resume_key_store198_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store199 : 32;
    } reg;
} key_resume_key_store199_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store200 : 32;
    } reg;
} key_resume_key_store200_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store201 : 32;
    } reg;
} key_resume_key_store201_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store202 : 32;
    } reg;
} key_resume_key_store202_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store203 : 32;
    } reg;
} key_resume_key_store203_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store204 : 32;
    } reg;
} key_resume_key_store204_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store205 : 32;
    } reg;
} key_resume_key_store205_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store206 : 32;
    } reg;
} key_resume_key_store206_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store207 : 32;
    } reg;
} key_resume_key_store207_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store208 : 32;
    } reg;
} key_resume_key_store208_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store209 : 32;
    } reg;
} key_resume_key_store209_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store210 : 32;
    } reg;
} key_resume_key_store210_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store211 : 32;
    } reg;
} key_resume_key_store211_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store212 : 32;
    } reg;
} key_resume_key_store212_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store213 : 32;
    } reg;
} key_resume_key_store213_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store214 : 32;
    } reg;
} key_resume_key_store214_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store215 : 32;
    } reg;
} key_resume_key_store215_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store216 : 32;
    } reg;
} key_resume_key_store216_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store217 : 32;
    } reg;
} key_resume_key_store217_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store218 : 32;
    } reg;
} key_resume_key_store218_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store219 : 32;
    } reg;
} key_resume_key_store219_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store220 : 32;
    } reg;
} key_resume_key_store220_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store221 : 32;
    } reg;
} key_resume_key_store221_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store222 : 32;
    } reg;
} key_resume_key_store222_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store223 : 32;
    } reg;
} key_resume_key_store223_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store224 : 32;
    } reg;
} key_resume_key_store224_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store225 : 32;
    } reg;
} key_resume_key_store225_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store226 : 32;
    } reg;
} key_resume_key_store226_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store227 : 32;
    } reg;
} key_resume_key_store227_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store228 : 32;
    } reg;
} key_resume_key_store228_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store229 : 32;
    } reg;
} key_resume_key_store229_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store230 : 32;
    } reg;
} key_resume_key_store230_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store231 : 32;
    } reg;
} key_resume_key_store231_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store232 : 32;
    } reg;
} key_resume_key_store232_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store233 : 32;
    } reg;
} key_resume_key_store233_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store234 : 32;
    } reg;
} key_resume_key_store234_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store235 : 32;
    } reg;
} key_resume_key_store235_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store236 : 32;
    } reg;
} key_resume_key_store236_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store237 : 32;
    } reg;
} key_resume_key_store237_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store238 : 32;
    } reg;
} key_resume_key_store238_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store239 : 32;
    } reg;
} key_resume_key_store239_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store240 : 32;
    } reg;
} key_resume_key_store240_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store241 : 32;
    } reg;
} key_resume_key_store241_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store242 : 32;
    } reg;
} key_resume_key_store242_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store243 : 32;
    } reg;
} key_resume_key_store243_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store244 : 32;
    } reg;
} key_resume_key_store244_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store245 : 32;
    } reg;
} key_resume_key_store245_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store246 : 32;
    } reg;
} key_resume_key_store246_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store247 : 32;
    } reg;
} key_resume_key_store247_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store248 : 32;
    } reg;
} key_resume_key_store248_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store249 : 32;
    } reg;
} key_resume_key_store249_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store250 : 32;
    } reg;
} key_resume_key_store250_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store251 : 32;
    } reg;
} key_resume_key_store251_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store252 : 32;
    } reg;
} key_resume_key_store252_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store253 : 32;
    } reg;
} key_resume_key_store253_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store254 : 32;
    } reg;
} key_resume_key_store254_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store255 : 32;
    } reg;
} key_resume_key_store255_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store256 : 32;
    } reg;
} key_resume_key_store256_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store257 : 32;
    } reg;
} key_resume_key_store257_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store258 : 32;
    } reg;
} key_resume_key_store258_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store259 : 32;
    } reg;
} key_resume_key_store259_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store260 : 32;
    } reg;
} key_resume_key_store260_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store261 : 32;
    } reg;
} key_resume_key_store261_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store262 : 32;
    } reg;
} key_resume_key_store262_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store263 : 32;
    } reg;
} key_resume_key_store263_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store264 : 32;
    } reg;
} key_resume_key_store264_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store265 : 32;
    } reg;
} key_resume_key_store265_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store266 : 32;
    } reg;
} key_resume_key_store266_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store267 : 32;
    } reg;
} key_resume_key_store267_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store268 : 32;
    } reg;
} key_resume_key_store268_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store269 : 32;
    } reg;
} key_resume_key_store269_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store270 : 32;
    } reg;
} key_resume_key_store270_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store271 : 32;
    } reg;
} key_resume_key_store271_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store272 : 32;
    } reg;
} key_resume_key_store272_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store273 : 32;
    } reg;
} key_resume_key_store273_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store274 : 32;
    } reg;
} key_resume_key_store274_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store275 : 32;
    } reg;
} key_resume_key_store275_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store276 : 32;
    } reg;
} key_resume_key_store276_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store277 : 32;
    } reg;
} key_resume_key_store277_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store278 : 32;
    } reg;
} key_resume_key_store278_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store279 : 32;
    } reg;
} key_resume_key_store279_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store280 : 32;
    } reg;
} key_resume_key_store280_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store281 : 32;
    } reg;
} key_resume_key_store281_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store282 : 32;
    } reg;
} key_resume_key_store282_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store283 : 32;
    } reg;
} key_resume_key_store283_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store284 : 32;
    } reg;
} key_resume_key_store284_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store285 : 32;
    } reg;
} key_resume_key_store285_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store286 : 32;
    } reg;
} key_resume_key_store286_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store287 : 32;
    } reg;
} key_resume_key_store287_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store288 : 32;
    } reg;
} key_resume_key_store288_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int key_store289 : 32;
    } reg;
} key_resume_key_store289_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int resume_test_register : 32;
    } reg;
} key_resume_resume_test_register_t;

#endif
