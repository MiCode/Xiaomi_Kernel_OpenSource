/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */
#ifndef __PLATFORM_I2C_PMU_RESOURCE_H__
#define __PLATFORM_I2C_PMU_RESOURCE_H__

union i2c_pmu_sw_reg {
	struct {
		unsigned int slave_id : 7;
		unsigned int priority : 4;
		unsigned int m_sel    : 1;
		unsigned int rsvd     : 1;
		unsigned int rrdy     : 1;
		unsigned int rw_sel   : 1;
		unsigned int vld      : 1;
		unsigned int rwaddr   : 8;
		unsigned int rwdata   : 8;
	} mem;
	unsigned int data;
};

union i2c_pmu_hw_reg {
	struct {
		uint32_t slave_id : 7;
		uint32_t priority : 4;
		uint32_t m_sel    : 1;
		uint32_t msk      : 1;
		uint32_t rsv      : 3;
		uint32_t rwaddr   : 8;
	} mem;
	uint32_t data;
};

struct i2c_pmu_args {
	uint8_t slave_id;
	uint8_t ch;
	uint8_t rw;
	uint8_t addr;
	uint8_t data;
};

enum {
	I2C_PMU_SOFT_CH0,
	I2C_PMU_SOFT_CH1,
	I2C_PMU_SOFT_CH2,
	I2C_PMU_SOFT_CH3,
	I2C_PMU_SOFT_CH4,
	I2C_PMU_SOFT_CH5,
	I2C_PMU_SOFT_CH6,
	I2C_PMU_SOFT_CH7,
	I2C_PMU_SOFT_MAX,
};

#define I2C_PMU_ARBITER_GRP0		0
#define I2C_PMU_ARBITER_GRP1		1

#define I2C_PMU_LOW_PRI			0xF
#define I2C_PMU_NORMAL_PRI		0x2
#define I2C_PMU_HW_PRI			0x1
#define I2C_PMU_EMERGENCY_PRI		0x0

#define I2C_PMU_OPS_W			0
#define I2C_PMU_OPS_R			1

#define I2C_PMU_VLD_TIMEOUT_US		10000
#define I2C_PMU_EMERGENCY_TIMEOUT_US	10000

#if defined(CONFIG_XCTRL_CPU) && !defined(__NuttX__)

	#define I2C_PMU_BASE		XCTRLCPU_I2C_PMU

#elif defined(__NuttX__)

	#define I2C_PMU_BASE		LPCTRL_I2C_PMU

#elif defined(CONFIG_XCTRL_DDR) && !defined(__NuttX__)

	#define I2C_PMU_BASE		XCTRLDDR_I2C_PMU

#else
	#error("unknow i2c pmu user!\n")
#endif

#define I2C_PMU_NSEC_BASE		(I2C_PMU_BASE)
#define I2C_PMU_SEC_BASE 		(I2C_PMU_BASE + 0xC00)
#define I2C_PMU_MASTER0_BASE 		(I2C_PMU_BASE + 0x800)
#define I2C_PMU_MASTER1_BASE 		(I2C_PMU_BASE + 0xA00)

#define I2C_PMU_SEC_HC_CFG(num)		((unsigned int)(0x4U * num + I2C_PMU_SEC_BASE))
#define I2C_PMU_UNSEC_SC_DCFG(num)	((unsigned int)(0x10U * num + I2C_PMU_NSEC_BASE))

#define I2C_PMU_SC_NUM			8
#define I2C_PMU_HW_CH_CNT		8
#define I2C_PMU_HS_CH_CNT		16

struct i2c_pmu_config {
	unsigned char ch;
	unsigned char master;
};

static struct i2c_pmu_config const config[] =
{
	{ I2C_PMU_SOFT_CH0, I2C_PMU_ARBITER_GRP0 },
	{ I2C_PMU_SOFT_CH1, I2C_PMU_ARBITER_GRP1 },
	{ I2C_PMU_SOFT_CH2, I2C_PMU_ARBITER_GRP0 },
	{ I2C_PMU_SOFT_CH3, I2C_PMU_ARBITER_GRP1 },
	{ I2C_PMU_SOFT_CH4, I2C_PMU_ARBITER_GRP0 },
	{ I2C_PMU_SOFT_CH5, I2C_PMU_ARBITER_GRP1 },
	{ I2C_PMU_SOFT_CH6, I2C_PMU_ARBITER_GRP0 },
	{ I2C_PMU_SOFT_CH7, I2C_PMU_ARBITER_GRP1 },
};
#endif
