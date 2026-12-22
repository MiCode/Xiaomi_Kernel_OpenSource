#ifndef __DFX_MEMORY_LAYOUT__
#define __DFX_MEMORY_LAYOUT__

#include "memory_layout.h"

#define SZ_K(n)         ((n) * 1024)

#define DFX_RESERVED_MEM_ADDR               0x10000
#define DFX_RESERVED_MEM_SIZE               0x800000

#define DFX_MEM_RESERVED_HEADER_ADDR        DFX_RESERVED_MEM_ADDR
#define DFX_MEM_RESERVED_HEADER_SIZE        SZ_K(1)

#define DFX_MEM_KERNEL_PARAM_ADDR           (DFX_MEM_RESERVED_HEADER_ADDR + DFX_MEM_RESERVED_HEADER_SIZE)
#define DFX_MEM_KERNEL_PARAM_SIZE           SZ_K(4)

#define DFX_MEM_FASTBOOTLOG_ADDR            (DFX_MEM_KERNEL_PARAM_ADDR + DFX_MEM_KERNEL_PARAM_SIZE)
#define DFX_MEM_FASTBOOTLOG_SIZE            SZ_K(256)

#define DFX_MEM_BOOT_INFO_ADDR              (DFX_MEM_FASTBOOTLOG_ADDR + DFX_MEM_FASTBOOTLOG_SIZE)
#define DFX_MEM_BOOT_INFO_SIZE              SZ_K(1)

#define DFX_MEM_RSV_ADDR                    (DFX_MEM_BOOT_INFO_ADDR + DFX_MEM_BOOT_INFO_SIZE)
#define DFX_MEM_RSV_SIZE                    SZ_K(10)

#define DFX_MEM_BL2_LOG_ADDR                (DFX_MEM_RSV_ADDR + DFX_MEM_RSV_SIZE)
#define DFX_MEM_BL2_LOG_SIZE                SZ_K(80)

#define DFX_MEM_BL31_SMC_TRACE_ADDR         (DFX_MEM_BL2_LOG_ADDR + DFX_MEM_BL2_LOG_SIZE)
#define DFX_MEM_BL31_SMC_TRACE_SIZE         SZ_K(16)

#define DFX_MEM_BL31_MDR_ADDR               (DFX_MEM_BL31_SMC_TRACE_ADDR + DFX_MEM_BL31_SMC_TRACE_SIZE)
#define DFX_MEM_BL31_MDR_SIZE               SZ_K(16)

#define DFX_MEM_BL31_LOG_ADDR               (DFX_MEM_BL31_MDR_ADDR + DFX_MEM_BL31_MDR_SIZE)
#define DFX_MEM_BL31_LOG_SIZE               SZ_K(128)

#define DFX_MEM_XHEE_LOG_ADDR               (DFX_MEM_BL31_LOG_ADDR + DFX_MEM_BL31_LOG_SIZE)
#define DFX_MEM_XHEE_LOG_SIZE               SZ_K(128)

#define DFX_MEM_XSPM_LOG_ADDR               (DFX_MEM_XHEE_LOG_ADDR + DFX_MEM_XHEE_LOG_SIZE)
#define DFX_MEM_XSPM_LOG_SIZE               SZ_K(128)

#define DFX_MEM_XSP_LOG_ADDR                (DFX_MEM_XSPM_LOG_ADDR + DFX_MEM_XSPM_LOG_SIZE)
#define DFX_MEM_XSP_LOG_SIZE                SZ_K(128)

#define DFX_MEM_SECAP_RES_ADDR              (DFX_MEM_XSP_LOG_ADDR + DFX_MEM_XSP_LOG_SIZE)
#define DFX_MEM_SECAP_RES_SIZE              SZ_K(8)

#define DFX_MEM_TEEOS_LOG_ADDR              (DFX_MEM_SECAP_RES_ADDR + DFX_MEM_SECAP_RES_SIZE)
#define DFX_MEM_TEEOS_LOG_SIZE              SZ_K(516)

#define DFX_MEM_XRSE_LOG_ADDR               (DFX_MEM_TEEOS_LOG_ADDR + DFX_MEM_TEEOS_LOG_SIZE)
#define DFX_MEM_XRSE_LOG_SIZE               SZ_K(128)

#define DFX_MEM_XCTRL_DDR_ADDR              (DFX_MEM_XRSE_LOG_ADDR + DFX_MEM_XRSE_LOG_SIZE)
#define DFX_MEM_XCTRL_DDR_SIZE              SZ_K(128)

#define DFX_MEM_XCTRL_CPU_ADDR              (DFX_MEM_XCTRL_DDR_ADDR + DFX_MEM_XCTRL_DDR_SIZE)
#define DFX_MEM_XCTRL_CPU_SIZE              SZ_K(128)

