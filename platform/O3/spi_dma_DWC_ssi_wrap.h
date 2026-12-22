
#define DWC_ssi_address_block_BaseAddress 0x0

#define CTRLR0 (DWC_ssi_address_block_BaseAddress + 0x0)
#define CTRLR0_RegisterSize 32
#define CTRLR0_RegisterResetValue 0x7
#define CTRLR0_RegisterResetMask 0xffffffff

#define CTRLR0_DFS_BitAddressOffset 0
#define CTRLR0_DFS_RegisterSize 5

#define CTRLR0_RSVD_CTRLR0_5_BitAddressOffset 5
#define CTRLR0_RSVD_CTRLR0_5_RegisterSize 1

#define CTRLR0_FRF_BitAddressOffset 6
#define CTRLR0_FRF_RegisterSize 2

#define CTRLR0_SCPH_BitAddressOffset 8
#define CTRLR0_SCPH_RegisterSize 1

#define CTRLR0_SCPOL_BitAddressOffset 9
#define CTRLR0_SCPOL_RegisterSize 1

#define CTRLR0_TMOD_BitAddressOffset 10
#define CTRLR0_TMOD_RegisterSize 2

#define CTRLR0_RSVD_CTRLR0_12_BitAddressOffset 12
#define CTRLR0_RSVD_CTRLR0_12_RegisterSize 1

#define CTRLR0_SRL_BitAddressOffset 13
#define CTRLR0_SRL_RegisterSize 1

#define CTRLR0_SSTE_BitAddressOffset 14
#define CTRLR0_SSTE_RegisterSize 1

#define CTRLR0_RSVD_CTRLR0_15_BitAddressOffset 15
#define CTRLR0_RSVD_CTRLR0_15_RegisterSize 1

#define CTRLR0_CFS_BitAddressOffset 16
#define CTRLR0_CFS_RegisterSize 4

#define CTRLR0_RSVD_CTRLR0_20_21_BitAddressOffset 20
#define CTRLR0_RSVD_CTRLR0_20_21_RegisterSize 2

#define CTRLR0_SPI_FRF_BitAddressOffset 22
#define CTRLR0_SPI_FRF_RegisterSize 2

#define CTRLR0_RSVD_CTRLR0_24_BitAddressOffset 24
#define CTRLR0_RSVD_CTRLR0_24_RegisterSize 1

#define CTRLR0_RSVD_CTRLR0_25_BitAddressOffset 25
#define CTRLR0_RSVD_CTRLR0_25_RegisterSize 1

#define CTRLR0_RSVD_CTRLR0_26_BitAddressOffset 26
#define CTRLR0_RSVD_CTRLR0_26_RegisterSize 1

#define CTRLR0_RSVD_CTRLR0_27_BitAddressOffset 27
#define CTRLR0_RSVD_CTRLR0_27_RegisterSize 1

#define CTRLR0_RSVD_CTRLR0_28_30_BitAddressOffset 28
#define CTRLR0_RSVD_CTRLR0_28_30_RegisterSize 3

#define CTRLR0_RSVD_CTRLR0_31_BitAddressOffset 31
#define CTRLR0_RSVD_CTRLR0_31_RegisterSize 1

#define CTRLR1 (DWC_ssi_address_block_BaseAddress + 0x4)
#define CTRLR1_RegisterSize 32
#define CTRLR1_RegisterResetValue 0x0
#define CTRLR1_RegisterResetMask 0xffffffff

#define CTRLR1_NDF_BitAddressOffset 0
#define CTRLR1_NDF_RegisterSize 16

#define CTRLR1_RSVD_CTRLR1_BitAddressOffset 16
#define CTRLR1_RSVD_CTRLR1_RegisterSize 16

#define SSIENR (DWC_ssi_address_block_BaseAddress + 0x8)
#define SSIENR_RegisterSize 32
#define SSIENR_RegisterResetValue 0x0
#define SSIENR_RegisterResetMask 0xffffffff

#define SSIENR_SSIC_EN_BitAddressOffset 0
#define SSIENR_SSIC_EN_RegisterSize 1

#define SSIENR_RSVD_SSIENR_BitAddressOffset 1
#define SSIENR_RSVD_SSIENR_RegisterSize 31

#define MWCR (DWC_ssi_address_block_BaseAddress + 0xc)
#define MWCR_RegisterSize 32
#define MWCR_RegisterResetValue 0x0
#define MWCR_RegisterResetMask 0xffffffff

#define MWCR_MWMOD_BitAddressOffset 0
#define MWCR_MWMOD_RegisterSize 1

#define MWCR_MDD_BitAddressOffset 1
#define MWCR_MDD_RegisterSize 1

#define MWCR_MHS_BitAddressOffset 2
#define MWCR_MHS_RegisterSize 1

#define MWCR_RSVD_MWCR_BitAddressOffset 3
#define MWCR_RSVD_MWCR_RegisterSize 29

#define SER (DWC_ssi_address_block_BaseAddress + 0x10)
#define SER_RegisterSize 32
#define SER_RegisterResetValue 0x0
#define SER_RegisterResetMask 0xffffffff

#define SER_SER_BitAddressOffset 0
#define SER_SER_RegisterSize 4

#define SER_RSVD_SER_BitAddressOffset 4
#define SER_RSVD_SER_RegisterSize 28

