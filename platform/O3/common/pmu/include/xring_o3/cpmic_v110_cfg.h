/*
 * Copyright (C) 2023-2026 XiaoMi, Inc.
 */
#ifndef __CPMIC_V110_CFG_H__
#define __CPMIC_V110_CFG_H__

#include <cbuck/cbuck_intf_proc.h>
#include <cbuck/cbuck_sys_ctrl.h>
#include <cbuck/cbuck_otp_ctrl.h>
#include <cbuck/cbuck_vr_ctrl.h>

#define CPMIC_V110_BUCK_NUM 6U

enum {
	PMU_INIT_WRITE,
	PMU_INIT_DELAY_100US,
	PMU_INIT_WAIT,
};
struct cpmic_init_cfg {
	uint8_t cmd_type;
	uint16_t arg0;
	uint8_t arg1;
};

struct cpmic_buck_cfg {
	uint8_t is_main:1;
	uint8_t poweroff_mode:3;
	uint8_t reserved:4;
};

struct cpmic_cfg {
	uint8_t sid;
	uint32_t init_length;
	struct cpmic_init_cfg *cfg;
	struct cpmic_buck_cfg buck_cfg[CPMIC_V110_BUCK_NUM];
};

#ifndef ARRAY_SIZE
#define ARRAY_SIZE(x) (sizeof(x)/sizeof((x)[0]))
#endif

#define PMU_CFG_WRITE(addr, val)			\
	{						\
		.cmd_type = PMU_INIT_WRITE,	\
		.arg0 = addr,				\
		.arg1 = val,				\
	}
#define PMU_CFG_DELAY(time_100us) \
	{.cmd_type = PMU_INIT_DELAY_100US, .arg0 = time_100us, .arg1 = 0, .arg2 = 0, .arg3 = 0}
#ifndef XR_VERSION_CDC
#include "./cpmic_init_cfgs/smartbuck_v110_phone1_0x5_init_cfg.h"
#include "./cpmic_init_cfgs/smartbuck_v110_phone2_0xa_init_cfg.h"
#include "./cpmic_init_cfgs/smartbuck_v110_phone3_0x6_init_cfg.h"
#include "./cpmic_init_cfgs/smartbuck_v110_phone4_0x9_init_cfg.h"
#include "./cpmic_init_cfgs/smartbuck_v110_phone5_0xe_init_cfg.h"
#include "./cpmic_init_cfgs/smartbuck_v110_pad1_0x5_init_cfg.h"
#include "./cpmic_init_cfgs/smartbuck_v110_pad2_0x6_init_cfg.h"
#include "./cpmic_init_cfgs/smartbuck_v110_pad3_0x7_init_cfg.h"
#include "./cpmic_init_cfgs/smartbuck_v110_pad4_0x9_init_cfg.h"
#include "./cpmic_init_cfgs/smartbuck_v110_pad5_0xd_init_cfg.h"
#else
#include "./cpmic_init_cfgs/smartbuck_v110_cdc1_0x1_init_cfg.h"
#include "./cpmic_init_cfgs/smartbuck_v110_cdc2_0x2_init_cfg.h"
#include "./cpmic_init_cfgs/smartbuck_v110_cdc3_0x3_init_cfg.h"
#include "./cpmic_init_cfgs/smartbuck_v110_cdc4_0xd_init_cfg.h"
#include "./cpmic_init_cfgs/smartbuck_v110_cdc5_0xc_init_cfg.h"
#include "./cpmic_init_cfgs/smartbuck_v110_cdc6_0x5_init_cfg.h"
#endif

enum cpmic_v110_phase {
	PHASE_SLAVE = 0,
	PHASE_MASTER = 1
};

enum cpmic_v110_poweroff_mode {
	PWR_MODE_FAST = 0,
	PWR_MODE_ACTIVE,
	PWR_MODE_SLOW
};

enum cpmic_type {
	TYPE_V110 = 0x10,
	TYPE_V111 = 0x11,
	TYPE_V120 = 0x20,
	TYPE_V121 = 0x21
};

#define DEF_CPMIC_V110(type, index, slaveid,				\
	b1_m, b1_pd, b2_m, b2_pd, b3_m, b3_pd,				\
	b4_m, b4_pd, b5_m, b5_pd, b6_m, b6_pd)				\
