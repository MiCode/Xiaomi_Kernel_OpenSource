/*
 * Copyright (C) 2025~2026, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_rdma_path
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 1024Byte
 * GenerateDate : 2025-02-18 19:18:26
 * author/date  : 2024.6.20/douyang
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_RDMA_PATH_REGIF_H__
#define __DPU_RDMA_PATH_REGIF_H__

#define DPU_RDMA_PATH_REG_DEFAULT_NS                       0x0000
#define DPU_RDMA_PATH_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT                      0 /* reg_default_ns, W1P, 1 bit */
#define DPU_RDMA_PATH_REG_DEFAULT_SE                       0x0004
#define DPU_RDMA_PATH_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT                      0 /* reg_default_se, W1P, 1 bit */
#define DPU_RDMA_PATH_RELOAD_EN_NS                         0x000c
#define DPU_RDMA_PATH_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT                       0
#define DPU_RDMA_PATH_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK                        0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_RDMA_PATH_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT                       1
#define DPU_RDMA_PATH_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK                        0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_RDMA_PATH_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT                        2
#define DPU_RDMA_PATH_RELOAD_EN_NS_SHADOW_READ_EN_MASK                         0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_RDMA_PATH_RELOAD_EN_SE                         0x0010
#define DPU_RDMA_PATH_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT                    0
#define DPU_RDMA_PATH_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK                     0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_RDMA_PATH_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT                    1
#define DPU_RDMA_PATH_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK                     0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_RDMA_PATH_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT                     2
#define DPU_RDMA_PATH_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK                      0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_RDMA_PATH_FORCE_PULSE                          0x0014
#define DPU_RDMA_PATH_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT                     0 /* force_update_pulse, W1P, 1 bit */
#define DPU_RDMA_PATH_FORCE_PULSE_SE                       0x0018
#define DPU_RDMA_PATH_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT               0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_RDMA_PATH_SECU_EN                              0x001c
#define DPU_RDMA_PATH_SECU_EN_SECU_EN_SHIFT                                    0
#define DPU_RDMA_PATH_SECU_EN_SECU_EN_MASK                                     0x00000001 /* secu_en, RW, 1 bit */
#define DPU_RDMA_PATH_LBUS_ERR_IRQ_INT_RAW                 0x0020
#define DPU_RDMA_PATH_LBUS_ERR_IRQ_INT_RAW_LBUS_ERR_INT_RAW_SHIFT              0 /* lbus_err_int_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_LBUS_ERR_IRQ_INT_FORCE               0x0024
#define DPU_RDMA_PATH_LBUS_ERR_IRQ_INT_FORCE_LBUS_ERR_INT_RAW_SHIFT            0 /* lbus_err_int_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_LBUS_ERR_IRQ_INT_MASK                0x0028
#define DPU_RDMA_PATH_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_SHIFT            0
#define DPU_RDMA_PATH_LBUS_ERR_IRQ_INT_MASK_LBUS_ERR_INT_MASK_MASK             0x00000001 /* lbus_err_int_mask, RW, 1 bit */
#define DPU_RDMA_PATH_LBUS_ERR_IRQ_INT_STATUS              0x002c
#define DPU_RDMA_PATH_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_SHIFT        0
#define DPU_RDMA_PATH_LBUS_ERR_IRQ_INT_STATUS_LBUS_ERR_INT_STATUS_MASK         0x00000001 /* lbus_err_int_status, RO, 1 bit */
#define DPU_RDMA_PATH_LBUS_ERR_INT_ADDR                    0x0030
#define DPU_RDMA_PATH_FRM_CFG                              0x0040
#define DPU_RDMA_PATH_FRM_CFG_IS_OFFLINE_SHIFT                                 0
#define DPU_RDMA_PATH_FRM_CFG_IS_OFFLINE_MASK                                  0x00000001 /* is_offline, RW, 1 bit */
#define DPU_RDMA_PATH_FRM_CFG_IS_OFFLINE_WB0_SHIFT                             1
#define DPU_RDMA_PATH_FRM_CFG_IS_OFFLINE_WB0_MASK                              0x00000002 /* is_offline_wb0, RW, 1 bit */
#define DPU_RDMA_PATH_FRM_CFG_LAYER_CMPSR_ID_SHIFT                             2
#define DPU_RDMA_PATH_FRM_CFG_LAYER_CMPSR_ID_MASK                              0x0000001c /* layer_cmpsr_id, RW, 3 bit */
#define DPU_RDMA_PATH_FRM_CFG_AXI_PORT_SEL_SHIFT                               5
#define DPU_RDMA_PATH_FRM_CFG_AXI_PORT_SEL_MASK                                0x00000060 /* axi_port_sel, RW, 2 bit */
#define DPU_RDMA_PATH_STATIC_CFG                           0x0048
#define DPU_RDMA_PATH_STATIC_CFG_AXI_RCACHE_SHIFT                              0
#define DPU_RDMA_PATH_STATIC_CFG_AXI_RCACHE_MASK                               0x0000000f /* axi_rcache, RW, 4 bit */
#define DPU_RDMA_PATH_STATIC_CFG_AXI_RREGION_SHIFT                             4
#define DPU_RDMA_PATH_STATIC_CFG_AXI_RREGION_MASK                              0x000000f0 /* axi_rregion, RW, 4 bit */
#define DPU_RDMA_PATH_STATIC_CFG_OUTSTANDING_NUM_SHIFT                         8
#define DPU_RDMA_PATH_STATIC_CFG_OUTSTANDING_NUM_MASK                          0x00003f00 /* outstanding_num, RW, 6 bit */
#define DPU_RDMA_PATH_STATIC_CFG_REQ_CONTI_NUM_SHIFT                           14
#define DPU_RDMA_PATH_STATIC_CFG_REQ_CONTI_NUM_MASK                            0x0000c000 /* req_conti_num, RW, 2 bit */
#define DPU_RDMA_PATH_STATIC_CFG_BURST_SPLIT_EN_SHIFT                          16
#define DPU_RDMA_PATH_STATIC_CFG_BURST_SPLIT_EN_MASK                           0x00010000 /* burst_split_en, RW, 1 bit */
#define DPU_RDMA_PATH_STATIC_CFG_BURST_SPLIT_UNIT_SHIFT                        17
#define DPU_RDMA_PATH_STATIC_CFG_BURST_SPLIT_UNIT_MASK                         0x00020000 /* burst_split_unit, RW, 1 bit */
#define DPU_RDMA_PATH_STATIC_CFG_RDMA_BURST_LEN_SHIFT                          18
#define DPU_RDMA_PATH_STATIC_CFG_RDMA_BURST_LEN_MASK                           0x00fc0000 /* rdma_burst_len, RW, 6 bit */
#define DPU_RDMA_PATH_STATIC_CFG_OFFL_PREFETCH_LINES_SHIFT                     24
#define DPU_RDMA_PATH_STATIC_CFG_OFFL_PREFETCH_LINES_MASK                      0xff000000 /* offl_prefetch_lines, RW, 8 bit */
#define DPU_RDMA_PATH_SLICE_CFG                            0x004c
#define DPU_RDMA_PATH_SLICE_CFG_SLICE_BREAK_ENA_SHIFT                          0
#define DPU_RDMA_PATH_SLICE_CFG_SLICE_BREAK_ENA_MASK                           0x00000001 /* slice_break_ena, RW, 1 bit */
#define DPU_RDMA_PATH_SLICE_CFG_SLICE_LINE_NUM_SHIFT                           16
#define DPU_RDMA_PATH_SLICE_CFG_SLICE_LINE_NUM_MASK                            0xffff0000 /* slice_line_num, RW, 16 bit */
#define DPU_RDMA_PATH_PIXLE_CFG                            0x0050
#define DPU_RDMA_PATH_PIXLE_CFG_PIXEL_FORMAT_SHIFT                             0
#define DPU_RDMA_PATH_PIXLE_CFG_PIXEL_FORMAT_MASK                              0x0000003f /* pixel_format, RW, 6 bit */
#define DPU_RDMA_PATH_PIXLE_CFG_UV_SWAP_SHIFT                                  6
#define DPU_RDMA_PATH_PIXLE_CFG_UV_SWAP_MASK                                   0x00000040 /* uv_swap, RW, 1 bit */
#define DPU_RDMA_PATH_PIXLE_CFG_IS_NARROW_YUV_SHIFT                            7
#define DPU_RDMA_PATH_PIXLE_CFG_IS_NARROW_YUV_MASK                             0x00000080 /* is_narrow_yuv, RW, 1 bit */
#define DPU_RDMA_PATH_FBC_CFG                              0x0054
#define DPU_RDMA_PATH_FBC_CFG_FBC_SPLIT_MODE_SHIFT                             0
#define DPU_RDMA_PATH_FBC_CFG_FBC_SPLIT_MODE_MASK                              0x00000001 /* fbc_split_mode, RW, 1 bit */
#define DPU_RDMA_PATH_FBC_CFG_FBC_YUV_TRANSFORM_SHIFT                          1
#define DPU_RDMA_PATH_FBC_CFG_FBC_YUV_TRANSFORM_MASK                           0x00000002 /* fbc_yuv_transform, RW, 1 bit */
#define DPU_RDMA_PATH_FBC_CFG_FBC_SB_LAYOUT_SHIFT                              2
#define DPU_RDMA_PATH_FBC_CFG_FBC_SB_LAYOUT_MASK                               0x00000004 /* fbc_sb_layout, RW, 1 bit */
#define DPU_RDMA_PATH_FBC_CFG_FBC_TILE_TYPE_SHIFT                              3
#define DPU_RDMA_PATH_FBC_CFG_FBC_TILE_TYPE_MASK                               0x00000008 /* fbc_tile_type, RW, 1 bit */
#define DPU_RDMA_PATH_FBC_CFG_AFBC_OHDR_ENABLE_SHIFT                           4
#define DPU_RDMA_PATH_FBC_CFG_AFBC_OHDR_ENABLE_MASK                            0x00000010 /* afbc_ohdr_enable, RW, 1 bit */
#define DPU_RDMA_PATH_LAYER_MODE                           0x0058
#define DPU_RDMA_PATH_LAYER_MODE_LAYER_MODE_SHIFT                              0
#define DPU_RDMA_PATH_LAYER_MODE_LAYER_MODE_MASK                               0x00000001 /* layer_mode, RW, 1 bit */
#define DPU_RDMA_PATH_OHDR_PXL                             0x005c
#define DPU_RDMA_PATH_L_ENA_CFG                            0x0070
#define DPU_RDMA_PATH_L_ENA_CFG_LEFT_EXT_ROI0_ENA_SHIFT                        0
#define DPU_RDMA_PATH_L_ENA_CFG_LEFT_EXT_ROI0_ENA_MASK                         0x00000001 /* left_ext_roi0_ena, RW, 1 bit */
#define DPU_RDMA_PATH_L_ENA_CFG_LEFT_EXT_ROI1_ENA_SHIFT                        1
#define DPU_RDMA_PATH_L_ENA_CFG_LEFT_EXT_ROI1_ENA_MASK                         0x00000002 /* left_ext_roi1_ena, RW, 1 bit */
#define DPU_RDMA_PATH_L_ENA_CFG_LEFT_ROT_MODE_SHIFT                            2
#define DPU_RDMA_PATH_L_ENA_CFG_LEFT_ROT_MODE_MASK                             0x0000000c /* left_rot_mode, RW, 2 bit */
#define DPU_RDMA_PATH_L_ENA_CFG_LEFT_FLIP_MODE_SHIFT                           4
#define DPU_RDMA_PATH_L_ENA_CFG_LEFT_FLIP_MODE_MASK                            0x00000030 /* left_flip_mode, RW, 2 bit */
#define DPU_RDMA_PATH_LCMPSR_Y_OFFSET                      0x0074
#define DPU_RDMA_PATH_LCMPSR_Y_OFFSET_LEFT_CMPSR_Y_OFFSET_SHIFT                0
#define DPU_RDMA_PATH_LCMPSR_Y_OFFSET_LEFT_CMPSR_Y_OFFSET_MASK                 0x0000ffff /* left_cmpsr_y_offset, RW, 16 bit */
#define DPU_RDMA_PATH_LROI0_X_CFG                          0x0078
#define DPU_RDMA_PATH_LROI0_X_CFG_LEFT_EXT_ROI0_START_X_SHIFT                  0
#define DPU_RDMA_PATH_LROI0_X_CFG_LEFT_EXT_ROI0_START_X_MASK                   0x0000ffff /* left_ext_roi0_start_x, RW, 16 bit */
#define DPU_RDMA_PATH_LROI0_X_CFG_LEFT_EXT_ROI0_END_X_SHIFT                    16
#define DPU_RDMA_PATH_LROI0_X_CFG_LEFT_EXT_ROI0_END_X_MASK                     0xffff0000 /* left_ext_roi0_end_x, RW, 16 bit */
#define DPU_RDMA_PATH_LROI0_Y_CFG                          0x007c
#define DPU_RDMA_PATH_LROI0_Y_CFG_LEFT_EXT_ROI0_START_Y_SHIFT                  0
#define DPU_RDMA_PATH_LROI0_Y_CFG_LEFT_EXT_ROI0_START_Y_MASK                   0x0000ffff /* left_ext_roi0_start_y, RW, 16 bit */
#define DPU_RDMA_PATH_LROI0_Y_CFG_LEFT_EXT_ROI0_END_Y_SHIFT                    16
#define DPU_RDMA_PATH_LROI0_Y_CFG_LEFT_EXT_ROI0_END_Y_MASK                     0xffff0000 /* left_ext_roi0_end_y, RW, 16 bit */
#define DPU_RDMA_PATH_LROI1_X_CFG                          0x0080
#define DPU_RDMA_PATH_LROI1_X_CFG_LEFT_EXT_ROI1_START_X_SHIFT                  0
#define DPU_RDMA_PATH_LROI1_X_CFG_LEFT_EXT_ROI1_START_X_MASK                   0x0000ffff /* left_ext_roi1_start_x, RW, 16 bit */
#define DPU_RDMA_PATH_LROI1_X_CFG_LEFT_EXT_ROI1_END_X_SHIFT                    16
#define DPU_RDMA_PATH_LROI1_X_CFG_LEFT_EXT_ROI1_END_X_MASK                     0xffff0000 /* left_ext_roi1_end_x, RW, 16 bit */
#define DPU_RDMA_PATH_LROI1_Y_CFG                          0x0084
#define DPU_RDMA_PATH_LROI1_Y_CFG_LEFT_EXT_ROI1_START_Y_SHIFT                  0
#define DPU_RDMA_PATH_LROI1_Y_CFG_LEFT_EXT_ROI1_START_Y_MASK                   0x0000ffff /* left_ext_roi1_start_y, RW, 16 bit */
#define DPU_RDMA_PATH_LROI1_Y_CFG_LEFT_EXT_ROI1_END_Y_SHIFT                    16
#define DPU_RDMA_PATH_LROI1_Y_CFG_LEFT_EXT_ROI1_END_Y_MASK                     0xffff0000 /* left_ext_roi1_end_y, RW, 16 bit */
#define DPU_RDMA_PATH_LBASE_ADR0_L                         0x0088
#define DPU_RDMA_PATH_LBASE_ADR0_H                         0x008c
#define DPU_RDMA_PATH_LBASE_ADR0_H_LEFT_BASE_ADDR0_HIGH_SHIFT                  0
#define DPU_RDMA_PATH_LBASE_ADR0_H_LEFT_BASE_ADDR0_HIGH_MASK                   0x00000fff /* left_base_addr0_high, RW, 12 bit */
#define DPU_RDMA_PATH_LBASE_ADR1_L                         0x0090
#define DPU_RDMA_PATH_LBASE_ADR1_H                         0x0094
#define DPU_RDMA_PATH_LBASE_ADR1_H_LEFT_BASE_ADDR1_HIGH_SHIFT                  0
#define DPU_RDMA_PATH_LBASE_ADR1_H_LEFT_BASE_ADDR1_HIGH_MASK                   0x00000fff /* left_base_addr1_high, RW, 12 bit */
#define DPU_RDMA_PATH_LBASE_ADR2_L                         0x0098
#define DPU_RDMA_PATH_LBASE_ADR2_H                         0x009c
#define DPU_RDMA_PATH_LBASE_ADR2_H_LEFT_BASE_ADDR2_HIGH_SHIFT                  0
#define DPU_RDMA_PATH_LBASE_ADR2_H_LEFT_BASE_ADDR2_HIGH_MASK                   0x00000fff /* left_base_addr2_high, RW, 12 bit */
#define DPU_RDMA_PATH_L_STRIDE                             0x00a0
#define DPU_RDMA_PATH_L_STRIDE_LEFT_RDMA_STRIDE0_SHIFT                         0
#define DPU_RDMA_PATH_L_STRIDE_LEFT_RDMA_STRIDE0_MASK                          0x0000ffff /* left_rdma_stride0, RW, 16 bit */
#define DPU_RDMA_PATH_L_STRIDE_LEFT_RDMA_STRIDE1_SHIFT                         16
#define DPU_RDMA_PATH_L_STRIDE_LEFT_RDMA_STRIDE1_MASK                          0xffff0000 /* left_rdma_stride1, RW, 16 bit */
#define DPU_RDMA_PATH_L_IMG_RATIO                          0x00a4
#define DPU_RDMA_PATH_L_IMG_RATIO_LEFT_IMG_WIDTH_SHIFT                         0
#define DPU_RDMA_PATH_L_IMG_RATIO_LEFT_IMG_WIDTH_MASK                          0x0000ffff /* left_img_width, RW, 16 bit */
#define DPU_RDMA_PATH_L_IMG_RATIO_LEFT_IMG_HEIGHT_SHIFT                        16
#define DPU_RDMA_PATH_L_IMG_RATIO_LEFT_IMG_HEIGHT_MASK                         0xffff0000 /* left_img_height, RW, 16 bit */
#define DPU_RDMA_PATH_L_BBOX_XPOS                          0x00a8
#define DPU_RDMA_PATH_L_BBOX_XPOS_LEFT_BBOX_START_X_SHIFT                      0
#define DPU_RDMA_PATH_L_BBOX_XPOS_LEFT_BBOX_START_X_MASK                       0x0000ffff /* left_bbox_start_x, RW, 16 bit */
#define DPU_RDMA_PATH_L_BBOX_XPOS_LEFT_BBOX_END_X_SHIFT                        16
#define DPU_RDMA_PATH_L_BBOX_XPOS_LEFT_BBOX_END_X_MASK                         0xffff0000 /* left_bbox_end_x, RW, 16 bit */
#define DPU_RDMA_PATH_L_BBOX_YPOS                          0x00ac
#define DPU_RDMA_PATH_L_BBOX_YPOS_LEFT_BBOX_START_Y_SHIFT                      0
#define DPU_RDMA_PATH_L_BBOX_YPOS_LEFT_BBOX_START_Y_MASK                       0x0000ffff /* left_bbox_start_y, RW, 16 bit */
#define DPU_RDMA_PATH_L_BBOX_YPOS_LEFT_BBOX_END_Y_SHIFT                        16
#define DPU_RDMA_PATH_L_BBOX_YPOS_LEFT_BBOX_END_Y_MASK                         0xffff0000 /* left_bbox_end_y, RW, 16 bit */
#define DPU_RDMA_PATH_R_ENA_CFG                            0x00c0
#define DPU_RDMA_PATH_R_ENA_CFG_RIGHT_EXT_ROI0_ENA_SHIFT                       0
#define DPU_RDMA_PATH_R_ENA_CFG_RIGHT_EXT_ROI0_ENA_MASK                        0x00000001 /* right_ext_roi0_ena, RW, 1 bit */
#define DPU_RDMA_PATH_R_ENA_CFG_RIGHT_EXT_ROI1_ENA_SHIFT                       1
#define DPU_RDMA_PATH_R_ENA_CFG_RIGHT_EXT_ROI1_ENA_MASK                        0x00000002 /* right_ext_roi1_ena, RW, 1 bit */
#define DPU_RDMA_PATH_R_ENA_CFG_RIGHT_ROT_MODE_SHIFT                           2
#define DPU_RDMA_PATH_R_ENA_CFG_RIGHT_ROT_MODE_MASK                            0x0000000c /* right_rot_mode, RW, 2 bit */
#define DPU_RDMA_PATH_R_ENA_CFG_RIGHT_FLIP_MODE_SHIFT                          4
#define DPU_RDMA_PATH_R_ENA_CFG_RIGHT_FLIP_MODE_MASK                           0x00000030 /* right_flip_mode, RW, 2 bit */
#define DPU_RDMA_PATH_R_ENA_CFG_IS_TWO_LAYERS_SHIFT                            6
#define DPU_RDMA_PATH_R_ENA_CFG_IS_TWO_LAYERS_MASK                             0x00000040 /* is_two_layers, RW, 1 bit */
#define DPU_RDMA_PATH_RCMPSR_Y_OFFSET                      0x00c4
#define DPU_RDMA_PATH_RCMPSR_Y_OFFSET_RIGHT_CMPSR_Y_OFFSET_SHIFT               0
#define DPU_RDMA_PATH_RCMPSR_Y_OFFSET_RIGHT_CMPSR_Y_OFFSET_MASK                0x0000ffff /* right_cmpsr_y_offset, RW, 16 bit */
#define DPU_RDMA_PATH_RROI0_X_CFG                          0x00c8
#define DPU_RDMA_PATH_RROI0_X_CFG_RIGHT_EXT_ROI0_START_X_SHIFT                 0
#define DPU_RDMA_PATH_RROI0_X_CFG_RIGHT_EXT_ROI0_START_X_MASK                  0x0000ffff /* right_ext_roi0_start_x, RW, 16 bit */
#define DPU_RDMA_PATH_RROI0_X_CFG_RIGHT_EXT_ROI0_END_X_SHIFT                   16
#define DPU_RDMA_PATH_RROI0_X_CFG_RIGHT_EXT_ROI0_END_X_MASK                    0xffff0000 /* right_ext_roi0_end_x, RW, 16 bit */
#define DPU_RDMA_PATH_RROI0_Y_CFG                          0x00cc
#define DPU_RDMA_PATH_RROI0_Y_CFG_RIGHT_EXT_ROI0_START_Y_SHIFT                 0
#define DPU_RDMA_PATH_RROI0_Y_CFG_RIGHT_EXT_ROI0_START_Y_MASK                  0x0000ffff /* right_ext_roi0_start_y, RW, 16 bit */
#define DPU_RDMA_PATH_RROI0_Y_CFG_RIGHT_EXT_ROI0_END_Y_SHIFT                   16
#define DPU_RDMA_PATH_RROI0_Y_CFG_RIGHT_EXT_ROI0_END_Y_MASK                    0xffff0000 /* right_ext_roi0_end_y, RW, 16 bit */
#define DPU_RDMA_PATH_RROI1_X_CFG                          0x00d0
#define DPU_RDMA_PATH_RROI1_X_CFG_RIGHT_EXT_ROI1_START_X_SHIFT                 0
#define DPU_RDMA_PATH_RROI1_X_CFG_RIGHT_EXT_ROI1_START_X_MASK                  0x0000ffff /* right_ext_roi1_start_x, RW, 16 bit */
#define DPU_RDMA_PATH_RROI1_X_CFG_RIGHT_EXT_ROI1_END_X_SHIFT                   16
#define DPU_RDMA_PATH_RROI1_X_CFG_RIGHT_EXT_ROI1_END_X_MASK                    0xffff0000 /* right_ext_roi1_end_x, RW, 16 bit */
#define DPU_RDMA_PATH_RROI1_Y_CFG                          0x00d4
#define DPU_RDMA_PATH_RROI1_Y_CFG_RIGHT_EXT_ROI1_START_Y_SHIFT                 0
#define DPU_RDMA_PATH_RROI1_Y_CFG_RIGHT_EXT_ROI1_START_Y_MASK                  0x0000ffff /* right_ext_roi1_start_y, RW, 16 bit */
#define DPU_RDMA_PATH_RROI1_Y_CFG_RIGHT_EXT_ROI1_END_Y_SHIFT                   16
#define DPU_RDMA_PATH_RROI1_Y_CFG_RIGHT_EXT_ROI1_END_Y_MASK                    0xffff0000 /* right_ext_roi1_end_y, RW, 16 bit */
#define DPU_RDMA_PATH_RBASE_ADR0_L                         0x00d8
#define DPU_RDMA_PATH_RBASE_ADR0_H                         0x00dc
#define DPU_RDMA_PATH_RBASE_ADR0_H_RIGHT_BASE_ADDR0_HIGH_SHIFT                 0
#define DPU_RDMA_PATH_RBASE_ADR0_H_RIGHT_BASE_ADDR0_HIGH_MASK                  0x00000fff /* right_base_addr0_high, RW, 12 bit */
#define DPU_RDMA_PATH_RBASE_ADR1_L                         0x00e0
#define DPU_RDMA_PATH_RBASE_ADR1_H                         0x00e4
#define DPU_RDMA_PATH_RBASE_ADR1_H_RIGHT_BASE_ADDR1_HIGH_SHIFT                 0
#define DPU_RDMA_PATH_RBASE_ADR1_H_RIGHT_BASE_ADDR1_HIGH_MASK                  0x00000fff /* right_base_addr1_high, RW, 12 bit */
#define DPU_RDMA_PATH_RBASE_ADR2_L                         0x00e8
#define DPU_RDMA_PATH_RBASE_ADR2_H                         0x00ec
#define DPU_RDMA_PATH_RBASE_ADR2_H_RIGHT_BASE_ADDR2_HIGH_SHIFT                 0
#define DPU_RDMA_PATH_RBASE_ADR2_H_RIGHT_BASE_ADDR2_HIGH_MASK                  0x00000fff /* right_base_addr2_high, RW, 12 bit */
#define DPU_RDMA_PATH_R_STRIDE                             0x00f0
#define DPU_RDMA_PATH_R_STRIDE_RIGHT_RDMA_STRIDE0_SHIFT                        0
#define DPU_RDMA_PATH_R_STRIDE_RIGHT_RDMA_STRIDE0_MASK                         0x0000ffff /* right_rdma_stride0, RW, 16 bit */
#define DPU_RDMA_PATH_R_STRIDE_RIGHT_RDMA_STRIDE1_SHIFT                        16
#define DPU_RDMA_PATH_R_STRIDE_RIGHT_RDMA_STRIDE1_MASK                         0xffff0000 /* right_rdma_stride1, RW, 16 bit */
#define DPU_RDMA_PATH_R_IMG_RATIO                          0x00f4
#define DPU_RDMA_PATH_R_IMG_RATIO_RIGHT_IMG_WIDTH_SHIFT                        0
#define DPU_RDMA_PATH_R_IMG_RATIO_RIGHT_IMG_WIDTH_MASK                         0x0000ffff /* right_img_width, RW, 16 bit */
#define DPU_RDMA_PATH_R_IMG_RATIO_RIGHT_IMG_HEIGHT_SHIFT                       16
#define DPU_RDMA_PATH_R_IMG_RATIO_RIGHT_IMG_HEIGHT_MASK                        0xffff0000 /* right_img_height, RW, 16 bit */
#define DPU_RDMA_PATH_R_BBOX_XPOS                          0x00f8
#define DPU_RDMA_PATH_R_BBOX_XPOS_RIGHT_BBOX_START_X_SHIFT                     0
#define DPU_RDMA_PATH_R_BBOX_XPOS_RIGHT_BBOX_START_X_MASK                      0x0000ffff /* right_bbox_start_x, RW, 16 bit */
#define DPU_RDMA_PATH_R_BBOX_XPOS_RIGHT_BBOX_END_X_SHIFT                       16
#define DPU_RDMA_PATH_R_BBOX_XPOS_RIGHT_BBOX_END_X_MASK                        0xffff0000 /* right_bbox_end_x, RW, 16 bit */
#define DPU_RDMA_PATH_R_BBOX_YPOS                          0x00fc
#define DPU_RDMA_PATH_R_BBOX_YPOS_RIGHT_BBOX_START_Y_SHIFT                     0
#define DPU_RDMA_PATH_R_BBOX_YPOS_RIGHT_BBOX_START_Y_MASK                      0x0000ffff /* right_bbox_start_y, RW, 16 bit */
#define DPU_RDMA_PATH_R_BBOX_YPOS_RIGHT_BBOX_END_Y_SHIFT                       16
#define DPU_RDMA_PATH_R_BBOX_YPOS_RIGHT_BBOX_END_Y_MASK                        0xffff0000 /* right_bbox_end_y, RW, 16 bit */
#define DPU_RDMA_PATH_LBUF_CFG0                            0x0110
#define DPU_RDMA_PATH_LBUF_CFG0_LBUF_RDMA_EN_SHIFT                             28
#define DPU_RDMA_PATH_LBUF_CFG0_LBUF_RDMA_EN_MASK                              0x10000000 /* lbuf_rdma_en, RW, 1 bit */
#define DPU_RDMA_PATH_LBUF_CFG0_LINE_NUM_BY_SW_SHIFT                           29
#define DPU_RDMA_PATH_LBUF_CFG0_LINE_NUM_BY_SW_MASK                            0x20000000 /* line_num_by_sw, RW, 1 bit */
#define DPU_RDMA_PATH_LBUF_CFG0_SW_DEC_LINE_NUM_SHIFT                          30
#define DPU_RDMA_PATH_LBUF_CFG0_SW_DEC_LINE_NUM_MASK                           0xc0000000 /* sw_dec_line_num, RW, 2 bit */
#define DPU_RDMA_PATH_RLBUF_CFG                            0x0114
#define DPU_RDMA_PATH_RLBUF_CFG_RIGHT_LBUF_MEM_SIZE_SHIFT                      0
#define DPU_RDMA_PATH_RLBUF_CFG_RIGHT_LBUF_MEM_SIZE_MASK                       0x0000ffff /* right_lbuf_mem_size, RW, 16 bit */
#define DPU_RDMA_PATH_LLBUF_CFG                            0x0118
#define DPU_RDMA_PATH_LLBUF_CFG_LEFT_LBUF_MEM_SIZE_SHIFT                       0
#define DPU_RDMA_PATH_LLBUF_CFG_LEFT_LBUF_MEM_SIZE_MASK                        0x0000ffff /* left_lbuf_mem_size, RW, 16 bit */
#define DPU_RDMA_PATH_LBUF_MEM_CFG                         0x011c
#define DPU_RDMA_PATH_LBUF_MEM_CFG_LBUF_MEM_SIZE_SHIFT                         0
#define DPU_RDMA_PATH_LBUF_MEM_CFG_LBUF_MEM_SIZE_MASK                          0x0000ffff /* lbuf_mem_size, RW, 16 bit */
#define DPU_RDMA_PATH_LBUF_MEM_CFG_LBUF_BASE_ADDR_SHIFT                        16
#define DPU_RDMA_PATH_LBUF_MEM_CFG_LBUF_BASE_ADDR_MASK                         0xffff0000 /* lbuf_base_addr, RW, 16 bit */
#define DPU_RDMA_PATH_NSAID_CFG                            0x0130
#define DPU_RDMA_PATH_NSAID_CFG_NSAID_SEL_SHIFT                                0
#define DPU_RDMA_PATH_NSAID_CFG_NSAID_SEL_MASK                                 0x00000001 /* nsaid_sel, RW, 1 bit */
#define DPU_RDMA_PATH_DBG_EN                               0x0140
#define DPU_RDMA_PATH_DBG_EN_RCMD_COUNT_EN_SHIFT                               0
#define DPU_RDMA_PATH_DBG_EN_RCMD_COUNT_EN_MASK                                0x00000001 /* rcmd_count_en, RW, 1 bit */
#define DPU_RDMA_PATH_L_ALPHA_CFG0                         0x0200
#define DPU_RDMA_PATH_L_ALPHA_CFG0_LEFT_ALPHA0_SHIFT                           0
#define DPU_RDMA_PATH_L_ALPHA_CFG0_LEFT_ALPHA0_MASK                            0x000003ff /* left_alpha0, RW, 10 bit */
#define DPU_RDMA_PATH_L_ALPHA_CFG0_LEFT_ALPHA1_SHIFT                           16
#define DPU_RDMA_PATH_L_ALPHA_CFG0_LEFT_ALPHA1_MASK                            0x03ff0000 /* left_alpha1, RW, 10 bit */
#define DPU_RDMA_PATH_L_ALPHA_CFG1                         0x0204
#define DPU_RDMA_PATH_L_ALPHA_CFG1_LEFT_ALPHA2_SHIFT                           0
#define DPU_RDMA_PATH_L_ALPHA_CFG1_LEFT_ALPHA2_MASK                            0x000003ff /* left_alpha2, RW, 10 bit */
#define DPU_RDMA_PATH_L_ALPHA_CFG1_LEFT_ALPHA3_SHIFT                           16
#define DPU_RDMA_PATH_L_ALPHA_CFG1_LEFT_ALPHA3_MASK                            0x03ff0000 /* left_alpha3, RW, 10 bit */
#define DPU_RDMA_PATH_R_ALPHA_CFG0                         0x0208
#define DPU_RDMA_PATH_R_ALPHA_CFG0_RIGHT_ALPHA0_SHIFT                          0
#define DPU_RDMA_PATH_R_ALPHA_CFG0_RIGHT_ALPHA0_MASK                           0x000003ff /* right_alpha0, RW, 10 bit */
#define DPU_RDMA_PATH_R_ALPHA_CFG0_RIGHT_ALPHA1_SHIFT                          16
#define DPU_RDMA_PATH_R_ALPHA_CFG0_RIGHT_ALPHA1_MASK                           0x03ff0000 /* right_alpha1, RW, 10 bit */
#define DPU_RDMA_PATH_R_ALPHA_CFG1                         0x020c
#define DPU_RDMA_PATH_R_ALPHA_CFG1_RIGHT_ALPHA2_SHIFT                          0
#define DPU_RDMA_PATH_R_ALPHA_CFG1_RIGHT_ALPHA2_MASK                           0x000003ff /* right_alpha2, RW, 10 bit */
#define DPU_RDMA_PATH_R_ALPHA_CFG1_RIGHT_ALPHA3_SHIFT                          16
#define DPU_RDMA_PATH_R_ALPHA_CFG1_RIGHT_ALPHA3_MASK                           0x03ff0000 /* right_alpha3, RW, 10 bit */
#define DPU_RDMA_PATH_M_CTAP_CFG0                          0x0210
#define DPU_RDMA_PATH_M_CTAP_CFG0_M_NCOEFTAP4_0_SHIFT                          0
#define DPU_RDMA_PATH_M_CTAP_CFG0_M_NCOEFTAP4_0_MASK                           0x000003ff /* m_nCoefTap4_0, RW, 10 bit */
#define DPU_RDMA_PATH_M_CTAP_CFG0_M_NCOEFTAP4_1_SHIFT                          16
#define DPU_RDMA_PATH_M_CTAP_CFG0_M_NCOEFTAP4_1_MASK                           0x03ff0000 /* m_nCoefTap4_1, RW, 10 bit */
#define DPU_RDMA_PATH_M_CTAP_CFG1                          0x0214
#define DPU_RDMA_PATH_M_CTAP_CFG1_M_NCOEFTAP4_2_SHIFT                          0
#define DPU_RDMA_PATH_M_CTAP_CFG1_M_NCOEFTAP4_2_MASK                           0x000003ff /* m_nCoefTap4_2, RW, 10 bit */
#define DPU_RDMA_PATH_M_CTAP_CFG1_M_NCOEFTAP4_3_SHIFT                          16
#define DPU_RDMA_PATH_M_CTAP_CFG1_M_NCOEFTAP4_3_MASK                           0x03ff0000 /* m_nCoefTap4_3, RW, 10 bit */
#define DPU_RDMA_PATH_M_CTAP_CFG2                          0x0218
#define DPU_RDMA_PATH_M_CTAP_CFG2_M_NCOEFTAP4_4_SHIFT                          0
#define DPU_RDMA_PATH_M_CTAP_CFG2_M_NCOEFTAP4_4_MASK                           0x000003ff /* m_nCoefTap4_4, RW, 10 bit */
#define DPU_RDMA_PATH_M_CTAP_CFG2_M_NCOEFTAP4_5_SHIFT                          16
#define DPU_RDMA_PATH_M_CTAP_CFG2_M_NCOEFTAP4_5_MASK                           0x03ff0000 /* m_nCoefTap4_5, RW, 10 bit */
#define DPU_RDMA_PATH_M_CTAP_CFG3                          0x021c
#define DPU_RDMA_PATH_M_CTAP_CFG3_M_NCOEFTAP2_0_SHIFT                          0
#define DPU_RDMA_PATH_M_CTAP_CFG3_M_NCOEFTAP2_0_MASK                           0x000003ff /* m_nCoefTap2_0, RW, 10 bit */
#define DPU_RDMA_PATH_M_CTAP_CFG3_M_NCOEFTAP2_1_SHIFT                          16
#define DPU_RDMA_PATH_M_CTAP_CFG3_M_NCOEFTAP2_1_MASK                           0x03ff0000 /* m_nCoefTap2_1, RW, 10 bit */
#define DPU_RDMA_PATH_QOS_LEVEL                            0x0220
#define DPU_RDMA_PATH_QOS_LEVEL_OBUF_ARQOS_LVL0_SHIFT                          0
#define DPU_RDMA_PATH_QOS_LEVEL_OBUF_ARQOS_LVL0_MASK                           0x0000000f /* obuf_arqos_lvl0, RW, 4 bit */
#define DPU_RDMA_PATH_QOS_LEVEL_OBUF_ARQOS_LVL1_SHIFT                          4
#define DPU_RDMA_PATH_QOS_LEVEL_OBUF_ARQOS_LVL1_MASK                           0x000000f0 /* obuf_arqos_lvl1, RW, 4 bit */
#define DPU_RDMA_PATH_QOS_LEVEL_OBUF_ARQOS_LVL2_SHIFT                          8
#define DPU_RDMA_PATH_QOS_LEVEL_OBUF_ARQOS_LVL2_MASK                           0x00000f00 /* obuf_arqos_lvl2, RW, 4 bit */
#define DPU_RDMA_PATH_QOS_LEVEL_OBUF_ARQOS_LVL3_SHIFT                          12
#define DPU_RDMA_PATH_QOS_LEVEL_OBUF_ARQOS_LVL3_MASK                           0x0000f000 /* obuf_arqos_lvl3, RW, 4 bit */
#define DPU_RDMA_PATH_QOS_LEVEL_RDMA_ARQOS_LVL0_SHIFT                          16
#define DPU_RDMA_PATH_QOS_LEVEL_RDMA_ARQOS_LVL0_MASK                           0x000f0000 /* rdma_arqos_lvl0, RW, 4 bit */
#define DPU_RDMA_PATH_QOS_LEVEL_RDMA_ARQOS_LVL1_SHIFT                          20
#define DPU_RDMA_PATH_QOS_LEVEL_RDMA_ARQOS_LVL1_MASK                           0x00f00000 /* rdma_arqos_lvl1, RW, 4 bit */
#define DPU_RDMA_PATH_QOS_LEVEL_RDMA_ARQOS_LVL2_SHIFT                          24
#define DPU_RDMA_PATH_QOS_LEVEL_RDMA_ARQOS_LVL2_MASK                           0x0f000000 /* rdma_arqos_lvl2, RW, 4 bit */
#define DPU_RDMA_PATH_QOS_LEVEL_RDMA_ARQOS_LVL3_SHIFT                          28
#define DPU_RDMA_PATH_QOS_LEVEL_RDMA_ARQOS_LVL3_MASK                           0xf0000000 /* rdma_arqos_lvl3, RW, 4 bit */
#define DPU_RDMA_PATH_QOS_CFG0                             0x0224
#define DPU_RDMA_PATH_QOS_CFG0_RDMA_QOS_UP0_SHIFT                              0
#define DPU_RDMA_PATH_QOS_CFG0_RDMA_QOS_UP0_MASK                               0x000000ff /* rdma_qos_up0, RW, 8 bit */
#define DPU_RDMA_PATH_QOS_CFG0_RDMA_QOS_DOWN0_SHIFT                            8
#define DPU_RDMA_PATH_QOS_CFG0_RDMA_QOS_DOWN0_MASK                             0x0000ff00 /* rdma_qos_down0, RW, 8 bit */
#define DPU_RDMA_PATH_QOS_CFG0_RDMA_QOS_UP1_SHIFT                              16
#define DPU_RDMA_PATH_QOS_CFG0_RDMA_QOS_UP1_MASK                               0x00ff0000 /* rdma_qos_up1, RW, 8 bit */
#define DPU_RDMA_PATH_QOS_CFG0_RDMA_QOS_DOWN1_SHIFT                            24
#define DPU_RDMA_PATH_QOS_CFG0_RDMA_QOS_DOWN1_MASK                             0xff000000 /* rdma_qos_down1, RW, 8 bit */
#define DPU_RDMA_PATH_QOS_CFG1                             0x0228
#define DPU_RDMA_PATH_QOS_CFG1_RDMA_QOS_UP2_SHIFT                              0
#define DPU_RDMA_PATH_QOS_CFG1_RDMA_QOS_UP2_MASK                               0x000000ff /* rdma_qos_up2, RW, 8 bit */
#define DPU_RDMA_PATH_QOS_CFG1_RDMA_QOS_DOWN2_SHIFT                            8
#define DPU_RDMA_PATH_QOS_CFG1_RDMA_QOS_DOWN2_MASK                             0x0000ff00 /* rdma_qos_down2, RW, 8 bit */
#define DPU_RDMA_PATH_QOS_CFG1_RDMA_QOS_UP3_SHIFT                              16
#define DPU_RDMA_PATH_QOS_CFG1_RDMA_QOS_UP3_MASK                               0x00ff0000 /* rdma_qos_up3, RW, 8 bit */
#define DPU_RDMA_PATH_QOS_CFG1_RDMA_QOS_DOWN3_SHIFT                            24
#define DPU_RDMA_PATH_QOS_CFG1_RDMA_QOS_DOWN3_MASK                             0xff000000 /* rdma_qos_down3, RW, 8 bit */
#define DPU_RDMA_PATH_URGENT_LEVEL                         0x022c
#define DPU_RDMA_PATH_URGENT_LEVEL_RDMA_URGENT_UP_SHIFT                        0
#define DPU_RDMA_PATH_URGENT_LEVEL_RDMA_URGENT_UP_MASK                         0x000000ff /* rdma_urgent_up, RW, 8 bit */
#define DPU_RDMA_PATH_URGENT_LEVEL_RDMA_URGENT_DOWN_SHIFT                      8
#define DPU_RDMA_PATH_URGENT_LEVEL_RDMA_URGENT_DOWN_MASK                       0x0000ff00 /* rdma_urgent_down, RW, 8 bit */
#define DPU_RDMA_PATH_URGENT_LEVEL_RDMA_URGENT_EN_SHIFT                        16
#define DPU_RDMA_PATH_URGENT_LEVEL_RDMA_URGENT_EN_MASK                         0x00010000 /* rdma_urgent_en, RW, 1 bit */
#define DPU_RDMA_PATH_URGENT_LEVEL_RDMA_QOS_MAX_SHIFT                          24
#define DPU_RDMA_PATH_URGENT_LEVEL_RDMA_QOS_MAX_MASK                           0x0f000000 /* rdma_qos_max, RW, 4 bit */
#define DPU_RDMA_PATH_URGEN_CFG                            0x0230
#define DPU_RDMA_PATH_URGEN_CFG_SW_QOS_EN_SHIFT                                0
#define DPU_RDMA_PATH_URGEN_CFG_SW_QOS_EN_MASK                                 0x00000001 /* sw_qos_en, RW, 1 bit */
#define DPU_RDMA_PATH_URGEN_CFG_SW_URGENT_EN_SHIFT                             1
#define DPU_RDMA_PATH_URGEN_CFG_SW_URGENT_EN_MASK                              0x00000002 /* sw_urgent_en, RW, 1 bit */
#define DPU_RDMA_PATH_URGEN_CFG_SW_URGENT_SHIFT                                2
#define DPU_RDMA_PATH_URGEN_CFG_SW_URGENT_MASK                                 0x00000004 /* sw_urgent, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW                 0x0240
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_RDMA_MMU_TLB_MISS_RAW_SHIFT         0 /* rdma_mmu_tlb_miss_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_RDMA_MMU_TBU_ERR_RAW_SHIFT          1 /* rdma_mmu_tbu_err_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_RDMA_MMU_TIMEOUT_RAW_SHIFT          2 /* rdma_mmu_timeout_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_RDMA_MMU_RSP_ERR_RAW_SHIFT          3 /* rdma_mmu_rsp_err_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_RDMA_ARB_TIMEOUT_RAW_SHIFT          4 /* rdma_arb_timeout_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_RDMA_ARB_RSP_ERR_RAW_SHIFT          5 /* rdma_arb_rsp_err_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_RDMA_MEM_CONFLICT_RAW_SHIFT         6 /* rdma_mem_conflict_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_LY_MEM_SIZE_ERR_RAW_SHIFT           7 /* ly_mem_size_err_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_RDMA_EOF0_RAW_SHIFT                 8 /* rdma_eof0_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_RDMA_EOF1_RAW_SHIFT                 9 /* rdma_eof1_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_LY0_OUT_EOF_POS_RAW_SHIFT           10 /* ly0_out_eof_pos_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_LY1_OUT_EOF_POS_RAW_SHIFT           11 /* ly1_out_eof_pos_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_FBCDEC_EOF0_RAW_SHIFT               12 /* fbcdec_eof0_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_FBCDEC_EOF1_RAW_SHIFT               13 /* fbcdec_eof1_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_FBCDEC_ERR0_RAW_SHIFT               14 /* fbcdec_err0_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_FBCDEC_ERR1_RAW_SHIFT               15 /* fbcdec_err1_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_LY0_OUT_EOF_RAW_SHIFT               16 /* ly0_out_eof_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_LY1_OUT_EOF_RAW_SHIFT               17 /* ly1_out_eof_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_RDMA_START_RAW_SHIFT                18 /* rdma_start_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_RDMA_SLICE_REQ_DONE_RAW_SHIFT       19 /* rdma_slice_req_done_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_SLICE_RESTART_RAW_SHIFT             20 /* slice_restart_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_RDMA_URGENT_RAW_SHIFT               21 /* rdma_urgent_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_RDMA_MMU_VA_MISMATCH_RAW_SHIFT      22 /* rdma_mmu_va_mismatch_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_RAW_SW_MEM_SIZE_ERR_RAW_SHIFT           23 /* sw_mem_size_err_raw, W1C, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE               0x0244
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_RDMA_MMU_TLB_MISS_RAW_SHIFT       0 /* rdma_mmu_tlb_miss_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_RDMA_MMU_TBU_ERR_RAW_SHIFT        1 /* rdma_mmu_tbu_err_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_RDMA_MMU_TIMEOUT_RAW_SHIFT        2 /* rdma_mmu_timeout_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_RDMA_MMU_RSP_ERR_RAW_SHIFT        3 /* rdma_mmu_rsp_err_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_RDMA_ARB_TIMEOUT_RAW_SHIFT        4 /* rdma_arb_timeout_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_RDMA_ARB_RSP_ERR_RAW_SHIFT        5 /* rdma_arb_rsp_err_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_RDMA_MEM_CONFLICT_RAW_SHIFT       6 /* rdma_mem_conflict_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_LY_MEM_SIZE_ERR_RAW_SHIFT         7 /* ly_mem_size_err_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_RDMA_EOF0_RAW_SHIFT               8 /* rdma_eof0_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_RDMA_EOF1_RAW_SHIFT               9 /* rdma_eof1_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_LY0_OUT_EOF_POS_RAW_SHIFT         10 /* ly0_out_eof_pos_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_LY1_OUT_EOF_POS_RAW_SHIFT         11 /* ly1_out_eof_pos_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_FBCDEC_EOF0_RAW_SHIFT             12 /* fbcdec_eof0_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_FBCDEC_EOF1_RAW_SHIFT             13 /* fbcdec_eof1_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_FBCDEC_ERR0_RAW_SHIFT             14 /* fbcdec_err0_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_FBCDEC_ERR1_RAW_SHIFT             15 /* fbcdec_err1_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_LY0_OUT_EOF_RAW_SHIFT             16 /* ly0_out_eof_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_LY1_OUT_EOF_RAW_SHIFT             17 /* ly1_out_eof_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_RDMA_START_RAW_SHIFT              18 /* rdma_start_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_RDMA_SLICE_REQ_DONE_RAW_SHIFT     19 /* rdma_slice_req_done_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_SLICE_RESTART_RAW_SHIFT           20 /* slice_restart_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_RDMA_URGENT_RAW_SHIFT             21 /* rdma_urgent_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_RDMA_MMU_VA_MISMATCH_RAW_SHIFT    22 /* rdma_mmu_va_mismatch_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_FORCE_SW_MEM_SIZE_ERR_RAW_SHIFT         23 /* sw_mem_size_err_raw, W1S, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK                0x0248
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_MMU_TLB_MISS_MASK_SHIFT       0
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_MMU_TLB_MISS_MASK_MASK        0x00000001 /* rdma_mmu_tlb_miss_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_MMU_TBU_ERR_MASK_SHIFT        1
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_MMU_TBU_ERR_MASK_MASK         0x00000002 /* rdma_mmu_tbu_err_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_MMU_TIMEOUT_MASK_SHIFT        2
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_MMU_TIMEOUT_MASK_MASK         0x00000004 /* rdma_mmu_timeout_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_MMU_RSP_ERR_MASK_SHIFT        3
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_MMU_RSP_ERR_MASK_MASK         0x00000008 /* rdma_mmu_rsp_err_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_ARB_TIMEOUT_MASK_SHIFT        4
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_ARB_TIMEOUT_MASK_MASK         0x00000010 /* rdma_arb_timeout_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_ARB_RSP_ERR_MASK_SHIFT        5
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_ARB_RSP_ERR_MASK_MASK         0x00000020 /* rdma_arb_rsp_err_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_MEM_CONFLICT_MASK_SHIFT       6
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_MEM_CONFLICT_MASK_MASK        0x00000040 /* rdma_mem_conflict_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_LY_MEM_SIZE_ERR_MASK_SHIFT         7
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_LY_MEM_SIZE_ERR_MASK_MASK          0x00000080 /* ly_mem_size_err_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_EOF0_MASK_SHIFT               8
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_EOF0_MASK_MASK                0x00000100 /* rdma_eof0_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_EOF1_MASK_SHIFT               9
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_EOF1_MASK_MASK                0x00000200 /* rdma_eof1_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_LY0_OUT_EOF_POS_MASK_SHIFT         10
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_LY0_OUT_EOF_POS_MASK_MASK          0x00000400 /* ly0_out_eof_pos_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_LY1_OUT_EOF_POS_MASK_SHIFT         11
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_LY1_OUT_EOF_POS_MASK_MASK          0x00000800 /* ly1_out_eof_pos_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_FBCDEC_EOF0_MASK_SHIFT             12
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_FBCDEC_EOF0_MASK_MASK              0x00001000 /* fbcdec_eof0_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_FBCDEC_EOF1_MASK_SHIFT             13
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_FBCDEC_EOF1_MASK_MASK              0x00002000 /* fbcdec_eof1_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_FBCDEC_ERR0_MASK_SHIFT             14
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_FBCDEC_ERR0_MASK_MASK              0x00004000 /* fbcdec_err0_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_FBCDEC_ERR1_MASK_SHIFT             15
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_FBCDEC_ERR1_MASK_MASK              0x00008000 /* fbcdec_err1_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_LY0_OUT_EOF_MASK_SHIFT             16
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_LY0_OUT_EOF_MASK_MASK              0x00010000 /* ly0_out_eof_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_LY1_OUT_EOF_MASK_SHIFT             17
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_LY1_OUT_EOF_MASK_MASK              0x00020000 /* ly1_out_eof_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_START_MASK_SHIFT              18
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_START_MASK_MASK               0x00040000 /* rdma_start_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_SLICE_REQ_DONE_MASK_SHIFT     19
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_SLICE_REQ_DONE_MASK_MASK      0x00080000 /* rdma_slice_req_done_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_SLICE_RESTART_MASK_SHIFT           20
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_SLICE_RESTART_MASK_MASK            0x00100000 /* slice_restart_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_URGENT_MASK_SHIFT             21
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_URGENT_MASK_MASK              0x00200000 /* rdma_urgent_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_MMU_VA_MISMATCH_MASK_SHIFT    22
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_RDMA_MMU_VA_MISMATCH_MASK_MASK     0x00400000 /* rdma_mmu_va_mismatch_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_SW_MEM_SIZE_ERR_MASK_SHIFT         23
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_MASK_SW_MEM_SIZE_ERR_MASK_MASK          0x00800000 /* sw_mem_size_err_mask, RW, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS              0x024c
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_MMU_TLB_MISS_STATUS_SHIFT   0
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_MMU_TLB_MISS_STATUS_MASK    0x00000001 /* rdma_mmu_tlb_miss_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_MMU_TBU_ERR_STATUS_SHIFT    1
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_MMU_TBU_ERR_STATUS_MASK     0x00000002 /* rdma_mmu_tbu_err_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_MMU_TIMEOUT_STATUS_SHIFT    2
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_MMU_TIMEOUT_STATUS_MASK     0x00000004 /* rdma_mmu_timeout_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_MMU_RSP_ERR_STATUS_SHIFT    3
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_MMU_RSP_ERR_STATUS_MASK     0x00000008 /* rdma_mmu_rsp_err_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_ARB_TIMEOUT_STATUS_SHIFT    4
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_ARB_TIMEOUT_STATUS_MASK     0x00000010 /* rdma_arb_timeout_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_ARB_RSP_ERR_STATUS_SHIFT    5
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_ARB_RSP_ERR_STATUS_MASK     0x00000020 /* rdma_arb_rsp_err_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_MEM_CONFLICT_STATUS_SHIFT   6
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_MEM_CONFLICT_STATUS_MASK    0x00000040 /* rdma_mem_conflict_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_LY_MEM_SIZE_ERR_STATUS_SHIFT     7
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_LY_MEM_SIZE_ERR_STATUS_MASK      0x00000080 /* ly_mem_size_err_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_EOF0_STATUS_SHIFT           8
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_EOF0_STATUS_MASK            0x00000100 /* rdma_eof0_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_EOF1_STATUS_SHIFT           9
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_EOF1_STATUS_MASK            0x00000200 /* rdma_eof1_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_LY0_OUT_EOF_POS_STATUS_SHIFT     10
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_LY0_OUT_EOF_POS_STATUS_MASK      0x00000400 /* ly0_out_eof_pos_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_LY1_OUT_EOF_POS_STATUS_SHIFT     11
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_LY1_OUT_EOF_POS_STATUS_MASK      0x00000800 /* ly1_out_eof_pos_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_FBCDEC_EOF0_STATUS_SHIFT         12
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_FBCDEC_EOF0_STATUS_MASK          0x00001000 /* fbcdec_eof0_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_FBCDEC_EOF1_STATUS_SHIFT         13
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_FBCDEC_EOF1_STATUS_MASK          0x00002000 /* fbcdec_eof1_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_FBCDEC_ERR0_STATUS_SHIFT         14
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_FBCDEC_ERR0_STATUS_MASK          0x00004000 /* fbcdec_err0_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_FBCDEC_ERR1_STATUS_SHIFT         15
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_FBCDEC_ERR1_STATUS_MASK          0x00008000 /* fbcdec_err1_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_LY0_OUT_EOF_STATUS_SHIFT         16
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_LY0_OUT_EOF_STATUS_MASK          0x00010000 /* ly0_out_eof_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_LY1_OUT_EOF_STATUS_SHIFT         17
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_LY1_OUT_EOF_STATUS_MASK          0x00020000 /* ly1_out_eof_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_START_STATUS_SHIFT          18
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_START_STATUS_MASK           0x00040000 /* rdma_start_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_SLICE_REQ_DONE_STATUS_SHIFT 19
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_SLICE_REQ_DONE_STATUS_MASK  0x00080000 /* rdma_slice_req_done_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_SLICE_RESTART_STATUS_SHIFT       20
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_SLICE_RESTART_STATUS_MASK        0x00100000 /* slice_restart_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_URGENT_STATUS_SHIFT         21
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_URGENT_STATUS_MASK          0x00200000 /* rdma_urgent_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_MMU_VA_MISMATCH_STATUS_SHIFT 22
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_RDMA_MMU_VA_MISMATCH_STATUS_MASK  0x00400000 /* rdma_mmu_va_mismatch_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_SW_MEM_SIZE_ERR_STATUS_SHIFT     23
#define DPU_RDMA_PATH_RDMA_DBG_INT_INT_STATUS_SW_MEM_SIZE_ERR_STATUS_MASK      0x00800000 /* sw_mem_size_err_status, RO, 1 bit */
#define DPU_RDMA_PATH_RDMA_DEBUG0                          0x0260
#define DPU_RDMA_PATH_RDMA_DEBUG1                          0x0264
#define DPU_RDMA_PATH_RDMA_PATH_DBG0                       0x0268
#define DPU_RDMA_PATH_RDMA_PATH_DBG1                       0x026c
#define DPU_RDMA_PATH_RDMA_PATH_DBG2                       0x0270
#define DPU_RDMA_PATH_RDMA_PATH_DBG3                       0x0274
#define DPU_RDMA_PATH_RDMA_PATH_DBG4                       0x0278
#define DPU_RDMA_PATH_RDMA_PATH_DBG5                       0x027c



