/*
 * Copyright (C) 2024~2025, X-Ring technologies Inc., All rights reserved.
 *
 * Description: head file for dpu_mmu_tbu
 *
 * ToolsVersion : reggen v2.1.0 (2024-10-31) (command 'regen -rn' for all release-notes information)
 * maxMemSize   : 1024Byte
 * GenerateDate : 2024-12-19 19:27:40
 * author/date  : 2024.6.20/douyang
 * Reg Interface C-Header [AUTOGENERATE by SpinalHDL]
 */

#ifndef __DPU_MMU_TBU_REGIF_H__
#define __DPU_MMU_TBU_REGIF_H__

#define DPU_MMU_TBU_REG_DEFAULT_NS                  0x0000
#define DPU_MMU_TBU_REG_DEFAULT_NS_REG_DEFAULT_NS_SHIFT          0 /* reg_default_ns, W1P, 1 bit */
#define DPU_MMU_TBU_REG_DEFAULT_SE                  0x0004
#define DPU_MMU_TBU_REG_DEFAULT_SE_REG_DEFAULT_SE_SHIFT          0 /* reg_default_se, W1P, 1 bit */
#define DPU_MMU_TBU_RELOAD_EN_NS                    0x000c
#define DPU_MMU_TBU_RELOAD_EN_NS_FORCE_UPDATE_EN_SHIFT           0
#define DPU_MMU_TBU_RELOAD_EN_NS_FORCE_UPDATE_EN_MASK            0x00000001 /* force_update_en, RW, 1 bit */
#define DPU_MMU_TBU_RELOAD_EN_NS_VSYNC_UPDATE_EN_SHIFT           1
#define DPU_MMU_TBU_RELOAD_EN_NS_VSYNC_UPDATE_EN_MASK            0x00000002 /* vsync_update_en, RW, 1 bit */
#define DPU_MMU_TBU_RELOAD_EN_NS_SHADOW_READ_EN_SHIFT            2
#define DPU_MMU_TBU_RELOAD_EN_NS_SHADOW_READ_EN_MASK             0x00000004 /* shadow_read_en, RW, 1 bit */
#define DPU_MMU_TBU_RELOAD_EN_SE                    0x0010
#define DPU_MMU_TBU_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_SHIFT        0
#define DPU_MMU_TBU_RELOAD_EN_SE_FORCE_UPDATE_EN_SE_MASK         0x00000001 /* force_update_en_se, RW, 1 bit */
#define DPU_MMU_TBU_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_SHIFT        1
#define DPU_MMU_TBU_RELOAD_EN_SE_VSYNC_UPDATE_EN_SE_MASK         0x00000002 /* vsync_update_en_se, RW, 1 bit */
#define DPU_MMU_TBU_RELOAD_EN_SE_SHADOW_READ_EN_SE_SHIFT         2
#define DPU_MMU_TBU_RELOAD_EN_SE_SHADOW_READ_EN_SE_MASK          0x00000004 /* shadow_read_en_se, RW, 1 bit */
#define DPU_MMU_TBU_FORCE_PULSE                     0x0014
#define DPU_MMU_TBU_FORCE_PULSE_FORCE_UPDATE_PULSE_SHIFT         0 /* force_update_pulse, W1P, 1 bit */
#define DPU_MMU_TBU_FORCE_PULSE_SE                  0x0018
#define DPU_MMU_TBU_FORCE_PULSE_SE_FORCE_UPDATE_PULSE_SE_SHIFT   0 /* force_update_pulse_se, W1P, 1 bit */
#define DPU_MMU_TBU_TBU_EN_CFG                      0x0040
#define DPU_MMU_TBU_TBU_EN_CFG_TBU_EN_SHIFT                      0
#define DPU_MMU_TBU_TBU_EN_CFG_TBU_EN_MASK                       0x00000001 /* tbu_en, RW, 1 bit */
#define DPU_MMU_TBU_TBU_CTRL_CFG                    0x0044
#define DPU_MMU_TBU_TBU_CTRL_CFG_TBU_FBC_MODE_SHIFT              0
#define DPU_MMU_TBU_TBU_CTRL_CFG_TBU_FBC_MODE_MASK               0x00000001 /* tbu_fbc_mode, RW, 1 bit */
#define DPU_MMU_TBU_TBU_CTRL_CFG_TBU_PLANE_NUM_SHIFT             1
#define DPU_MMU_TBU_TBU_CTRL_CFG_TBU_PLANE_NUM_MASK              0x00000006 /* tbu_plane_num, RW, 2 bit */
#define DPU_MMU_TBU_TBU_QOS_CFG                     0x0048
#define DPU_MMU_TBU_TBU_QOS_CFG_TBU_QOS_SHIFT                    0
#define DPU_MMU_TBU_TBU_QOS_CFG_TBU_QOS_MASK                     0x0000000f /* tbu_qos, RW, 4 bit */
#define DPU_MMU_TBU_TBU_PRE_CFG                     0x004c
#define DPU_MMU_TBU_TBU_PRE_CFG_TBU_BURST_LIMIT_EN_SHIFT         0
#define DPU_MMU_TBU_TBU_PRE_CFG_TBU_BURST_LIMIT_EN_MASK          0x00000001 /* tbu_burst_limit_en, RW, 1 bit */
#define DPU_MMU_TBU_TBU_PRE_CFG_TLB_FETCH_ACTIVE_EN_SHIFT        1
#define DPU_MMU_TBU_TBU_PRE_CFG_TLB_FETCH_ACTIVE_EN_MASK         0x00000002 /* tlb_fetch_active_en, RW, 1 bit */
#define DPU_MMU_TBU_DDR_BASE_ADDR0_LOW              0x0070
#define DPU_MMU_TBU_DDR_BASE_ADDR0_HIGH             0x0074
#define DPU_MMU_TBU_DDR_BASE_ADDR0_HIGH_TBU_BASE_ADDR0_HIGH_SHIFT 0
#define DPU_MMU_TBU_DDR_BASE_ADDR0_HIGH_TBU_BASE_ADDR0_HIGH_MASK  0x00000fff /* tbu_base_addr0_high, RW, 12 bit */
#define DPU_MMU_TBU_DDR_BASE_ADDR1_LOW              0x0078
#define DPU_MMU_TBU_DDR_BASE_ADDR1_HIGH             0x007c
#define DPU_MMU_TBU_DDR_BASE_ADDR1_HIGH_TBU_BASE_ADDR1_HIGH_SHIFT 0
#define DPU_MMU_TBU_DDR_BASE_ADDR1_HIGH_TBU_BASE_ADDR1_HIGH_MASK  0x00000fff /* tbu_base_addr1_high, RW, 12 bit */
#define DPU_MMU_TBU_DDR_BASE_ADDR2_LOW              0x0080
#define DPU_MMU_TBU_DDR_BASE_ADDR2_HIGH             0x0084
#define DPU_MMU_TBU_DDR_BASE_ADDR2_HIGH_TBU_BASE_ADDR2_HIGH_SHIFT 0
#define DPU_MMU_TBU_DDR_BASE_ADDR2_HIGH_TBU_BASE_ADDR2_HIGH_MASK  0x00000fff /* tbu_base_addr2_high, RW, 12 bit */
#define DPU_MMU_TBU_TBU_BASE_VA0                    0x0088
#define DPU_MMU_TBU_TBU_BASE_VA1                    0x008c
#define DPU_MMU_TBU_TBU_BASE_VA2                    0x0090
#define DPU_MMU_TBU_TBU_SIZE0_CFG                   0x0094
#define DPU_MMU_TBU_TBU_SIZE0_CFG_TBU_SIZE0_SHIFT                0
#define DPU_MMU_TBU_TBU_SIZE0_CFG_TBU_SIZE0_MASK                 0x0000ffff /* tbu_size0, RW, 16 bit */
#define DPU_MMU_TBU_TBU_SIZE1_CFG                   0x0098
#define DPU_MMU_TBU_TBU_SIZE1_CFG_TBU_SIZE1_SHIFT                0
#define DPU_MMU_TBU_TBU_SIZE1_CFG_TBU_SIZE1_MASK                 0x0000ffff /* tbu_size1, RW, 16 bit */
#define DPU_MMU_TBU_TBU_SIZE2_CFG                   0x009c
#define DPU_MMU_TBU_TBU_SIZE2_CFG_TBU_SIZE2_SHIFT                0
#define DPU_MMU_TBU_TBU_SIZE2_CFG_TBU_SIZE2_MASK                 0x0000ffff /* tbu_size2, RW, 16 bit */
#define DPU_MMU_TBU_STASH_CTRL_CFG                  0x00c0
#define DPU_MMU_TBU_STASH_CTRL_CFG_STASH_QOS_SHIFT               0
#define DPU_MMU_TBU_STASH_CTRL_CFG_STASH_QOS_MASK                0x0000000f /* stash_qos, RW, 4 bit */
#define DPU_MMU_TBU_STASH_TLB_NUM                   0x00c4
#define DPU_MMU_TBU_STASH_TLB_NUM_STASH_TLB_NUMBER_SHIFT         0
#define DPU_MMU_TBU_STASH_TLB_NUM_STASH_TLB_NUMBER_MASK          0x000000ff /* stash_tlb_number, RW, 8 bit */
#define DPU_MMU_TBU_STASH_TLB_NUM_STASH_PLANE0_TLB_NUMBER_SHIFT  8
#define DPU_MMU_TBU_STASH_TLB_NUM_STASH_PLANE0_TLB_NUMBER_MASK   0x0000ff00 /* stash_plane0_tlb_number, RW, 8 bit */
#define DPU_MMU_TBU_STASH_TLB_NUM_STASH_PLANE1_TLB_NUMBER_SHIFT  16
#define DPU_MMU_TBU_STASH_TLB_NUM_STASH_PLANE1_TLB_NUMBER_MASK   0x00ff0000 /* stash_plane1_tlb_number, RW, 8 bit */
#define DPU_MMU_TBU_STASH_TLB_NUM_STASH_PLANE2_TLB_NUMBER_SHIFT  24
#define DPU_MMU_TBU_STASH_TLB_NUM_STASH_PLANE2_TLB_NUMBER_MASK   0xff000000 /* stash_plane2_tlb_number, RW, 8 bit */
#define DPU_MMU_TBU_STASH_INDEX_PART_CFG            0x00c8
#define DPU_MMU_TBU_STASH_INDEX_PART_CFG_STASH_INDEX_PART_SHIFT  0
#define DPU_MMU_TBU_STASH_INDEX_PART_CFG_STASH_INDEX_PART_MASK   0x0000000f /* stash_index_part, RW, 4 bit */
#define DPU_MMU_TBU_STASH_INDEX_PART_CFG_STASH_REQ_NUMBER_SHIFT  4
#define DPU_MMU_TBU_STASH_INDEX_PART_CFG_STASH_REQ_NUMBER_MASK   0x00000030 /* stash_req_number, RW, 2 bit */
#define DPU_MMU_TBU_STASH_INDEX_PART_CFG_SOFT_ENTRY_EN_SHIFT     6
#define DPU_MMU_TBU_STASH_INDEX_PART_CFG_SOFT_ENTRY_EN_MASK      0x00000040 /* soft_entry_en, RW, 1 bit */
#define DPU_MMU_TBU_STASH_INDEX_PART_CFG_SID_BYPASS_SMMU_SHIFT   7
#define DPU_MMU_TBU_STASH_INDEX_PART_CFG_SID_BYPASS_SMMU_MASK    0x00000080 /* sid_bypass_smmu, RW, 1 bit */
#define DPU_MMU_TBU_SOFT_CFG_INDEX                  0x00cc
#define DPU_MMU_TBU_SOFT_CFG_INDEX_SOFT_INDEX_BASE_ADDR_SHIFT    20
#define DPU_MMU_TBU_SOFT_CFG_INDEX_SOFT_INDEX_BASE_ADDR_MASK     0xfff00000 /* soft_index_base_addr, RW, 12 bit */
#define DPU_MMU_TBU_INDEX_LIMIT_CFG                 0x00d0
#define DPU_MMU_TBU_INDEX_LIMIT_CFG_TBU_4K_LIMIT_SHIFT           0
#define DPU_MMU_TBU_INDEX_LIMIT_CFG_TBU_4K_LIMIT_MASK            0x00000001 /* tbu_4k_limit, RW, 1 bit */
#define DPU_MMU_TBU_INDEX_LIMIT_CFG_MEM_MAP_SEL_SHIFT            1
#define DPU_MMU_TBU_INDEX_LIMIT_CFG_MEM_MAP_SEL_MASK             0x00000002 /* mem_map_sel, RW, 1 bit */
#define DPU_MMU_TBU_PART_ID0                        0x0100
#define DPU_MMU_TBU_PART_ID0_PARTID_A_SHIFT                      0
#define DPU_MMU_TBU_PART_ID0_PARTID_A_MASK                       0x0000001f /* partid_a, RW, 5 bit */
#define DPU_MMU_TBU_PART_ID1                        0x0104
#define DPU_MMU_TBU_PART_ID1_PARTID_B_SHIFT                      0
#define DPU_MMU_TBU_PART_ID1_PARTID_B_MASK                       0x0000001f /* partid_b, RW, 5 bit */
#define DPU_MMU_TBU_TLB_PART_ID                     0x0108
#define DPU_MMU_TBU_TLB_PART_ID_TLB_PARTID_SHIFT                 0
#define DPU_MMU_TBU_TLB_PART_ID_TLB_PARTID_MASK                  0x0000001f /* tlb_partid, RW, 5 bit */
#define DPU_MMU_TBU_HEADER_INFO_PART_ID             0x010c
#define DPU_MMU_TBU_HEADER_INFO_PART_ID_HEAD_INFO_PARTID_SHIFT   0
#define DPU_MMU_TBU_HEADER_INFO_PART_ID_HEAD_INFO_PARTID_MASK    0x0000001f /* head_info_partid, RW, 5 bit */
#define DPU_MMU_TBU_STASH_PART_ID                   0x0110
#define DPU_MMU_TBU_STASH_PART_ID_STASH_PARTID_SHIFT             0
#define DPU_MMU_TBU_STASH_PART_ID_STASH_PARTID_MASK              0x0000001f /* stash_partid, RW, 5 bit */
#define DPU_MMU_TBU_SID_SEL                         0x0120
#define DPU_MMU_TBU_SID_SEL_SID_SEL_SHIFT                        0
#define DPU_MMU_TBU_SID_SEL_SID_SEL_MASK                         0x00000001 /* sid_sel, RW, 1 bit */
#define DPU_MMU_TBU_SID_REG0                        0x0124
#define DPU_MMU_TBU_SID_REG0_MMUSID0_SHIFT                       0
#define DPU_MMU_TBU_SID_REG0_MMUSID0_MASK                        0x000000ff /* mmusid0, RW, 8 bit */
#define DPU_MMU_TBU_SID_REG1                        0x0128
#define DPU_MMU_TBU_SID_REG1_MMUSID1_SHIFT                       0
#define DPU_MMU_TBU_SID_REG1_MMUSID1_MASK                        0x000000ff /* mmusid1, RW, 8 bit */