struct cpmic_cfg cpmic_cfg_##type##index = {				\
	.sid = slaveid,							\
	.init_length =							\
		ARRAY_SIZE(cpmic_##type##index##_##slaveid##_init_cfg),	\
	.cfg = cpmic_##type##index##_##slaveid##_init_cfg,		\
	.buck_cfg = {							\
		[0] = {							\
			.is_main = b1_m,				\
			.poweroff_mode = b1_pd				\
		},							\
		[1] = {							\
			.is_main = b2_m,				\
			.poweroff_mode = b2_pd				\
		},							\
		[2] = {							\
			.is_main = b3_m,				\
			.poweroff_mode = b3_pd				\
		},							\
		[3] = {							\
			.is_main = b4_m,				\
			.poweroff_mode = b4_pd				\
		},							\
		[4] = {							\
			.is_main = b5_m,				\
			.poweroff_mode = b5_pd				\
		},							\
		[5] = {							\
			.is_main = b6_m,				\
			.poweroff_mode = b6_pd				\
		},							\
	}								\
}

#ifndef XR_VERSION_CDC
DEF_CPMIC_V110(phone, 1, 0x5,
	PHASE_MASTER,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_MASTER,	PWR_MODE_FAST
);
DEF_CPMIC_V110(phone, 2, 0xa,
	PHASE_MASTER,	PWR_MODE_SLOW,
	PHASE_MASTER,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW
);
DEF_CPMIC_V110(phone, 3, 0x6,
	PHASE_MASTER,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_MASTER,	PWR_MODE_FAST
);
DEF_CPMIC_V110(phone, 4, 0x9,
	PHASE_MASTER,	PWR_MODE_ACTIVE,
	PHASE_MASTER,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_ACTIVE
);
DEF_CPMIC_V110(phone, 5, 0xe,
	PHASE_MASTER,	PWR_MODE_SLOW,
	PHASE_MASTER,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_MASTER,	PWR_MODE_ACTIVE,
	PHASE_SLAVE,	PWR_MODE_ACTIVE,
	PHASE_MASTER,	PWR_MODE_SLOW
);

DEF_CPMIC_V110(pad, 1, 0x5,
	PHASE_MASTER,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_MASTER,	PWR_MODE_FAST
);
DEF_CPMIC_V110(pad, 2, 0x6,
	PHASE_MASTER,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW
);
DEF_CPMIC_V110(pad, 3, 0x7,
	PHASE_MASTER,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_MASTER,	PWR_MODE_FAST
);
DEF_CPMIC_V110(pad, 4, 0x9,
	PHASE_MASTER,	PWR_MODE_ACTIVE,
	PHASE_MASTER,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_ACTIVE
);
DEF_CPMIC_V110(pad, 5, 0xd,
	PHASE_MASTER,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_MASTER,	PWR_MODE_ACTIVE,
	PHASE_SLAVE,	PWR_MODE_ACTIVE,
	PHASE_MASTER,	PWR_MODE_SLOW
);
#else
DEF_CPMIC_V110(cdc, 1, 0x1,
	PHASE_MASTER,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW
);
DEF_CPMIC_V110(cdc, 2, 0x2,
	PHASE_MASTER,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW
);
DEF_CPMIC_V110(cdc, 3, 0x3,
	PHASE_MASTER,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST
);
DEF_CPMIC_V110(cdc, 4, 0xd,
	PHASE_MASTER,	PWR_MODE_ACTIVE,
	PHASE_MASTER,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_MASTER,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_ACTIVE
);
DEF_CPMIC_V110(cdc, 5, 0xc,
	PHASE_MASTER,	PWR_MODE_ACTIVE,
	PHASE_SLAVE,	PWR_MODE_ACTIVE,
	PHASE_SLAVE,	PWR_MODE_ACTIVE,
	PHASE_MASTER,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW,
	PHASE_SLAVE,	PWR_MODE_SLOW
);
DEF_CPMIC_V110(cdc, 6, 0x5,
	PHASE_MASTER,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_SLAVE,	PWR_MODE_FAST,
	PHASE_MASTER,	PWR_MODE_SLOW
);
#endif

struct cpmic_list {
	uint8_t cpmic_cnt;
	struct cpmic_cfg *cpmic_ddr_ptr;
	struct cpmic_cfg *cpmic_cfg[10];
};
#ifndef XR_VERSION_CDC
struct cpmic_list cpmic_list_phone = {
	.cpmic_cnt = 5,
	.cpmic_ddr_ptr = &cpmic_cfg_phone4,
	.cpmic_cfg = {
		&cpmic_cfg_phone1,
		&cpmic_cfg_phone2,
		&cpmic_cfg_phone3,
		&cpmic_cfg_phone4,
		&cpmic_cfg_phone5,
	},
};

