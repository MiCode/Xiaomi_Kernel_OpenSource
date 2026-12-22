#ifndef __INCLUDE_SYS_PM_PLAT_H__
#define __INCLUDE_SYS_PM_PLAT_H__

#if defined(__KERNEL__) && !defined(__NuttX__)
#include <dt-bindings/xring/platform-specific/sys_ctrl.h>
#include <dt-bindings/xring/platform-specific/lms_crg.h>
#include <dt-bindings/xring/platform-specific/lpis_crg.h>
#include <dt-bindings/xring/platform-specific/pmic/top_reg.h>
#include <dt-bindings/xring/platform-specific/fcm_acpu_address_map.h>
#else
#include "sys_ctrl.h"
#include "lms_crg.h"
#include "lpis_crg.h"
#include "pmic/coul1_ctrl.h"
#include "pmic/coul2_ctrl.h"
#include "pmic/sys_crg.h"
#include "pmic/vr_ctrl.h"
#include "pmic/pmic_ctrl.h"
#include "pmic/top_reg.h"
#include "fcm_acpu_address_map.h"
#endif

#define ALIGN_8BYTES(addr)	(((addr) + 7) & ~7)
#define ALIGN_4BYTES(addr)	(((addr) + 3) & ~3)

#define ACPU_SYS_CTRL_BASE (ACPU_LMS_SYS_CTRL)
#define SUS_CNT_REG  (SYS_CTRL_STAT_ENTR_CNT6)
#define SUS_CNT_MASK (SYS_CTRL_STAT_ENTR_CNT6_SUS_ENTR_CNT_SHIFT)
#define SUS_CNT_SHIFT (SYS_CTRL_STAT_ENTR_CNT6_SUS_ENTR_CNT_MASK)
#define SUSULP_CNT_REG (SYS_CTRL_STAT_ENTR_CNT7)
#define SUSULP_CNT_MASK (SYS_CTRL_STAT_ENTR_CNT7_SUS_ULP_ENTR_CNT_SHIFT)
#define SUSULP_CNT_SHIFT (SYS_CTRL_STAT_ENTR_CNT7_SUS_ULP_ENTR_CNT_MASK)

#define LPCTRL_SRAM_SR_DFX_BASE(lp_sram)   ((lp_sram) + 0x9C800 - 0x10000)

#define LPCTRL_SR_SHMEM_SIZE	(SZ_K(5) + 256)

#define MNTN_SR_FUNC_EXEC_OFFSET             0
#define MNTN_SR_FUNC_EXEC_SIZE              (SR_FUNC_MAX * 16)
#define MNTN_SR_SUBSYS_DURATION_OFFSET      ALIGN_8BYTES(MNTN_SR_FUNC_EXEC_OFFSET + MNTN_SR_FUNC_EXEC_SIZE)
#define MNTN_SR_SUBSYS_DURATION_SIZE        (SUBSYS_MAX * 32)
#define MNTN_SR_CRIT_TS_OFFSET              (MNTN_SR_SUBSYS_DURATION_OFFSET + MNTN_SR_SUBSYS_DURATION_SIZE)
#define MNTN_SR_CRIT_TS_SIZE                (CRIT_EVENT_MAX * 8)
#define MNTN_SR_VOTE_INFO_OFFSET            (MNTN_SR_CRIT_TS_OFFSET + MNTN_SR_CRIT_TS_SIZE)
#define MNTN_SR_VOTE_INFO_SIZE              (SYS_STATE_MAX * 4)
#define MNTN_SR_SYS_STATE_CNT_OFFSET        (MNTN_SR_VOTE_INFO_OFFSET + MNTN_SR_VOTE_INFO_SIZE)
#define MNTN_SR_SYS_STATE_CNT_SIZE          (SYS_STATE_MAX * 4)
#define MNTN_SR_SW_WAKEUP_COUNT_OFFSET      (MNTN_SR_SYS_STATE_CNT_OFFSET + MNTN_SR_SYS_STATE_CNT_SIZE)
#define MNTN_SR_SW_WAKEUP_COUNT_SIZE        (WAKEUP_MASTER_MAX * 4)
#define MNTN_SR_HW_WAKEUP_COUNT_OFFSET      (MNTN_SR_SW_WAKEUP_COUNT_OFFSET + MNTN_SR_SW_WAKEUP_COUNT_SIZE)
#define MNTN_SR_HW_WAKEUP_COUNT_SIZE        (sizeof(count_t) * SW_WAKEUP_VOTER_MAX + sizeof(struct wakeup_tracker))
#define MNTN_SR_SYSCTRL_STATU_REG_OFFSET    (ALIGN_4BYTES(MNTN_SR_HW_WAKEUP_COUNT_OFFSET + MNTN_SR_HW_WAKEUP_COUNT_SIZE))
#define MNTN_SR_SYSCTRL_STATU_REG_SIZE      (4)
#define MNTN_SR_STATE_DURATION_OFFSET       ALIGN_8BYTES(MNTN_SR_SYSCTRL_STATU_REG_OFFSET + MNTN_SR_SYSCTRL_STATU_REG_SIZE)
#define MNTN_SR_STATE_DURATION_SIZE         (SYS_STATE_MAX * 32)
#define MNTN_SR_WAKEUP_CAUSE_OFFSET         (MNTN_SR_STATE_DURATION_OFFSET + MNTN_SR_STATE_DURATION_SIZE)
#define MNTN_SR_WAKEUP_CAUSE_SIZE           (16)
#define MNTN_SR_DOZE_DFX_OFFSET             (MNTN_SR_WAKEUP_CAUSE_OFFSET + MNTN_SR_WAKEUP_CAUSE_SIZE)
#define MNTN_SR_DOZE_DFX_SIZE               (0x200)