/**
  * @union       dpu_mmu_tbu_reg_default_ns_t
  * @address     0x0000
  * @brief       reg default non-secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_ns :  1; /* W1P, reset: 0x0, 写1，所有非安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_reg_default_ns_t;
/**
  * @union       dpu_mmu_tbu_reg_default_se_t
  * @address     0x0004
  * @brief       reg default secure
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reg_default_se :  1; /* W1P, reset: 0x0, 写1，所有安全寄存器回到复位值 */
        unsigned int reserved_0     : 31; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_reg_default_se_t;
/**
  * @union       dpu_mmu_tbu_reload_en_ns_t
  * @address     0x000c
  * @brief       shadow enable reg,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en :  1; /* RW, reset: 0x0, 1：电平，立即更新非安全寄存器，debug使用 */
        unsigned int vsync_update_en :  1; /* RW, reset: 0x1, 1：每一帧reload一次非安全寄存器 */
        unsigned int shadow_read_en  :  1; /* RW, reset: 0x0, 0：读非安全的preload寄存器；\n1：读非安全的shadow寄存器 */
        unsigned int reserved_0      : 29; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_reload_en_ns_t;
/**
  * @union       dpu_mmu_tbu_reload_en_se_t
  * @address     0x0010
  * @brief       shadow_enable_reg,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_en_se :  1; /* RW, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int vsync_update_en_se :  1; /* RW, reset: 0x1, 1：电平，立即更新安全寄存器，debug使用 */
        unsigned int shadow_read_en_se  :  1; /* RW, reset: 0x0, 1:每一帧reload一次安全寄存器 */
        unsigned int reserved_0         : 29; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_reload_en_se_t;
