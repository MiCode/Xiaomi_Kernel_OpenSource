#ifndef __BL31_SMC_ID_H__
#define __BL31_SMC_ID_H__
#define bl31_fid_use(x)                      (((x) & 0xff00) >> 8)
#define OEM_BASE                             0xc3U
#define BL31_BASE_GROUP                      0x00
#define BL31_EFUSE_GROUP                     0x01
#define BL31_SHMEM_GROUP                     0x03
#define BL31_HPC_GROUP                       0x04
#define BL31_IP_REGULATOR_GROUP              0x05
#define BL31_PACBTI_GROUP                    0x06
#define BL31_IPC_GROUP                       0x08
#define BL31_DDR_GROUP                       0x09
#define BL31_UART_SWITCH_GROUP               0x0a
#define BL31_PM_INFO_GROUP                   0x0b
#define BL31_PERF_FLOWCTRL_GROUP             0x0c
#define BL31_VOTE_MNG_GROUP                  0x0d
#define BL31_PTDUMP_GROUP                    0x0e
#define BL31_ISP_GROUP                       0x0f
#define BL31_OCM_GROUP                       0x10
#define BL31_CLK_GROUP                       0x11
#define BL31_FW_TEST_GROUP                   0x12
#define BL31_SPMI_GROUP                      0x13
#define BL31_RESET_GROUP                     0x14
#define BL31_CPU_REG_GROUP                   0x15
#define BL31_PERF_MONITOR_GROUP              0x16
#define BL31_DPU_GROUP                       0x17
#define BL31_RAS_GROUP                       0x18
#define BL31_TZPC_GROUP                      0x19
#define BL31_MNTN_GROUP                      0x1a
#define BL31_FLOWCTRL_VOTE_GROUP             0x1b
#define BL31_PMIC_REGULATOR_GROUP            0x1c
#define BL31_IOC_GROUP                       0x1d
#define BL31_MITEE_GROUP                     0x1e
#define ATF_MDR_GROUP                        0x1f
#define BL31_XRSE_AGENT_GROUP                0x20
#define BL31_CPU_GROUP                       0x21
#define BL31_HWLOCK_GROUP                    0x22
#define BL31_GPU_PROFILE_GROUP               0x23
#define BL31_CPU_PROFILE_GROUP               0x24
#define BL31_NPU_PROFILE_GROUP               0x25
#define FFA_XRSP_TEST_GROUP                  0x26
#define BL31_XRSE_GROUP                      0x27
#define BL31_XSPM_GROUP                      0x28
#define SECAP_RIP_GROUP                      0x29
#define BL31_XHEE_GROUP                      0x2a
#define BL31_GIC_GROUP                       0x2b
#define BL31_SPI_MISC_GROUP                  0x2c
#define BL31_AVS_GROUP                       0x2d
#define BL31_SLC_GROUP                       0x2e
#define BL31_DMA_MISC_GROUP                  0x2f
#define BL31_THERMAL_GROUP                   0x30
#define BL31_CRYPTO_GROUP                    0x31
#define BL31_MPMIC_GROUP                     0x32
#define BL31_ACPU_TEST_GROUP                 0x33
#define BL31_ENG_READ_WRITE_GROUP            0x34
#define BL31_CE_TEST_GROUP                   0x35
#define BL31_OEM_CPU_PWR_GROUP               0x36
#define BL31_PMU_PARTID_GROUP                0x37
#define BL31_ACPU_CHIPTEST_GROUP             0x38
#define BL31_LBMNT_GROUP                     0x39
#define BL31_PERF_PARTICLE_GROUP             0x3a
#define BL31_SMC_CALLBACK_TEST_GROUP         0x3b
#define BL31_TEST_GROUP                      0x7e
#define FID_ATF_MAXGROUP                     0x7f
#define make_fid(group, id)                  ((((OEM_BASE << 16) + group) << 8) + id)
#define FID_BL31_SMC_TEST                    make_fid(BL31_BASE_GROUP, 0x00)
#define FID_BL31_EFUSE_RD                    make_fid(BL31_EFUSE_GROUP, 0x00)
#define FID_BL31_EFUSE_WR                    make_fid(BL31_EFUSE_GROUP, 0x01)
#define FID_BL31_EFUSE_WR_CFG_SWITCH         make_fid(BL31_EFUSE_GROUP, 0x02)
#define FID_BL31_EFUSE_NVCOUNTER_WR          make_fid(BL31_EFUSE_GROUP, 0x03)
#define FID_BL31_SHMEM_INFO                  make_fid(BL31_SHMEM_GROUP, 0x00)
#define FID_BL31_SHMEM_TEST_IN               make_fid(BL31_SHMEM_GROUP, 0x01)
#define FID_BL31_SHMEM_TEST_OUT              make_fid(BL31_SHMEM_GROUP, 0x02)
#define FID_BL31_SHMEM_TEST_INOUT            make_fid(BL31_SHMEM_GROUP, 0x03)
#define FID_BL31_HPC_XRP_PWON                make_fid(BL31_HPC_GROUP, 0x00)
#define FID_BL31_HPC_XRP_PWOFF               make_fid(BL31_HPC_GROUP, 0x01)
#define FID_BL31_HPC_XRP_DISRESET            make_fid(BL31_HPC_GROUP, 0x02)
#define FID_BL31_HPC_XRP_RESET               make_fid(BL31_HPC_GROUP, 0x03)
#define FID_BL31_HPC_XRP_HALT                make_fid(BL31_HPC_GROUP, 0x04)
#define FID_BL31_HPC_XRP_RELEASE             make_fid(BL31_HPC_GROUP, 0x05)
#define FID_BL31_HPC_XRP_READREG             make_fid(BL31_HPC_GROUP, 0x06)
#define FID_BL31_HPC_BOOT_INFO               make_fid(BL31_HPC_GROUP, 0x07)
#define FID_BL31_HPC_BOOT                    make_fid(BL31_HPC_GROUP, 0x08)
#define FID_BL31_HPC_SHUTDOWN                make_fid(BL31_HPC_GROUP, 0x09)
#define FID_BL31_HPC_BELL_TOP_PWUP           make_fid(BL31_HPC_GROUP, 0x0A)
#define FID_BL31_HPC_BELL_TOP_PWDN           make_fid(BL31_HPC_GROUP, 0x0B)
#define FID_BL31_IP_REGULATOR_OFF            make_fid(BL31_IP_REGULATOR_GROUP, 0x00)
#define FID_BL31_IP_REGULATOR_ON             make_fid(BL31_IP_REGULATOR_GROUP, 0x01)
#define FID_BL31_PACIASP_TEST_NORMAL         make_fid(BL31_PACBTI_GROUP, 0x00)
#define FID_BL31_PACIASP_TEST_WRONG          make_fid(BL31_PACBTI_GROUP, 0x01)
#define FID_BL31_PACDA_TEST_NORMAL           make_fid(BL31_PACBTI_GROUP, 0x02)
#define FID_BL31_PACDA_TEST_WRONG            make_fid(BL31_PACBTI_GROUP, 0x03)
#define FID_BL31_PACIAX17_TEST_NORMAL        make_fid(BL31_PACBTI_GROUP, 0x04)
#define FID_BL31_PACIAX17_TEST_WRONG         make_fid(BL31_PACBTI_GROUP, 0x05)
#define FID_BL31_BTI_TEST_WRONG              make_fid(BL31_PACBTI_GROUP, 0x06)
#define FID_BL31_IPC_RX_REG_TEST             make_fid(BL31_IPC_GROUP, 0x00)
#define FID_BL31_IPC_RX_UNREG_TEST           make_fid(BL31_IPC_GROUP, 0x01)
#define FID_BL31_IPC_SYNC_SEND_TEST          make_fid(BL31_IPC_GROUP, 0x02)
#define FID_BL31_IPC_ASYNC_SEND_TEST         make_fid(BL31_IPC_GROUP, 0x03)
#define FID_BL31_IPC_RESP_SEND_TEST          make_fid(BL31_IPC_GROUP, 0x04)
#define FID_BL31_IPC_LEN_OVERSIZE_TEST       make_fid(BL31_IPC_GROUP, 0x05)
#define FID_BL31_IPC_INVALIED_MSG_TEST       make_fid(BL31_IPC_GROUP, 0x06)
#define FID_BL31_IPC_PROT_SHORT_MSG_TEST     make_fid(BL31_IPC_GROUP, 0x07)
#define FID_BL31_IPC_PROT_LONG_MSG_TEST      make_fid(BL31_IPC_GROUP, 0x08)
#define FID_BL31_IPC_PROT_LONG_MSG_PRES_TEST make_fid(BL31_IPC_GROUP, 0x09)
#define FID_BL31_DDR_PATTERN_TRACE           make_fid(BL31_DDR_GROUP, 0x00)
#define FID_BL31_DDR_CLOCK_GATE              make_fid(BL31_DDR_GROUP, 0x01)
#define FID_BL31_DDR_PROFILE_MONITOR         make_fid(BL31_DDR_GROUP, 0x02)
#define FID_BL31_DDR_MID_FILTER_BW           make_fid(BL31_DDR_GROUP, 0x03)
#define FID_BL31_UART_SWITCH                 make_fid(BL31_UART_SWITCH_GROUP, 0x00)
#define FID_BL31_PM_INFO                     make_fid(BL31_PM_INFO_GROUP, 0x00)
#define FID_BL31_PM_WRITE                    make_fid(BL31_PM_INFO_GROUP, 0x01)
#define FID_BL31_PERF_FLOWCTRL_CFG           make_fid(BL31_PERF_FLOWCTRL_GROUP, 0x00)
#define FID_BL31_VOTE_MNG_GET                make_fid(BL31_VOTE_MNG_GROUP, 0x00)
#define FID_BL31_PTDUMP_DUMP                 make_fid(BL31_PTDUMP_GROUP, 0x00)
#define FID_BL31_PTDUMP_INFO                 make_fid(BL31_PTDUMP_GROUP, 0x01)
#define FID_BL31_PTDUMP_COPY                 make_fid(BL31_PTDUMP_GROUP, 0x02)
#define FID_BL31_ISP_READ_REG                make_fid(BL31_ISP_GROUP, 0x00)
#define FID_BL31_ISP_WRITE_REG               make_fid(BL31_ISP_GROUP, 0x01)
#define FID_BL31_ISP_DMA_RESET               make_fid(BL31_ISP_GROUP, 0x02)
#define FID_BL31_OCM_SET_ATTR                make_fid(BL31_OCM_GROUP, 0x00)
#define FID_BL31_OCM_CLR_ATTR                make_fid(BL31_OCM_GROUP, 0x01)
#define FID_BL31_PLL_TEST                    make_fid(BL31_CLK_GROUP, 0x00)
#define FID_BL31_CLK_PLL                     make_fid(BL31_CLK_GROUP, 0x01)
#define FID_BL31_FW_TEST_ASAN                make_fid(BL31_FW_TEST_GROUP, 0x00)
#define FID_SPMI_BURST_READ                  make_fid(BL31_SPMI_GROUP, 0x00)
#define FID_SPMI_BURST_WRITE                 make_fid(BL31_SPMI_GROUP, 0x01)
#define FID_BL31_RESET_SET                   make_fid(BL31_RESET_GROUP, 0x00)
#define FID_BL31_RESET_GET                   make_fid(BL31_RESET_GROUP, 0x01)
#define FID_BL31_CPU_REG_READ_EXTREG          make_fid(BL31_CPU_REG_GROUP, 0x00)
#define FID_BL31_CPU_REG_WRITE_EXTREG         make_fid(BL31_CPU_REG_GROUP, 0x01)
#define FID_BL31_CPU_REG_READ_SYSREG          make_fid(BL31_CPU_REG_GROUP, 0x02)
#define FID_BL31_CPU_REG_WRITE_SYSREG         make_fid(BL31_CPU_REG_GROUP, 0x03)
#define FID_BL31_CPU_REG_READ_CBQC_REG        make_fid(BL31_CPU_REG_GROUP, 0x04)
#define FID_BL31_CPU_REG_WRITE_CBQC_REG       make_fid(BL31_CPU_REG_GROUP, 0x05)
#define FID_BL31_CME_REG_READ_SYSREG          make_fid(BL31_CPU_REG_GROUP, 0x06)
#define FID_BL31_CME_REG_WRITE_SYSREG         make_fid(BL31_CPU_REG_GROUP, 0x07)
#define FID_BL31_CPU_REG_MCM_PMG_BYPASS_REG   make_fid(BL31_CPU_REG_GROUP, 0x08)
#define FID_BL31_CPU_REG_MCM_MON_REG          make_fid(BL31_CPU_REG_GROUP, 0x09)
#define FID_BL31_CPU_REG_READ_FSTWKP_REG      make_fid(BL31_CPU_REG_GROUP, 0x0a)
#define FID_BL31_CPU_REG_WRITE_FSTWKP_REG     make_fid(BL31_CPU_REG_GROUP, 0x0b)
#define FID_BL31_CPU_REG_READ_PCSM_REG        make_fid(BL31_CPU_REG_GROUP, 0x0c)
#define FID_BL31_CPU_REG_WRITE_PCSM_REG       make_fid(BL31_CPU_REG_GROUP, 0x0d)
#define FID_BL31_PERF_MONITOR_CFG            make_fid(BL31_PERF_MONITOR_GROUP, 0x00)
#define FID_BL31_DPU_READ_REG                make_fid(BL31_DPU_GROUP, 0x00)
#define FID_BL31_DPU_WRITE_REG               make_fid(BL31_DPU_GROUP, 0x01)
#define FID_BL31_DPU_PERI_DSI_ON_REG         make_fid(BL31_DPU_GROUP, 0x02)
#define FID_BL31_DPU_DVS_AUTO_GT_CFG         make_fid(BL31_DPU_GROUP, 0x03)
#define FID_BL31_DPU_DP_POWER_ENABLE         make_fid(BL31_DPU_GROUP, 0x04)
#define FID_BL31_DPU_DP_CP_IRQ_SET           make_fid(BL31_DPU_GROUP, 0x05)
#define FID_BL31_DPU_RCH_MID_ENABLE          make_fid(BL31_DPU_GROUP, 0x06)
#define FID_BL31_DPU_WB_MID_ENABLE           make_fid(BL31_DPU_GROUP, 0x07)
#define FID_BL31_DPU_DP_POWER_STATE_HANDLE   make_fid(BL31_DPU_GROUP, 0x08)
#define FID_BL31_DPU_DP_READ_REG             make_fid(BL31_DPU_GROUP, 0x09)
#define FID_BL31_DPU_DP_WRITE_REG            make_fid(BL31_DPU_GROUP, 0x0a)
#define FID_BL31_RAS_EA                      make_fid(BL31_RAS_GROUP, 0x00)
#define FID_BL31_RAS_INTERRUPT_OP            make_fid(BL31_RAS_GROUP, 0x01)
#define FID_BL31_RAS_FAULT_INJECT            make_fid(BL31_RAS_GROUP, 0x02)
#define FID_XRSE_TZPC_SET                    make_fid(BL31_TZPC_GROUP, 0x00)
#define FID_BL31_MNTN_M3_NMI_REG             make_fid(BL31_MNTN_GROUP, 0x00)
#define FID_BL31_MNTN_ATB_SH_CLK             make_fid(BL31_MNTN_GROUP, 0x01)
#define FID_BL31_MNTN_XRSE_IDLE_REG          make_fid(BL31_MNTN_GROUP, 0x02)
#define FID_BL31_MNTN_FLUSH_DFX_CACHE        make_fid(BL31_MNTN_GROUP, 0x03)
#define FID_BL31_MNTN_XRSE_NOC_REG_GET       make_fid(BL31_MNTN_GROUP, 0x04)
#define FID_BL31_MNTN_XRSE_NOC_ERRCLR        make_fid(BL31_MNTN_GROUP, 0x05)
#define FID_BL31_MNTN_DMD                    make_fid(BL31_MNTN_GROUP, 0x06)
#define FID_BL31_PERF_FLOWCTRL_VOTE          make_fid(BL31_FLOWCTRL_VOTE_GROUP, 0x00)
#define FID_BL31_PMIC_REGULATOR_ENABLE       make_fid(BL31_PMIC_REGULATOR_GROUP, 0x00)
#define FID_BL31_PMIC_REGULATOR_DISABLE      make_fid(BL31_PMIC_REGULATOR_GROUP, 0x01)
#define FID_BL31_PMIC_REGULATOR_IS_EN        make_fid(BL31_PMIC_REGULATOR_GROUP, 0x02)
#define FID_BL31_PMIC_REGULATOR_SET_MV       make_fid(BL31_PMIC_REGULATOR_GROUP, 0x03)
#define FID_BL31_PMIC_REGULATOR_GET_MV       make_fid(BL31_PMIC_REGULATOR_GROUP, 0x04)
#define FID_IOC_CONFIG_GET                   make_fid(BL31_IOC_GROUP, 0x00)
#define FID_IOC_CONFIG_SET                   make_fid(BL31_IOC_GROUP, 0x01)
#define FID_IOC_FUNC_GET                     make_fid(BL31_IOC_GROUP, 0x02)
#define FID_IOC_FUNC_SET                     make_fid(BL31_IOC_GROUP, 0x03)
#define FID_MITEE_EXCEPTION_HANDLE           make_fid(BL31_MITEE_GROUP, 0x00)
#define FID_MITEE_ROT_HANDLE                 make_fid(BL31_MITEE_GROUP, 0x01)
#define FID_MITEE_MAGIC_NUM_HANDLE           make_fid(BL31_MITEE_GROUP, 0x02)
#define FID_ATF_MDR_TEST                     make_fid(ATF_MDR_GROUP, 0x00)
#define FID_ATF_MDR_XHEE                     make_fid(ATF_MDR_GROUP, 0x01)
#define FID_ATF_MDR_XHEE_LOG                 make_fid(ATF_MDR_GROUP, 0x02)
#define FID_ATF_MDR_XSPM_LOG                 make_fid(ATF_MDR_GROUP, 0x03)
#define FID_ATF_MDR_XSP_LOG                  make_fid(ATF_MDR_GROUP, 0x04)
#define FID_XRSE_AGENT_CHIPTEST              make_fid(BL31_XRSE_AGENT_GROUP, 0x00)
#define FID_XRSE_AGENT_GETLOG                make_fid(BL31_XRSE_AGENT_GROUP, 0x01)
#define FID_BL31_CPU_FLUSHCACHE_BY_SETWAY    make_fid(BL31_CPU_GROUP, 0x00)
#define FID_BL31_CPU_SET_RET_MODE            make_fid(BL31_CPU_GROUP, 0x01)
#define FID_BL31_CPU_GET_RET_MODE            make_fid(BL31_CPU_GROUP, 0x02)
#define FID_HWLOCK_TRYLOCK                   make_fid(BL31_HWLOCK_GROUP, 0x00)
#define FID_HWLOCK_UNLOCK                    make_fid(BL31_HWLOCK_GROUP, 0x01)
#define FID_BL31_GPU_POWER_GET               make_fid(BL31_GPU_PROFILE_GROUP, 0x00)
#define FID_BL31_GPU_PROFILE_GET             make_fid(BL31_GPU_PROFILE_GROUP, 0x01)
#define FID_BL31_GPU_USAGE_GET               make_fid(BL31_GPU_PROFILE_GROUP, 0x02)
#define FID_BL31_IP_FREQ_TRACE_DUMP          make_fid(BL31_GPU_PROFILE_GROUP, 0x03)
#define FID_BL31_CPU_PROFILE_GET             make_fid(BL31_CPU_PROFILE_GROUP, 0x00)
#define FID_BL31_CPU_USAGE_GET               make_fid(BL31_CPU_PROFILE_GROUP, 0x01)
#define FID_BL31_NPU_PROFILE_GET             make_fid(BL31_NPU_PROFILE_GROUP, 0x01)
#define FID_BL31_NPU_USAGE_GET               make_fid(BL31_NPU_PROFILE_GROUP, 0x02)
#define XRSP_GET_VERSION_TEST                make_fid(FFA_XRSP_TEST_GROUP, 0x00)
#define XRSP_RXTX_MAP_ERR_TEST               make_fid(FFA_XRSP_TEST_GROUP, 0x01)
#define XRSP_RXTX_UNMAP_ERR_TEST             make_fid(FFA_XRSP_TEST_GROUP, 0x02)
#define XRSP_RXTX_UNMAP_TEST                 make_fid(FFA_XRSP_TEST_GROUP, 0x03)
#define XRSP_GET_ID_TEST                     make_fid(FFA_XRSP_TEST_GROUP, 0x04)
#define XRSP_MEM_SHARE_NORMAL_TEST           make_fid(FFA_XRSP_TEST_GROUP, 0x05)
#define XRSP_MEM_SHARE_FAIL_TEST             make_fid(FFA_XRSP_TEST_GROUP, 0x06)
#define XRSP_MEM_RETRIEVE_NORMAL_TEST        make_fid(FFA_XRSP_TEST_GROUP, 0x07)
#define XRSP_MEM_RETRIEVE_FAIL_TEST          make_fid(FFA_XRSP_TEST_GROUP, 0x08)
#define XRSP_FP_CONTEXT_TEST                 make_fid(FFA_XRSP_TEST_GROUP, 0x7c)
#define FID_BL31_XRSE_VOTE                   make_fid(BL31_XRSE_GROUP, 0x00)
#define FID_BL31_XRSE_FUZZ                   make_fid(BL31_XRSE_GROUP, 0x01)
#define FID_BL31_XRSE_RIP_BASE_REQUEST       make_fid(BL31_XRSE_GROUP, 0x02)
#define FID_BL31_XRSE_RIP_REALTIME_REQUEST   make_fid(BL31_XRSE_GROUP, 0x03)
#define FID_BL31_XRSE_RIP_GET_STATUS_REQUEST make_fid(BL31_XRSE_GROUP, 0x04)
#define FID_BL31_XRSE_TEST                   make_fid(BL31_XRSE_GROUP, 0x05)
#define FID_BL31_XRSE_DFX                    make_fid(BL31_XRSE_GROUP, 0x06)
#define FID_BL31_XSPM_MDR                    make_fid(BL31_XSPM_GROUP, 0x00)
#define FID_BL31_XSP_MDR                     make_fid(BL31_XSPM_GROUP, 0x01)
#define FID_SECAP_RIP_BL31                   make_fid(SECAP_RIP_GROUP, 0x00)
#define FID_SECAP_RIP_XHEE                   make_fid(SECAP_RIP_GROUP, 0x01)
#define FID_SECAP_RIP_XSPM                   make_fid(SECAP_RIP_GROUP, 0x02)
#define FID_SECAP_RIP_XSP                    make_fid(SECAP_RIP_GROUP, 0x03)
#define FID_XHEE_ENABLED_STATUS              make_fid(BL31_XHEE_GROUP, 0x00)
#define FID_BL31_GIC_E1NWF                   make_fid(BL31_GIC_GROUP, 0x00)
#define FID_BL31_GIC_SET_CLASS               make_fid(BL31_GIC_GROUP, 0x01)
#define FID_SPI_MISC_PINCTRL                 make_fid(BL31_SPI_MISC_GROUP, 0x00)
#define FID_BL31_AVS_GET_HPM_ERROR           make_fid(BL31_AVS_GROUP, 0x00)
#define FID_BL31_AVS_GET_RUNNING_TIME        make_fid(BL31_AVS_GROUP, 0x01)
#define FID_BL31_AVS_HPM_POWER_ON            make_fid(BL31_AVS_GROUP, 0x02)
#define FID_BL31_AVS_HPM_POWER_OFF           make_fid(BL31_AVS_GROUP, 0x03)
#define FID_BL31_AVS_HPM_GET_CODE            make_fid(BL31_AVS_GROUP, 0x04)
#define FID_BL31_AVS_DDR_READ                make_fid(BL31_AVS_GROUP, 0x05)
#define FID_BL31_AVS_DDR_WRITE               make_fid(BL31_AVS_GROUP, 0x06)
#define FID_BL31_AVS_DDR_LPCTRL_DONE         make_fid(BL31_AVS_GROUP, 0x07)
#define FID_BL31_SLC_SETUHAIRQ               make_fid(BL31_SLC_GROUP, 0x00)
#define FID_BL31_SLC_POWERON                 make_fid(BL31_SLC_GROUP, 0x01)
#define FID_BL31_SLC_POWEROFF                make_fid(BL31_SLC_GROUP, 0x02)
#define FID_BL31_SLC_DSUSET                  make_fid(BL31_SLC_GROUP, 0x03)
#define FID_BL31_SLC_SETBROADCAST            make_fid(BL31_SLC_GROUP, 0x04)
#define FID_BL31_SLC_CFGCMO_FLUSH            make_fid(BL31_SLC_GROUP, 0x05)
#define FID_BL31_SLC_READ_REG                make_fid(BL31_SLC_GROUP, 0x06)
#define FID_BL31_SLC_WRITE_REG               make_fid(BL31_SLC_GROUP, 0x07)
#define FID_BL31_SLC_ADDR_HASH               make_fid(BL31_SLC_GROUP, 0x08)
#define FID_BL31_SLC_SEC_MEM_TEST            make_fid(BL31_SLC_GROUP, 0x09)
#define FID_BL31_SLC_SEC_MEM_MAPPING         make_fid(BL31_SLC_GROUP, 0x0A)
#define FID_BL31_SLC_GET_PG_STATUS           make_fid(BL31_SLC_GROUP, 0x0B)
#define FID_BL31_SLC_SEC_MEM_ECC_TEST        make_fid(BL31_SLC_GROUP, 0x0C)
#define FID_DMA_MISC_CONFIG_CONMON           make_fid(BL31_DMA_MISC_GROUP, 0x00)
#define FID_BL31_THERMAL_TRACE               make_fid(BL31_THERMAL_GROUP, 0x00)
#define FID_BL31_TSENSOR_STATISTIC           make_fid(BL31_THERMAL_GROUP, 0x01)
#define FID_BL31_CRYPTO_TEST                 make_fid(BL31_CRYPTO_GROUP, 0x00)
#define FID_BL31_CRYPTO_TRNG                 make_fid(BL31_CRYPTO_GROUP, 0x01)
#define FID_BL31_CRYPTO_POWER_CMD            make_fid(BL31_CRYPTO_GROUP, 0x02)
#define FID_BL31_CRYPTO_POWER_CONSUMPTION    make_fid(BL31_CRYPTO_GROUP, 0x03)
#define FID_BL31_CRYPTO_TRNG_DATA_COLLECTION make_fid(BL31_CRYPTO_GROUP, 0x04)
#define FID_BL31_CRYPTO_VECTOR               make_fid(BL31_CRYPTO_GROUP, 0x05)
#define FID_MPMIC_INIT_CONFIG                make_fid(BL31_MPMIC_GROUP, 0x00)
#define FID_BL31_ACPU_TEST_COMMON_CMD        make_fid(BL31_ACPU_TEST_GROUP, 0x00)
#define FID_BL31_ENG_READ_REG                make_fid(BL31_ENG_READ_WRITE_GROUP, 0x00)
#define FID_BL31_ENG_WRITE_REG               make_fid(BL31_ENG_READ_WRITE_GROUP, 0x01)
#define FID_BL31_CE_TEST_AES                 make_fid(BL31_CE_TEST_GROUP, 0x00)
#define FID_BL31_CE_TEST_SHA1                make_fid(BL31_CE_TEST_GROUP, 0x01)
#define FID_BL31_CE_TEST_SHA256              make_fid(BL31_CE_TEST_GROUP, 0x02)
#define FID_BL31_CE_TEST_SHA512              make_fid(BL31_CE_TEST_GROUP, 0x03)
#define FID_BL31_OEM_CPU_PWR_CORE_STATE      make_fid(BL31_OEM_CPU_PWR_GROUP, 0x00)
#define FID_BL31_PMU_PARTID_CORE_READ        make_fid(BL31_PMU_PARTID_GROUP, 0x00)
#define FID_BL31_PMU_PARTID_CORE_WRITE       make_fid(BL31_PMU_PARTID_GROUP, 0x01)
#define FID_BL31_PMU_PARTID_DSU_READ         make_fid(BL31_PMU_PARTID_GROUP, 0x02)
#define FID_BL31_PMU_PARTID_DSU_WRITE        make_fid(BL31_PMU_PARTID_GROUP, 0x03)
#define FID_BL31_ACPU_CHIPTEST_COMMON        make_fid(BL31_ACPU_CHIPTEST_GROUP, 0x00)
#define FID_BL31_ACPU_CHIPTEST_MPAM          make_fid(BL31_ACPU_CHIPTEST_GROUP, 0x01)
#define FID_BL31_ACPU_CHIPTEST_GIC           make_fid(BL31_ACPU_CHIPTEST_GROUP, 0x02)
#define FID_BL31_ACPU_CHIPTEST_TIMER         make_fid(BL31_ACPU_CHIPTEST_GROUP, 0x03)
#define FID_BL31_LBMNT_CONFIG                make_fid(BL31_LBMNT_GROUP, 0x00)
#define FID_BL31_PERF_PARTICLE_CFG           make_fid(BL31_PERF_PARTICLE_GROUP, 0x00)
#define FID_BL31_PARTICLE_DVFS_PROFILE       make_fid(BL31_PERF_PARTICLE_GROUP, 0x01)
#define FID_SMC_CALLBACK_TEST_BASE           make_fid(BL31_SMC_CALLBACK_TEST_GROUP, 0x00)
#define FID_BL31_TEST_PASS_THROUGH           make_fid(BL31_TEST_GROUP, 0x00)
#define FID_BL31_TEST_SEC_MEASURE            make_fid(BL31_TEST_GROUP, 0x01)
#endif
