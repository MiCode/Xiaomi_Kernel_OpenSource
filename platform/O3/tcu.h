
#ifndef TCU_REGIF_H
#define TCU_REGIF_H

#define SMMU_IDR0                 0x0000
#define SMMU_IDR1                 0x0004
#define SMMU_IDR2                 0x0008
#define SMMU_IDR3                 0x000c
#define SMMU_IDR5                 0x0014
#define SMMU_IIDR                 0x0018
#define SMMU_AIDR                 0x001c
#define SMMU_CR0                  0x0020
#define SMMU_CR0_SMMUEN_SHIFT                          0
#define SMMU_CR0_SMMUEN_MASK                           0x00000001
#define SMMU_CR0_PRIQEN_SHIFT                          1
#define SMMU_CR0_PRIQEN_MASK                           0x00000002
#define SMMU_CR0_EVENTQEN_SHIFT                        2
#define SMMU_CR0_EVENTQEN_MASK                         0x00000004
#define SMMU_CR0_CMDQEN_SHIFT                          3
#define SMMU_CR0_CMDQEN_MASK                           0x00000008
#define SMMU_CR0_ATSCHK_SHIFT                          4
#define SMMU_CR0_ATSCHK_MASK                           0x00000010
#define SMMU_CR0_VMW_SHIFT                             6
#define SMMU_CR0_VMW_MASK                              0x000001c0
#define SMMU_CR0ACK               0x0024
#define SMMU_CR1                  0x0028
#define SMMU_CR1_QUEUE_IC_SHIFT                        0
#define SMMU_CR1_QUEUE_IC_MASK                         0x00000003
#define SMMU_CR1_QUEUE_OC_SHIFT                        2
#define SMMU_CR1_QUEUE_OC_MASK                         0x0000000c
#define SMMU_CR1_QUEUE_SH_SHIFT                        4
#define SMMU_CR1_QUEUE_SH_MASK                         0x00000030
#define SMMU_CR1_TABLE_IC_SHIFT                        6
#define SMMU_CR1_TABLE_IC_MASK                         0x000000c0
#define SMMU_CR1_TABLE_OC_SHIFT                        8
#define SMMU_CR1_TABLE_OC_MASK                         0x00000300
#define SMMU_CR1_TABLE_SH_SHIFT                        10
#define SMMU_CR1_TABLE_SH_MASK                         0x00000c00
#define SMMU_CR2                  0x002c
#define SMMU_CR2_E2H_SHIFT                             0
#define SMMU_CR2_E2H_MASK                              0x00000001
#define SMMU_CR2_RECINVSID_SHIFT                       1
#define SMMU_CR2_RECINVSID_MASK                        0x00000002
#define SMMU_CR2_PTM_SHIFT                             2
#define SMMU_CR2_PTM_MASK                              0x00000004
#define SMMU_GBPA                 0x0044
#define SMMU_GBPA_MEMATTR_SHIFT                        0
#define SMMU_GBPA_MEMATTR_MASK                         0x0000000f
#define SMMU_GBPA_MTCFG_SHIFT                          4
#define SMMU_GBPA_MTCFG_MASK                           0x00000010
#define SMMU_GBPA_ALLOCCFG_SHIFT                       8
#define SMMU_GBPA_ALLOCCFG_MASK                        0x00000f00
#define SMMU_GBPA_SHCFG_SHIFT                          12
#define SMMU_GBPA_SHCFG_MASK                           0x00003000
#define SMMU_GBPA_PRIVCFG_SHIFT                        16
#define SMMU_GBPA_PRIVCFG_MASK                         0x00030000
#define SMMU_GBPA_INSTCFG_SHIFT                        18
#define SMMU_GBPA_INSTCFG_MASK                         0x000c0000
#define SMMU_GBPA_ABORT_SHIFT                          20
#define SMMU_GBPA_ABORT_MASK                           0x00100000
#define SMMU_GBPA_UPDATE_SHIFT                         31
#define SMMU_GBPA_UPDATE_MASK                          0x80000000
#define SMMU_IRQ_CTRL             0x0050
#define SMMU_IRQ_CTRL_GERROR_IRQEN_SHIFT               0
#define SMMU_IRQ_CTRL_GERROR_IRQEN_MASK                0x00000001
#define SMMU_IRQ_CTRL_PRIQ_IRQEN_SHIFT                 1
#define SMMU_IRQ_CTRL_PRIQ_IRQEN_MASK                  0x00000002
#define SMMU_IRQ_CTRL_EVENTQ_IRQEN_SHIFT               2
#define SMMU_IRQ_CTRL_EVENTQ_IRQEN_MASK                0x00000004
#define SMMU_IRQ_CTRLACK          0x0054
#define SMMU_GERROR               0x0060
#define SMMU_GERRORN              0x0064
#define SMMU_GERRORN_CMDQ_ERR_SHIFT                    0
#define SMMU_GERRORN_CMDQ_ERR_MASK                     0x00000001
#define SMMU_GERRORN_EVENTQ_ABT_ERR_SHIFT              2
#define SMMU_GERRORN_EVENTQ_ABT_ERR_MASK               0x00000004
#define SMMU_GERRORN_PRIQ_ABT_ERR_SHIFT                3
#define SMMU_GERRORN_PRIQ_ABT_ERR_MASK                 0x00000008
#define SMMU_GERRORN_MSI_CMDQ_ABT_ERR_SHIFT            4
#define SMMU_GERRORN_MSI_CMDQ_ABT_ERR_MASK             0x00000010
#define SMMU_GERRORN_MSI_EVENTQ_ABT_ERR_SHIFT          5
#define SMMU_GERRORN_MSI_EVENTQ_ABT_ERR_MASK           0x00000020
#define SMMU_GERRORN_MSI_PRIQ_ABT_ERR_SHIFT            6
#define SMMU_GERRORN_MSI_PRIQ_ABT_ERR_MASK             0x00000040
#define SMMU_GERRORN_MSI_GERROR_ABT_ERR_SHIFT          7
#define SMMU_GERRORN_MSI_GERROR_ABT_ERR_MASK           0x00000080
#define SMMU_GERROR_IRQ_CFG0_LO   0x0068
#define SMMU_GERROR_IRQ_CFG0_LO_ADDR_SHIFT             2
#define SMMU_GERROR_IRQ_CFG0_LO_ADDR_MASK              0xfffffffc
#define SMMU_GERROR_IRQ_CFG0_HI   0x006c
#define SMMU_GERROR_IRQ_CFG0_HI_ADDR_SHIFT             0
#define SMMU_GERROR_IRQ_CFG0_HI_ADDR_MASK              0x0000ffff
#define SMMU_GERROR_IRQ_CFG1      0x0070
#define SMMU_GERROR_IRQ_CFG1_DATA_SHIFT                0
#define SMMU_GERROR_IRQ_CFG1_DATA_MASK                 0x00000000
#define SMMU_GERROR_IRQ_CFG2      0x0074
#define SMMU_GERROR_IRQ_CFG2_MEMATTR_SHIFT             0
#define SMMU_GERROR_IRQ_CFG2_MEMATTR_MASK              0x0000000f
#define SMMU_GERROR_IRQ_CFG2_SH_SHIFT                  4
#define SMMU_GERROR_IRQ_CFG2_SH_MASK                   0x00000030
#define SMMU_STRTAB_BASE_LO       0x0080
#define SMMU_STRTAB_BASE_LO_ADDR_SHIFT                 6
#define SMMU_STRTAB_BASE_LO_ADDR_MASK                  0xffffffc0
#define SMMU_STRTAB_BASE_HI       0x0084
#define SMMU_STRTAB_BASE_HI_ADDR_SHIFT                 0
#define SMMU_STRTAB_BASE_HI_ADDR_MASK                  0x0000ffff
#define SMMU_STRTAB_BASE_HI_RA_SHIFT                   30
#define SMMU_STRTAB_BASE_HI_RA_MASK                    0x40000000
#define SMMU_STRTAB_BASE_CFG      0x0088
#define SMMU_STRTAB_BASE_CFG_LOG2SIZE_SHIFT            0
#define SMMU_STRTAB_BASE_CFG_LOG2SIZE_MASK             0x0000003f
#define SMMU_STRTAB_BASE_CFG_SPLIT_SHIFT               6
#define SMMU_STRTAB_BASE_CFG_SPLIT_MASK                0x000007c0
#define SMMU_STRTAB_BASE_CFG_FMT_SHIFT                 16
#define SMMU_STRTAB_BASE_CFG_FMT_MASK                  0x00030000
#define SMMU_CMDQ_BASE_LO         0x0090
#define SMMU_CMDQ_BASE_LO_LOG2SIZE_SHIFT               0
#define SMMU_CMDQ_BASE_LO_LOG2SIZE_MASK                0x0000001f
#define SMMU_CMDQ_BASE_LO_ADDR_SHIFT                   5
#define SMMU_CMDQ_BASE_LO_ADDR_MASK                    0xffffffe0
#define SMMU_CMDQ_BASE_HI         0x0094
#define SMMU_CMDQ_BASE_HI_ADDR_SHIFT                   0
#define SMMU_CMDQ_BASE_HI_ADDR_MASK                    0x0000ffff
#define SMMU_CMDQ_BASE_HI_RA_SHIFT                     30
#define SMMU_CMDQ_BASE_HI_RA_MASK                      0x40000000
#define SMMU_CMDQ_PROD            0x0098
#define SMMU_CMDQ_PROD_WR_SHIFT                        0
#define SMMU_CMDQ_PROD_WR_MASK                         0x000fffff
#define SMMU_CMDQ_CONS            0x009c
#define SMMU_CMDQ_CONS_RD_SHIFT                        0
#define SMMU_CMDQ_CONS_RD_MASK                         0x000fffff
#define SMMU_CMDQ_CONS_ERR_SHIFT                       24
#define SMMU_CMDQ_CONS_ERR_MASK                        0x7f000000
#define SMMU_EVENTQ_BASE_LO       0x00a0
#define SMMU_EVENTQ_BASE_LO_LOG2SIZE_SHIFT             0
#define SMMU_EVENTQ_BASE_LO_LOG2SIZE_MASK              0x0000001f
#define SMMU_EVENTQ_BASE_LO_ADDR_SHIFT                 5
#define SMMU_EVENTQ_BASE_LO_ADDR_MASK                  0xffffffe0
#define SMMU_EVENTQ_BASE_HI       0x00a4
#define SMMU_EVENTQ_BASE_HI_ADDR_SHIFT                 0
#define SMMU_EVENTQ_BASE_HI_ADDR_MASK                  0x0000ffff
#define SMMU_EVENTQ_BASE_HI_WA_SHIFT                   30
#define SMMU_EVENTQ_BASE_HI_WA_MASK                    0x40000000
#define SMMU_EVENTQ_IRQ_CFG0_LO   0x00b0
#define SMMU_EVENTQ_IRQ_CFG0_LO_ADDR_SHIFT             2
#define SMMU_EVENTQ_IRQ_CFG0_LO_ADDR_MASK              0xfffffffc
#define SMMU_EVENTQ_IRQ_CFG0_HI   0x00b4
#define SMMU_EVENTQ_IRQ_CFG0_HI_ADDR_SHIFT             0
#define SMMU_EVENTQ_IRQ_CFG0_HI_ADDR_MASK              0x0000ffff
#define SMMU_EVENTQ_IRQ_CFG1      0x00b8
#define SMMU_EVENTQ_IRQ_CFG1_DATA_SHIFT                0
#define SMMU_EVENTQ_IRQ_CFG1_DATA_MASK                 0x00000000
#define SMMU_EVENTQ_IRQ_CFG2      0x00bc
#define SMMU_EVENTQ_IRQ_CFG2_MEMATTR_SHIFT             0
#define SMMU_EVENTQ_IRQ_CFG2_MEMATTR_MASK              0x0000000f
#define SMMU_EVENTQ_IRQ_CFG2_SH_SHIFT                  4
#define SMMU_EVENTQ_IRQ_CFG2_SH_MASK                   0x00000030
#define SMMU_PRIQ_BASE_LO         0x00c0
#define SMMU_PRIQ_BASE_LO_LOG2SIZE_SHIFT               0
#define SMMU_PRIQ_BASE_LO_LOG2SIZE_MASK                0x0000001f
#define SMMU_PRIQ_BASE_LO_ADDR_SHIFT                   5
#define SMMU_PRIQ_BASE_LO_ADDR_MASK                    0xffffffe0
#define SMMU_PRIQ_BASE_HI         0x00c4
#define SMMU_PRIQ_BASE_HI_ADDR_SHIFT                   0
#define SMMU_PRIQ_BASE_HI_ADDR_MASK                    0x0000ffff
#define SMMU_PRIQ_BASE_HI_WA_SHIFT                     30
#define SMMU_PRIQ_BASE_HI_WA_MASK                      0x40000000
#define SMMU_PRIQ_IRQ_CFG0_LO     0x00d0
#define SMMU_PRIQ_IRQ_CFG0_LO_ADDR_SHIFT               2
#define SMMU_PRIQ_IRQ_CFG0_LO_ADDR_MASK                0xfffffffc
#define SMMU_PRIQ_IRQ_CFG0_HI     0x00d4
#define SMMU_PRIQ_IRQ_CFG0_HI_ADDR_SHIFT               0
#define SMMU_PRIQ_IRQ_CFG0_HI_ADDR_MASK                0x0000ffff
#define SMMU_PRIQ_IRQ_CFG1        0x00d8
#define SMMU_PRIQ_IRQ_CFG1_DATA_SHIFT                  0
#define SMMU_PRIQ_IRQ_CFG1_DATA_MASK                   0x00000000
#define SMMU_PRIQ_IRQ_CFG2        0x00dc
#define SMMU_PRIQ_IRQ_CFG2_MEMATTR_SHIFT               0
#define SMMU_PRIQ_IRQ_CFG2_MEMATTR_MASK                0x0000000f
#define SMMU_PRIQ_IRQ_CFG2_SH_SHIFT                    4
#define SMMU_PRIQ_IRQ_CFG2_SH_MASK                     0x00000030
#define SMMU_PRIQ_IRQ_CFG2_LO_SHIFT                    31
#define SMMU_PRIQ_IRQ_CFG2_LO_MASK                     0x80000000
#define SMMU_PIDR4                0x0fd0
#define SMMU_PIDR5                0x0fd4
#define SMMU_PIDR6                0x0fd8
#define SMMU_PIDR7                0x0fdc
#define SMMU_PIDR0                0x0fe0
#define SMMU_PIDR1                0x0fe4
#define SMMU_PIDR2                0x0fe8
#define SMMU_PIDR3                0x0fec
#define SMMU_CIDR0                0x0ff0
#define SMMU_CIDR1                0x0ff4
#define SMMU_CIDR2                0x0ff8
#define SMMU_CIDR3                0x0ffc
#define SMMU_PMCG_EVTYPER0        0x2400
#define SMMU_PMCG_EVTYPER0_EVNT_SHIFT                  0
#define SMMU_PMCG_EVTYPER0_EVNT_MASK                   0x000000ff
#define SMMU_PMCG_EVTYPER0_FILTER_SID_SPAN_SHIFT       29
#define SMMU_PMCG_EVTYPER0_FILTER_SID_SPAN_MASK        0x20000000
#define SMMU_PMCG_EVTYPER0_FILTER_SEC_SID_SHIFT        30
#define SMMU_PMCG_EVTYPER0_FILTER_SEC_SID_MASK         0x40000000
#define SMMU_PMCG_EVTYPER0_OVFCAP_SHIFT                31
#define SMMU_PMCG_EVTYPER0_OVFCAP_MASK                 0x80000000
#define SMMU_PMCG_EVTYPER1        0x2404
#define SMMU_PMCG_EVTYPER1_EVNT_SHIFT                  0
#define SMMU_PMCG_EVTYPER1_EVNT_MASK                   0x000000ff
#define SMMU_PMCG_EVTYPER1_OVFCAP_SHIFT                31
#define SMMU_PMCG_EVTYPER1_OVFCAP_MASK                 0x80000000
#define SMMU_PMCG_EVTYPER2        0x2408
#define SMMU_PMCG_EVTYPER2_EVNT_SHIFT                  0
#define SMMU_PMCG_EVTYPER2_EVNT_MASK                   0x000000ff
#define SMMU_PMCG_EVTYPER2_OVFCAP_SHIFT                31
#define SMMU_PMCG_EVTYPER2_OVFCAP_MASK                 0x80000000
#define SMMU_PMCG_EVTYPER3        0x240c
#define SMMU_PMCG_EVTYPER3_EVNT_SHIFT                  0
#define SMMU_PMCG_EVTYPER3_EVNT_MASK                   0x000000ff
#define SMMU_PMCG_EVTYPER3_OVFCAP_SHIFT                31
#define SMMU_PMCG_EVTYPER3_OVFCAP_MASK                 0x80000000
#define SMMU_PMCG_SMR0            0x2a00
#define SMMU_PMCG_SMR0_STREAMID_SHIFT                  0
#define SMMU_PMCG_SMR0_STREAMID_MASK                   0x00ffffff
#define SMMU_PMCG_CNTENSET0       0x2c00
#define SMMU_PMCG_CNTENSET0_CNTEN_SHIFT                0
#define SMMU_PMCG_CNTENSET0_CNTEN_MASK                 0x0000000f
#define SMMU_PMCG_CNTENCLR0       0x2c20
#define SMMU_PMCG_CNTENCLR0_CNTEN_SHIFT                0
#define SMMU_PMCG_CNTENCLR0_CNTEN_MASK                 0x0000000f
#define SMMU_PMCG_INTENSET0       0x2c40
#define SMMU_PMCG_INTENSET0_INTEN_SHIFT                0
#define SMMU_PMCG_INTENSET0_INTEN_MASK                 0x0000000f
#define SMMU_PMCG_INTENCLR0       0x2c60
#define SMMU_PMCG_INTENCLR0_INTEN_SHIFT                0
#define SMMU_PMCG_INTENCLR0_INTEN_MASK                 0x0000000f
#define SMMU_PMCG_SCR             0x2df8
#define SMMU_PMCG_SCR_SO_SHIFT                         0
#define SMMU_PMCG_SCR_SO_MASK                          0x00000001
#define SMMU_PMCG_SCR_NSRA_SHIFT                       1
#define SMMU_PMCG_SCR_NSRA_MASK                        0x00000002
#define SMMU_PMCG_SCR_NSMSI_SHIFT                      2
#define SMMU_PMCG_SCR_NSMSI_MASK                       0x00000004
#define SMMU_PMCG_SCR_READS_AS_ONE_SHIFT               31
#define SMMU_PMCG_SCR_READS_AS_ONE_MASK                0x80000000
#define SMMU_PMCG_CFGR            0x2e00
#define SMMU_PMCG_CR              0x2e04
#define SMMU_PMCG_CR_E_SHIFT                           0
#define SMMU_PMCG_CR_E_MASK                            0x00000001
#define SMMU_PMCG_CEID0_LO        0x2e20
#define SMMU_PMCG_CEID0_HI        0x2e24
#define SMMU_PMCG_CEID1_LO        0x2e28
#define SMMU_PMCG_CEID1_HI        0x2e2c
#define SMMU_PMCG_IRQ_CTRL        0x2e50
#define SMMU_PMCG_IRQ_CTRL_IRQEN_SHIFT                 0
#define SMMU_PMCG_IRQ_CTRL_IRQEN_MASK                  0x00000001
#define SMMU_PMCG_IRQ_CTRLACK     0x2e54
#define SMMU_PMCG_AIDR            0x2e70
#define SMMU_PMCG_PMAUTHSTATUS    0x2fb8
#define SMMU_PMCG_PMDEVARCH       0x2fbc
#define SMMU_PMCG_PMDEVTYPE       0x2fcc
#define SMMU_PMCG_PIDR4           0x2fd0
#define SMMU_PMCG_PIDR5           0x2fd4
#define SMMU_PMCG_PIDR6           0x2fd8
#define SMMU_PMCG_PIDR7           0x2fdc
#define SMMU_PMCG_PIDR0           0x2fe0
#define SMMU_PMCG_PIDR1           0x2fe4
#define SMMU_PMCG_PIDR2           0x2fe8
#define SMMU_PMCG_PIDR3           0x2fec
#define SMMU_PMCG_CIDR0           0x2ff0
#define SMMU_PMCG_CIDR1           0x2ff4
#define SMMU_PMCG_CIDR2           0x2ff8
#define SMMU_PMCG_CIDR3           0x2ffc
#define SMMU_S_IDR0               0x8000
#define SMMU_S_IDR1               0x8004
#define SMMU_S_IDR3               0x800c
#define SMMU_S_CR0                0x8020
#define SMMU_S_CR0_SMMUEN_SHIFT                        0
#define SMMU_S_CR0_SMMUEN_MASK                         0x00000001
#define SMMU_S_CR0_EVENTQEN_SHIFT                      2
#define SMMU_S_CR0_EVENTQEN_MASK                       0x00000004
#define SMMU_S_CR0_CMDQEN_SHIFT                        3
#define SMMU_S_CR0_CMDQEN_MASK                         0x00000008
#define SMMU_S_CR0_SIF_SHIFT                           5
#define SMMU_S_CR0_SIF_MASK                            0x00000020
#define SMMU_S_CR0_NSSTALLD_SHIFT                      9
#define SMMU_S_CR0_NSSTALLD_MASK                       0x00000200
#define SMMU_S_CR0ACK             0x8024
#define SMMU_S_CR0ACK_SMMUEN_SHIFT                     0
#define SMMU_S_CR0ACK_SMMUEN_MASK                      0x00000001
#define SMMU_S_CR0ACK_EVENTQEN_SHIFT                   2
#define SMMU_S_CR0ACK_EVENTQEN_MASK                    0x00000004
#define SMMU_S_CR0ACK_CMDQEN_SHIFT                     3
#define SMMU_S_CR0ACK_CMDQEN_MASK                      0x00000008
#define SMMU_S_CR0ACK_SIF_SHIFT                        5
#define SMMU_S_CR0ACK_SIF_MASK                         0x00000020
#define SMMU_S_CR0ACK_NSSTALLD_SHIFT                   9
#define SMMU_S_CR0ACK_NSSTALLD_MASK                    0x00000200
#define SMMU_S_CR1                0x8028
#define SMMU_S_CR1_QUEUE_IC_SHIFT                      0
#define SMMU_S_CR1_QUEUE_IC_MASK                       0x00000003
#define SMMU_S_CR1_QUEUE_OC_SHIFT                      2
#define SMMU_S_CR1_QUEUE_OC_MASK                       0x0000000c
#define SMMU_S_CR1_QUEUE_SH_SHIFT                      4
#define SMMU_S_CR1_QUEUE_SH_MASK                       0x00000030
#define SMMU_S_CR1_TABLE_IC_SHIFT                      6
#define SMMU_S_CR1_TABLE_IC_MASK                       0x000000c0
#define SMMU_S_CR1_TABLE_OC_SHIFT                      8
#define SMMU_S_CR1_TABLE_OC_MASK                       0x00000300
#define SMMU_S_CR1_TABLE_SH_SHIFT                      10
#define SMMU_S_CR1_TABLE_SH_MASK                       0x00000c00
#define SMMU_S_CR2                0x802c
#define SMMU_S_CR2_RECINVSID_SHIFT                     1
#define SMMU_S_CR2_RECINVSID_MASK                      0x00000002
#define SMMU_S_CR2_PTM_SHIFT                           2
#define SMMU_S_CR2_PTM_MASK                            0x00000004
#define SMMU_S_INIT               0x803c
#define SMMU_S_INIT_INV_ALL_SHIFT                      0
#define SMMU_S_INIT_INV_ALL_MASK                       0x00000001
#define SMMU_S_GBPA               0x8044
#define SMMU_S_GBPA_MEMATTR_SHIFT                      0
#define SMMU_S_GBPA_MEMATTR_MASK                       0x0000000f
#define SMMU_S_GBPA_MTCFG_SHIFT                        4
#define SMMU_S_GBPA_MTCFG_MASK                         0x00000010
#define SMMU_S_GBPA_ALLOCCFG_SHIFT                     8
#define SMMU_S_GBPA_ALLOCCFG_MASK                      0x00000f00
#define SMMU_S_GBPA_SHCFG_SHIFT                        12
#define SMMU_S_GBPA_SHCFG_MASK                         0x00003000
#define SMMU_S_GBPA_NSCFG_SHIFT                        14
#define SMMU_S_GBPA_NSCFG_MASK                         0x0000c000
#define SMMU_S_GBPA_PRIVCFG_SHIFT                      16
#define SMMU_S_GBPA_PRIVCFG_MASK                       0x00030000
#define SMMU_S_GBPA_INSTCFG_SHIFT                      18
#define SMMU_S_GBPA_INSTCFG_MASK                       0x000c0000
#define SMMU_S_GBPA_ABORT_SHIFT                        20
#define SMMU_S_GBPA_ABORT_MASK                         0x00100000
#define SMMU_S_GBPA_UPDATE_SHIFT                       31
#define SMMU_S_GBPA_UPDATE_MASK                        0x80000000
#define SMMU_S_IRQ_CTRL           0x8050
#define SMMU_S_IRQ_CTRL_GERROR_IRQEN_SHIFT             0
#define SMMU_S_IRQ_CTRL_GERROR_IRQEN_MASK              0x00000001
#define SMMU_S_IRQ_CTRL_EVENTQ_IRQEN_SHIFT             2
#define SMMU_S_IRQ_CTRL_EVENTQ_IRQEN_MASK              0x00000004
#define SMMU_S_IRQ_CTRLACK        0x8054
#define SMMU_S_GERROR             0x8060
#define SMMU_S_GERRORN            0x8064
#define SMMU_S_GERRORN_CMDQ_ERR_SHIFT                  0
#define SMMU_S_GERRORN_CMDQ_ERR_MASK                   0x00000001
#define SMMU_S_GERRORN_EVENTQ_ABT_ERR_SHIFT            2
#define SMMU_S_GERRORN_EVENTQ_ABT_ERR_MASK             0x00000004
#define SMMU_S_GERRORN_MSI_CMDQ_ABT_ERR_SHIFT          4
#define SMMU_S_GERRORN_MSI_CMDQ_ABT_ERR_MASK           0x00000010
#define SMMU_S_GERRORN_MSI_EVENTQ_ABT_ERR_SHIFT        5
#define SMMU_S_GERRORN_MSI_EVENTQ_ABT_ERR_MASK         0x00000020
#define SMMU_S_GERRORN_MSI_GERROR_ABT_ERR_SHIFT        7
#define SMMU_S_GERRORN_MSI_GERROR_ABT_ERR_MASK         0x00000080
#define SMMU_S_GERROR_IRQ_CFG0_LO 0x8068
#define SMMU_S_GERROR_IRQ_CFG0_LO_ADDR_SHIFT           2
#define SMMU_S_GERROR_IRQ_CFG0_LO_ADDR_MASK            0xfffffffc
#define SMMU_S_GERROR_IRQ_CFG0_HI 0x806c
#define SMMU_S_GERROR_IRQ_CFG0_HI_ADDR_SHIFT           0
#define SMMU_S_GERROR_IRQ_CFG0_HI_ADDR_MASK            0x0000ffff
#define SMMU_S_GERROR_IRQ_CFG1    0x8070
#define SMMU_S_GERROR_IRQ_CFG1_DATA_SHIFT              0
#define SMMU_S_GERROR_IRQ_CFG1_DATA_MASK               0x00000000
#define SMMU_S_GERROR_IRQ_CFG2    0x8074
#define SMMU_S_GERROR_IRQ_CFG2_MEMATTR_SHIFT           0
#define SMMU_S_GERROR_IRQ_CFG2_MEMATTR_MASK            0x0000000f
#define SMMU_S_GERROR_IRQ_CFG2_SH_SHIFT                4
#define SMMU_S_GERROR_IRQ_CFG2_SH_MASK                 0x00000030
#define SMMU_S_STRTAB_BASE_LO     0x8080
#define SMMU_S_STRTAB_BASE_LO_ADDR_SHIFT               6
#define SMMU_S_STRTAB_BASE_LO_ADDR_MASK                0xffffffc0
#define SMMU_S_STRTAB_BASE_HI     0x8084
#define SMMU_S_STRTAB_BASE_HI_ADDR_SHIFT               0
#define SMMU_S_STRTAB_BASE_HI_ADDR_MASK                0x0000ffff
#define SMMU_S_STRTAB_BASE_HI_RA_SHIFT                 30
#define SMMU_S_STRTAB_BASE_HI_RA_MASK                  0x40000000
#define SMMU_S_STRTAB_BASE_CFG    0x8088
#define SMMU_S_STRTAB_BASE_CFG_LOG2SIZE_SHIFT          0
#define SMMU_S_STRTAB_BASE_CFG_LOG2SIZE_MASK           0x0000003f
#define SMMU_S_STRTAB_BASE_CFG_SPLIT_SHIFT             6
#define SMMU_S_STRTAB_BASE_CFG_SPLIT_MASK              0x000007c0
#define SMMU_S_STRTAB_BASE_CFG_FMT_SHIFT               16
#define SMMU_S_STRTAB_BASE_CFG_FMT_MASK                0x00030000
#define SMMU_S_CMDQ_BASE_LO       0x8090
#define SMMU_S_CMDQ_BASE_LO_LOG2SIZE_SHIFT             0
#define SMMU_S_CMDQ_BASE_LO_LOG2SIZE_MASK              0x0000001f
#define SMMU_S_CMDQ_BASE_LO_ADDR_SHIFT                 5
#define SMMU_S_CMDQ_BASE_LO_ADDR_MASK                  0xffffffe0
#define SMMU_S_CMDQ_BASE_HI       0x8094
#define SMMU_S_CMDQ_BASE_HI_ADDR_SHIFT                 0
#define SMMU_S_CMDQ_BASE_HI_ADDR_MASK                  0x0000ffff
#define SMMU_S_CMDQ_BASE_HI_RA_SHIFT                   30
#define SMMU_S_CMDQ_BASE_HI_RA_MASK                    0x40000000
#define SMMU_S_CMDQ_PROD          0x8098
#define SMMU_S_CMDQ_PROD_WR_SHIFT                      0
#define SMMU_S_CMDQ_PROD_WR_MASK                       0x000fffff
#define SMMU_S_CMDQ_CONS          0x809c
#define SMMU_S_CMDQ_CONS_RD_SHIFT                      0
#define SMMU_S_CMDQ_CONS_RD_MASK                       0x000fffff
#define SMMU_S_CMDQ_CONS_ERR_SHIFT                     24
#define SMMU_S_CMDQ_CONS_ERR_MASK                      0x7f000000
#define SMMU_S_EVENTQ_BASE_LO     0x80a0
#define SMMU_S_EVENTQ_BASE_LO_LOG2SIZE_SHIFT           0
#define SMMU_S_EVENTQ_BASE_LO_LOG2SIZE_MASK            0x0000001f
#define SMMU_S_EVENTQ_BASE_LO_ADDR_SHIFT               5
#define SMMU_S_EVENTQ_BASE_LO_ADDR_MASK                0xffffffe0
#define SMMU_S_EVENTQ_BASE_HI     0x80a4
#define SMMU_S_EVENTQ_BASE_HI_ADDR_SHIFT               0
#define SMMU_S_EVENTQ_BASE_HI_ADDR_MASK                0x0000ffff
#define SMMU_S_EVENTQ_BASE_HI_WA_SHIFT                 30
#define SMMU_S_EVENTQ_BASE_HI_WA_MASK                  0x40000000
#define SMMU_S_EVENTQ_PROD        0x80a8
#define SMMU_S_EVENTQ_PROD_WR_SHIFT                    0
#define SMMU_S_EVENTQ_PROD_WR_MASK                     0x000fffff
#define SMMU_S_EVENTQ_PROD_OVFLG_SHIFT                 31
#define SMMU_S_EVENTQ_PROD_OVFLG_MASK                  0x80000000
#define SMMU_S_EVENTQ_CONS        0x80ac
#define SMMU_S_EVENTQ_CONS_RD_SHIFT                    0
#define SMMU_S_EVENTQ_CONS_RD_MASK                     0x000fffff
#define SMMU_S_EVENTQ_CONS_OVACKFLG_SHIFT              31
#define SMMU_S_EVENTQ_CONS_OVACKFLG_MASK               0x80000000
#define SMMU_S_EVENTQ_IRQ_CFG0_LO 0x80b0
#define SMMU_S_EVENTQ_IRQ_CFG0_LO_ADDR_SHIFT           2
#define SMMU_S_EVENTQ_IRQ_CFG0_LO_ADDR_MASK            0xfffffffc
#define SMMU_S_EVENTQ_IRQ_CFG0_HI 0x80b4
#define SMMU_S_EVENTQ_IRQ_CFG0_HI_ADDR_SHIFT           0
#define SMMU_S_EVENTQ_IRQ_CFG0_HI_ADDR_MASK            0x0000ffff
#define SMMU_S_EVENTQ_IRQ_CFG1    0x80b8
#define SMMU_S_EVENTQ_IRQ_CFG1_DATA_SHIFT              0
#define SMMU_S_EVENTQ_IRQ_CFG1_DATA_MASK               0x00000000
#define SMMU_S_EVENTQ_IRQ_CFG2    0x80bc
#define SMMU_S_EVENTQ_IRQ_CFG2_MEMATTR_SHIFT           0
#define SMMU_S_EVENTQ_IRQ_CFG2_MEMATTR_MASK            0x0000000f
#define SMMU_S_EVENTQ_IRQ_CFG2_SH_SHIFT                4
#define SMMU_S_EVENTQ_IRQ_CFG2_SH_MASK                 0x00000030
#define TCU_CTRL                  0x8e00
#define TCU_CTRL_AUX0_SHIFT                            0
#define TCU_CTRL_AUX0_MASK                             0x00000001
#define TCU_CTRL_AUX1_SHIFT                            1
#define TCU_CTRL_AUX1_MASK                             0x00000002
#define TCU_CTRL_AUX2_SHIFT                            2
#define TCU_CTRL_AUX2_MASK                             0x00000004
#define TCU_CTRL_AUX3_SHIFT                            3
#define TCU_CTRL_AUX3_MASK                             0x00000008
#define TCU_CTRL_AUX4_SHIFT                            4
#define TCU_CTRL_AUX4_MASK                             0x00000010
#define TCU_CTRL_AUX5_SHIFT                            5
#define TCU_CTRL_AUX5_MASK                             0x00000020
#define TCU_CTRL_AUX6_SHIFT                            6
#define TCU_CTRL_AUX6_MASK                             0x00000040
#define TCU_CTRL_AUX7_SHIFT                            7
#define TCU_CTRL_AUX7_MASK                             0x00000080
#define TCU_CTRL_WCS1L0_DIS_SHIFT                      8
#define TCU_CTRL_WCS1L0_DIS_MASK                       0x00000100
#define TCU_CTRL_WCS1L1_DIS_SHIFT                      9
#define TCU_CTRL_WCS1L1_DIS_MASK                       0x00000200
#define TCU_CTRL_WCS1L2_DIS_SHIFT                      10
#define TCU_CTRL_WCS1L2_DIS_MASK                       0x00000400
#define TCU_CTRL_WCS1L3_DIS_SHIFT                      11
#define TCU_CTRL_WCS1L3_DIS_MASK                       0x00000800
#define TCU_CTRL_WCS2L0_DIS_SHIFT                      12
#define TCU_CTRL_WCS2L0_DIS_MASK                       0x00001000
#define TCU_CTRL_WCS2L1_DIS_SHIFT                      13
#define TCU_CTRL_WCS2L1_DIS_MASK                       0x00002000
#define TCU_CTRL_WCS2L2_DIS_SHIFT                      14
#define TCU_CTRL_WCS2L2_DIS_MASK                       0x00004000
#define TCU_CTRL_WCS2L3_DIS_SHIFT                      15
#define TCU_CTRL_WCS2L3_DIS_MASK                       0x00008000
#define TCU_CTRL_AUX16_SHIFT                           16
#define TCU_CTRL_AUX16_MASK                            0x00010000
#define TCU_CTRL_AUX17_SHIFT                           17
#define TCU_CTRL_AUX17_MASK                            0x00020000
#define TCU_CTRL_AUX18_SHIFT                           18
#define TCU_CTRL_AUX18_MASK                            0x00040000
#define TCU_CTRL_AUX19_SHIFT                           19
#define TCU_CTRL_AUX19_MASK                            0x00080000
#define TCU_CTRL_AUX20_SHIFT                           20
#define TCU_CTRL_AUX20_MASK                            0x00100000
#define TCU_CTRL_AUX21_SHIFT                           21
#define TCU_CTRL_AUX21_MASK                            0x00200000
#define TCU_CTRL_AUX22_SHIFT                           22
#define TCU_CTRL_AUX22_MASK                            0x00400000
#define TCU_CTRL_AUX23_SHIFT                           23
#define TCU_CTRL_AUX23_MASK                            0x00800000
#define TCU_CTRL_AUX24_SHIFT                           24
#define TCU_CTRL_AUX24_MASK                            0x01000000
#define TCU_CTRL_AUX25_SHIFT                           25
#define TCU_CTRL_AUX25_MASK                            0x02000000
#define TCU_CTRL_AUX26_SHIFT                           26
#define TCU_CTRL_AUX26_MASK                            0x04000000
#define TCU_CTRL_AUX27_SHIFT                           27
#define TCU_CTRL_AUX27_MASK                            0x08000000
#define TCU_CTRL_AUX28_SHIFT                           28
#define TCU_CTRL_AUX28_MASK                            0x10000000
#define TCU_CTRL_AUX29_SHIFT                           29
#define TCU_CTRL_AUX29_MASK                            0x20000000
#define TCU_CTRL_AUX30_SHIFT                           30
#define TCU_CTRL_AUX30_MASK                            0x40000000
#define TCU_CTRL_AUX31_SHIFT                           31
#define TCU_CTRL_AUX31_MASK                            0x80000000
#define TCU_QOS                   0x8e04
#define TCU_QOS_QOS_PTW0_SHIFT                         0
#define TCU_QOS_QOS_PTW0_MASK                          0x0000000f
#define TCU_QOS_QOS_PTW1_SHIFT                         4
#define TCU_QOS_QOS_PTW1_MASK                          0x000000f0
#define TCU_QOS_QOS_PTW2_SHIFT                         8
#define TCU_QOS_QOS_PTW2_MASK                          0x00000f00
#define TCU_QOS_QOS_PTW3_SHIFT                         12
#define TCU_QOS_QOS_PTW3_MASK                          0x0000f000
#define TCU_QOS_QOS_QUEUE_SHIFT                        16
#define TCU_QOS_QOS_QUEUE_MASK                         0x000f0000
#define TCU_QOS_QOS_MSI_SHIFT                          20
#define TCU_QOS_QOS_MSI_MASK                           0x00f00000
#define TCU_QOS_QOS_DVMSYNC_SHIFT                      24
#define TCU_QOS_QOS_DVMSYNC_MASK                       0x0f000000
#define TCU_CFG                   0x8e08
#define TCU_STATUS                0x8e10
#define TCU_SCR                   0x8e18
#define TCU_SCR_NS_UARCH_SHIFT                         0
#define TCU_SCR_NS_UARCH_MASK                          0x00000001
#define TCU_SCR_NS_RAS_SHIFT                           1
#define TCU_SCR_NS_RAS_MASK                            0x00000002
#define TCU_SCR_NS_INIT_SHIFT                          3
#define TCU_SCR_NS_INIT_MASK                           0x00000008
#define TCU_ERRFR_LO              0x8e80
#define TCU_ERRFR_HI              0x8e84
#define TCU_ERRCTLR_LO            0x8e88
#define TCU_ERRCTLR_LO_FI_SHIFT                        3
#define TCU_ERRCTLR_LO_FI_MASK                         0x00000008
#define TCU_ERRCTLR_HI            0x8e8c
#define TCU_ERRSTATUS_LO          0x8e90
#define TCU_ERRSTATUS_LO_SERR_SHIFT                    0
#define TCU_ERRSTATUS_LO_SERR_MASK                     0x000000ff
#define TCU_ERRSTATUS_LO_IERR_SHIFT                    8
#define TCU_ERRSTATUS_LO_IERR_MASK                     0x0000ff00
#define TCU_ERRSTATUS_LO_CE_SHIFT                      24
#define TCU_ERRSTATUS_LO_CE_MASK                       0x03000000
#define TCU_ERRSTATUS_LO_OF_SHIFT                      27
#define TCU_ERRSTATUS_LO_OF_MASK                       0x08000000
#define TCU_ERRSTATUS_LO_V_SHIFT                       30
#define TCU_ERRSTATUS_LO_V_MASK                        0x40000000
#define TCU_ERRSTATUS_HI          0x8e94
#define TCU_ERRGEN_LO             0x8ec0
#define TCU_ERRGEN_LO_DWC_SHIFT                        0
#define TCU_ERRGEN_LO_DWC_MASK                         0x00000001
#define TCU_ERRGEN_LO_TWC_SHIFT                        1
#define TCU_ERRGEN_LO_TWC_MASK                         0x00000002
#define TCU_ERRGEN_LO_DCC_SHIFT                        2
#define TCU_ERRGEN_LO_DCC_MASK                         0x00000004
#define TCU_ERRGEN_LO_TCC_SHIFT                        3
#define TCU_ERRGEN_LO_TCC_MASK                         0x00000008
#define TCU_ERRGEN_HI             0x8ec4
#define TCU_NODE_CTRL0            0x9000
#define TCU_NODE_CTRL0_PRI_LEVEL_SHIFT                 0
#define TCU_NODE_CTRL0_PRI_LEVEL_MASK                  0x00000003
#define TCU_NODE_CTRL0_DIS_DVM_SHIFT                   4
#define TCU_NODE_CTRL0_DIS_DVM_MASK                    0x00000010
#define TCU_NODE_CTRL1            0x9004
#define TCU_NODE_CTRL1_PRI_LEVEL_SHIFT                 0
#define TCU_NODE_CTRL1_PRI_LEVEL_MASK                  0x00000003
#define TCU_NODE_CTRL1_DIS_DVM_SHIFT                   4
#define TCU_NODE_CTRL1_DIS_DVM_MASK                    0x00000010
#define TCU_NODE_CTRL2            0x9008
#define TCU_NODE_CTRL2_PRI_LEVEL_SHIFT                 0
#define TCU_NODE_CTRL2_PRI_LEVEL_MASK                  0x00000003
#define TCU_NODE_CTRL2_DIS_DVM_SHIFT                   4
#define TCU_NODE_CTRL2_DIS_DVM_MASK                    0x00000010
#define TCU_NODE_CTRL3            0x900c
#define TCU_NODE_CTRL3_PRI_LEVEL_SHIFT                 0
#define TCU_NODE_CTRL3_PRI_LEVEL_MASK                  0x00000003
#define TCU_NODE_CTRL3_DIS_DVM_SHIFT                   4
#define TCU_NODE_CTRL3_DIS_DVM_MASK                    0x00000010
#define TCU_NODE_CTRL4            0x9010
#define TCU_NODE_CTRL4_PRI_LEVEL_SHIFT                 0
#define TCU_NODE_CTRL4_PRI_LEVEL_MASK                  0x00000003
#define TCU_NODE_CTRL4_DIS_DVM_SHIFT                   4
#define TCU_NODE_CTRL4_DIS_DVM_MASK                    0x00000010
#define TCU_NODE_CTRL5            0x9014
#define TCU_NODE_CTRL5_PRI_LEVEL_SHIFT                 0
#define TCU_NODE_CTRL5_PRI_LEVEL_MASK                  0x00000003
#define TCU_NODE_CTRL5_DIS_DVM_SHIFT                   4
#define TCU_NODE_CTRL5_DIS_DVM_MASK                    0x00000010
#define TCU_NODE_CTRL6            0x9018
#define TCU_NODE_CTRL6_PRI_LEVEL_SHIFT                 0
#define TCU_NODE_CTRL6_PRI_LEVEL_MASK                  0x00000003
#define TCU_NODE_CTRL6_DIS_DVM_SHIFT                   4
#define TCU_NODE_CTRL6_DIS_DVM_MASK                    0x00000010
#define TCU_NODE_CTRL7            0x901c
#define TCU_NODE_CTRL7_PRI_LEVEL_SHIFT                 0
#define TCU_NODE_CTRL7_PRI_LEVEL_MASK                  0x00000003
#define TCU_NODE_CTRL7_DIS_DVM_SHIFT                   4
#define TCU_NODE_CTRL7_DIS_DVM_MASK                    0x00000010
#define TCU_NODE_CTRL8            0x9020
#define TCU_NODE_CTRL8_PRI_LEVEL_SHIFT                 0
#define TCU_NODE_CTRL8_PRI_LEVEL_MASK                  0x00000003
#define TCU_NODE_CTRL8_DIS_DVM_SHIFT                   4
#define TCU_NODE_CTRL8_DIS_DVM_MASK                    0x00000010
#define TCU_NODE_CTRL9            0x9024
#define TCU_NODE_CTRL9_PRI_LEVEL_SHIFT                 0
#define TCU_NODE_CTRL9_PRI_LEVEL_MASK                  0x00000003
#define TCU_NODE_CTRL9_DIS_DVM_SHIFT                   4
#define TCU_NODE_CTRL9_DIS_DVM_MASK                    0x00000010
#define TCU_NODE_CTRL10           0x9028
#define TCU_NODE_CTRL10_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL10_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL10_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL10_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL11           0x902c
#define TCU_NODE_CTRL11_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL11_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL11_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL11_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL12           0x9030
#define TCU_NODE_CTRL12_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL12_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL12_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL12_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL13           0x9034
#define TCU_NODE_CTRL13_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL13_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL13_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL13_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL14           0x9038
#define TCU_NODE_CTRL14_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL14_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL14_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL14_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL15           0x903c
#define TCU_NODE_CTRL15_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL15_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL15_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL15_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL16           0x9040
#define TCU_NODE_CTRL16_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL16_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL16_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL16_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL17           0x9044
#define TCU_NODE_CTRL17_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL17_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL17_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL17_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL18           0x9048
#define TCU_NODE_CTRL18_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL18_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL18_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL18_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL19           0x904c
#define TCU_NODE_CTRL19_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL19_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL19_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL19_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL20           0x9050
#define TCU_NODE_CTRL20_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL20_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL20_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL20_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL21           0x9054
#define TCU_NODE_CTRL21_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL21_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL21_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL21_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL22           0x9058
#define TCU_NODE_CTRL22_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL22_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL22_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL22_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL23           0x905c
#define TCU_NODE_CTRL23_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL23_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL23_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL23_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL24           0x9060
#define TCU_NODE_CTRL24_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL24_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL24_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL24_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL25           0x9064
#define TCU_NODE_CTRL25_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL25_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL25_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL25_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL26           0x9068
#define TCU_NODE_CTRL26_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL26_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL26_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL26_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL27           0x906c
#define TCU_NODE_CTRL27_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL27_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL27_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL27_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL28           0x9070
#define TCU_NODE_CTRL28_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL28_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL28_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL28_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL29           0x9074
#define TCU_NODE_CTRL29_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL29_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL29_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL29_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL30           0x9078
#define TCU_NODE_CTRL30_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL30_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL30_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL30_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL31           0x907c
#define TCU_NODE_CTRL31_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL31_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL31_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL31_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL32           0x9080
#define TCU_NODE_CTRL32_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL32_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL32_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL32_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL33           0x9084
#define TCU_NODE_CTRL33_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL33_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL33_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL33_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL34           0x9088
#define TCU_NODE_CTRL34_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL34_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL34_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL34_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL35           0x908c
#define TCU_NODE_CTRL35_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL35_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL35_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL35_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL36           0x9090
#define TCU_NODE_CTRL36_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL36_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL36_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL36_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL37           0x9094
#define TCU_NODE_CTRL37_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL37_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL37_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL37_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL38           0x9098
#define TCU_NODE_CTRL38_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL38_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL38_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL38_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL39           0x909c
#define TCU_NODE_CTRL39_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL39_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL39_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL39_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL40           0x90a0
#define TCU_NODE_CTRL40_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL40_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL40_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL40_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL41           0x90a4
#define TCU_NODE_CTRL41_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL41_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL41_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL41_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL42           0x90a8
#define TCU_NODE_CTRL42_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL42_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL42_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL42_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL43           0x90ac
#define TCU_NODE_CTRL43_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL43_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL43_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL43_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL44           0x90b0
#define TCU_NODE_CTRL44_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL44_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL44_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL44_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL45           0x90b4
#define TCU_NODE_CTRL45_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL45_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL45_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL45_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL46           0x90b8
#define TCU_NODE_CTRL46_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL46_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL46_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL46_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL47           0x90bc
#define TCU_NODE_CTRL47_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL47_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL47_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL47_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL48           0x90c0
#define TCU_NODE_CTRL48_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL48_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL48_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL48_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL49           0x90c4
#define TCU_NODE_CTRL49_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL49_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL49_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL49_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL50           0x90c8
#define TCU_NODE_CTRL50_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL50_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL50_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL50_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL51           0x90cc
#define TCU_NODE_CTRL51_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL51_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL51_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL51_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL52           0x90d0
#define TCU_NODE_CTRL52_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL52_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL52_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL52_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL53           0x90d4
#define TCU_NODE_CTRL53_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL53_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL53_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL53_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL54           0x90d8
#define TCU_NODE_CTRL54_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL54_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL54_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL54_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL55           0x90dc
#define TCU_NODE_CTRL55_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL55_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL55_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL55_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL56           0x90e0
#define TCU_NODE_CTRL56_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL56_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL56_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL56_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL57           0x90e4
#define TCU_NODE_CTRL57_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL57_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL57_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL57_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL58           0x90e8
#define TCU_NODE_CTRL58_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL58_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL58_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL58_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL59           0x90ec
#define TCU_NODE_CTRL59_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL59_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL59_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL59_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL60           0x90f0
#define TCU_NODE_CTRL60_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL60_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL60_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL60_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_CTRL61           0x90f4
#define TCU_NODE_CTRL61_PRI_LEVEL_SHIFT                0
#define TCU_NODE_CTRL61_PRI_LEVEL_MASK                 0x00000003
#define TCU_NODE_CTRL61_DIS_DVM_SHIFT                  4
#define TCU_NODE_CTRL61_DIS_DVM_MASK                   0x00000010
#define TCU_NODE_STATUS0          0x9400
#define TCU_NODE_STATUS1          0x9404
#define TCU_NODE_STATUS2          0x9408
#define TCU_NODE_STATUS3          0x940c
#define TCU_NODE_STATUS4          0x9410
#define TCU_NODE_STATUS5          0x9414
#define TCU_NODE_STATUS6          0x9418
#define TCU_NODE_STATUS7          0x941c
#define TCU_NODE_STATUS8          0x9420
#define TCU_NODE_STATUS9          0x9424
#define TCU_NODE_STATUS10         0x9428
#define TCU_NODE_STATUS11         0x942c
#define TCU_NODE_STATUS12         0x9430
#define TCU_NODE_STATUS13         0x9434
#define TCU_NODE_STATUS14         0x9438
#define TCU_NODE_STATUS15         0x943c
#define TCU_NODE_STATUS16         0x9440
#define TCU_NODE_STATUS17         0x9444
#define TCU_NODE_STATUS18         0x9448
#define TCU_NODE_STATUS19         0x944c
#define TCU_NODE_STATUS20         0x9450
#define TCU_NODE_STATUS21         0x9454
#define TCU_NODE_STATUS22         0x9458
#define TCU_NODE_STATUS23         0x945c
#define TCU_NODE_STATUS24         0x9460
#define TCU_NODE_STATUS25         0x9464
#define TCU_NODE_STATUS26         0x9468
#define TCU_NODE_STATUS27         0x946c
#define TCU_NODE_STATUS28         0x9470
#define TCU_NODE_STATUS29         0x9474
#define TCU_NODE_STATUS30         0x9478
#define TCU_NODE_STATUS31         0x947c
#define TCU_NODE_STATUS32         0x9480
#define TCU_NODE_STATUS33         0x9484
#define TCU_NODE_STATUS34         0x9488
#define TCU_NODE_STATUS35         0x948c
#define TCU_NODE_STATUS36         0x9490
#define TCU_NODE_STATUS37         0x9494
#define TCU_NODE_STATUS38         0x9498
#define TCU_NODE_STATUS39         0x949c
#define TCU_NODE_STATUS40         0x94a0
#define TCU_NODE_STATUS41         0x94a4
#define TCU_NODE_STATUS42         0x94a8
#define TCU_NODE_STATUS43         0x94ac
#define TCU_NODE_STATUS44         0x94b0
#define TCU_NODE_STATUS45         0x94b4
#define TCU_NODE_STATUS46         0x94b8
#define TCU_NODE_STATUS47         0x94bc
#define TCU_NODE_STATUS48         0x94c0
#define TCU_NODE_STATUS49         0x94c4
#define TCU_NODE_STATUS50         0x94c8
#define TCU_NODE_STATUS51         0x94cc
#define TCU_NODE_STATUS52         0x94d0
#define TCU_NODE_STATUS53         0x94d4
#define TCU_NODE_STATUS54         0x94d8
#define TCU_NODE_STATUS55         0x94dc
#define TCU_NODE_STATUS56         0x94e0
#define TCU_NODE_STATUS57         0x94e4
#define TCU_NODE_STATUS58         0x94e8
#define TCU_NODE_STATUS59         0x94ec
#define TCU_NODE_STATUS60         0x94f0
#define TCU_NODE_STATUS61         0x94f4
#define SMMU_EVENTQ_PROD          0x100a8
#define SMMU_EVENTQ_PROD_WR_SHIFT                      0
#define SMMU_EVENTQ_PROD_WR_MASK                       0x000fffff
#define SMMU_EVENTQ_PROD_OVFLG_SHIFT                   31
#define SMMU_EVENTQ_PROD_OVFLG_MASK                    0x80000000
#define SMMU_EVENTQ_CONS          0x100ac
#define SMMU_EVENTQ_CONS_RD_SHIFT                      0
#define SMMU_EVENTQ_CONS_RD_MASK                       0x000fffff
#define SMMU_EVENTQ_CONS_OVACKFLG_SHIFT                31
#define SMMU_EVENTQ_CONS_OVACKFLG_MASK                 0x80000000
#define SMMU_PRIQ_PROD            0x100c8
#define SMMU_PRIQ_PROD_WR_SHIFT                        0
#define SMMU_PRIQ_PROD_WR_MASK                         0x000fffff
#define SMMU_PRIQ_PROD_OVFLG_SHIFT                     31
#define SMMU_PRIQ_PROD_OVFLG_MASK                      0x80000000
#define SMMU_PRIQ_CONS            0x100cc
#define SMMU_PRIQ_CONS_RD_SHIFT                        0
#define SMMU_PRIQ_CONS_RD_MASK                         0x000fffff
#define SMMU_PRIQ_CONS_OVACKFLG_SHIFT                  31
#define SMMU_PRIQ_CONS_OVACKFLG_MASK                   0x80000000
#define SMMU_PMCG_EVCNTR0         0x22000
#define SMMU_PMCG_EVCNTR0_COUNTER_VALUE_SHIFT          0
#define SMMU_PMCG_EVCNTR0_COUNTER_VALUE_MASK           0x00000000
#define SMMU_PMCG_EVCNTR1         0x22004
#define SMMU_PMCG_EVCNTR1_COUNTER_VALUE_SHIFT          0
#define SMMU_PMCG_EVCNTR1_COUNTER_VALUE_MASK           0x00000000
#define SMMU_PMCG_EVCNTR2         0x22008
#define SMMU_PMCG_EVCNTR2_COUNTER_VALUE_SHIFT          0
#define SMMU_PMCG_EVCNTR2_COUNTER_VALUE_MASK           0x00000000
#define SMMU_PMCG_EVCNTR3         0x2200c
#define SMMU_PMCG_EVCNTR3_COUNTER_VALUE_SHIFT          0
#define SMMU_PMCG_EVCNTR3_COUNTER_VALUE_MASK           0x00000000
#define SMMU_PMCG_SVR0            0x22600
#define SMMU_PMCG_SVR1            0x22604
#define SMMU_PMCG_SVR2            0x22608
#define SMMU_PMCG_SVR3            0x2260c
#define SMMU_PMCG_OVSCLR0         0x22c80
#define SMMU_PMCG_OVSCLR0_OVS_SHIFT                    0
#define SMMU_PMCG_OVSCLR0_OVS_MASK                     0x0000000f
#define SMMU_PMCG_OVSSET0         0x22cc0
#define SMMU_PMCG_OVSSET0_OVS_SHIFT                    0
#define SMMU_PMCG_OVSSET0_OVS_MASK                     0x0000000f
#define SMMU_PMCG_CAPR            0x22d88
#define SMMU_PMCG_CAPR_CAPTURE_SHIFT                   0
#define SMMU_PMCG_CAPR_CAPTURE_MASK                    0x00000001

