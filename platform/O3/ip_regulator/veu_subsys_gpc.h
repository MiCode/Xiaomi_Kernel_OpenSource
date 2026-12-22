#include "power_flow.h"

static inline void veu_subsys_rst_clk_switch_gpc(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x880, ((0x1 << 27) | (0x1 << 26)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x830, ((0x1 << 7) | ((0x1 << 14) | ((0x1 << 20) | (0x1 << 29)))), "acpu");
	delay_us(1);
}

static inline void veu_subsys_pwron_gpc_init(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x125C, ((0x00 << 0) | (0x000000FF << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1260, ((0x0 << 0) | (0x00000001 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1278, 0xFFFFFFFC, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x127C, 0x1018CFFF, "acpu");
}

static inline void veu_subsys_pwron_gpc_enable(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x120, ((0x3 << 6) | (0x00000FC0 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x114, (0x1 << 0), "acpu");
	delay_us(1);
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x100, (0x1 << 0), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1274, ((0x1 << 0) | (0x00000001 << 16)), "acpu");
	delay_us(1);
}

static inline void veu_subsys_pwron_gpc_pwrup(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1258, 0x00010001, "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1268, (0x1 << 2), 0x00000004, 1, 500, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x28, ((0x0 << 14) | (0x00004000 << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x44, (0x0 << 1), 0x00000002, 1, 10, "acpu");
}

static inline void veu_subsys_gpc_pwron_gpc_pwrdn(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x28, ((0x1 << 14) | (0x00004000 << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x44, (0x1 << 1), 0x00000002, 1, 10, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1258, 0x00010000, "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1268, (0x1 << 3), 0x00000008, 1, 500, "acpu");
}

static inline void veu_subsys_gpc_pwron(void)
{
	veu_subsys_rst_clk_switch_gpc();
	veu_subsys_pwron_gpc_init();
	veu_subsys_pwron_gpc_enable();
}
