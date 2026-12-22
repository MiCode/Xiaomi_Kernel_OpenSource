/* SPDX-License-Identifier: GPL-2.0-or-later */

#ifndef __PMIC_REGULATOR_OP_H__
#define __PMIC_REGULATOR_OP_H__

#include "pmic_regulator_def.h"
#include "vr_ctrl.h"
#include "intf_proc.h"
#include "spmis_subsys.h"

struct xr_pmic_regulator_desc {
	u8 id;
	u8 is_sec;

	u16 pwr_off;
	u16 vol_rd_off;
	u16 vol_wr_off;

	u16 vol_min;
	u16 vol_max;
	u8  vol_step;
	u8  reg_val_min;

	u16 enable_delay;

	u16 ramp_speed;

	u16 ramp_end_delay;
};

#ifndef NULL
#define NULL 0
#endif

#ifndef UNUSED
#define UNUSED(x) ((void)(x))
#endif

#define XR_REG_NA 0xffff

#define XR_PMIC_SUCC        0
#define XR_PMIC_ERR_INVALID -1
#define XR_PMIC_ERR_SPMI    -2

#define XR_REGULATOR_MODE_NORMAL  0
#define XR_REGULATOR_MODE_LP      1
#define XR_REGULATOR_MODE_INVALID 0xff
#define XR_REGULATOR_MODE_CNT     (XR_REGULATOR_MODE_LP + 1)

#define XR_REGL_SEC      1
#define XR_REGL_NOSEC    0
#define XR_REGL_ON       1
#define XR_REGL_OFF      0

#define PWR_EN_RO_MASK   0x80
#define PWR_EN_WR_MASK   0x1

#define XR_REGULATOR_DESC(_name, _sec, _min, _max, _step, _reg_min, _en_delay, _ramp_speed, _ramp_end_delay) { \
	.id = MPMIC_##_name, \
	.is_sec = _sec, \
	.pwr_off = VR_CTRL_##_name##_PWR_REG, \
	.vol_rd_off = VR_CTRL_VR_##_name##_VSET, \
	.vol_wr_off = VR_CTRL_SW_##_name##_VSET, \
	.vol_min = _min, \
	.vol_max = _max, \
	.vol_step = _step, \
	.reg_val_min = _reg_min, \
	.enable_delay = _en_delay, \
	.ramp_speed = _ramp_speed, \
	.ramp_end_delay = _ramp_end_delay \
}

#define MBUCK1_INFO XR_REGULATOR_DESC(BUCK1,  XR_REGL_SEC,    1700, 2100, 10, 0x57,  0,   0,   0)
#define MBUCK2_INFO XR_REGULATOR_DESC(BUCK2,  XR_REGL_SEC,    500,  850,  5,  0x2e, 235,  3,  13)
#define MBUCK3_INFO XR_REGULATOR_DESC(BUCK3,  XR_REGL_SEC,    500,  850,  5,  0x2e, 235,  0,  25)
#define MBUCK4_INFO XR_REGULATOR_DESC(BUCK4,  XR_REGL_SEC,    850,  900,  5,  0x74, 235,  4,  4)
#define MBUCK5_INFO XR_REGULATOR_DESC(BUCK5,  XR_REGL_SEC,    650,  1000, 5,  0x4c,  0,   0,  50)
#define MBUCK6_INFO XR_REGULATOR_DESC(BUCK6,  XR_REGL_SEC,    300,  500,  5,  0x06, 235,  3,  20)
#define MBUCK7_INFO XR_REGULATOR_DESC(BUCK7,  XR_REGL_SEC,    400,  800,  5,  0x1a, 235,  3,  13)
#define MBUCK8_INFO XR_REGULATOR_DESC(BUCK8,  XR_REGL_SEC,    500,  850,  5,  0x2e, 235,  3,  13)
#define MBUCK9_INFO XR_REGULATOR_DESC(BUCK9,  XR_REGL_SEC,    1250, 1300, 5,  0xc4,  0,   0,   0)