typedef union {
    u32 val;
    struct {
        u32 s2p            :  1;
        u32 s1p            :  1;
        u32 ttf            :  2;
        u32 cohacc         :  1;
        u32 btm            :  1;
        u32 httu           :  2;
        u32 dormhint       :  1;
        u32 hyp            :  1;
        u32 ats            :  1;
        u32 ns1ats         :  1;
        u32 asid16         :  1;
        u32 msi            :  1;
        u32 sev            :  1;
        u32 atos           :  1;
        u32 pri            :  1;
        u32 vmw            :  1;
        u32 vmid16         :  1;
        u32 cd2l           :  1;
        u32 vatos          :  1;
        u32 ttendian       :  2;
        u32 reserved_23_23 :  1;
        u32 stall_model    :  2;
        u32 term_model     :  1;
        u32 st_level       :  2;
        u32 reserved_31_29 :  3;
    } reg;
} smmu_idr0_t;

typedef union {
    u32 val;
    struct {
        u32 sidsize        :  6;
        u32 ssidsize       :  5;
        u32 priqs          :  5;
        u32 eventqs        :  5;
        u32 cmdqs          :  5;
        u32 attr_perms_ovr :  1;
        u32 attr_types_ovr :  1;
        u32 rel            :  1;
        u32 queues_preset  :  1;
        u32 tables_preset  :  1;
        u32 reserved_31_31 :  1;
    } reg;
} smmu_idr1_t;