/**
  * @union       dpu_mmu_tbu_force_pulse_t
  * @address     0x0014
  * @brief       force update pulse,NS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新非安全寄存器，debug使用 */
        unsigned int reserved_0         : 31; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_force_pulse_t;
/**
  * @union       dpu_mmu_tbu_force_pulse_se_t
  * @address     0x0018
  * @brief       force update pulse,AS
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int force_update_pulse_se :  1; /* W1P, reset: 0x0, 1：脉冲，立即更新安全寄存器，debug使用 */
        unsigned int reserved_0            : 31; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_force_pulse_se_t;
/**
  * @union       dpu_mmu_tbu_tbu_en_cfg_t
  * @address     0x0040
  * @brief       tbu enable cfg reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tbu_en     :  1; /* RW, reset: 0x1, tbu enable;\n1:enable dmmu_tbu;\n0:bypass dmmu_tbu */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_tbu_en_cfg_t;
/**
  * @union       dpu_mmu_tbu_tbu_ctrl_cfg_t
  * @address     0x0044
  * @brief       tbu ctrl cfg reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tbu_fbc_mode  :  1; /* RW, reset: 0x0, 0: tbu support raw layer，非fbc模式\n1: tbu support fbc layer，fbc模式 */
        unsigned int tbu_plane_num :  2; /* RW, reset: 0x0, 0：dmmu_tbu支持单图像平面；\n1：dmmu_tbu支持2图像平面；\n2：dmmu_tbu支持3图像平面；\n3：无效配置，禁止配置为3\nfbc模式下，需要配置为1 */
        unsigned int reserved_0    : 29; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_tbu_ctrl_cfg_t;
