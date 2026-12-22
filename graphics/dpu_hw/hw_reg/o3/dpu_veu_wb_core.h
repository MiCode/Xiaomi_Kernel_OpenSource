/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_veu_wb_core
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 1024Byte
 * GenerateDate : 2024-12-19 19:28:11
 * author/date  : 2024.2.28/wangtiancheng
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_VEU_WB_CORE_REGIF_H__
#define __DPU_VEU_WB_CORE_REGIF_H__

#define DPU_VEU_WB_CORE_REG_DEFAULT_NS                         0x0000
#define DPU_VEU_WB_CORE_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                        0 /* reg_default_ns, W1P, 1 bit */
#define DPU_VEU_WB_CORE_REG_DEFAULT_SE                         0x0004
#define DPU_VEU_WB_CORE_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                        0 /* reg_default_se, W1P, 1 bit */
#define DPU_VEU_WB_CORE_RELOAD_EN_NS                           0x000c
#define DPU_VEU_WB_CORE_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                         0
#define DPU_VEU_WB_CORE_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                          0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_VEU_WB_CORE_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                         1
#define DPU_VEU_WB_CORE_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                          0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_VEU_WB_CORE_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                          2
#define DPU_VEU_WB_CORE_RELOAD_EN_NS_SHADOW_READ_EN_MASK                           0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_VEU_WB_CORE_RELOAD_EN_SE                           0x0010
#define DPU_VEU_WB_CORE_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT                      0
#define DPU_VEU_WB_CORE_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK                       0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_VEU_WB_CORE_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT                      1
#define DPU_VEU_WB_CORE_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK                       0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_VEU_WB_CORE_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT                       2
#define DPU_VEU_WB_CORE_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK                        0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_VEU_WB_CORE_FORCE_PULSE                            0x0014
#define DPU_VEU_WB_CORE_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                       0 /* force_update_pulse, W1P, 1 bit */
#define DPU_VEU_WB_CORE_FORCE_PULSE_SE                         0x0018
#define DPU_VEU_WB_CORE_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT                 0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_VEU_WB_CORE_LBUS_ERR_IRQ_INT_RAW                   0x0020
#define DPU_VEU_WB_CORE_LBUS_ERR_IRQ_INT_RAW_LBUS_ERR_INT_RAW_SHIFT                0 /* lbus_err_int_raw, W1C, 1 bit */
#define DPU_VEU_WB_CORE_LBUS_ERR_IRQ_INT_FORCE                 0x0024
#define DPU_VEU_WB_CORE_LBUS_ERR_IRQ_INT_FORCE_LBUS_ERR_INT_RAW_SHIFT              0 /* lbus_err_int_raw, W1S, 1 bit */
#define DPU_VEU_WB_CORE_LBUS_ERR_IRQ_INT_MASK                  0x0028
#define DPU_VEU_WB_CORE_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_SHIFT              0
#define DPU_VEU_WB_CORE_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_MASK               0x00000001 /* lbus_err_int_mask, RW, 1 bit */
#define DPU_VEU_WB_CORE_LBUS_ERR_IRQ_INT_STATUS                0x002c
#define DPU_VEU_WB_CORE_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_SHIFT          0
#define DPU_VEU_WB_CORE_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_MASK           0x00000001 /* lbus_err_int_status, RO, 1 bit */
#define DPU_VEU_WB_CORE_LBUS_ERR_INT_ADDR                      0x0030
#define DPU_VEU_WB_CORE_WB_MODE_CTRL                           0x0040
#define DPU_VEU_WB_CORE_WB_MODE_CTRL_WB_WDMA_FBC_EN_SHIFT                          0
#define DPU_VEU_WB_CORE_WB_MODE_CTRL_WB_WDMA_FBC_EN_MASK                           0x00000001 /* wb_wdma_fbc_en, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_MODE_CTRL_WB_OUT_FORMAT_SHIFT                           8
#define DPU_VEU_WB_CORE_WB_MODE_CTRL_WB_OUT_FORMAT_MASK                            0x00001f00 /* wb_out_format, RW, 5 bit */
#define DPU_VEU_WB_CORE_WB_MODE_CTRL_WB_ROT_MODE_SHIFT                             13
#define DPU_VEU_WB_CORE_WB_MODE_CTRL_WB_ROT_MODE_MASK                              0x00006000 /* wb_rot_mode, RW, 2 bit */
#define DPU_VEU_WB_CORE_WB_MODE_CTRL_WB_FLIP_MODE_SHIFT                            16
#define DPU_VEU_WB_CORE_WB_MODE_CTRL_WB_FLIP_MODE_MASK                             0x00030000 /* wb_flip_mode, RW, 2 bit */
#define DPU_VEU_WB_CORE_WB_OUT_ORI_PIC_SIZE                    0x0044
#define DPU_VEU_WB_CORE_WB_OUT_ORI_PIC_SIZE_WB_OUT_ORI_WIDTH_SHIFT                 0
#define DPU_VEU_WB_CORE_WB_OUT_ORI_PIC_SIZE_WB_OUT_ORI_WIDTH_MASK                  0x0000ffff /* wb_out_ori_width, RW, 16 bit */
#define DPU_VEU_WB_CORE_WB_OUT_ORI_PIC_SIZE_WB_OUT_ORI_HEIGHT_SHIFT                16
#define DPU_VEU_WB_CORE_WB_OUT_ORI_PIC_SIZE_WB_OUT_ORI_HEIGHT_MASK                 0xffff0000 /* wb_out_ori_height, RW, 16 bit */
#define DPU_VEU_WB_CORE_WB_OUT_SUBFRAME_CORD                   0x0048
#define DPU_VEU_WB_CORE_WB_OUT_SUBFRAME_CORD_WB_OUT_SUBFRAME_LTOPX_SHIFT           0
#define DPU_VEU_WB_CORE_WB_OUT_SUBFRAME_CORD_WB_OUT_SUBFRAME_LTOPX_MASK            0x0000ffff /* wb_out_subframe_ltopx, RW, 16 bit */
#define DPU_VEU_WB_CORE_WB_OUT_SUBFRAME_CORD_WB_OUT_SUBFRAME_LTOPY_SHIFT           16
#define DPU_VEU_WB_CORE_WB_OUT_SUBFRAME_CORD_WB_OUT_SUBFRAME_LTOPY_MASK            0xffff0000 /* wb_out_subframe_ltopy, RW, 16 bit */
#define DPU_VEU_WB_CORE_WB_OUT_SUBFRAME_SIZE                   0x004c
#define DPU_VEU_WB_CORE_WB_OUT_SUBFRAME_SIZE_WB_OUT_SUBFRAME_WIDTH_SHIFT           0
#define DPU_VEU_WB_CORE_WB_OUT_SUBFRAME_SIZE_WB_OUT_SUBFRAME_WIDTH_MASK            0x0000ffff /* wb_out_subframe_width, RW, 16 bit */
#define DPU_VEU_WB_CORE_WB_OUT_SUBFRAME_SIZE_WB_OUT_SUBFRAME_HEIGHT_SHIFT          16
#define DPU_VEU_WB_CORE_WB_OUT_SUBFRAME_SIZE_WB_OUT_SUBFRAME_HEIGHT_MASK           0xffff0000 /* wb_out_subframe_height, RW, 16 bit */
#define DPU_VEU_WB_CORE_WB_WDMA_BASE_ADDR0_LOW                 0x0050
#define DPU_VEU_WB_CORE_WB_WDMA_BASE_ADDR0_HIGH                0x0054
#define DPU_VEU_WB_CORE_WB_WDMA_BASE_ADDR0_HIGH_WB_WDMA_BASE_ADDR0_HIGH_SHIFT      0
#define DPU_VEU_WB_CORE_WB_WDMA_BASE_ADDR0_HIGH_WB_WDMA_BASE_ADDR0_HIGH_MASK       0x00000fff /* wb_wdma_base_addr0_high, RW, 12 bit */
#define DPU_VEU_WB_CORE_WB_WDMA_BASE_ADDR1_LOW                 0x0058
#define DPU_VEU_WB_CORE_WB_WDMA_BASE_ADDR1_HIGH                0x005c
#define DPU_VEU_WB_CORE_WB_WDMA_BASE_ADDR1_HIGH_WB_WDMA_BASE_ADDR1_HIGH_SHIFT      0
#define DPU_VEU_WB_CORE_WB_WDMA_BASE_ADDR1_HIGH_WB_WDMA_BASE_ADDR1_HIGH_MASK       0x00000fff /* wb_wdma_base_addr1_high, RW, 12 bit */
#define DPU_VEU_WB_CORE_WB_WDMA_STRIDE                         0x0060
#define DPU_VEU_WB_CORE_WB_WDMA_STRIDE_WB_WDMA_STRIDE_SHIFT                        0
#define DPU_VEU_WB_CORE_WB_WDMA_STRIDE_WB_WDMA_STRIDE_MASK                         0x0000ffff /* wb_wdma_stride, RW, 16 bit */
#define DPU_VEU_WB_CORE_WB_AXI_FEATURE                         0x0064
#define DPU_VEU_WB_CORE_WB_AXI_FEATURE_WB_WDMA_OUTSTANDING_NUM_SHIFT               0
#define DPU_VEU_WB_CORE_WB_AXI_FEATURE_WB_WDMA_OUTSTANDING_NUM_MASK                0x0000001f /* wb_wdma_outstanding_num, RW, 5 bit */
#define DPU_VEU_WB_CORE_WB_AXI_FEATURE_WB_WDMA_BURST_LEN_SHIFT                     8
#define DPU_VEU_WB_CORE_WB_AXI_FEATURE_WB_WDMA_BURST_LEN_MASK                      0x00001f00 /* wb_wdma_burst_len, RW, 5 bit */
#define DPU_VEU_WB_CORE_WB_AXI_FEATURE_WB_WDMA_BOUNDARY_EN_SHIFT                   13
#define DPU_VEU_WB_CORE_WB_AXI_FEATURE_WB_WDMA_BOUNDARY_EN_MASK                    0x00002000 /* wb_wdma_boundary_en, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_AXI_FEATURE_WB_WDMA_BURST_BOUNDARY_SHIFT                14
#define DPU_VEU_WB_CORE_WB_AXI_FEATURE_WB_WDMA_BURST_BOUNDARY_MASK                 0x00004000 /* wb_wdma_burst_boundary, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_AXI_FEATURE_WB_AFBC_PLD_32BYTE_ALIGN_EN_SHIFT           15
#define DPU_VEU_WB_CORE_WB_AXI_FEATURE_WB_AFBC_PLD_32BYTE_ALIGN_EN_MASK            0x00008000 /* wb_afbc_pld_32byte_align_en, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_AXI_SIDE_SIGNAL                     0x0068
#define DPU_VEU_WB_CORE_WB_AXI_SIDE_SIGNAL_WB_WDMA_QOS_SHIFT                       0
#define DPU_VEU_WB_CORE_WB_AXI_SIDE_SIGNAL_WB_WDMA_QOS_MASK                        0x0000000f /* wb_wdma_qos, RW, 4 bit */
#define DPU_VEU_WB_CORE_WB_AXI_SIDE_SIGNAL_WB_WDMA_REGION_SHIFT                    4
#define DPU_VEU_WB_CORE_WB_AXI_SIDE_SIGNAL_WB_WDMA_REGION_MASK                     0x000000f0 /* wb_wdma_region, RW, 4 bit */
#define DPU_VEU_WB_CORE_WB_AXI_SIDE_SIGNAL_WB_WDMA_CACHE_SHIFT                     8
#define DPU_VEU_WB_CORE_WB_AXI_SIDE_SIGNAL_WB_WDMA_CACHE_MASK                      0x00000f00 /* wb_wdma_cache, RW, 4 bit */
#define DPU_VEU_WB_CORE_WB_AXI_SECU                            0x006c
#define DPU_VEU_WB_CORE_WB_AXI_SECU_WB_AXI_SECU_SHIFT                              0
#define DPU_VEU_WB_CORE_WB_AXI_SECU_WB_AXI_SECU_MASK                               0x00000001 /* wb_axi_secu, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_AXI_NSAID_SEL                       0x0070
#define DPU_VEU_WB_CORE_WB_AXI_NSAID_SEL_WB_WDMA_NSAID_SEL_SHIFT                   0
#define DPU_VEU_WB_CORE_WB_AXI_NSAID_SEL_WB_WDMA_NSAID_SEL_MASK                    0x00000001 /* wb_wdma_nsaid_sel, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_AFBC_MODE                           0x0074
#define DPU_VEU_WB_CORE_WB_AFBC_MODE_FBC_COPY_MODE_EN_SHIFT                        0
#define DPU_VEU_WB_CORE_WB_AFBC_MODE_FBC_COPY_MODE_EN_MASK                         0x00000001 /* fbc_copy_mode_en, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_AFBC_MODE_FBC_DEFAULT_COLOR_EN_SHIFT                    1
#define DPU_VEU_WB_CORE_WB_AFBC_MODE_FBC_DEFAULT_COLOR_EN_MASK                     0x00000002 /* fbc_default_color_en, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_AFBC_MODE_FBC_YUV_TRANSFORM_EN_SHIFT                    2
#define DPU_VEU_WB_CORE_WB_AFBC_MODE_FBC_YUV_TRANSFORM_EN_MASK                     0x00000004 /* fbc_yuv_transform_en, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_AFBC_MODE_FBC_TILE_HD_MODE_EN_SHIFT                     3
#define DPU_VEU_WB_CORE_WB_AFBC_MODE_FBC_TILE_HD_MODE_EN_MASK                      0x00000008 /* fbc_tile_hd_mode_en, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_AFBC_MODE_FBC_TILE_WIDE_SHIFT                           4
#define DPU_VEU_WB_CORE_WB_AFBC_MODE_FBC_TILE_WIDE_MASK                            0x00000010 /* fbc_tile_wide, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_AFBC_MODE_FBC_TILE_SPLIT_EN_SHIFT                       5
#define DPU_VEU_WB_CORE_WB_AFBC_MODE_FBC_TILE_SPLIT_EN_MASK                        0x00000020 /* fbc_tile_split_en, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_RAW                     0x00b0
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_RAW_WB_ROT_FBC16X16_ERR_RAW_SHIFT           0 /* wb_rot_fbc16x16_err_raw, W1C, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_RAW_WB_BASE_ADDR_16A_ERR_RAW_SHIFT          1 /* wb_base_addr_16a_err_raw, W1C, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_RAW_WB_LTOPXY_ALIGN_ERR_RAW_SHIFT           2 /* wb_ltopxy_align_err_raw, W1C, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_RAW_WB_YUV_2ALIGN_ERR_RAW_SHIFT             3 /* wb_yuv_2align_err_raw, W1C, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_RAW_WB_OUTSIZE_SUB_GT_ORI_RAW_SHIFT         4 /* wb_outsize_sub_gt_ori_raw, W1C, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_RAW_WB_CVT_A_ERR_RAW_SHIFT                  5 /* wb_cvt_a_err_raw, W1C, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_RAW_WB_S2T_MEM_ERR_RAW_SHIFT                6 /* wb_s2t_mem_err_raw, W1C, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_RAW_WB_TMG_ONLINE_ERR_RAW_SHIFT             7 /* wb_tmg_online_err_raw, W1C, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_RAW_WB_TMG_UNDERRUN_IRQ_RAW_SHIFT           8 /* wb_tmg_underrun_irq_raw, W1C, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_RAW_WB_TMG_START_TIMEOUT_IRQ_RAW_SHIFT      9 /* wb_tmg_start_timeout_irq_raw, W1C, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_RAW_WB_TMG_DONE_TIMEOUT_IRQ_RAW_SHIFT       10 /* wb_tmg_done_timeout_irq_raw, W1C, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_RAW_WB_TMG_CFG_ERR_RAW_SHIFT                11 /* wb_tmg_cfg_err_raw, W1C, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_RAW_WB_SCL_MEM_ERR_RAW_SHIFT                12 /* wb_scl_mem_err_raw, W1C, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_RAW_WB_SLICE_HEADER_ERR_RAW_SHIFT           13 /* wb_slice_header_err_raw, W1C, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_RAW_WB_WB_IN_PNUM_ERR_RAW_SHIFT             14 /* wb_wb_in_pnum_err_raw, W1C, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_RAW_WB_DCT_OUT_PNUM_ERR_RAW_SHIFT           15 /* wb_dct_out_pnum_err_raw, W1C, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_FORCE                   0x00b4
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_FORCE_WB_ROT_FBC16X16_ERR_RAW_SHIFT         0 /* wb_rot_fbc16x16_err_raw, W1S, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_FORCE_WB_BASE_ADDR_16A_ERR_RAW_SHIFT        1 /* wb_base_addr_16a_err_raw, W1S, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_FORCE_WB_LTOPXY_ALIGN_ERR_RAW_SHIFT         2 /* wb_ltopxy_align_err_raw, W1S, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_FORCE_WB_YUV_2ALIGN_ERR_RAW_SHIFT           3 /* wb_yuv_2align_err_raw, W1S, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_FORCE_WB_OUTSIZE_SUB_GT_ORI_RAW_SHIFT       4 /* wb_outsize_sub_gt_ori_raw, W1S, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_FORCE_WB_CVT_A_ERR_RAW_SHIFT                5 /* wb_cvt_a_err_raw, W1S, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_FORCE_WB_S2T_MEM_ERR_RAW_SHIFT              6 /* wb_s2t_mem_err_raw, W1S, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_FORCE_WB_TMG_ONLINE_ERR_RAW_SHIFT           7 /* wb_tmg_online_err_raw, W1S, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_FORCE_WB_TMG_UNDERRUN_IRQ_RAW_SHIFT         8 /* wb_tmg_underrun_irq_raw, W1S, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_FORCE_WB_TMG_START_TIMEOUT_IRQ_RAW_SHIFT    9 /* wb_tmg_start_timeout_irq_raw, W1S, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_FORCE_WB_TMG_DONE_TIMEOUT_IRQ_RAW_SHIFT     10 /* wb_tmg_done_timeout_irq_raw, W1S, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_FORCE_WB_TMG_CFG_ERR_RAW_SHIFT              11 /* wb_tmg_cfg_err_raw, W1S, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_FORCE_WB_SCL_MEM_ERR_RAW_SHIFT              12 /* wb_scl_mem_err_raw, W1S, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_FORCE_WB_SLICE_HEADER_ERR_RAW_SHIFT         13 /* wb_slice_header_err_raw, W1S, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_FORCE_WB_WB_IN_PNUM_ERR_RAW_SHIFT           14 /* wb_wb_in_pnum_err_raw, W1S, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_FORCE_WB_DCT_OUT_PNUM_ERR_RAW_SHIFT         15 /* wb_dct_out_pnum_err_raw, W1S, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK                    0x00b8
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_ROT_FBC16X16_ERR_MASK_SHIFT         0
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_ROT_FBC16X16_ERR_MASK_MASK          0x00000001 /* wb_rot_fbc16x16_err_mask, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_BASE_ADDR_16A_ERR_MASK_SHIFT        1
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_BASE_ADDR_16A_ERR_MASK_MASK         0x00000002 /* wb_base_addr_16a_err_mask, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_LTOPXY_ALIGN_ERR_MASK_SHIFT         2
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_LTOPXY_ALIGN_ERR_MASK_MASK          0x00000004 /* wb_ltopxy_align_err_mask, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_YUV_2ALIGN_ERR_MASK_SHIFT           3
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_YUV_2ALIGN_ERR_MASK_MASK            0x00000008 /* wb_yuv_2align_err_mask, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_OUTSIZE_SUB_GT_ORI_MASK_SHIFT       4
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_OUTSIZE_SUB_GT_ORI_MASK_MASK        0x00000010 /* wb_outsize_sub_gt_ori_mask, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_CVT_A_ERR_MASK_SHIFT                5
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_CVT_A_ERR_MASK_MASK                 0x00000020 /* wb_cvt_a_err_mask, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_S2T_MEM_ERR_MASK_SHIFT              6
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_S2T_MEM_ERR_MASK_MASK               0x00000040 /* wb_s2t_mem_err_mask, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_TMG_ONLINE_ERR_MASK_SHIFT           7
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_TMG_ONLINE_ERR_MASK_MASK            0x00000080 /* wb_tmg_online_err_mask, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_TMG_UNDERRUN_IRQ_MASK_SHIFT         8
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_TMG_UNDERRUN_IRQ_MASK_MASK          0x00000100 /* wb_tmg_underrun_irq_mask, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_TMG_START_TIMEOUT_IRQ_MASK_SHIFT    9
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_TMG_START_TIMEOUT_IRQ_MASK_MASK     0x00000200 /* wb_tmg_start_timeout_irq_mask, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_TMG_DONE_TIMEOUT_IRQ_MASK_SHIFT     10
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_TMG_DONE_TIMEOUT_IRQ_MASK_MASK      0x00000400 /* wb_tmg_done_timeout_irq_mask, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_TMG_CFG_ERR_MASK_SHIFT              11
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_TMG_CFG_ERR_MASK_MASK               0x00000800 /* wb_tmg_cfg_err_mask, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_SCL_MEM_ERR_MASK_SHIFT              12
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_SCL_MEM_ERR_MASK_MASK               0x00001000 /* wb_scl_mem_err_mask, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_SLICE_HEADER_ERR_MASK_SHIFT         13
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_SLICE_HEADER_ERR_MASK_MASK          0x00002000 /* wb_slice_header_err_mask, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_WB_IN_PNUM_ERR_MASK_SHIFT           14
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_WB_IN_PNUM_ERR_MASK_MASK            0x00004000 /* wb_wb_in_pnum_err_mask, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_DCT_OUT_PNUM_ERR_MASK_SHIFT         15
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_MASK_WB_DCT_OUT_PNUM_ERR_MASK_MASK          0x00008000 /* wb_dct_out_pnum_err_mask, RW, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS                  0x00bc
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_ROT_FBC16X16_ERR_STATUS_SHIFT     0
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_ROT_FBC16X16_ERR_STATUS_MASK      0x00000001 /* wb_rot_fbc16x16_err_status, RO, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_BASE_ADDR_16A_ERR_STATUS_SHIFT    1
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_BASE_ADDR_16A_ERR_STATUS_MASK     0x00000002 /* wb_base_addr_16a_err_status, RO, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_LTOPXY_ALIGN_ERR_STATUS_SHIFT     2
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_LTOPXY_ALIGN_ERR_STATUS_MASK      0x00000004 /* wb_ltopxy_align_err_status, RO, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_YUV_2ALIGN_ERR_STATUS_SHIFT       3
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_YUV_2ALIGN_ERR_STATUS_MASK        0x00000008 /* wb_yuv_2align_err_status, RO, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_OUTSIZE_SUB_GT_ORI_STATUS_SHIFT   4
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_OUTSIZE_SUB_GT_ORI_STATUS_MASK    0x00000010 /* wb_outsize_sub_gt_ori_status, RO, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_CVT_A_ERR_STATUS_SHIFT            5
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_CVT_A_ERR_STATUS_MASK             0x00000020 /* wb_cvt_a_err_status, RO, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_S2T_MEM_ERR_STATUS_SHIFT          6
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_S2T_MEM_ERR_STATUS_MASK           0x00000040 /* wb_s2t_mem_err_status, RO, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_TMG_ONLINE_ERR_STATUS_SHIFT       7
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_TMG_ONLINE_ERR_STATUS_MASK        0x00000080 /* wb_tmg_online_err_status, RO, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_TMG_UNDERRUN_IRQ_STATUS_SHIFT     8
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_TMG_UNDERRUN_IRQ_STATUS_MASK      0x00000100 /* wb_tmg_underrun_irq_status, RO, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_TMG_START_TIMEOUT_IRQ_STATUS_SHIFT 9
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_TMG_START_TIMEOUT_IRQ_STATUS_MASK  0x00000200 /* wb_tmg_start_timeout_irq_status, RO, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_TMG_DONE_TIMEOUT_IRQ_STATUS_SHIFT 10
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_TMG_DONE_TIMEOUT_IRQ_STATUS_MASK  0x00000400 /* wb_tmg_done_timeout_irq_status, RO, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_TMG_CFG_ERR_STATUS_SHIFT          11
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_TMG_CFG_ERR_STATUS_MASK           0x00000800 /* wb_tmg_cfg_err_status, RO, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_SCL_MEM_ERR_STATUS_SHIFT          12
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_SCL_MEM_ERR_STATUS_MASK           0x00001000 /* wb_scl_mem_err_status, RO, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_SLICE_HEADER_ERR_STATUS_SHIFT     13
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_SLICE_HEADER_ERR_STATUS_MASK      0x00002000 /* wb_slice_header_err_status, RO, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_WB_IN_PNUM_ERR_STATUS_SHIFT       14
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_WB_IN_PNUM_ERR_STATUS_MASK        0x00004000 /* wb_wb_in_pnum_err_status, RO, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_DCT_OUT_PNUM_ERR_STATUS_SHIFT     15
#define DPU_VEU_WB_CORE_WB_DBG_INT_INT_STATUS_WB_DCT_OUT_PNUM_ERR_STATUS_MASK      0x00008000 /* wb_dct_out_pnum_err_status, RO, 1 bit */
#define DPU_VEU_WB_CORE_WB_DBG_BUS0                            0x00f0
#define DPU_VEU_WB_CORE_WB_DBG_BUS1                            0x00f4
#define DPU_VEU_WB_CORE_WB_DBG_BUS2                            0x00f8
#define DPU_VEU_WB_CORE_WB_DBG_BUS3                            0x00fc
#define DPU_VEU_WB_CORE_WB_DBG_BUS4                            0x0100



