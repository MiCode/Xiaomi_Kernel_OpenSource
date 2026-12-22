// SPDX-License-Identifier: GPL-2.0
/*
 * xr-usb-smmu-config.c - usb smmu config
 *
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#include "xr-usb-smmu-config.h"
#include "xr-usb-core.h"
#include "xr-usb-plat.h"
#include <linux/reset-controller.h>
#include <linux/property.h>
#include <dt-bindings/xring/xr-usb-reset.h>

struct xr_usb_smmu {
	struct reset_controller_dev rcdev;
	unsigned int smmu_bypass : 1;
	unsigned int smmu_configured : 1;
};

static int xr_usb_dwc3_reset_assert(struct reset_controller_dev *rcdev,
				    unsigned long id)
{
	int ret = 0;
	struct device *dev = rcdev->dev;
	struct xring_usb *xr_usb = dev_get_drvdata(dev);
	struct xr_usb_smmu *smmu_data = xr_usb->smmu_data;

	if (!smmu_data->smmu_bypass) {
		ret = xr_usb_plat_smmu_config(xr_usb->plat, xr_usb, false);
		if (ret)
			dev_err(dev, "failed to deconfig smmu\n");
		else
			smmu_data->smmu_configured = false;
	}

	return ret;
}

static int xr_usb_dwc3_reset_deassert(struct reset_controller_dev *rcdev,
				      unsigned long id)
{
	int ret = 0;
	struct device *dev = rcdev->dev;
	struct xring_usb *xr_usb = dev_get_drvdata(dev);
	struct xr_usb_smmu *smmu_data = xr_usb->smmu_data;

	if (!smmu_data->smmu_bypass) {
		ret = xr_usb_plat_smmu_config(xr_usb->plat, xr_usb, true);
		if (ret)
			dev_err(dev, "failed to config smmu\n");
		else
			smmu_data->smmu_configured = true;
	}

	return ret;
}

static int xr_usb_dwc3_reset_status(struct reset_controller_dev *rcdev,
				    unsigned long id)
{
	return 0;
}

const struct reset_control_ops xr_usb_dwc3_reset_ops = {
	.assert = xr_usb_dwc3_reset_assert,
	.deassert = xr_usb_dwc3_reset_deassert,
	.status = xr_usb_dwc3_reset_status,
};

int xr_usb_smmu_init(struct xring_usb *xr_usb)
{
	struct xr_usb_smmu *smmu_data = NULL;
	struct device *dev = NULL;

	if (!xr_usb) {
		pr_err("xr_usb is NULL\n");
		return -EINVAL;
	}

	dev = xr_usb->dev;
	smmu_data = devm_kzalloc(dev, sizeof(*smmu_data), GFP_KERNEL);
	if (!smmu_data)
		return -ENOMEM;

	smmu_data->smmu_bypass = device_property_read_bool(dev, "smmu_bypass");
	if (smmu_data->smmu_bypass)
		dev_info(xr_usb->dev, "usb smmu bypass\n");

	smmu_data->rcdev.owner = THIS_MODULE;
	smmu_data->rcdev.ops = &xr_usb_dwc3_reset_ops;
	smmu_data->rcdev.of_node = dev->of_node;
	smmu_data->rcdev.nr_resets = DWC3_IDX_MAX;
	smmu_data->rcdev.dev = dev;
	smmu_data->smmu_configured = false;

	xr_usb->smmu_data = smmu_data;

	return devm_reset_controller_register(dev, &smmu_data->rcdev);
}

void xr_usb_smmu_exit(struct xring_usb *xr_usb)
{
	if (!xr_usb) {
		pr_err("xr_usb is NULL\n");
		return;
	}

	if (xr_usb->smmu_data) {
		if (xr_usb->smmu_data->smmu_configured)
			dev_err(xr_usb->dev, "smmu exit but smmu still configured\n");
	}

	xr_usb->smmu_data = NULL;
}