/**
  * @union       dpu_mmu_tbu_tbu_qos_cfg_t
  * @address     0x0048
  * @brief       tbu_qos_cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tbu_qos    :  4; /* RW, reset: 0xd, 预取tlb的qos值 */
        unsigned int reserved_0 : 28; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_tbu_qos_cfg_t;
/**
  * @union       dpu_mmu_tbu_tbu_pre_cfg_t
  * @address     0x004c
  * @brief       tbu prefetch cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tbu_burst_limit_en  :  1; /* RW, reset: 0x0, dmmu预取tlb是否进行连续传输选择:\n1:每次收到新的cmd时都会经过比较发出预取指令，预取payload tlb的burst_length固定=1；\n0：仅在非fbc mode并且burst_split_en=0的情况下生效，根据预取的地址来判断当前请求的tlb是否可以与下一笔请求的tlb是连续的，如果不连续则该笔请求单独发出，否则连续发出，mmu会尽量取burst length为最大值。预取payload tlb的burst_length可能会>1 */
        unsigned int tlb_fetch_active_en :  1; /* RW, reset: 0x1, 主动预取功能选择：\n0：dmmu主动预取tlb关闭；\n1：打开主动预取功能。当va_mismatch触发时，将实取请求转换成预取tlb请求 */
        unsigned int reserved_0          : 30; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_tbu_pre_cfg_t;