#define DDR_SR_FUNC_EXEC_OFFSET             0
#define DDR_SR_FUNC_EXEC_SIZE               MNTN_SR_FUNC_EXEC_SIZE
#define DDR_SR_SUBSYS_DURATION_OFFSET       MNTN_SR_SUBSYS_DURATION_OFFSET
#define DDR_SR_SUBSYS_DURATION_SIZE         MNTN_SR_SUBSYS_DURATION_SIZE
#define DDR_SR_CRIT_TS_OFFSET               MNTN_SR_CRIT_TS_OFFSET
#define DDR_SR_CRIT_TS_SIZE                 MNTN_SR_CRIT_TS_SIZE
#define DDR_SR_VOTE_INFO_OFFSET             MNTN_SR_VOTE_INFO_OFFSET
#define DDR_SR_VOTE_INFO_SIZE               MNTN_SR_VOTE_INFO_SIZE
#define DDR_SR_SYS_STATE_CNT_OFFSET         MNTN_SR_SYS_STATE_CNT_OFFSET
#define DDR_SR_SYS_STATE_CNT_SIZE           MNTN_SR_SYS_STATE_CNT_SIZE
#define DDR_SR_SW_WAKEUP_COUNT_OFFSET       MNTN_SR_SW_WAKEUP_COUNT_OFFSET
#define DDR_SR_SW_WAKEUP_COUNT_SIZE         MNTN_SR_SW_WAKEUP_COUNT_SIZE
#define DDR_SR_HW_WAKEUP_COUNT_OFFSET       MNTN_SR_HW_WAKEUP_COUNT_OFFSET
#define DDR_SR_HW_WAKEUP_COUNT_SIZE         MNTN_SR_HW_WAKEUP_COUNT_SIZE
#define DDR_SR_SYSCTRL_STATU_OFFSET         MNTN_SR_SYSCTRL_STATU_REG_OFFSET
#define DDR_SR_SYSCTRL_STATU_SIZE           MNTN_SR_SYSCTRL_STATU_REG_SIZE
#define DDR_SR_STATE_DURATION_OFFSET        MNTN_SR_STATE_DURATION_OFFSET
#define DDR_SR_STATE_DURAION_SIZE           MNTN_SR_STATE_DURATION_SIZE

#define DDR_SR_DFX_SHARE_SIZE          (DDR_SR_STATE_DURATION_OFFSET  +\
					DDR_SR_STATE_DURAION_SIZE)

#define DDR_SR_SUBSYS_LOW_POWER_OFFSET      DDR_SR_SUBSYS_DURATION_OFFSET
#define DDR_SR_WAKEUP_COUNT_OFFSET          DDR_SR_HW_WAKEUP_COUNT_OFFSET
#define DDR_SR_DFX_STATE_OFFSET             DDR_SR_SYSCTRL_STATU_OFFSET
#define DDR_SR_DFX_STATE_TIME_OFFSET        DDR_SR_STATE_DURATION_OFFSET

#define PMU_TICKMARK_REG      TOP_REG_TOPREG_RESERVED4
#define GPIO_WAKEUP_NUM       (81)
#define NS_IPC_WAKEUP_CH_NUM  (25)
#define S_IPC_WAKEUP_CH_NUM   (22)
#define IPC_WAKEUP_CH_NUM     (NS_IPC_WAKEUP_CH_NUM + S_IPC_WAKEUP_CH_NUM)
#define IPC_CH(sec, ch)       ((sec) ? (NS_IPC_WAKEUP_CH_NUM + (ch)) : (ch))

#define WAKEUP_SRC_TYPE_SHIFT 12
#define WAKEUP_SRC_TYPE_MASK  0xF000
#define WAKEUP_SRC_INDEX_MASK 0x0FFF
#define WAKEUP_SRC_TYPE_TO_BITS(type)   (((uint16_t)(type)) << WAKEUP_SRC_TYPE_SHIFT)
#define WAKEUP_SRC_INDEX_TO_BITS(index) ((uint16_t)(index))
#define SET_WAKEUP_SRC_TYPE(type, index) \
    ((WAKEUP_SRC_TYPE_TO_BITS(type) & WAKEUP_SRC_TYPE_MASK) | (index & WAKEUP_SRC_INDEX_MASK))
#define GET_WAKEUP_SRC_TYPE(src_type_index) \
    ((wakeup_source_type_e)((src_type_index & WAKEUP_SRC_TYPE_MASK) >> WAKEUP_SRC_TYPE_SHIFT))
#define GET_WAKEUP_SRC_INDEX(src_type_index) ((src_type_index) & WAKEUP_SRC_INDEX_MASK)

#define SYS_STATE_VOTERS \
	X(VOTER_LPCTRL,		"lpctrl") \
	X(VOTER_SENSORHUB,	"sensorhub") \
	X(VOTER_ADSP,		"adsp") \
	X(VOTER_XCTRL_CPU,	"xctrl_cpu") \
	X(VOTER_XRSE,		"xrse") \
	X(VOTER_MEDIA,		"media") \
	X(VOTER_CSI_PWR,	"csi_pwr") \
	X(VOTER_TEST,		"voter_test")