struct cpmic_list cpmic_list_pad = {
	.cpmic_cnt = 5,
	.cpmic_ddr_ptr = &cpmic_cfg_pad4,
	.cpmic_cfg = {
		&cpmic_cfg_pad1,
		&cpmic_cfg_pad2,
		&cpmic_cfg_pad3,
		&cpmic_cfg_pad4,
		&cpmic_cfg_pad5,
	},
};
#else
struct cpmic_list cpmic_list_cdc = {
	.cpmic_cnt = 6,
	.cpmic_ddr_ptr = &cpmic_cfg_cdc4,
	.cpmic_cfg = {
		&cpmic_cfg_cdc1,
		&cpmic_cfg_cdc2,
		&cpmic_cfg_cdc3,
		&cpmic_cfg_cdc4,
		&cpmic_cfg_cdc5,
		&cpmic_cfg_cdc6,
	},
};
#endif

static int cpmic_platform_read(const struct cpmic_cfg *cfg,
			       uint16_t addr,
			       uint8_t *data)
{
	return spmi_platform_read(cfg->sid, addr, data);
}

static int cpmic_platform_write(const struct cpmic_cfg *cfg,
				uint16_t addr,
				uint8_t data)
{
	return spmi_platform_write(cfg->sid, addr, data);
}

static int cpmic_platform_mask_write(const struct cpmic_cfg *cfg,
				     uint16_t addr,
				     uint8_t data,
				     uint8_t bit_high,
				     uint8_t bit_low)
{
	int ret;
	uint8_t val = 0;
	uint8_t bit_width = bit_high - bit_low + 1;
	uint8_t field_mask;

	if (bit_low > bit_high || bit_high >= 8)
		return -EINVAL;

	ret = cpmic_platform_read(cfg, addr, &val);
	if (ret)
		return ret;

	field_mask = (uint8_t)(((1U << bit_width) - 1) << bit_low);
	val &= ~field_mask;
	data &= (1U << bit_width) - 1;
	val |= (data << bit_low);

	return cpmic_platform_write(cfg, addr, val);
}

static int cpmic_init_cmd(struct cpmic_cfg *cfg)
{
	uint32_t i;
	int ret;

	for (i = 0; i < cfg->init_length; i++) {
		switch (cfg->cfg[i].cmd_type) {
		case PMU_INIT_WRITE:
			ret = cpmic_platform_write(cfg,
				cfg->cfg[i].arg0,
				cfg->cfg[i].arg1);
			if (ret) {
				pmu_err("s 0x%x %d\n", cfg->sid, ret);
				return ret;
			}
			break;
		case PMU_INIT_DELAY_100US:
			udelay(100U * cfg->cfg[i].arg0);
			break;
		case PMU_INIT_WAIT:
			pmu_err("icmd type %d\n", cfg->cfg[i].cmd_type);
			return -EINVAL;
		default:
			pmu_err("cmd type %d\n", cfg->cfg[i].cmd_type);
			return -EINVAL;
		}
	}

	return 0;
}

static int cpmic_ddr_ptr_init(const struct cpmic_cfg *cfg)
{
	int ret;

	ret = cpmic_platform_mask_write(cfg, CBUCK_INTF_PROC_INTF_IO_CFG3, 0x1, 4, 2);
	if (ret) {
		pmu_err("ptr io func fail %d\n", ret);
		return ret;
	}

	return ret;
}

static int cpmic_peri_abn_disable(uint32_t type)
{
	struct cpmic_cfg peri_cfg;
	uint8_t peri_abn_shift;

	switch (type) {
#ifndef XR_VERSION_CDC
	case CPMIC_TYPE_PHONE:
		peri_cfg.sid = 0xe;
		peri_abn_shift = CBUCK_SYS_CTRL_CPMIC_INT1LVL_5_INT_MASK_VR_BUCK4_ABN_INT_MASK_SHIFT;
		break;
	case CPMIC_TYPE_PAD:
		peri_cfg.sid = 0xd;
		peri_abn_shift = CBUCK_SYS_CTRL_CPMIC_INT1LVL_5_INT_MASK_VR_BUCK4_ABN_INT_MASK_SHIFT;
		break;
#else
	case CPMIC_TYPE_CAR:
		peri_cfg.sid = 0xc;
		peri_abn_shift = CBUCK_SYS_CTRL_CPMIC_INT1LVL_5_INT_MASK_VR_BUCK1_ABN_INT_MASK_SHIFT;
		break;
#endif
	default:
		return -EINVAL;
	}

	return cpmic_platform_mask_write(&peri_cfg,
		CBUCK_SYS_CTRL_CPMIC_INT1LVL_5_INT_MASK,
		1U,
		peri_abn_shift, peri_abn_shift);
}