/**
  * @union       dpu_veu_wb_core_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, Write 1 clr all NS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_reg_default_ns_t;
/**
  * @union       dpu_veu_wb_core_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, Write 1 clr all AS/CS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_reg_default_se_t;
/**
  * @union       dpu_veu_wb_core_reload_en_ns_t
  * @address     0x000c
  * @brief       shadow enable reg,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en :  1; /* RW, reset: 0x0, force realod register,for debug */
        unsigned int vsync_update_en :  1; /* RW, reset: 0x1, reaload register once a frame */
        unsigned int shadow_read_en  :  1; /* RW, reset: 0x0, read shadow register sel */
        unsigned int reserved_0      : 29; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_reload_en_ns_t;
/**
  * @union       dpu_veu_wb_core_reload_en_se_t
  * @address     0x0010
  * @brief       shadow_enable_reg,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en_se :  1; /* RW, reset: 0x0, force realod as/cs register,for debug */
        unsigned int vsync_update_en_se :  1; /* RW, reset: 0x1, reaload as/cs register once a frame */
        unsigned int shadow_read_en_se  :  1; /* RW, reset: 0x0, read as/cs shadow register sel */
        unsigned int reserved_0         : 29; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_reload_en_se_t;
/**
  * @union       dpu_veu_wb_core_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, pulse.force reload ns register */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_force_pulse_t;