#define BAUDR (DWC_ssi_address_block_BaseAddress + 0x14)
#define BAUDR_RegisterSize 32
#define BAUDR_RegisterResetValue 0x2
#define BAUDR_RegisterResetMask 0xffffffff

#define BAUDR_RSVD_BAUDR_0_BitAddressOffset 0
#define BAUDR_RSVD_BAUDR_0_RegisterSize 1

#define BAUDR_SCKDV_BitAddressOffset 1
#define BAUDR_SCKDV_RegisterSize 15

#define BAUDR_RSVD_BAUDR_16_31_BitAddressOffset 16
#define BAUDR_RSVD_BAUDR_16_31_RegisterSize 16

#define TXFTLR (DWC_ssi_address_block_BaseAddress + 0x18)
#define TXFTLR_RegisterSize 32
#define TXFTLR_RegisterResetValue 0x0
#define TXFTLR_RegisterResetMask 0xffffffff

#define TXFTLR_TFT_BitAddressOffset 0
#define TXFTLR_TFT_RegisterSize 8

#define TXFTLR_RSVD_TXFTLR_BitAddressOffset 8
#define TXFTLR_RSVD_TXFTLR_RegisterSize 8

#define TXFTLR_TXFTHR_BitAddressOffset 16
#define TXFTLR_TXFTHR_RegisterSize 11

#define TXFTLR_RSVD_TXFTHR_BitAddressOffset 27
#define TXFTLR_RSVD_TXFTHR_RegisterSize 5

#define RXFTLR (DWC_ssi_address_block_BaseAddress + 0x1c)
#define RXFTLR_RegisterSize 32
#define RXFTLR_RegisterResetValue 0x0
#define RXFTLR_RegisterResetMask 0xffffffff

#define RXFTLR_RFT_BitAddressOffset 0
#define RXFTLR_RFT_RegisterSize 8

#define RXFTLR_RSVD_RXFTLR_BitAddressOffset 8
#define RXFTLR_RSVD_RXFTLR_RegisterSize 24

#define TXFLR (DWC_ssi_address_block_BaseAddress + 0x20)
#define TXFLR_RegisterSize 32
#define TXFLR_RegisterResetValue 0x0
#define TXFLR_RegisterResetMask 0xffffffff

#define TXFLR_TXTFL_BitAddressOffset 0
#define TXFLR_TXTFL_RegisterSize 9

#define TXFLR_RSVD_TXFLR_BitAddressOffset 9
#define TXFLR_RSVD_TXFLR_RegisterSize 23

#define RXFLR (DWC_ssi_address_block_BaseAddress + 0x24)
#define RXFLR_RegisterSize 32
#define RXFLR_RegisterResetValue 0x0
#define RXFLR_RegisterResetMask 0xffffffff

#define RXFLR_RXTFL_BitAddressOffset 0
#define RXFLR_RXTFL_RegisterSize 9

#define RXFLR_RSVD_RXFLR_BitAddressOffset 9
#define RXFLR_RSVD_RXFLR_RegisterSize 23

#define SR (DWC_ssi_address_block_BaseAddress + 0x28)
#define SR_RegisterSize 32
#define SR_RegisterResetValue 0x6
#define SR_RegisterResetMask 0xffffffff

#define SR_BUSY_BitAddressOffset 0
#define SR_BUSY_RegisterSize 1

#define SR_TFNF_BitAddressOffset 1
#define SR_TFNF_RegisterSize 1

#define SR_TFE_BitAddressOffset 2
#define SR_TFE_RegisterSize 1

#define SR_RFNE_BitAddressOffset 3
#define SR_RFNE_RegisterSize 1

#define SR_RFF_BitAddressOffset 4
#define SR_RFF_RegisterSize 1

#define SR_RSVD_SR_5_BitAddressOffset 5
#define SR_RSVD_SR_5_RegisterSize 1

#define SR_DCOL_BitAddressOffset 6
#define SR_DCOL_RegisterSize 1

#define SR_RSVD_SR_7_14_BitAddressOffset 7
#define SR_RSVD_SR_7_14_RegisterSize 8

#define SR_CMPLTD_DF_BitAddressOffset 15
#define SR_CMPLTD_DF_RegisterSize 17

#define IMR (DWC_ssi_address_block_BaseAddress + 0x2c)
#define IMR_RegisterSize 32
#define IMR_RegisterResetValue 0x9be
#define IMR_RegisterResetMask 0xffffffff

#define IMR_TXEIM_BitAddressOffset 0
#define IMR_TXEIM_RegisterSize 1

#define IMR_TXOIM_BitAddressOffset 1
#define IMR_TXOIM_RegisterSize 1

#define IMR_RXUIM_BitAddressOffset 2
#define IMR_RXUIM_RegisterSize 1

#define IMR_RXOIM_BitAddressOffset 3
#define IMR_RXOIM_RegisterSize 1

#define IMR_RXFIM_BitAddressOffset 4
#define IMR_RXFIM_RegisterSize 1

#define IMR_MSTIM_BitAddressOffset 5
#define IMR_MSTIM_RegisterSize 1

#define IMR_RSVD_IMR_6_BitAddressOffset 6
#define IMR_RSVD_IMR_6_RegisterSize 1

#define IMR_TXUIM_BitAddressOffset 7
#define IMR_TXUIM_RegisterSize 1

#define IMR_AXIEM_BitAddressOffset 8
#define IMR_AXIEM_RegisterSize 1