#define CPMIC_PWR_CTRL(x)	\
	(CBUCK_VR_CTRL_SW_BUCK1_PWR_CTRL +	\
	(CBUCK_VR_CTRL_SW_BUCK2_PWR_CTRL - CBUCK_VR_CTRL_SW_BUCK1_PWR_CTRL) * (x))
#define CPMIC_PD_EN_RG(x)	\
	(CBUCK_INTF_PROC_B1_PD_EN_RG +		\
	(CBUCK_INTF_PROC_B2_PD_EN_RG - CBUCK_INTF_PROC_B1_PD_EN_RG) * (x))

static int cpmic_v110_specific_init(struct cpmic_cfg *cfg)
{
	int ret;
	uint8_t i;

	pmu_info("sid 0x%x Corebuck V110\n", cfg->sid);
	for (i = 0; i < CPMIC_V110_BUCK_NUM; ++i) {
		if (cfg->buck_cfg[i].is_main) {
			ret = cpmic_platform_write(cfg, CPMIC_PWR_CTRL(i), 1);
			if (ret)
				return ret;
		} else {
			ret = cpmic_platform_write(cfg, CPMIC_PWR_CTRL(i), 0);
			if (ret)
				return ret;
		}
	}

	return ret;
}

static int cpmic_v120_specific_init(struct cpmic_cfg *cfg)
{
	int ret;
	uint8_t i;

	pmu_info("sid 0x%x Corebuck V120\n", cfg->sid);
	for (i = 0; i < CPMIC_V110_BUCK_NUM; ++i) {
		switch (cfg->buck_cfg[i].poweroff_mode) {
		case PWR_MODE_FAST:
			if (cfg->buck_cfg[i].is_main)
				ret = cpmic_platform_write(cfg, CPMIC_PWR_CTRL(i), 1);
			else
				ret = cpmic_platform_write(cfg, CPMIC_PWR_CTRL(i), 0);
			if (ret)
				return ret;

			ret = cpmic_platform_write(cfg, CPMIC_PD_EN_RG(i), 1);
			if (ret)
				return ret;
			pmu_info("buck %u fast poweroff, is_main %u\n", i, cfg->buck_cfg[i].is_main);

			break;
		case PWR_MODE_ACTIVE:
			ret = cpmic_platform_write(cfg, CPMIC_PWR_CTRL(i), 0);
			if (ret)
				return ret;

			ret = cpmic_platform_write(cfg, CPMIC_PD_EN_RG(i), 1);
			if (ret)
				return ret;

			pmu_info("buck %u active poweroff, is_main %u\n", i, cfg->buck_cfg[i].is_main);

			break;

		case PWR_MODE_SLOW:
			ret = cpmic_platform_write(cfg, CPMIC_PWR_CTRL(i), 0);
			if (ret)
				return ret;

			ret = cpmic_platform_write(cfg, CPMIC_PD_EN_RG(i), 0);
			if (ret)
				return ret;

			pmu_info("buck %u slow poweroff, is_main %u\n", i, cfg->buck_cfg[i].is_main);

			break;
		}
	}

	return 0;
}

static int cpmic_type_specific_init(struct cpmic_cfg *cfg)
{
	uint8_t type = 0;
	int ret = 0;

	ret = cpmic_platform_read(cfg, CBUCK_INTF_PROC_GROUP_SYS_RG0, &type);
	if (ret)
		goto error;

	switch (type) {
	case TYPE_V110:
	case TYPE_V111:
		ret = cpmic_v110_specific_init(cfg);
		if (ret)
			goto error;
		break;
	case TYPE_V120:
	case TYPE_V121:
		ret = cpmic_v120_specific_init(cfg);
		if (ret)
			goto error;
		break;
	default:
		ret = -EINVAL;
		goto error;
	}

	return 0;
error:
	pmu_err("version cfg failed, %d\n", ret);

	return ret;
}