/**
  * @union       dpu_rdma_path_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, Write 1 clr all NS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_rdma_path_reg_default_ns_t;
/**
  * @union       dpu_rdma_path_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, Write 1 clr all AS/CS reg */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_rdma_path_reg_default_se_t;
/**
  * @union       dpu_rdma_path_reload_en_ns_t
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
} dpu_rdma_path_reload_en_ns_t;
/**
  * @union       dpu_rdma_path_reload_en_se_t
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
} dpu_rdma_path_reload_en_se_t;
/**
  * @union       dpu_rdma_path_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, pulse.force reload ns register */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_rdma_path_force_pulse_t;
/**
  * @union       dpu_rdma_path_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, pulse.force reload cs/as register */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_rdma_path_force_pulse_se_t;
/**
  * @union       dpu_rdma_path_secu_en_t
  * @address     0x001c
  * @brief       CS secure enable
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int secu_en    :  1; /* RW, reset: 0x0, secure enable register */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_rdma_path_secu_en_t;
/**
  * @union       dpu_rdma_path_lbus_err_irq_int_raw_t
  * @address     0x0020
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1C, reset: 0x0, 非安全访问安全寄存器的lbus error中断 raw, default 0 */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_rdma_path_lbus_err_irq_int_raw_t;
/**
  * @union       dpu_rdma_path_lbus_err_irq_int_force_t
  * @address     0x0024
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_raw :  1; /* W1S, reset: 0x0, 非安全访问安全寄存器的lbus error中断 force, write 1 set, debug use */
        unsigned int reserved_0       : 31; /* NA, reserved */
    } reg;
} dpu_rdma_path_lbus_err_irq_int_force_t;
/**
  * @union       dpu_rdma_path_lbus_err_irq_int_mask_t
  * @address     0x0028
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_mask :  1; /* RW, reset: 0x1, 非安全访问安全寄存器的lbus error中断 mask, default 1, int off */
        unsigned int reserved_0        : 31; /* NA, reserved */
    } reg;
} dpu_rdma_path_lbus_err_irq_int_mask_t;
/**
  * @union       dpu_rdma_path_lbus_err_irq_int_status_t
  * @address     0x002c
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x20:lbus_err_irq_raw,W1C，复位值为0 0x24:lbus_err_irq_force,W1P，复位值为0 0x28:lbus_err_irq_mask,RW，复位值为1 0x2c:lbus_err_irq_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_status :  1; /* RO, reset: 0x0, 非安全访问安全寄存器的lbus error中断 stauts default 0 */
        unsigned int reserved_0          : 31; /* NA, reserved */
    } reg;
} dpu_rdma_path_lbus_err_irq_int_status_t;
/**
  * @union       dpu_rdma_path_lbus_err_int_addr_t
  * @address     0x0030
  * @brief       首次lbus_err中断触发时记录的错误地址
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbus_err_int_addr : 32; /* HSRW, reset: 0x00000000, 首次lbus_err中断触发时记录的错误地址 */
    } reg;
} dpu_rdma_path_lbus_err_int_addr_t;
/**
  * @union       dpu_rdma_path_frm_cfg_t
  * @address     0x0040
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int is_offline     :  1; /* RW, reset: 0x0, 1: offline ;0 : online */
        unsigned int is_offline_wb0 :  1; /* RW, reset: 0x0, offline wb0 or wb1 */
        unsigned int layer_cmpsr_id :  3; /* RW, reset: 0x0, which compser for this rdma layer；\n3'd0：compser0;\n3'd1: compser1;\n3'd2: compser2;\n3'd3: compser3;\n3'd4: compser4;\n3'd5: compser5; */
        unsigned int axi_port_sel   :  2; /* RW, reset: 0x0, 0: rdma axi0; \n1:rdma axi1.\n2:rdma axi2 */
        unsigned int reserved_0     : 25; /* NA, reserved */
    } reg;
} dpu_rdma_path_frm_cfg_t;
/**
  * @union       dpu_rdma_path_static_cfg_t
  * @address     0x0048
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int axi_rcache          :  4; /* RW, reset: 0x0, arcache */
        unsigned int axi_rregion         :  4; /* RW, reset: 0x0, arregion */
        unsigned int outstanding_num     :  6; /* RW, reset: 0x1f, outstanding=outstanding_num+1,max outstanding num is 32. */
        unsigned int req_conti_num       :  2; /* RW, reset: 0x1, rdma continuous number=req_conti_num+1.   \nreq_conti_num must <= outstanding_num */
        unsigned int burst_split_en      :  1; /* RW, reset: 0x1, burst split or not */
        unsigned int burst_split_unit    :  1; /* RW, reset: 0x0, 0:128Byte,\n1:256Byte */
        unsigned int rdma_burst_len      :  6; /* RW, reset: 0x0f, rdma inner(before reorder_ctrl) burst len cfg; burst_length=(rdma_burst_len+1)*16Byte.\nMax burst len is burst64.\nKeep default setting; */
        unsigned int offl_prefetch_lines :  8; /* RW, reset: 0x18, offline prefetch line number */
    } reg;
} dpu_rdma_path_static_cfg_t;
/**
  * @union       dpu_rdma_path_slice_cfg_t
  * @address     0x004c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int slice_break_ena :  1; /* RW, reset: 0x0, slice break ena for vpu low latency,\nleft/right mode and rotation not supported. */
        unsigned int reserved_0      : 15; /* NA, Reserved */
        unsigned int slice_line_num  : 16; /* RW, reset: 0x0000, slice line num (最多分为4份)\n仅在WFD,slice模式下有效 */
    } reg;
} dpu_rdma_path_slice_cfg_t;
/**
  * @union       dpu_rdma_path_pixle_cfg_t
  * @address     0x0050
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int pixel_format  :  6; /* RW, reset: 0x00, 24,25,26,27,32,33,41，RFQ上不要求支持\n0:ARGB2101010; 1:ABGR2101010;  2:RGBA1010102; 3:BGRA1010102;  4:ARGB8888      ; 5:ABGR8888      ;    6:RGBA8888      ; 7:BGRA8888      ;  8:XRGB8888       ;9:XBGR8888       ; 10:RGBX8888     ;11:BGRX8888     ;                                         12:RGB888        ; 13:BGR888          ;                                             14:RGBA5551    ; 15:BGRA5551     ;              16:ABGR1555    ; 17:ARGB1555     ;              18:RGBX5551    ;  19:BGRX5551     ;             20:XBGR1555    ;  21:XRGB1555     ;                                               22:RGB565         ; 23:BGR565          ;             24:ARGB16161616;25:ABGR16161616;       26:BGRA16161616;27:RGBA16161616;                                                 32:XYUV_444_8 ;33: XYUV_444_10;      34:VYUY_422_8;  35:YVYU_422_8  ;    36:rsvd,not support; 37:YUV420_P2_8;   38:YUV420_P3_8  ;39:rsvd,not support;  40:YUV420_P2_10;41:YUV420_P3_10;   \n NOTE: if afbc enable, the pixel format can only be configured to RGB565/BGR565/ARGB8888/XRGB8888/ABGR8888/XBGR8888/RGBA8888/RGBX8888/BGRA8888/BGRX8888/RGB888/BGR888/ABGR2101010/ARGB2101010/YUV420_P2_8/YUV420_P2_10 ; */
        unsigned int uv_swap       :  1; /* RW, reset: 0x0, swap u & v if yuv format(34,35不支持swap)\n不使能此swap时输出uv顺序为vuvu，如果使能此bit输出uv顺序为uvuv\n如下格式需要配置此信号\nyuv420_p2_8（NV21_uvuv），\nyuv420_p2_10（P010_uvuv）,\nYUV420_P3_8 (YV12)\nYUV420_P3_10 (YV12) */
        unsigned int is_narrow_yuv :  1; /* RW, reset: 0x0, narrow yuv: y [64,940], uv [64,960];\nwide yuv : YUV [0,1023] */
        unsigned int reserved_0    : 24; /* NA, reserved */
    } reg;
} dpu_rdma_path_pixle_cfg_t;
/**
  * @union       dpu_rdma_path_fbc_cfg_t
  * @address     0x0054
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int fbc_split_mode    :  1; /* RW, reset: 0x0, 0: AFBC bitstream is non-split mode;          1:AFBC bitstream is split mode       ; */
        unsigned int fbc_yuv_transform :  1; /* RW, reset: 0x0, yuv_transform is only enabled for RGB format, if enable, rgb will be transformed into YUV format. */
        unsigned int fbc_sb_layout     :  1; /* RW, reset: 0x0, 0:16x16  ; 1:32x8 */
        unsigned int fbc_tile_type     :  1; /* RW, reset: 0x0, 1: 8x8 tile mode; 0:scan line mode; */
        unsigned int afbc_ohdr_enable  :  1; /* RW, reset: 0x0, 0: disable afbc0 hdr decode; gen dec_err interupt while 0 hdr input;\n1: enable afbc 0 hdr decoding；output is all zero; */
        unsigned int reserved_0        : 27; /* NA, reserved */
    } reg;
} dpu_rdma_path_fbc_cfg_t;
/**
  * @union       dpu_rdma_path_layer_mode_t
  * @address     0x0058
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int layer_mode :  1; /* RW, reset: 0x0, 1：AFBC \n0：RAW */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_rdma_path_layer_mode_t;
/**
  * @union       dpu_rdma_path_ohdr_pxl_t
  * @address     0x005c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int afbc_ohdr_pixel : 32; /* RW, reset: 0x00000000, 在afbc 0hdr时，对应superblock解码输出固定的纯色像素值；默认为全0的纯黑图；\ndebug场景时可配置非0值；如配置非0值，需要关闭roi使能； */
    } reg;
} dpu_rdma_path_ohdr_pxl_t;
/**
  * @union       dpu_rdma_path_l_ena_cfg_t
  * @address     0x0070
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int left_ext_roi0_ena :  1; /* RW, reset: 0x0, left exclusive roi0 enable */
        unsigned int left_ext_roi1_ena :  1; /* RW, reset: 0x0, left exclusive roi1 enable */
        unsigned int left_rot_mode     :  2; /* RW, reset: 0x0, 0: 0-degree ;                             \n1: 90-degree;\n2:180-degree; \n3:270-degree;                                            \nNOTE: afbc and offline raw layer can support any rotate angle,but online raw cannot support 90 and 270-degree rotate.                                      offline 90/270 rotate supported. */
        unsigned int left_flip_mode    :  2; /* RW, reset: 0x0, 0: no-flip;\n1: h-flip ;\n2: v_flip ;\n3: hv_flip  ; */
        unsigned int reserved_0        : 26; /* NA, reserved */
    } reg;
} dpu_rdma_path_l_ena_cfg_t;
/**
  * @union       dpu_rdma_path_lcmpsr_y_offset_t
  * @address     0x0074
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int left_cmpsr_y_offset : 16; /* RW, reset: 0x0000, the left layer of y_offset/coordinate of layer within compsed image */
        unsigned int reserved_0          : 16; /* NA, reserved */
    } reg;
} dpu_rdma_path_lcmpsr_y_offset_t;
/**
  * @union       dpu_rdma_path_lroi0_x_cfg_t
  * @address     0x0078
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int left_ext_roi0_start_x : 16; /* RW, reset: 0x0000, start x position of exclusive-ROI0 for the left layer, should be >= left_bbox_start_x */
        unsigned int left_ext_roi0_end_x   : 16; /* RW, reset: 0x0000, end x position of exclusive-ROI0 for the left layer, should be <= left_bbox_end_x */
    } reg;
} dpu_rdma_path_lroi0_x_cfg_t;
/**
  * @union       dpu_rdma_path_lroi0_y_cfg_t
  * @address     0x007c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int left_ext_roi0_start_y : 16; /* RW, reset: 0x0000, start y position of exclusive-ROI0 for the left layer, should be >= left_bbox_start_y */
        unsigned int left_ext_roi0_end_y   : 16; /* RW, reset: 0x0000, end y position of exclusive-ROI0 for the left layer, should be <= left_bbox_end_y */
    } reg;
} dpu_rdma_path_lroi0_y_cfg_t;
/**
  * @union       dpu_rdma_path_lroi1_x_cfg_t
  * @address     0x0080
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int left_ext_roi1_start_x : 16; /* RW, reset: 0x0000, start x position of exclusive-ROI1 for the left layer, should be >= left_bbox_start_x */
        unsigned int left_ext_roi1_end_x   : 16; /* RW, reset: 0x0000, end x position of exclusive-ROI1 for the left layer, should be <= left_bbox_end_x */
    } reg;
} dpu_rdma_path_lroi1_x_cfg_t;
/**
  * @union       dpu_rdma_path_lroi1_y_cfg_t
  * @address     0x0084
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int left_ext_roi1_start_y : 16; /* RW, reset: 0x0000, start y position of exclusive-ROI1 for the left layer, should be >= left_bbox_start_y */
        unsigned int left_ext_roi1_end_y   : 16; /* RW, reset: 0x0000, end y position of exclusive-ROI1 for the left layer, should be <= left_bbox_end_y */
    } reg;
} dpu_rdma_path_lroi1_y_cfg_t;
/**
  * @union       dpu_rdma_path_lbase_adr0_l_t
  * @address     0x0088
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int left_base_addr0_low : 32; /* RW, reset: 0x00000000, the low 32-bit of base addr0:          AFBC:header base address;                              RAW: the 1st component pixel base addr, YUV-3plane Y base addr.                       \nlow+high为虚拟地址的base_addr，默认使用39bit；\n在video slice mode下，对于video slice的变化，不管地址有没有变化，一定要配置一下该寄存器，需要检测到它的变化才会重新启动 */
    } reg;
} dpu_rdma_path_lbase_adr0_l_t;
/**
  * @union       dpu_rdma_path_lbase_adr0_h_t
  * @address     0x008c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int left_base_addr0_high : 12; /* RW, reset: 0x000, the high 12-bit of base addr0:           AFBC:header base address;                              RAW: the 1st component pixel base addr, YUV-3plane Y base addr. */
        unsigned int reserved_0           : 20; /* NA, reserved */
    } reg;
} dpu_rdma_path_lbase_adr0_h_t;
/**
  * @union       dpu_rdma_path_lbase_adr1_l_t
  * @address     0x0090
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int left_base_addr1_low : 32; /* RW, reset: 0x00000000, the low 32-bit of base addr1:        \nAFBC:not used;                            \nRAW: the 2nd component pixel base addr, YUV-3plane U base addr. */
    } reg;
} dpu_rdma_path_lbase_adr1_l_t;
/**
  * @union       dpu_rdma_path_lbase_adr1_h_t
  * @address     0x0094
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int left_base_addr1_high : 12; /* RW, reset: 0x000, the high 12-bit of base addr1:         \nAFBC:not used;                                             RAW: the 2nd component pixel base addr, YUV-3plane U base addr. */
        unsigned int reserved_0           : 20; /* NA, reserved */
    } reg;
} dpu_rdma_path_lbase_adr1_h_t;
/**
  * @union       dpu_rdma_path_lbase_adr2_l_t
  * @address     0x0098
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int left_base_addr2_low : 32; /* RW, reset: 0x00000000, the low 32-bit of base addr2:                             AFBC:not used;                                                     RAW: the 3rd component pixel base addr, YUV-3plane V base addr. */
    } reg;
} dpu_rdma_path_lbase_adr2_l_t;
/**
  * @union       dpu_rdma_path_lbase_adr2_h_t
  * @address     0x009c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int left_base_addr2_high : 12; /* RW, reset: 0x000, the high 12-bit of base addr2:                      AFBC:not used;                                            RAW: the 3rd component pixel base addr, YUV-3plane V base addr. */
        unsigned int reserved_0           : 20; /* NA, reserved */
    } reg;
} dpu_rdma_path_lbase_adr2_h_t;
/**
  * @union       dpu_rdma_path_l_stride_t
  * @address     0x00a0
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int left_rdma_stride0 : 16; /* RW, reset: 0x0000, the read dma stride for the 1st componet--Y \n需要约束到16byte对齐\n仅raw格式下需要配置，fbc格式下不需要配置 */
        unsigned int left_rdma_stride1 : 16; /* RW, reset: 0x0000, the read dma stride for the 1st componet--uv \n需要约束到16byte对齐\n仅raw格式下需要配置，fbc格式下不需要配置 */
    } reg;
} dpu_rdma_path_l_stride_t;
/**
  * @union       dpu_rdma_path_l_img_ratio_t
  * @address     0x00a4
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int left_img_width  : 16; /* RW, reset: 0x0000, left imag width\nafbc情况下需要配置原图像尺寸，raw情况下不需要配置；\npixel format在yuv的时候img_width和img_height需要2对齐 */
        unsigned int left_img_height : 16; /* RW, reset: 0x0000, left imag height\nafbc情况下需要配置原图像尺寸，raw情况下不需要配置；\npixel format在yuv的时候img_width和img_height需要2对齐 */
    } reg;
} dpu_rdma_path_l_img_ratio_t;
/**
  * @union       dpu_rdma_path_l_bbox_xpos_t
  * @address     0x00a8
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int left_bbox_start_x : 16; /* RW, reset: 0x0000, start x position of crop area for the left layer */
        unsigned int left_bbox_end_x   : 16; /* RW, reset: 0x0000, end x position of crop area for the left layer */
    } reg;
} dpu_rdma_path_l_bbox_xpos_t;
/**
  * @union       dpu_rdma_path_l_bbox_ypos_t
  * @address     0x00ac
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int left_bbox_start_y : 16; /* RW, reset: 0x0000, start y position of crop area for the left layer */
        unsigned int left_bbox_end_y   : 16; /* RW, reset: 0x0000, end y position of crop area for the left layer */
    } reg;
} dpu_rdma_path_l_bbox_ypos_t;
/**
  * @union       dpu_rdma_path_r_ena_cfg_t
  * @address     0x00c0
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int right_ext_roi0_ena :  1; /* RW, reset: 0x0, right exclusive roi0 enable */
        unsigned int right_ext_roi1_ena :  1; /* RW, reset: 0x0, right exclusive roi1 enable */
        unsigned int right_rot_mode     :  2; /* RW, reset: 0x0, 0: 0-degree ;                                         \n1: 90-degree;                                   \n2:180-degree;                            \n3:270-degree;                                           \nNOTE: afbc and offline raw layer can support any rotate angle,but online raw cannot support 90 and 270-degree rotate.  left-right share rdma chnl not supported for offline raw 90/270 rotation. */
        unsigned int right_flip_mode    :  2; /* RW, reset: 0x0, 0: no-flip ;\n1: h-flip   ;\n2: v_flip   ;\n3: hv_flip ; */
        unsigned int is_two_layers      :  1; /* RW, reset: 0x0, 1: rdma channel shared by 2 hor layers;\n0: only one layer */
        unsigned int reserved_0         : 25; /* NA, reserved */
    } reg;
} dpu_rdma_path_r_ena_cfg_t;
/**
  * @union       dpu_rdma_path_rcmpsr_y_offset_t
  * @address     0x00c4
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int right_cmpsr_y_offset : 16; /* RW, reset: 0x0000, the right layer of y_offset/coordinate of layer within compsed image */
        unsigned int reserved_0           : 16; /* NA, reserved */
    } reg;
} dpu_rdma_path_rcmpsr_y_offset_t;
/**
  * @union       dpu_rdma_path_rroi0_x_cfg_t
  * @address     0x00c8
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int right_ext_roi0_start_x : 16; /* RW, reset: 0x0000, start x position of exclusive-ROI0 for the right layer, should be >= right_bbox_start_x */
        unsigned int right_ext_roi0_end_x   : 16; /* RW, reset: 0x0000, end x position of exclusive-ROI0 for the right layer, should be <= right_bbox_end_x */
    } reg;
} dpu_rdma_path_rroi0_x_cfg_t;
/**
  * @union       dpu_rdma_path_rroi0_y_cfg_t
  * @address     0x00cc
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int right_ext_roi0_start_y : 16; /* RW, reset: 0x0000, start y position of exclusive-ROI0 for the right layer, should be >= right_bbox_start_y */
        unsigned int right_ext_roi0_end_y   : 16; /* RW, reset: 0x0000, end y position of exclusive-ROI0 for the right layer, should be <= right_bbox_end_y */
    } reg;
} dpu_rdma_path_rroi0_y_cfg_t;
/**
  * @union       dpu_rdma_path_rroi1_x_cfg_t
  * @address     0x00d0
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int right_ext_roi1_start_x : 16; /* RW, reset: 0x0000, start x position of exclusive-ROI1 for the right layer, should be >= right_bbox_start_x */
        unsigned int right_ext_roi1_end_x   : 16; /* RW, reset: 0x0000, end x position of exclusive-ROI1 for the right layer, should be <= right_bbox_end_x */
    } reg;
} dpu_rdma_path_rroi1_x_cfg_t;
/**
  * @union       dpu_rdma_path_rroi1_y_cfg_t
  * @address     0x00d4
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int right_ext_roi1_start_y : 16; /* RW, reset: 0x0000, start y position of exclusive-ROI1 for the right layer, should be >= right_bbox_start_y */
        unsigned int right_ext_roi1_end_y   : 16; /* RW, reset: 0x0000, end y position of exclusive-ROI1 for the right layer, should be <= right_bbox_end_y */
    } reg;
} dpu_rdma_path_rroi1_y_cfg_t;
/**
  * @union       dpu_rdma_path_rbase_adr0_l_t
  * @address     0x00d8
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int right_base_addr0_low : 32; /* RW, reset: 0x00000000, the low 32-bit of base addr0:        \nAFBC:header base address;                              RAW: the 1st component pixel base addr, YUV-3plane Y base addr. */
    } reg;
} dpu_rdma_path_rbase_adr0_l_t;
/**
  * @union       dpu_rdma_path_rbase_adr0_h_t
  * @address     0x00dc
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int right_base_addr0_high : 12; /* RW, reset: 0x000, the high 12-bit of base addr0:     \nAFBC:header base address;                              RAW: the 1st component pixel base addr, YUV-3plane Y base addr. */
        unsigned int reserved_0            : 20; /* NA, reserved */
    } reg;
} dpu_rdma_path_rbase_adr0_h_t;
/**
  * @union       dpu_rdma_path_rbase_adr1_l_t
  * @address     0x00e0
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int right_base_addr1_low : 32; /* RW, reset: 0x00000000, the low 32-bit of base addr1:        \nAFBC: not used;\nRAW: the 2nd component pixel base addr, YUV-3plane U base addr. */
    } reg;
} dpu_rdma_path_rbase_adr1_l_t;
/**
  * @union       dpu_rdma_path_rbase_adr1_h_t
  * @address     0x00e4
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int right_base_addr1_high : 12; /* RW, reset: 0x000, the high 12-bit of base addr1:      \nAFBC:not used;\nRAW: the 2nd component pixel base addr, YUV-3plane U base addr. */
        unsigned int reserved_0            : 20; /* NA, reserved */
    } reg;
} dpu_rdma_path_rbase_adr1_h_t;
/**
  * @union       dpu_rdma_path_rbase_adr2_l_t
  * @address     0x00e8
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int right_base_addr2_low : 32; /* RW, reset: 0x00000000, the low 32-bit of base addr2:            \nAFBC:not used;\nRAW: the 3rd component pixel base addr, YUV-3plane V base addr. */
    } reg;
} dpu_rdma_path_rbase_adr2_l_t;
/**
  * @union       dpu_rdma_path_rbase_adr2_h_t
  * @address     0x00ec
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int right_base_addr2_high : 12; /* RW, reset: 0x000, the high 12-bit of base addr2:         \nAFBC:not used;\nRAW: the 3rd component pixel base addr, YUV-3plane V base addr. */
        unsigned int reserved_0            : 20; /* NA, reserved */
    } reg;
} dpu_rdma_path_rbase_adr2_h_t;
/**
  * @union       dpu_rdma_path_r_stride_t
  * @address     0x00f0
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int right_rdma_stride0 : 16; /* RW, reset: 0x0000, the read dma stride for the 1st componet--Y */
        unsigned int right_rdma_stride1 : 16; /* RW, reset: 0x0000, the read dma stride for the 1st componet--uv */
    } reg;
} dpu_rdma_path_r_stride_t;
/**
  * @union       dpu_rdma_path_r_img_ratio_t
  * @address     0x00f4
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int right_img_width  : 16; /* RW, reset: 0x0000, right imag width */
        unsigned int right_img_height : 16; /* RW, reset: 0x0000, right imag height */
    } reg;
} dpu_rdma_path_r_img_ratio_t;
/**
  * @union       dpu_rdma_path_r_bbox_xpos_t
  * @address     0x00f8
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int right_bbox_start_x : 16; /* RW, reset: 0x0000, start x position of crop area for the right layer */
        unsigned int right_bbox_end_x   : 16; /* RW, reset: 0x0000, end x position of crop area for the right layer */
    } reg;
} dpu_rdma_path_r_bbox_xpos_t;
/**
  * @union       dpu_rdma_path_r_bbox_ypos_t
  * @address     0x00fc
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int right_bbox_start_y : 16; /* RW, reset: 0x0000, start y position of crop area for the right layer */
        unsigned int right_bbox_end_y   : 16; /* RW, reset: 0x0000, end y position of crop area for the right layer */
    } reg;
} dpu_rdma_path_r_bbox_ypos_t;
/**
  * @union       dpu_rdma_path_lbuf_cfg0_t
  * @address     0x0110
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0      : 28; /* NA, Reserved */
        unsigned int lbuf_rdma_en    :  1; /* RW, reset: 0x0, 1: rdma_path enable;\n0: rdma_path disable; */
        unsigned int line_num_by_sw  :  1; /* RW, reset: 0x0, the fbc dec line num decided by sw. */
        unsigned int sw_dec_line_num :  2; /* RW, reset: 0x0, afbc dec line number by sw. */
    } reg;
} dpu_rdma_path_lbuf_cfg0_t;
/**
  * @union       dpu_rdma_path_rlbuf_cfg_t
  * @address     0x0114
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int right_lbuf_mem_size : 16; /* RW, reset: 0x0000, memory size for raw right layer,YUV420-2/3 plane equals to Y-space; */
        unsigned int reserved_0          : 16; /* NA, reserved */
    } reg;
} dpu_rdma_path_rlbuf_cfg_t;
/**
  * @union       dpu_rdma_path_llbuf_cfg_t
  * @address     0x0118
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int left_lbuf_mem_size : 16; /* RW, reset: 0x0000, memory size for raw left layer, YUV420-2/3 plane equals to Y-space; */
        unsigned int reserved_0         : 16; /* NA, reserved */
    } reg;
} dpu_rdma_path_llbuf_cfg_t;
/**
  * @union       dpu_rdma_path_lbuf_mem_cfg_t
  * @address     0x011c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int lbuf_mem_size  : 16; /* RW, reset: 0x0000, lbuf mem size for this path;\nfor even path: >=0 && <=4096; and：lbuf_base_addr + lbuf_mem_size <=4096;\nfor odd path: >=0 && <=8192; and：lbuf_base_addr + lbuf_mem_size <=8192; */
        unsigned int lbuf_base_addr : 16; /* RW, reset: 0x0000, lbuf base addr for this path;\nfor even path: >=0 && <=4095;\nfor odd path: >=0 && <=8191; */
    } reg;
} dpu_rdma_path_lbuf_mem_cfg_t;
/**
  * @union       dpu_rdma_path_nsaid_cfg_t
  * @address     0x0130
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int nsaid_sel  :  1; /* RW, reset: 0x0, NSAID 安全建全值选择，硬件内部赋值固定值。\n[0] 为0，硬件选择固定的非安全值\n      为1，硬件选择固定的安全值(此值由SOC规划，硬件实现，软件不关系配置为多少)\n[31:1] rsvd 禁止配置，保持默认值0 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_rdma_path_nsaid_cfg_t;
/**
  * @union       dpu_rdma_path_dbg_en_t
  * @address     0x0140
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rcmd_count_en :  1; /* RW, reset: 0x0, RDMA CMD count en \n1:使能rdma发送指令和urgent时发送指令的统计\n0：disable 统计功能\n从1配置为0时，立即促使寄存器已经统计的指令和urgent指令数目 */
        unsigned int reserved_0    : 31; /* NA, reserved */
    } reg;
} dpu_rdma_path_dbg_en_t;
/**
  * @union       dpu_rdma_path_l_alpha_cfg0_t
  * @address     0x0200
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int left_alpha0 : 10; /* RW, reset: 0x000, left layer alpha0, only 8bit active */
        unsigned int reserved_0  :  6; /* NA, Reserved */
        unsigned int left_alpha1 : 10; /* RW, reset: 0x055, left layer alpha1, only 8bit active */
        unsigned int reserved_1  :  6; /* NA, reserved */
    } reg;
} dpu_rdma_path_l_alpha_cfg0_t;
/**
  * @union       dpu_rdma_path_l_alpha_cfg1_t
  * @address     0x0204
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int left_alpha2 : 10; /* RW, reset: 0x0aa, left layer alpha2, only 8bit active */
        unsigned int reserved_0  :  6; /* NA, Reserved */
        unsigned int left_alpha3 : 10; /* RW, reset: 0x0ff, left layer alpha3, only 8bit active */
        unsigned int reserved_1  :  6; /* NA, reserved */
    } reg;
} dpu_rdma_path_l_alpha_cfg1_t;
/**
  * @union       dpu_rdma_path_r_alpha_cfg0_t
  * @address     0x0208
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int right_alpha0 : 10; /* RW, reset: 0x000, right alpha0, only 8bit active */
        unsigned int reserved_0   :  6; /* NA, Reserved */
        unsigned int right_alpha1 : 10; /* RW, reset: 0x055, right alpha1, only 8bit active */
        unsigned int reserved_1   :  6; /* NA, reserved */
    } reg;
} dpu_rdma_path_r_alpha_cfg0_t;
/**
  * @union       dpu_rdma_path_r_alpha_cfg1_t
  * @address     0x020c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int right_alpha2 : 10; /* RW, reset: 0x0aa, right alpha2, only 8bit active */
        unsigned int reserved_0   :  6; /* NA, Reserved */
        unsigned int right_alpha3 : 10; /* RW, reset: 0x0ff, right alpha3, only 8bit active */
        unsigned int reserved_1   :  6; /* NA, reserved */
    } reg;
} dpu_rdma_path_r_alpha_cfg1_t;
/**
  * @union       dpu_rdma_path_m_ctap_cfg0_t
  * @address     0x0210
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_ncoeftap4_0 : 10; /* RW, reset: 0x048, m_nCoefTap4[0] for yuv420to422 hor intp */
        unsigned int reserved_0    :  6; /* NA, Reserved */
        unsigned int m_ncoeftap4_1 : 10; /* RW, reset: 0x071, m_nCoefTap4[1] for yuv420to422 hor intp */
        unsigned int reserved_1    :  6; /* NA, reserved */
    } reg;
} dpu_rdma_path_m_ctap_cfg0_t;
/**
  * @union       dpu_rdma_path_m_ctap_cfg1_t
  * @address     0x0214
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_ncoeftap4_2 : 10; /* RW, reset: 0x048, m_nCoefTap4[2] for yuv420to422 hor intp */
        unsigned int reserved_0    :  6; /* NA, Reserved */
        unsigned int m_ncoeftap4_3 : 10; /* RW, reset: 0x020, m_nCoefTap4[3] for yuv420to422 hor intp */
        unsigned int reserved_1    :  6; /* NA, reserved */
    } reg;
} dpu_rdma_path_m_ctap_cfg1_t;
/**
  * @union       dpu_rdma_path_m_ctap_cfg2_t
  * @address     0x0218
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_ncoeftap4_4 : 10; /* RW, reset: 0x060, m_nCoefTap4[4] for yuv420to422 hor intp */
        unsigned int reserved_0    :  6; /* NA, Reserved */
        unsigned int m_ncoeftap4_5 : 10; /* RW, reset: 0x060, m_nCoefTap4[5] for yuv420to422 hor intp */
        unsigned int reserved_1    :  6; /* NA, reserved */
    } reg;
} dpu_rdma_path_m_ctap_cfg2_t;
/**
  * @union       dpu_rdma_path_m_ctap_cfg3_t
  * @address     0x021c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int m_ncoeftap2_0 : 10; /* RW, reset: 0x100, m_nCoefTap2[0] for yuv420to422 hor intp */
        unsigned int reserved_0    :  6; /* NA, Reserved */
        unsigned int m_ncoeftap2_1 : 10; /* RW, reset: 0x080, m_nCoefTap2[1] for yuv420to422 hor intp */
        unsigned int reserved_1    :  6; /* NA, reserved */
    } reg;
} dpu_rdma_path_m_ctap_cfg3_t;
/**
  * @union       dpu_rdma_path_qos_level_t
  * @address     0x0220
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int obuf_arqos_lvl0 :  4; /* RW, reset: 0x4, primary arqos_lvl0 by obuf level, if sw arqos ena,\nobuf_arqos_lvl0 will be used */
        unsigned int obuf_arqos_lvl1 :  4; /* RW, reset: 0x6, primary arqos_lvl1 by obuf level */
        unsigned int obuf_arqos_lvl2 :  4; /* RW, reset: 0x8, primary arqos_lvl2 by obuf level */
        unsigned int obuf_arqos_lvl3 :  4; /* RW, reset: 0xa, primary arqos_lvl3 by obuf level */
        unsigned int rdma_arqos_lvl0 :  4; /* RW, reset: 0x0, secondary arqos_lvl0 by rdma level */
        unsigned int rdma_arqos_lvl1 :  4; /* RW, reset: 0x0, secondary arqos_lvl1 by rdma level */
        unsigned int rdma_arqos_lvl2 :  4; /* RW, reset: 0x0, secondary arqos_lvl2 by rdma level */
        unsigned int rdma_arqos_lvl3 :  4; /* RW, reset: 0x0, secondary arqos_lvl3 by rdma level */
    } reg;
} dpu_rdma_path_qos_level_t;
/**
  * @union       dpu_rdma_path_qos_cfg0_t
  * @address     0x0224
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_qos_up0   :  8; /* RW, reset: 0x04, rdma level threshold up0, unit 1/8 line */
        unsigned int rdma_qos_down0 :  8; /* RW, reset: 0x02, rdma level threshold down0, unit 1/8 line */
        unsigned int rdma_qos_up1   :  8; /* RW, reset: 0x08, rdma level threshold up1, unit 1/8 line */
        unsigned int rdma_qos_down1 :  8; /* RW, reset: 0x06, rdma level threshold down1, unit 1/8 line */
    } reg;
} dpu_rdma_path_qos_cfg0_t;
/**
  * @union       dpu_rdma_path_qos_cfg1_t
  * @address     0x0228
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_qos_up2   :  8; /* RW, reset: 0x0c, rdma level threshold up2, unit 1/8 line */
        unsigned int rdma_qos_down2 :  8; /* RW, reset: 0x0a, rdma level threshold down2, unit 1/8 line */
        unsigned int rdma_qos_up3   :  8; /* RW, reset: 0x10, rdma level threshold up3, unit 1/8 line */
        unsigned int rdma_qos_down3 :  8; /* RW, reset: 0x0e, rdma level threshold down3, unit 1/8 line */
    } reg;
} dpu_rdma_path_qos_cfg1_t;
/**
  * @union       dpu_rdma_path_urgent_level_t
  * @address     0x022c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_urgent_up   :  8; /* RW, reset: 0x08, rdma level threshold up for urgent, unit 1/8 line */
        unsigned int rdma_urgent_down :  8; /* RW, reset: 0x04, rdma level threshold down for urgent, unit 1/8 line */
        unsigned int rdma_urgent_en   :  1; /* RW, reset: 0x0, rdma_urgent_en为0表示不看rdma_path的urgent； */
        unsigned int reserved_0       :  7; /* NA, Reserved */
        unsigned int rdma_qos_max     :  4; /* RW, reset: 0xb, rdma_qos限幅，默认值为11； */
        unsigned int reserved_1       :  4; /* NA, reserved */
    } reg;
} dpu_rdma_path_urgent_level_t;
/**
  * @union       dpu_rdma_path_urgen_cfg_t
  * @address     0x0230
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sw_qos_en    :  1; /* RW, reset: 0x0, arqos by software set, if sw_qos_en, arqos=obuf_arqos0 */
        unsigned int sw_urgent_en :  1; /* RW, reset: 0x0, urgent by software set */
        unsigned int sw_urgent    :  1; /* RW, reset: 0x0, software urgent set */
        unsigned int reserved_0   : 29; /* NA, reserved */
    } reg;
} dpu_rdma_path_urgen_cfg_t;
/**
  * @union       dpu_rdma_path_rdma_dbg_int_int_raw_t
  * @address     0x0240
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x240:rdma_dbg_int_raw,W1C，复位值为0 0x244:rdma_dbg_int_force,W1P，复位值为0 0x248:rdma_dbg_int_mask,RW，复位值为1 0x24c:rdma_dbg_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Raw status Register\n set when event \n clear raw when write 1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_mmu_tlb_miss_raw    :  1; /* W1C, reset: 0x0, mmu出现tlb_miss raw, default 0 */
        unsigned int rdma_mmu_tbu_err_raw     :  1; /* W1C, reset: 0x0, mmu实取地址超过了tbu_size表示的范围 raw, default 0 */
        unsigned int rdma_mmu_timeout_raw     :  1; /* W1C, reset: 0x0, 在debug时钟开启情况下，DMMU出现axi总线返回超过了阈值 raw, default 0 */
        unsigned int rdma_mmu_rsp_err_raw     :  1; /* W1C, reset: 0x0, DMMU出现axi总线返回resp err raw, default 0 */
        unsigned int rdma_arb_timeout_raw     :  1; /* W1C, reset: 0x0, arb通过总线读取数据timeout raw, default 0 */
        unsigned int rdma_arb_rsp_err_raw     :  1; /* W1C, reset: 0x0, arb通过总线返回resp err raw, default 0 */
        unsigned int rdma_mem_conflict_raw    :  1; /* W1C, reset: 0x0, rdma_mem_conflict；memory配置异常会一直拉高；\n偶数path的mem_conflict表示lbuf[rdma_idx/2]对应overlap；(3个rdma同时访问该块lbuf)\n奇数path的mem_conflict表示lbuf[rdma_idx/2]对应overshare状态；(rdma分配地址空间在该块lbuf上有交叠) raw, default 0 */
        unsigned int ly_mem_size_err_raw      :  1; /* W1C, reset: 0x0, fbc/raw模式下memory配置异常会一直拉高 raw, default 0 */
        unsigned int rdma_eof0_raw            :  1; /* W1C, reset: 0x0, left layer rdma处理一帧结束标识 raw, default 0 */
        unsigned int rdma_eof1_raw            :  1; /* W1C, reset: 0x0, right layer rdma处理一帧结束标识 raw, default 0 */
        unsigned int ly0_out_eof_pos_raw      :  1; /* W1C, reset: 0x0, left layer rdma输出一帧结束标识 raw, default 0 */
        unsigned int ly1_out_eof_pos_raw      :  1; /* W1C, reset: 0x0, right layer rdma输出一帧结束标识 raw, default 0 */
        unsigned int fbcdec_eof0_raw          :  1; /* W1C, reset: 0x0, left layer rdma内部fbcdec处理一帧结束标识 raw, default 0 */
        unsigned int fbcdec_eof1_raw          :  1; /* W1C, reset: 0x0, right layer rdma内部fbcdec处理一帧结束标识 raw, default 0 */
        unsigned int fbcdec_err0_raw          :  1; /* W1C, reset: 0x0, left layer rdma内部fbcdec解码错误中断 raw, default 0 */
        unsigned int fbcdec_err1_raw          :  1; /* W1C, reset: 0x0, right layer rdma内部fbcdec解码错误中断 raw, default 0 */
        unsigned int ly0_out_eof_raw          :  1; /* W1C, reset: 0x0, left layer rdma输出一帧结束标识 raw, default 0 */
        unsigned int ly1_out_eof_raw          :  1; /* W1C, reset: 0x0, right layer rdma输出一帧结束标识 raw, default 0 */
        unsigned int rdma_start_raw           :  1; /* W1C, reset: 0x0, rdma开始处理的标志 raw, default 0 */
        unsigned int rdma_slice_req_done_raw  :  1; /* W1C, reset: 0x0, 仅切slice时使用，表示slice done raw, default 0 */
        unsigned int slice_restart_raw        :  1; /* W1C, reset: 0x0, 仅切slice时使用，表示每个slice开始 raw, default 0 */
        unsigned int rdma_urgent_raw          :  1; /* W1C, reset: 0x0, 表示urgent raw, default 0 */
        unsigned int rdma_mmu_va_mismatch_raw :  1; /* W1C, reset: 0x0, DMMU实取和预期地址无法匹配，触发va_mismatch中断 raw, default 0 */
        unsigned int sw_mem_size_err_raw      :  1; /* W1C, reset: 0x0, sw_mem_size_error,dec_line_num by sw,but mem size \ncannot meet dec_line_num required size raw, default 0 */
        unsigned int reserved_0               :  8; /* NA, reserved */
    } reg;
} dpu_rdma_path_rdma_dbg_int_int_raw_t;
/**
  * @union       dpu_rdma_path_rdma_dbg_int_int_force_t
  * @address     0x0244
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x240:rdma_dbg_int_raw,W1C，复位值为0 0x244:rdma_dbg_int_force,W1P，复位值为0 0x248:rdma_dbg_int_mask,RW，复位值为1 0x24c:rdma_dbg_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Force Register\n for SW debug use \n write 1 set raw
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_mmu_tlb_miss_raw    :  1; /* W1S, reset: 0x0, mmu出现tlb_miss force, write 1 set, debug use */
        unsigned int rdma_mmu_tbu_err_raw     :  1; /* W1S, reset: 0x0, mmu实取地址超过了tbu_size表示的范围 force, write 1 set, debug use */
        unsigned int rdma_mmu_timeout_raw     :  1; /* W1S, reset: 0x0, 在debug时钟开启情况下，DMMU出现axi总线返回超过了阈值 force, write 1 set, debug use */
        unsigned int rdma_mmu_rsp_err_raw     :  1; /* W1S, reset: 0x0, DMMU出现axi总线返回resp err force, write 1 set, debug use */
        unsigned int rdma_arb_timeout_raw     :  1; /* W1S, reset: 0x0, arb通过总线读取数据timeout force, write 1 set, debug use */
        unsigned int rdma_arb_rsp_err_raw     :  1; /* W1S, reset: 0x0, arb通过总线返回resp err force, write 1 set, debug use */
        unsigned int rdma_mem_conflict_raw    :  1; /* W1S, reset: 0x0, rdma_mem_conflict；memory配置异常会一直拉高；\n偶数path的mem_conflict表示lbuf[rdma_idx/2]对应overlap；(3个rdma同时访问该块lbuf)\n奇数path的mem_conflict表示lbuf[rdma_idx/2]对应overshare状态；(rdma分配地址空间在该块lbuf上有交叠) force, write 1 set, debug use */
        unsigned int ly_mem_size_err_raw      :  1; /* W1S, reset: 0x0, fbc/raw模式下memory配置异常会一直拉高 force, write 1 set, debug use */
        unsigned int rdma_eof0_raw            :  1; /* W1S, reset: 0x0, left layer rdma处理一帧结束标识 force, write 1 set, debug use */
        unsigned int rdma_eof1_raw            :  1; /* W1S, reset: 0x0, right layer rdma处理一帧结束标识 force, write 1 set, debug use */
        unsigned int ly0_out_eof_pos_raw      :  1; /* W1S, reset: 0x0, left layer rdma输出一帧结束标识 force, write 1 set, debug use */
        unsigned int ly1_out_eof_pos_raw      :  1; /* W1S, reset: 0x0, right layer rdma输出一帧结束标识 force, write 1 set, debug use */
        unsigned int fbcdec_eof0_raw          :  1; /* W1S, reset: 0x0, left layer rdma内部fbcdec处理一帧结束标识 force, write 1 set, debug use */
        unsigned int fbcdec_eof1_raw          :  1; /* W1S, reset: 0x0, right layer rdma内部fbcdec处理一帧结束标识 force, write 1 set, debug use */
        unsigned int fbcdec_err0_raw          :  1; /* W1S, reset: 0x0, left layer rdma内部fbcdec解码错误中断 force, write 1 set, debug use */
        unsigned int fbcdec_err1_raw          :  1; /* W1S, reset: 0x0, right layer rdma内部fbcdec解码错误中断 force, write 1 set, debug use */
        unsigned int ly0_out_eof_raw          :  1; /* W1S, reset: 0x0, left layer rdma输出一帧结束标识 force, write 1 set, debug use */
        unsigned int ly1_out_eof_raw          :  1; /* W1S, reset: 0x0, right layer rdma输出一帧结束标识 force, write 1 set, debug use */
        unsigned int rdma_start_raw           :  1; /* W1S, reset: 0x0, rdma开始处理的标志 force, write 1 set, debug use */
        unsigned int rdma_slice_req_done_raw  :  1; /* W1S, reset: 0x0, 仅切slice时使用，表示slice done force, write 1 set, debug use */
        unsigned int slice_restart_raw        :  1; /* W1S, reset: 0x0, 仅切slice时使用，表示每个slice开始 force, write 1 set, debug use */
        unsigned int rdma_urgent_raw          :  1; /* W1S, reset: 0x0, 表示urgent force, write 1 set, debug use */
        unsigned int rdma_mmu_va_mismatch_raw :  1; /* W1S, reset: 0x0, DMMU实取和预期地址无法匹配，触发va_mismatch中断 force, write 1 set, debug use */
        unsigned int sw_mem_size_err_raw      :  1; /* W1S, reset: 0x0, sw_mem_size_error,dec_line_num by sw,but mem size \ncannot meet dec_line_num required size force, write 1 set, debug use */
        unsigned int reserved_0               :  8; /* NA, reserved */
    } reg;
} dpu_rdma_path_rdma_dbg_int_int_force_t;
/**
  * @union       dpu_rdma_path_rdma_dbg_int_int_mask_t
  * @address     0x0248
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x240:rdma_dbg_int_raw,W1C，复位值为0 0x244:rdma_dbg_int_force,W1P，复位值为0 0x248:rdma_dbg_int_mask,RW，复位值为1 0x24c:rdma_dbg_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-Mask Register\n1: int off\n0: int open\n default 1, int off
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_mmu_tlb_miss_mask    :  1; /* RW, reset: 0x1, mmu出现tlb_miss mask, default 1, int off */
        unsigned int rdma_mmu_tbu_err_mask     :  1; /* RW, reset: 0x1, mmu实取地址超过了tbu_size表示的范围 mask, default 1, int off */
        unsigned int rdma_mmu_timeout_mask     :  1; /* RW, reset: 0x1, 在debug时钟开启情况下，DMMU出现axi总线返回超过了阈值 mask, default 1, int off */
        unsigned int rdma_mmu_rsp_err_mask     :  1; /* RW, reset: 0x1, DMMU出现axi总线返回resp err mask, default 1, int off */
        unsigned int rdma_arb_timeout_mask     :  1; /* RW, reset: 0x1, arb通过总线读取数据timeout mask, default 1, int off */
        unsigned int rdma_arb_rsp_err_mask     :  1; /* RW, reset: 0x1, arb通过总线返回resp err mask, default 1, int off */
        unsigned int rdma_mem_conflict_mask    :  1; /* RW, reset: 0x1, rdma_mem_conflict；memory配置异常会一直拉高；\n偶数path的mem_conflict表示lbuf[rdma_idx/2]对应overlap；(3个rdma同时访问该块lbuf)\n奇数path的mem_conflict表示lbuf[rdma_idx/2]对应overshare状态；(rdma分配地址空间在该块lbuf上有交叠) mask, default 1, int off */
        unsigned int ly_mem_size_err_mask      :  1; /* RW, reset: 0x1, fbc/raw模式下memory配置异常会一直拉高 mask, default 1, int off */
        unsigned int rdma_eof0_mask            :  1; /* RW, reset: 0x1, left layer rdma处理一帧结束标识 mask, default 1, int off */
        unsigned int rdma_eof1_mask            :  1; /* RW, reset: 0x1, right layer rdma处理一帧结束标识 mask, default 1, int off */
        unsigned int ly0_out_eof_pos_mask      :  1; /* RW, reset: 0x1, left layer rdma输出一帧结束标识 mask, default 1, int off */
        unsigned int ly1_out_eof_pos_mask      :  1; /* RW, reset: 0x1, right layer rdma输出一帧结束标识 mask, default 1, int off */
        unsigned int fbcdec_eof0_mask          :  1; /* RW, reset: 0x1, left layer rdma内部fbcdec处理一帧结束标识 mask, default 1, int off */
        unsigned int fbcdec_eof1_mask          :  1; /* RW, reset: 0x1, right layer rdma内部fbcdec处理一帧结束标识 mask, default 1, int off */
        unsigned int fbcdec_err0_mask          :  1; /* RW, reset: 0x1, left layer rdma内部fbcdec解码错误中断 mask, default 1, int off */
        unsigned int fbcdec_err1_mask          :  1; /* RW, reset: 0x1, right layer rdma内部fbcdec解码错误中断 mask, default 1, int off */
        unsigned int ly0_out_eof_mask          :  1; /* RW, reset: 0x1, left layer rdma输出一帧结束标识 mask, default 1, int off */
        unsigned int ly1_out_eof_mask          :  1; /* RW, reset: 0x1, right layer rdma输出一帧结束标识 mask, default 1, int off */
        unsigned int rdma_start_mask           :  1; /* RW, reset: 0x1, rdma开始处理的标志 mask, default 1, int off */
        unsigned int rdma_slice_req_done_mask  :  1; /* RW, reset: 0x1, 仅切slice时使用，表示slice done mask, default 1, int off */
        unsigned int slice_restart_mask        :  1; /* RW, reset: 0x1, 仅切slice时使用，表示每个slice开始 mask, default 1, int off */
        unsigned int rdma_urgent_mask          :  1; /* RW, reset: 0x1, 表示urgent mask, default 1, int off */
        unsigned int rdma_mmu_va_mismatch_mask :  1; /* RW, reset: 0x1, DMMU实取和预期地址无法匹配，触发va_mismatch中断 mask, default 1, int off */
        unsigned int sw_mem_size_err_mask      :  1; /* RW, reset: 0x1, sw_mem_size_error,dec_line_num by sw,but mem size \ncannot meet dec_line_num required size mask, default 1, int off */
        unsigned int reserved_0                :  8; /* NA, reserved */
    } reg;
} dpu_rdma_path_rdma_dbg_int_int_mask_t;
/**
  * @union       dpu_rdma_path_rdma_dbg_int_int_status_t
  * @address     0x024c
  * @brief       一级中断EINTR4，会自动生成int_raw、int_force、int_mask、int_status寄存器 0x240:rdma_dbg_int_raw,W1C，复位值为0 0x244:rdma_dbg_int_force,W1P，复位值为0 0x248:rdma_dbg_int_mask,RW，复位值为1 0x24c:rdma_dbg_int_status,RO，复位值为0 int_force和int_raw同时操作一个raw寄存器； int_mask为1为关闭中断，为0为打开中断 一级中断输入信号为脉冲，且域regfile的时钟域和复位域同步； RFMS4-status Register\n status = raw && (!mask)
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_mmu_tlb_miss_status    :  1; /* RO, reset: 0x0, mmu出现tlb_miss stauts default 0 */
        unsigned int rdma_mmu_tbu_err_status     :  1; /* RO, reset: 0x0, mmu实取地址超过了tbu_size表示的范围 stauts default 0 */
        unsigned int rdma_mmu_timeout_status     :  1; /* RO, reset: 0x0, 在debug时钟开启情况下，DMMU出现axi总线返回超过了阈值 stauts default 0 */
        unsigned int rdma_mmu_rsp_err_status     :  1; /* RO, reset: 0x0, DMMU出现axi总线返回resp err stauts default 0 */
        unsigned int rdma_arb_timeout_status     :  1; /* RO, reset: 0x0, arb通过总线读取数据timeout stauts default 0 */
        unsigned int rdma_arb_rsp_err_status     :  1; /* RO, reset: 0x0, arb通过总线返回resp err stauts default 0 */
        unsigned int rdma_mem_conflict_status    :  1; /* RO, reset: 0x0, rdma_mem_conflict；memory配置异常会一直拉高；\n偶数path的mem_conflict表示lbuf[rdma_idx/2]对应overlap；(3个rdma同时访问该块lbuf)\n奇数path的mem_conflict表示lbuf[rdma_idx/2]对应overshare状态；(rdma分配地址空间在该块lbuf上有交叠) stauts default 0 */
        unsigned int ly_mem_size_err_status      :  1; /* RO, reset: 0x0, fbc/raw模式下memory配置异常会一直拉高 stauts default 0 */
        unsigned int rdma_eof0_status            :  1; /* RO, reset: 0x0, left layer rdma处理一帧结束标识 stauts default 0 */
        unsigned int rdma_eof1_status            :  1; /* RO, reset: 0x0, right layer rdma处理一帧结束标识 stauts default 0 */
        unsigned int ly0_out_eof_pos_status      :  1; /* RO, reset: 0x0, left layer rdma输出一帧结束标识 stauts default 0 */
        unsigned int ly1_out_eof_pos_status      :  1; /* RO, reset: 0x0, right layer rdma输出一帧结束标识 stauts default 0 */
        unsigned int fbcdec_eof0_status          :  1; /* RO, reset: 0x0, left layer rdma内部fbcdec处理一帧结束标识 stauts default 0 */
        unsigned int fbcdec_eof1_status          :  1; /* RO, reset: 0x0, right layer rdma内部fbcdec处理一帧结束标识 stauts default 0 */
        unsigned int fbcdec_err0_status          :  1; /* RO, reset: 0x0, left layer rdma内部fbcdec解码错误中断 stauts default 0 */
        unsigned int fbcdec_err1_status          :  1; /* RO, reset: 0x0, right layer rdma内部fbcdec解码错误中断 stauts default 0 */
        unsigned int ly0_out_eof_status          :  1; /* RO, reset: 0x0, left layer rdma输出一帧结束标识 stauts default 0 */
        unsigned int ly1_out_eof_status          :  1; /* RO, reset: 0x0, right layer rdma输出一帧结束标识 stauts default 0 */
        unsigned int rdma_start_status           :  1; /* RO, reset: 0x0, rdma开始处理的标志 stauts default 0 */
        unsigned int rdma_slice_req_done_status  :  1; /* RO, reset: 0x0, 仅切slice时使用，表示slice done stauts default 0 */
        unsigned int slice_restart_status        :  1; /* RO, reset: 0x0, 仅切slice时使用，表示每个slice开始 stauts default 0 */
        unsigned int rdma_urgent_status          :  1; /* RO, reset: 0x0, 表示urgent stauts default 0 */
        unsigned int rdma_mmu_va_mismatch_status :  1; /* RO, reset: 0x0, DMMU实取和预期地址无法匹配，触发va_mismatch中断 stauts default 0 */
        unsigned int sw_mem_size_err_status      :  1; /* RO, reset: 0x0, sw_mem_size_error,dec_line_num by sw,but mem size \ncannot meet dec_line_num required size stauts default 0 */
        unsigned int reserved_0                  :  8; /* NA, reserved */
    } reg;
} dpu_rdma_path_rdma_dbg_int_int_status_t;
/**
  * @union       dpu_rdma_path_rdma_debug0_t
  * @address     0x0260
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_path_info0 : 32; /* RO, reset: 0x00000000, [21:0]\nrcmd_count_en使能时有效\nrcmd_sent_cnt save寄存上一帧所发送命令个数，dma 当前图层发送完毕后寄存(注意左右图层复用时为左右图的共同结束，不可单独统计一个图的指令，上下图层时只会统计最后一个图层的指令个数)\n[31:22]rsv */
    } reg;
} dpu_rdma_path_rdma_debug0_t;
/**
  * @union       dpu_rdma_path_rdma_debug1_t
  * @address     0x0264
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_path_info1 : 32; /* RO, reset: 0x00000000, [21:0]\nrcmd_count_en使能时有效\nrdma_urgent_cmd_cnt_save寄存上一帧urgent所发送命令个数，dma 当前图层发送完毕后寄存(注意左右图层复用时为左右图的共同结束，不可单独统计一个图的指令，上下图层时只会统计最后一个图层的指令个数)\n[31:22]rsv */
    } reg;
} dpu_rdma_path_rdma_debug1_t;
/**
  * @union       dpu_rdma_path_rdma_path_dbg0_t
  * @address     0x0268
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_path_dbg_info0 : 32; /* RO, reset: 0x00000000, if afbc:\n[0]: tile_cmd_vld;\n [1]: tile_cmd_ready；\n[17:2] afbc header rdma outstanding状态\n[18]：header输出valid；\n[19]：header 输出反压；\n[20]：afbc header arvalid；\n[21]：afbc header arready；\n[22]：afbc cmd-stage valid；\n[23]：afbc cmd_stage 反压；\n[24]：afbc_core sub block info ready;\n[25]：afbc_core data valid；\n[26]：afbc_core 反压信号；\n[27]：afbc master arvalid；\n[28] : afbc master arready； \n[29]： afbc master rvalid；\n[30]：afbc master rvalid；\n[31]：afbc 解码输出valid.\nif raw&&no_rot\n[11:0]: 左屏输出行计数；\n[12]:rsvd;[13] : v读命令发送标志；\n[14]: u读命令发送标志；\n[15]:y读命令发送标志；\n[27:16] 右屏输出行计数；\n[29:28]: rsvd;\n[31:30]:输出状态机\nif raw&&rot\n[15:0]:输出行计数；\n[16] lbuf read 行屏蔽信号；\n[17]: lbuf b非空状态；\n[18]lbuf a 非空状态；\n[19]:1k buf b 满状态；\n[20]:1k buf a 满状态；[23:21]: rsvd;\n[29:24]:输出的dummy line数量；[31:30]: rsvd */
    } reg;
} dpu_rdma_path_rdma_path_dbg0_t;
/**
  * @union       dpu_rdma_path_rdma_path_dbg1_t
  * @address     0x026c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_path_dbg_info1 : 32; /* RO, reset: 0x00000000, if afbc:\n[0]：afbc解码输出反压ready；\n[1]：afbc 旋转逻辑输出valid；\n[2]：afbc 旋转 输出左右图层标志.\n[3]：afbc旋转逻辑输入反压ready；\n[6:4]: 内部解码行数/4；\n[7]: arb_act;\n[8]: ly1_cmd_act;\n[9]: ly0_cmd_act;\n[10]: fbc_mem_act;\n[11]: fbc_ly_sel;\n[12]: fbc_ly_enable;\n[13]: tile_rot_idle;\n[31:14]: rsvd.\nif raw&&no_rot\n[15:0]:左屏幕输出行在屏幕上的y坐标；\n[31:16]:右屏幕输出行在屏幕上的y坐标；\nif raw&&rot\n[31:0] rsvd */
    } reg;
} dpu_rdma_path_rdma_path_dbg1_t;
/**
  * @union       dpu_rdma_path_rdma_path_dbg2_t
  * @address     0x0270
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_path_dbg_info2 : 32; /* RO, reset: 0x00000000, [6:0]: outstanding_cnt;\n[7]: reorder master arvalid;\n[8]: reorder master arready;\n[9]: data_convt 输入valid；\n[10]：data_convt 输出左右图层标志；\n[11]：data_convt 输出反压标志；\n[12]：yuv420to444 输入valid；\n[13]：yuv420to444输出反压标志；\n[14]：yuv420to444输出valid；\n[15]：yuv420to444输入反压标志；\n[16]：rdma 输出valid；\n[17] ：rdma 输出左右图层标志；\n[18]：rdma输入反压标志；\n[19]: output_arb_act;\n[20]: ly_proc_act;\n[21]: reorder_act;\n[22]: |rot_mem1_wen;\n[23]: |rot_mem0_wen;\n[24]: sfifo_empty;\n[25]: sfifo_full;\n[26]: rdma busy 标志；\n[27]: reorder sfifo_full;   \n[28]: reorder sfifo_empty;\n[29]: reorder sfifio_id_out_full;\n[30]: reorder sfifo_id_out_empty;\n[31]: reorder sfifo_id_in_empty; */
    } reg;
} dpu_rdma_path_rdma_path_dbg2_t;
/**
  * @union       dpu_rdma_path_rdma_path_dbg3_t
  * @address     0x0274
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_path_dbg_info3 : 32; /* RO, reset: 0x00000000, [12:0]: 左图层输出column cnt/4；\n[25:13]: 左图层输出line cnt；\n[26]: ly0_arb_act;\n[27]: ly0_y_arb_act;\n[28]: ly0_out_en;\n[29:31]: resvd0; */
    } reg;
} dpu_rdma_path_rdma_path_dbg3_t;
/**
  * @union       dpu_rdma_path_rdma_path_dbg4_t
  * @address     0x0278
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_path_dbg_info4 : 32; /* RO, reset: 0x00000000, VEU unuse\n[12:0]: 右图层输出column cnt/4；\n[25:13]: 右图层输出line cnt；\n[26]: ly1_arb_act;\n[27]: ly1_y_arb_act;\n[28]: ly1_out_en;\n[29:31]: resvd0; */
    } reg;
} dpu_rdma_path_rdma_path_dbg4_t;
/**
  * @union       dpu_rdma_path_rdma_path_dbg5_t
  * @address     0x027c
  * @brief       
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int rdma_path_dbg_info5 : 32; /* RO, reset: 0x00000000, [7：0]：左图层逻辑水线；\n[15：8]：左图层物理水线；\n[23:16] ：右图层逻辑水线；\n[31:24]  ： 右图层物理水线. */
    } reg;
} dpu_rdma_path_rdma_path_dbg5_t;

