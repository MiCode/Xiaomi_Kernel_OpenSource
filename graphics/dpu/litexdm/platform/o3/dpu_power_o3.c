#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>

#include "dpu_power.h"
#include "XRRegulator.h"
#include "Clk.h"
#include "dpu_flow_ctrl.h"
#include "mipi_dsi_dev.h"
#include "dpu_mmu.h"
#include "dpu_platform_reg_info.h"
#include "dpu_hw_dvfs_ops.h"
#include "PeriMediaDvfs.h"

#define DPU_PLL_MIN   (24000000UL)  /*  24M */
#define DPU_PLL_MAX  (192000000UL)  /* 192M */

STATIC EFI_XR_CLK_PROTOCOL *ClkProtocol = NULL;
STATIC EFI_XR_REGULATOR_PROTOCOL *RegulatorProtocol = NULL;
STATIC BOOLEAN PowerProtocolInited = FALSE;

struct Regulator *AppRegulator[] = {
	[DPU0_ID] = NULL,
	[DPU1_ID] = NULL,
	[DPU2_ID] = NULL,
	[DPU3_ID] = NULL,
};

enum UEFI_CLK_ID clk_dpu_pll[] = {CLK_DSI_PLL0, CLK_DSI_PLL1};

uint32_t get_regulator_id(uint32_t part_id)
{
	switch (part_id) {
		case DPU_PARTITION_0:
			return DPU0_ID;
		case DPU_PARTITION_1:
			return DPU1_ID;
		case DPU_PARTITION_2:
			return DPU2_ID;
		case DPU_PARTITION_3:
			return DPU3_ID;
		default:
			return -1;
	}
}

static uint64_t dpu_power_protocol_get()
{
	EFI_STATUS Status;

	if (PowerProtocolInited)
		return 0;

	Status = gBS->LocateProtocol (
				&gEfiXRRegulatorProtocolGuid,
				NULL,
				(VOID **)&RegulatorProtocol
				);
	if (EFI_ERROR(Status)) {
		DPU_ERROR("Open protocol gEfiXRRegulatorProtocolGuid error");
		return EFI_ABORTED;
	}

	Status = gBS->LocateProtocol(&gEfiXRClkProtocolGuid, NULL,
				(VOID **)&ClkProtocol);
	if (EFI_ERROR(Status)) {
		DPU_ERROR("Open protocol gEfiXRClkProtocolGuid failed!\n");
		return -EFI_ABORTED;
	}

	PowerProtocolInited = TRUE;

	return EFI_SUCCESS;
}

uint32_t dpu_get_profile_id(uint32_t bootup_profile)
{
	UINT32 UefiProfileId;

	switch (bootup_profile) {
		case DPU_PROFILE_0:
			UefiProfileId = DVFS_PROFILE_055;
			break;
		case DPU_PROFILE_1:
			UefiProfileId = DVFS_PROFILE_060;
			break;
		case DPU_PROFILE_2:
			UefiProfileId = DVFS_PROFILE_065;
			break;
		case DPU_PROFILE_3:
			UefiProfileId = DVFS_PROFILE_075;
			break;
		case DPU_PROFILE_4:
			UefiProfileId = DVFS_PROFILE_080;
			break;
		default:
			DPU_ERROR("invalid bootup profile, set profile to highest level\n");
			UefiProfileId = DVFS_PROFILE_080;
			break;
	}

	return UefiProfileId;
}

static uint64_t dpu_clk_set_by_id(int clk_id, int rate_level)
{
	EFI_STATUS Status;
	UINT64 Rate;

	if (!ClkProtocol) {
		DPU_ERROR("Open protocol gEfiXRClkProtocolGuid error!\n");
		return -EFI_UNSUPPORTED;
	}

	Status = ClkProtocol->ClkSetRate(clk_id, rate_level);
	if (EFI_ERROR(Status)) {
		DPU_ERROR("Set Clk[%d] to level %d failed!\n", clk_id, rate_level);
		return -1;
	}

	Rate = ClkProtocol->ClkGetRate(clk_id);
	DPU_DEBUG("Clk[%d] Rate:%lu!\n", clk_id, Rate);

	return EFI_SUCCESS;
}