static struct pmic_intr_config {
	uint16_t intr_base_addr;
	uint8_t intr_mask;
} pmic_intr_cfgs[] = {
	{CBUCK_SYS_CTRL_CPMIC_INT1LVL_1_INT_RAW,
	CBUCK_SYS_CTRL_CPMIC_INT1LVL_1_INT_MASK_SCTRL_B1_OCP_ALM_INT_MASK_MASK |
	CBUCK_SYS_CTRL_CPMIC_INT1LVL_1_INT_MASK_SCTRL_B2_OCP_ALM_INT_MASK_MASK |
	CBUCK_SYS_CTRL_CPMIC_INT1LVL_1_INT_MASK_SCTRL_B3_OCP_ALM_INT_MASK_MASK |
	CBUCK_SYS_CTRL_CPMIC_INT1LVL_1_INT_MASK_SCTRL_B4_OCP_ALM_INT_MASK_MASK |
	CBUCK_SYS_CTRL_CPMIC_INT1LVL_1_INT_MASK_SCTRL_B5_OCP_ALM_INT_MASK_MASK |
	CBUCK_SYS_CTRL_CPMIC_INT1LVL_1_INT_MASK_SCTRL_B6_OCP_ALM_INT_MASK_MASK},
	{CBUCK_SYS_CTRL_CPMIC_INT1LVL_2_INT_RAW, 0},
	{CBUCK_SYS_CTRL_CPMIC_INT1LVL_3_INT_RAW,
	CBUCK_SYS_CTRL_CPMIC_INT1LVL_3_INT_MASK_SCTRL_B1_OTP_ALM_INT_MASK_MASK |
	CBUCK_SYS_CTRL_CPMIC_INT1LVL_3_INT_MASK_SCTRL_B2_OTP_ALM_INT_MASK_MASK |
	CBUCK_SYS_CTRL_CPMIC_INT1LVL_3_INT_MASK_SCTRL_B3_OTP_ALM_INT_MASK_MASK |
	CBUCK_SYS_CTRL_CPMIC_INT1LVL_3_INT_MASK_SCTRL_B4_OTP_ALM_INT_MASK_MASK},
	{CBUCK_SYS_CTRL_CPMIC_INT1LVL_4_INT_RAW,
	CBUCK_SYS_CTRL_CPMIC_INT1LVL_4_INT_MASK_SCTRL_B5_OTP_ALM_INT_MASK_MASK |
	CBUCK_SYS_CTRL_CPMIC_INT1LVL_4_INT_MASK_SCTRL_B6_OTP_ALM_INT_MASK_MASK},
	{CBUCK_SYS_CTRL_CPMIC_INT1LVL_5_INT_RAW, 0},
	{CBUCK_SYS_CTRL_CPMIC_INT1LVL_6_INT_RAW,
	CBUCK_SYS_CTRL_CPMIC_INT1LVL_6_INT_MASK_INNERBUS_AD_ERR_INT_MASK_MASK},
	{CBUCK_SYS_CTRL_CPMIC_INT1LVL_7_INT_RAW,
	CBUCK_SYS_CTRL_CPMIC_INT1LVL_7_INT_MASK_SPMI_GSID_CMD_ERR_96US_INT_MASK_MASK},
};

static int cpmic_irq_init(struct cpmic_cfg *cfg)
{
	int ret;
	uint8_t data = 0;
	uint16_t addr;
	uint32_t i;

	for (i = 0; i < ARRAY_SIZE(pmic_intr_cfgs); i++) {
		addr = pmic_intr_cfgs[i].intr_base_addr;
		ret = cpmic_platform_read(cfg, addr, &data);
		if (ret) {
			pmu_err("cpmic 0%x w 0x%x 0x%x fail %d\n",
				cfg->sid, addr, 0, ret);
			return ret;
		}
		pmu_debug("cpmic sid 0x%x 0x%x 0x%x success\n",
			cfg->sid, addr, data);

		ret = cpmic_platform_write(cfg, addr, data);
		if (ret) {
			pmu_err("cpmic %x w 0x%x 0x%x fail %d\n",
				cfg->sid, addr, 0, ret);
			return ret;
		}

		addr = pmic_intr_cfgs[i].intr_base_addr + 2;
		data = pmic_intr_cfgs[i].intr_mask;
		ret = cpmic_platform_write(cfg, addr, data);
		if (ret) {
			pmu_err("cpmic %x w 0x%x 0x%x fail %d\n",
				cfg->sid, addr + 2, data, ret);
			return ret;
		}
	}

	return 0;
}