#define TO2_MBUCK1_INFO XR_REGULATOR_DESC(BUCK1, XR_REGL_SEC, 1470, 2100, 10, 0x40,  0,   0,   0)
#define TO2_MBUCK2_INFO XR_REGULATOR_DESC(BUCK2, XR_REGL_SEC, 350,  1000, 5,  0x10, 235,  3,  13)
#define TO2_MBUCK3_INFO XR_REGULATOR_DESC(BUCK3, XR_REGL_SEC, 350,  1000, 5,  0x10, 235,  0,  25)
#define TO2_MBUCK4_INFO XR_REGULATOR_DESC(BUCK4, XR_REGL_SEC, 600,  1000, 5,  0x42, 235,  4,  4)
#define TO2_MBUCK5_INFO XR_REGULATOR_DESC(BUCK5, XR_REGL_SEC, 600,  1000, 5,  0x42,  0,   0,  50)
#define TO2_MBUCK6_INFO XR_REGULATOR_DESC(BUCK6, XR_REGL_SEC, 270,  570,  5,  0x00, 235,  3,  20)
#define TO2_MBUCK7_INFO XR_REGULATOR_DESC(BUCK7, XR_REGL_SEC, 350,  1000, 5,  0x10, 235,  3,  13)
#define TO2_MBUCK8_INFO XR_REGULATOR_DESC(BUCK8, XR_REGL_SEC, 350,  1000, 5,  0x10, 235,  3,  13)
#define TO2_MBUCK9_INFO XR_REGULATOR_DESC(BUCK9, XR_REGL_SEC, 600,  1420, 5,  0x42,  0,   0,   0)