//blow is sw define types
struct dpu_hw_rdma_path_common {
  dpu_rdma_path_reg_default_ns_t def_ns;
  dpu_rdma_path_reg_default_se_t def_se;
  dpu_rdma_path_reload_en_ns_t reload_en_ns;
  dpu_rdma_path_reload_en_se_t reload_en_se;
  dpu_rdma_path_force_pulse_t force_pulse;
  dpu_rdma_path_force_pulse_se_t force_pulse_se;
  dpu_rdma_path_secu_en_t secu_en;
};

struct dpu_hw_rdma_path_ctrl_cfg {
  dpu_rdma_path_frm_cfg_t frm_cfg;
  dpu_rdma_path_static_cfg_t static_cfg;
  dpu_rdma_path_slice_cfg_t slice_cfg;
  dpu_rdma_path_pixle_cfg_t pixel_cfg;
  dpu_rdma_path_fbc_cfg_t fbc_cfg;
  dpu_rdma_path_layer_mode_t layer_mode;
};

struct dpu_hw_rdma_path_left_img_cfg {
  dpu_rdma_path_l_ena_cfg_t l_ena_cfg;
  dpu_rdma_path_lcmpsr_y_offset_t lcmpsr_y_offset;
  dpu_rdma_path_lroi0_x_cfg_t lroi0_x_cfg;
  dpu_rdma_path_lroi0_y_cfg_t lroi0_y_cfg;
  dpu_rdma_path_lroi1_x_cfg_t lroi1_x_cfg;
  dpu_rdma_path_lroi1_y_cfg_t lroi1_y_cfg;
  dpu_rdma_path_lbase_adr0_l_t lbase_adr0_l;
  dpu_rdma_path_lbase_adr0_h_t lbase_adr0_h;
  dpu_rdma_path_lbase_adr1_l_t lbase_adr1_l;
  dpu_rdma_path_lbase_adr1_h_t lbase_adr1_h;
  dpu_rdma_path_lbase_adr2_l_t lbase_adr2_l;
  dpu_rdma_path_lbase_adr2_h_t lbase_adr2_h;
  dpu_rdma_path_l_stride_t l_stride;
  dpu_rdma_path_l_img_ratio_t l_img_ratio;
  dpu_rdma_path_l_bbox_xpos_t l_bbox_xpos;
  dpu_rdma_path_l_bbox_ypos_t l_bbox_ypos;
};

