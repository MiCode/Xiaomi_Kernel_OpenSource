#include "power_flow.h"

static inline void isp_fe_hdr_clkrst_switch_gpc(void)
{

	write_reg(F3_ACPU_ADDRESS_MAP_ISP_CRG_BASE + 0x1020, ((0x1 << 7) | ((0x1 << 8) | (0x1 << 9))), "acpu");

	write_reg(F3_ACPU_ADDRESS_MAP_ISP_CRG_BASE + 0x1080, ((0x1 << 4) | (0x1 << 5)), "acpu");
}

static inline void isp_fe_hres0_clkrst_switch_gpc(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_ISP_CRG_BASE + 0x1020, ((0x1 << 11) | ((0x1 << 12) | (0x1 << 13))), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_ISP_CRG_BASE + 0x1080, ((0x1 << 6) | (0x1 << 7)), "acpu");
}

static inline void isp_fe_hres1_clkrst_switch_gpc(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_ISP_CRG_BASE + 0x1020, ((0x1 << 15) | ((0x1 << 16) | (0x1 << 17))), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_ISP_CRG_BASE + 0x1080, ((0x1 << 8) | (0x1 << 9)), "acpu");
}

static inline void isp_pe_clkrst_switch_gpc(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_ISP_CRG_BASE + 0x1020, ((0x1 << 21) | (0x1 << 22)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_ISP_CRG_BASE + 0x1080, ((0x1 << 12) | (0x1 << 13)), "acpu");
}

static inline void isp_cve_la_clkrst_switch_gpc(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_ISP_CRG_BASE + 0x1020, ((0x1 << 23) | (0x1 << 24)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_ISP_CRG_BASE + 0x1080, ((0x1 << 14) | (0x1 << 15)), "acpu");
}

static inline void isp_fe_hdr_gpc_initial_config(void)
{

	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1104, ((0x00 << 0) | (0x000000FF << 16)), "acpu");

	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1108, ((0x0 << 0) | (0x00000001 << 16)), "acpu");

	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1120, (0xFFFFFFFC << 0), 0xFFFFFFFF, "acpu");

	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1124, (0x1010CFFF << 0), 0xFFFFFFFF, "acpu");

	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1128, (0x0 << 0), 0x00000003, "acpu");

	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1148, (0x0 << 0), 0x00000001, "acpu");
}

static inline void isp_fe_hres0_gpc_initial_config(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1204, ((0x00 << 0) | (0x000000FF << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1208, ((0x0 << 0) | (0x00000001 << 16)), "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1220, (0xFFFFFFFC << 0), 0xFFFFFFFF, "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1224, (0x1010CFFF << 0), 0xFFFFFFFF, "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1228, (0x0 << 0), 0x00000003, "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1248, (0x0 << 0), 0x00000001, "acpu");
}

static inline void isp_fe_hres1_gpc_initial_config(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1304, ((0x00 << 0) | (0x000000FF << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1308, ((0x0 << 0) | (0x00000001 << 16)), "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1320, (0xFFFFFFFC << 0), 0xFFFFFFFF, "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1324, (0x1010CFFF << 0), 0xFFFFFFFF, "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1328, (0x0 << 0), 0x00000003, "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1348, (0x0 << 0), 0x00000001, "acpu");
}

static inline void isp_pe_gpc_initial_config(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1404, ((0x00 << 0) | (0x000000FF << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1408, ((0x0 << 0) | (0x00000001 << 16)), "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1420, (0xFFFFFFFC << 0), 0xFFFFFFFF, "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1424, (0x1010CFFF << 0), 0xFFFFFFFF, "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1428, (0x0 << 0), 0x00000003, "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1448, (0x0 << 0), 0x00000001, "acpu");
}

static inline void isp_cve_la_gpc_initial_config(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1504, ((0x00 << 0) | (0x000000FF << 16)), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1508, ((0x0 << 0) | (0x00000001 << 16)), "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1520, (0xFFFFFFFC << 0), 0xFFFFFFFF, "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1524, (0x1010CFFF << 0), 0xFFFFFFFF, "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1528, (0x0 << 0), 0x00000003, "acpu");
	write_after_read_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1548, (0x0 << 0), 0x00000001, "acpu");
}

static inline void isp_fe_hdr_gpc_enable(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_SUBCHIP_CRG_BASE + 0x1080, (((0x1 << 6) | (0x00000040 << 16)) | ((0x3 << 0) | (0x0000003F << 16))), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_SUBCHIP_CRG_BASE + 0x1040, (0x1 << 5), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_SUBCHIP_CRG_BASE + 0x1000, (0x1 << 5), "acpu");

	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x111C, ((0x1 << 0) | (0x00000001 << 16)), "acpu");
	delay_us(1);
}

static inline void isp_fe_hres0_gpc_enable(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_SUBCHIP_CRG_BASE + 0x1080, (((0x1 << 6) | (0x00000040 << 16)) | ((0x3 << 0) | (0x0000003F << 16))), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_SUBCHIP_CRG_BASE + 0x1040, (0x1 << 4), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_SUBCHIP_CRG_BASE + 0x1000, (0x1 << 4), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x121C, ((0x1 << 0) | (0x00000001 << 16)), "acpu");
	delay_us(1);
}