static int cpmic_print_startup_info(struct cpmic_cfg *cfg)
{
	uint8_t chip_ready_data = 0;
	uint8_t per_data = 0;
	int ret;

	ret = cpmic_platform_read(cfg, 0x314, &chip_ready_data);
	if (ret) {
		pmu_err("cpmic[0x%x] read 0x%x fail %d\n",
			cfg->sid, 0x314, ret);
		return ret;
	}

	ret = cpmic_platform_read(cfg, 0x7, &per_data);
	if (ret) {
		pmu_err("cpmic[0x%x] read 0x%x fail %d\n",
			cfg->sid, 0x7, ret);
		return ret;
	}

	pmu_err("cpmic[0x%x] 0x314:0x%x, 0x7:0x%x\n",
		cfg->sid, chip_ready_data, per_data);

	return 0;
}

#define COREBUCK_V110_PHASE_NUM		6
#define COREBUCK_VRAMP_CODE_WIDTH	4
#define COREBUCK_PHASE_MASK(phase)	(1 << ((phase) - 1))
struct vramp_buck_cfg {
	uint16_t base_addr;
	uint8_t bit_base;
};

static struct vramp_buck_cfg vramp_buck_code_list[COREBUCK_V110_PHASE_NUM] = {
	{0x707, 3},
	{0x70f, 4},
	{0x717, 5},
	{0x71f, 6},
	{0x727, 7},
	{0x730, 0}
};
enum vramp_shift_type {
	VRAMP_SHIFT_0 = 0,
	VRAMP_SHIFT_3 = 1,
	VRAMP_TYPE_MAX
};

static const uint8_t s_vramp_code_map[VRAMP_TYPE_MAX][16] = {
	[VRAMP_SHIFT_0] = {
		12, 13, 14, 15,
		0, 1, 2, 3,
		8, 8, 8, 8,
		8, 9, 10, 11
	},
	[VRAMP_SHIFT_3] = {
		4, 5, 6, 7,
		7, 7, 7, 7,
		12, 13, 14, 15,
		0, 1, 2, 3
	}
};

#define CHIP_READY_MASK BIT(CBUCK_SYS_CTRL_CPMIC_INT1LVL_6_INT_RAW_SCTRL_CHIP_READY_INT_RAW_SHIFT)