#define SYS_STATES \
	X(SYS_STATE_NORMAL,		"normal") \
	X(SYS_STATE_STANDBY,		"standby") \
	X(SYS_STATE_SLEEP,		"sleep") \
	X(SYS_STATE_SLEEP_ULP,		"slp_ulp") \
	X(SYS_STATE_SUSPEND,		"suspend") \
	X(SYS_STATE_SUSPEND_ULP,	"sus_ulp") \
	X(SYS_STATE_DOZE1,		"doze1") \
	X(SYS_STATE_DOZE2,		"doze2")

#define WAKEUP_INDEXS \
	X(WAKEUP_INDEX_ULP2LP,	"ulp2lp") \
	X(WAKEUP_INDEX_LP2NOR,	"lp2nor") \
	X(WAKEUP_INDEX_LP2STD,	"lp2std") \

#define WAKEUP_STATES \
	X(WAKEUP_STATE_SLPULP,	"slpulp") \
	X(WAKEUP_STATE_SUSULP,	"susulp") \
	X(WAKEUP_STATE_SUS,	"suspend") \
	X(WAKEUP_STATE_SLP,	"sleep") \
	X(WAKEUP_STATE_STD,	"standby") \

#define WAKEUP_MASTERS \
	X(WAKEUP_MASTER_ACPU,   "acpu") \
	X(WAKEUP_MASTER_SHUB,   "shub") \
	X(WAKEUP_MASTER_ADSP,   "adsp") \
	X(WAKEUP_MASTER_LPCORE, "lpcore")

#define WKUP_INFO_LMS0_SIZE		(16)
#define WKUP_INFO_LMS1_SIZE		(16)
#define WKUP_INFO_LMS2_SIZE		(3)
#define WKUP_INFO_LPIS_GPIO_SIZE	(1)
#define WKUP_INFO_PERI_GPIO_SIZE	(1)
#define WKUP_INFO_FIQ_SIZE		(1)
#define WKUP_INFO_CSI_GPIO_SIZE		(1)
#define WKUP_INFO_HSS2_GPIO_SIZE	(1)
#define WKUP_INFO_PERI2LMS_SIZE		(1)
#define WKUP_INFO_TIMESTAMP_SIZE	(1)
#define WKUP_INFO_SATCOM_SIZE		(1)
#define WKUP_INFO_NOC_SIZE		(1)

#define WKUP_INFO_LMS0_SHIFT		(0)
#define WKUP_INFO_LMS1_SHIFT		(WKUP_INFO_LMS0_SHIFT + WKUP_INFO_LMS0_SIZE)
#define WKUP_INFO_LMS2_SHIFT		(WKUP_INFO_LMS1_SHIFT + WKUP_INFO_LMS1_SIZE)
#define WKUP_INFO_LPIS_GPIO_SHIFT	(WKUP_INFO_LMS2_SHIFT + WKUP_INFO_LMS2_SIZE)
#define WKUP_INFO_PERI_GPIO_SHIFT	(WKUP_INFO_LPIS_GPIO_SHIFT + WKUP_INFO_LPIS_GPIO_SIZE)
#define WKUP_INFO_CSI_GPIO_SHIFT	(WKUP_INFO_PERI_GPIO_SHIFT + WKUP_INFO_PERI_GPIO_SIZE)
#define WKUP_INFO_HSS2_GPIO_SHIFT	(WKUP_INFO_CSI_GPIO_SHIFT + WKUP_INFO_HSS2_GPIO_SIZE)
#define WKUP_INFO_PERI2LMS_SHIFT		(WKUP_INFO_HSS2_GPIO_SHIFT + WKUP_INFO_PERI2LMS_SIZE)
#define WKUP_INFO_TIMESTAMP_SHIFT	(WKUP_INFO_PERI2LMS_SHIFT + WKUP_INFO_TIMESTAMP_SIZE)
#define WKUP_INFO_SATCOM_SHIFT		(WKUP_INFO_TIMESTAMP_SHIFT + WKUP_INFO_SATCOM_SIZE)
#define WKUP_INFO_NOC_SHIFT		(WKUP_INFO_SATCOM_SHIFT + WKUP_INFO_SATCOM_SIZE)
#define WKUP_INFO_FIQ_SHIFT		(WKUP_INFO_NOC_SHIFT + WKUP_INFO_NOC_SIZE)

