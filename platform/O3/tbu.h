
#ifndef TBU_REGIF_H
#define TBU_REGIF_H

#define SMMU_PIDR4             0x0fd0
#define SMMU_PIDR5             0x0fd4
#define SMMU_PIDR6             0x0fd8
#define SMMU_PIDR7             0x0fdc
#define SMMU_PIDR0             0x0fe0
#define SMMU_PIDR1             0x0fe4
#define SMMU_PIDR2             0x0fe8
#define SMMU_PIDR3             0x0fec
#define SMMU_CIDR0             0x0ff0
#define SMMU_CIDR1             0x0ff4
#define SMMU_CIDR2             0x0ff8
#define SMMU_CIDR3             0x0ffc
#define SMMU_PMCG_EVTYPER0     0x2400
#define SMMU_PMCG_EVTYPER0_EVNT_SHIFT              0
#define SMMU_PMCG_EVTYPER0_EVNT_MASK               0x000000ff
#define SMMU_PMCG_EVTYPER0_FILTER_SID_SPAN_SHIFT   29
#define SMMU_PMCG_EVTYPER0_FILTER_SID_SPAN_MASK    0x20000000
#define SMMU_PMCG_EVTYPER0_FILTER_SEC_SID_SHIFT    30
#define SMMU_PMCG_EVTYPER0_FILTER_SEC_SID_MASK     0x40000000
#define SMMU_PMCG_EVTYPER0_OVFCAP_SHIFT            31
#define SMMU_PMCG_EVTYPER0_OVFCAP_MASK             0x80000000
#define SMMU_PMCG_EVTYPER1     0x2404
#define SMMU_PMCG_EVTYPER1_EVNT_SHIFT              0
#define SMMU_PMCG_EVTYPER1_EVNT_MASK               0x000000ff
#define SMMU_PMCG_EVTYPER1_OVFCAP_SHIFT            31
#define SMMU_PMCG_EVTYPER1_OVFCAP_MASK             0x80000000
#define SMMU_PMCG_EVTYPER2     0x2408
#define SMMU_PMCG_EVTYPER2_EVNT_SHIFT              0
#define SMMU_PMCG_EVTYPER2_EVNT_MASK               0x000000ff
#define SMMU_PMCG_EVTYPER2_OVFCAP_SHIFT            31
#define SMMU_PMCG_EVTYPER2_OVFCAP_MASK             0x80000000
#define SMMU_PMCG_EVTYPER3     0x240c
#define SMMU_PMCG_EVTYPER3_EVNT_SHIFT              0
#define SMMU_PMCG_EVTYPER3_EVNT_MASK               0x000000ff
#define SMMU_PMCG_EVTYPER3_OVFCAP_SHIFT            31
#define SMMU_PMCG_EVTYPER3_OVFCAP_MASK             0x80000000
#define SMMU_PMCG_SMR0         0x2a00
#define SMMU_PMCG_SMR0_STREAMID_SHIFT              0
#define SMMU_PMCG_SMR0_STREAMID_MASK               0x00ffffff
#define SMMU_PMCG_CNTENSET0    0x2c00
#define SMMU_PMCG_CNTENSET0_CNTEN_SHIFT            0
#define SMMU_PMCG_CNTENSET0_CNTEN_MASK             0x0000000f
#define SMMU_PMCG_CNTENCLR0    0x2c20
#define SMMU_PMCG_CNTENCLR0_CNTEN_SHIFT            0
#define SMMU_PMCG_CNTENCLR0_CNTEN_MASK             0x0000000f
#define SMMU_PMCG_INTENSET0    0x2c40
#define SMMU_PMCG_INTENSET0_INTEN_SHIFT            0
#define SMMU_PMCG_INTENSET0_INTEN_MASK             0x0000000f
#define SMMU_PMCG_INTENCLR0    0x2c60
#define SMMU_PMCG_INTENCLR0_INTEN_SHIFT            0
#define SMMU_PMCG_INTENCLR0_INTEN_MASK             0x0000000f
#define SMMU_PMCG_SCR          0x2df8
#define SMMU_PMCG_SCR_SO_SHIFT                     0
#define SMMU_PMCG_SCR_SO_MASK                      0x00000001
#define SMMU_PMCG_SCR_NSRA_SHIFT                   1
#define SMMU_PMCG_SCR_NSRA_MASK                    0x00000002
#define SMMU_PMCG_SCR_NSMSI_SHIFT                  2
#define SMMU_PMCG_SCR_NSMSI_MASK                   0x00000004
#define SMMU_PMCG_SCR_READS_AS_ONE_SHIFT           31
#define SMMU_PMCG_SCR_READS_AS_ONE_MASK            0x80000000
#define SMMU_PMCG_CFGR         0x2e00
#define SMMU_PMCG_CR           0x2e04
#define SMMU_PMCG_CR_E_SHIFT                       0
#define SMMU_PMCG_CR_E_MASK                        0x00000001
#define SMMU_PMCG_CEID0_LO     0x2e20
#define SMMU_PMCG_CEID0_HI     0x2e24
#define SMMU_PMCG_CEID1_LO     0x2e28
#define SMMU_PMCG_CEID1_HI     0x2e2c
#define SMMU_PMCG_IRQ_CTRL     0x2e50
#define SMMU_PMCG_IRQ_CTRL_IRQEN_SHIFT             0
#define SMMU_PMCG_IRQ_CTRL_IRQEN_MASK              0x00000001
#define SMMU_PMCG_IRQ_CTRLACK  0x2e54
#define SMMU_PMCG_AIDR         0x2e70
#define SMMU_PMCG_PMAUTHSTATUS 0x2fb8
#define SMMU_PMCG_PMDEVARCH    0x2fbc
#define SMMU_PMCG_PMDEVTYPE    0x2fcc
#define SMMU_PMCG_PIDR4        0x2fd0
#define SMMU_PMCG_PIDR5        0x2fd4
#define SMMU_PMCG_PIDR6        0x2fd8
#define SMMU_PMCG_PIDR7        0x2fdc
#define SMMU_PMCG_PIDR0        0x2fe0
#define SMMU_PMCG_PIDR1        0x2fe4
#define SMMU_PMCG_PIDR2        0x2fe8
#define SMMU_PMCG_PIDR3        0x2fec
#define SMMU_PMCG_CIDR0        0x2ff0
#define SMMU_PMCG_CIDR1        0x2ff4
#define SMMU_PMCG_CIDR2        0x2ff8
#define SMMU_PMCG_CIDR3        0x2ffc
#define TBU_CTRL               0x8e00
#define TBU_CTRL_AUX0_SHIFT                        0
#define TBU_CTRL_AUX0_MASK                         0x00000001
#define TBU_CTRL_AUX1_SHIFT                        1
#define TBU_CTRL_AUX1_MASK                         0x00000002
#define TBU_CTRL_AUX2_SHIFT                        2
#define TBU_CTRL_AUX2_MASK                         0x00000004
#define TBU_CTRL_AUX3_SHIFT                        3
#define TBU_CTRL_AUX3_MASK                         0x00000008
#define TBU_CTRL_AUX4_SHIFT                        4
#define TBU_CTRL_AUX4_MASK                         0x00000010
#define TBU_CTRL_AUX5_SHIFT                        5
#define TBU_CTRL_AUX5_MASK                         0x00000020
#define TBU_CTRL_AUX6_SHIFT                        6
#define TBU_CTRL_AUX6_MASK                         0x00000040
#define TBU_CTRL_AUX7_SHIFT                        7
#define TBU_CTRL_AUX7_MASK                         0x00000080
#define TBU_CTRL_AUX8_SHIFT                        8
#define TBU_CTRL_AUX8_MASK                         0x00000100
#define TBU_CTRL_AUX9_SHIFT                        9
#define TBU_CTRL_AUX9_MASK                         0x00000200
#define TBU_CTRL_AUX10_SHIFT                       10
#define TBU_CTRL_AUX10_MASK                        0x00000400
#define TBU_CTRL_AUX11_SHIFT                       11
#define TBU_CTRL_AUX11_MASK                        0x00000800
#define TBU_CTRL_AUX12_SHIFT                       12
#define TBU_CTRL_AUX12_MASK                        0x00001000
#define TBU_CTRL_AUX13_SHIFT                       13
#define TBU_CTRL_AUX13_MASK                        0x00002000
#define TBU_CTRL_AUX14_SHIFT                       14
#define TBU_CTRL_AUX14_MASK                        0x00004000
#define TBU_CTRL_AUX15_SHIFT                       15
#define TBU_CTRL_AUX15_MASK                        0x00008000
#define TBU_SCR                0x8e18
#define TBU_SCR_NS_UARCH_SHIFT                     0
#define TBU_SCR_NS_UARCH_MASK                      0x00000001
#define TBU_SCR_NS_RAS_SHIFT                       1
#define TBU_SCR_NS_RAS_MASK                        0x00000002
#define TBU_ERRFR_LO           0x8e80
#define TBU_ERRFR_HI           0x8e84
#define TBU_ERRCTLR_LO         0x8e88
#define TBU_ERRCTLR_LO_FI_SHIFT                    3
#define TBU_ERRCTLR_LO_FI_MASK                     0x00000008
#define TBU_ERRCTLR_HI         0x8e8c
#define TBU_ERRSTATUS_LO       0x8e90
#define TBU_ERRSTATUS_LO_SERR_SHIFT                0
#define TBU_ERRSTATUS_LO_SERR_MASK                 0x000000ff
#define TBU_ERRSTATUS_LO_CE_SHIFT                  24
#define TBU_ERRSTATUS_LO_CE_MASK                   0x03000000
#define TBU_ERRSTATUS_LO_OF_SHIFT                  27
#define TBU_ERRSTATUS_LO_OF_MASK                   0x08000000
#define TBU_ERRSTATUS_LO_V_SHIFT                   30
#define TBU_ERRSTATUS_LO_V_MASK                    0x40000000
#define TBU_ERRSTATUS_HI       0x8e94
#define TBU_ERRGEN_LO          0x8ec0
#define TBU_ERRGEN_LO_DMTLB_SHIFT                  0
#define TBU_ERRGEN_LO_DMTLB_MASK                   0x00000001
#define TBU_ERRGEN_LO_TMTLB_SHIFT                  1
#define TBU_ERRGEN_LO_TMTLB_MASK                   0x00000002
#define TBU_ERRGEN_HI          0x8ec4
#define SMMU_PMCG_EVCNTR0      0x12000
#define SMMU_PMCG_EVCNTR0_COUNTER_VALUE_SHIFT      0
#define SMMU_PMCG_EVCNTR0_COUNTER_VALUE_MASK       0x00000000
#define SMMU_PMCG_EVCNTR1      0x12004
#define SMMU_PMCG_EVCNTR1_COUNTER_VALUE_SHIFT      0
#define SMMU_PMCG_EVCNTR1_COUNTER_VALUE_MASK       0x00000000
#define SMMU_PMCG_EVCNTR2      0x12008
#define SMMU_PMCG_EVCNTR2_COUNTER_VALUE_SHIFT      0
#define SMMU_PMCG_EVCNTR2_COUNTER_VALUE_MASK       0x00000000
#define SMMU_PMCG_EVCNTR3      0x1200c
#define SMMU_PMCG_EVCNTR3_COUNTER_VALUE_SHIFT      0
#define SMMU_PMCG_EVCNTR3_COUNTER_VALUE_MASK       0x00000000
#define SMMU_PMCG_SVR0         0x12600
#define SMMU_PMCG_SVR1         0x12604
#define SMMU_PMCG_SVR2         0x12608
#define SMMU_PMCG_SVR3         0x1260c
#define SMMU_PMCG_OVSCLR0      0x12c80
#define SMMU_PMCG_OVSCLR0_OVS_SHIFT                0
#define SMMU_PMCG_OVSCLR0_OVS_MASK                 0x0000000f
#define SMMU_PMCG_OVSSET0      0x12cc0
#define SMMU_PMCG_OVSSET0_OVS_SHIFT                0
#define SMMU_PMCG_OVSSET0_OVS_MASK                 0x0000000f
#define SMMU_PMCG_CAPR         0x12d88
#define SMMU_PMCG_CAPR_CAPTURE_SHIFT               0
#define SMMU_PMCG_CAPR_CAPTURE_MASK                0x00000001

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
        u32 aux0           :  1;
        u32 aux1           :  1;
        u32 aux2           :  1;
        u32 aux3           :  1;
        u32 aux4           :  1;
        u32 aux5           :  1;
        u32 aux6           :  1;
        u32 aux7           :  1;
        u32 aux8           :  1;
        u32 aux9           :  1;
        u32 aux10          :  1;
        u32 aux11          :  1;
        u32 aux12          :  1;
        u32 aux13          :  1;
        u32 aux14          :  1;
        u32 aux15          :  1;
        u32 reserved_31_16 : 16;
    } reg;
} tbu_ctrl_t;