/**
  * @union       dpu_veu_wb_core_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, pulse.force reload cs/as register */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_force_pulse_se_t;
/**
  * @union       dpu_veu_wb_core_lbus_err_irq_int_raw_t
  * @address     0x0020
  * @brief       lbus_err 中断 RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1C, reset: 0x0, lbus_err 中断 raw, default 0 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_veu_wb_core_lbus_err_irq_int_force_t
  * @address     0x0024
  * @brief       lbus_err 中断 RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1S, reset: 0x0, lbus_err 中断 force, write 1 set, debug use */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_lbus_err_irq_int_force_t;
/**
  * @union       dpu_veu_wb_core_lbus_err_irq_int_mask_t
  * @address     0x0028
  * @brief       lbus_err 中断 RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_mask :  1; /* RW, reset: 0x1, lbus_err 中断 mask, default 1, int off */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_veu_wb_core_lbus_err_irq_int_status_t
  * @address     0x002c
  * @brief       lbus_err 中断 RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_status :  1; /* RO, reset: 0x0, lbus_err 中断 stauts default 0 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_lbus_err_irq_int_status_t;
/**
  * @union       dpu_veu_wb_core_lbus_err_int_addr_t
  * @address     0x0030
  * @brief       lbus_err 地址记录
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, lbus_err 地址记录 */
    } reg;
} dpu_veu_wb_core_lbus_err_int_addr_t;
/**
  * @union       dpu_veu_wb_core_wb_mode_ctrl_t
  * @address     0x0040
  * @brief       wb basic mode ctrl
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_wdma_fbc_en :  1; /* RW, reset: 0x0, wb输出类型\n1:fbc 0:raw */
        unsigned int reserved_0     :  7; /* NA, Reserved */
        unsigned int wb_out_format  :  5; /* RW, reset: 0x00, RAW回写支持格式：\n0:ARGB2101010; 10:RGBX8888;20:XBGR1555;\n1:ABGR2101010; 11:BGRX8888;21:XRGB1555;\n2:RGBA1010102; 12:RGB888;  22:RGB565;\n3:BGRA1010102; 13:BGR888;  23:BGR565;\n4:ARGB8888;    14:RGBA5551;24:YUV420_P2_8(UVUV);\n5:ABGR8888;    15:BGRA5551;   V is low addr\n6:RGBA8888;    16:ABGR1555;25:YUV420_P2_8(VUVU);\n7:BGRA8888;    17:ARGB1555;   U is low addr\n8:XRGB8888;    18:RGBX5551;26:YUV420_P2_10(UVUV);\n9:XBGR8888;    19:BGRX5551;27:YUV420_P2_10(VUVU);\nFBC回写支持格式：\n1:ABGR2101010;  25:YUV420_P2_8(VUVU);\n5:ABGR8888;     24：YUV420_p2_8(UVUV);\n13:BGR888;         27:YUV420_P2_10(VUVU);\n23:BGR565; */
        unsigned int wb_rot_mode    :  2; /* RW, reset: 0x0, 0: 0-degree ;\n1: 90-degree; \n2:180-degree; \n3:270-degree; */
        unsigned int reserved_1     :  1; /* NA, Reserved */
        unsigned int wb_flip_mode   :  2; /* RW, reset: 0x0, 0:no-flip\n1:h-flip\n2:v-flip\n3:hv-flip */
        unsigned int reserved_2     : 14; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_wb_mode_ctrl_t;