static inline void isp_fe_hres1_gpc_enable(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_SUBCHIP_CRG_BASE + 0x1080, (((0x1 << 6) | (0x00000040 << 16)) | ((0x3 << 0) | (0x0000003F << 16))), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_SUBCHIP_CRG_BASE + 0x1040, (0x1 << 3), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_SUBCHIP_CRG_BASE + 0x1000, (0x1 << 3), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x131C, ((0x1 << 0) | (0x00000001 << 16)), "acpu");
	delay_us(1);
}

static inline void isp_pe_gpc_enable(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_SUBCHIP_CRG_BASE + 0x1080, (((0x1 << 6) | (0x00000040 << 16)) | ((0x3 << 0) | (0x0000003F << 16))), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_SUBCHIP_CRG_BASE + 0x1040, (0x1 << 2), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_SUBCHIP_CRG_BASE + 0x1000, (0x1 << 2), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x141C, ((0x1 << 0) | (0x00000001 << 16)), "acpu");
	delay_us(1);
}

static inline void isp_cve_la_gpc_enable(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_SUBCHIP_CRG_BASE + 0x1080, (((0x1 << 6) | (0x00000040 << 16)) | ((0x3 << 0) | (0x0000003F << 16))), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_SUBCHIP_CRG_BASE + 0x1040, (0x1 << 1), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_SUBCHIP_CRG_BASE + 0x1000, (0x1 << 1), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x151C, ((0x1 << 0) | (0x00000001 << 16)), "acpu");
	delay_us(1);
}

static inline void isp_fe_hdr_vote_pwrup(void)
{

	write_reg(F3_ACPU_ADDRESS_MAP_ISP_CRG_BASE + 0x1080, (0x1 << 1), "acpu");

	write_reg(F3_ACPU_ADDRESS_MAP_ISP_CRG_BASE + 0x1020, (0x1 << 1), "acpu");

	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1100, ((0x1 << 0) | (0x000000FF << 16)), "acpu");

	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1110, (0x1 << 2), 0x00000004, 1, 500, "acpu");

	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x70, ((0x0 << 5) | (0x00000020 << 16)), "acpu");

	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x90, (0x0 << 5), 0x00000020, 1, 10, "acpu");
}

