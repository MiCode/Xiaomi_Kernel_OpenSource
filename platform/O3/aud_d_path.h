/*
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 * Description: head file for aud_d_path
 *
 */

#ifndef __AUD_D_PATH_REGIF_H__
#define __AUD_D_PATH_REGIF_H__

#define AUD_D_PATH_M_PDM0                     0x0000
#define AUD_D_PATH_M_PDM0_REG_AUD_EN_0_SHIFT                0
#define AUD_D_PATH_M_PDM0_REG_AUD_EN_0_MASK                 0x00000001
#define AUD_D_PATH_M_PDM0_REG_LEFT_EN_0_SHIFT               1
#define AUD_D_PATH_M_PDM0_REG_LEFT_EN_0_MASK                0x00000002
#define AUD_D_PATH_M_PDM0_REG_RIGHT_EN_0_SHIFT              2
#define AUD_D_PATH_M_PDM0_REG_RIGHT_EN_0_MASK               0x00000004
#define AUD_D_PATH_M_PDM0_REG_DEC_MODE_0_SHIFT              3
#define AUD_D_PATH_M_PDM0_REG_DEC_MODE_0_MASK               0x000000f8
#define AUD_D_PATH_M_PDM0_REG_GAIN_0_SHIFT                  8
#define AUD_D_PATH_M_PDM0_REG_GAIN_0_MASK                   0x00000700
#define AUD_D_PATH_M_PDM0_REG_UX_SWAP_0_SHIFT               11
#define AUD_D_PATH_M_PDM0_REG_UX_SWAP_0_MASK                0x00001800
#define AUD_D_PATH_M_PDM1                     0x0004
#define AUD_D_PATH_M_PDM1_REG_AUD_EN_1_SHIFT                0
#define AUD_D_PATH_M_PDM1_REG_AUD_EN_1_MASK                 0x00000001
#define AUD_D_PATH_M_PDM1_REG_LEFT_EN_1_SHIFT               1
#define AUD_D_PATH_M_PDM1_REG_LEFT_EN_1_MASK                0x00000002
#define AUD_D_PATH_M_PDM1_REG_RIGHT_EN_1_SHIFT              2
#define AUD_D_PATH_M_PDM1_REG_RIGHT_EN_1_MASK               0x00000004
#define AUD_D_PATH_M_PDM1_REG_DEC_MODE_1_SHIFT              3
#define AUD_D_PATH_M_PDM1_REG_DEC_MODE_1_MASK               0x000000f8
#define AUD_D_PATH_M_PDM1_REG_GAIN_1_SHIFT                  8
#define AUD_D_PATH_M_PDM1_REG_GAIN_1_MASK                   0x00000700
#define AUD_D_PATH_M_PDM1_REG_UX_SWAP_1_SHIFT               11
#define AUD_D_PATH_M_PDM1_REG_UX_SWAP_1_MASK                0x00001800
#define AUD_D_PATH_M_PDM2                     0x0008
#define AUD_D_PATH_M_PDM2_REG_AUD_EN_2_SHIFT                0
#define AUD_D_PATH_M_PDM2_REG_AUD_EN_2_MASK                 0x00000001
#define AUD_D_PATH_M_PDM2_REG_LEFT_EN_2_SHIFT               1
#define AUD_D_PATH_M_PDM2_REG_LEFT_EN_2_MASK                0x00000002
#define AUD_D_PATH_M_PDM2_REG_RIGHT_EN_2_SHIFT              2
#define AUD_D_PATH_M_PDM2_REG_RIGHT_EN_2_MASK               0x00000004
#define AUD_D_PATH_M_PDM2_REG_DEC_MODE_2_SHIFT              3
#define AUD_D_PATH_M_PDM2_REG_DEC_MODE_2_MASK               0x000000f8
#define AUD_D_PATH_M_PDM2_REG_GAIN_2_SHIFT                  8
#define AUD_D_PATH_M_PDM2_REG_GAIN_2_MASK                   0x00000700
#define AUD_D_PATH_M_PDM2_REG_UX_SWAP_2_SHIFT               11
#define AUD_D_PATH_M_PDM2_REG_UX_SWAP_2_MASK                0x00001800
#define AUD_D_PATH_M_AUD_DPATH_TAIL           0x3ffc

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_aud_en_0   :  1;
        unsigned int reg_left_en_0  :  1;
        unsigned int reg_right_en_0 :  1;
        unsigned int reg_dec_mode_0 :  5;
        unsigned int reg_gain_0     :  3;
        unsigned int reg_ux_swap_0  :  2;
        unsigned int reserved_0     : 19;
    } reg;
} aud_d_path_m_pdm0_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_aud_en_1   :  1;
        unsigned int reg_left_en_1  :  1;
        unsigned int reg_right_en_1 :  1;
        unsigned int reg_dec_mode_1 :  5;
        unsigned int reg_gain_1     :  3;
        unsigned int reg_ux_swap_1  :  2;
        unsigned int reserved_0     : 19;
    } reg;
} aud_d_path_m_pdm1_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_aud_en_2   :  1;
        unsigned int reg_left_en_2  :  1;
        unsigned int reg_right_en_2 :  1;
        unsigned int reg_dec_mode_2 :  5;
        unsigned int reg_gain_2     :  3;
        unsigned int reg_ux_swap_2  :  2;
        unsigned int reserved_0     : 19;
    } reg;
} aud_d_path_m_pdm2_t;

typedef union {
    unsigned int val;
    struct {
        unsigned int reg_aud_dpath_tail : 32;
    } reg;
} aud_d_path_m_aud_dpath_tail_t;

#endif