static int cpmic_otp_vramp_code_update(struct cpmic_cfg *cfg, uint32_t phase_mask, enum vramp_shift_type type)
{
	uint8_t data = 0;
	uint16_t addr;
	uint8_t bit_base;
	uint16_t reg;
	uint8_t vramp;
	uint8_t phase;
	int ret;
	int otp_ret;

	if (type >= VRAMP_TYPE_MAX) {
		pmu_err("type %u invalid\n", type);
		return -EINVAL;
	}

	ret = cpmic_platform_read(cfg, CBUCK_SYS_CTRL_CPMIC_INT1LVL_6_INT_RAW, &data);
	if (ret) {
		pmu_err("s 0x%x read chip ready fail %d\n", cfg->sid, ret);
		return ret;
	}

	if ((data & CHIP_READY_MASK) == 0) {
		pmu_info("s 0x%x chip ready is cleared\n", cfg->sid);
		return 0;
	}
	pmu_debug("s 0x%x chip ready is set, 0x%02x\n", cfg->sid, data);

	ret = cpmic_platform_write(cfg, CBUCK_OTP_CTRL_SW_OTP_REG_PRETUNE, 0x5a);
	if (ret) {
		pmu_err("s 0x%x otp unlock f %d\n",
			cfg->sid, ret);
		return ret;
	}

	for (phase = 0; phase < COREBUCK_V110_PHASE_NUM; phase++) {
		if ((phase_mask & (1U << phase)) == 0)
			continue;

		addr = vramp_buck_code_list[phase].base_addr;
		bit_base = vramp_buck_code_list[phase].bit_base;
		pmu_debug("Update s 0x%x, phase %u, addr 0x%x[%u:%u]\n",
			cfg->sid, phase + 1, addr,
			COREBUCK_VRAMP_CODE_WIDTH + bit_base - 1, bit_base);

		ret = cpmic_platform_read(cfg, addr, &data);
		if (ret)
			goto out;

		reg = data;
		if (bit_base + COREBUCK_VRAMP_CODE_WIDTH >= 8) {
			ret = cpmic_platform_read(cfg, addr + 1, &data);
			if (ret)
				goto out;

			reg |= ((uint16_t)data) << 8;
		}

		vramp = (reg >> bit_base) & ((1U << COREBUCK_VRAMP_CODE_WIDTH) - 1);
		pmu_debug("Get vramp %u, reg 0x%x\n", vramp, reg);

		vramp = s_vramp_code_map[type][vramp];

		reg &= ~(((1U << COREBUCK_VRAMP_CODE_WIDTH) - 1) << bit_base);
		reg |= vramp << bit_base;

		pmu_debug("Updata vramp %u, reg 0x%x\n", vramp, reg);

		data = (uint8_t)(reg & 0xff);
		ret = cpmic_platform_write(cfg, addr, data);
		if (ret)
			goto out;

		if (bit_base + COREBUCK_VRAMP_CODE_WIDTH >= 8) {
			data = (uint8_t)(reg >> 8);
			ret = cpmic_platform_write(cfg, addr + 1, data);
			if (ret)
				goto out;
		}
	}
out:

	otp_ret = cpmic_platform_write(cfg, CBUCK_OTP_CTRL_SW_OTP_REG_PRETUNE, 0);
	if (ret || otp_ret) {
		if (ret)
			pmu_err("s 0x%x update otp fail %d, lock otp %d\n", cfg->sid, ret, otp_ret);
		else
			pmu_err("s 0x%x lock otp fail %d\n", cfg->sid, otp_ret);
		return -EIO;
	}

	return cpmic_platform_write(cfg, CBUCK_SYS_CTRL_CPMIC_INT1LVL_6_INT_RAW, CHIP_READY_MASK);
}
#ifdef XR_VERSION_CDC
static uint16_t vramp_buck_level_addrs[COREBUCK_V110_PHASE_NUM] = {
	CBUCK_INTF_PROC_GROUP_BUCK1_RG20,
	CBUCK_INTF_PROC_GROUP_BUCK2_RG20,
	CBUCK_INTF_PROC_GROUP_BUCK3_RG20,
	CBUCK_INTF_PROC_GROUP_BUCK4_RG20,
	CBUCK_INTF_PROC_GROUP_BUCK5_RG20,
	CBUCK_INTF_PROC_GROUP_BUCK6_RG20,
};

static int cpmic_vramp_level_update(struct cpmic_cfg *cfg, uint32_t phase_mask, uint8_t level)
{
	uint16_t addr;
	uint8_t bit_high;
	uint8_t bit_low;
	uint8_t phase;
	int ret;

	if (level > 3) {
		pmu_err("level %u invalid\n", level);
		return -EINVAL;
	}

	for (phase = 0; phase < COREBUCK_V110_PHASE_NUM; phase++) {
		if ((phase_mask & (1U << phase)) == 0)
			continue;

		addr = vramp_buck_level_addrs[phase];
		bit_low = CBUCK_INTF_PROC_GROUP_BUCK1_RG20_B1_VRAMP_AMP_SEL_RG_SHIFT;
		bit_high = bit_low + 1;

		ret = cpmic_platform_mask_write(cfg, addr, level, bit_high, bit_low);
		if (ret)
			return ret;
	}

	return 0;
}
#endif