#define WAKEUP_SOURCES \
	X(WAKEUP_SRC_UNKNOWN = 0,	"unknow") \
	X(WAKEUP_SRC_VAD,		"vad") \
	X(WAKEUP_SRC_RTC0,		"rtc0") \
	X(WAKEUP_SRC_RTC1,		"rtc1") \
	X(WAKEUP_SRC_TIMER00,		"timer00") \
	X(WAKEUP_SRC_TIMER01,           "timer01") \
	X(WAKEUP_SRC_TIMER10,		"timer10") \
	X(WAKEUP_SRC_TIMER11,		"timer11") \
	X(WAKEUP_SRC_TIMER20,		"timer20") \
	X(WAKEUP_SRC_TIMER21,		"timer21") \
	X(WAKEUP_SRC_TIMER30,		"timer30") \
	X(WAKEUP_SRC_TIMER31,		"timer31") \
	X(WAKEUP_SRC_TIMER40,		"timer40") \
	X(WAKEUP_SRC_TIMER41,		"timer41") \
	X(WAKEUP_SRC_TIMER50,		"timer50") \
	X(WAKEUP_SRC_TIMER51,		"timer51") \
	X(WAKEUP_SRC_TIMER60,		"timer60") \
	X(WAKEUP_SRC_TIMER61,		"timer61") \
	X(WAKEUP_SRC_TIMER70,		"timer70") \
	X(WAKEUP_SRC_TIMER71,		"timer71") \
	X(WAKEUP_SRC_TIMER80,		"timer80") \
	X(WAKEUP_SRC_TIMER81,		"timer81") \
	X(WAKEUP_SRC_PMU_INT,		"pmu_int") \
	X(WAKEUP_SRC_CPMU1_INT,		"cpmu1_int") \
	X(WAKEUP_SRC_CPMU2_INT,		"cpmu2_int") \
	X(WAKEUP_SRC_CPMU3_INT,		"cpmu3_int") \
	X(WAKEUP_SRC_CPMU4_INT,		"cpmu4_int") \
	X(WAKEUP_SRC_CPMU5_INT,		"cpmu5_int") \
	X(WAKEUP_SRC_CPMU6_INT,		"cpmu6_int") \
	X(WAKEUP_SRC_SPMI_ERR,		"SPMI_ERR") \
	X(WAKEUP_SRC_LPCTRL_FIQ,	"LPCTRL_FIQ") \
	X(WAKEUP_SRC_SH_WDT,		"sh_wdt") \
	X(WAKEUP_SRC_M85_LOCKUP,	"m85_lockup") \
	X(WAKEUP_SRC_M85_SYSRESETREQ,	"m85_sysresetreq") \
	X(WAKEUP_SRC_AO_IPC,		"ao_ipc") \
	X(WAKEUP_SRC_PRIVATE_KEY,	"private_key") \
	X(WAKEUP_SRC_LPIS_GPIO,		"lpis_gpio") \
	X(WAKEUP_SRC_PERI_GPIO,		"peri_gpio") \
	X(WAKEUP_SRC_CSI_GPIO,		"csi_gpio") \
	X(WAKEUP_SRC_HSS2_GPIO,		"hss2_gpio") \
	X(WAKEUP_SRC_PERI2LMS,		"peri2lms") \
	X(WAKEUP_SRC_TIMESTAMP,		"timestamp") \
	X(WAKEUP_SRC_SATCOM,		"satcom_wkup") \
	X(WAKEUP_SRC_NOC,		"noc") \
	X(WAKEUP_SRC_FIQ,		"fiq") \
	X(WAKEUP_SRC_196_BUSFAULT,      "merge_196_busfault") \
	X(WAKEUP_SRC_SH_MERGE,		"sh_merge")

#define SR_EXEC_FUNCS \
	X(SR_DSU_CLUSTER_POWER_DOWN, "dsu_cluster_power_off") \
	X(SR_SHUBCHIP_POWER_DOWN,    "shubchip_power_down") \
	X(SR_XRSE_POWEROFF_SETDDR,   "xrse_poweroff_setddr") \
	X(SR_DDR_SUSPEND_OP,         "ddr_suspend_op") \
	X(SR_PERIFIX_POWEROFF,       "perifix_poweroff") \
	X(SR_PERIFIX_POWERON,        "perifix_poweron") \
	X(SR_DDR_RESUME_OP,          "ddr_resume_op") \
	X(SR_XRSE_POWERON,           "xrse_poweron") \
	X(SR_SHUBCHIP_POWER_ON,      "subchip_power_on") \
	X(SR_DSU_CLUSTER_POWER_UP,   "dsu_cluster_power_up")

#define CRITICAL_EVENTS \
	X(CRIT_EVENT_ACPU_SUSPEND,      "acpu_suspend") \
	X(CRIT_EVENT_ATF_SUSPEND,       "bl31_suspend") \
	X(CRIT_EVENT_XCTRL_CPU_SUSPEND, "xcpu_suspend") \
	X(CRIT_EVENT_LPCTRL_SUSPEND,    "lpctrl_suspend") \
	X(CRIT_EVENT_LPCTRL_SUS_ULP,    "lpctrl_sus_ulp") \
	X(CRIT_EVENT_LPCTRL_RESUME,     "lpctrl_resume") \
	X(CRIT_EVENT_XCTRL_CPU_RESUME,  "xcpu_resume") \
	X(CRIT_EVENT_ATF_RESUME,        "bl31_resume") \
	X(CRIT_EVENT_ACPU_RESUME,       "acpu_resume")

#define SW_WAKEUP_VOTERS \
	X(SW_WAKEUP_LPCORE, "lpcore") \
	X(SW_WAKEUP_SHUB,   "shub") \
	X(SW_WAKEUP_ADSP,   "adsp")

#define SUBSYS_ID \
	X(SUBSYS_XCTRL_CPU, "xctrl_cpu") \
	X(SUBSYS_SHUB,      "shub") \
	X(SUBSYS_ADSP,      "adsp") \
	X(SUBSYS_LCORE,     "lpcore") \
	X(SUBSYS_XRSE,      "xrse")

#define VAL_OF(elem) elem
#define STR_OF(elem) #elem