/**
  * @union       dpu_mmu_tbu_ddr_base_addr0_low_t
  * @address     0x0070
  * @brief       tlb ddr base addr0_low
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tbu_base_addr0_low : 32; /* RW, reset: 0x00000000, plane0预取tlb的基地址低32bit \nY plane/YUV_p1 plane/RGBA plane/payload plane tbu base addr, low 32 addr bit */
    } reg;
} dpu_mmu_tbu_ddr_base_addr0_low_t;
/**
  * @union       dpu_mmu_tbu_ddr_base_addr0_high_t
  * @address     0x0074
  * @brief       tlb ddr base addr0_high
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tbu_base_addr0_high : 12; /* RW, reset: 0x000, plane0预取tlb的基地址高12bit\nY plane/YUV_p1 plane/RGBA plane/payload plane tbu base addr, high 12 addr bit */
        unsigned int reserved_0          : 20; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_ddr_base_addr0_high_t;
/**
  * @union       dpu_mmu_tbu_ddr_base_addr1_low_t
  * @address     0x0078
  * @brief       tlb ddr base addr1_low
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tbu_base_addr1_low : 32; /* RW, reset: 0x00000000, plane1预取tlb的基地址低32bit\nUV plane/U plane/header plane tbu base addr (need cfg if tbu_plane_num = 1 or 2), low 32 addr bit\nset tbu_base_addr1_low = tbu_base_addr0_low when tbu_fbc_mode is on */
    } reg;
} dpu_mmu_tbu_ddr_base_addr1_low_t;
/**
  * @union       dpu_mmu_tbu_ddr_base_addr1_high_t
  * @address     0x007c
  * @brief       tlb ddr base addr1_high
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tbu_base_addr1_high : 12; /* RW, reset: 0x000, plane1预取tlb的基地址高12bit\nUV plane/U plane/header plane tbu base addr (need cfg if tbu_plane_num = 1 or 2), high 12 addr bit\nset tbu_base_addr1_high = tbu_base_addr0_high when tbu_fbc_mode is on */
        unsigned int reserved_0          : 20; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_ddr_base_addr1_high_t;