#define ULLDO1_INFO XR_REGULATOR_DESC(ULLDO1, XR_REGL_SEC,    500,  1320, 10,  0,   320,  0,   0)
#define ULLDO2_INFO XR_REGULATOR_DESC(ULLDO2, XR_REGL_SEC,    500,  1320, 10,  0,   140,  0,   0)
#define ULLDO3_INFO XR_REGULATOR_DESC(ULLDO3, XR_REGL_SEC,    540,  1320, 10,  0x4, 140,  0,   0)
#define ULLDO4_INFO XR_REGULATOR_DESC(ULLDO4, XR_REGL_SEC,    500,  1320, 10,  0,   320,  3, 32)
#define ULLDO5_INFO XR_REGULATOR_DESC(ULLDO5, XR_REGL_SEC,    500,  1320, 10,  0,   320,  3, 32)
#define LLDO1_INFO  XR_REGULATOR_DESC(LLDO1,  XR_REGL_SEC,    540,  1320, 10,  0x4, 140,  0,   0)
#define LLDO2_INFO  XR_REGULATOR_DESC(LLDO2,  XR_REGL_SEC,    500,  1320, 10,  0,   320,  0,   0)
#define LLDO3_INFO  XR_REGULATOR_DESC(LLDO3,  XR_REGL_NOSEC,  500,  1320, 10,  0,   320,  0,   0)
#define LLDO4_INFO  XR_REGULATOR_DESC(LLDO4,  XR_REGL_NOSEC,  500,  1320, 10,  0,   320,  0,   0)
#define LLDO5_INFO  XR_REGULATOR_DESC(LLDO5,  XR_REGL_NOSEC,  500,  1320, 10,  0,   320,  0,   0)
#define LLDO6_INFO  XR_REGULATOR_DESC(LLDO6,  XR_REGL_NOSEC,  500,  1320, 10,  0,   320,  0,   0)
#define LLDO7_INFO  XR_REGULATOR_DESC(LLDO7,  XR_REGL_SEC,    500,  1320, 10,  0,   320,  0,   0)
#define LLDO8_INFO  XR_REGULATOR_DESC(LLDO8,  XR_REGL_SEC,    540,  1320, 10,  0x4, 320,  0,   0)
#define LLDO9_INFO  XR_REGULATOR_DESC(LLDO9,  XR_REGL_NOSEC,  500,  1320, 10,  0,   320,  0,   0)
#define MLDO1_INFO  XR_REGULATOR_DESC(MLDO1,  XR_REGL_NOSEC, 1600,  2000, 10,  0,   140,  0,   0)
#define MLDO2_INFO  XR_REGULATOR_DESC(MLDO2,  XR_REGL_SEC,   1600,  2000, 10,  0,   140,  0,   0)
#define MLDO3_INFO  XR_REGULATOR_DESC(MLDO3,  XR_REGL_SEC,   1600,  2000, 10,  0,   320,  0,   0)
#define MLDO4_INFO  XR_REGULATOR_DESC(MLDO4,  XR_REGL_NOSEC, 1600,  2000, 10,  0,   140,  0,   0)
#define MLDO5_INFO  XR_REGULATOR_DESC(MLDO5,  XR_REGL_NOSEC, 1600,  2000, 10,  0,   140,  0,   0)
#define MLDO6_INFO  XR_REGULATOR_DESC(MLDO6,  XR_REGL_NOSEC, 1600,  2000, 10,  0,   140,  0,   0)
#define MLDO7_INFO  XR_REGULATOR_DESC(MLDO7,  XR_REGL_NOSEC, 1600,  2000, 10,  0,   320,  0,   0)
#define MLDO8_INFO  XR_REGULATOR_DESC(MLDO8,  XR_REGL_SEC,   1600,  2000, 10,  0,   320,  0,   0)
#define MLDO9_INFO  XR_REGULATOR_DESC(MLDO9,  XR_REGL_NOSEC, 1600,  2000, 10,  0,   320,  0,   0)
#define HLDO1_INFO  XR_REGULATOR_DESC(HLDO1,  XR_REGL_NOSEC, 2400,  3020, 20,  0,   260,  0,   0)
#define HLDO2_INFO  XR_REGULATOR_DESC(HLDO2,  XR_REGL_NOSEC, 2700,  3475, 25,  0,   260,  0,   0)
#define HLDO3_INFO  XR_REGULATOR_DESC(HLDO3,  XR_REGL_NOSEC, 2700,  3475, 25,  0,   260,  0,   0)
#define HLDO4_INFO  XR_REGULATOR_DESC(HLDO4,  XR_REGL_NOSEC, 2700,  3475, 25,  0,   260,  0,   0)
#define HLDO5_INFO  XR_REGULATOR_DESC(HLDO5,  XR_REGL_NOSEC, 2700,  3475, 25,  0,   140,  0,   0)
#define HLDO6_INFO  XR_REGULATOR_DESC(HLDO6,  XR_REGL_NOSEC, 2700,  3475, 25,  0,   140,  0,   0)
#define HLDO7_INFO  XR_REGULATOR_DESC(HLDO7,  XR_REGL_NOSEC, 2700,  3475, 25,  0,   140,  0,   0)
#define HLDO8_INFO  XR_REGULATOR_DESC(HLDO8,  XR_REGL_NOSEC, 2700,  3475, 25,  0,   260,  0,   0)

#ifndef XR_AVAILABLE_PMIC_REGULATORS
#define XR_AVAILABLE_PMIC_REGULATORS {\
	MBUCK1_INFO,    \
	MBUCK2_INFO,    \
	MBUCK3_INFO,    \
	MBUCK4_INFO,    \
	MBUCK5_INFO,    \
	MBUCK6_INFO,    \
	MBUCK7_INFO,    \
	MBUCK8_INFO,    \
	MBUCK9_INFO,    \
	ULLDO1_INFO,    \
	ULLDO2_INFO,    \
	ULLDO3_INFO,    \
	ULLDO4_INFO,    \
	ULLDO5_INFO,    \
	LLDO1_INFO,     \
	LLDO2_INFO,     \
	LLDO3_INFO,     \
	LLDO4_INFO,     \
	LLDO5_INFO,     \
	LLDO6_INFO,     \
	LLDO7_INFO,     \
	LLDO8_INFO,     \
	LLDO9_INFO,     \
	MLDO1_INFO,     \
	MLDO2_INFO,     \
	MLDO3_INFO,     \
	MLDO4_INFO,     \
	MLDO5_INFO,     \
	MLDO6_INFO,     \
	MLDO7_INFO,     \
	MLDO8_INFO,     \
	MLDO9_INFO,     \
	HLDO1_INFO,     \
	HLDO2_INFO,     \
	HLDO3_INFO,     \
	HLDO4_INFO,     \
	HLDO5_INFO,     \
	HLDO6_INFO,     \
	HLDO7_INFO,     \
	HLDO8_INFO,     \
}
#endif

