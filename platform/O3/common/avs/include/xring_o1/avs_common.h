/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */
#ifndef __AVS_COMMON_H__
#define __AVS_COMMON_H__

#ifndef offsetof
#define offsetof(TYPE, MEMBER)	(&((TYPE *)0)->MEMBER)
#endif

#define AVS_HPM_VERSION		2
#define AVS_VOLT_VERSION	1

#define HPM_CODES_NUM		6
#define HPM_CODE_START		2
#define HPM_DIFF_THRESHOLD	500

#define AVS_SLT_MARGIN_MV	0
#define AVS_PAD_MARGIN_MV	20

#define AVS_NV_INDEX		43

#define AVS_UUID_SIZE		(4 * 2)

#define AVS_TEMP_AREA_NUM	4
#define AVS_TEMP_ZONE_MAX	AVS_TEMP_AREA_NUM

#define AVS_BIRTH_UNIX_TIME	1735660800
#define AVS_OLD_STAGE_NUM	4
#define AVS_OLD_STAGE_INTERVAL	(60 * 60 * 24 * 182)

#define AVS_CODE_NUM_PERI	4
#define AVS_CODE_NUM_DDR	4
#define AVS_CODE_NUM_LPIS	2
#define AVS_CODE_NUM_CPUB	5
#define AVS_CODE_NUM_CPUM	4
#define AVS_CODE_NUM_CPUM_LP	2
#define AVS_CODE_NUM_CPUL	2
#define AVS_CODE_NUM_DSU	3
#define AVS_CODE_NUM_GPU	3
#define AVS_CODE_NUM_NPU	3
#define AVS_CODE_NUM_VDEC	2
#define AVS_CODE_NUM_DPU	2
#define AVS_CODE_NUM_ISP	2
#define AVS_CODE_NUM_VENC	1
#define AVS_CODE_NUM_MAX	5

#define AVS_FREQ_NUM_PERI	4
#define AVS_FREQ_NUM_DDR	6
#define AVS_FREQ_NUM_LPIS	2
#define AVS_FREQ_NUM_CPUB	14
#define AVS_FREQ_NUM_CPUM	19
#define AVS_FREQ_NUM_CPUM_LP	10
#define AVS_FREQ_NUM_CPUL	10
#define AVS_FREQ_NUM_DSU	10
#define AVS_FREQ_NUM_GPU	12
#define AVS_FREQ_NUM_NPU	4
#define AVS_FREQ_NUM_MEDIA	3
#define AVS_FREQ_NUM_VDEC	3
#define AVS_FREQ_NUM_DPU	3
#define AVS_FREQ_NUM_ISP	3
#define AVS_FREQ_NUM_VENC	3
#define AVS_FREQ_NUM_MAX	20

#define HPM_ERROR_CODE_NUM	2

enum avs_subsys_id {
	AVS_SUBSYS_ID_PERI = 0,
	AVS_SUBSYS_ID_DDR,
	AVS_SUBSYS_ID_LPIS,
	AVS_SUBSYS_ID_CPUB,
	AVS_SUBSYS_ID_CPUM,
	AVS_SUBSYS_ID_CPUM_LP,
	AVS_SUBSYS_ID_CPUL,
	AVS_SUBSYS_ID_DSU,
	AVS_SUBSYS_ID_GPU,
	AVS_SUBSYS_ID_NPU,
	AVS_SUBSYS_ID_VDEC,
	AVS_SUBSYS_ID_DPU,
	AVS_SUBSYS_ID_ISP,
	AVS_SUBSYS_ID_VENC,
	AVS_SUBSYS_ID_MAX
};

enum avs_mode {
	AVS_MODE_CLOSE = 0,
	AVS_MODE_UFS,
	AVS_MODE_HPM_TRIM,
};

