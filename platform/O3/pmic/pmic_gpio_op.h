/* SPDX-License-Identifier: GPL-2.0-or-later */

#ifndef __PMIC_GPIO_OP_H__
#define __PMIC_GPIO_OP_H__

#include "intf_proc.h"

enum xr_pmic_gpio_id {
	XR_PMIC_GPIO_0 = 0,
	XR_PMIC_GPIO_1,
	XR_PMIC_GPIO_2,
	XR_PMIC_GPIO_3,
	XR_PMIC_GPIO_4,
	XR_PMIC_GPIO_5,
	XR_PMIC_GPIO_6,
	XR_PMIC_GPIO_7,
	XR_PMIC_GPIO_8,
	XR_PMIC_GPIO_9,
	XR_PMIC_GPIO_COUNT,
};

struct xr_pmic_gpio_desc {
	u8 id;

	u16 dir_reg;
	u16 out_val_reg;
	u16 io_stat_reg;
	u8  dir_bitmask;
	u8  out_val_bitmask;
	u8  io_statmask;
};

#define XR_PMIC_GPIO_SUCC        0
#define XR_PMIC_GPIO_ERR_INVALID -1
#define XR_PMIC_GPIO_ERR_SPMI    -2
#define GPIO_IS_HIGH_LEVEL       1
#define GPIO_IS_LOW_LEVEL        0

#define XR_PMIC_GPIO_DESC(_id, _dir_reg, _val_reg, _stat_reg) {\
	.id = XR_PMIC_GPIO_##_id, \
	.dir_reg = INTF_PROC_INTF_##_dir_reg, \
	.io_stat_reg = INTF_PROC_INTF_##_stat_reg, \
	.dir_bitmask = INTF_PROC_INTF_##_dir_reg##_SW_GPIO##_id##_DIRECT_MASK, \
	.out_val_reg = INTF_PROC_INTF_##_val_reg, \
	.out_val_bitmask = INTF_PROC_INTF_##_val_reg##_SW_GPIO##_id##_VAL_MASK, \
	.io_statmask = INTF_PROC_INTF_##_stat_reg##_INTF_IO_GPIO##_id##_STAT_MASK\
}

#define XR_GPIO_0_INFO	XR_PMIC_GPIO_DESC(0, GPIO_CFG1, GPIO_CFG3, IO_STAT1)
#define XR_GPIO_1_INFO	XR_PMIC_GPIO_DESC(1, GPIO_CFG1, GPIO_CFG3, IO_STAT1)
#define XR_GPIO_2_INFO	XR_PMIC_GPIO_DESC(2, GPIO_CFG1, GPIO_CFG3, IO_STAT1)
#define XR_GPIO_3_INFO	XR_PMIC_GPIO_DESC(3, GPIO_CFG1, GPIO_CFG4, IO_STAT1)
#define XR_GPIO_4_INFO	XR_PMIC_GPIO_DESC(4, GPIO_CFG1, GPIO_CFG4, IO_STAT1)
#define XR_GPIO_5_INFO	XR_PMIC_GPIO_DESC(5, GPIO_CFG1, GPIO_CFG4, IO_STAT1)
#define XR_GPIO_6_INFO	XR_PMIC_GPIO_DESC(6, GPIO_CFG1, GPIO_CFG4, IO_STAT1)
#define XR_GPIO_8_INFO	XR_PMIC_GPIO_DESC(8, GPIO_CFG2, GPIO_CFG5, IO_STAT0)
#define XR_GPIO_9_INFO	XR_PMIC_GPIO_DESC(9, GPIO_CFG2, GPIO_CFG5, IO_STAT0)

#ifndef XR_AVAILABLE_PMIC_GPIOS
#define XR_AVAILABLE_PMIC_GPIOS {\
	XR_GPIO_8_INFO, \
}
#endif

static struct xr_pmic_gpio_desc xr_pmic_gpios[] = XR_AVAILABLE_PMIC_GPIOS;

static inline struct xr_pmic_gpio_desc *find_gpio_desc(enum xr_pmic_gpio_id id)
{
	u8 i;
	int pmic_desc_arr_size = sizeof(xr_pmic_gpios) / sizeof(xr_pmic_gpios[0]);

	if ((id < 0) || (id >= XR_PMIC_GPIO_COUNT))
		return NULL;

	for (i = 0; i < pmic_desc_arr_size; i++) {
		if (xr_pmic_gpios[i].id == id)
			return &xr_pmic_gpios[i];
	}

	return NULL;
}

static inline int _xr_pmic_gpio_get_value(enum xr_pmic_gpio_id gpio, u8 *io_stat)
{
	const struct xr_pmic_gpio_desc *gpio_desc;
	u8 rd_data = 0;

	if (io_stat == NULL)
		return XR_PMIC_GPIO_ERR_INVALID;

	gpio_desc = find_gpio_desc(gpio);
	if (!gpio_desc)
		return XR_PMIC_GPIO_ERR_INVALID;

	if (XR_SPMI_READ(NULL, gpio_desc->io_stat_reg, &rd_data))
		return XR_PMIC_GPIO_ERR_SPMI;

	rd_data = rd_data & (gpio_desc->io_statmask);
	if (rd_data)
		*io_stat = GPIO_IS_HIGH_LEVEL;
	else
		*io_stat = GPIO_IS_LOW_LEVEL;

	return XR_PMIC_GPIO_SUCC;
}

static inline int _xr_pmic_gpio_set_value(enum xr_pmic_gpio_id gpio, int value)
{
	const struct xr_pmic_gpio_desc *gpio_desc;
	u8 rd_data;
	u8 reg_val;

	gpio_desc = find_gpio_desc(gpio);
	if (!gpio_desc)
		return XR_PMIC_GPIO_ERR_INVALID;

	if (XR_SPMI_READ(NULL, gpio_desc->out_val_reg, &rd_data))
		return XR_PMIC_GPIO_ERR_SPMI;

	if (!!value)
		reg_val = rd_data | gpio_desc->out_val_bitmask;
	else
		reg_val = rd_data & ~(gpio_desc->out_val_bitmask);

	if(XR_SPMI_WRITE(NULL, gpio_desc->out_val_reg, reg_val))
		return XR_PMIC_GPIO_ERR_SPMI;

	return XR_PMIC_GPIO_SUCC;
}

static int _xr_pmic_gpio_direction_output(enum xr_pmic_gpio_id gpio, int value)
{
	const struct xr_pmic_gpio_desc *gpio_desc;
	u8 rd_data;
	u8 reg_val;
	int ret;

	gpio_desc = find_gpio_desc(gpio);
	if (!gpio_desc)
		return XR_PMIC_GPIO_ERR_INVALID;

	ret = _xr_pmic_gpio_set_value(gpio, value);
	if (ret != XR_PMIC_GPIO_SUCC)
		return ret;

	if (XR_SPMI_READ(NULL, gpio_desc->dir_reg, &rd_data))
		return XR_PMIC_GPIO_ERR_SPMI;

	reg_val = rd_data | gpio_desc->dir_bitmask;

	if(XR_SPMI_WRITE(NULL, gpio_desc->dir_reg, reg_val))
		return XR_PMIC_GPIO_ERR_SPMI;

	return XR_PMIC_GPIO_SUCC;
}

#endif
