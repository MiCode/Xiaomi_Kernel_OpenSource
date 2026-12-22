
#define DWC_ssi_bridge_block_BaseAddress 0x0

#define CTRLR0 (DWC_ssi_bridge_block_BaseAddress + 0x0)
#define CTRLR0_RegisterSize 32
#define CTRLR0_RegisterResetValue 0x0
#define CTRLR0_RegisterResetMask 0xffffffff

#define CTRLR0_RSVD_CTRLR0_7_BitAddressOffset 0
#define CTRLR0_RSVD_CTRLR0_7_RegisterSize 8

#define CTRLR0_SCPH_BitAddressOffset 8
#define CTRLR0_SCPH_RegisterSize 1

#define CTRLR0_SCPOL_BitAddressOffset 9
#define CTRLR0_SCPOL_RegisterSize 1

#define CTRLR0_RSVD_CTRLR9_31_BitAddressOffset 10
#define CTRLR0_RSVD_CTRLR9_31_RegisterSize 22

#define SSIENR (DWC_ssi_bridge_block_BaseAddress + 0x8)
#define SSIENR_RegisterSize 32
#define SSIENR_RegisterResetValue 0x1
#define SSIENR_RegisterResetMask 0xffffffff

#define SSIENR_SSIC_EN_BitAddressOffset 0
#define SSIENR_SSIC_EN_RegisterSize 1

#define SSIENR_RSVD_SSIENR_BitAddressOffset 1
#define SSIENR_RSVD_SSIENR_RegisterSize 31

#define RXFBTR (DWC_ssi_bridge_block_BaseAddress + 0x14)
#define RXFBTR_RegisterSize 32
#define RXFBTR_RegisterResetValue 0x0
#define RXFBTR_RegisterResetMask 0xffffffff

#define RXFBTR_RXFBTL_BitAddressOffset 0
#define RXFBTR_RXFBTL_RegisterSize 5

#define RXFBTR_RSVD_RXFBTR_BitAddressOffset 5
#define RXFBTR_RSVD_RXFBTR_RegisterSize 27

#define TXFTLR (DWC_ssi_bridge_block_BaseAddress + 0x18)
#define TXFTLR_RegisterSize 32
#define TXFTLR_RegisterResetValue 0x0
#define TXFTLR_RegisterResetMask 0xffffffff

#define TXFTLR_TFT_BitAddressOffset 0
#define TXFTLR_TFT_RegisterSize 5

#define TXFTLR_RSVD_TXFTLR_BitAddressOffset 5
#define TXFTLR_RSVD_TXFTLR_RegisterSize 27

#define RXFTLR (DWC_ssi_bridge_block_BaseAddress + 0x1c)
#define RXFTLR_RegisterSize 32
#define RXFTLR_RegisterResetValue 0x0
#define RXFTLR_RegisterResetMask 0xffffffff

#define RXFTLR_RFT_BitAddressOffset 0
#define RXFTLR_RFT_RegisterSize 5

#define RXFTLR_RSVD_RXFTLR_BitAddressOffset 5
#define RXFTLR_RSVD_RXFTLR_RegisterSize 27

#define SR (DWC_ssi_bridge_block_BaseAddress + 0x28)
#define SR_RegisterSize 32
#define SR_RegisterResetValue 0x0
#define SR_RegisterResetMask 0xffffffff

#define SR_BUSY_BitAddressOffset 0
#define SR_BUSY_RegisterSize 1

#define SR_RSVD_SR_BitAddressOffset 1
#define SR_RSVD_SR_RegisterSize 31

#define IMR (DWC_ssi_bridge_block_BaseAddress + 0x2c)
#define IMR_RegisterSize 32
#define IMR_RegisterResetValue 0x388
#define IMR_RegisterResetMask 0xffffffff

#define IMR_TXEIM_BitAddressOffset 0
#define IMR_TXEIM_RegisterSize 1

#define IMR_RSVD_IMR1_2_BitAddressOffset 1
#define IMR_RSVD_IMR1_2_RegisterSize 2

#define IMR_RXOIM_BitAddressOffset 3
#define IMR_RXOIM_RegisterSize 1

#define IMR_RXFIM_BitAddressOffset 4
#define IMR_RXFIM_RegisterSize 1

#define IMR_RSVD_IMR5_6_BitAddressOffset 5
#define IMR_RSVD_IMR5_6_RegisterSize 2

#define IMR_TXUIM_BitAddressOffset 7
#define IMR_TXUIM_RegisterSize 1

#define IMR_AHBEM_BitAddressOffset 8
#define IMR_AHBEM_RegisterSize 1

#define IMR_SPIMEM_BitAddressOffset 9
#define IMR_SPIMEM_RegisterSize 1

#define IMR_RSVD_IMR10_31_BitAddressOffset 10
#define IMR_RSVD_IMR10_31_RegisterSize 22

#define ISR (DWC_ssi_bridge_block_BaseAddress + 0x30)
#define ISR_RegisterSize 32
#define ISR_RegisterResetValue 0x0
#define ISR_RegisterResetMask 0xffffffff

#define ISR_TXEIS_BitAddressOffset 0
#define ISR_TXEIS_RegisterSize 1

#define ISR_RSVD_ISR1_2_BitAddressOffset 1
#define ISR_RSVD_ISR1_2_RegisterSize 2

#define ISR_RXOIS_BitAddressOffset 3
#define ISR_RXOIS_RegisterSize 1