typedef union {
    u32 val;
    struct {
        u32 ba_vatos       : 10;
        u32 reserved_31_10 : 22;
    } reg;
} smmu_idr2_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_1_0  :  2;
        u32 had           :  1;
        u32 pbha          :  1;
        u32 xnx           :  1;
        u32 pps           :  1;
        u32 reserved_31_6 : 26;
    } reg;
} smmu_idr3_t;

typedef union {
    u32 val;
    struct {
        u32 oas            :  3;
        u32 reserved_3_3   :  1;
        u32 gran4k         :  1;
        u32 gran16k        :  1;
        u32 gran64k        :  1;
        u32 reserved_9_7   :  3;
        u32 vax            :  2;
        u32 reserved_15_12 :  4;
        u32 stall_max      : 16;
    } reg;
} smmu_idr5_t;

typedef union {
    u32 val;
    struct {
        u32 implementer : 12;
        u32 revision    :  4;
        u32 variant     :  4;
        u32 productid   : 12;
    } reg;
} smmu_iidr_t;

typedef union {
    u32 val;
    struct {
        u32 archminorrev  :  4;
        u32 archmajorrev  :  4;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_aidr_t;

typedef union {
    u32 val;
    struct {
        u32 smmuen        :  1;
        u32 priqen        :  1;
        u32 eventqen      :  1;
        u32 cmdqen        :  1;
        u32 atschk        :  1;
        u32 reserved_5_5  :  1;
        u32 vmw           :  3;
        u32 reserved_31_9 : 23;
    } reg;
} smmu_cr0_t;

typedef union {
    u32 val;
    struct {
        u32 smmuen        :  1;
        u32 priqen        :  1;
        u32 eventqen      :  1;
        u32 cmdqen        :  1;
        u32 atschk        :  1;
        u32 reserved_5_5  :  1;
        u32 vmw           :  3;
        u32 reserved_31_9 : 23;
    } reg;
} smmu_cr0ack_t;

typedef union {
    u32 val;
    struct {
        u32 queue_ic       :  2;
        u32 queue_oc       :  2;
        u32 queue_sh       :  2;
        u32 table_ic       :  2;
        u32 table_oc       :  2;
        u32 table_sh       :  2;
        u32 reserved_31_12 : 20;
    } reg;
} smmu_cr1_t;

typedef union {
    u32 val;
    struct {
        u32 e2h           :  1;
        u32 recinvsid     :  1;
        u32 ptm           :  1;
        u32 reserved_31_3 : 29;
    } reg;
} smmu_cr2_t;

typedef union {
    u32 val;
    struct {
        u32 memattr        :  4;
        u32 mtcfg          :  1;
        u32 reserved_7_5   :  3;
        u32 alloccfg       :  4;
        u32 shcfg          :  2;
        u32 reserved_15_14 :  2;
        u32 privcfg        :  2;
        u32 instcfg        :  2;
        u32 abort          :  1;
        u32 reserved_30_21 : 10;
        u32 update         :  1;
    } reg;
} smmu_gbpa_t;

typedef union {
    u32 val;
    struct {
        u32 gerror_irqen  :  1;
        u32 priq_irqen    :  1;
        u32 eventq_irqen  :  1;
        u32 reserved_31_3 : 29;
    } reg;
} smmu_irq_ctrl_t;

typedef union {
    u32 val;
    struct {
        u32 gerror_irqen  :  1;
        u32 priq_irqen    :  1;
        u32 eventq_irqen  :  1;
        u32 reserved_31_3 : 29;
    } reg;
} smmu_irq_ctrlack_t;

typedef union {
    u32 val;
    struct {
        u32 cmdq_err           :  1;
        u32 reserved_1_1       :  1;
        u32 eventq_abt_err     :  1;
        u32 priq_abt_err       :  1;
        u32 msi_cmdq_abt_err   :  1;
        u32 msi_eventq_abt_err :  1;
        u32 msi_priq_abt_err   :  1;
        u32 msi_gerror_abt_err :  1;
        u32 reserved_31_8      : 24;
    } reg;
} smmu_gerror_t;

typedef union {
    u32 val;
    struct {
        u32 cmdq_err           :  1;
        u32 reserved_1_1       :  1;
        u32 eventq_abt_err     :  1;
        u32 priq_abt_err       :  1;
        u32 msi_cmdq_abt_err   :  1;
        u32 msi_eventq_abt_err :  1;
        u32 msi_priq_abt_err   :  1;
        u32 msi_gerror_abt_err :  1;
        u32 reserved_31_8      : 24;
    } reg;
} smmu_gerrorn_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_1_0 :  2;
        u32 addr         : 30;
    } reg;
} smmu_gerror_irq_cfg0_lo_t;

