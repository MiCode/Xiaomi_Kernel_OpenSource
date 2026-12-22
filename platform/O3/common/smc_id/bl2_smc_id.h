#ifndef __BL2_SMC_ID_H__
#define __BL2_SMC_ID_H__
#define bl2_fid_use(x)                       (((x) & 0xff00) >> 8)
#define OEM_BASE                             0xc3U
#define BL2_BASE_GROUP                       0x00
#define BL2_EFUSE_GROUP                      0x01
#define BL2_LPCTRL_GROUP                     0x02
#define BL2_SHMEM_GROUP                      0x03
#define BL2_MITEE_GROUP                      0x04
#define BL2_SENSORHUB_GROUP                  0x05
#define BL2_SMMU_GROUP                       0x06
#define BL2_XHEE_GROUP                       0x07
#define BL2_DDR_GROUP                        0x08
#define BL2_SECBOOT_GROUP                    0x09
#define BL2_ACPU_TEST_GROUP                  0x0a
#define BL2_XSPM_GROUP                       0x0b
#define BL2_DROPLET_GROUP                    0x0c
#define BL2_ENG_READ_WRITE_GROUP             0x0d
#define BL2_OEM_CPU_PWR_GROUP                0x0e
#define BL2_VOTE_MNG_GROUP                   0x0f
#define BL2_IP_REGULATOR_GROUP               0x10
#define BL2_SPMI_GROUP                       0x11
#define BL2_MEDIA_GROUP                      0x12
#define BL2_RESET_GROUP                      0x13
#define BL2_BOOT_GROUP                       0x14
#define BL2_MNTN_GROUP                       0x15
#define BL2_DPU_GROUP                        0x16
#define BL2_SECDTB_GROUP                     0x17
#define BL2_TZPC_GROUP                       0x18
#define BL2_CRYPTO_GROUP                     0x19
#define BL2_UART_SWITCH_GROUP                0x1a
#define BL2_FTEST_GROUP                      0X1b
#define BL2_NPU_TEST_GROUP                   0x1c
#define BL2_OCM_GROUP                        0x1d
#define BL2_CLK_GROUP                        0x1e
#define BL2_TEST_GROUP                       0x1f
#define BL2_XRSE_AGENT_GROUP                 0X20
#define BL2_IOC_GROUP                        0x21
#define BL2_PMIC_REGULATOR_GROUP             0x22
#define BL2_HWLOCK_GROUP                     0x23
#define BL2_RAS_GROUP                        0x24
#define BL2_XRSE_GROUP                       0x25
#define BL2_AVS_GROUP                        0x26
#define BL2_SPI_MISC_GROUP                   0x27
#define BL2_BCC_GROUP                        0x28
#define BL2_MREGION_CFG_GROUP                0x29
#define BL2_MPMIC_GROUP                      0x2a
#define BL2_CE_TEST_GROUP                    0x2e
#define FID_ATF_MAXGROUP                     0x2f
#define make_fid(group, id)                  ((((OEM_BASE << 16) + group) << \
                                             8) + id)