#define IMR_RSVD_9_IMR_BitAddressOffset 9
#define IMR_RSVD_9_IMR_RegisterSize 1

#define IMR_RSVD_IMR_10_BitAddressOffset 10
#define IMR_RSVD_IMR_10_RegisterSize 1

#define IMR_DONEM_BitAddressOffset 11
#define IMR_DONEM_RegisterSize 1

#define IMR_RSVD_12_31_IMR_BitAddressOffset 12
#define IMR_RSVD_12_31_IMR_RegisterSize 20

#define ISR (DWC_ssi_address_block_BaseAddress + 0x30)
#define ISR_RegisterSize 32
#define ISR_RegisterResetValue 0x0
#define ISR_RegisterResetMask 0xffffffff

#define ISR_TXEIS_BitAddressOffset 0
#define ISR_TXEIS_RegisterSize 1

#define ISR_TXOIS_BitAddressOffset 1
#define ISR_TXOIS_RegisterSize 1

#define ISR_RXUIS_BitAddressOffset 2
#define ISR_RXUIS_RegisterSize 1

#define ISR_RXOIS_BitAddressOffset 3
#define ISR_RXOIS_RegisterSize 1

#define ISR_RXFIS_BitAddressOffset 4
#define ISR_RXFIS_RegisterSize 1

#define ISR_MSTIS_BitAddressOffset 5
#define ISR_MSTIS_RegisterSize 1

#define ISR_RSVD_ISR_6_BitAddressOffset 6
#define ISR_RSVD_ISR_6_RegisterSize 1

#define ISR_TXUIS_BitAddressOffset 7
#define ISR_TXUIS_RegisterSize 1

#define ISR_AXIES_BitAddressOffset 8
#define ISR_AXIES_RegisterSize 1

#define ISR_RSVD_9_ISR_BitAddressOffset 9
#define ISR_RSVD_9_ISR_RegisterSize 1

#define ISR_RSVD_ISR_10_BitAddressOffset 10
#define ISR_RSVD_ISR_10_RegisterSize 1

#define ISR_DONES_BitAddressOffset 11
#define ISR_DONES_RegisterSize 1

#define ISR_RSVD_12_31_ISR_BitAddressOffset 12
#define ISR_RSVD_12_31_ISR_RegisterSize 20

#define RISR (DWC_ssi_address_block_BaseAddress + 0x34)
#define RISR_RegisterSize 32
#define RISR_RegisterResetValue 0x0
#define RISR_RegisterResetMask 0xffffffff

#define RISR_TXEIR_BitAddressOffset 0
#define RISR_TXEIR_RegisterSize 1

#define RISR_TXOIR_BitAddressOffset 1
#define RISR_TXOIR_RegisterSize 1

#define RISR_RXUIR_BitAddressOffset 2
#define RISR_RXUIR_RegisterSize 1

#define RISR_RXOIR_BitAddressOffset 3
#define RISR_RXOIR_RegisterSize 1

#define RISR_RXFIR_BitAddressOffset 4
#define RISR_RXFIR_RegisterSize 1

#define RISR_MSTIR_BitAddressOffset 5
#define RISR_MSTIR_RegisterSize 1

#define RISR_RSVD_RISR_6_BitAddressOffset 6
#define RISR_RSVD_RISR_6_RegisterSize 1

#define RISR_TXUIR_BitAddressOffset 7
#define RISR_TXUIR_RegisterSize 1

#define RISR_AXIER_BitAddressOffset 8
#define RISR_AXIER_RegisterSize 1

#define RISR_RSVD_9_RISR_BitAddressOffset 9
#define RISR_RSVD_9_RISR_RegisterSize 1

#define RISR_RSVD_RISR_10_BitAddressOffset 10
#define RISR_RSVD_RISR_10_RegisterSize 1

#define RISR_DONER_BitAddressOffset 11
#define RISR_DONER_RegisterSize 1

#define RISR_RSVD_12_31_RISR_BitAddressOffset 12
#define RISR_RSVD_12_31_RISR_RegisterSize 20

#define TXEICR (DWC_ssi_address_block_BaseAddress + 0x38)
#define TXEICR_RegisterSize 32
#define TXEICR_RegisterResetValue 0x0
#define TXEICR_RegisterResetMask 0xffffffff

#define TXEICR_TXEICR_BitAddressOffset 0
#define TXEICR_TXEICR_RegisterSize 1

#define TXEICR_RSVD_TXEICR_BitAddressOffset 1
#define TXEICR_RSVD_TXEICR_RegisterSize 31

#define RXOICR (DWC_ssi_address_block_BaseAddress + 0x3c)
#define RXOICR_RegisterSize 32
#define RXOICR_RegisterResetValue 0x0
#define RXOICR_RegisterResetMask 0xffffffff

#define RXOICR_RXOICR_BitAddressOffset 0
#define RXOICR_RXOICR_RegisterSize 1

#define RXOICR_RSVD_RXOICR_BitAddressOffset 1
#define RXOICR_RSVD_RXOICR_RegisterSize 31

#define RXUICR (DWC_ssi_address_block_BaseAddress + 0x40)
#define RXUICR_RegisterSize 32
#define RXUICR_RegisterResetValue 0x0
#define RXUICR_RegisterResetMask 0xffffffff