struct dpu_hw_rdma_path_right_img_cfg {
  dpu_rdma_path_r_ena_cfg_t r_ena_cfg;
  dpu_rdma_path_rcmpsr_y_offset_t rcmpsr_y_offse;
  dpu_rdma_path_rroi0_x_cfg_t rroi0_x_cfg;
  dpu_rdma_path_rroi0_y_cfg_t rroi0_y_cfg;
  dpu_rdma_path_rroi1_x_cfg_t rroi1_x_cfg;
  dpu_rdma_path_rroi1_y_cfg_t rroi1_y_cfg;
  dpu_rdma_path_rbase_adr0_l_t rbase_adr0_l;
  dpu_rdma_path_rbase_adr0_h_t rbase_adr0_h;
  dpu_rdma_path_rbase_adr1_l_t rbase_adr1_l;
  dpu_rdma_path_rbase_adr1_h_t rbase_adr1_h;
  dpu_rdma_path_rbase_adr2_l_t rbase_adr2_l;
  dpu_rdma_path_rbase_adr2_h_t rbase_adr2_h;
  dpu_rdma_path_r_stride_t r_stride;
  dpu_rdma_path_r_img_ratio_t r_img_ratio;
  dpu_rdma_path_r_bbox_xpos_t r_bbox_xpos;
  dpu_rdma_path_r_bbox_ypos_t r_bbox_ypos;
};

