/*
 * Copyright (C) 2026 XiaoMi, Inc.
 */
#ifndef __AVS_COMMON_H__
#define __AVS_COMMON_H__

#ifndef offsetof
#define offsetof(TYPE, MEMBER)  ((void *) &(((TYPE *)0)->MEMBER))
#endif

#define AVS_HPM_VERSION		1
#define AVS_VOLT_VERSION	3

#define AVS_ADJ_FREQ_MARGIN_MV	5
#define AVS_SLT_MARGIN_MV	0
#define AVS_PAD_MARGIN_MV	0

#define AVS_NV_INDEX		43
#define AVS_NV_2_INDEX		56

#define AVS_UUID_SIZE		(4 * 2)

#define AVS_TEMP_AREA_NUM	3
#define AVS_TEMP_ZONE_MAX	AVS_TEMP_AREA_NUM

#define AVS_BIRTH_UNIX_TIME	1788192000
#define AVS_OLD_STAGE_NUM	4
#define AVS_OLD_STAGE_INTERVAL	(60 * 60 * 24 * 182)

#define AVS_CODE_NUM_PERI	2
#define AVS_CODE_NUM_DDR	3
#define AVS_CODE_NUM_LPIS	2
#define AVS_CODE_NUM_CPUB	5
#define AVS_CODE_NUM_CPUM	8
#define AVS_CODE_NUM_CPUL	8
#define AVS_CODE_NUM_DSU	5
#define AVS_CODE_NUM_GPU	8
#define AVS_CODE_NUM_GPU_TOP	8
#define AVS_CODE_NUM_NPU	4
#define AVS_CODE_NUM_VDEC	3
#define AVS_CODE_NUM_VEU	3
#define AVS_CODE_NUM_DPU	5
#define AVS_CODE_NUM_ISP	3
#define AVS_CODE_NUM_VENC	4

#define AVS_FREQ_NUM_PERI	5
#define AVS_FREQ_NUM_DDR	6
#define AVS_FREQ_NUM_LPIS	3
#define AVS_NORM_FREQ_NUM_CPUB	20
#define AVS_FREQ_NUM_CPUB	(AVS_NORM_FREQ_NUM_CPUB + 4)
#define AVS_NORM_FREQ_NUM_CPUM	22
#define AVS_FREQ_NUM_CPUM	(AVS_NORM_FREQ_NUM_CPUM + 4)
#define AVS_NORM_FREQ_NUM_CPUL	20
#define AVS_FREQ_NUM_CPUL	(AVS_NORM_FREQ_NUM_CPUL + 4)
#define AVS_NORM_FREQ_NUM_DSU	13
#define AVS_FREQ_NUM_DSU	(AVS_NORM_FREQ_NUM_DSU + 2)
#define AVS_NORM_FREQ_NUM_GPU	17
#define AVS_FREQ_NUM_GPU	(AVS_NORM_FREQ_NUM_GPU + 3)
#define AVS_FREQ_NUM_GPU_TOP	(AVS_NORM_FREQ_NUM_GPU + 3)
#define AVS_FREQ_NUM_NPU	6
#define AVS_FREQ_NUM_MEDIA	4
#define AVS_FREQ_NUM_VDEC	AVS_FREQ_NUM_MEDIA
#define AVS_FREQ_NUM_VEU	AVS_FREQ_NUM_MEDIA
#define AVS_FREQ_NUM_ISP	AVS_FREQ_NUM_MEDIA
#define AVS_FREQ_NUM_VENC	AVS_FREQ_NUM_MEDIA
#define AVS_FREQ_NUM_DPU	5
#define AVS_FREQ_NUM_CPUM_MEM	4
#define AVS_FREQ_NUM_CPUL_MEM	4
#define AVS_FREQ_NUM_GPU_MEM	2
#define AVS_FREQ_NUM_MEM	1
#define AVS_FREQ_NUM_MAX	24

#define HPM_ERROR_CODE_NUM	2

enum avs_subsys_id {
	AVS_SUBSYS_ID_PERI = 0,
	AVS_SUBSYS_ID_DDR,
	AVS_SUBSYS_ID_LPIS,
	AVS_SUBSYS_ID_CPUB,
	AVS_SUBSYS_ID_CPUM,
	AVS_SUBSYS_ID_CPUL,
	AVS_SUBSYS_ID_DSU,
	AVS_SUBSYS_ID_GPU_TOP,
	AVS_SUBSYS_ID_GPU,
	AVS_SUBSYS_ID_NPU,
	AVS_SUBSYS_ID_VDEC,
	AVS_SUBSYS_ID_VEU,
	AVS_SUBSYS_ID_DPU,
	AVS_SUBSYS_ID_ISP,
	AVS_SUBSYS_ID_VENC,
	AVS_SUBSYS_ID_CPUM_MEM,
	AVS_SUBSYS_ID_CPUL_MEM,
	AVS_SUBSYS_ID_GPU_MEM,
	AVS_SUBSYS_ID_MEM,