#define RXUICR_RXUICR_BitAddressOffset 0
#define RXUICR_RXUICR_RegisterSize 1

#define RXUICR_RSVD_RXUICR_BitAddressOffset 1
#define RXUICR_RSVD_RXUICR_RegisterSize 31

#define MSTICR (DWC_ssi_address_block_BaseAddress + 0x44)
#define MSTICR_RegisterSize 32
#define MSTICR_RegisterResetValue 0x0
#define MSTICR_RegisterResetMask 0xffffffff

#define MSTICR_MSTICR_BitAddressOffset 0
#define MSTICR_MSTICR_RegisterSize 1

#define MSTICR_RSVD_MSTICR_BitAddressOffset 1
#define MSTICR_RSVD_MSTICR_RegisterSize 31

#define ICR (DWC_ssi_address_block_BaseAddress + 0x48)
#define ICR_RegisterSize 32
#define ICR_RegisterResetValue 0x0
#define ICR_RegisterResetMask 0xffffffff

#define ICR_ICR_BitAddressOffset 0
#define ICR_ICR_RegisterSize 1

#define ICR_RSVD_ICR_BitAddressOffset 1
#define ICR_RSVD_ICR_RegisterSize 31

#define DMACR (DWC_ssi_address_block_BaseAddress + 0x4c)
#define DMACR_RegisterSize 32
#define DMACR_RegisterResetValue 0x0
#define DMACR_RegisterResetMask 0xffffffff

#define DMACR_RSVD_DMACR_0_BitAddressOffset 0
#define DMACR_RSVD_DMACR_0_RegisterSize 1

#define DMACR_RSVD_DMACR_1_BitAddressOffset 1
#define DMACR_RSVD_DMACR_1_RegisterSize 1

#define DMACR_IDMAE_BitAddressOffset 2
#define DMACR_IDMAE_RegisterSize 1

#define DMACR_ATW_BitAddressOffset 3
#define DMACR_ATW_RegisterSize 2

#define DMACR_RSVD_DMACR5_BitAddressOffset 5
#define DMACR_RSVD_DMACR5_RegisterSize 1

#define DMACR_AINC_BitAddressOffset 6
#define DMACR_AINC_RegisterSize 1

#define DMACR_RSVD_DMACR7_BitAddressOffset 7
#define DMACR_RSVD_DMACR7_RegisterSize 1

#define DMACR_ACACHE_BitAddressOffset 8
#define DMACR_ACACHE_RegisterSize 4

#define DMACR_APROT_BitAddressOffset 12
#define DMACR_APROT_RegisterSize 3

#define DMACR_AID_BitAddressOffset 15
#define DMACR_AID_RegisterSize 4

#define DMACR_RSVD_DMACR_BitAddressOffset 19
#define DMACR_RSVD_DMACR_RegisterSize 13

#define AXIAWLEN (DWC_ssi_address_block_BaseAddress + 0x50)
#define AXIAWLEN_RegisterSize 32
#define AXIAWLEN_RegisterResetValue 0x700
#define AXIAWLEN_RegisterResetMask 0xffffffff

#define AXIAWLEN_RSVD_AXIAWLEN_BitAddressOffset 0
#define AXIAWLEN_RSVD_AXIAWLEN_RegisterSize 8

#define AXIAWLEN_AWLEN_BitAddressOffset 8
#define AXIAWLEN_AWLEN_RegisterSize 4

#define AXIAWLEN_RSVD_AXIAWLEN2_BitAddressOffset 12
#define AXIAWLEN_RSVD_AXIAWLEN2_RegisterSize 20

#define AXIARLEN (DWC_ssi_address_block_BaseAddress + 0x54)
#define AXIARLEN_RegisterSize 32
#define AXIARLEN_RegisterResetValue 0x700
#define AXIARLEN_RegisterResetMask 0xffffffff

#define AXIARLEN_RSVD_AXIARLEN_BitAddressOffset 0
#define AXIARLEN_RSVD_AXIARLEN_RegisterSize 8

#define AXIARLEN_ARLEN_BitAddressOffset 8
#define AXIARLEN_ARLEN_RegisterSize 4

#define AXIARLEN_RSVD_AXIARLEN2_BitAddressOffset 12
#define AXIARLEN_RSVD_AXIARLEN2_RegisterSize 20

#define IDR (DWC_ssi_address_block_BaseAddress + 0x58)
#define IDR_RegisterSize 32
#define IDR_RegisterResetValue 0xffffffff
#define IDR_RegisterResetMask 0xffffffff

#define IDR_IDCODE_BitAddressOffset 0
#define IDR_IDCODE_RegisterSize 32

#define SSIC_VERSION_ID (DWC_ssi_address_block_BaseAddress + 0x5c)
#define SSIC_VERSION_ID_RegisterSize 32
#define SSIC_VERSION_ID_RegisterResetValue 0x3230312a
#define SSIC_VERSION_ID_RegisterResetMask 0xffffffff

#define SSIC_VERSION_ID_SSIC_COMP_VERSION_BitAddressOffset 0
#define SSIC_VERSION_ID_SSIC_COMP_VERSION_RegisterSize 32

#define DR0 (DWC_ssi_address_block_BaseAddress + 0x60)
#define DR0_RegisterSize 32
#define DR0_RegisterResetValue 0x0
#define DR0_RegisterResetMask 0xffffffff