static struct xr_pmic_regulator_desc xr_mpmic_regulators[] = XR_AVAILABLE_PMIC_REGULATORS;

#define XR_MPMIC_REGULATORS_CNT (sizeof(xr_mpmic_regulators) / sizeof(struct xr_pmic_regulator_desc))

static inline void update_pmic_regulator_descs(u8 version)
{
	u8 i;

	if (version != 0x10)
		return;

	for (i = 0; i < XR_MPMIC_REGULATORS_CNT; i++) {
		switch (xr_mpmic_regulators[i].id) {
		case MPMIC_MBUCK1:
			xr_mpmic_regulators[i] = (struct xr_pmic_regulator_desc)TO2_MBUCK1_INFO;
			break;
		case MPMIC_MBUCK2:
			xr_mpmic_regulators[i] = (struct xr_pmic_regulator_desc)TO2_MBUCK2_INFO;
			break;
		case MPMIC_MBUCK3:
			xr_mpmic_regulators[i] = (struct xr_pmic_regulator_desc)TO2_MBUCK3_INFO;
			break;
		case MPMIC_MBUCK4:
			xr_mpmic_regulators[i] = (struct xr_pmic_regulator_desc)TO2_MBUCK4_INFO;
			break;
		case MPMIC_MBUCK5:
			xr_mpmic_regulators[i] = (struct xr_pmic_regulator_desc)TO2_MBUCK5_INFO;
			break;
		case MPMIC_MBUCK6:
			xr_mpmic_regulators[i] = (struct xr_pmic_regulator_desc)TO2_MBUCK6_INFO;
			break;
		case MPMIC_MBUCK7:
			xr_mpmic_regulators[i] = (struct xr_pmic_regulator_desc)TO2_MBUCK7_INFO;
			break;
		case MPMIC_MBUCK8:
			xr_mpmic_regulators[i] = (struct xr_pmic_regulator_desc)TO2_MBUCK8_INFO;
			break;
		case MPMIC_MBUCK9:
			xr_mpmic_regulators[i] = (struct xr_pmic_regulator_desc)TO2_MBUCK9_INFO;
			break;
		default:
			break;
		}
	}
}

#define xr_pmic_regulator_op_init(void)                            \
({                                                                 \
	int __ret = 0;                                                 \
	u8 __version = 0;                                              \
	__ret = XR_SPMI_READ_SEC(INTF_PROC_GROUP_SYS_RG2, &__version); \
	if (!__ret)                                                    \
		update_pmic_regulator_descs(__version);                    \
	__ret;                                                         \
})

static inline struct xr_pmic_regulator_desc *find_desc(int id)
{
	u8 i;

	if ((id < MIN_PMIC_REGL_ID) || (id > MAX_PMIC_REGL_ID))
		return NULL;

	for (i = 0; i < XR_MPMIC_REGULATORS_CNT; i++) {
		if (xr_mpmic_regulators[i].id == id)
			return &xr_mpmic_regulators[i];
	}

	return NULL;
}

static inline int xr_regulator_is_enabled(__maybe_unused void *spmi_hdl, int id)
{
	u8 data = 0;
	int is_enabled;
	const struct xr_pmic_regulator_desc* desc;

	desc = find_desc(id);
	if (!desc)
		return XR_PMIC_ERR_INVALID;

	if (XR_SPMI_READ(spmi_hdl, desc->pwr_off, &data))
		return XR_PMIC_ERR_SPMI;

	is_enabled = (data & PWR_EN_RO_MASK) ? 1 : 0;

	return is_enabled;
}