typedef union {
    u32 val;
    struct {
        u32 addr           : 16;
        u32 reserved_31_16 : 16;
    } reg;
} smmu_gerror_irq_cfg0_hi_t;

typedef union {
    u32 val;
    struct {
        u32 data       : 32;
    } reg;
} smmu_gerror_irq_cfg1_t;

typedef union {
    u32 val;
    struct {
        u32 memattr       :  4;
        u32 sh            :  2;
        u32 reserved_31_6 : 26;
    } reg;
} smmu_gerror_irq_cfg2_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_5_0 :  6;
        u32 addr         : 26;
    } reg;
} smmu_strtab_base_lo_t;

typedef union {
    u32 val;
    struct {
        u32 addr           : 16;
        u32 reserved_29_16 : 14;
        u32 ra             :  1;
        u32 reserved_31_31 :  1;
    } reg;
} smmu_strtab_base_hi_t;

typedef union {
    u32 val;
    struct {
        u32 log2size       :  6;
        u32 split          :  5;
        u32 reserved_15_11 :  5;
        u32 fmt            :  2;
        u32 reserved_31_18 : 14;
    } reg;
} smmu_strtab_base_cfg_t;

typedef union {
    u32 val;
    struct {
        u32 log2size   :  5;
        u32 addr       : 27;
    } reg;
} smmu_cmdq_base_lo_t;