#define DR0_DR_BitAddressOffset 0
#define DR0_DR_RegisterSize 32

#define DR1 (DWC_ssi_address_block_BaseAddress + 0x64)
#define DR1_RegisterSize 32
#define DR1_RegisterResetValue 0x0
#define DR1_RegisterResetMask 0xffffffff

#define DR1_DR_BitAddressOffset 0
#define DR1_DR_RegisterSize 32

#define DR2 (DWC_ssi_address_block_BaseAddress + 0x68)
#define DR2_RegisterSize 32
#define DR2_RegisterResetValue 0x0
#define DR2_RegisterResetMask 0xffffffff

#define DR2_DR_BitAddressOffset 0
#define DR2_DR_RegisterSize 32

#define DR3 (DWC_ssi_address_block_BaseAddress + 0x6c)
#define DR3_RegisterSize 32
#define DR3_RegisterResetValue 0x0
#define DR3_RegisterResetMask 0xffffffff

#define DR3_DR_BitAddressOffset 0
#define DR3_DR_RegisterSize 32

#define DR4 (DWC_ssi_address_block_BaseAddress + 0x70)
#define DR4_RegisterSize 32
#define DR4_RegisterResetValue 0x0
#define DR4_RegisterResetMask 0xffffffff

#define DR4_DR_BitAddressOffset 0
#define DR4_DR_RegisterSize 32

#define DR5 (DWC_ssi_address_block_BaseAddress + 0x74)
#define DR5_RegisterSize 32
#define DR5_RegisterResetValue 0x0
#define DR5_RegisterResetMask 0xffffffff

#define DR5_DR_BitAddressOffset 0
#define DR5_DR_RegisterSize 32

#define DR6 (DWC_ssi_address_block_BaseAddress + 0x78)
#define DR6_RegisterSize 32
#define DR6_RegisterResetValue 0x0
#define DR6_RegisterResetMask 0xffffffff

#define DR6_DR_BitAddressOffset 0
#define DR6_DR_RegisterSize 32

#define DR7 (DWC_ssi_address_block_BaseAddress + 0x7c)
#define DR7_RegisterSize 32
#define DR7_RegisterResetValue 0x0
#define DR7_RegisterResetMask 0xffffffff

#define DR7_DR_BitAddressOffset 0
#define DR7_DR_RegisterSize 32

#define DR8 (DWC_ssi_address_block_BaseAddress + 0x80)
#define DR8_RegisterSize 32
#define DR8_RegisterResetValue 0x0
#define DR8_RegisterResetMask 0xffffffff

#define DR8_DR_BitAddressOffset 0
#define DR8_DR_RegisterSize 32

#define DR9 (DWC_ssi_address_block_BaseAddress + 0x84)
#define DR9_RegisterSize 32
#define DR9_RegisterResetValue 0x0
#define DR9_RegisterResetMask 0xffffffff

#define DR9_DR_BitAddressOffset 0
#define DR9_DR_RegisterSize 32

#define DR10 (DWC_ssi_address_block_BaseAddress + 0x88)
#define DR10_RegisterSize 32
#define DR10_RegisterResetValue 0x0
#define DR10_RegisterResetMask 0xffffffff

#define DR10_DR_BitAddressOffset 0
#define DR10_DR_RegisterSize 32

#define DR11 (DWC_ssi_address_block_BaseAddress + 0x8c)
#define DR11_RegisterSize 32
#define DR11_RegisterResetValue 0x0
#define DR11_RegisterResetMask 0xffffffff

#define DR11_DR_BitAddressOffset 0
#define DR11_DR_RegisterSize 32

#define DR12 (DWC_ssi_address_block_BaseAddress + 0x90)
#define DR12_RegisterSize 32
#define DR12_RegisterResetValue 0x0
#define DR12_RegisterResetMask 0xffffffff

#define DR12_DR_BitAddressOffset 0
#define DR12_DR_RegisterSize 32

#define DR13 (DWC_ssi_address_block_BaseAddress + 0x94)
#define DR13_RegisterSize 32
#define DR13_RegisterResetValue 0x0
#define DR13_RegisterResetMask 0xffffffff

#define DR13_DR_BitAddressOffset 0
#define DR13_DR_RegisterSize 32

#define DR14 (DWC_ssi_address_block_BaseAddress + 0x98)
#define DR14_RegisterSize 32
#define DR14_RegisterResetValue 0x0
#define DR14_RegisterResetMask 0xffffffff

#define DR14_DR_BitAddressOffset 0
#define DR14_DR_RegisterSize 32

#define DR15 (DWC_ssi_address_block_BaseAddress + 0x9c)
#define DR15_RegisterSize 32
#define DR15_RegisterResetValue 0x0
#define DR15_RegisterResetMask 0xffffffff

#define DR15_DR_BitAddressOffset 0
#define DR15_DR_RegisterSize 32

#define DR16 (DWC_ssi_address_block_BaseAddress + 0xa0)
#define DR16_RegisterSize 32
#define DR16_RegisterResetValue 0x0
#define DR16_RegisterResetMask 0xffffffff

#define DR16_DR_BitAddressOffset 0
#define DR16_DR_RegisterSize 32

#define DR17 (DWC_ssi_address_block_BaseAddress + 0xa4)
#define DR17_RegisterSize 32
#define DR17_RegisterResetValue 0x0
#define DR17_RegisterResetMask 0xffffffff

