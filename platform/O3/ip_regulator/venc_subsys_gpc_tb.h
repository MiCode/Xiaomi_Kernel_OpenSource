#include "power_flow.h"

static inline void venc_rst_clk_switch_gpc(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_SUBSYS_CRG_BASE + 0x1040, (0x1 << 5), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_SUBCHIP_CRG_BASE + 0x1080, ((0x3 << 0) | (0x0000003F << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_SUBSYS_CRG_BASE + 0x108C, ((0x1 << 13) | (0x00002000 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_SUBSYS_CRG_BASE + 0x1000, ((0x1 << 17) | ((0x1 << 16) | ((0x1 << 15) | (0x1 << 14)))), "acpu");
	delay_us(1);
}

static inline void venc_gpc_initial_config(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1004, ((0x00 << 0) | (0x000000FF << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1008, ((0x0 << 0) | (0x00000001 << 16)), "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1020, (0xFFFFFFFC << 0), 0xFFFFFFFF, "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1024, (0x1810CFFF << 0), 0xFFFFFFFF, "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1028, (0x0 << 0), 0x00000003, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1030, ((0xE << 0) | (0x0000000F << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1034, ((0xF << 0) | (0x0000000F << 16)), "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1048, (0x0 << 0), 0x00000001, "acpu");
}

static inline void venc_gpc_enable(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_SUBCHIP_CRG_BASE + 0x1040, (0x1 << 0), "acpu");
	delay_us(1);
	write_reg(F3_ACPU_ADDRESS_MAP_M2_SUBCHIP_CRG_BASE + 0x1000, (0x1 << 0), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x101C, ((0x1 << 0) | (0x00000001 << 16)), "acpu");
	delay_us(1);
}

static inline void venc_gpc_vote_pwrup(void)
{

	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1000, ((0x01 << 0) | (0x000000FF << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1010, (0x1 << 2), 0x00000004, 10, 500, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x74, ((0x7 << 2) | (0x0000001C << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x74, ((0x0 << 1) | (0x00000002 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x100, (((0x1 << 1) | (0x00000002 << 16)) | ((0x1 << 0) | (0x00000001 << 16))), "acpu");
}

static inline void venc_gpc_vote_pwrdn(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x74, (((0x7 << 2) | (0x0000001C << 16)) | ((0x1 << 1) | (0x00000002 << 16))), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x100, (((0x0 << 1) | (0x00000002 << 16)) | ((0x0 << 0) | (0x00000001 << 16))), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1000, ((0x00 << 0) | (0x000000FF << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1010, (0x1 << 3), 0x00000008, 10, 500, "acpu");
}

static inline void venc_subsys_gpc_poweronoff_preparation(void)
{
	venc_rst_clk_switch_gpc();
	venc_gpc_initial_config();
	venc_gpc_enable();
}