static inline void isp_fe_hres0_vote_pwrup(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_ISP_CRG_BASE + 0x1080, (0x1 << 1), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_ISP_CRG_BASE + 0x1020, (0x1 << 1), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1200, ((0x1 << 0) | (0x000000FF << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1210, (0x1 << 2), 0x00000004, 1, 500, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x70, ((0x0 << 6) | (0x00000040 << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x90, (0x0 << 6), 0x00000040, 1, 10, "acpu");
}

static inline void isp_fe_hres1_vote_pwrup(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_ISP_CRG_BASE + 0x1080, (0x1 << 1), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_ISP_CRG_BASE + 0x1020, (0x1 << 1), "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1300, ((0x1 << 0) | (0x000000FF << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1310, (0x1 << 2), 0x00000004, 1, 500, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x70, ((0x0 << 7) | (0x00000080 << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x90, (0x0 << 7), 0x00000080, 1, 10, "acpu");
}

static inline void isp_pe_vote_pwrup(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1400, ((0x1 << 0) | (0x000000FF << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1410, (0x1 << 2), 0x00000004, 1, 500, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x70, ((0x0 << 8) | (0x00000100 << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x90, (0x0 << 8), 0x00000100, 1, 10, "acpu");
}

static inline void isp_cve_la_vote_pwrup(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1500, ((0x1 << 0) | (0x000000FF << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1510, (0x1 << 2), 0x00000004, 1, 500, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x70, ((0x0 << 9) | (0x00000200 << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x90, (0x0 << 9), 0x00000200, 1, 10, "acpu");
}

static inline void isp_fe_hdr_vote_pwrdwn(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x70, ((0x1 << 5) | (0x00000020 << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x90, (0x1 << 5), 0x00000020, 1, 10, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1100, ((0x0 << 0) | (0x000000FF << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1110, (0x1 << 3), 0x00000008, 1, 500, "acpu");
}

static inline void isp_fe_hres0_vote_pwrdwn(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x70, ((0x1 << 6) | (0x00000040 << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x90, (0x1 << 6), 0x00000040, 1, 10, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1200, ((0x0 << 0) | (0x000000FF << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1210, (0x1 << 3), 0x00000008, 1, 500, "acpu");
}

static inline void isp_fe_hres1_vote_pwrdwn(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x70, ((0x1 << 7) | (0x00000080 << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x90, (0x1 << 7), 0x00000080, 1, 10, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1300, ((0x0 << 0) | (0x000000FF << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1310, (0x1 << 3), 0x00000008, 1, 500, "acpu");
}

static inline void isp_pe_vote_pwrdwn(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x70, ((0x1 << 8) | (0x00000100 << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x90, (0x1 << 8), 0x00000100, 1, 10, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1400, ((0x0 << 0) | (0x000000FF << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1410, (0x1 << 3), 0x00000008, 1, 500, "acpu");
}

static inline void isp_cve_la_vote_pwrdwn(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x70, ((0x1 << 9) | (0x00000200 << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x90, (0x1 << 9), 0x00000200, 1, 10, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1500, ((0x0 << 0) | (0x000000FF << 16)), "acpu");
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1510, (0x1 << 3), 0x00000008, 1, 500, "acpu");
}

static inline void isp_fe_hdr_gpc_clr_pu_intr(void)
{

	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x110C, ((0x1 << 0) | (0x00000001 << 16)), "acpu");

	delay_us(1);
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1110, (0x0 << 0), 0x00000001, 1, 500, "acpu");

	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x110C, ((0x0 << 0) | (0x00000001 << 16)), "acpu");
}

static inline void isp_fe_hres0_gpc_clr_pu_intr(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x120C, ((0x1 << 0) | (0x00000001 << 16)), "acpu");
	delay_us(1);
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1210, (0x0 << 0), 0x00000001, 1, 500, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x120C, ((0x0 << 0) | (0x00000001 << 16)), "acpu");
}

static inline void isp_fe_hres1_gpc_clr_pu_intr(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x130C, ((0x1 << 0) | (0x00000001 << 16)), "acpu");
	delay_us(1);
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1310, (0x0 << 0), 0x00000001, 1, 500, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x130C, ((0x0 << 0) | (0x00000001 << 16)), "acpu");
}

static inline void isp_pe_gpc_clr_pu_intr(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x140C, ((0x1 << 0) | (0x00000001 << 16)), "acpu");
	delay_us(1);
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1410, (0x0 << 0), 0x00000001, 1, 500, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x140C, ((0x0 << 0) | (0x00000001 << 16)), "acpu");
}

static inline void isp_cve_la_gpc_clr_pu_intr(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x150C, ((0x1 << 0) | (0x00000001 << 16)), "acpu");
	delay_us(1);
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1510, (0x0 << 0), 0x00000001, 1, 500, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x150C, ((0x0 << 0) | (0x00000001 << 16)), "acpu");
}

static inline void isp_fe_hdr_gpc_clr_pd_intr(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x110C, ((0x1 << 1) | (0x00000002 << 16)), "acpu");
	delay_us(1);
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1110, (0x0 << 1), 0x00000002, 1, 500, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x110C, ((0x0 << 1) | (0x00000002 << 16)), "acpu");
}

static inline void isp_fe_hres0_gpc_clr_pd_intr(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x120C, ((0x1 << 1) | (0x00000002 << 16)), "acpu");
	delay_us(1);
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1210, (0x0 << 1), 0x00000002, 1, 500, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x120C, ((0x0 << 1) | (0x00000002 << 16)), "acpu");
}

static inline void isp_fe_hres1_gpc_clr_pd_intr(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x130C, ((0x1 << 1) | (0x00000002 << 16)), "acpu");
	delay_us(1);
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1310, (0x0 << 1), 0x00000002, 1, 500, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x130C, ((0x0 << 1) | (0x00000002 << 16)), "acpu");
}

static inline void isp_pe_gpc_clr_pd_intr(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x140C, ((0x1 << 1) | (0x00000002 << 16)), "acpu");
	delay_us(1);
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1410, (0x0 << 1), 0x00000002, 1, 500, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x140C, ((0x0 << 1) | (0x00000002 << 16)), "acpu");
}

static inline void isp_cve_la_gpc_clr_pd_intr(void)
{
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x150C, ((0x1 << 1) | (0x00000002 << 16)), "acpu");
	delay_us(1);
	polling_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x1510, (0x0 << 1), 0x00000002, 1, 500, "acpu");
	write_reg(F3_ACPU_ADDRESS_MAP_M2_LPCTRL_BASE + 0x150C, ((0x0 << 1) | (0x00000002 << 16)), "acpu");
}

static inline void isp_fe_hdr_gpc_pre_setting(void)
{
	isp_fe_hdr_clkrst_switch_gpc();
	isp_fe_hdr_gpc_initial_config();
	isp_fe_hdr_gpc_enable();
}

static inline void isp_fe_hres0_gpc_pre_setting(void)
{
	isp_fe_hres0_clkrst_switch_gpc();
	isp_fe_hres0_gpc_initial_config();
	isp_fe_hres0_gpc_enable();
}

static inline void isp_fe_hres1_gpc_pre_setting(void)
{
	isp_fe_hres1_clkrst_switch_gpc();
	isp_fe_hres1_gpc_initial_config();
	isp_fe_hres1_gpc_enable();
}

static inline void isp_pe_gpc_pre_setting(void)
{
	isp_pe_clkrst_switch_gpc();
	isp_pe_gpc_initial_config();
	isp_pe_gpc_enable();
}

static inline void isp_cve_la_gpc_pre_setting(void)
{
	isp_cve_la_clkrst_switch_gpc();
	isp_cve_la_gpc_initial_config();
	isp_cve_la_gpc_enable();
}