#define DR17_DR_BitAddressOffset 0
#define DR17_DR_RegisterSize 32

#define DR18 (DWC_ssi_address_block_BaseAddress + 0xa8)
#define DR18_RegisterSize 32
#define DR18_RegisterResetValue 0x0
#define DR18_RegisterResetMask 0xffffffff

#define DR18_DR_BitAddressOffset 0
#define DR18_DR_RegisterSize 32

#define DR19 (DWC_ssi_address_block_BaseAddress + 0xac)
#define DR19_RegisterSize 32
#define DR19_RegisterResetValue 0x0
#define DR19_RegisterResetMask 0xffffffff

#define DR19_DR_BitAddressOffset 0
#define DR19_DR_RegisterSize 32

#define DR20 (DWC_ssi_address_block_BaseAddress + 0xb0)
#define DR20_RegisterSize 32
#define DR20_RegisterResetValue 0x0
#define DR20_RegisterResetMask 0xffffffff

#define DR20_DR_BitAddressOffset 0
#define DR20_DR_RegisterSize 32

#define DR21 (DWC_ssi_address_block_BaseAddress + 0xb4)
#define DR21_RegisterSize 32
#define DR21_RegisterResetValue 0x0
#define DR21_RegisterResetMask 0xffffffff

#define DR21_DR_BitAddressOffset 0
#define DR21_DR_RegisterSize 32

#define DR22 (DWC_ssi_address_block_BaseAddress + 0xb8)
#define DR22_RegisterSize 32
#define DR22_RegisterResetValue 0x0
#define DR22_RegisterResetMask 0xffffffff

#define DR22_DR_BitAddressOffset 0
#define DR22_DR_RegisterSize 32

#define DR23 (DWC_ssi_address_block_BaseAddress + 0xbc)
#define DR23_RegisterSize 32
#define DR23_RegisterResetValue 0x0
#define DR23_RegisterResetMask 0xffffffff

#define DR23_DR_BitAddressOffset 0
#define DR23_DR_RegisterSize 32

#define DR24 (DWC_ssi_address_block_BaseAddress + 0xc0)
#define DR24_RegisterSize 32
#define DR24_RegisterResetValue 0x0
#define DR24_RegisterResetMask 0xffffffff

#define DR24_DR_BitAddressOffset 0
#define DR24_DR_RegisterSize 32

#define DR25 (DWC_ssi_address_block_BaseAddress + 0xc4)
#define DR25_RegisterSize 32
#define DR25_RegisterResetValue 0x0
#define DR25_RegisterResetMask 0xffffffff

#define DR25_DR_BitAddressOffset 0
#define DR25_DR_RegisterSize 32

#define DR26 (DWC_ssi_address_block_BaseAddress + 0xc8)
#define DR26_RegisterSize 32
#define DR26_RegisterResetValue 0x0
#define DR26_RegisterResetMask 0xffffffff

#define DR26_DR_BitAddressOffset 0
#define DR26_DR_RegisterSize 32

#define DR27 (DWC_ssi_address_block_BaseAddress + 0xcc)
#define DR27_RegisterSize 32
#define DR27_RegisterResetValue 0x0
#define DR27_RegisterResetMask 0xffffffff

#define DR27_DR_BitAddressOffset 0
#define DR27_DR_RegisterSize 32

#define DR28 (DWC_ssi_address_block_BaseAddress + 0xd0)
#define DR28_RegisterSize 32
#define DR28_RegisterResetValue 0x0
#define DR28_RegisterResetMask 0xffffffff

#define DR28_DR_BitAddressOffset 0
#define DR28_DR_RegisterSize 32

#define DR29 (DWC_ssi_address_block_BaseAddress + 0xd4)
#define DR29_RegisterSize 32
#define DR29_RegisterResetValue 0x0
#define DR29_RegisterResetMask 0xffffffff

#define DR29_DR_BitAddressOffset 0
#define DR29_DR_RegisterSize 32

#define DR30 (DWC_ssi_address_block_BaseAddress + 0xd8)
#define DR30_RegisterSize 32
#define DR30_RegisterResetValue 0x0
#define DR30_RegisterResetMask 0xffffffff

#define DR30_DR_BitAddressOffset 0
#define DR30_DR_RegisterSize 32

#define DR31 (DWC_ssi_address_block_BaseAddress + 0xdc)
#define DR31_RegisterSize 32
#define DR31_RegisterResetValue 0x0
#define DR31_RegisterResetMask 0xffffffff

#define DR31_DR_BitAddressOffset 0
#define DR31_DR_RegisterSize 32

#define DR32 (DWC_ssi_address_block_BaseAddress + 0xe0)
#define DR32_RegisterSize 32
#define DR32_RegisterResetValue 0x0
#define DR32_RegisterResetMask 0xffffffff

#define DR32_DR_BitAddressOffset 0
#define DR32_DR_RegisterSize 32

#define DR33 (DWC_ssi_address_block_BaseAddress + 0xe4)
#define DR33_RegisterSize 32
#define DR33_RegisterResetValue 0x0
#define DR33_RegisterResetMask 0xffffffff

#define DR33_DR_BitAddressOffset 0
#define DR33_DR_RegisterSize 32

#define DR34 (DWC_ssi_address_block_BaseAddress + 0xe8)
#define DR34_RegisterSize 32
#define DR34_RegisterResetValue 0x0
#define DR34_RegisterResetMask 0xffffffff