/**
  * @union       dpu_veu_wb_core_wb_out_ori_pic_size_t
  * @address     0x0044
  * @brief       ori picture size
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_out_ori_width  : 16; /* RW, reset: 0x0000, wb输出原始图像的宽度 */
        unsigned int wb_out_ori_height : 16; /* RW, reset: 0x0000, wb输出原始图像的高度 */
    } reg;
} dpu_veu_wb_core_wb_out_ori_pic_size_t;
/**
  * @union       dpu_veu_wb_core_wb_out_subframe_cord_t
  * @address     0x0048
  * @brief       subframe coordinate
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_out_subframe_ltopx : 16; /* RW, reset: 0x0000, wb输出子图像左上角的点相对于原始图像的x坐标\n90/270旋转时候需16对齐，\n其他旋转时\n--RAW输出无约束\n--FBC输出则需要tile hsize对齐。 */
        unsigned int wb_out_subframe_ltopy : 16; /* RW, reset: 0x0000, wb输出子图像左上角的点相对于原始图像的y坐标\n90/270旋转时候需16对齐，\n其他旋转时\n--RAW输出无约束\n--FBC输出则需要tile vsize对齐。 */
    } reg;
} dpu_veu_wb_core_wb_out_subframe_cord_t;
/**
  * @union       dpu_veu_wb_core_wb_out_subframe_size_t
  * @address     0x004c
  * @brief       subframe picture size
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_out_subframe_width  : 16; /* RW, reset: 0x0000, wb输出子图像的宽度(当前wb输出的图像就是该子图像) */
        unsigned int wb_out_subframe_height : 16; /* RW, reset: 0x0000, wb输出子图像的高度 */
    } reg;
} dpu_veu_wb_core_wb_out_subframe_size_t;
/**
  * @union       dpu_veu_wb_core_wb_wdma_base_addr0_low_t
  * @address     0x0050
  * @brief       wb base addr0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_wdma_base_addr0_low : 32; /* RW, reset: 0x00000000, wb输出原始图像的在ddr的地址LSB\nRAW:RGB仅使用addr0；yuv420输出时，addr0为Y平面地址，addr1为UV平面地址\nFBC:addr0为header地址,addr1为payload地址 */
    } reg;
} dpu_veu_wb_core_wb_wdma_base_addr0_low_t;
/**
  * @union       dpu_veu_wb_core_wb_wdma_base_addr0_high_t
  * @address     0x0054
  * @brief       wb base addr0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_wdma_base_addr0_high : 12; /* RW, reset: 0x000, wb输出原始图像的在ddr的地址MSB\n(所有地址硬件default低36b有效） */
        unsigned int reserved_0              : 20; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_wb_wdma_base_addr0_high_t;