typedef union {
    u32 val;
    struct {
        u32 addr           : 16;
        u32 reserved_29_16 : 14;
        u32 ra             :  1;
        u32 reserved_31_31 :  1;
    } reg;
} smmu_cmdq_base_hi_t;

typedef union {
    u32 val;
    struct {
        u32 wr             : 20;
        u32 reserved_31_20 : 12;
    } reg;
} smmu_cmdq_prod_t;

typedef union {
    u32 val;
    struct {
        u32 rd             : 20;
        u32 reserved_23_20 :  4;
        u32 err            :  7;
        u32 reserved_31_31 :  1;
    } reg;
} smmu_cmdq_cons_t;

typedef union {
    u32 val;
    struct {
        u32 log2size   :  5;
        u32 addr       : 27;
    } reg;
} smmu_eventq_base_lo_t;

typedef union {
    u32 val;
    struct {
        u32 addr           : 16;
        u32 reserved_29_16 : 14;
        u32 wa             :  1;
        u32 reserved_31_31 :  1;
    } reg;
} smmu_eventq_base_hi_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_1_0 :  2;
        u32 addr         : 30;
    } reg;
} smmu_eventq_irq_cfg0_lo_t;

typedef union {
    u32 val;
    struct {
        u32 addr           : 16;
        u32 reserved_31_16 : 16;
    } reg;
} smmu_eventq_irq_cfg0_hi_t;

