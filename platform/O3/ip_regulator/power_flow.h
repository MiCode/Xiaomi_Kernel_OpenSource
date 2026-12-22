/* SPDX-License-Identifier: GPL-2.0-or-later */

#ifndef __IP_REGULATOR_POWER_FLOW_H__
#define __IP_REGULATOR_POWER_FLOW_H__

#define XR_REGL_ERR_INVALID -22

struct xr_regl_param {
	u32 param0;
	u32 param1;
};

typedef int (*xr_regl_op)(struct xr_regl_param *param);
struct xr_regl_desc {
	int id;
	xr_regl_op on;
	xr_regl_op off;
};

int power_flow_init(void);
void power_flow_deinit(void);

u32 read_reg(u32 addr, char *info);
void write_reg(u32 addr, u32 value, char *info);
void write_after_read_reg(u32 addr, u32 value, u32 mask, char *info);
void polling_reg(u32 addr, u32 value, u32 mask, u32 cycle_us, u32 timeout_us, char *info);

#endif
