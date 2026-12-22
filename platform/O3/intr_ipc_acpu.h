/*
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 *
 * Description: head file for ipc interrupt with acpu
 */

#ifndef _INTR_IPC_ACPU_H_
#define _INTR_IPC_ACPU_H_

#define INTR_LPIS_IPC_NS_CH0_SH_AP             0
#define INTR_LPIS_IPC_NS_CH1_SH_AP             1
#define INTR_LPIS_IPC_NS_CH2_SH_AP             2
#define INTR_LPIS_IPC_NS_CH3_SH_AP             3
#define INTR_LPIS_IPC_NS_CH4_ADSP_AP           4
#define INTR_LPIS_IPC_NS_CH5_SH_AP             5
#define INTR_LPIS_IPC_NS_CH6_SH_AP             6
#define INTR_LPIS_IPC_NS_CH17_ALL_AP           7
#define INTR_LPIS_IPC_NS_CH18_ALL_AP           8
#define INTR_LPIS_IPC_NS_CH19_ALL_AP           9

#define INTR_LPIS_IPC_S_CH0_SH_AP              10
#define INTR_LPIS_IPC_S_CH1_RESV_AP            11
#define INTR_LPIS_IPC_S_CH2_RESV_AP            12
#define INTR_LPIS_IPC_S_CH3_RESV_AP            13
#define INTR_LPIS_IPC_S_CH14_ALL_AP            14
#define INTR_LPIS_IPC_S_CH15_ALL_AP            15
#define INTR_LPIS_IPC_S_CH16_ALL_AP            16
#define INTR_LPIS_IPC_S_CH17_ALL_AP            17

#define INTR_PERI_IPC1_NS_CH0_LP_AP            609
#define INTR_PERI_IPC1_NS_CH1_LP_AP            610
#define INTR_PERI_IPC1_NS_CH2_ADSP_AP          611
#define INTR_PERI_IPC1_NS_CH3_SH_AP            612
#define INTR_PERI_IPC1_NS_CH4_ISP_AP           613
#define INTR_PERI_IPC1_NS_CH5_LP_AP            614
#define INTR_PERI_IPC1_NS_CH6_LP_AP            615
#define INTR_PERI_IPC1_NS_CH7_RESV_AP          616
#define INTR_PERI_IPC1_NS_CH8_RESV_AP          617

#define INTR_PERI_IPC2_NS_CH6_XRSE_AP          618
#define INTR_PERI_IPC2_NS_CH11_ALL_AP          619
#define INTR_PERI_IPC2_NS_CH12_ALL_AP          620
#define INTR_PERI_IPC2_NS_CH13_ALL_AP          621
#define INTR_PERI_IPC2_NS_CH14_XCPU_AP         596
#define INTR_PERI_IPC2_NS_CH15_XCPU_AP         597
#define INTR_PERI_IPC2_NS_CH16_XCPU_AP         598
#define INTR_PERI_IPC2_NS_CH17_XDDR_AP         601
#define INTR_PERI_IPC2_NS_CH18_SAT_AP          800
#define INTR_PERI_IPC2_NS_CH19_SAT_AP          801

#define INTR_PERI_IPC3_NS_CH0_ADSP_AP          802
#define INTR_PERI_IPC3_NS_CH1_SH_AP            803
#define INTR_PERI_IPC3_NS_CH2_ISP_AP           804
#define INTR_PERI_IPC3_NS_CH3_XRSE_AP          805
#define INTR_PERI_IPC3_NS_CH4_LP_AP            806
#define INTR_PERI_IPC3_NS_CH5_XCPU_AP          807
#define INTR_PERI_IPC3_NS_CH6_LP_AP            808
#define INTR_PERI_IPC3_NS_CH7_XDDR_AP          809
#define INTR_PERI_IPC3_NS_CH8_RESV_AP          810
#define INTR_PERI_IPC3_NS_CH9_RESV_AP          811
#define INTR_PERI_IPC3_NS_CH10_RESV_AP         812
#define INTR_PERI_IPC3_NS_CH28_ALL_AP          813
#define INTR_PERI_IPC3_NS_CH29_ALL_AP          814
#define INTR_PERI_IPC3_NS_CH30_ALL_AP          815
#define INTR_PERI_IPC3_NS_CH31_ALL_AP          816

#define INTR_PERI_IPC0_S_CH0_SH_AP             622
#define INTR_PERI_IPC0_S_CH1_LP_AP             623
#define INTR_PERI_IPC0_S_CH2_XCPU_AP           624
#define INTR_PERI_IPC0_S_CH3_XCPU_AP           625
#define INTR_PERI_IPC0_S_CH23_ALL_AP           626
#define INTR_PERI_IPC0_S_CH24_ALL_AP           627
#define INTR_PERI_IPC0_S_CH25_XCPU_AP          602
#define INTR_PERI_IPC0_S_CH26_XCPU_AP          603
#define INTR_PERI_IPC0_S_CH27_RESV_AP          604
#define INTR_PERI_IPC0_S_CH28_RESV_AP          605
#define INTR_PERI_IPC0_S_CH29_RESV_AP          606

#define INTR_XRSE_IPC_CH0_ACPU_TEE             30
#define INTR_XRSE_IPC_CH0_ACPU_BL31            31
#define INTR_XRSE_IPC_CH0_ACPU_ACPU            33

#endif