typedef union {
    u32 val;
    struct {
        u32 data       : 32;
    } reg;
} smmu_eventq_irq_cfg1_t;

typedef union {
    u32 val;
    struct {
        u32 memattr       :  4;
        u32 sh            :  2;
        u32 reserved_31_6 : 26;
    } reg;
} smmu_eventq_irq_cfg2_t;

typedef union {
    u32 val;
    struct {
        u32 log2size   :  5;
        u32 addr       : 27;
    } reg;
} smmu_priq_base_lo_t;

typedef union {
    u32 val;
    struct {
        u32 addr           : 16;
        u32 reserved_29_16 : 14;
        u32 wa             :  1;
        u32 reserved_31_31 :  1;
    } reg;
} smmu_priq_base_hi_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_1_0 :  2;
        u32 addr         : 30;
    } reg;
} smmu_priq_irq_cfg0_lo_t;

typedef union {
    u32 val;
    struct {
        u32 addr           : 16;
        u32 reserved_31_16 : 16;
    } reg;
} smmu_priq_irq_cfg0_hi_t;

typedef union {
    u32 val;
    struct {
        u32 data       : 32;
    } reg;
} smmu_priq_irq_cfg1_t;

typedef union {
    u32 val;
    struct {
        u32 memattr       :  4;
        u32 sh            :  2;
        u32 reserved_30_6 : 25;
        u32 lo            :  1;
    } reg;
} smmu_priq_irq_cfg2_t;