static int cpmic_fix_vramp(struct cpmic_cfg *cfg)
{
	uint8_t data = 0;
	int ret = 0;
	uint8_t version;
	uint32_t phase_mask;
	enum vramp_shift_type shift_type;

	ret = cpmic_platform_read(cfg, CBUCK_OTP_CTRL_OTP_CP_CK_YEAR_REG, &data);
	if (ret)
		return ret;

	version = (data & 0x80) >> 7;
	pmu_info("cbuck 0x%x version %u\n", cfg->sid, version);

#ifndef XR_VERSION_CDC
	if (version)
		return 0;

	switch (cfg->sid) {
	case 0x5:
	case 0x6:
	case 0x7:
	case 0xd:
		phase_mask = COREBUCK_PHASE_MASK(6);
		shift_type = VRAMP_SHIFT_3;
		break;
	case 0xe:
		phase_mask = COREBUCK_PHASE_MASK(1) |
			     COREBUCK_PHASE_MASK(6);
		shift_type = VRAMP_SHIFT_3;
		break;
	case 0x9:
	case 0xa:
		phase_mask = COREBUCK_PHASE_MASK(1) |
			     COREBUCK_PHASE_MASK(6);
		shift_type = VRAMP_SHIFT_0;
		break;
	default:
		pmu_err("input sid %u unsupport\n", cfg->sid);
		return -EINVAL;
	}
	ret = cpmic_otp_vramp_code_update(cfg, phase_mask, shift_type);
	if (ret)
		return ret;

#else
	phase_mask = COREBUCK_PHASE_MASK(1) |
		     COREBUCK_PHASE_MASK(2) |
		     COREBUCK_PHASE_MASK(3) |
		     COREBUCK_PHASE_MASK(4) |
		     COREBUCK_PHASE_MASK(5) |
		     COREBUCK_PHASE_MASK(6);
	switch (cfg->sid) {
	case 0x1:
	case 0x2:
	case 0x3:
	case 0x5:
		ret = cpmic_vramp_level_update(cfg, phase_mask,
					       version == 0 ? 3 : 1);
		if (ret)
			return ret;
		break;
	case 0xc:

		break;
	case 0xd:
		if (version)
			break;

		shift_type = VRAMP_SHIFT_0;
		ret = cpmic_otp_vramp_code_update(cfg, phase_mask, shift_type);
		if (ret)
			return ret;

		break;
	default:
		pmu_err("sid 0x%x not support\n", cfg->sid);
		return -EINVAL;
	}
#endif
	return 0;
}

static struct cpmic_list *cpmic_get_cfg_list(unsigned int type)
{
#ifndef XR_VERSION_CDC
	if (type == CPMIC_TYPE_PHONE)
		return &cpmic_list_phone;
	else if (type == CPMIC_TYPE_PAD)
		return &cpmic_list_pad;

	pmu_err("invalid type %d\n", type);
	return NULL;
#else
	if (type == CPMIC_TYPE_CAR)
		return &cpmic_list_cdc;

	pmu_err("invalid type %d\n", type);
	return NULL;
#endif
}

static int cpmic_dump_startup_info(unsigned int type)
{
	int ret;
	uint8_t i;
	struct cpmic_list *list;
	struct cpmic_cfg *cpmic_cfg;

	list = cpmic_get_cfg_list(type);
	if (!list)
		return -EINVAL;

	pmu_err("cpmic %u dump\n", type);
	for (i = 0; i < list->cpmic_cnt; i++) {
		cpmic_cfg = list->cpmic_cfg[i];
		ret = cpmic_print_startup_info(cpmic_cfg);

		if (ret)
			pmu_err("s 0x%x dump fail, %d\n",
				cpmic_cfg->sid, ret);
	}

	return 0;
}

static int cpmic_init_id(unsigned int type, uint32_t index)
{
	struct cpmic_cfg *cpmic_cfg;
	struct cpmic_list *list;
	int ret;

	list = cpmic_get_cfg_list(type);
	if (!list)
		return -EINVAL;

	if (index >= list->cpmic_cnt)
		return -EINVAL;

	cpmic_cfg = list->cpmic_cfg[index];
	ret = cpmic_init_cmd(cpmic_cfg);
	if (ret) {
		pmu_err("s 0x%x init fail %d\n",
			cpmic_cfg->sid, ret);
		return ret;
	}

	ret = cpmic_fix_vramp(cpmic_cfg);
	if (ret) {
		pmu_err("s 0x%x fix fail %d\n",
			cpmic_cfg->sid, ret);
		return ret;
	}

	ret = cpmic_type_specific_init(cpmic_cfg);
	if (ret) {
		pmu_err("cpmic type specific init fail %d\n", ret);
		return ret;
	}

	ret = cpmic_irq_init(cpmic_cfg);
	if (ret) {
		pmu_err("s 0x%x irq init fail %d\n",
			cpmic_cfg->sid, ret);
		return ret;
	}

	return 0;
}

__attribute__((unused)) static int cpmic_init(unsigned int type)
{
	int ret;
	uint8_t i;
	const struct cpmic_list *list;

	list = cpmic_get_cfg_list(type);
	if (!list)
		return -EINVAL;

	for (i = 0; i < list->cpmic_cnt; i++) {
		ret = cpmic_init_id(type, i);
		if (ret)
			return ret;
	}

	ret = cpmic_ddr_ptr_init(list->cpmic_ddr_ptr);
	if (ret)
		return ret;

	ret = cpmic_peri_abn_disable(type);
	if (ret)
		return ret;

	pmu_info("cpmic %u success\n", type);

	return 0;
}
#endif