#define DFX_MEM_LPCTRL_ADDR                 (DFX_MEM_XCTRL_CPU_ADDR + DFX_MEM_XCTRL_CPU_SIZE)
#define DFX_MEM_LPCTRL_SIZE                 SZ_K(548)

#define DFX_MEM_NPU_ADDR                    (DFX_MEM_LPCTRL_ADDR + DFX_MEM_LPCTRL_SIZE)
#define DFX_MEM_NPU_SIZE                    SZ_K(128)

#define DFX_MEM_VDSP_ADDR                   (DFX_MEM_NPU_ADDR + DFX_MEM_NPU_SIZE)
#define DFX_MEM_VDSP_SIZE                   SZ_K(128)

#define DFX_MEM_ISP_ADDR                    (DFX_MEM_VDSP_ADDR + DFX_MEM_VDSP_SIZE)
#define DFX_MEM_ISP_SIZE                    SZ_K(256)

#define DFX_MEM_AUDIO_ADDR                  (DFX_MEM_ISP_ADDR + DFX_MEM_ISP_SIZE)
#define DFX_MEM_AUDIO_SIZE                  SZ_K(64)

#define DFX_MEM_ACPU_ADDR                   (DFX_MEM_AUDIO_ADDR + DFX_MEM_AUDIO_SIZE)
#define DFX_MEM_ACPU_SIZE                   SZ_K(3072)

#define DFX_RESERVED_MEM_END                (DFX_MEM_ACPU_ADDR + DFX_MEM_ACPU_SIZE)
#if (DFX_RESERVED_MEM_END > (DFX_RESERVED_MEM_ADDR + DFX_RESERVED_MEM_SIZE))
#error "Defined dfx memory partitions exceed the total memory size"
#endif

#define BOOT_UP_SIZE                        (0x4)
#define BOOT_UP_ADDR                        (DFX_MEM_KERNEL_PARAM_ADDR - BOOT_UP_SIZE)
#define SUB_REBOOT_REASON_SIZE              (0x4)
#define SUB_REBOOT_REASON_ADDR              (BOOT_UP_ADDR - SUB_REBOOT_REASON_SIZE)
#define REBOOT_REASON_SIZE                  (0x4)
#define REBOOT_REASON_ADDR                  (SUB_REBOOT_REASON_ADDR - REBOOT_REASON_SIZE)
#define REBOOT_BOOTUP_SIZE                  (0x4)
#define REBOOT_BOOTUP_ADDR                  (REBOOT_REASON_ADDR - REBOOT_BOOTUP_SIZE)
#define WDT_IRQ_STATUS_SIZE                 (0x4)
#define WDT_IRQ_STATUS_ADDR                 (REBOOT_BOOTUP_ADDR - WDT_IRQ_STATUS_SIZE)
#define LAST_REBOOT_REASON_SIZE             (0x4)
#define LAST_REBOOT_REASON_ADDR             (WDT_IRQ_STATUS_ADDR - LAST_REBOOT_REASON_SIZE)
#define LAST_REBOOT_SUBREASON_SIZE          (0x4)
#define LAST_REBOOT_SUBREASON_ADDR          (LAST_REBOOT_REASON_ADDR - LAST_REBOOT_SUBREASON_SIZE)
#define SUBPMIC_OCP_INFO_SIZE               (0x4)
#define SUBPMIC_OCP_INFO_ADDR               (LAST_REBOOT_SUBREASON_ADDR - SUBPMIC_OCP_INFO_SIZE)
#define REGULATOR_DFX_INFO_SIZE             (0x200)
#define REGULATOR_DFX_INFO_ADDR             (SUBPMIC_OCP_INFO_ADDR- REGULATOR_DFX_INFO_SIZE)

#define DFX_LOGBUF_ADDR                     (DFX_MEM_KERNEL_PARAM_ADDR)
#define DFX_LOGBUF_SIZE                     (0x8)
#define DFX_MEMDUMP_PARAM_ADDR              (DFX_MEM_KERNEL_PARAM_ADDR + DFX_LOGBUF_SIZE)
#define DFX_MEMDUMP_PARAM_SIZE              (0x1F0)
#define KASLR_SEED_ADDR                     (DFX_MEMDUMP_PARAM_ADDR + DFX_MEMDUMP_PARAM_SIZE)
#define KASLR_SEED_SIZE                     (0x10)
#define SLC_EXCEPTION_STATUS_ADDR           (KASLR_SEED_ADDR + KASLR_SEED_SIZE)
#define SLC_EXCEPTION_STATUS_SIZE           (0x80)
#define DFX_MEM_VALID_MAGIC_ADDR            (SLC_EXCEPTION_STATUS_ADDR + SLC_EXCEPTION_STATUS_SIZE)
#define DFX_MEM_VALID_MAGIC_SIZE            (0x4)
#define DFX_SWITCH_VALUE_ADDR               (DFX_MEM_VALID_MAGIC_ADDR + DFX_MEM_VALID_MAGIC_SIZE)
#define DFX_SWITCH_VALUE_SIZE               (0x80)

