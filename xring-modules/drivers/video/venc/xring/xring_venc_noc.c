// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#include <linux/device.h>
#include "xring/xring_venc_noc.h"
#include "xring/xring_venc_log.h"
#include "xring/xring_venc_dev.h"
#include "plat/include/xring_venc_noc_plat.h"
#include "plat/include/xring_venc_platform_wrapper.h"
#include "xr_noc.h"

static enum noc_bus_ops_ret xring_venc_noc_exception_callback(void *data)
{
	struct device *dev = (struct device *)data;
	struct xring_venc_dev *enc_dev = NULL;
	vcmd_mgr_t *vcmd_mgr = NULL;
	struct hantrovcmd_dev *dev_ctx = NULL;
	struct xring_venc_dump_regs *dump_regs;
	struct xring_venc_noc_parse_ops *noc_parse_ops = NULL;
	struct xring_venc_noc_parse parse_info;
	unsigned long flags;
	int i;

	if (!dev) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "dev is NULL.\n");
		return NOC_CB_FAIL;
	}

	enc_dev = dev_get_drvdata(dev);
	if (!enc_dev) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "dev get drvdata is NULL!\n");
		return NOC_CB_FAIL;
	}

	if (!enc_dev->noc_mgr) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "noc_mgr is NULL!\n");
		return NOC_CB_FAIL;
	}

	if (!enc_dev->noc_mgr->noc_parse_ops) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "noc_parse_ops is NULL!\n");
		return NOC_CB_FAIL;
	}

	noc_parse_ops = enc_dev->noc_mgr->noc_parse_ops;
	parse_info.regs = enc_dev->noc_mgr->noc_reg_va;
	if (!parse_info.regs) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "noc_reg_va is NULL!\n");
		return NOC_CB_FAIL;
	}

	vcmd_mgr = (vcmd_mgr_t *)enc_dev->priv_data;
	if (!vcmd_mgr) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "dev get vcmd_mgr is NULL!\n");
		return NOC_CB_FAIL;
	}

	xring_venc_klog(XRING_LOGLVL_WARNING, "process\n");

	dump_regs = kmalloc(sizeof(*dump_regs), GFP_ATOMIC);
	if (!dump_regs) {
		xring_venc_klog(XRING_LOGLVL_ERROR, "Failed to alloc dump_regs.\n");
		return NOC_CB_FAIL;
	}

	parse_info.errcode = NOC_CB_FAIL;
	for (i = 0; i < vcmd_mgr->subsys_num; i++) {
		dev_ctx = &vcmd_mgr->dev_ctx[i];
		spin_lock_irqsave(dev_ctx->spinlock, flags);
		if (dev_ctx->state == VCMD_STATE_POWER_OFF) {
			spin_unlock_irqrestore(dev_ctx->spinlock, flags);
			xring_venc_klog(XRING_LOGLVL_WARNING, "venc already power off, skip\n");
			kfree(dump_regs);
			return NOC_CB_BYPASS;
		}

		if (noc_parse_ops->get_errlog_regs)
			noc_parse_ops->get_errlog_regs(&parse_info);

		if (noc_parse_ops->get_errcode)
			noc_parse_ops->get_errcode(&parse_info);

		if (noc_parse_ops->clr_err_reg)
			noc_parse_ops->clr_err_reg(&parse_info);

		get_brief_regs(dev_ctx, DUMP_STATE_REG | DUMP_BASE_INFO, dump_regs);
		spin_unlock_irqrestore(dev_ctx->spinlock, flags);

		// print errlog
		if (noc_parse_ops->print_errlog)
			noc_parse_ops->print_errlog(&parse_info);

		print_brief_regs(dev_ctx, dump_regs);
	}
	xring_venc_klog(XRING_LOGLVL_WARNING, "done\n");

	kfree(dump_regs);
	return parse_info.errcode;
}

static int xring_venc_noc_bus_init(void *__venc_dev)
{
	int ret = -1;
	void __iomem *regs = NULL;
	struct xring_venc_dev *venc_dev = (struct xring_venc_dev *)__venc_dev;
	struct noc_bus_ops *noc_callback_ops = NULL;
	u32 noc_bus_num = 0XFFFF;

	if (!venc_dev) {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "venc_dev is NULL.\n");
		return -EINVAL;
	}

	venc_dev->noc_mgr = kzalloc(sizeof(struct xring_venc_noc_mgr), GFP_KERNEL);
	if (!venc_dev->noc_mgr) {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "Failed to alloc venc noc mgr.\n");
		return -ENOMEM;
	}

	noc_callback_ops = kzalloc(sizeof(struct noc_bus_ops), GFP_KERNEL);
	if (!noc_callback_ops) {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "Failed to alloc venc noc ops.\n");
		return -ENOMEM;
	}

	noc_callback_ops->cb = xring_venc_noc_exception_callback;
	noc_callback_ops->data = (void *)venc_dev->dev;

	venc_dev->noc_mgr->noc_callback_ops = (void *)noc_callback_ops;
	venc_dev->noc_mgr->noc_parse_ops = &g_venc_noc_parse_ops;

	if (!venc_dev->noc_mgr->noc_parse_ops->parse_noc_dts) {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "venc does not support parsing noc.\n");
		return -EINVAL;
	}

	ret = venc_dev->noc_mgr->noc_parse_ops->parse_noc_dts(&regs, &noc_bus_num);
	if (ret || !regs) {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "Failed to parse noc dts, ret %d.\n", ret);
		return -EINVAL;
	}

	venc_dev->noc_mgr->noc_reg_va = regs;
	venc_dev->noc_mgr->noc_bus_num = noc_bus_num;

	ret = noc_bus_register_ops(noc_bus_num, noc_callback_ops);
	if (ret) {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "Failed to register venc noc bus, ret %d.\n", ret);
		return ret;
	}

	return 0;
}

static void xring_venc_noc_bus_deinit(void *__venc_dev)
{
	struct xring_venc_dev *venc_dev = (struct xring_venc_dev *)__venc_dev;

	if (!venc_dev) {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "venc_dev is NULL.\n");
		return;
	}

	if (!venc_dev->noc_mgr) {
		xring_venc_init_klog(XRING_LOGLVL_ERROR, "noc_mgr is NULL.\n");
		return;
	}

	noc_bus_unregister_ops(venc_dev->noc_mgr->noc_bus_num);

	if (venc_dev->noc_mgr->noc_reg_va) {
		iounmap(venc_dev->noc_mgr->noc_reg_va);
		venc_dev->noc_mgr->noc_reg_va = NULL;
	}

	kfree(venc_dev->noc_mgr->noc_callback_ops);
	venc_dev->noc_mgr->noc_callback_ops = NULL;

	kfree(venc_dev->noc_mgr);
	venc_dev->noc_mgr = NULL;
}

struct xring_venc_noc_ops xring_venc_noc_ops = {
	.noc_init = xring_venc_noc_bus_init,
	.noc_deinit = xring_venc_noc_bus_deinit,
};