typedef union {
    u32 val;
    struct {
        u32 des_2         :  4;
        u32 size          :  4;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pidr4_t;

typedef union {
    u32 val;
    struct {
        u32 reserved      :  8;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pidr5_t;

typedef union {
    u32 val;
    struct {
        u32 reserved      :  8;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pidr6_t;

typedef union {
    u32 val;
    struct {
        u32 reserved      :  8;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pidr7_t;

typedef union {
    u32 val;
    struct {
        u32 part_0        :  8;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pidr0_t;

typedef union {
    u32 val;
    struct {
        u32 part_1        :  4;
        u32 des_0         :  4;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pidr1_t;

typedef union {
    u32 val;
    struct {
        u32 des_1         :  3;
        u32 jedec         :  1;
        u32 revision      :  4;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pidr2_t;

typedef union {
    u32 val;
    struct {
        u32 cmod          :  4;
        u32 revand        :  4;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pidr3_t;

typedef union {
    u32 val;
    struct {
        u32 preamble      :  8;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_cidr0_t;

typedef union {
    u32 val;
    struct {
        u32 preamble      :  4;
        u32 class         :  4;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_cidr1_t;

typedef union {
    u32 val;
    struct {
        u32 preamble      :  8;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_cidr2_t;

typedef union {
    u32 val;
    struct {
        u32 preamble      :  8;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_cidr3_t;

typedef union {
    u32 val;
    struct {
        u32 evnt            :  8;
        u32 reserved_28_8   : 21;
        u32 filter_sid_span :  1;
        u32 filter_sec_sid  :  1;
        u32 ovfcap          :  1;
    } reg;
} smmu_pmcg_evtyper0_t;

typedef union {
    u32 val;
    struct {
        u32 evnt          :  8;
        u32 reserved_30_8 : 23;
        u32 ovfcap        :  1;
    } reg;
} smmu_pmcg_evtyper1_t;

typedef union {
    u32 val;
    struct {
        u32 evnt          :  8;
        u32 reserved_30_8 : 23;
        u32 ovfcap        :  1;
    } reg;
} smmu_pmcg_evtyper2_t;

typedef union {
    u32 val;
    struct {
        u32 evnt          :  8;
        u32 reserved_30_8 : 23;
        u32 ovfcap        :  1;
    } reg;
} smmu_pmcg_evtyper3_t;

typedef union {
    u32 val;
    struct {
        u32 streamid       : 24;
        u32 reserved_31_24 :  8;
    } reg;
} smmu_pmcg_smr0_t;

typedef union {
    u32 val;
    struct {
        u32 cnten         :  4;
        u32 reserved_31_4 : 28;
    } reg;
} smmu_pmcg_cntenset0_t;

typedef union {
    u32 val;
    struct {
        u32 cnten         :  4;
        u32 reserved_31_4 : 28;
    } reg;
} smmu_pmcg_cntenclr0_t;

typedef union {
    u32 val;
    struct {
        u32 inten         :  4;
        u32 reserved_31_4 : 28;
    } reg;
} smmu_pmcg_intenset0_t;

typedef union {
    u32 val;
    struct {
        u32 inten         :  4;
        u32 reserved_31_4 : 28;
    } reg;
} smmu_pmcg_intenclr0_t;

typedef union {
    u32 val;
    struct {
        u32 so            :  1;
        u32 nsra          :  1;
        u32 nsmsi         :  1;
        u32 reserved_30_3 : 28;
        u32 reads_as_one  :  1;
    } reg;
} smmu_pmcg_scr_t;

typedef union {
    u32 val;
    struct {
        u32 nctr            :  6;
        u32 reserved_7_6    :  2;
        u32 size            :  6;
        u32 reserved_19_14  :  6;
        u32 reloc_ctrs      :  1;
        u32 msi             :  1;
        u32 capture         :  1;
        u32 sid_filter_type :  1;
        u32 reserved_31_24  :  8;
    } reg;
} smmu_pmcg_cfgr_t;

typedef union {
    u32 val;
    struct {
        u32 e             :  1;
        u32 reserved_31_1 : 31;
    } reg;
} smmu_pmcg_cr_t;

typedef union {
    u32 val;
    struct {
        u32 n          : 32;
    } reg;
} smmu_pmcg_ceid0_lo_t;

typedef union {
    u32 val;
    struct {
        u32 n          : 32;
    } reg;
} smmu_pmcg_ceid0_hi_t;

typedef union {
    u32 val;
    struct {
        u32 n          : 32;
    } reg;
} smmu_pmcg_ceid1_lo_t;

typedef union {
    u32 val;
    struct {
        u32 n          : 32;
    } reg;
} smmu_pmcg_ceid1_hi_t;

typedef union {
    u32 val;
    struct {
        u32 irqen         :  1;
        u32 reserved_31_1 : 31;
    } reg;
} smmu_pmcg_irq_ctrl_t;

typedef union {
    u32 val;
    struct {
        u32 irqen         :  1;
        u32 reserved_31_1 : 31;
    } reg;
} smmu_pmcg_irq_ctrlack_t;

typedef union {
    u32 val;
    struct {
        u32 archminorrev  :  4;
        u32 archmajorrev  :  4;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pmcg_aidr_t;

typedef union {
    u32 val;
    struct {
        u32 nse           :  1;
        u32 nsi           :  1;
        u32 nsne          :  1;
        u32 nsni          :  1;
        u32 se            :  1;
        u32 si            :  1;
        u32 sne           :  1;
        u32 sni           :  1;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pmcg_pmauthstatus_t;

typedef union {
    u32 val;
    struct {
        u32 archid     : 16;
        u32 revision   :  4;
        u32 present    :  1;
        u32 architect  : 11;
    } reg;
} smmu_pmcg_pmdevarch_t;

typedef union {
    u32 val;
    struct {
        u32 cls           :  4;
        u32 sub_type      :  4;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pmcg_pmdevtype_t;

typedef union {
    u32 val;
    struct {
        u32 des_2         :  4;
        u32 size          :  4;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pmcg_pidr4_t;

typedef union {
    u32 val;
    struct {
        u32 reserved      :  8;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pmcg_pidr5_t;

typedef union {
    u32 val;
    struct {
        u32 reserved      :  8;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pmcg_pidr6_t;

typedef union {
    u32 val;
    struct {
        u32 reserved      :  8;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pmcg_pidr7_t;

typedef union {
    u32 val;
    struct {
        u32 part_0        :  8;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pmcg_pidr0_t;

typedef union {
    u32 val;
    struct {
        u32 part_1        :  4;
        u32 des_0         :  4;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pmcg_pidr1_t;

typedef union {
    u32 val;
    struct {
        u32 des_1         :  3;
        u32 jedec         :  1;
        u32 revision      :  4;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pmcg_pidr2_t;

typedef union {
    u32 val;
    struct {
        u32 cmod          :  4;
        u32 revand        :  4;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pmcg_pidr3_t;

typedef union {
    u32 val;
    struct {
        u32 preamble      :  8;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pmcg_cidr0_t;

typedef union {
    u32 val;
    struct {
        u32 preamble      :  4;
        u32 class         :  4;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pmcg_cidr1_t;

typedef union {
    u32 val;
    struct {
        u32 preamble      :  8;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pmcg_cidr2_t;

typedef union {
    u32 val;
    struct {
        u32 preamble      :  8;
        u32 reserved_31_8 : 24;
    } reg;
} smmu_pmcg_cidr3_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_12_0  : 13;
        u32 msi            :  1;
        u32 reserved_23_14 : 10;
        u32 stall_model    :  2;
        u32 reserved_31_26 :  6;
    } reg;
} smmu_s_idr0_t;

typedef union {
    u32 val;
    struct {
        u32 s_sidsize     :  6;
        u32 reserved_30_6 : 25;
        u32 secure_impl   :  1;
    } reg;
} smmu_s_idr1_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_5_0  :  6;
        u32 sams          :  1;
        u32 reserved_31_7 : 25;
    } reg;
} smmu_s_idr3_t;

typedef union {
    u32 val;
    struct {
        u32 smmuen         :  1;
        u32 reserved_1_1   :  1;
        u32 eventqen       :  1;
        u32 cmdqen         :  1;
        u32 reserved_4_4   :  1;
        u32 sif            :  1;
        u32 reserved_8_6   :  3;
        u32 nsstalld       :  1;
        u32 reserved_31_10 : 22;
    } reg;
} smmu_s_cr0_t;

typedef union {
    u32 val;
    struct {
        u32 smmuen         :  1;
        u32 reserved_1_1   :  1;
        u32 eventqen       :  1;
        u32 cmdqen         :  1;
        u32 reserved_4_4   :  1;
        u32 sif            :  1;
        u32 reserved_8_6   :  3;
        u32 nsstalld       :  1;
        u32 reserved_31_10 : 22;
    } reg;
} smmu_s_cr0ack_t;

typedef union {
    u32 val;
    struct {
        u32 queue_ic       :  2;
        u32 queue_oc       :  2;
        u32 queue_sh       :  2;
        u32 table_ic       :  2;
        u32 table_oc       :  2;
        u32 table_sh       :  2;
        u32 reserved_31_12 : 20;
    } reg;
} smmu_s_cr1_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_0_0  :  1;
        u32 recinvsid     :  1;
        u32 ptm           :  1;
        u32 reserved_31_3 : 29;
    } reg;
} smmu_s_cr2_t;

typedef union {
    u32 val;
    struct {
        u32 inv_all       :  1;
        u32 reserved_31_1 : 31;
    } reg;
} smmu_s_init_t;

typedef union {
    u32 val;
    struct {
        u32 memattr        :  4;
        u32 mtcfg          :  1;
        u32 reserved_7_5   :  3;
        u32 alloccfg       :  4;
        u32 shcfg          :  2;
        u32 nscfg          :  2;
        u32 privcfg        :  2;
        u32 instcfg        :  2;
        u32 abort          :  1;
        u32 reserved_30_21 : 10;
        u32 update         :  1;
    } reg;
} smmu_s_gbpa_t;

typedef union {
    u32 val;
    struct {
        u32 gerror_irqen  :  1;
        u32 reserved_1_1  :  1;
        u32 eventq_irqen  :  1;
        u32 reserved_31_3 : 29;
    } reg;
} smmu_s_irq_ctrl_t;

typedef union {
    u32 val;
    struct {
        u32 gerror_irqen  :  1;
        u32 reserved_1_1  :  1;
        u32 eventq_irqen  :  1;
        u32 reserved_31_3 : 29;
    } reg;
} smmu_s_irq_ctrlack_t;

typedef union {
    u32 val;
    struct {
        u32 cmdq_err           :  1;
        u32 reserved_1_1       :  1;
        u32 eventq_abt_err     :  1;
        u32 reserved_3_3       :  1;
        u32 msi_cmdq_abt_err   :  1;
        u32 msi_eventq_abt_err :  1;
        u32 reserved_6_6       :  1;
        u32 msi_gerror_abt_err :  1;
        u32 reserved_31_8      : 24;
    } reg;
} smmu_s_gerror_t;

typedef union {
    u32 val;
    struct {
        u32 cmdq_err           :  1;
        u32 reserved_1_1       :  1;
        u32 eventq_abt_err     :  1;
        u32 reserved_3_3       :  1;
        u32 msi_cmdq_abt_err   :  1;
        u32 msi_eventq_abt_err :  1;
        u32 reserved_6_6       :  1;
        u32 msi_gerror_abt_err :  1;
        u32 reserved_31_8      : 24;
    } reg;
} smmu_s_gerrorn_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_1_0 :  2;
        u32 addr         : 30;
    } reg;
} smmu_s_gerror_irq_cfg0_lo_t;

typedef union {
    u32 val;
    struct {
        u32 addr           : 16;
        u32 reserved_31_16 : 16;
    } reg;
} smmu_s_gerror_irq_cfg0_hi_t;

typedef union {
    u32 val;
    struct {
        u32 data       : 32;
    } reg;
} smmu_s_gerror_irq_cfg1_t;

typedef union {
    u32 val;
    struct {
        u32 memattr       :  4;
        u32 sh            :  2;
        u32 reserved_31_6 : 26;
    } reg;
} smmu_s_gerror_irq_cfg2_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_5_0 :  6;
        u32 addr         : 26;
    } reg;
} smmu_s_strtab_base_lo_t;

typedef union {
    u32 val;
    struct {
        u32 addr           : 16;
        u32 reserved_29_16 : 14;
        u32 ra             :  1;
        u32 reserved_31_31 :  1;
    } reg;
} smmu_s_strtab_base_hi_t;

typedef union {
    u32 val;
    struct {
        u32 log2size       :  6;
        u32 split          :  5;
        u32 reserved_15_11 :  5;
        u32 fmt            :  2;
        u32 reserved_31_18 : 14;
    } reg;
} smmu_s_strtab_base_cfg_t;

typedef union {
    u32 val;
    struct {
        u32 log2size   :  5;
        u32 addr       : 27;
    } reg;
} smmu_s_cmdq_base_lo_t;

typedef union {
    u32 val;
    struct {
        u32 addr           : 16;
        u32 reserved_29_16 : 14;
        u32 ra             :  1;
        u32 reserved_31_31 :  1;
    } reg;
} smmu_s_cmdq_base_hi_t;

typedef union {
    u32 val;
    struct {
        u32 wr             : 20;
        u32 reserved_31_20 : 12;
    } reg;
} smmu_s_cmdq_prod_t;

typedef union {
    u32 val;
    struct {
        u32 rd             : 20;
        u32 reserved_23_20 :  4;
        u32 err            :  7;
        u32 reserved_31_31 :  1;
    } reg;
} smmu_s_cmdq_cons_t;

typedef union {
    u32 val;
    struct {
        u32 log2size   :  5;
        u32 addr       : 27;
    } reg;
} smmu_s_eventq_base_lo_t;

typedef union {
    u32 val;
    struct {
        u32 addr           : 16;
        u32 reserved_29_16 : 14;
        u32 wa             :  1;
        u32 reserved_31_31 :  1;
    } reg;
} smmu_s_eventq_base_hi_t;

typedef union {
    u32 val;
    struct {
        u32 wr             : 20;
        u32 reserved_30_20 : 11;
        u32 ovflg          :  1;
    } reg;
} smmu_s_eventq_prod_t;

typedef union {
    u32 val;
    struct {
        u32 rd             : 20;
        u32 reserved_30_20 : 11;
        u32 ovackflg       :  1;
    } reg;
} smmu_s_eventq_cons_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_1_0 :  2;
        u32 addr         : 30;
    } reg;
} smmu_s_eventq_irq_cfg0_lo_t;

typedef union {
    u32 val;
    struct {
        u32 addr           : 16;
        u32 reserved_31_16 : 16;
    } reg;
} smmu_s_eventq_irq_cfg0_hi_t;

typedef union {
    u32 val;
    struct {
        u32 data       : 32;
    } reg;
} smmu_s_eventq_irq_cfg1_t;

typedef union {
    u32 val;
    struct {
        u32 memattr       :  4;
        u32 sh            :  2;
        u32 reserved_31_6 : 26;
    } reg;
} smmu_s_eventq_irq_cfg2_t;

typedef union {
    u32 val;
    struct {
        u32 aux0       :  1;
        u32 aux1       :  1;
        u32 aux2       :  1;
        u32 aux3       :  1;
        u32 aux4       :  1;
        u32 aux5       :  1;
        u32 aux6       :  1;
        u32 aux7       :  1;
        u32 wcs1l0_dis :  1;
        u32 wcs1l1_dis :  1;
        u32 wcs1l2_dis :  1;
        u32 wcs1l3_dis :  1;
        u32 wcs2l0_dis :  1;
        u32 wcs2l1_dis :  1;
        u32 wcs2l2_dis :  1;
        u32 wcs2l3_dis :  1;
        u32 aux16      :  1;
        u32 aux17      :  1;
        u32 aux18      :  1;
        u32 aux19      :  1;
        u32 aux20      :  1;
        u32 aux21      :  1;
        u32 aux22      :  1;
        u32 aux23      :  1;
        u32 aux24      :  1;
        u32 aux25      :  1;
        u32 aux26      :  1;
        u32 aux27      :  1;
        u32 aux28      :  1;
        u32 aux29      :  1;
        u32 aux30      :  1;
        u32 aux31      :  1;
    } reg;
} tcu_ctrl_t;

typedef union {
    u32 val;
    struct {
        u32 qos_ptw0       :  4;
        u32 qos_ptw1       :  4;
        u32 qos_ptw2       :  4;
        u32 qos_ptw3       :  4;
        u32 qos_queue      :  4;
        u32 qos_msi        :  4;
        u32 qos_dvmsync    :  4;
        u32 reserved_31_28 :  4;
    } reg;
} tcu_qos_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_3_0   :  4;
        u32 xlate_slots    : 12;
        u32 reserved_31_16 : 16;
    } reg;
} tcu_cfg_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_3_0    :  4;
        u32 gnt_xlate_slots : 12;
        u32 reserved_31_16  : 16;
    } reg;
} tcu_status_t;

typedef union {
    u32 val;
    struct {
        u32 ns_uarch      :  1;
        u32 ns_ras        :  1;
        u32 reserved_2_2  :  1;
        u32 ns_init       :  1;
        u32 reserved_31_4 : 28;
    } reg;
} tcu_scr_t;

typedef union {
    u32 val;
    struct {
        u32 ed            :  2;
        u32 reserved_5_2  :  4;
        u32 fi            :  2;
        u32 reserved_31_8 : 24;
    } reg;
} tcu_errfr_lo_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_31_0 : 32;
    } reg;
} tcu_errfr_hi_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_2_0  :  3;
        u32 fi            :  1;
        u32 reserved_31_4 : 28;
    } reg;
} tcu_errctlr_lo_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_31_0 : 32;
    } reg;
} tcu_errctlr_hi_t;

typedef union {
    u32 val;
    struct {
        u32 serr           :  8;
        u32 ierr           :  8;
        u32 reserved_23_16 :  8;
        u32 ce             :  2;
        u32 reserved_26_26 :  1;
        u32 of             :  1;
        u32 reserved_29_28 :  2;
        u32 v              :  1;
        u32 reserved_31_31 :  1;
    } reg;
} tcu_errstatus_lo_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_31_0 : 32;
    } reg;
} tcu_errstatus_hi_t;

typedef union {
    u32 val;
    struct {
        u32 dwc           :  1;
        u32 twc           :  1;
        u32 dcc           :  1;
        u32 tcc           :  1;
        u32 reserved_31_4 : 28;
    } reg;
} tcu_errgen_lo_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_31_0 : 32;
    } reg;
} tcu_errgen_hi_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl0_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl1_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl2_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl3_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl4_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl5_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl6_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl7_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl8_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl9_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl10_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl11_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl12_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl13_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl14_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl15_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl16_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl17_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl18_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl19_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl20_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl21_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl22_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl23_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl24_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl25_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl26_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl27_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl28_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl29_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl30_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl31_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl32_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl33_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl34_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl35_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl36_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl37_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl38_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl39_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl40_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl41_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl42_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl43_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl44_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl45_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl46_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl47_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl48_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl49_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl50_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl51_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl52_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl53_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl54_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl55_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl56_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl57_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl58_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl59_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl60_t;

typedef union {
    u32 val;
    struct {
        u32 pri_level     :  2;
        u32 reserved_3_2  :  2;
        u32 dis_dvm       :  1;
        u32 reserved_31_5 : 27;
    } reg;
} tcu_node_ctrl61_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status0_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status1_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status2_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status3_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status4_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status5_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status6_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status7_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status8_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status9_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status10_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status11_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status12_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status13_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status14_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status15_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status16_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status17_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status18_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status19_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status20_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status21_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status22_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status23_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status24_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status25_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status26_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status27_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status28_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status29_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status30_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status31_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status32_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status33_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status34_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status35_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status36_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status37_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status38_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status39_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status40_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status41_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status42_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status43_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status44_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status45_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status46_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status47_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status48_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status49_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status50_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status51_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status52_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status53_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status54_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status55_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status56_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status57_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status58_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status59_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status60_t;

typedef union {
    u32 val;
    struct {
        u32 connected     :  1;
        u32 ats           :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tcu_node_status61_t;

typedef union {
    u32 val;
    struct {
        u32 wr             : 20;
        u32 reserved_30_20 : 11;
        u32 ovflg          :  1;
    } reg;
} smmu_eventq_prod_t;

typedef union {
    u32 val;
    struct {
        u32 rd             : 20;
        u32 reserved_30_20 : 11;
        u32 ovackflg       :  1;
    } reg;
} smmu_eventq_cons_t;

typedef union {
    u32 val;
    struct {
        u32 wr             : 20;
        u32 reserved_30_20 : 11;
        u32 ovflg          :  1;
    } reg;
} smmu_priq_prod_t;

typedef union {
    u32 val;
    struct {
        u32 rd             : 20;
        u32 reserved_30_20 : 11;
        u32 ovackflg       :  1;
    } reg;
} smmu_priq_cons_t;

typedef union {
    u32 val;
    struct {
        u32 counter_value : 32;
    } reg;
} smmu_pmcg_evcntr0_t;

typedef union {
    u32 val;
    struct {
        u32 counter_value : 32;
    } reg;
} smmu_pmcg_evcntr1_t;

typedef union {
    u32 val;
    struct {
        u32 counter_value : 32;
    } reg;
} smmu_pmcg_evcntr2_t;

typedef union {
    u32 val;
    struct {
        u32 counter_value : 32;
    } reg;
} smmu_pmcg_evcntr3_t;

typedef union {
    u32 val;
    struct {
        u32 shadow_counter_value : 32;
    } reg;
} smmu_pmcg_svr0_t;

typedef union {
    u32 val;
    struct {
        u32 shadow_counter_value : 32;
    } reg;
} smmu_pmcg_svr1_t;

typedef union {
    u32 val;
    struct {
        u32 shadow_counter_value : 32;
    } reg;
} smmu_pmcg_svr2_t;

typedef union {
    u32 val;
    struct {
        u32 shadow_counter_value : 32;
    } reg;
} smmu_pmcg_svr3_t;

typedef union {
    u32 val;
    struct {
        u32 ovs           :  4;
        u32 reserved_31_4 : 28;
    } reg;
} smmu_pmcg_ovsclr0_t;

typedef union {
    u32 val;
    struct {
        u32 ovs           :  4;
        u32 reserved_31_4 : 28;
    } reg;
} smmu_pmcg_ovsset0_t;

typedef union {
    u32 val;
    struct {
        u32 capture       :  1;
        u32 reserved_31_1 : 31;
    } reg;
} smmu_pmcg_capr_t;

#endif