#define DFX_MEM_KERNEL_PARAM_END            (DFX_SWITCH_VALUE_ADDR + DFX_SWITCH_VALUE_SIZE)
#if (DFX_MEM_KERNEL_PARAM_END > DFX_MEM_KERNEL_PARAM_ADDR + DFX_MEM_KERNEL_PARAM_SIZE)
#error "Defined dfx kernel param memory partition exceed the total memory size"
#endif

#define DFX_MEM_ACPU_REGS_ADDR              (DFX_MEM_ACPU_ADDR)
#define DFX_MEM_ACPU_REGS_SIZE              SZ_K(16)

#define DFX_MEM_HOOK_STRUCT_ADDR            (DFX_MEM_ACPU_REGS_ADDR + DFX_MEM_ACPU_REGS_SIZE)
#define DFX_MEM_HOOK_STRUCT_SIZE            SZ_K(4)

#define DFX_MEM_HOOK_ADDR                   (DFX_MEM_HOOK_STRUCT_ADDR + DFX_MEM_HOOK_STRUCT_SIZE)
#define DFX_MEM_HOOK_SIZE                   SZ_K(2048)

#define ATF_IRQ_HOOK_ADDR                   (DFX_MEM_HOOK_ADDR + DFX_MEM_HOOK_SIZE)
#define ATF_IRQ_HOOK_SIZE                   SZ_K(16)

#define DFX_MEM_KDUMP_ADDR                  (ATF_IRQ_HOOK_ADDR + ATF_IRQ_HOOK_SIZE)
#define DFX_MEM_KDUMP_SIZE                  SZ_K(4)

#define DFX_MEM_MINIDUMP_ADDR               (DFX_MEM_KDUMP_ADDR + DFX_MEM_KDUMP_SIZE)
#define DFX_MEM_MINIDUMP_SIZE               SZ_K(4)

#define XSPM_HOOK_ADDR                      (DFX_MEM_MINIDUMP_ADDR + DFX_MEM_MINIDUMP_SIZE)
#define XSPM_HOOK_SIZE                      SZ_K(16)

#define XSPM_IRQ_HOOK_ADDR                  (XSPM_HOOK_ADDR + XSPM_HOOK_SIZE)
#define XSPM_IRQ_HOOK_SIZE                  SZ_K(16)

#define DFX_MEM_AVS_ADDR                    (XSPM_IRQ_HOOK_ADDR + XSPM_IRQ_HOOK_SIZE)
#define DFX_MEM_AVS_SIZE                    SZ_K(3)

#define DFX_MEM_AP_RSV_ADDR                 (DFX_MEM_AVS_ADDR + DFX_MEM_AVS_SIZE)
#define DFX_MEM_AP_RSV_SIZE                 SZ_K(1)

#define DFX_MEM_BL2_SMC_TRACE_ADDR          (DFX_MEM_AP_RSV_ADDR + DFX_MEM_AP_RSV_SIZE)
#define DFX_MEM_BL2_SMC_TRACE_SIZE          SZ_K(4)

#define BL31_CONTEXT_TRACE_ADDR             (DFX_MEM_BL2_SMC_TRACE_ADDR + DFX_MEM_BL2_SMC_TRACE_SIZE)
#define BL31_CONTEXT_TRACE_SIZE             SZ_K(8)

#define TEEOS_TRACE_ADDR                    (BL31_CONTEXT_TRACE_ADDR + BL31_CONTEXT_TRACE_SIZE)
#define TEEOS_TRACE_SIZE                    SZ_K(40)

#define SEC_PAGETABLE_TRACE_ADDR            (TEEOS_TRACE_ADDR + TEEOS_TRACE_SIZE)
#define SEC_PAGETABLE_TRACE_SIZE            SZ_K(8)

#define ATF_DMD_ADDR                        (SEC_PAGETABLE_TRACE_ADDR + SEC_PAGETABLE_TRACE_SIZE)
#define ATF_DMD_SIZE                        SZ_K(8)

#define DFX_MEM_ACPU_END                    (ATF_DMD_ADDR + ATF_DMD_SIZE)
#if (DFX_MEM_ACPU_END > DFX_MEM_ACPU_ADDR + DFX_MEM_ACPU_SIZE)
#error "Defined dfx acpu memory partition exceed the total memory size"
#endif

#endif
