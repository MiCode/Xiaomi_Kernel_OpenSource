#include "power_flow.h"

static inline void dpu_top_pwron_sbs_mode_gpc(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x800, ((0x0 << 12) | (0x00001000 << 16)), "acpu");
}

static inline void dpu_top_pwron_single_dsi1_gpc(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x800, ((0x1 << 12) | (0x00001000 << 16)), "acpu");
}

static inline void dpu_top_pwron_cdphy_pll_ipi_switch_gpc(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_HSS1_CRG_BASE + 0x100, (((0x0 << 0) | (0x00000001 << 16)) | ((0x0 << 1) | (0x00000002 << 16))), "acpu");
	delay_us(1);
}

static inline void dpu_top_pwron_dsi_pll_ipi_switch_gpc(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_HSS1_CRG_BASE + 0x100, (((0x1 << 0) | (0x00000001 << 16)) | ((0x1 << 1) | (0x00000002 << 16))), "acpu");
	delay_us(1);
}

static inline void dpu_top_pwron_hss1_ipi_clkon_gpc(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_HSS1_CRG_BASE + 0x10, ((0x1 << 0) | ((0x1 << 1) | ((0x1 << 2) | ((0x1 << 3) | ((0x1 << 4) | (0x1 << 5)))))), "acpu");
	delay_us(1);
}

static inline void dpu_top_pwroff_hss1_ipi_clkoff_gpc(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_HSS1_CRG_BASE + 0x14, ((0x1 << 0) | ((0x1 << 1) | ((0x1 << 2) | ((0x1 << 3) | ((0x1 << 4) | (0x1 << 5)))))), "acpu");
	delay_us(1);
}

static inline void dpu_top_rst_clk_switch_gpc(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x880, ((0x1 << 25) | ((0x1 << 22) | ((0x1 << 6) | ((0x1 << 7) | ((0x1 << 9) | ((0x1 << 10) | ((0x1 << 23) | ((0x1 << 29) | ((u32)0x1 << 31))))))))), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x890, ((0x1 << 17) | ((0x1 << 18) | ((0x1 << 19) | (0x1 << 20)))), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x820, ((0x1 << 6) | ((0x1 << 7) | ((0x1 << 8) | ((0x1 << 9) | ((0x1 << 15) | ((0x1 << 20) | ((0x1 << 21) | ((0x1 << 22) | ((0x1 << 23) | ((0x1 << 24) | (0x1 << 25))))))))))), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x830, ((0x1 << 0) | ((0x1 << 11) | ((0x1 << 13) | ((0x1 << 19) | (0x1 << 30))))), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x840, (0x1 << 8), "acpu");
	delay_us(1);
}

static inline void dpu_p1_rst_clk_switch_gpc(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x880, (0x1 << 15), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x890, ((0x1 << 24) | ((0x1 << 23) | ((0x1 << 29) | (0x1 << 28)))), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x820, ((0x1 << 14) | (0x1 << 13)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x830, ((0x1 << 1) | ((0x1 << 2) | ((0x1 << 5) | ((0x1 << 8) | (0x1 << 9))))), "acpu");
	delay_us(1);
}

static inline void dpu_p2_rst_clk_switch_gpc(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x890, ((0x1 << 22) | (0x1 << 27)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x820, (0x1 << 12), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x830, ((0x1 << 3) | (0x1 << 10)), "acpu");
	delay_us(1);
}

static inline void dpu_p3_rst_clk_switch_gpc(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x880, (0x1 << 14), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x890, ((0x1 << 21) | (0x1 << 26)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x830, ((0x1 << 4) | (0x1 << 6)), "acpu");
	delay_us(1);
}

