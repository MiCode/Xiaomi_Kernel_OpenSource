// SPDX-License-Identifier: GPL-2.0
/*
 * xr-usbdp-subsys.c - Vote mechanism for common configurations
 *	                 of the USB and DP modules
 *
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#include "xr-usbdp-subsys.h"
#include "xr-usb-plat.h"

static inline bool is_valid_voter(enum xr_usbdp_voter voter)
{
	return (voter >= VOTER_MAX ? false : true);
}

static int usbdp_glb_config_vote(struct xring_usb *xr_usb,
				 enum xr_usbdp_voter voter)
{
	int ret;

	if (!xr_usb)
		return -ENOENT;

	if (xr_usb->is_fpga)
		return 0;

	if (!is_valid_voter(voter)) {
		dev_err(xr_usb->dev, "voter is invalid\n");
		return -EINVAL;
	}

	mutex_lock(&xr_usb->vote_mutex);
	if (xr_usb->vote_status > 0) {
		if (xr_usb->vote_status & BIT(voter))
			dev_warn(xr_usb->dev, "voter%d has voted\n", voter);
		xr_usb->vote_status |= BIT(voter);
		mutex_unlock(&xr_usb->vote_mutex);
		return 0;
	}

	xr_usb->vote_status |= BIT(voter);

	ret = xr_usb_plat_global_setting(xr_usb->plat, xr_usb, true);
	if (ret)
		dev_err(xr_usb->dev, "global setting enable failed\n");

	mutex_unlock(&xr_usb->vote_mutex);

	return 0;
}

static int usbdp_glb_config_unvote(struct xring_usb *xr_usb,
				   enum xr_usbdp_voter voter)
{
	int ret;

	if (!xr_usb)
		return -ENOENT;

	if (xr_usb->is_fpga)
		return 0;

	if (!is_valid_voter(voter)) {
		dev_err(xr_usb->dev, "voter is invalid\n");
		return -EINVAL;
	}

	mutex_lock(&xr_usb->vote_mutex);
	if (!(xr_usb->vote_status & BIT(voter)))
		dev_warn(xr_usb->dev,
		"voter%d has unvoted or never vote\n", voter);
	xr_usb->vote_status &= ~BIT(voter);
	if (xr_usb->vote_status > 0) {
		mutex_unlock(&xr_usb->vote_mutex);
		return 0;
	}

	ret = xr_usb_plat_global_setting(xr_usb->plat, xr_usb, false);
	if (ret)
		dev_err(xr_usb->dev, "global setting disable failed\n");

	mutex_unlock(&xr_usb->vote_mutex);

	return ret;
}

static const struct usbdp_vote_ops xr_usbdp_vote_ops = {
	.vote = usbdp_glb_config_vote,
	.unvote = usbdp_glb_config_unvote,
};

int xr_usbdp_subsys_init(struct xring_usb *xr_usb)
{
	if (!xr_usb) {
		pr_err("xr_usb is NULL\n");
		return -EINVAL;
	}

	xr_usb->vote_ops = &xr_usbdp_vote_ops;
	xr_usb->vote_status = 0;
	mutex_init(&xr_usb->vote_mutex);

	return 0;
}

void xr_usbdp_subsys_exit(struct xring_usb *xr_usb)
{
	if (!xr_usb) {
		pr_err("xr_usb is NULL\n");
		return;
	}

	if (xr_usb->vote_status != 0)
		dev_err(xr_usb->dev, "exit but vote_status not 0\n");

	xr_usb->vote_ops = NULL;
	xr_usb->vote_status = 0;
}
