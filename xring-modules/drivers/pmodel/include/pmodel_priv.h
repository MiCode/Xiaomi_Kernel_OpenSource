/* SPDX-License-Identifier: GPL-2.0-or-later */
/**
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#ifndef __PMODEL_PRIV_H__
#define __PMODEL_PRIV_H__

#include <linux/device.h>
#include <linux/cdev.h>
#include <linux/mutex.h>
#include <soc/xring/vote_mng.h>
#include <soc/xring/pmodel_common.h>

#define PMODEL_DESC_MAX_LEN	32

#define INVALID_DPM_CH		0xffffffff

struct pmodel_rpc_dev {
	uint32_t dst_id;
	struct vote_mng *vmng;
};

struct pmodel_chan_data {
	uint8_t dpm_ch;
	uint8_t pmhub_ch;
	const char *name;
	struct pmodel_dpm_dev *parent;
	struct kobject kobj;
};

struct pmhub_dev {
	uint32_t chan_num;
	struct pmodel_chan_data *chans;
	struct pmodel_rpc_dev rpc_dev;
};

struct plat_ops {
	int (*pmhub_read_pwr_sum)(void __iomem *base, int chann, uint64_t *dpwr_sum, uint64_t *spwr_sum);
	int (*pmhub_read_maddr)(void __iomem *base, uint64_t *maddr);
	int (*ddr_read_power)(void __iomem *base, uint32_t *power);
	int (*ddr_read_frame_data)(void __iomem *base, uint32_t *buff, int i_sz, int *o_sz);
};

struct pmodel_pcd_dev {
	int pcd_id;
	char name[PMODEL_DESC_MAX_LEN];
	struct pmodel_dpm_dev *parent;
	struct kobject kobj;

	struct kobject tpwr_didt_kobj;
	struct kobject base_cfg_kobj;
	struct kobject dfx_kobj;
};

struct pmodel_dpm_dev {
	const char *name;

	uint32_t chan_num;
	uint32_t *chan_ids;

	uint32_t pcd_num;
	struct pmodel_pcd_dev *pcd_devs;

	struct pmodel_data *pmodel;

	struct kset *dpm_kset;
	struct kset *pcd_kset;
	struct kobject kobj;
	struct device dev;

	struct pmodel_rpc_dev rpc_dev;
};

struct pmodel_ctrl_device {
	dma_addr_t pa;
	void *va;
	size_t size;
	uint32_t offline_mode;
	struct mutex mode_sw_lock;

	dev_t devno;
	struct device dev;
	struct cdev cdev;
	struct kobject state_kobj;
};

struct pmodel_data {
	bool inited;
	struct class *class;
	struct device *plat_dev;

	void __iomem *hub_regs;
	void __iomem *ddr_regs;

	uint32_t vmng_num;
	struct vote_mng **vmngs;

	uint32_t dpm_num;
	struct pmodel_dpm_dev *dpm_devices;

	struct pmodel_ctrl_device pmodel_ctrl;
	struct pmhub_dev pmhub;
};

#define to_wrap_data(d) container_of(d, struct wrap_data, dev)
#define hub_dev_to_pmodel_data(d) container_of(d, struct pmodel_data, hub_dev)
#define ddr_dev_to_pmodel_data(d) container_of(d, struct pmodel_data, ddr_dev)

int xr_pmodel_cooling_init(void);
void xr_pmodel_cooling_exit(void);

extern struct plat_ops plat_ops_v1_0;

void pmodel_ctrl_device_register(struct pmodel_data *data);
void pmodel_ctrl_device_unregister(struct pmodel_data *data);

struct pmodel_dpm_dev *pmodel_get_dpm_dev(struct pmodel_data *data, const char *name);

#endif /* __PMODEL_PRIV_H__ */