static uint64_t dpu_clk_ctrl_by_id(bool enable, int clk_id)
{
	EFI_STATUS Status;

	if (!ClkProtocol) {
		DPU_ERROR("Open protocol gEfiXRClkProtocolGuid error!\n");
		return -EFI_UNSUPPORTED;
	}

	if (enable) {
		Status = ClkProtocol->ClkEnable(clk_id);
	} else {
		Status = ClkProtocol->ClkDisable(clk_id);
	}

	if (EFI_ERROR(Status)) {
		DPU_ERROR("Clk[%d] %a failed!\n",
			clk_id, enable ? "enable" : "disable");
		return -1;
	}

	DPU_DEBUG("Clk[%d] %a success!\n",
		clk_id, enable ? "enable" : "disable");

	return EFI_SUCCESS;
}

static uint64_t dpu_power_up_by_id(int regulator_id)
{
	EFI_STATUS Status;

	if (regulator_id < 0) {
		DPU_INFO("regulator_id = %d +\n", regulator_id);
		return EFI_SUCCESS;
	}

	AppRegulator[regulator_id] = RegulatorProtocol->XRRegulatorGet(regulator_id,
					REGULATOR_TYPE_IP);
	if (!AppRegulator[regulator_id]) {
		DPU_ERROR("Protocol XRRegulatorGet error");
		return EFI_ABORTED;
	}

	Status = RegulatorProtocol->XRRegulatorEnable(AppRegulator[regulator_id]);
	if (EFI_ERROR(Status)) {
		DPU_ERROR("%d power on error\n",regulator_id);
		goto error;
	}

	DPU_DEBUG("-\n");
	return EFI_SUCCESS;
error:
	if (RegulatorProtocol->XRRegulatorIsEnabled(AppRegulator[regulator_id]))
		RegulatorProtocol->XRRegulatorPut(AppRegulator[regulator_id]);

	AppRegulator[regulator_id] = NULL;
	return EFI_ABORTED;
}

static uint64_t dpu_power_down_by_id(int regulator_id)
{
	DPU_INFO("regulator_id = %d +\n", regulator_id);

	if (!AppRegulator[regulator_id]) {
		DPU_ERROR("Protocol XRRegulatorGet error");
		return EFI_ABORTED;
	}

	if (RegulatorProtocol->XRRegulatorDisable(AppRegulator[regulator_id])) {
		DPU_ERROR("regulator_id %d power down error\n", regulator_id);
		return EFI_ABORTED;
	}

	RegulatorProtocol->XRRegulatorPut(AppRegulator[regulator_id]);

	AppRegulator[regulator_id] = NULL;

	return EFI_SUCCESS;
}

static void dpu_do_hw_init(struct dpu_power_mgr *mgr, uint32_t part_id)
{
	struct dpu_hw_init_cfg cfg;
	uint32_t lowpower_ctrl;

	if (!mgr) {
		DPU_ERROR("invalid parameters\n");
		return;
	}
	lowpower_ctrl = mgr->power_pinfo.lowpower_ctrl;
	cfg.auto_cg_cfg = DISABLE_AUTO_CG;
	cfg.sram_lp_cfg = DISABLE_SRAM_LP;

	if (lowpower_ctrl & DPU_LP_AUTO_CG_ENABLE)
		cfg.auto_cg_cfg = ENABLE_AUTO_CG;

	if (lowpower_ctrl & DPU_LP_SRAM_LP_ENABLE)
		cfg.sram_lp_cfg = ENABLE_SRAM_LP;

	dpu_hw_do_hw_init(part_id, &cfg);

	dpu_flow_static_module_cfg(part_id);
}

static int32_t media1_clk_set(void)
{
	EFI_PERI_MEDIA_DVFS_PROTOCOL *PMDProtocol = NULL;
	EFI_STATUS Status;

	Status = gBS->LocateProtocol(&gEfiPeriMediaDvfsProtocolGuid, NULL,
				(VOID **)&PMDProtocol);
	if (EFI_ERROR(Status)) {
		DPU_ERROR("Open protocol gEfiPeriMediaDvfsProtocolGuid failed!\n");
		return -1;
	}

	/* media1 freq init to level 0 */
	Status = PMDProtocol->MediaFreqSet(PMD_M1_VOTE, PMD_PROFILE_LEVEL_0);
	if (EFI_ERROR(Status)) {
		DPU_ERROR("Media Dvfs[%d] set [%d] failed!\n", PMD_M1_VOTE, PMD_PROFILE_LEVEL_0);
		return -1;
	}
	DPU_INFO("Media Dvfs[%d] set [%d]!\n",
			PMD_M1_VOTE, PMD_PROFILE_LEVEL_0);

	return 0;
}