/**
  * @union       dpu_veu_wb_core_wb_wdma_base_addr1_low_t
  * @address     0x0058
  * @brief       wb base addr1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_wdma_base_addr1_low : 32; /* RW, reset: 0x00000000, wb输出原始图像的在ddr的地址lSB\nRAW:RGB仅使用addr0；yuv420输出时，addr0为Y平面地址，addr1为UV平面地址\nFBC:addr0为header地址,addr1为payload地址 */
    } reg;
} dpu_veu_wb_core_wb_wdma_base_addr1_low_t;
/**
  * @union       dpu_veu_wb_core_wb_wdma_base_addr1_high_t
  * @address     0x005c
  * @brief       wb base addr1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_wdma_base_addr1_high : 12; /* RW, reset: 0x000, wb输出原始图像的在ddr的地址MSB */
        unsigned int reserved_0              : 20; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_wb_wdma_base_addr1_high_t;
/**
  * @union       dpu_veu_wb_core_wb_wdma_stride_t
  * @address     0x0060
  * @brief       wb raw stride
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_wdma_stride : 16; /* RW, reset: 0x0000, raw输出时候，表示一行数据在ddr里存放占用的地址空间(单位byte)\nfbc输出时候，该寄存器不使用 */
        unsigned int reserved_0     : 16; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_wb_wdma_stride_t;
/**
  * @union       dpu_veu_wb_core_wb_axi_feature_t
  * @address     0x0064
  * @brief       wb bus feature
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_wdma_outstanding_num     :  5; /* RW, reset: 0x1f, wb wdma输出的outstanding num=this field +1\nset 0-31表示1-32 */
        unsigned int reserved_0                  :  3; /* NA, Reserved */
        unsigned int wb_wdma_burst_len           :  5; /* RW, reset: 0x0f, wb wdma输出的最大len=(this field +1)*16B(byte) */
        unsigned int wb_wdma_boundary_en         :  1; /* RW, reset: 0x1, 1:boundary有效;0:boundary无效; */
        unsigned int wb_wdma_burst_boundary      :  1; /* RW, reset: 0x0, axi write burst切分cmd的地址边界\n0:128B 1:256B */
        unsigned int wb_afbc_pld_32byte_align_en :  1; /* RW, reset: 0x0, 1：afbc pld axi请求按照32byte align ; 0：afbc_pld axi请求按照原始长度发送 */
        unsigned int reserved_1                  : 16; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_wb_axi_feature_t;
/**
  * @union       dpu_veu_wb_core_wb_axi_side_signal_t
  * @address     0x0068
  * @brief       wb axi side signal and tpc ctrl
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_wdma_qos    :  4; /* RW, reset: 0x0, wdma使用的qos（与axi协议一致） */
        unsigned int wb_wdma_region :  4; /* RW, reset: 0x0, wdma使用的region（与axi协议一致） */
        unsigned int wb_wdma_cache  :  4; /* RW, reset: 0x0, wdma使用的cache（与axi协议一致） */
        unsigned int reserved_0     : 20; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_wb_axi_side_signal_t;
/**
  * @union       dpu_veu_wb_core_wb_axi_secu_t
  * @address     0x006c
  * @brief       DRM nsaid and secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_axi_secu :  1; /* RW, reset: 0x0, wb wdma时axi总线上的传输是security模式 */
        unsigned int reserved_0  : 31; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_wb_axi_secu_t;
