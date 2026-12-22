/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#ifndef _XRING_VDEC_POWER_HW_CONFIG_H_
#define _XRING_VDEC_POWER_HW_CONFIG_H_

#include <linux/clk.h>
#include <dt-bindings/xring/platform-specific/vpu/vdec/xring_dec_dvfs.h>

#define VDEC_CLK_NAME_LEN 128
#define TBU_SID_NAME_LEN 128
#define SMMU_SID_INVALID 0
#define SMMU_SSID_INVALID 0
#define SMMU_DRM_SID_INVALID 0
#define SMMU_DRM_SSID_INVALID 0

enum vdec_sel_mode {
	VDEC_SEL_ANDROID,
	VDEC_SEL_XTVM,
	VDEC_SEL_VM_RESERVED,
	VDEC_SEL_VM_MAX,
};

struct xring_vdec_power_clock {
	struct clk *clk;
	char clk_name[VDEC_CLK_NAME_LEN];
	unsigned int work_rate;
	unsigned int default_rate;
	unsigned int low_temp_rate;
};

struct xring_vdec_power_smmu {
	char tbu_name[TBU_SID_NAME_LEN];
	char sid_name[TBU_SID_NAME_LEN];
	unsigned int sid;
	unsigned int ssid;
	unsigned int drm_sid;
	unsigned int drm_ssid;
};

struct xring_vdec_power_qos {
	void __iomem *axi_vaddr;
};

struct xring_vdec_power_clock *xring_vdec_clk_dts_parse(struct device *dev);
int xring_vdec_clk_enable(struct clk *clk);
void xring_vdec_clk_disable(struct clk *clk);
void xring_vdec_clk_rate_config(struct xring_vdec_power_clock *clk_info, unsigned long rate);
u32 xring_vdec_clk_adjust_rate(struct XRingDecFreq *freq, u32 cur_rate, u32 max_rate);

void xring_vdec_qos_cfg(struct xring_vdec_power_qos *qos);

struct xring_vdec_power_smmu *xring_vdec_smmu_dts_parse(void);
int xring_vdec_smmu_tcu_power_on(struct device *dev);
int xring_vdec_smmu_tcu_power_off(struct device *dev);
int xring_vdec_smmu_tbu_power_on(struct device *dev, char *tbu_name);
int xring_vdec_smmu_tbu_power_off(struct device *dev, char *tbu_name);
void xring_vdec_smmu_per_sid_set(u32 vm_sel, u32 sid, u32 sid_drm, u32 ssid, u32 ssidv);
int xring_vdec_smmu_sid_set(struct device *dev, struct xring_vdec_power_smmu *smmu);

#endif /* _XRING_VDEC_POWER_HW_CONFIG_H_ */