static inline void dpu_top_pwron_gpc_init(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x11AC, ((0x00 << 0) | (0x000000FF << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x11B0, ((0x0 << 0) | (0x00000001 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x11C8, 0xFFFFF7D0, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x11CC, 0x1010CFFF, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x11F0, 0x00000001, "acpu");
}

static inline void dpu_p1_pwron_gpc_init(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1004, ((0x00 << 0) | (0x000000FF << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1008, ((0x0 << 0) | (0x00000001 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1020, 0xFFC64FFC, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1024, 0x1810CFFF, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1030, ((0x000 << 0) | (0x00000FFF << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1034, ((0xF7D << 0) | (0x00000FFF << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1038, ((0x000 << 0) | (0x00000FFF << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x103C, ((0xFFF << 0) | (0x00000FFF << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1044, 0x00000000, "acpu");
}

static inline void dpu_p2_pwron_gpc_init(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1084, ((0x00 << 0) | (0x000000FF << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1088, ((0x0 << 0) | (0x00000001 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x10A0, 0xFFFFFFFC, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x10A4, 0x1010CFFF, "acpu");
}

static inline void dpu_p3_pwron_gpc_init(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x112C, ((0x00 << 0) | (0x000000FF << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1130, ((0x0 << 0) | (0x00000001 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1148, 0xFFFFFFFC, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x114C, 0x1010CC01, "acpu");
}

static inline void dpu_top_pwron_gpc_enable(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x120, ((0x3 << 6) | (0x00000FC0 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x114, (0x1 << 2), "acpu");
	delay_us(1);
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x100, (0x1 << 2), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x11C4, ((0x1 << 0) | (0x00000001 << 16)), "acpu");
	delay_us(1);
}

static inline void dpu_p1_pwron_gpc_enable(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x120, ((0x3 << 6) | (0x00000FC0 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x114, (0x1 << 3), "acpu");
	delay_us(1);
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x100, (0x1 << 3), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x101C, ((0x1 << 0) | (0x00000001 << 16)), "acpu");
	delay_us(1);
}

static inline void dpu_p2_pwron_gpc_enable(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x120, ((0x3 << 6) | (0x00000FC0 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x114, (0x1 << 4), "acpu");
	delay_us(1);
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x100, (0x1 << 4), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x109C, ((0x1 << 0) | (0x00000001 << 16)), "acpu");
	delay_us(1);
}

static inline void dpu_p3_pwron_gpc_enable(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x120, ((0x3 << 6) | (0x00000FC0 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x114, (0x1 << 5), "acpu");
	delay_us(1);
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x100, (0x1 << 5), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1144, ((0x1 << 0) | (0x00000001 << 16)), "acpu");
	delay_us(1);
}

static inline void dpu_top_pwron_gpc_pwrup(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_PERI_CRG_BASE + 0x614, ((0x1 << 9) | (0x00000200 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x11A8, 0x00010001, "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x11B8, (0x1 << 2), 0x00000004, 1, 500, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_PERI_CRG_BASE + 0x614, ((0x0 << 9) | (0x00000200 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x3C, ((0x0 << 0) | (0x0000000F << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x44, (0x0 << 16), 0x000F0000, 1, 10, "acpu");
}

static inline void dpu_p1_pwron_gpc_pwrup(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1000, 0x00010001, "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1010, (0x1 << 2), 0x00000004, 1, 500, "acpu");
}

static inline void dpu_p2_pwron_gpc_pwrup(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1080, 0x00010001, "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1090, (0x1 << 2), 0x00000004, 1, 500, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x28, ((0x0 << 12) | (0x00001000 << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x44, (0x0 << 2), 0x00000004, 1, 10, "acpu");
}

static inline void dpu_p3_pwron_gpc_pwrup(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1128, 0x00010001, "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1138, (0x1 << 2), 0x00000004, 1, 500, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x28, ((0x0 << 13) | (0x00002000 << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x44, (0x0 << 3), 0x00000008, 1, 10, "acpu");
}

static inline void dpu_top_gpc_pwron_gpc_pwrdn(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x118, (0x1 << 3), "acpu");
	delay_us(1);
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x114, (0x1 << 3), "acpu");
	delay_us(1);
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1014, ((unsigned int)0xFFF << 20), 0xFFF00000, 1, 10, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x3C, ((0xF << 0) | (0x0000000F << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x44, (0xF << 16), 0x000F0000, 1, 10, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_PERI_CRG_BASE + 0x614, ((0x1 << 9) | (0x00000200 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x11A8, 0x00010000, "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x11B8, (0x1 << 3), 0x00000008, 1, 500, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_PERI_CRG_BASE + 0x614, ((0x0 << 9) | (0x00000200 << 16)), "acpu");
}

static inline void dpu_p1_gpc_pwron_gpc_pwrdn(int last_p1_g1_mem_sd)
{
	if(last_p1_g1_mem_sd == 1) {
		write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1034, ((0xFFF << 0) | (0x00000FFF << 16)), "acpu");
		delay_us(1);
	}
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1000, 0x00010000, "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1010, (0x1 << 3), 0x00000008, 1, 500, "acpu");
	if(last_p1_g1_mem_sd == 1) {
		write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1034, ((0xF7D << 0) | (0x00000FFF << 16)), "acpu");
		delay_us(1);
	}
}

static inline void dpu_p2_gpc_pwron_gpc_pwrdn(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x28, ((0x1 << 12) | (0x00001000 << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x44, (0x1 << 2), 0x00000004, 1, 10, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1080, 0x00010000, "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1090, (0x1 << 3), 0x00000008, 1, 500, "acpu");
}

static inline void dpu_p3_gpc_pwron_gpc_pwrdn(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x28, ((0x1 << 13) | (0x00002000 << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x44, (0x1 << 3), 0x00000008, 1, 10, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1128, 0x00010000, "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1138, (0x1 << 3), 0x00000008, 1, 500, "acpu");
}

static inline void dpu_top_gpc_pwron(int sel_ipi1_clk_from_ipi1, int sel_ipi_clk_from_cdphy)
{
	dpu_top_rst_clk_switch_gpc();
	dpu_top_pwron_gpc_init();
	dpu_top_pwron_gpc_enable();
}

static inline void dpu_p1_gpc_pwron(void)
{
	dpu_p1_rst_clk_switch_gpc();
	dpu_p1_pwron_gpc_init();
	dpu_p1_pwron_gpc_enable();
}

static inline void dpu_p2_gpc_pwron(void)
{
	dpu_p2_rst_clk_switch_gpc();
	dpu_p2_pwron_gpc_init();
	dpu_p2_pwron_gpc_enable();
}

static inline void dpu_p3_gpc_pwron(void)
{
	dpu_p3_rst_clk_switch_gpc();
	dpu_p3_pwron_gpc_init();
	dpu_p3_pwron_gpc_enable();
}

static inline void dpu_p1_gpc_clr_pd_intr(void)
{

	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x100c, ((0x1  << 1) | (0x2 << 16)), "acpu");
	delay_us(1);
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1010, (0x0 << 1), 0x00000002, 1, 500, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x100c, ((0x0  << 1) | (0x2 << 16)), "acpu");
}