/**
  * @union       dpu_veu_wb_core_wb_axi_nsaid_sel_t
  * @address     0x0070
  * @brief       DRM nsaid sel
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_wdma_nsaid_sel :  1; /* RW, reset: 0x0, NSAID 安全建全值选择，硬件内部赋值固定值\n[0] 为0，硬件选择固定的非安全值\n      为1，硬件选择固定的安全值(此值由SOC规划，硬件实现，软件不关系配置为多少)\n[15:1] rsvd 禁止配置，保持默认值0 */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_wb_axi_nsaid_sel_t;
/**
  * @union       dpu_veu_wb_core_wb_afbc_mode_t
  * @address     0x0074
  * @brief       afbc mode
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int fbc_copy_mode_en     :  1; /* RW, reset: 0x0, fbc 编码 copy模式使能 */
        unsigned int fbc_default_color_en :  1; /* RW, reset: 0x0, fbc 编码 default color模式使能 */
        unsigned int fbc_yuv_transform_en :  1; /* RW, reset: 0x0, fbc 编码transform模式使能 */
        unsigned int fbc_tile_hd_mode_en  :  1; /* RW, reset: 0x0, fbc 编码tile header模式使能 */
        unsigned int fbc_tile_wide        :  1; /* RW, reset: 0x0, fbc 编码方式\n0:16x16 1:32x8 */
        unsigned int fbc_tile_split_en    :  1; /* RW, reset: 0x0, fbc 实际编码的tile大小\n{fbc_tile_width,fbc_tile_split_en}\n0:16x16;\n1:16x8;\n2:32x8;\n3:32x4; */
        unsigned int reserved_0           : 26; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_wb_afbc_mode_t;
/**
  * @union       dpu_veu_wb_core_wb_dbg_int_int_raw_t
  * @address     0x00b0
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0xb0:wb_int_raw,W1C，复位值为0 0xb4:wb_int_force,W1P，复位值为0 0xb8:wb_int_mask,RW，复位值为1 0xbc:wb_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_rot_fbc16x16_err_raw      :  1; /* W1C, reset: 0x0, bit[0] wb0_rot&fbc&~16x16 raw, default 0 */
        unsigned int wb_base_addr_16a_err_raw     :  1; /* W1C, reset: 0x0, bit[1] fbc mode wb0_base addr not 16align raw, default 0 */
        unsigned int wb_ltopxy_align_err_raw      :  1; /* W1C, reset: 0x0, bit[2] wb0_subframe_ltopx/y align\n------fbc subframe_ltopx/y not tile align\n------rot 90/270 not 16 align raw, default 0 */
        unsigned int wb_yuv_2align_err_raw        :  1; /* W1C, reset: 0x0, bit[3] wb0_crop width 2alogn when YUV raw, default 0 */
        unsigned int wb_outsize_sub_gt_ori_raw    :  1; /* W1C, reset: 0x0, bit[4] wb0_over max frame width/height raw, default 0 */
        unsigned int wb_cvt_a_err_raw             :  1; /* W1C, reset: 0x0, bit[5] wb0_cvt_alpha_err raw, default 0 */
        unsigned int wb_s2t_mem_err_raw           :  1; /* W1C, reset: 0x0, bit[6] wb0_s2t_mem_err raw, default 0 */
        unsigned int wb_tmg_online_err_raw        :  1; /* W1C, reset: 0x0, bit[7] wb0_tmg &offline veu上面不使用 raw, default 0 */
        unsigned int wb_tmg_underrun_irq_raw      :  1; /* W1C, reset: 0x0, bit[8] wb0_tmg_underrun_irq veu上面不使用 raw, default 0 */
        unsigned int wb_tmg_start_timeout_irq_raw :  1; /* W1C, reset: 0x0, bit[9] wb0_tmg_start_timeout_irq veu上面不使用 raw, default 0 */
        unsigned int wb_tmg_done_timeout_irq_raw  :  1; /* W1C, reset: 0x0, bit[10]wb0_tmg_done_timeout_irq veu上面不使用 raw, default 0 */
        unsigned int wb_tmg_cfg_err_raw           :  1; /* W1C, reset: 0x0, bit[11]wb0_tmg_cfg_err veu上面不使用 raw, default 0 */
        unsigned int wb_scl_mem_err_raw           :  1; /* W1C, reset: 0x0, bit[12]wb0_scl_mem_err\n------$ceil(wb0_scl_out_width/4)+ $ceil(wb1_scl_out_width/4)>4096/4 raw, default 0 */
        unsigned int wb_slice_header_err_raw      :  1; /* W1C, reset: 0x0, bit[13]wb0_slice_header_err veu上面不使用 raw, default 0 */
        unsigned int wb_wb_in_pnum_err_raw        :  1; /* W1C, reset: 0x0, bit[14]wb0_in_pnum_err raw, default 0 */
        unsigned int wb_dct_out_pnum_err_raw      :  1; /* W1C, reset: 0x0, bit[15]wb0 dat cvt out pnum err raw, default 0 */
        unsigned int reserved_0                   : 16; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_wb_dbg_int_int_raw_t;
/**
  * @union       dpu_veu_wb_core_wb_dbg_int_int_force_t
  * @address     0x00b4
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0xb0:wb_int_raw,W1C，复位值为0 0xb4:wb_int_force,W1P，复位值为0 0xb8:wb_int_mask,RW，复位值为1 0xbc:wb_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_rot_fbc16x16_err_raw      :  1; /* W1S, reset: 0x0, bit[0] wb0_rot&fbc&~16x16 force, write 1 set, debug use */
        unsigned int wb_base_addr_16a_err_raw     :  1; /* W1S, reset: 0x0, bit[1] fbc mode wb0_base addr not 16align force, write 1 set, debug use */
        unsigned int wb_ltopxy_align_err_raw      :  1; /* W1S, reset: 0x0, bit[2] wb0_subframe_ltopx/y align\n------fbc subframe_ltopx/y not tile align\n------rot 90/270 not 16 align force, write 1 set, debug use */
        unsigned int wb_yuv_2align_err_raw        :  1; /* W1S, reset: 0x0, bit[3] wb0_crop width 2alogn when YUV force, write 1 set, debug use */
        unsigned int wb_outsize_sub_gt_ori_raw    :  1; /* W1S, reset: 0x0, bit[4] wb0_over max frame width/height force, write 1 set, debug use */
        unsigned int wb_cvt_a_err_raw             :  1; /* W1S, reset: 0x0, bit[5] wb0_cvt_alpha_err force, write 1 set, debug use */
        unsigned int wb_s2t_mem_err_raw           :  1; /* W1S, reset: 0x0, bit[6] wb0_s2t_mem_err force, write 1 set, debug use */
        unsigned int wb_tmg_online_err_raw        :  1; /* W1S, reset: 0x0, bit[7] wb0_tmg &offline veu上面不使用 force, write 1 set, debug use */
        unsigned int wb_tmg_underrun_irq_raw      :  1; /* W1S, reset: 0x0, bit[8] wb0_tmg_underrun_irq veu上面不使用 force, write 1 set, debug use */
        unsigned int wb_tmg_start_timeout_irq_raw :  1; /* W1S, reset: 0x0, bit[9] wb0_tmg_start_timeout_irq veu上面不使用 force, write 1 set, debug use */
        unsigned int wb_tmg_done_timeout_irq_raw  :  1; /* W1S, reset: 0x0, bit[10]wb0_tmg_done_timeout_irq veu上面不使用 force, write 1 set, debug use */
        unsigned int wb_tmg_cfg_err_raw           :  1; /* W1S, reset: 0x0, bit[11]wb0_tmg_cfg_err veu上面不使用 force, write 1 set, debug use */
        unsigned int wb_scl_mem_err_raw           :  1; /* W1S, reset: 0x0, bit[12]wb0_scl_mem_err\n------$ceil(wb0_scl_out_width/4)+ $ceil(wb1_scl_out_width/4)>4096/4 force, write 1 set, debug use */
        unsigned int wb_slice_header_err_raw      :  1; /* W1S, reset: 0x0, bit[13]wb0_slice_header_err veu上面不使用 force, write 1 set, debug use */
        unsigned int wb_wb_in_pnum_err_raw        :  1; /* W1S, reset: 0x0, bit[14]wb0_in_pnum_err force, write 1 set, debug use */
        unsigned int wb_dct_out_pnum_err_raw      :  1; /* W1S, reset: 0x0, bit[15]wb0 dat cvt out pnum err force, write 1 set, debug use */
        unsigned int reserved_0                   : 16; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_wb_dbg_int_int_force_t;