#define DR34_DR_BitAddressOffset 0
#define DR34_DR_RegisterSize 32

#define DR35 (DWC_ssi_address_block_BaseAddress + 0xec)
#define DR35_RegisterSize 32
#define DR35_RegisterResetValue 0x0
#define DR35_RegisterResetMask 0xffffffff

#define DR35_DR_BitAddressOffset 0
#define DR35_DR_RegisterSize 32

#define RX_SAMPLE_DELAY (DWC_ssi_address_block_BaseAddress + 0xf0)
#define RX_SAMPLE_DELAY_RegisterSize 32
#define RX_SAMPLE_DELAY_RegisterResetValue 0x0
#define RX_SAMPLE_DELAY_RegisterResetMask 0xffffffff

#define RX_SAMPLE_DELAY_RSD_BitAddressOffset 0
#define RX_SAMPLE_DELAY_RSD_RegisterSize 8

#define RX_SAMPLE_DELAY_RSVD0_RX_SAMPLE_DELAY_BitAddressOffset 8
#define RX_SAMPLE_DELAY_RSVD0_RX_SAMPLE_DELAY_RegisterSize 8

#define RX_SAMPLE_DELAY_RSVD_RX_SAMPLE_DELAY_16_BitAddressOffset 16
#define RX_SAMPLE_DELAY_RSVD_RX_SAMPLE_DELAY_16_RegisterSize 1

#define RX_SAMPLE_DELAY_RSVD1_RX_SAMPLE_DELAY_BitAddressOffset 17
#define RX_SAMPLE_DELAY_RSVD1_RX_SAMPLE_DELAY_RegisterSize 15

#define SPI_CTRLR0 (DWC_ssi_address_block_BaseAddress + 0xf4)
#define SPI_CTRLR0_RegisterSize 32
#define SPI_CTRLR0_RegisterResetValue 0x40000200
#define SPI_CTRLR0_RegisterResetMask 0xffffffff

#define SPI_CTRLR0_TRANS_TYPE_BitAddressOffset 0
#define SPI_CTRLR0_TRANS_TYPE_RegisterSize 2

#define SPI_CTRLR0_ADDR_L_BitAddressOffset 2
#define SPI_CTRLR0_ADDR_L_RegisterSize 4

#define SPI_CTRLR0_RSVD_SPI_CTRLR0_6_BitAddressOffset 6
#define SPI_CTRLR0_RSVD_SPI_CTRLR0_6_RegisterSize 1

#define SPI_CTRLR0_RSVD_SPI_CTRLR0_7_BitAddressOffset 7
#define SPI_CTRLR0_RSVD_SPI_CTRLR0_7_RegisterSize 1

#define SPI_CTRLR0_INST_L_BitAddressOffset 8
#define SPI_CTRLR0_INST_L_RegisterSize 2

#define SPI_CTRLR0_RSVD_SPI_CTRLR0_10_BitAddressOffset 10
#define SPI_CTRLR0_RSVD_SPI_CTRLR0_10_RegisterSize 1

#define SPI_CTRLR0_WAIT_CYCLES_BitAddressOffset 11
#define SPI_CTRLR0_WAIT_CYCLES_RegisterSize 5

#define SPI_CTRLR0_RSVD_SPI_CTRLR0_16_BitAddressOffset 16
#define SPI_CTRLR0_RSVD_SPI_CTRLR0_16_RegisterSize 1

#define SPI_CTRLR0_RSVD_SPI_CTRLR0_17_BitAddressOffset 17
#define SPI_CTRLR0_RSVD_SPI_CTRLR0_17_RegisterSize 1

#define SPI_CTRLR0_RSVD_SPI_CTRLR0_18_BitAddressOffset 18
#define SPI_CTRLR0_RSVD_SPI_CTRLR0_18_RegisterSize 1

#define SPI_CTRLR0_RSVD_SPI_CTRLR0_19_BitAddressOffset 19
#define SPI_CTRLR0_RSVD_SPI_CTRLR0_19_RegisterSize 1

#define SPI_CTRLR0_RSVD_SPI_CTRLR0_20_BitAddressOffset 20
#define SPI_CTRLR0_RSVD_SPI_CTRLR0_20_RegisterSize 1

#define SPI_CTRLR0_RSVD_SPI_CTRLR0_21_BitAddressOffset 21
#define SPI_CTRLR0_RSVD_SPI_CTRLR0_21_RegisterSize 1

#define SPI_CTRLR0_RSVD_SPI_CTRLR0_22_BitAddressOffset 22
#define SPI_CTRLR0_RSVD_SPI_CTRLR0_22_RegisterSize 1

#define SPI_CTRLR0_RSVD_SPI_CTRLR0_23_BitAddressOffset 23
#define SPI_CTRLR0_RSVD_SPI_CTRLR0_23_RegisterSize 1

#define SPI_CTRLR0_RSVD_SPI_CTRLR0_24_BitAddressOffset 24
#define SPI_CTRLR0_RSVD_SPI_CTRLR0_24_RegisterSize 1

#define SPI_CTRLR0_RSVD_SPI_CTRLR0_25_BitAddressOffset 25
#define SPI_CTRLR0_RSVD_SPI_CTRLR0_25_RegisterSize 1