static inline int xr_regulator_enable(__maybe_unused void *spmi_hdl, int id, int enable)
{
	u8 data;
	const struct xr_pmic_regulator_desc* desc;

	desc = find_desc(id);
	if (!desc)
		return XR_PMIC_ERR_INVALID;

	data = enable ? PWR_EN_WR_MASK : 0;
	if (XR_SPMI_WRITE(spmi_hdl, desc->pwr_off, data))
		return XR_PMIC_ERR_SPMI;

	if (enable && desc->enable_delay)
		XR_SPMI_UDELAY(desc->enable_delay);

	return XR_PMIC_SUCC;
}

static inline int xr_regulator_get_voltage(__maybe_unused void *spmi_hdl, int id, u16 *mv)
{
	const struct xr_pmic_regulator_desc* desc;
	u8 data;
	u16 get_mv;

	desc = find_desc(id);
	if (!desc)
		return XR_PMIC_ERR_INVALID;

	data = desc->reg_val_min;
	if (XR_SPMI_READ(spmi_hdl, desc->vol_rd_off, &data))
		return XR_PMIC_ERR_SPMI;

	get_mv = (data - desc->reg_val_min) * desc->vol_step + desc->vol_min;

	*mv = get_mv;

	return XR_PMIC_SUCC;
}

static inline int xr_regulator_set_voltage(__maybe_unused void *spmi_hdl, int id, u16 mv)
{
	const struct xr_pmic_regulator_desc* desc;
	u8 data;
	u16 old_mv;
	u16 ramp_delay_us = 0;
	int ret;

	desc = find_desc(id);
	if (!desc)
		return XR_PMIC_ERR_INVALID;

	if ((mv < desc->vol_min) || (mv > desc->vol_max))
		return XR_PMIC_ERR_INVALID;

	ret = xr_regulator_get_voltage(spmi_hdl, id, &old_mv);
	if (ret != XR_PMIC_SUCC)
		return ret;

	data = (u8)(((mv - desc->vol_min) + desc->vol_step / 2) / desc->vol_step);

	if (XR_SPMI_WRITE(spmi_hdl, desc->vol_wr_off, data + desc->reg_val_min))
		return XR_PMIC_ERR_SPMI;
	if (id == MPMIC_BUCK2) {

		if (XR_SPMI_WRITE(spmi_hdl, SPMIS_SUBSYS_VRID3_NML, data + desc->reg_val_min))
			return XR_PMIC_ERR_SPMI;
		if (XR_SPMI_WRITE(spmi_hdl, SPMIS_SUBSYS_VRID3_LP0, data + desc->reg_val_min))
			return XR_PMIC_ERR_SPMI;
	}

	if (desc->ramp_speed) {
		u16 delta_mv = (mv > old_mv) ? (mv - old_mv) : (old_mv - mv);

		ramp_delay_us = delta_mv / desc->ramp_speed;
	}
	ramp_delay_us += desc->ramp_end_delay;
	if (ramp_delay_us)
		XR_SPMI_UDELAY(ramp_delay_us);

	return XR_PMIC_SUCC;
}

__maybe_unused static inline int xr_regulator_is_sec(int id)
{
	const struct xr_pmic_regulator_desc* desc;

	desc = find_desc(id);
	if (!desc)
		return XR_PMIC_ERR_INVALID;

	return desc->is_sec;
}

__maybe_unused
static inline int xr_regulator_get_mode(__maybe_unused void *spmi_hdl, int id, u16 *mode)
{
	const struct xr_pmic_regulator_desc* desc;

	desc = find_desc(id);
	if (!desc)
		return XR_PMIC_ERR_INVALID;

	*mode = XR_REGULATOR_MODE_NORMAL;

	return XR_PMIC_SUCC;
}

__maybe_unused
static inline int xr_regulator_set_mode(__maybe_unused void *spmi_hdl, int id, u16 mode)
{
	UNUSED(spmi_hdl);
	UNUSED(id);
	UNUSED(mode);

	return XR_PMIC_SUCC;
}

#endif