typedef union {
    u32 val;
    struct {
        u32 ns_uarch      :  1;
        u32 ns_ras        :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tbu_scr_t;

typedef union {
    u32 val;
    struct {
        u32 ed            :  2;
        u32 reserved_5_2  :  4;
        u32 fi            :  2;
        u32 reserved_31_8 : 24;
    } reg;
} tbu_errfr_lo_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_31_0 : 32;
    } reg;
} tbu_errfr_hi_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_2_0  :  3;
        u32 fi            :  1;
        u32 reserved_31_4 : 28;
    } reg;
} tbu_errctlr_lo_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_31_0 : 32;
    } reg;
} tbu_errctlr_hi_t;

typedef union {
    u32 val;
    struct {
        u32 serr           :  8;
        u32 reserved_23_8  : 16;
        u32 ce             :  2;
        u32 reserved_26_26 :  1;
        u32 of             :  1;
        u32 reserved_29_28 :  2;
        u32 v              :  1;
        u32 reserved_31_31 :  1;
    } reg;
} tbu_errstatus_lo_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_31_0 : 32;
    } reg;
} tbu_errstatus_hi_t;

typedef union {
    u32 val;
    struct {
        u32 dmtlb         :  1;
        u32 tmtlb         :  1;
        u32 reserved_31_2 : 30;
    } reg;
} tbu_errgen_lo_t;

typedef union {
    u32 val;
    struct {
        u32 reserved_31_0 : 32;
    } reg;
} tbu_errgen_hi_t;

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