#define SCTRL_OFFSET_LIST(item) \
	item(SYS_CTRL_STAT), \
	item(SYS_CTRL_INTR_HPS2LPS_DONE_LPMCU_INT_STATUS), \
	item(SYS_CTRL_INTR_LPS2HPS_DONE_LPMCU_INT_STATUS), \
	item(SYS_CTRL_INTR_ULPS2LPS_DONE_LPMCU_INT_STATUS), \
	item(SYS_CTRL_INTR_TIMEOUT_ERR_LPMCU_INT_STATUS), \
	item(SYS_CTRL_DEBUG_BYPASS_CFG), \
	item(SYS_CTRL_STAT_ENTR_CNT0), \
	item(SYS_CTRL_STAT_ENTR_CNT1), \
	item(SYS_CTRL_STAT_ENTR_CNT2), \
	item(SYS_CTRL_STAT_ENTR_CNT3), \
	item(SYS_CTRL_STAT_ENTR_CNT4), \
	item(SYS_CTRL_STAT_ENTR_CNT5), \
	item(SYS_CTRL_STAT_ENTR_CNT6), \
	item(SYS_CTRL_STAT_ENTR_CNT7), \
	item(SYS_CTRL_STAT_ENTR_CNT8), \
	item(SYS_CTRL_STAT_ACC_CNT0), \
	item(SYS_CTRL_STAT_ACC_CNT1), \
	item(SYS_CTRL_STAT_SW_MAX0), \
	item(SYS_CTRL_STAT_SW_MAX1), \
	item(SYS_CTRL_STAT_SW_MAX2), \
	item(SYS_CTRL_STAT_SW_MAX3), \
	item(SYS_CTRL_STAT_SW_MAX4), \
	item(SYS_CTRL_STAT_SW_MAX5), \
	item(SYS_CTRL_STAT_SW_MAX6), \
	item(SYS_CTRL_STAT_SW_MAX7), \
	item(SYS_CTRL_STAT_SW_MAX8), \
	item(SYS_CTRL_STAT_SW_MAX9), \
	item(SYS_CTRL_STAT_SW_MAX10), \
	item(SYS_CTRL_STAT_SW_MAX11), \
	item(SYS_CTRL_STAT_SW_MAX12), \
	item(SYS_CTRL_STAT_SW_MAX13), \
	item(SYS_CTRL_STAT_SW_MAX14), \
	item(SYS_CTRL_STAT_SW_MAX15), \
	item(SYS_CTRL_STAT_SW_MAX16), \
	item(SYS_CTRL_STAT_SW_MAX17), \
	item(SYS_CTRL_STAT_WKUP_CNT1), \
	item(SYS_CTRL_STAT_WKUP_CNT2), \
	item(SYS_CTRL_STAT_WKUP_CNT3), \
	item(SYS_CTRL_STAT_WKUP_CNT4), \
	item(SYS_CTRL_STAT_WKUP_CNT5), \
	item(SYS_CTRL_STAT_WKUP_CNT6), \
	item(SYS_CTRL_STAT_WKUP_CNT7), \
	item(SYS_CTRL_STAT_WKUP_CNT8), \
	item(SYS_CTRL_DOZ1_STAT_CNT_MAX), \
	item(SYS_CTRL_DOZ2_STAT_CNT_MAX), \
	item(SYS_CTRL_STD_STAT_CNT_MAX1), \
	item(SYS_CTRL_STD_STAT_CNT_MAX0), \
	item(SYS_CTRL_SUS_STAT_CNT_MAX1), \
	item(SYS_CTRL_SUS_STAT_CNT_MAX0), \
	item(SYS_CTRL_SLP_STAT_CNT_MAX1), \
	item(SYS_CTRL_SLP_STAT_CNT_MAX0), \
	item(SYS_CTRL_SUS_ULP_STAT_CNT_MAX1), \
	item(SYS_CTRL_SUS_ULP_STAT_CNT_MAX0), \
	item(SYS_CTRL_SLP_ULP_STAT_CNT_MAX1), \
	item(SYS_CTRL_SLP_ULP_STAT_CNT_MAX0), \
	item(SYS_CTRL_DOZ1_STAT_CNT1), \
	item(SYS_CTRL_DOZ1_STAT_CNT0), \
	item(SYS_CTRL_DOZ2_STAT_CNT1), \
	item(SYS_CTRL_DOZ2_STAT_CNT0), \
	item(SYS_CTRL_STDBY_STAT_CNT1), \
	item(SYS_CTRL_STDBY_STAT_CNT0), \
	item(SYS_CTRL_SUSPEND_STAT_CNT1), \
	item(SYS_CTRL_SUSPEND_STAT_CNT0), \
	item(SYS_CTRL_SLEEP_STAT_CNT1), \
	item(SYS_CTRL_SLEEP_STAT_CNT0), \
	item(SYS_CTRL_SUSPEND_ULP_STAT_CNT1), \
	item(SYS_CTRL_SUSPEND_ULP_STAT_CNT0), \
	item(SYS_CTRL_SLEEP_ULP_STAT_CNT1), \
	item(SYS_CTRL_SLEEP_ULP_STAT_CNT0), \
	item(SYS_CTRL_DEBUG_SW_CLR_CFG), \
	item(SYS_CTRL_STAT_SW_CNT0), \
	item(SYS_CTRL_STAT_SW_CNT1), \
	item(SYS_CTRL_STAT_SW_CNT2), \
	item(SYS_CTRL_STAT_SW_CNT3), \
	item(SYS_CTRL_DEBUG_ENTER_STA_CLR_CFG), \
	item(SYS_CTRL_DOZE_ENTR_HARD_STAT0), \
	item(SYS_CTRL_DOZE_ENTR_HARD_STAT1), \
	item(SYS_CTRL_DOZE_ENTR_SOFT_STAT), \
	item(SYS_CTRL_ULPS_ENTR_HARD_STAT), \
	item(SYS_CTRL_ULPS_ENTR_SOFT_STAT)