struct dpu_hw_rdma_path_lbuf_cfg {
  dpu_rdma_path_lbuf_cfg0_t lbuf_cfg0;
  dpu_rdma_path_rlbuf_cfg_t rlbuf_cfg;
  dpu_rdma_path_llbuf_cfg_t llbuf_cfg;
  dpu_rdma_path_lbuf_mem_cfg_t lbuf_mem_cfg;
};

struct dpu_hw_rdma_path_convert_cfg {
  dpu_rdma_path_l_alpha_cfg0_t l_alpha_cfg0;
  dpu_rdma_path_l_alpha_cfg1_t l_alpha_cfg1;
  dpu_rdma_path_r_alpha_cfg0_t r_alpha_cfg0;
  dpu_rdma_path_r_alpha_cfg1_t r_alpha_cfg1;
  dpu_rdma_path_m_ctap_cfg0_t m_ctap_cfg0;
  dpu_rdma_path_m_ctap_cfg1_t m_ctap_cfg1;
  dpu_rdma_path_m_ctap_cfg2_t m_ctap_cfg2;
  dpu_rdma_path_m_ctap_cfg3_t m_ctap_cfg3;
};

struct dpu_hw_rdma_path_qos_cfg {
  dpu_rdma_path_qos_level_t qos_level;
  dpu_rdma_path_qos_cfg0_t qos_cfg0;
  dpu_rdma_path_qos_cfg1_t qos_cfg1;
  dpu_rdma_path_urgent_level_t urgent_level;
  dpu_rdma_path_urgen_cfg_t urgen_cfg;
};

