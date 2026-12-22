/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */
#ifndef __LPDC_ITEM_H__
#define __LPDC_ITEM_H__

#define LPDC_GPU_GROUP_DATA 0x1
#define LPDC_NPU_GROUP_DATA 0xf
#define LPDC_CPU_GROUP_DATA 0x2607bf
#define LPDC_XCPU_GROUP_DATA 0x7
#define LPDC_PMD_GROUP_DATA 0x3
#define LPDC_BCL_GROUP_DATA 0xF
#define LPDC_LPCTRL_GROUP_DATA 0xb
#define LPDC_MEDIA_GROUP_DATA 0xF
#define LPDC_LPIS_GROUP_DATA 0x1

#define LPDC_SR_GROUP_DATA 0x7
#define LPDC_TMD_GROUP_DATA 0x3ff
#define LPDC_DFX_GROUP_DATA 0x0
#define LPDC_AVS_GROUP_DATA 0x7F7FFF

#define LPDC_GPUFREQ_STAT 0
#define LPDC_APSR_STAT 1
#define LPDC_THERMAL_STAT 1
#define LPDC_DOZE_STAT 1
#define LPDC_COMMONBUSAUTOFS_STAT 1
#define LPDC_ALLAUTOFS_STAT 1
#define LPDC_DVS_STAT 0

const char *kernel_cpu_group[] =
{
	"cpufreq",
	"cpuidle",
	"cpudvfs0",
	"cpudvfs1",
	"cpudvfs2",
	"cpudvfs3",
	"cpudvfs4",
	"cpuvdcs0",
	"cpuvdcs1",
	"cpuvdcs2",
	"cpuvdcs3",
	"cpuvdcs4",
	"didt",
	"didt_pcd",
	"didt_pcd_inter",
	"didt_pcd_ts_pwr",
	"didt_pcd_ts_gear",
	"cpumaftc",
	"cpubaftc",
	"didt_pcd_vdcs",
	"idle_wa",
	"cpupcd",
};

const char *kernel_pmd_group[] =
{
	"peridvfs",
	"mediadvfs",
};

const char *kernel_bcl_group[] =
{
	"bclsw",
	"bclhw",
	"bclvbd",
	"bclch",
	"bclchvbat",
	"bclsocpcd",
	"bclpcd",
	"bwpd",
};

const char *lpcore_lpctrl_group[] =
{
	"lpctrlautogt",
	"lpctrlautofs",
	"lpctrlreset",
	"lpthminfo",
};

const char *lpcore_media_group[] =
{
	"media1_autofs",
	"media2_autofs",
	"peridvfs",
	"mediadvfs",
};

const char *lpcore_lpis_group[] =
{
	"lpis_dvfs",
};

const char *lpcore_sr_group[] =
{
	"suspend",
	"suspend_ulp",
	"fastwakeup",
	"srpower_dfx",
	"lmswdt",
	"dozirq",
};

const char *shub_sh_group[] =
{
	"shub",
	"shubcoregate",
	"shubbusautodiv",
	"shubwdt",
};

const char *xctrlcpu_group[] =
{
	"xcpuautofs",
	"xcpuautogt",
	"xcpuiplp",
};

const char *xctrlcpu_gpu_group[] =
{
	"gpudvfs",
	"gpuvdcs",
	"gpuavs",
	"gpupcd",
};

const char *lpcore_npu_group[] =
{
	"npuautofs",
	"npuautogt",
	"npuvdcs",
	"npupcd",
};

const char *xloader_ddr_group[] =
{
	"ddr_dvfs",
	"ddrpd_en",
	"ddrsref_en",
	"ddrderate_en",
	"ddr_sr",
	"ddr_clkgt",
	"ddrtmon_rst",
	"ddrquickboot",
	"ddrlt_boot",
	"ddrlp_fea",
	"ddreff_mode",
	"ddr_pt_init",
	"ddr_pt_midle",
	"ddr_vol_chk",
	"ddr_dvfs_in_bp",
	"ddrreg_lock"
};

const char *xloader_tmd_group[] =
{
	"hwreset",
	"cpubmon",
	"cpummon",
	"cmemon",
	"gpumon",
	"npumon",
	"sysmon",
	"hotmon",
	"coldmon",
	"norboot",
	"iddqbp"
};

const char *xloader_dfx_group[] =
{
	"scdump",
};

const char *xloader_avs_group[] =
{
	"periavs",
	"ddravs",
	"lpisavs",
	"cpubavs",
	"cpumavs",
	"cpulavs",
	"dsuavs",
	"gputopavs",
	"gpuavs",
	"npuavs",
	"vdecavs",
	"veuavs",
	"dpuavs",
	"ispavs",
	"vencavs",
	"cpummemavs",
	"cpulmemavs",
	"gpumemavs",
	"memavs",
	"phoneavs",
	"padavs",
	"caravs",
	"healthavs",
};
#endif