#define LMS_CRG_OFFSET_LIST(item) \
	item(LMS_CRG_CLKGT0_READ), \
	item(LMS_CRG_CLKST0), \
	item(LMS_CRG_CLKGT1_READ), \
	item(LMS_CRG_CLKST1), \
	item(LMS_CRG_RST0_READ), \
	item(LMS_CRG_CLKGT2_READ), \
	item(LMS_CRG_CLKST2), \
	item(LMS_CRG_CLKDIV0), \
	item(LMS_CRG_CLKDIV1), \
	item(LMS_CRG_CLKDIV2), \
	item(LMS_CRG_CLKDIV3), \
	item(LMS_CRG_CLKDIV4), \
	item(LMS_CRG_CLKDIV5), \
	item(LMS_CRG_CLKDIV6), \
	item(LMS_CRG_CLKDIV7), \
	item(LMS_CRG_CLKDIV8), \
	item(LMS_CRG_CLKSEL0), \
	item(LMS_CRG_CLKSEL1), \
	item(LMS_CRG_PERISTAT0), \
	item(LMS_CRG_PERISTAT1), \
	item(LMS_CRG_LP32KPLL_DEBUG_STATE), \
	item(LMS_CRG_LPPLL_ERR_BOOT_CNT), \
	item(LMS_CRG_LPPLL_DEBUG_STATE), \
	item(LMS_CRG_PLL_LOCK_STATE), \
	item(LMS_CRG_INTR_STATUS_PLL), \
	item(LMS_CRG_INTR_STATUS_PLL_MSK), \
	item(LMS_CRG_PERISTAT2), \
	item(LMS_CRG_PERICTRL2), \
	item(LMS_CRG_CLKGT8_READ), \
	item(LMS_CRG_CLKST8), \
	item(LMS_CRG_RST8_READ), \
	item(LMS_CRG_CLKSEL10), \
	item(LMS_CRG_CLKDIV20), \
	item(LMS_CRG_CLKDIV21), \
	item(LMS_CRG_CLKDIV22), \
	item(LMS_CRG_CLKDIV23), \
	item(LMS_CRG_CLKDIV25), \
	item(LMS_CRG_CLKDIV24), \
	item(LMS_CRG_CLKGT10_READ), \
	item(LMS_CRG_CLKST10), \
	item(LMS_CRG_CLKGT11_READ), \
	item(LMS_CRG_CLKST11), \
	item(LMS_CRG_RST11_READ), \
	item(LMS_CRG_CLKDIV40), \
	item(LMS_CRG_CLKDIV41), \
	item(LMS_CRG_CLKDIV42), \
	item(LMS_CRG_CLKSEL20), \
	item(LMS_CRG_CLKSEL21), \
	item(LMS_CRG_PERICTRL10), \
	item(LMS_CRG_PERICTRL11), \
	item(LMS_CRG_PERICTRL12), \
	item(LMS_CRG_PERICTRL20), \
	item(LMS_CRG_PERICTRL13), \
	item(LMS_CRG_PERICTRL14), \
	item(LMS_CRG_PERICTRL15), \
	item(LMS_CRG_PERICTRL16), \
	item(LMS_CRG_PERISTAT10), \
	item(LMS_CRG_PERICTRL17), \
	item(LMS_CRG_CLKDIV43), \
	item(LMS_CRG_PERISTAT11), \
	item(LMS_CRG_PERISTAT12), \
	item(LMS_CRG_LP32KPLL_PRESS_TEST), \
	item(LMS_CRG_LP32KPLL_ERR_BOOT_CNT), \
	item(LMS_CRG_LP32KPLL_LOCKTIMEOUT), \
	item(LMS_CRG_LP32KPLL_CTRL), \
	item(LMS_CRG_LP32KPLL_DEBUG), \
	item(LMS_CRG_LPPLL_VOTE_CFG), \
	item(LMS_CRG_LPPLL_PRESS_TEST), \
	item(LMS_CRG_LPPLL_VOTE_MASK), \
	item(LMS_CRG_LPPLL_VOTE_EN), \
	item(LMS_CRG_LPPLL_VOTE_BYPASS), \
	item(LMS_CRG_LPPLL_VOTE_GT), \
	item(LMS_CRG_LPPLL_CTRL0), \
	item(LMS_CRG_LPPLL_CTRL1), \
	item(LMS_CRG_LPPLL_DEBUG), \
	item(LMS_CRG_PERISTAT30), \
	item(LMS_CRG_PERICTRL30)