/**
  * @union       dpu_mmu_tbu_ddr_base_addr2_low_t
  * @address     0x0080
  * @brief       tlb ddr base addr2_low
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tbu_base_addr2_low : 32; /* RW, reset: 0x00000000, plane2预取tlb的基地址低32bit\nV plane tbu base addr(need cfg if tbu_plane_num = 2), low 32 addr bit */
    } reg;
} dpu_mmu_tbu_ddr_base_addr2_low_t;
/**
  * @union       dpu_mmu_tbu_ddr_base_addr2_high_t
  * @address     0x0084
  * @brief       tlb ddr base addr2_high
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tbu_base_addr2_high : 12; /* RW, reset: 0x000, plane2预取tlb的基地址高12bit\nV plane tbu base addr(need cfg if tbu_plane_num = 2), high 12 addr bit */
        unsigned int reserved_0          : 20; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_ddr_base_addr2_high_t;
/**
  * @union       dpu_mmu_tbu_tbu_base_va0_t
  * @address     0x0088
  * @brief       tbu base va0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tbu_va0    : 32; /* RW, reset: 0x00000000, plane0虚拟地址的基地址，此处配置等于dmmu master的虚拟地址基地址截取掉低12bit，即tbu_va0=master_va0[adr:12]\nY plane/YUV_p1 plane/RGBA plane/payload plane virtual base addr of tbu physical base addr.\n\nIn FBC mode, virtual addresses need to be configured with a 16KB alignment, which means that the virtual address registers tbu_va[1:0] in each plane of tbu should be set to 0.\n4KB页表映射时，单位为4KB，等于master虚拟地址基地址截掉低12bit；\n16KB页表映射时，单位为16KB，等于master虚拟地址基地址截掉低14bit； */
    } reg;
} dpu_mmu_tbu_tbu_base_va0_t;
/**
  * @union       dpu_mmu_tbu_tbu_base_va1_t
  * @address     0x008c
  * @brief       tbu base va1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tbu_va1    : 32; /* RW, reset: 0x00000000, plane1虚拟地址的基地址，此处配置等于dmmu master的虚拟地址基地址截取掉低12bit，即tbu_va1=master_va1[11:0]\nUV plane/U plane/header plane virtual base addr of tbu physical base addr (need cfg if tbu_plane_num = 1 or 2)\nset tbu_va1 = tbu_va0 when tbu_fbc_mode is on.\n\nIn FBC mode, virtual addresses need to be configured with a 16KB alignment, which means that the virtual address registers tbu_va[1:0] in each plane of tbu should be set to 0.\n4KB页表映射时，单位为4KB，等于master虚拟地址基地址截掉低12bit；\n16KB页表映射时，单位为16KB，等于master虚拟地址基地址截掉低14bit； */
    } reg;
} dpu_mmu_tbu_tbu_base_va1_t;
/**
  * @union       dpu_mmu_tbu_tbu_base_va2_t
  * @address     0x0090
  * @brief       tbu base va2
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tbu_va2    : 32; /* RW, reset: 0x00000000, plane2虚拟地址的基地址，此处配置等于dmmu master的虚拟地址截取掉低12bit，即tbu_va2=master_va2[11:0]\nV plane virtual base addr of tbu physical base addr (need cfg if tbu_plane_num = 2).\n\nIn FBC mode, virtual addresses need to be configured with a 16KB alignment, which means that the virtual address registers tbu_va[1:0] in each plane of tbu should be set to 0.\n4KB页表映射时，单位为4KB，等于master虚拟地址基地址截掉低12bit；\n16KB页表映射时，单位为16KB，等于master虚拟地址基地址截掉低14bit； */
    } reg;
} dpu_mmu_tbu_tbu_base_va2_t;
/**
  * @union       dpu_mmu_tbu_tbu_size0_cfg_t
  * @address     0x0094
  * @brief       tbu_size0 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tbu_size0  : 16; /* RW, reset: 0xffff, tlb num of plane0, \n4KB页表映射时单位为16KB；\n16KB页表映射时单位为64KB */
        unsigned int reserved_0 : 16; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_tbu_size0_cfg_t;
