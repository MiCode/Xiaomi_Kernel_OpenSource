/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *  <liangpan@xiaomi.com>
 */
#ifndef XRISP_LDO_COM_H
#define XRISP_LDO_COM_H

#include <linux/of_device.h>
#include <linux/of_gpio.h>
#include <linux/gpio.h>
#include <linux/version.h>
#include <linux/pinctrl/consumer.h>
#include <linux/regulator/driver.h>
#include <linux/regulator/machine.h>
#include <linux/regulator/of_regulator.h>
#include <linux/regulator/consumer.h>
#include <linux/regmap.h>
#include <linux/debugfs.h>

#define UV_PER_MV             1000
#define REGULATOR_NUM_MAX     7

#if KERNEL_VERSION(6, 18, 0) <= LINUX_VERSION_CODE
/* copy from 6.12, we use  gpio and label */
struct gpio {
	unsigned int	gpio;
	unsigned long	flags;
	const char	*label;
};
#endif

struct chip_gpio_info {
	struct gpio  *gpio_tbl;
	int          gpio_tbl_size;
	uint32_t     *gpio_req_tbl;
	int          gpio_req_tbl_size;
	uint32_t     *pin_share_tbl;
	int          pin_share_tbl_size;
};

struct chip_ldox_ops {
	int (*regval_to_voltage)(void *data, uint32_t val, uint32_t *uV);
	int (*voltage_to_regval)(void *data, uint32_t uV, uint32_t *val);
	void (*voltage_map)(void *data);
};

struct chip_ldox_info {
	uint32_t enable_bit;
	uint32_t enable_mask;
};

struct chip_power_setting {
	char seq_name[32];
	uint32_t seq_type;
	uint32_t seq_delay;
	uint32_t seq_val;
};

struct chip_spec_data {
	uint32_t id_addr;
	uint32_t id_val;
	uint32_t max_addr;
	uint32_t max_val;
	uint32_t ldol_min_volt_uv;
	uint32_t ldol_max_volt_uv;
	uint32_t ldol_step_uv;
	uint32_t ldol_min_volt_val;
	uint32_t ldol_max_volt_val;
	uint32_t ldoh_min_volt_uv;
	uint32_t ldoh_max_volt_uv;
	uint32_t ldoh_step_uv;
	uint32_t ldoh_min_volt_val;
	uint32_t ldoh_max_volt_val;
	uint32_t enable_reg;
	struct chip_ldox_info ldox_info[REGULATOR_NUM_MAX];
	struct chip_ldox_ops *ops;
	void (*ldo_irq_process)(void *data);
	void (*ldo_irq_mask_config)(void *data);
	uint32_t pu_count;
	struct chip_power_setting *pu_settings;
	uint32_t pd_count;
	struct chip_power_setting *pd_settings;
};

struct chip_regulator_desc {
	void *chip;
	const char *regulator_name;
	struct regulator *regulator_handle;
	uint32_t addr;
	uint32_t id;
	struct regulator_init_data *initdata;
	struct regulator_desc desc;
	struct chip_ldox_ops *ops;
};

struct chip_data {
	struct device *dev;
	struct i2c_client *client;
	const char *name;
	struct pinctrl *pinctrl;
	struct pinctrl_state *pin_active;
	struct pinctrl_state *pin_suspend;
	struct chip_gpio_info gpio_info;
	struct gpio_desc *irq_gpiod;
	int irq;
	struct regmap *rmap;
	uint32_t rgltr_num;
	struct chip_regulator_desc rgltr[REGULATOR_NUM_MAX];
	struct dentry *debugfs_dir;
	struct chip_spec_data *spec_data;
	uint32_t reg_addr;
	bool suspended;
};

int xrisp_ldo_probe(struct i2c_client *client,
	struct chip_spec_data *spec_data, const struct regmap_config *config);
void xrisp_ldo_remove(struct i2c_client *client);

extern const struct dev_pm_ops xrisp_ldo_pm_ops;

#endif /* XRISP_LDO_COM_H */