/**
  * @union       dpu_veu_wb_core_wb_dbg_int_int_mask_t
  * @address     0x00b8
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0xb0:wb_int_raw,W1C，复位值为0 0xb4:wb_int_force,W1P，复位值为0 0xb8:wb_int_mask,RW，复位值为1 0xbc:wb_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_rot_fbc16x16_err_mask      :  1; /* RW, reset: 0x1, bit[0] wb0_rot&fbc&~16x16 mask, default 1, int off */
        unsigned int wb_base_addr_16a_err_mask     :  1; /* RW, reset: 0x1, bit[1] fbc mode wb0_base addr not 16align mask, default 1, int off */
        unsigned int wb_ltopxy_align_err_mask      :  1; /* RW, reset: 0x1, bit[2] wb0_subframe_ltopx/y align\n------fbc subframe_ltopx/y not tile align\n------rot 90/270 not 16 align mask, default 1, int off */
        unsigned int wb_yuv_2align_err_mask        :  1; /* RW, reset: 0x1, bit[3] wb0_crop width 2alogn when YUV mask, default 1, int off */
        unsigned int wb_outsize_sub_gt_ori_mask    :  1; /* RW, reset: 0x1, bit[4] wb0_over max frame width/height mask, default 1, int off */
        unsigned int wb_cvt_a_err_mask             :  1; /* RW, reset: 0x1, bit[5] wb0_cvt_alpha_err mask, default 1, int off */
        unsigned int wb_s2t_mem_err_mask           :  1; /* RW, reset: 0x1, bit[6] wb0_s2t_mem_err mask, default 1, int off */
        unsigned int wb_tmg_online_err_mask        :  1; /* RW, reset: 0x1, bit[7] wb0_tmg &offline veu上面不使用 mask, default 1, int off */
        unsigned int wb_tmg_underrun_irq_mask      :  1; /* RW, reset: 0x1, bit[8] wb0_tmg_underrun_irq veu上面不使用 mask, default 1, int off */
        unsigned int wb_tmg_start_timeout_irq_mask :  1; /* RW, reset: 0x1, bit[9] wb0_tmg_start_timeout_irq veu上面不使用 mask, default 1, int off */
        unsigned int wb_tmg_done_timeout_irq_mask  :  1; /* RW, reset: 0x1, bit[10]wb0_tmg_done_timeout_irq veu上面不使用 mask, default 1, int off */
        unsigned int wb_tmg_cfg_err_mask           :  1; /* RW, reset: 0x1, bit[11]wb0_tmg_cfg_err veu上面不使用 mask, default 1, int off */
        unsigned int wb_scl_mem_err_mask           :  1; /* RW, reset: 0x1, bit[12]wb0_scl_mem_err\n------$ceil(wb0_scl_out_width/4)+ $ceil(wb1_scl_out_width/4)>4096/4 mask, default 1, int off */
        unsigned int wb_slice_header_err_mask      :  1; /* RW, reset: 0x1, bit[13]wb0_slice_header_err veu上面不使用 mask, default 1, int off */
        unsigned int wb_wb_in_pnum_err_mask        :  1; /* RW, reset: 0x1, bit[14]wb0_in_pnum_err mask, default 1, int off */
        unsigned int wb_dct_out_pnum_err_mask      :  1; /* RW, reset: 0x1, bit[15]wb0 dat cvt out pnum err mask, default 1, int off */
        unsigned int reserved_0                    : 16; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_wb_dbg_int_int_mask_t;