static int32_t dpu_p0_power_up(struct dpu_power_mgr *mgr)
{
	if (dpu_power_up_by_id(MEDIA1_SUBSYS_ID)) {
		DPU_ERROR("Media1 power on failed\n");
		return -1;
	}

	if (media1_clk_set()) {
		DPU_ERROR("Media1 clk set failed\n");
		return -1;
	}
	dsi_set_ipi_mux_backup(DSI_IPI_BACKUP_DUAL_PORT);

	dpu_hw_media1_dvfs_init(mgr->profile_id, mgr->volt_val);

	if (dpu_power_up_by_id(get_regulator_id(DPU_PARTITION_0))) {
		DPU_WARN("dpu0 power on failed\n");
		return -1;
	}

	dpu_do_hw_init(mgr, DPU_PARTITION_0);

	return 0;
}

static int32_t dpu_p1_power_up(struct dpu_power_mgr *mgr)
{
	if (dpu_power_up_by_id(get_regulator_id(DPU_PARTITION_1))) {
		DPU_WARN("dpu part1 power on failed\n");
		return -1;
	}

	dpu_do_hw_init(mgr, DPU_PARTITION_1);

	return 0;
}

static int32_t dpu_p2_power_up(struct dpu_power_mgr *mgr)
{
	if (dpu_power_up_by_id(get_regulator_id(DPU_PARTITION_2))) {
		DPU_WARN("dpu part2 power on failed\n");
		return -1;
	}

	dpu_do_hw_init(mgr, DPU_PARTITION_2);

	return 0;
}

static int32_t dpu_p3_power_up(struct dpu_power_mgr *mgr)
{
	if (dpu_power_up_by_id(get_regulator_id(DPU_PARTITION_3))) {
		DPU_WARN("dpu part2 power on failed\n");
	}

	dpu_do_hw_init(mgr, DPU_PARTITION_3);

	return 0;
}

static int32_t dpu_p0_power_down(void)
{
	dpu_hw_auto_cg_reset(DPU_PARTITION_0);

	if (dpu_power_down_by_id(DPU0_ID)) {
		DPU_WARN("dpu part0 power off failed\n");
		return -1;
	}

	dpu_hw_media1_dvfs_deinit();

	if (dpu_power_down_by_id(MEDIA1_SUBSYS_ID)) {
		DPU_ERROR("Media1 power off failed\n");
		return -1;
	}

	return 0;
}

static int32_t dpu_p1_power_down(struct dpu_power_mgr *mgr)
{
	dpu_hw_auto_cg_reset(DPU_PARTITION_1);

	if (dpu_power_down_by_id(DPU1_ID)) {
		DPU_WARN("dpu part1 power off failed\n");
		return -1;
	}

	return 0;
}

static int32_t dpu_p2_power_down(void)
{
	dpu_hw_auto_cg_reset(DPU_PARTITION_2);

	if (dpu_power_down_by_id(DPU2_ID)) {
		DPU_WARN("dpu part2 power off failed\n");
		return -1;
	}

	return 0;
}

static int32_t dpu_p3_power_down()
{
	dpu_hw_auto_cg_reset(DPU_PARTITION_3);

	if (dpu_power_down_by_id(get_regulator_id(DPU_PARTITION_3))) {
		DPU_ERROR("dpu part3 power on failed\n");
	}

	return 0;
}

int32_t dpu_power_up(struct dpu_power_mgr *mgr)
{
	int32_t ret;
	DPU_DEBUG("+\n");

	dpu_check_and_return(!mgr, -1, "pwr_mgr is null\n");

	ret = dpu_power_protocol_get();
	dpu_check_and_return(ret != 0, -1, "get power protocol failed\n");

	ret = dpu_p0_power_up(mgr);
	dpu_check_and_return(ret != 0, -1, "dpu p0 power on failed\n");

	ret = dpu_p1_power_up(mgr);
	dpu_check_and_return(ret != 0, -1, "dpu p1 power on failed\n");

	ret = dpu_p2_power_up(mgr);
	dpu_check_and_return(ret != 0, -1, "dpu p2 power on failed\n");

	ret = dpu_p3_power_up(mgr);
	dpu_check_and_return(ret != 0, -1, "dpu p3 power on failed\n");

	dpu_mmu_init();

	DPU_DEBUG("-\n");
	return ret;
}

