// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 */

#include <linux/module.h>
#include <linux/version.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>
#include "xr_bob_regulator.h"
#include "xr_regulator_internal.h"
#include "soc/xring/xsp_ffa.h"
#include <linux/arm-smccc.h>

#define REGULATOR_SEC_OP_IN_XSP 1

#if REGULATOR_SEC_OP_IN_XSP
int xr_regulator_ffa_direct_message(struct device *dev, unsigned long fid,
		unsigned long id, unsigned long para, unsigned long *data)
{
	struct xsp_ffa_msg msg;
	int ret;

	memset(&msg, 0, sizeof(msg));

	msg.fid = fid;
	msg.data0 = id;
	msg.data1 = para;

	ret = xrsp_ffa_direct_message(&msg);
	if (ret != 0) {
		dev_err(dev, "ffa message failed, ret = %d\n", ret);
		return -EINVAL;
	}

	if (msg.ret != 0) {
		dev_err(dev, "%s: error: ret = %#lx, id = %lu\n", __func__, msg.ret, id);
		return -EINVAL;
	}

	if (data != NULL)
		*data = msg.data1;

	return 0;
}

#else
int xr_regulator_ffa_direct_message(struct device *dev, unsigned long fid,
		unsigned long id, unsigned long para, unsigned long *data)
{
	struct arm_smccc_res smc_res;

	memset(&smc_res, 0, sizeof(smc_res));
	arm_smccc_smc(fid, id, para, 0, 0, 0, 0, 0, &smc_res);
	if (smc_res.a0) {
		dev_err(dev, "smc message failed, id:%lu, error code: %lu\n", id, smc_res.a0);
		return -EINVAL;
	}

	if (data != NULL)
		*data = smc_res.a1;

	return 0;
}
#endif


static int xr_regulator_init(void)
{
	int ret;

	ret = xr_regulator_platform_init();
	if (ret) {
		pr_err("xring_regulator_platform_init fail, ret=%d\n", ret);
		return ret;
	}

	ret = xring_regulator_ip_init();
	if (ret) {
		pr_err("xring_regulator_ip_init fail, ret=%d\n", ret);
		goto err_ip;
	}

	ret = xring_regulator_bob_init();
	if (ret) {
		pr_err("xring_regulator_bob_init fail, ret=%d\n", ret);
		goto err_bob;
	}

	ret = xring_regulator_pmic_init();
	if (ret) {
		pr_err("xring_regulator_pmic_init fail, ret=%d\n", ret);
		goto err_pmic;
	}

	ret = xring_regulator_virt_init();
	if (ret) {
		pr_err("xring_regulator_virt_init fail, ret=%d\n", ret);
		goto err_virt;
	}

	return 0;

err_virt:
	xring_regulator_pmic_exit();
err_pmic:
	xring_regulator_bob_exit();
err_bob:
	xring_regulator_ip_exit();
err_ip:
	xr_regulator_platform_deinit();
	return ret;
}

static void xr_regulator_exit(void)
{
	xring_regulator_virt_exit();
	xring_regulator_pmic_exit();

	xring_regulator_bob_exit();

	xring_regulator_ip_exit();

	xr_regulator_platform_deinit();
}

module_init(xr_regulator_init);

module_exit(xr_regulator_exit);

MODULE_DESCRIPTION("X-Ring PMIC/IP/Buckboost Regulator Driver");
MODULE_LICENSE("GPL v2");
MODULE_SOFTDEP("pre: xring_i2c");
MODULE_SOFTDEP("pre: xr_timestamp");