struct dpu_hw_rdma_path_interrupt {
  dpu_rdma_path_rdma_dbg_int_int_raw_t int_raw;
  dpu_rdma_path_rdma_dbg_int_int_force_t int_force;
  dpu_rdma_path_rdma_dbg_int_int_mask_t int_mask;
  dpu_rdma_path_rdma_dbg_int_int_status_t int_status;
};

struct dpu_hw_rdma_path_dbg {
  dpu_rdma_path_rdma_debug0_t path_info0;
  dpu_rdma_path_rdma_debug1_t path_info1;
  dpu_rdma_path_rdma_path_dbg0_t path_dbg0;
  dpu_rdma_path_rdma_path_dbg1_t path_dbg1;
  dpu_rdma_path_rdma_path_dbg2_t path_dbg2;
  dpu_rdma_path_rdma_path_dbg3_t path_dbg3;
  dpu_rdma_path_rdma_path_dbg4_t path_dbg4;
  dpu_rdma_path_rdma_path_dbg5_t path_dbg5;
};

struct dpu_hw_rdma_path_config {
  struct dpu_hw_rdma_path_common common;
  struct dpu_hw_rdma_path_ctrl_cfg ctl_cfg;
  struct dpu_hw_rdma_path_left_img_cfg left_img_cfg;
  struct dpu_hw_rdma_path_right_img_cfg right_img_cfg;