	AVS_SUBSYS_ID_PHONE,
	AVS_SUBSYS_ID_PAD,
	AVS_SUBSYS_ID_CAR,

	AVS_SUBSYS_ID_HEALTH,

	AVS_SUBSYS_ID_MAX
};

enum avs_mode {
	AVS_MODE_CLOSE = 0,
	AVS_MODE_UFS,
	AVS_MODE_HPM_TRIM,
};

enum avs_machine {
	AVS_MACHINE_PHONE = 0,
	AVS_MACHINE_PAD,
	AVS_MACHINE_CAR,
};

struct avs_nv_data {
	unsigned int crc32;
	unsigned int running_time;
	unsigned char uuid[AVS_UUID_SIZE];
	unsigned char hpm_version;
	unsigned char volt_version;
	unsigned char ddr_status;
	unsigned char reserved;

	unsigned short peri_codes[AVS_CODE_NUM_PERI];
	unsigned short ddr_codes[AVS_CODE_NUM_DDR];
	unsigned short cpub_codes[AVS_CODE_NUM_CPUB];
	unsigned short cpum_codes[AVS_CODE_NUM_CPUM];
	unsigned short cpul_codes[AVS_CODE_NUM_CPUL];
	unsigned short dsu_codes[AVS_CODE_NUM_DSU];
	unsigned short gpu_top_codes[AVS_CODE_NUM_GPU_TOP];
	unsigned short gpu_codes[AVS_CODE_NUM_GPU];
};

struct avs_nv_data_2 {
	unsigned int crc32;
	unsigned short lpis_codes[AVS_CODE_NUM_LPIS];
	unsigned short npu_codes[AVS_CODE_NUM_NPU];
	unsigned short vdec_codes[AVS_CODE_NUM_VDEC];
	unsigned short veu_codes[AVS_CODE_NUM_VEU];
	unsigned short dpu_codes[AVS_CODE_NUM_DPU];
	unsigned short isp_codes[AVS_CODE_NUM_ISP];
	unsigned short venc_codes[AVS_CODE_NUM_VENC];
};

struct avs_nv_health_ctrl {
	unsigned char exception_flag;
	unsigned char runtime_exception_count;
};

struct hpm_error_data {
	unsigned char is_valid;
	unsigned char subsys_id;
	unsigned char hpm_index;
	unsigned char ro_index;
	unsigned short codes[HPM_ERROR_CODE_NUM];
};

struct avs_ddr_data {
	unsigned char mode;
	unsigned char machine_type;
	unsigned char is_bad;
	unsigned char reserved_0;
	unsigned int subsys_switch;

	struct avs_nv_data nv_data;
	struct avs_nv_data_2 nv_data_2;

	unsigned short peri_volts[AVS_FREQ_NUM_PERI][AVS_TEMP_AREA_NUM];
	unsigned short ddr_volts[AVS_FREQ_NUM_DDR];
	unsigned short lpis_volts[AVS_FREQ_NUM_LPIS][AVS_TEMP_AREA_NUM];
	unsigned short cpub_volts[AVS_FREQ_NUM_CPUB][AVS_TEMP_AREA_NUM];
	unsigned short cpum_volts[AVS_FREQ_NUM_CPUM][AVS_TEMP_AREA_NUM];
	unsigned short cpul_volts[AVS_FREQ_NUM_CPUL][AVS_TEMP_AREA_NUM];
	unsigned short dsu_volts[AVS_FREQ_NUM_DSU][AVS_TEMP_AREA_NUM];
	unsigned short gpu_top_volts[AVS_FREQ_NUM_GPU_TOP][AVS_TEMP_AREA_NUM];
	unsigned short gpu_volts[AVS_FREQ_NUM_GPU][AVS_TEMP_AREA_NUM];
	unsigned short npu_volts[AVS_FREQ_NUM_NPU][AVS_TEMP_AREA_NUM];
	unsigned short vdec_volts[AVS_FREQ_NUM_VDEC][AVS_TEMP_AREA_NUM];
	unsigned short veu_volts[AVS_FREQ_NUM_VEU][AVS_TEMP_AREA_NUM];
	unsigned short dpu_volts[AVS_FREQ_NUM_DPU][AVS_TEMP_AREA_NUM];
	unsigned short isp_volts[AVS_FREQ_NUM_ISP][AVS_TEMP_AREA_NUM];
	unsigned short venc_volts[AVS_FREQ_NUM_VENC][AVS_TEMP_AREA_NUM];
	unsigned short cpum_mem_volts[AVS_FREQ_NUM_CPUM_MEM][AVS_TEMP_AREA_NUM];
	unsigned short cpul_mem_volts[AVS_FREQ_NUM_CPUL_MEM][AVS_TEMP_AREA_NUM];
	unsigned short gpu_mem_volts[AVS_FREQ_NUM_GPU_MEM][AVS_TEMP_AREA_NUM];
	unsigned short mem_volts[AVS_FREQ_NUM_MEM][AVS_TEMP_AREA_NUM];