#define SPI_CTRLR0_RSVD_SPI_CTRLR0_26_27_BitAddressOffset 26
#define SPI_CTRLR0_RSVD_SPI_CTRLR0_26_27_RegisterSize 2

#define SPI_CTRLR0_RSVD_SPI_CTRLR0_28_BitAddressOffset 28
#define SPI_CTRLR0_RSVD_SPI_CTRLR0_28_RegisterSize 1

#define SPI_CTRLR0_RSVD_SPI_CTRLR0_29_BitAddressOffset 29
#define SPI_CTRLR0_RSVD_SPI_CTRLR0_29_RegisterSize 1

#define SPI_CTRLR0_CLK_STRETCH_EN_BitAddressOffset 30
#define SPI_CTRLR0_CLK_STRETCH_EN_RegisterSize 1

#define SPI_CTRLR0_RSVD_SPI_CTRLR0_BitAddressOffset 31
#define SPI_CTRLR0_RSVD_SPI_CTRLR0_RegisterSize 1

#define DWC_ssi_address_block2_BaseAddress 0x100

#define SPI_CTRLR1 (DWC_ssi_address_block2_BaseAddress + 0x18)
#define SPI_CTRLR1_RegisterSize 32
#define SPI_CTRLR1_RegisterResetValue 0x0
#define SPI_CTRLR1_RegisterResetMask 0xffffffff

#define SPI_CTRLR1_RSVD_SPI_CTRLR1_0_2_BitAddressOffset 0
#define SPI_CTRLR1_RSVD_SPI_CTRLR1_0_2_RegisterSize 3

#define SPI_CTRLR1_RSVD_SPI_CTRLR1_3_4_BitAddressOffset 3
#define SPI_CTRLR1_RSVD_SPI_CTRLR1_3_4_RegisterSize 2

#define SPI_CTRLR1_RSVD_SPI_CTRLR1_5_8_BitAddressOffset 5
#define SPI_CTRLR1_RSVD_SPI_CTRLR1_5_8_RegisterSize 4

#define SPI_CTRLR1_RSVD_SPI_CTRLR1_BitAddressOffset 9
#define SPI_CTRLR1_RSVD_SPI_CTRLR1_RegisterSize 7

#define SPI_CTRLR1_CS_MIN_HIGH_BitAddressOffset 16
#define SPI_CTRLR1_CS_MIN_HIGH_RegisterSize 4

#define SPI_CTRLR1_RSVD_SPI_CTRLR1_20_31_BitAddressOffset 20
#define SPI_CTRLR1_RSVD_SPI_CTRLR1_20_31_RegisterSize 12

#define SPIDR (DWC_ssi_address_block2_BaseAddress + 0x20)
#define SPIDR_RegisterSize 32
#define SPIDR_RegisterResetValue 0x0
#define SPIDR_RegisterResetMask 0xffffffff

#define SPIDR_SPI_INST_BitAddressOffset 0
#define SPIDR_SPI_INST_RegisterSize 16

#define SPIDR_RSVD_SPIDR_BitAddressOffset 16
#define SPIDR_RSVD_SPIDR_RegisterSize 16

#define SPIAR (DWC_ssi_address_block2_BaseAddress + 0x24)
#define SPIAR_RegisterSize 32
#define SPIAR_RegisterResetValue 0x0
#define SPIAR_RegisterResetMask 0xffffffff

#define SPIAR_SDAR_BitAddressOffset 0
#define SPIAR_SDAR_RegisterSize 32

#define AXIAR0 (DWC_ssi_address_block2_BaseAddress + 0x28)
#define AXIAR0_RegisterSize 32
#define AXIAR0_RegisterResetValue 0x0
#define AXIAR0_RegisterResetMask 0xffffffff

#define AXIAR0_AXIAR_0_31_BitAddressOffset 0
#define AXIAR0_AXIAR_0_31_RegisterSize 32

#define AXIAR1 (DWC_ssi_address_block2_BaseAddress + 0x2c)
#define AXIAR1_RegisterSize 32
#define AXIAR1_RegisterResetValue 0x0
#define AXIAR1_RegisterResetMask 0xffffffff

#define AXIAR1_AXIAR_32_63_BitAddressOffset 0
#define AXIAR1_AXIAR_32_63_RegisterSize 4

#define AXIAR1_RSVD_AXIAR1_BitAddressOffset 4
#define AXIAR1_RSVD_AXIAR1_RegisterSize 28

#define AXIECR (DWC_ssi_address_block2_BaseAddress + 0x30)
#define AXIECR_RegisterSize 32
#define AXIECR_RegisterResetValue 0x0
#define AXIECR_RegisterResetMask 0xffffffff

#define AXIECR_AXIECR_BitAddressOffset 0
#define AXIECR_AXIECR_RegisterSize 1

#define AXIECR_RSVD_AXIECR_BitAddressOffset 1
#define AXIECR_RSVD_AXIECR_RegisterSize 31

#define DONECR (DWC_ssi_address_block2_BaseAddress + 0x34)
#define DONECR_RegisterSize 32
#define DONECR_RegisterResetValue 0x0
#define DONECR_RegisterResetMask 0xffffffff

#define DONECR_DONECR_BitAddressOffset 0
#define DONECR_DONECR_RegisterSize 1

#define DONECR_RSVD_DONECR_BitAddressOffset 1
#define DONECR_RSVD_DONECR_RegisterSize 31