/**
  * @union       dpu_mmu_tbu_tbu_size1_cfg_t
  * @address     0x0098
  * @brief       tbu_size1 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tbu_size1  : 16; /* RW, reset: 0xffff, 4KB页表映射时单位为16KB；\n16KB页表映射时单位为64KB */
        unsigned int reserved_0 : 16; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_tbu_size1_cfg_t;
/**
  * @union       dpu_mmu_tbu_tbu_size2_cfg_t
  * @address     0x009c
  * @brief       tbu_size2 reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tbu_size2  : 16; /* RW, reset: 0xffff, 4KB页表映射时单位为16KB；\n16KB页表映射时单位为64KB */
        unsigned int reserved_0 : 16; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_tbu_size2_cfg_t;
/**
  * @union       dpu_mmu_tbu_stash_ctrl_cfg_t
  * @address     0x00c0
  * @brief       stash ctrl cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int stash_qos  :  4; /* RW, reset: 0x0, stash_aw传输的qos值 */
        unsigned int reserved_0 : 28; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_stash_ctrl_cfg_t;
/**
  * @union       dpu_mmu_tbu_stash_tlb_num_t
  * @address     0x00c4
  * @brief       stash tlb num
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int stash_tlb_number        :  8; /* RW, reset: 0x15, the stash prefetch_tlb_adr numer\n0~'d33;\nequal:plane0+plane1+plane2 num.\n((W*H)*4/4K+((W* /16)*(H/16)*16/4K))*4/4K;\nexample:4K*4K->17;4K*8K->33 */
        unsigned int stash_plane0_tlb_number :  8; /* RW, reset: 0x15, plane0 stash prefetch_tlb_adr numer */
        unsigned int stash_plane1_tlb_number :  8; /* RW, reset: 0x00, plane1 stash prefetch_tlb_adr numer */
        unsigned int stash_plane2_tlb_number :  8; /* RW, reset: 0x00, plane2 stash prefetch_tlb_adr numer */
    } reg;
} dpu_mmu_tbu_stash_tlb_num_t;
/**
  * @union       dpu_mmu_tbu_stash_index_part_cfg_t
  * @address     0x00c8
  * @brief       stash index part cfg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int stash_index_part :  4; /* RW, reset: 0x0, 每个dmmu_tbu对应smmu MTLB Buffer的索引位置，只有P1H0中的\nDMMU_TBU需要配置 */
        unsigned int stash_req_number :  2; /* RW, reset: 0x3, 一个DMMU TLB对应的stash_aw传输次数\n0:used in ROT img(90°、270°)，因为旋转90°和270°场景下一个TLB中只有1个tlb_entry均有效\n3：used in no ROT img，因为非旋转90°和270°场景下一个TLB中4个tlb_entry均有效.\n1、2:分别表示一个TLB中2/3个tlb_entry有效 */
        unsigned int soft_entry_en    :  1; /* RW, reset: 0x1, 默认配置为1\n1:一个DMMU TLB对应的stash_aw传输次数由stash_req_number确定；\n0:一个DMMU TLB对应的stash_aw传输次数由硬件计算得到，仅某些旋转大图会使用此配置； */
        unsigned int sid_bypass_smmu  :  1; /* RW, reset: 0x0, 0:正常工作场景必须配置为0\n1:仅通过SID bypass smmu时候，需配置为1.即关闭当前channel的Stash，并且访问同一个direc_index地址\n此寄存器配置用于SID bypass smmu场景下的性能优化和降低功耗。如果SID bypass smmu场景下此寄存器配置为0，也不会有性能和功耗问题 */
        unsigned int reserved_0       : 24; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_stash_index_part_cfg_t;