#define ISR_RXFIS_BitAddressOffset 4
#define ISR_RXFIS_RegisterSize 1

#define ISR_RSVD_IMR5_6_BitAddressOffset 5
#define ISR_RSVD_IMR5_6_RegisterSize 2

#define ISR_TXUIS_BitAddressOffset 7
#define ISR_TXUIS_RegisterSize 1

#define ISR_AHBES_BitAddressOffset 8
#define ISR_AHBES_RegisterSize 1

#define ISR_SPIMES_BitAddressOffset 9
#define ISR_SPIMES_RegisterSize 1

#define ISR_RSVD_ISR10_31_BitAddressOffset 10
#define ISR_RSVD_ISR10_31_RegisterSize 22

#define RISR (DWC_ssi_bridge_block_BaseAddress + 0x34)
#define RISR_RegisterSize 32
#define RISR_RegisterResetValue 0x1
#define RISR_RegisterResetMask 0xffffffff

#define RISR_TXEIR_BitAddressOffset 0
#define RISR_TXEIR_RegisterSize 1

#define RISR_RSVD_RISR1_2_BitAddressOffset 1
#define RISR_RSVD_RISR1_2_RegisterSize 2

#define RISR_RXOIR_BitAddressOffset 3
#define RISR_RXOIR_RegisterSize 1

#define RISR_RXFIR_BitAddressOffset 4
#define RISR_RXFIR_RegisterSize 1

#define RISR_RSVD_RISR5_6_BitAddressOffset 5
#define RISR_RSVD_RISR5_6_RegisterSize 2

#define RISR_TXUIR_BitAddressOffset 7
#define RISR_TXUIR_RegisterSize 1

#define RISR_AHBER_BitAddressOffset 8
#define RISR_AHBER_RegisterSize 1

#define RISR_SPIMER_BitAddressOffset 9
#define RISR_SPIMER_RegisterSize 1

#define RISR_RSVD_ISR10_31_BitAddressOffset 10
#define RISR_RSVD_ISR10_31_RegisterSize 22

#define TXUICR (DWC_ssi_bridge_block_BaseAddress + 0x38)
#define TXUICR_RegisterSize 32
#define TXUICR_RegisterResetValue 0x0
#define TXUICR_RegisterResetMask 0xffffffff

#define TXUICR_TXUICR_BitAddressOffset 0
#define TXUICR_TXUICR_RegisterSize 1

#define TXUICR_RSVD_TXUICR_BitAddressOffset 1
#define TXUICR_RSVD_TXUICR_RegisterSize 31

#define RXOICR (DWC_ssi_bridge_block_BaseAddress + 0x3c)
#define RXOICR_RegisterSize 32
#define RXOICR_RegisterResetValue 0x0
#define RXOICR_RegisterResetMask 0xffffffff

#define RXOICR_RXOICR_BitAddressOffset 0
#define RXOICR_RXOICR_RegisterSize 1

#define RXOICR_RSVD_RXOICR_BitAddressOffset 1
#define RXOICR_RSVD_RXOICR_RegisterSize 31

#define SPIMECR (DWC_ssi_bridge_block_BaseAddress + 0x40)
#define SPIMECR_RegisterSize 32
#define SPIMECR_RegisterResetValue 0x0
#define SPIMECR_RegisterResetMask 0xffffffff

#define SPIMECR_SPIMECR_BitAddressOffset 0
#define SPIMECR_SPIMECR_RegisterSize 1

#define SPIMECR_RSVD_SPIMECR_BitAddressOffset 1
#define SPIMECR_RSVD_SPIMECR_RegisterSize 31

#define AHBECR (DWC_ssi_bridge_block_BaseAddress + 0x44)
#define AHBECR_RegisterSize 32
#define AHBECR_RegisterResetValue 0x0
#define AHBECR_RegisterResetMask 0xffffffff

#define AHBECR_AHBECR_BitAddressOffset 0
#define AHBECR_AHBECR_RegisterSize 1

#define AHBECR_RSVD_AHBECR_BitAddressOffset 1
#define AHBECR_RSVD_AHBECR_RegisterSize 31

#define ICR (DWC_ssi_bridge_block_BaseAddress + 0x48)
#define ICR_RegisterSize 32
#define ICR_RegisterResetValue 0x0
#define ICR_RegisterResetMask 0xffffffff

#define ICR_ICR_BitAddressOffset 0
#define ICR_ICR_RegisterSize 1

#define ICR_RSVD_ICR_BitAddressOffset 1
#define ICR_RSVD_ICR_RegisterSize 31

#define IDR (DWC_ssi_bridge_block_BaseAddress + 0x58)
#define IDR_RegisterSize 32
#define IDR_RegisterResetValue 0xffffffff
#define IDR_RegisterResetMask 0xffffffff

#define IDR_IDCODE_BitAddressOffset 0
#define IDR_IDCODE_RegisterSize 32

#define SSIC_VERSION_ID (DWC_ssi_bridge_block_BaseAddress + 0x5c)
#define SSIC_VERSION_ID_RegisterSize 32
#define SSIC_VERSION_ID_RegisterResetValue 0x3230312a
#define SSIC_VERSION_ID_RegisterResetMask 0xffffffff

#define SSIC_VERSION_ID_SSIC_COMP_VERSION_BitAddressOffset 0
#define SSIC_VERSION_ID_SSIC_COMP_VERSION_RegisterSize 32