#define LPIS_CRG_OFFSET_LIST(item) \
	item(LPIS_CRG_CLKGT0_READ), \
	item(LPIS_CRG_CLKST0), \
	item(LPIS_CRG_RST0_READ), \
	item(LPIS_CRG_CLKGT1_READ), \
	item(LPIS_CRG_CLKST1), \
	item(LPIS_CRG_CLKDIV0), \
	item(LPIS_CRG_CLKDIV1), \
	item(LPIS_CRG_CLKDIV2), \
	item(LPIS_CRG_CLKDIV3), \
	item(LPIS_CRG_PERISTAT0), \
	item(LPIS_CRG_CLKSEL0), \
	item(LPIS_CRG_PERISTAT1), \
	item(LPIS_CRG_PERISTAT2), \
	item(LPIS_CRG_PERISTAT3), \
	item(LPIS_CRG_AUTOFSCTRL0), \
	item(LPIS_CRG_PERISTAT4), \
	item(LPIS_CRG_PERISTAT5), \
	item(LPIS_CRG_AUTOFSCTRL1), \
	item(LPIS_CRG_PERISTAT6), \
	item(LPIS_CRG_PERICTRL0), \
	item(LPIS_CRG_CLKGT6_READ), \
	item(LPIS_CRG_CLKST6), \
	item(LPIS_CRG_RST5_READ), \
	item(LPIS_CRG_PERISTAT10), \
	item(LPIS_CRG_PERICTRL6), \
	item(LPIS_CRG_CLKGT10_READ), \
	item(LPIS_CRG_CLKST10), \
	item(LPIS_CRG_RST10_READ), \
	item(LPIS_CRG_CLKDIV10), \
	item(LPIS_CRG_CLKDIV11), \
	item(LPIS_CRG_CLKDIV12), \
	item(LPIS_CRG_CLKDIV13), \
	item(LPIS_CRG_CLKDIV14), \
	item(LPIS_CRG_CLKDIV15), \
	item(LPIS_CRG_CLKSEL10), \
	item(LPIS_CRG_PERISTAT15), \
	item(LPIS_CRG_PERICTRL10), \
	item(LPIS_CRG_CLKGT16_READ), \
	item(LPIS_CRG_CLKST16), \
	item(LPIS_CRG_CLKGT17_READ), \
	item(LPIS_CRG_CLKST17), \
	item(LPIS_CRG_RST16_READ), \
	item(LPIS_CRG_PERICTRL15), \
	item(LPIS_CRG_CLKDIV20), \
	item(LPIS_CRG_CLKDIV21), \
	item(LPIS_CRG_CLKDIV22), \
	item(LPIS_CRG_CLKDIV23), \
	item(LPIS_CRG_CLKDIV24), \
	item(LPIS_CRG_CLKDIV25), \
	item(LPIS_CRG_CLKDIV26), \
	item(LPIS_CRG_CLKDIV27), \
	item(LPIS_CRG_CLKSEL20), \
	item(LPIS_CRG_PERISTAT20), \
	item(LPIS_CRG_PERICTRL19), \
	item(LPIS_CRG_PERICTRL16), \
	item(LPIS_CRG_PERICTRL17), \
	item(LPIS_CRG_AUTOFSCTRL5), \
	item(LPIS_CRG_AUTOFSCTRL6), \
	item(LPIS_CRG_AUTOFSCTRL7), \
	item(LPIS_CRG_AUTOFSCTRL8), \
	item(LPIS_CRG_AUTOFSCTRL9), \
	item(LPIS_CRG_AUTOFSCTRL10), \
	item(LPIS_CRG_AUTOFSCTRL11), \
	item(LPIS_CRG_PERISTAT21), \
	item(LPIS_CRG_PERICTRL18)

#define PMU_CLK_OFFSET_LIST(item) \
	item(PMIC_CTRL_PCTRL_CONFIG31), \
	item(COUL1_CTRL_SW_COUL1_LP_FOLLOW_EN), \
	item(COUL1_CTRL_SW_COUL1_LP_CNT_EN), \
	item(COUL2_CTRL_SW_COUL2_LP_FOLLOW_EN), \
	item(COUL2_CTRL_SW_COUL2_LP_CNT_EN), \
	item(SYS_CRG_CRG_CONFIG9), \
	item(SYS_CRG_CRG_CONFIG10), \
	item(COUL1_CTRL_SW_COUL1_CFG), \
	item(COUL2_CTRL_SW_COUL2_CFG)

