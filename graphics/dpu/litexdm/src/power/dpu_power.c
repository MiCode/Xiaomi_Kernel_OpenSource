#include "dpu_power.h"

struct dpu_power_mgr g_dpu_power_mgr;

struct dpu_power_mgr *dpu_get_power_mgr()
{
	return &g_dpu_power_mgr;
}

int32_t dpu_power_on(struct dpu_power_mgr *mgr)
{
	int32_t ret = 0;
	dpu_check_and_return(!mgr, -1, "pwr_mgr is null\n");

	if (mgr->platform_ops->dpu_power_on)
		ret = mgr->platform_ops->dpu_power_on(mgr);
	return ret;
}

int32_t dpu_power_off(struct dpu_power_mgr *mgr)
{
	int32_t ret = 0;
	dpu_check_and_return(!mgr, -1, "pwr_mgr is null\n");

	if (mgr->platform_ops->dpu_power_off)
		ret = mgr->platform_ops->dpu_power_off(mgr);
	return ret;
}

int32_t dpu_ipi_clk_enable(struct dpu_power_mgr *mgr)
{
	dpu_check_and_return(!mgr, -1, "pwr_mgr is null\n");
	if (mgr->platform_ops->dpu_ipi_clk_enable) {
		mgr->platform_ops->dpu_ipi_clk_enable(mgr);
	}
	return 0;
}

int32_t dsi_power_on(struct dpu_power_mgr *mgr)
{
	int32_t ret = 0;
	dpu_check_and_return(!mgr, -1, "pwr_mgr is null\n");

	if (mgr->platform_ops->dsi_power_on)
		ret = mgr->platform_ops->dsi_power_on(mgr);
	return ret;
}

int32_t dsi_power_off(struct dpu_power_mgr *mgr)
{
	int32_t ret = 0;
	dpu_check_and_return(!mgr, -1, "pwr_mgr is null\n");

	if (mgr->platform_ops->dsi_power_off)
		ret = mgr->platform_ops->dsi_power_off(mgr);
	return ret;
}

void dpu_power_init(void)
{
	dpu_power_platform_init(&g_dpu_power_mgr);
}