int32_t dpu_power_down(struct dpu_power_mgr *mgr)
{
	int32_t ret;
	DPU_INFO("+\n");

	dpu_check_and_return(!mgr, -1, "pwr_mgr is null\n");

	ret = dpu_p3_power_down();
	dpu_check_and_return(ret != 0, -1, "dpu p3 power off failed\n");

	ret = dpu_p2_power_down();
	dpu_check_and_return(ret != 0, -1, "dpu p2 power off failed\n");

	ret = dpu_p1_power_down(mgr);
	dpu_check_and_return(ret != 0, -1, "dpu p1 power off failed\n");

	ret = dpu_p0_power_down();
	dpu_check_and_return(ret != 0, -1, "dpu p0 power off failed\n");

	DPU_INFO("-\n");
	return ret;
}

static int32_t dpu_dsi_sys_clk_ctrl(struct dpu_power_mgr *mgr, bool enable)
{
	if (dpu_clk_ctrl_by_id(enable, CLK_DSI_SYS)) {
		DPU_ERROR("dsi clk %a failed\n", enable ? "enable" : "disable");
		return -1;
	}
	return 0;
}

static int32_t dpu_dsi_sys_clk_set(struct dpu_power_mgr *mgr)
{
	if (dpu_clk_set_by_id(CLK_DSI_SYS, RATE_LEVEL_PROFILE_MID_HIGH)) {
		DPU_ERROR("dsi sys clk set failed\n");
		return -1;
	}
	return 0;
}

static int32_t dpu_pll_clk_ctrl(int clk_id, bool enable)
{
	if (dpu_clk_ctrl_by_id(enable, clk_id)) {
		DPU_ERROR("dpu pll clk %a failed\n", enable ? "enable" : "disable");
		return -1;
	}
	return 0;
}

static uint64_t dpu_pll_clk_set_by_id(int clk_id, uint64_t rate)
{
	EFI_STATUS Status;
	UINT64 Rate;

	if (!ClkProtocol) {
		DPU_ERROR("Open protocol gEfiXRClkProtocolGuid error!\n");
		return -EFI_UNSUPPORTED;
	}

	Status = ClkProtocol->ClkSetPllRate(clk_id, rate);
	if (EFI_ERROR(Status)) {
		DPU_ERROR("Set Clk[%d] to level %d failed!\n", clk_id, rate);
		return -1;
	}

	Rate = ClkProtocol->ClkGetRate(clk_id);
	DPU_INFO("Clk[%d] Rate:%lu!\n", clk_id, Rate);

	return EFI_SUCCESS;
}

static int32_t dsi_clk_div_cal(unsigned long rate, uint32_t *out_div,
			uint64_t *out_rate)
{
	uint64_t base_rate, rate_tmp;
	uint32_t div = 0;

	base_rate = rate;
	rate_tmp = base_rate;
	while (rate_tmp < DPU_PLL_MIN) {
		div += 1;
		rate_tmp = rate_tmp + base_rate;
	}

	DPU_DEBUG("dest rate %llu, div %d, base rate %lu\n",
		rate_tmp, div, rate);

	if (rate_tmp > DPU_PLL_MAX) {
		DPU_ERROR("unsupported pixel clk rate(%llu)", rate_tmp);
		return -1;
	}

	*out_div = div;
	*out_rate = rate_tmp;
	return 0;
}

static void dsi_dpu_pll_clk_set(struct dpu_power_panel_info *pinfo)
{
	uint32_t div;
	uint64_t out_rate;
	enum dsi_ipi_clk_mode mode;

	mode = dsi_ipi_clk_mode_get(pinfo);
	DPU_DEBUG("ipi clk mode:%u\n", mode);

	dsi_clk_div_cal(pinfo->pixel_clk_rate, &div, &out_rate);

	DPU_INFO("dpu pll: rate:%llu div:%u\n", out_rate, div);
	if (dpu_pll_clk_set_by_id(clk_dpu_pll[pinfo->connector_id], out_rate)) {
		DPU_ERROR("dpu pll clk set failed\n");
		return;
	}

	if (dpu_pll_clk_ctrl(clk_dpu_pll[pinfo->connector_id], true)) {
		DPU_ERROR("dsi ipi clk enable failed\n");
		return;
	}
	dsi_hw_set_backup_ipi_gt_div(div, mode);
}

static void dsi_ipi_clk_mux_cfg(struct dpu_power_panel_info *pinfo)
{
	enum dsi_ipi_clk_mode mode;

	mode = dsi_ipi_clk_mode_get(pinfo);
	DPU_DEBUG("ipi clk mode:%u\n", mode);

	if (pinfo->ipi_pll_sel == DSI_PIXEL_CLOCK_PHY_PLL)
		dsi_hw_set_main_ipi_mux(mode);
	else /* DSI_PIXEL_CLOCK_DPU_PLL */
		dsi_set_ipi_mux_backup(mode);
}

