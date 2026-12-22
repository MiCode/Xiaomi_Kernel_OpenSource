/* SPDX-License-Identifier: GPL-2.0-or-later */
/**
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#ifndef __XR_REGULATOR_INTERNAL_H__
#define __XR_REGULATOR_INTERNAL_H__
#include <linux/types.h>
#include <linux/platform_device.h>
#include <linux/regulator/driver.h>
#include <linux/regulator/machine.h>
#include <linux/regulator/of_regulator.h>
#include <dt-bindings/xring/platform-specific/ip_regulator_define.h>
#include "soc/xring/xr_regulator_mng.h"
#include <linux/hwspinlock.h>

#define MAX_CLK_NAME_NUM                (8)
#define MAX_POWERFLOW_PARAM_NUM         (4)
#define OF_POWERFLOW_PARAM_FMT          "powerflow_param%u"
#define OF_POWERFLOW_PARAM_SIZE         32

#define HWSPINLOCK_TIMEOUT_MS (5)

#ifdef pr_fmt
#undef pr_fmt
#endif
#define pr_fmt(fmt)	"XR_REGULATOR[%s:%d]: " fmt, __func__, __LINE__

struct flow_ctrl_info {
	int enable;
	int param;
};

enum xring_regulator_type {
	XR_REGL_TYPE_IP,
	XR_REGL_TYPE_PMIC,
	XR_REGL_TYPE_CNT,
};

enum xring_sr_pwr_check_log_lvl {
	XR_SR_PWR_CHECK_LOG_ERR = 0,
	XR_SR_PWR_CHECK_LOG_WARN = 1,
};

struct vote_config {
	struct vote_mng *vote_mng;
	int ch;
	int mode;
	int off_sync;
	int extra_msg;
};

struct xring_regulator_phy_addr {
	u64 base_gpu_lpctrl;
	u64 base_peri_crg;
	u64 base_gpu_ctrl;
	u64 base_media1_crg;
	u64 base_media1_lpctrl_ft;
	u64 base_dpu_glb;
	u64 base_acpu_gpu_crg;
};

enum xring_regulator_smc_type {
	XR_REGL_SMC_TYPE_INVALID = 0,
	XR_REGL_SMC_ATF,
	XR_REGL_SMC_XSP,
};

struct xring_regulator_ip {
	const char *name;
	struct device_node *np;
	struct regulator_desc rdesc;
	int (*dt_parse)(struct xring_regulator_ip *sreg, struct platform_device *pdev);
	int regulator_id;
	int regulator_enalbe_flag;
	int clk_cnt;
	unsigned int rate_dis;
	unsigned int rate_en[MAX_CLK_NAME_NUM];
	struct clk *dm_clk[MAX_CLK_NAME_NUM];
	struct vote_config vote_cfg;
	struct flow_ctrl_info flowctrl;
	struct dentry *debugfs;
	u32 off_on_delay;
	u64 last_off_us;
	spinlock_t lock;
	void *gpc_priv;
	struct hwspinlock *hwlock;
	u32 hwlock_id;
	struct xring_regulator_phy_addr phy_addr;
	enum xring_regulator_smc_type smc_type;
	u32 powerflow_param[MAX_POWERFLOW_PARAM_NUM];
	bool poweron_null;  /* power on operation is empty */
	enum xring_sr_pwr_check_log_lvl sr_pwr_check_log_lvl;
};

#define REGULATOR_NORMAL_MODE                            0x0
#define REGULATOR_LOW_POWER_MODE                         0x1

struct xring_regulator_pmic {
	struct regulator_desc rdesc;
	struct device_node *np;
	struct regulator_dev        *rdev;
	struct xr_regulator_manager regulator_mng;
	u32                         sub_regulator_on_delay; // unit: us
	struct dentry *debugfs;
	struct vote_config vote_cfg;
	int (*dt_parse)(struct xring_regulator_pmic *regl, struct platform_device *dev);
	uint32_t step_uV;
	uint32_t max_uV;
	uint32_t min_uV;
	uint32_t gpio_num;
	/*
	 * enable parent buckboost fpwm mode when enable this regulator
	 * disable parent buckboost fpwm mode when disable this regulator
	 */
	bool     parent_bob_fpwm_mode_en;
	int      enable_flag;
};

void xr_regulator_platform_deinit(void);
int xr_regulator_platform_init(void);

int xr_ip_regulator_get_status(int *status, int count);
int xr_regulator_gpc_init(struct device *dev, struct xring_regulator_ip *sreg);
int xr_regulator_gpc_disable(struct device *dev, struct xring_regulator_ip *sreg);
int xr_regulator_gpc_enable(struct device *dev, struct xring_regulator_ip *sreg);
void xr_regulator_gpc_debug(struct device *dev, struct xring_regulator_ip *sreg);
int xr_regulator_apsw_disable(struct device *dev, struct xring_regulator_ip *sreg);
int xr_regulator_apsw_enable(struct device *dev, struct xring_regulator_ip *sreg);
int xr_regulator_ffa_direct_message(struct device *dev, unsigned long fid,
		unsigned long id, unsigned long para, unsigned long *data);

#if IS_ENABLED(CONFIG_XRING_IP_REGULATOR)
int xring_regulator_ip_init(void);
void xring_regulator_ip_exit(void);
#else
#define xring_regulator_ip_init() ({ 0; })
#define xring_regulator_ip_exit()
#endif

#if IS_ENABLED(CONFIG_XRING_PMIC_REGULATOR)
int xring_regulator_pmic_init(void);
void xring_regulator_pmic_exit(void);
#else
#define xring_regulator_pmic_init() ({ 0; })
#define xring_regulator_pmic_exit()
#endif

#if IS_ENABLED(CONFIG_XRING_VIRT_REGULATOR)
int xring_regulator_virt_init(void);
void xring_regulator_virt_exit(void);
#else
#define xring_regulator_virt_init() ({ 0; })
#define xring_regulator_virt_exit()
#endif

#endif /* __XR_REGULATOR_INTERNAL_H__ */