/**
  * @union       dpu_mmu_tbu_soft_cfg_index_t
  * @address     0x00cc
  * @brief       sid sel reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int reserved_0           : 20; /* NA, Reserved */
        unsigned int soft_index_base_addr : 12; /* RW, reset: 0x000, 软件配置stash index基地址寄存器，仅在以下场景生效：\n（1）P1H0 RDMA离线场景下，即rdma_off_sel配置为1并且生效；\n(2）soft_cfg_idx_en配置为1，作为逃生手段 */
    } reg;
} dpu_mmu_tbu_soft_cfg_index_t;
/**
  * @union       dpu_mmu_tbu_index_limit_cfg_t
  * @address     0x00d0
  * @brief       direct index limit
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tbu_4k_limit :  1; /* RW, reset: 0x0, 配置为1:表示图像最大分辨率为4K。\n仅P1H0中rdma0、rdma4对应的tbu需要配置，并且rdma0、rdma4需要通过同一个AXI口时，需要将对应的tbu_4kb_en配置为1 */
        unsigned int mem_map_sel  :  1; /* RW, reset: 0x1, 1:正常工作配置为1；P1H0、P2中左图的pld tlb buffer索引深度为74，\n0:作为逃生选项，在这个配置下P1H0、P2中左图的pld tlb buffer索引深度为78，无法支持FBC模式下左图+右图=4K/8K的分辨率，\n此寄存器配置仅在P1H0、P2的左图对应的dmmu_tbu中生效 */
        unsigned int reserved_0   : 30; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_index_limit_cfg_t;
/**
  * @union       dpu_mmu_tbu_part_id0_t
  * @address     0x0100
  * @brief       part id reg0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int partid_a   :  5; /* RW, reset: 0x00, 存放在TLB页表中的partid_sel=0，输出的partid值为该寄存器配置值;\n如果为bypass dmmu数据流，使用此partid */
        unsigned int reserved_0 : 27; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_part_id0_t;
/**
  * @union       dpu_mmu_tbu_part_id1_t
  * @address     0x0104
  * @brief       part id reg1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int partid_b   :  5; /* RW, reset: 0x00, 存放在TLB页表中的partid_sel=1，输出的partid值为该寄存器配置值 */
        unsigned int reserved_0 : 27; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_part_id1_t;
/**
  * @union       dpu_mmu_tbu_tlb_part_id_t
  * @address     0x0108
  * @brief       tlb part id
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int tlb_partid :  5; /* RW, reset: 0x00, 预取tlb partid配置寄存器 */
        unsigned int reserved_0 : 27; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_tlb_part_id_t;
/**
  * @union       dpu_mmu_tbu_header_info_part_id_t
  * @address     0x010c
  * @brief       header info part id
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int head_info_partid :  5; /* RW, reset: 0x00, wb header info数据流配置寄存器 */
        unsigned int reserved_0       : 27; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_header_info_part_id_t;
/**
  * @union       dpu_mmu_tbu_stash_part_id_t
  * @address     0x0110
  * @brief       stash part id
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int stash_partid :  5; /* RW, reset: 0x00, dmmu stash传输无partid需求，为了灵活考虑，此为stash传输的partid配置寄存器，可配置为0 */
        unsigned int reserved_0   : 27; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_stash_part_id_t;
/**
  * @union       dpu_mmu_tbu_sid_sel_t
  * @address     0x0120
  * @brief       sid sel reg
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int sid_sel    :  1; /* RW, reset: 0x0, 仅用在descw/deburnin_w和dscr/deburnin_r场景中，用于选择输出的SID配置值 */
        unsigned int reserved_0 : 31; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_sid_sel_t;
/**
  * @union       dpu_mmu_tbu_sid_reg0_t
  * @address     0x0124
  * @brief       sid reg0
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int mmusid0    :  8; /* RW, reset: 0x00, 仅允许初始化时配置，在非descw/deburnin_w和dscr/deburnin_r场景中，输出的SID值为该寄存器配置值; */
        unsigned int reserved_0 : 24; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_sid_reg0_t;
/**
  * @union       dpu_mmu_tbu_sid_reg1_t
  * @address     0x0128
  * @brief       sid reg1
  */
typedef union {
    unsigned int val;
    struct {
        unsigned int mmusid1    :  8; /* RW, reset: 0x00, 仅允许初始化时配置，仅用在descw/deburnin_w和dscr/deburnin_r场景中：\nsid_sel=0:sid=mmusid0\nsid_sel=1:sid=mmusid1 */
        unsigned int reserved_0 : 24; /* NA, reserved */
    } reg;
} dpu_mmu_tbu_sid_reg1_t;


#endif /* __DPU_MMU_TBU_REGIF_H__ */