  struct dpu_hw_rdma_path_lbuf_cfg lbuf_cfg;
  dpu_rdma_path_nsaid_cfg_t nsaid_cfg;
  dpu_rdma_path_dbg_en_t dbg_en;

  struct dpu_hw_rdma_path_convert_cfg convert_cfg;
  struct dpu_hw_rdma_path_qos_cfg qos_cfg;

  struct dpu_hw_rdma_path_interrupt interrupt;
  struct dpu_hw_rdma_path_dbg debug;
};

enum rdma_path_format {
	R_FORMAT_ARGB2101010 = 0,
	R_FORMAT_ABGR2101010,
	R_FORMAT_RGBA1010102,
	R_FORMAT_BGRA1010102,
	R_FORMAT_ARGB8888,
	R_FORMAT_ABGR8888,
	R_FORMAT_RGBA8888,
	R_FORMAT_BGRA8888,
	R_FORMAT_XRGB8888,
	R_FORMAT_XBGR8888,
	R_FORMAT_RGBX8888,
	R_FORMAT_BGRX8888,
	R_FORMAT_RGB888,
	R_FORMAT_BGR888 ,
	R_FORMAT_RGBA5551,
	R_FORMAT_BGRA5551,
	R_FORMAT_ABGR1555,
	R_FORMAT_ARGB1555,
	R_FORMAT_RGBX5551,
	R_FORMAT_BGRX5551,
	R_FORMAT_XBGR1555,
	R_FORMAT_XRGB1555,
	R_FORMAT_RGB565,
	R_FORMAT_BGR565,
	R_FORMAT_ARGB16161616,
	R_FORMAT_ABGR16161616,
	R_FORMAT_BGRA16161616,
	R_FORMAT_RGBA16161616 = 27,
	R_FORMAT_XYUV_444_8 = 32,
	R_FORMAT_XYUV_444_10,
	R_FORMAT_VYUY_422_8,
	R_FORMAT_YVYU_444_8 = 35,
	RESERVED,
	R_FORMAT_YUV420_P2_8 = 37,
	R_FORMAT_YUV420_P3_8 = 38,
	R_FORMAT_YUV420_P2_10 = 40,
	R_FORMAT_YUV420_P3_10,
	R_FORMAT_MAX,
};

#endif /* __DPU_RDMA_PATH_REGIF_H__ */