#define FID_BL2_BOOT_BL31                    make_fid(BL2_BASE_GROUP, 0x00)
#define FID_BL2_SMC_TEST1                    make_fid(BL2_BASE_GROUP, 0x01)
#define FID_BL2_SMC_TEST2                    make_fid(BL2_BASE_GROUP, 0x02)
#define FID_BL2_EFUSE_RD                     make_fid(BL2_EFUSE_GROUP, 0x00)
#define FID_BL2_EFUSE_WR                     make_fid(BL2_EFUSE_GROUP, 0x01)
#define FID_BL2_EFUSE_RD_DEBUG               make_fid(BL2_EFUSE_GROUP, 0x02)
#define FID_BL2_EFUSE_WR_DEBUG               make_fid(BL2_EFUSE_GROUP, 0x03)
#define FID_BL2_SHMEM_INFO                   make_fid(BL2_SHMEM_GROUP, 0x00)
#define FID_BL2_SHMEM_TEST_IN                make_fid(BL2_SHMEM_GROUP, 0x01)
#define FID_BL2_SHMEM_TEST_OUT               make_fid(BL2_SHMEM_GROUP, 0x02)
#define FID_BL2_SHMEM_TEST_INOUT             make_fid(BL2_SHMEM_GROUP, 0x03)
#define FID_BL2_MITEE_SET_CMD                make_fid(BL2_MITEE_GROUP, 0x00)
#define FID_BL2_MITEE_GET_ROT                make_fid(BL2_MITEE_GROUP, 0x01)
#define FID_BL2_MITEE_GET_MAGIC_NUM          make_fid(BL2_MITEE_GROUP, 0x02)
#define FID_BL2_SENSORHUB_POWERON            make_fid(BL2_SENSORHUB_GROUP, 0x00)
#define FID_BL2_SENSORHUB_BOOT               make_fid(BL2_SENSORHUB_GROUP, 0x01)
#define FID_BL2_SENSORHUB_SHUTDOWN           make_fid(BL2_SENSORHUB_GROUP, 0x02)
#define FID_BL2_SMMU_CREATE_TABLE            make_fid(BL2_SMMU_GROUP, 0x00)
#define FID_BL2_XHEE_SET_CMD                 make_fid(BL2_XHEE_GROUP, 0x00)
#define FID_BL2_DDR_BIST                     make_fid(BL2_DDR_GROUP, 0x00)
#define FID_BL2_SECBOOT_VERIFY_IMAGE         make_fid(BL2_SECBOOT_GROUP, 0x00)
#define FID_BL2_SECBOOT_PACKAGE_SIZE         make_fid(BL2_SECBOOT_GROUP, 0x01)
#define FID_BL2_SECBOOT_GET_DEV_INFO         make_fid(BL2_SECBOOT_GROUP, 0x02)
#define FID_BL2_SECBOOT_GET_AUTH_RESULT      make_fid(BL2_SECBOOT_GROUP, 0x03)
#define FID_BL2_SECBOOT_GET_RNG              make_fid(BL2_SECBOOT_GROUP, 0x04)
#define FID_BL2_SECBOOT_ISP_PREPROCESS       make_fid(BL2_SECBOOT_GROUP, 0x05)
#define FID_BL2_ACPU_TEST_COMMON_CMD         make_fid(BL2_ACPU_TEST_GROUP, 0x00)
#define FID_BL2_ACPU_TEST_MPAM_CMD           make_fid(BL2_ACPU_TEST_GROUP, 0x01)
#define FID_BL2_ACPU_TEST_GIC_CMD            make_fid(BL2_ACPU_TEST_GROUP, 0x02)
#define FID_BL2_ACPU_TEST_TIMER_CMD          make_fid(BL2_ACPU_TEST_GROUP, 0x03)
#define FID_BL2_XSPM_SET_CMD                 make_fid(BL2_XSPM_GROUP, 0x00)
#define FID_BL2_DROPLET_SET_CMD              make_fid(BL2_DROPLET_GROUP, 0x00)
#define FID_BL2_ENG_READ_REG                 make_fid(BL2_ENG_READ_WRITE_GROUP, 0x00)
#define FID_BL2_ENG_WRITE_REG                make_fid(BL2_ENG_READ_WRITE_GROUP, 0x01)
#define FID_BL2_OEM_CPU_PWR_CORE_STATE       make_fid(BL2_OEM_CPU_PWR_GROUP, 0x00)
#define FID_BL2_VOTE_MNG_GET                 make_fid(BL2_VOTE_MNG_GROUP, 0x00)
#define FID_BL2_IP_REGULATOR_OFF             make_fid(BL2_IP_REGULATOR_GROUP, 0x00)
#define FID_BL2_IP_REGULATOR_ON              make_fid(BL2_IP_REGULATOR_GROUP, 0x01)
#define FID_SPMI_BURST_READ                  make_fid(BL2_SPMI_GROUP, 0x00)
#define FID_SPMI_BURST_WRITE                 make_fid(BL2_SPMI_GROUP, 0x01)
#define FID_BL2_RESET_SET                    make_fid(BL2_RESET_GROUP, 0x00)
#define FID_BL2_RESET_GET                    make_fid(BL2_RESET_GROUP, 0x01)
#define FID_BL2_BOOT_GET_BOOT_STATUS         make_fid(BL2_BOOT_GROUP, 0x00)
#define FID_BL2_BOOT_RESET_SYSTEM            make_fid(BL2_BOOT_GROUP, 0x01)
#define FID_BL2_BOOT_SHUTDOWN                make_fid(BL2_BOOT_GROUP, 0x02)
#define FID_BL2_MNTN_RESET_REG_CRG           make_fid(BL2_MNTN_GROUP, 0x00)
#define FID_BL2_DPU_READ_REG                 make_fid(BL2_DPU_GROUP, 0x00)
#define FID_BL2_DPU_WRITE_REG                make_fid(BL2_DPU_GROUP, 0x01)
#define FID_BL2_DPU_PERI_DSI_ON_REG          make_fid(BL2_DPU_GROUP, 0x02)
#define FID_BL2_SECDTB_OVERLAY               make_fid(BL2_SECDTB_GROUP, 0x00)
#define FID_XRSE_TZPC_SET                    make_fid(BL2_TZPC_GROUP, 0x00)
#define FID_BL2_CRYPTO_RPMB_HMAC             make_fid(BL2_CRYPTO_GROUP, 0x00)
#define FID_BL2_CRYPTO_TEST                  make_fid(BL2_CRYPTO_GROUP, 0x01)
#define FID_BL2_CRYPTO_TRNG                  make_fid(BL2_CRYPTO_GROUP, 0x02)
#define FID_BL2_CRYPTO_POWER_CMD             make_fid(BL2_CRYPTO_GROUP, 0x03)
#define FID_BL2_UART_SWITCH                  make_fid(BL2_UART_SWITCH_GROUP, 0x00)
#define FID_FTEST_SEND_XRSE                  make_fid(BL2_FTEST_GROUP, 0x00)
#define FID_FTEST_RECV_XRSE                  make_fid(BL2_FTEST_GROUP, 0x01)
#define FID_BL2_NPU_BOOT                     make_fid(BL2_NPU_TEST_GROUP, 0x00)
#define FID_BL2_NPU_SHUTDOWN                 make_fid(BL2_NPU_TEST_GROUP, 0x01)
#define FID_BL2_VDSP_DISRESET                make_fid(BL2_NPU_TEST_GROUP, 0x02)
#define FID_BL2_VDSP_RESET                   make_fid(BL2_NPU_TEST_GROUP, 0x03)
#define FID_BL2_VDSP_HALT                    make_fid(BL2_NPU_TEST_GROUP, 0x04)
#define FID_BL2_VDSP_RELEASE                 make_fid(BL2_NPU_TEST_GROUP, 0x05)
#define FID_BL2_NPU_TCU_LINK_UP              make_fid(BL2_NPU_TEST_GROUP, 0x06)
#define FID_BL2_NPU_TCU_LINK_DOWN            make_fid(BL2_NPU_TEST_GROUP, 0x07)
#define FID_BL2_MCU_VDSP_DISRESET            make_fid(BL2_NPU_TEST_GROUP, 0x08)
#define FID_BL2_MCU_VDSP_RESET               make_fid(BL2_NPU_TEST_GROUP, 0x09)
#define FID_BL2_OCM_SET_ATTR                 make_fid(BL2_OCM_GROUP, 0x00)
#define FID_BL2_OCM_CLR_ATTR                 make_fid(BL2_OCM_GROUP, 0x01)
#define FID_BL2_PLL_TEST                     make_fid(BL2_CLK_GROUP, 0x00)
#define FID_BL2_CLK_PLL                      make_fid(BL2_CLK_GROUP, 0x01)
#define FID_BL2_COPY_ID                      make_fid(BL2_TEST_GROUP, 0x00)
#define FID_XRSE_AGENT_CHIPTEST              make_fid(BL2_XRSE_AGENT_GROUP, 0x00)
#define FID_XRSE_AGENT_GETLOG                make_fid(BL2_XRSE_AGENT_GROUP, 0x01)
#define FID_IOC_CONFIG_GET                   make_fid(BL2_IOC_GROUP, 0x00)
#define FID_IOC_CONFIG_SET                   make_fid(BL2_IOC_GROUP, 0x01)
#define FID_IOC_FUNC_GET                     make_fid(BL2_IOC_GROUP, 0x02)
#define FID_IOC_FUNC_SET                     make_fid(BL2_IOC_GROUP, 0x03)
#define FID_BL2_PMIC_REGULATOR_ENABLE        make_fid(BL2_PMIC_REGULATOR_GROUP, 0x00)
#define FID_BL2_PMIC_REGULATOR_DISABLE       make_fid(BL2_PMIC_REGULATOR_GROUP, 0x01)
#define FID_BL2_PMIC_REGULATOR_IS_EN         make_fid(BL2_PMIC_REGULATOR_GROUP, 0x02)
#define FID_BL2_PMIC_REGULATOR_SET_MV        make_fid(BL2_PMIC_REGULATOR_GROUP, 0x03)
#define FID_BL2_PMIC_REGULATOR_GET_MV        make_fid(BL2_PMIC_REGULATOR_GROUP, 0x04)
#define FID_HWLOCK_TRYLOCK                   make_fid(BL2_HWLOCK_GROUP, 0x00)
#define FID_HWLOCK_UNLOCK                    make_fid(BL2_HWLOCK_GROUP, 0x01)
#define FID_BL2_RAS_EA                       make_fid(BL2_RAS_GROUP, 0x00)
#define FID_BL2_RAS_INTERRUPT_OP             make_fid(BL2_RAS_GROUP, 0x01)
#define FID_BL2_XRSE_VOTE                    make_fid(BL2_XRSE_GROUP, 0x00)
#define FID_BL2_XRSE_FUZZ                    make_fid(BL2_XRSE_GROUP, 0x01)
#define FID_BL2_XRSE_DFX                     make_fid(BL2_XRSE_GROUP, 0x02)
#define FID_BL2_AVS_HPM_POWER_ON             make_fid(BL2_AVS_GROUP, 0x00)
#define FID_BL2_AVS_HPM_POWER_OFF            make_fid(BL2_AVS_GROUP, 0x01)
#define FID_BL2_AVS_HPM_GET_CODE             make_fid(BL2_AVS_GROUP, 0x02)
#define FID_BL2_AVS_DDR_READ                 make_fid(BL2_AVS_GROUP, 0x03)
#define FID_BL2_AVS_DDR_WRITE                make_fid(BL2_AVS_GROUP, 0x04)
#define FID_SPI_MISC_CONFIG_TZPC             make_fid(BL2_SPI_MISC_GROUP, 0x00)
#define FID_SPI_MISC_CONFIG_CRG              make_fid(BL2_SPI_MISC_GROUP, 0x01)
#define FID_SPI_MISC_CONFIG_CLKGTDIV         make_fid(BL2_SPI_MISC_GROUP, 0x02)
#define FID_BL2_GET_BCC                      make_fid(BL2_BCC_GROUP, 0x00)
#define FID_PVMFW_MREGION_CFG                make_fid(BL2_MREGION_CFG_GROUP, 0x00)
#define FID_MPMIC_INIT_CONFIG                make_fid(BL2_MPMIC_GROUP, 0x00)
#define FID_BL2_CE_TEST_AES                  make_fid(BL2_CE_TEST_GROUP, 0x00)
#define FID_BL2_CE_TEST_SHA1                 make_fid(BL2_CE_TEST_GROUP, 0x01)
#define FID_BL2_CE_TEST_SHA256               make_fid(BL2_CE_TEST_GROUP, 0x02)
#define FID_BL2_CE_TEST_SHA512               make_fid(BL2_CE_TEST_GROUP, 0x03)
#endif