enum avs_machine {
	AVS_MACHINE_UDP = 0,
	AVS_MACHINE_PHONE,
	AVS_MACHINE_PAD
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
	unsigned short lpis_codes[AVS_CODE_NUM_LPIS];
	unsigned short cpub_codes[AVS_CODE_NUM_CPUB];
	unsigned short cpum_codes[AVS_CODE_NUM_CPUM];
	unsigned short cpum_lp_codes[AVS_CODE_NUM_CPUM_LP];
	unsigned short cpul_codes[AVS_CODE_NUM_CPUL];
	unsigned short dsu_codes[AVS_CODE_NUM_DSU];
	unsigned short gpu_codes[AVS_CODE_NUM_GPU];
	unsigned short npu_codes[AVS_CODE_NUM_NPU];
	unsigned short vdec_codes[AVS_CODE_NUM_VDEC];
	unsigned short dpu_codes[AVS_CODE_NUM_DPU];
	unsigned short isp_codes[AVS_CODE_NUM_ISP];
	unsigned short venc_codes[AVS_CODE_NUM_VENC];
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
	unsigned char is_code_valid[AVS_SUBSYS_ID_MAX];

	unsigned short peri_volts[AVS_FREQ_NUM_PERI];
	unsigned short ddr_volts[AVS_FREQ_NUM_DDR];
	unsigned short lpis_volts[AVS_FREQ_NUM_LPIS][AVS_TEMP_AREA_NUM];
	unsigned short cpub_volts[AVS_FREQ_NUM_CPUB][AVS_TEMP_AREA_NUM];
	unsigned short cpum_volts[AVS_FREQ_NUM_CPUM][AVS_TEMP_AREA_NUM];
	unsigned short cpum_lp_volts[AVS_FREQ_NUM_CPUM_LP][AVS_TEMP_AREA_NUM];
	unsigned short cpul_volts[AVS_FREQ_NUM_CPUL][AVS_TEMP_AREA_NUM];
	unsigned short dsu_volts[AVS_FREQ_NUM_DSU][AVS_TEMP_AREA_NUM];
	unsigned short gpu_volts[AVS_FREQ_NUM_GPU][AVS_TEMP_AREA_NUM];
	unsigned short npu_volts[AVS_FREQ_NUM_NPU][AVS_TEMP_AREA_NUM];
	unsigned short vdec_volts[AVS_FREQ_NUM_VDEC];
	unsigned short dpu_volts[AVS_FREQ_NUM_DPU];
	unsigned short isp_volts[AVS_FREQ_NUM_ISP];
	unsigned short venc_volts[AVS_FREQ_NUM_VENC];

	short media_bias[4][AVS_FREQ_NUM_MEDIA];

	unsigned char is_volt_valid[AVS_SUBSYS_ID_MAX];
	unsigned char is_uefi_done;
	unsigned char should_write_nv;

	struct hpm_error_data hpm_error_data;

	unsigned char old_stage;
	unsigned short lpis_max_volt[AVS_FREQ_NUM_LPIS];
	char lpis_old_margin[AVS_FREQ_NUM_LPIS][AVS_OLD_STAGE_NUM];
	unsigned short cpub_max_volt[AVS_FREQ_NUM_CPUB];
	char cpub_old_margin[AVS_FREQ_NUM_CPUB][AVS_OLD_STAGE_NUM];
	unsigned short cpum_max_volt[AVS_FREQ_NUM_CPUM];
	char cpum_old_margin[AVS_FREQ_NUM_CPUM][AVS_OLD_STAGE_NUM];
	unsigned short cpum_lp_max_volt[AVS_FREQ_NUM_CPUM_LP];
	char cpum_lp_old_margin[AVS_FREQ_NUM_CPUM_LP][AVS_OLD_STAGE_NUM];
	unsigned short cpul_max_volt[AVS_FREQ_NUM_CPUL];
	char cpul_old_margin[AVS_FREQ_NUM_CPUL][AVS_OLD_STAGE_NUM];
	unsigned short dsu_max_volt[AVS_FREQ_NUM_DSU];
	char dsu_old_margin[AVS_FREQ_NUM_DSU][AVS_OLD_STAGE_NUM];
	unsigned short gpu_max_volt[AVS_FREQ_NUM_GPU];
	char gpu_old_margin[AVS_FREQ_NUM_GPU][AVS_OLD_STAGE_NUM];
	unsigned short npu_max_volt[AVS_FREQ_NUM_NPU];
	char npu_old_margin[AVS_FREQ_NUM_NPU][AVS_OLD_STAGE_NUM];

	unsigned int hpm_test_fail_flag;
	unsigned char hpm_test_xctrl_cpu_done;
};

#endif