#define PMU_TOP_OFFSET_LIST(item) \
	item(VR_CTRL_LDO_COUL_PWR_REG), \
	item(VR_CTRL_SW_LDO_COUL_VSET), \
	item(VR_CTRL_LDO_ADC_PWR_REG), \
	item(VR_CTRL_SW_LDO_ADC_VSET), \
	item(VR_CTRL_ULLDO5_PWR_REG), \
	item(VR_CTRL_SW_ULLDO5_VSET), \
	item(VR_CTRL_BUCK1_PWR_REG), \
	item(VR_CTRL_SW_BUCK1_VSET), \
	item(VR_CTRL_BUCK2_PWR_REG), \
	item(VR_CTRL_SW_BUCK2_VSET), \
	item(VR_CTRL_BUCK3_PWR_REG), \
	item(VR_CTRL_SW_BUCK3_VSET), \
	item(VR_CTRL_BUCK4_PWR_REG), \
	item(VR_CTRL_SW_BUCK4_VSET), \
	item(VR_CTRL_BUCK5_PWR_REG), \
	item(VR_CTRL_SW_BUCK5_VSET), \
	item(VR_CTRL_BUCK6_PWR_REG), \
	item(VR_CTRL_SW_BUCK6_VSET), \
	item(VR_CTRL_BUCK7_PWR_REG), \
	item(VR_CTRL_SW_BUCK7_VSET), \
	item(VR_CTRL_BUCK8_PWR_REG), \
	item(VR_CTRL_SW_BUCK8_VSET), \
	item(VR_CTRL_BUCK9_PWR_REG), \
	item(VR_CTRL_SW_BUCK9_VSET), \
	item(VR_CTRL_ULLDO1_PWR_REG), \
	item(VR_CTRL_SW_ULLDO1_VSET), \
	item(VR_CTRL_ULLDO2_PWR_REG), \
	item(VR_CTRL_SW_ULLDO2_VSET), \
	item(VR_CTRL_ULLDO3_PWR_REG), \
	item(VR_CTRL_SW_ULLDO3_VSET), \
	item(VR_CTRL_ULLDO4_PWR_REG), \
	item(VR_CTRL_SW_ULLDO4_VSET), \
	item(VR_CTRL_LLDO1_PWR_REG), \
	item(VR_CTRL_SW_LLDO1_VSET), \
	item(VR_CTRL_LLDO2_PWR_REG), \
	item(VR_CTRL_SW_LLDO2_VSET), \
	item(VR_CTRL_LLDO7_PWR_REG), \
	item(VR_CTRL_SW_LLDO7_VSET), \
	item(VR_CTRL_LLDO8_PWR_REG), \
	item(VR_CTRL_SW_LLDO8_VSET), \
	item(VR_CTRL_MLDO2_PWR_REG), \
	item(VR_CTRL_SW_MLDO2_VSET), \
	item(VR_CTRL_MLDO3_PWR_REG), \
	item(VR_CTRL_SW_MLDO3_VSET), \
	item(VR_CTRL_MLDO8_PWR_REG), \
	item(VR_CTRL_SW_MLDO8_VSET), \
	item(VR_CTRL_LDO_XO_PWR_REG), \
	item(VR_CTRL_SW_LDO_XO_VSET0), \
	item(VR_CTRL_SW_LDO_XO_VSET1), \
	item(VR_CTRL_LDO_BUF_PWR_REG), \
	item(VR_CTRL_SW_LDO_BUF_VSET), \
	item(VR_CTRL_LDO_PMUH_PWR_REG), \
	item(VR_CTRL_SW_LDO_PMUH_VSET)

typedef int32_t count_t;

enum time_stat_id {
	SUBSYS = 0,
	STATE = 1,
	TIME_STAT_ID_MAX = 2,
};

enum sys_state_e {
#define X(ENUM, STR) ENUM,
	SYS_STATES
	SYS_STATE_MAX
#undef X
};

enum sys_state_voter_e {
#define X(ENUM, STR) ENUM,
	SYS_STATE_VOTERS
	SYS_STATE_VOTER_MAX
#undef X
};

enum wakeup_index_e {
#define X(ENUM, STR) ENUM,
	WAKEUP_INDEXS
	WAKEUP_INDEX_MAX
#undef X
};

enum wakeup_states_e {
#define X(ENUM, STR) ENUM,
	WAKEUP_STATES
	WAKEUP_STATES_MAX
#undef X
};

enum wakeup_master_e {
#define X(ENUM, STR) ENUM,
	WAKEUP_MASTERS
	WAKEUP_MASTER_MAX
#undef X
};

enum wakeup_source_e {
#define X(ENUM, STR) ENUM,
	WAKEUP_SOURCES
	WAKEUP_SRC_MAX
#undef X
};

enum sr_exec_funcs_e {
#define X(ENUM, STR) ENUM,
	SR_EXEC_FUNCS
	SR_FUNC_MAX
#undef X
};

enum critical_event_e {
#define X(ENUM, STR) ENUM,
	CRITICAL_EVENTS
	CRIT_EVENT_MAX
#undef X
};

enum wakeup_voter_e {
#define X(ENUM, STR) ENUM,
	SW_WAKEUP_VOTERS
	SW_WAKEUP_VOTER_MAX
#undef X
};

enum subsys_id {
#define X(ENUM, STR) ENUM,
	SUBSYS_ID
	SUBSYS_MAX
#undef X
};

struct subsys_low_power {
	uint64_t last_entry_time;
	uint64_t last_exit_time;
	uint64_t total_duration;
	uint64_t count;
};

enum wakeup_source_type_e {
	WAKEUP_SRC_TYPE_INVAL,
	WAKEUP_SRC_TYPE_GPIO,
	WAKEUP_SRC_TYPE_IPC,
	WAKEUP_SRC_TYPE_GENERAL,
	WAKEUP_SRC_TYPE_MAX
};

struct timestamp_range {
	uint64_t timestamp_in;
	uint64_t timestamp_out;
};

struct comb_wakeup_info {
	uint8_t wakeup_state;
	uint8_t wakeup_master;
	uint16_t index;
};

struct comb_counter {
	struct comb_wakeup_info last_ipc_wakeup;
	struct comb_wakeup_info last_gpio_wakeup;
	count_t ipc_wakeup_counts[IPC_WAKEUP_CH_NUM];
	count_t gpio_wakeup_counts[GPIO_WAKEUP_NUM];
};

struct wakeup_source_details {
	count_t count;
	uint16_t src_type_index;
};

struct wakeup_info {
	enum wakeup_source_e last_wakeup_source;
	struct wakeup_source_details sources[WAKEUP_SRC_MAX];
};

struct wakeup_tracker {
	struct wakeup_info states[WAKEUP_STATES_MAX];
	struct wakeup_info masters[WAKEUP_MASTER_MAX];
	struct comb_counter comb;
};

#endif