	short lpis_bias[AVS_FREQ_NUM_LPIS];
	short npu_bias[AVS_FREQ_NUM_NPU];
	short vdec_bias[AVS_FREQ_NUM_MEDIA];
	short veu_bias[AVS_FREQ_NUM_MEDIA];
	short isp_bias[AVS_FREQ_NUM_MEDIA];
	short venc_bias[AVS_FREQ_NUM_MEDIA];
	short dpu_bias[AVS_FREQ_NUM_DPU];

	unsigned short peri_max_volt[AVS_FREQ_NUM_PERI];
	char peri_old_margin[AVS_FREQ_NUM_PERI][AVS_OLD_STAGE_NUM];
	unsigned short cpub_max_volt[AVS_FREQ_NUM_CPUB];
	char cpub_old_margin[AVS_FREQ_NUM_CPUB][AVS_OLD_STAGE_NUM];
	unsigned short cpum_max_volt[AVS_FREQ_NUM_CPUM];
	char cpum_old_margin[AVS_FREQ_NUM_CPUM][AVS_OLD_STAGE_NUM];
	unsigned short cpul_max_volt[AVS_FREQ_NUM_CPUL];
	char cpul_old_margin[AVS_FREQ_NUM_CPUL][AVS_OLD_STAGE_NUM];
	unsigned short dsu_max_volt[AVS_FREQ_NUM_DSU];
	char dsu_old_margin[AVS_FREQ_NUM_DSU][AVS_OLD_STAGE_NUM];
	unsigned short gpu_top_max_volt[AVS_FREQ_NUM_GPU_TOP];
	char gpu_top_old_margin[AVS_FREQ_NUM_GPU_TOP][AVS_OLD_STAGE_NUM];
	unsigned short gpu_max_volt[AVS_FREQ_NUM_GPU];
	char gpu_old_margin[AVS_FREQ_NUM_GPU][AVS_OLD_STAGE_NUM];
	unsigned short cpum_mem_max_volt[AVS_FREQ_NUM_CPUM_MEM];
	char cpum_mem_old_margin[AVS_FREQ_NUM_CPUM_MEM][AVS_OLD_STAGE_NUM];
	unsigned short cpul_mem_max_volt[AVS_FREQ_NUM_CPUL_MEM];
	char cpul_mem_old_margin[AVS_FREQ_NUM_CPUL_MEM][AVS_OLD_STAGE_NUM];
	unsigned short gpu_mem_max_volt[AVS_FREQ_NUM_GPU_MEM];
	char gpu_mem_old_margin[AVS_FREQ_NUM_GPU_MEM][AVS_OLD_STAGE_NUM];
	unsigned short mem_max_volt[AVS_FREQ_NUM_MEM];
	char mem_old_margin[AVS_FREQ_NUM_MEM][AVS_OLD_STAGE_NUM];

	unsigned char is_code_valid[AVS_SUBSYS_ID_MAX];
	unsigned char is_volt_valid[AVS_SUBSYS_ID_MAX];
	unsigned char hpm_test_xctrl_cpu_done;
	unsigned char is_lpctrl_done;
	unsigned char is_uefi_done;
	unsigned char should_write_nv;
	unsigned char old_stage;
	unsigned char should_lpctrl_update_volt;
	unsigned char should_xctrlcpu_update_volt;

	struct hpm_error_data hpm_error_data;
	unsigned int hpm_test_fail_flag;

	unsigned char npu_health_data[3];
	unsigned char is_lv_boost_valid;
	unsigned char health_flag;
};

#endif
