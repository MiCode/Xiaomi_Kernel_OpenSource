#include "power_flow.h"

static inline void vdec_rst_clk_switch_gpc(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x880, (0x1 << 2), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x120, ((0x3 << 6) | (0x00000FC0 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x80C, ((0x1 << 0) | (0x00000001 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CRG_TOP_BASE + 0x840, ((0x1 << 4) | ((0x1 << 1) | ((0x1 << 6) | (0x1 << 0)))), "acpu");
	delay_us(1);
}

static inline void vdec_gpc_initial_config(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1328, ((0x00 << 0) | (0x000000FF << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x132C, ((0x0 << 0) | (0x00000001 << 16)), "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1344, (0xFFFFFFFC << 0), 0xFFFFFFFF, "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1348, (0x1810CFFF << 0), 0xFFFFFFFF, "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x134C, (0x0 << 0), 0x00000003, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1354, ((0xF << 0) | (0x0000001F << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1358, ((0x1F << 0) | (0x0000001F << 16)), "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x136C, (0x0 << 0), 0x00000001, "acpu");
}

static inline void vdec_gpc_enable(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x114, (0x1 << 1), "acpu");
	delay_us(1);
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x100, (0x1 << 1), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1340, ((0x1 << 0) | (0x00000001 << 16)), "acpu");
	delay_us(1);
}

static inline void vdec_gpc_vote_pwrup(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1324, ((0x01 << 0) | (0x000000FF << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1334, (0x1 << 2), 0x00000004, 10, 500, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x3C, ((0xF << 6) | (0x000003C0 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x3C, ((0x0 << 10) | (0x00000400 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x3C, ((0x1 << 13) | (0x00002000 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x20, ((0x1 << 1) | (0x00000002 << 16)), "acpu");
}

static inline void vdec_gpc_vote_pwrdn(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x3C, (((0x1 << 10) | (0x00000400 << 16)) | ((0xF << 6) | (0x000003C0 << 16))), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x3C, ((0x0 << 13) | (0x00002000 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x20, ((0x0 << 1) | (0x00000002 << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1324, ((0x00 << 0) | (0x000000FF << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_MEDIA1_CTRL_BASE + 0x1334, (0x1 << 3), 0x00000008, 10, 500, "acpu");
}

static inline void vdec_subsys_gpc_poweronoff_preparation(void)
{
	vdec_rst_clk_switch_gpc();
	vdec_gpc_initial_config();
	vdec_gpc_enable();
}