static void dpu_power_ipi_clk_enable(struct dpu_power_mgr *mgr)
{
	struct dpu_power_panel_info *pinfo = &mgr->power_pinfo;

	if (pinfo->dual_port) {
		dsi_clk_dpu_dsi_ipi_gt_off(0);
		dsi_clk_dpu_dsi_ipi_gt_off(1);
	} else {
		dsi_clk_dpu_dsi_ipi_gt_off(pinfo->connector_id);
	}

	dpu_hw_sel_clk_dpu2_dsi_ipi1(pinfo->dual_port);

	dpu_hw_sel_clk_dpu_dsc0(pinfo->spr_en);

	dsi_ipi_clk_mux_cfg(pinfo);

	if (pinfo->dual_port) {
		dsi_clk_dpu_dsi_ipi_gt_on(0);
		dsi_clk_dpu_dsi_ipi_gt_on(1);
	} else {
		dsi_clk_dpu_dsi_ipi_gt_on(pinfo->connector_id);
	}

	if (pinfo->ipi_pll_sel == DSI_PIXEL_CLOCK_DPU_PLL)
		dsi_dpu_pll_clk_set(pinfo);
}

static int32_t dsi_power_up(struct dpu_power_mgr *mgr)
{
	int ret;

	DPU_DEBUG("+\n");

	dpu_check_and_return(!mgr, -1,
		"pwr_mgr is null\n");

	ret = dpu_power_protocol_get();
	dpu_check_and_return(ret != 0, -1, "get power protocol failed\n");

	ret = dpu_dsi_sys_clk_ctrl(mgr, true);
	dpu_check_and_return(ret != 0, -1, "dpu_dsi_sys_clk_ctrl failed\n");

	ret = dpu_dsi_sys_clk_set(mgr);
	dpu_check_and_return(ret != 0, -1, "dpu_dsi_sys_clk_set failed\n");

	dsi_hw_power_up();

	DPU_DEBUG("-\n");
	return 0;
}

static int32_t dsi_power_down(struct dpu_power_mgr *mgr)
{
	int ret;

	DPU_DEBUG("+\n");

	dpu_check_and_return(!mgr, -1,
		"pwr_mgr is null\n");

	ret = dpu_dsi_sys_clk_ctrl(mgr, false);
	dpu_check_and_return(ret != 0, -1, "dpu_dsi_sys_clk_ctrl failed\n");

	dpu_pll_clk_ctrl(clk_dpu_pll[mgr->power_pinfo.connector_id], false);
	if (mgr->power_pinfo.dual_port) {
		dsi_clk_dpu_dsi_ipi_gt_off(0);
		dsi_clk_dpu_dsi_ipi_gt_off(1);
	} else {
		dsi_clk_dpu_dsi_ipi_gt_off(mgr->power_pinfo.connector_id);
	}

	dsi_hw_power_down();

	DPU_DEBUG("-\n");
	return 0;
}

static struct dpu_power_platform_ops default_power_platform_ops = {
	.dpu_power_on = dpu_power_up,
	.dpu_power_off = dpu_power_down,
	.dsi_power_on = dsi_power_up,
	.dsi_power_off = dsi_power_down,
	.dpu_ipi_clk_enable = dpu_power_ipi_clk_enable,
};

int32_t dsi_minimal_power_on(struct dpu_power_mgr *mgr, uint32_t scene_id)
{
	int ret = 0;

	ret = dpu_power_on(mgr);
	dpu_check_and_return(ret != 0, -1, "dpu power on fail\n");
	if (is_dsi_connector(scene_id)) {
		ret = dsi_power_on(mgr);
		dpu_check_and_return(ret != 0, -1, "dsi power on fail\n");
		ret = dpu_ipi_clk_enable(mgr);
		dpu_check_and_return(ret != 0, -1, "ipi enable fail\n");
	}

	return 0;
}

int32_t dsi_minimal_power_off(struct dpu_power_mgr *mgr)
{
	dpu_power_off(mgr);
	return 0;
}

int32_t dpu_power_platform_init(struct dpu_power_mgr *mgr)
{
	if (!mgr) {
		DPU_ERROR("power mgr is null!\n");
		return -EINVAL;
	}
	mgr->platform_ops = &default_power_platform_ops;

	return 0;
}

void dpu_power_platform_deinit(struct dpu_power_mgr *mgr)
{
	if (!mgr)
		return;

	mgr->platform_ops = NULL;
	mgr = NULL;
}
