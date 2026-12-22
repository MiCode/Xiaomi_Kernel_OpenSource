/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#ifndef _XRING_VENC_POWER_HW_CONFIG_H_
#define _XRING_VENC_POWER_HW_CONFIG_H_

#include <linux/clk.h>
#include <dt-bindings/xring/platform-specific/flowctrl_header.h>

#define VENC_CLK_NAME_LEN 128
#define TBU_SID_NAME_LEN 128
#define SMMU_SID_INVALID 0
#define SMMU_SSID_INVALID 0
#define TPC_OST_VALUE TPC_VENC_VAL
#define TPC_OST_OFFSET 0x4
#define TPC_CONSTRAINT_OFFSET 0xa0

enum venc_sel_mode {
	VENC_SEL_ANDROID,
	VENC_SEL_XTVM,
	VENC_SEL_VM_RESERVED,
	VENC_SEL_VM_MAX,
};

struct xring_venc_power_clock {
	struct clk *clk;
	char clk_name[VENC_CLK_NAME_LEN];
	unsigned int work_rate;
	unsigned int default_rate;
	unsigned int low_temp_rate;
};

struct xring_venc_power_smmu {
	char tbu_name[TBU_SID_NAME_LEN];
	char sid_name[TBU_SID_NAME_LEN];
	unsigned int sid;
	unsigned int ssid;
};

struct xring_venc_power_qos {
	void __iomem *axi_vaddr;
	void __iomem *tpc_base_vaddr;
};

struct xring_venc_power_clock *xring_venc_clk_dts_parse(struct device *dev);
int xring_venc_clk_enable(struct clk *clk);
void xring_venc_clk_disable(struct clk *clk);
void xring_venc_clk_rate_config(struct xring_venc_power_clock *clk_info, unsigned long rate);

int xring_venc_qos_dts_parse(struct xring_venc_power_qos *qos);
void xring_venc_qos_cfg(struct xring_venc_power_qos *qos);
void xring_venc_qos_remove(struct xring_venc_power_qos *qos);

struct xring_venc_power_smmu *xring_venc_smmu_dts_parse(void);
int xring_venc_smmu_tcu_power_on(struct device *dev);
int xring_venc_smmu_tcu_power_off(struct device *dev);
int xring_venc_smmu_tbu_power_on(struct device *dev, char *tbu_name);
int xring_venc_smmu_tbu_power_off(struct device *dev, char *tbu_name);
void xring_venc_smmu_per_sid_set(u32 vm_sel, u32 sid, u32 sid_drm, u32 ssid, u32 ssidv);
int xring_venc_smmu_sid_set(struct device *dev, struct xring_venc_power_smmu *smmu);

#endif /* _XRING_VENC_POWER_HW_CONFIG_H_ */