/**
  * @union       dpu_veu_wb_core_wb_dbg_int_int_status_t
  * @address     0x00bc
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0xb0:wb_int_raw,W1C，复位值为0 0xb4:wb_int_force,W1P，复位值为0 0xb8:wb_int_mask,RW，复位值为1 0xbc:wb_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_rot_fbc16x16_err_status      :  1; /* RO, reset: 0x0, bit[0] wb0_rot&fbc&~16x16 stauts default 0 */
        unsigned int wb_base_addr_16a_err_status     :  1; /* RO, reset: 0x0, bit[1] fbc mode wb0_base addr not 16align stauts default 0 */
        unsigned int wb_ltopxy_align_err_status      :  1; /* RO, reset: 0x0, bit[2] wb0_subframe_ltopx/y align\n------fbc subframe_ltopx/y not tile align\n------rot 90/270 not 16 align stauts default 0 */
        unsigned int wb_yuv_2align_err_status        :  1; /* RO, reset: 0x0, bit[3] wb0_crop width 2alogn when YUV stauts default 0 */
        unsigned int wb_outsize_sub_gt_ori_status    :  1; /* RO, reset: 0x0, bit[4] wb0_over max frame width/height stauts default 0 */
        unsigned int wb_cvt_a_err_status             :  1; /* RO, reset: 0x0, bit[5] wb0_cvt_alpha_err stauts default 0 */
        unsigned int wb_s2t_mem_err_status           :  1; /* RO, reset: 0x0, bit[6] wb0_s2t_mem_err stauts default 0 */
        unsigned int wb_tmg_online_err_status        :  1; /* RO, reset: 0x0, bit[7] wb0_tmg &offline veu上面不使用 stauts default 0 */
        unsigned int wb_tmg_underrun_irq_status      :  1; /* RO, reset: 0x0, bit[8] wb0_tmg_underrun_irq veu上面不使用 stauts default 0 */
        unsigned int wb_tmg_start_timeout_irq_status :  1; /* RO, reset: 0x0, bit[9] wb0_tmg_start_timeout_irq veu上面不使用 stauts default 0 */
        unsigned int wb_tmg_done_timeout_irq_status  :  1; /* RO, reset: 0x0, bit[10]wb0_tmg_done_timeout_irq veu上面不使用 stauts default 0 */
        unsigned int wb_tmg_cfg_err_status           :  1; /* RO, reset: 0x0, bit[11]wb0_tmg_cfg_err veu上面不使用 stauts default 0 */
        unsigned int wb_scl_mem_err_status           :  1; /* RO, reset: 0x0, bit[12]wb0_scl_mem_err\n------$ceil(wb0_scl_out_width/4)+ $ceil(wb1_scl_out_width/4)>4096/4 stauts default 0 */
        unsigned int wb_slice_header_err_status      :  1; /* RO, reset: 0x0, bit[13]wb0_slice_header_err veu上面不使用 stauts default 0 */
        unsigned int wb_wb_in_pnum_err_status        :  1; /* RO, reset: 0x0, bit[14]wb0_in_pnum_err stauts default 0 */
        unsigned int wb_dct_out_pnum_err_status      :  1; /* RO, reset: 0x0, bit[15]wb0 dat cvt out pnum err stauts default 0 */
        unsigned int reserved_0                      : 16; /* NA, reserved */
    } reg;
} dpu_veu_wb_core_wb_dbg_int_int_status_t;
/**
  * @union       dpu_veu_wb_core_wb_dbg_bus0_t
  * @address     0x00f0
  * @brief       wb debug0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dbg_bus0 : 32; /* RO, reset: 0x00000000, bit[31:16] wb_in_row_cnt\nbit[15:0]  wb_in_col_cnt */
    } reg;
} dpu_veu_wb_core_wb_dbg_bus0_t;
/**
  * @union       dpu_veu_wb_core_wb_dbg_bus1_t
  * @address     0x00f4
  * @brief       wb debug1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dbg_bus1 : 32; /* RO, reset: 0x00000000, rsvt */
    } reg;
} dpu_veu_wb_core_wb_dbg_bus1_t;
/**
  * @union       dpu_veu_wb_core_wb_dbg_bus2_t
  * @address     0x00f8
  * @brief       wb debug2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dbg_bus2 : 32; /* RO, reset: 0x0a180000, bit[15]rsvd   bit[31]wdma_clr_ack_aclk\nbit[14]rsvd   bit[30]wdma_clr_req_aclk\nbit[13]rsvd   bit[29]post pack_out_rdy,  \nbit[12]rsvd   bit[28]post pack_out_vld,  \nbit[11]rsvd   bit[27]rt_out_rdy,    \nbit[10]rsvd   bit[26]rt_out_vld,    \nbit[9] rsvd   bit[25]s2t_out_rdy,   \nbit[8] rsvd   bit[24]s2t_out_vld,   \nbit[7] rsvd   bit[23]rsvd,   \nbit[6] rsvd   bit[22]rsvd,   \nbit[5] rsvd   bit[21]ltcy_buf_out_rdy\nbit[4] rsvd   bit[20]ltcy_buf_out_vld\nbit[3] rsvd   bit[19]prepack_out_rdy,\nbit[2] rsvd   bit[18]prepack_out_vld,\nbit[1] in_rdy bit[17]rsvd\nbit[0] in_vld bit[16]rsvd 软件不关注 */
    } reg;
} dpu_veu_wb_core_wb_dbg_bus2_t;
/**
  * @union       dpu_veu_wb_core_wb_dbg_bus3_t
  * @address     0x00fc
  * @brief       wb debug3
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dbg_bus3 : 32; /* RO, reset: 0x00000020, bit[15]    raw_y_dma_buf_in_vld,    bit[31:26] raw_burst_kickoff_cnt[5:0]\nbit[14]    raw_y_dma_buf_out_rdy,   bit[25]    wait_raw_wdma_eof,  \nbit[13]    raw_y_dma_buf_out_vld,   bit[24]    pack_wdma_is_uv,   \nbit[12]    raw_y_sft_infor_vld,     bit[23]    pack_wdma_rdy,   \nbit[11]    fbc_mmu_tile_cmd_rdy,    bit[22]    pack_wdma_vld,   \nbit[10]    fbc_mmu_tile_cmd_vld,    bit[21]    raw_uv_dma_buf_in_rdy,      \nbit[9]     raw_mmu_tile_cmd_rdy,    bit[20]    raw_uv_dma_buf_in_vld,      \nbit[8]     raw_mmu_tile_cmd_vld,    bit[19]    raw_uv_dma_buf_out_rdy,     \nbit[7]     raw_mmu_scan_cmd_rdy,    bit[18]    raw_uv_dma_buf_out_vld,     \nbit[6]     raw_mmu_scan_cmd_vld,    bit[17]    raw_uv_sft_infor_vld,       \nbit[5]     wb_mmu_cmd_rdy,          bit[16]    raw_y_dma_buf_in_rdy,       \nbit[4]     wb_mmu_cmd_vld,         \nbit[3]     wb_wdma_awready,        \nbit[2]     wb_wdma_awvalid,        \nbit[1]     wb_wdma_wready,         \nbit[0]     wb_wdma_wvalid 软件不关注 */
    } reg;
} dpu_veu_wb_core_wb_dbg_bus3_t;
/**
  * @union       dpu_veu_wb_core_wb_dbg_bus4_t
  * @address     0x0100
  * @brief       wb debug4
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int wb_dbg_bus4 : 32; /* RO, reset: 0x00000000, otsd_id_busy */
    } reg;
} dpu_veu_wb_core_wb_dbg_bus4_t;

struct dpu_hw_veu_wb_core_common {
  dpu_veu_wb_core_reg_default_ns_t def_ns;
  dpu_veu_wb_core_reg_default_se_t def_se;
  dpu_veu_wb_core_reload_en_ns_t reload_en_ns;
  dpu_veu_wb_core_reload_en_se_t reload_en_se;
  dpu_veu_wb_core_force_pulse_t force_pulse;
  dpu_veu_wb_core_force_pulse_se_t force_pulse_se;
};

struct dpu_hw_veu_wb_core_func {
  dpu_veu_wb_core_wb_mode_ctrl_t mode_ctrl;
  dpu_veu_wb_core_wb_out_ori_pic_size_t out_ori_pic_size;
  dpu_veu_wb_core_wb_out_subframe_cord_t out_subframe_cord;
  dpu_veu_wb_core_wb_out_subframe_size_t out_subframe_size;
  dpu_veu_wb_core_wb_wdma_base_addr0_low_t wdma_base_addr0_low;
  dpu_veu_wb_core_wb_wdma_base_addr0_high_t wdma_base_addr0_high;
  dpu_veu_wb_core_wb_wdma_base_addr1_low_t wdma_base_addr1_low;
  dpu_veu_wb_core_wb_wdma_base_addr1_high_t wdma_base_addr1_high;
  dpu_veu_wb_core_wb_wdma_stride_t wdma_stride;
  dpu_veu_wb_core_wb_axi_feature_t axi_feature;
  dpu_veu_wb_core_wb_axi_side_signal_t axi_side_signal;
  dpu_veu_wb_core_wb_axi_secu_t axi_secu;
  dpu_veu_wb_core_wb_axi_nsaid_sel_t axi_nsaid_sel;
  dpu_veu_wb_core_wb_afbc_mode_t afbc_mode;
};

struct dpu_hw_veu_wb_core_interrupt {
  dpu_veu_wb_core_wb_dbg_int_int_raw_t int_raw;
  dpu_veu_wb_core_wb_dbg_int_int_force_t int_force;
  dpu_veu_wb_core_wb_dbg_int_int_mask_t int_mask;
  dpu_veu_wb_core_wb_dbg_int_int_status_t int_status;
};

struct dpu_hw_veu_wb_core_dbg {
  dpu_veu_wb_core_wb_dbg_bus0_t dbg_bus0;
  dpu_veu_wb_core_wb_dbg_bus1_t dbg_bus1;
  dpu_veu_wb_core_wb_dbg_bus2_t dbg_bus2;
  dpu_veu_wb_core_wb_dbg_bus3_t dbg_bus3;
  dpu_veu_wb_core_wb_dbg_bus4_t dbg_bus4;
};

struct dpu_hw_veu_wb_core_config {
  struct dpu_hw_veu_wb_core_common common;
  struct dpu_hw_veu_wb_core_func func;

  struct dpu_hw_veu_wb_core_interrupt interrupt;
  struct dpu_hw_veu_wb_core_dbg debug;
};
#endif /* __DPU_VEU_WB_CORE_REGIF_H__ */
