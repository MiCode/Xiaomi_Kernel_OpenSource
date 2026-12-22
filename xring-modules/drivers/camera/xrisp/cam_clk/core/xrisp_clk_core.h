/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
 */

#ifndef XRISP_CLK_CORE_H
#define XRISP_CLK_CORE_H

struct xrisp_clk_info_t {
	const char *clk_name;
	unsigned int clk_rate;
	unsigned int clk_enable;
	struct clk *clk_p;
};

struct xrisp_clk_data {
	struct device *dev;
	const char *name;
	int clk_num;
	struct xrisp_clk_info_t *clk_info;
};

struct xrisp_clk_init_data {
	int clk_id;
	const char *type_name;
	int clk_num;
	const char **clk_name_arr;
};

extern struct xrisp_clk_data *xrisp_clk_priv_p;
extern struct xrisp_clk_init_data clk_init_data[];
extern const int clk_init_data_size;

int xrisp_clk_init_priv_data(struct xrisp_clk_data *priv, struct device *dev, int clk_num,
			const char *type_name, const char **clk_name_arr);
void xrisp_clk_release_devs(struct xrisp_clk_data *priv);
int xrisp_clk_enable(struct xrisp_clk_data *priv, uint64_t mask);
void xrisp_clk_disable(struct xrisp_clk_data *priv, uint64_t mask);
uint64_t xrisp_clk_get_stats(struct xrisp_clk_data *priv);
// int xrisp_clk_set_rate_by_mask(struct xrisp_clk_data *priv, uint64_t mask, unsigned int rate_index);
// int xrisp_clk_enable_init_rate(struct xrisp_clk_data *priv, uint64_t mask, unsigned int rate_index);
int xrisp_clk_set_rate(struct xrisp_clk_data *priv, int ch, unsigned int rate);
unsigned int xrisp_clk_get_rate(struct xrisp_clk_data *priv, int ch);
void xrisp_clk_deinit_clk(struct xrisp_clk_data *priv, int ch, unsigned int rate);

int clk_debugfs_init(struct xrisp_clk_data *priv);
void clk_debugfs_exit(void);

#endif
