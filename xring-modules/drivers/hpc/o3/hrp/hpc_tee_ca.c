// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (C) 2015, Linaro Limited
 * Copyright (C) 2021 XiaoMi, Inc.
 * Copyright (C) 2022-2026 XiaoMi, Inc.
 */
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/version.h>
#if (LINUX_VERSION_MAJOR < 6 || \
	(LINUX_VERSION_MAJOR == 6 && LINUX_VERSION_PATCHLEVEL < 6))
#include <linux/tee_drv.h>
#else
#include <tee_drv.h>
#endif
#include <linux/uuid.h>

#include "hpc_tee_ca.h"
#include "hpc_internal.h"
#include <linux/dma-heap.h>
#include <soc/xring/xr_dmabuf_helper.h>

struct hpc_tee_device {
	struct tee_context *ctx;
	struct tee_shm *xr_shm;
	u32 size;
	u32 session;
};

static struct hpc_tee_device g_htdev;

static int mitee_ctx_match(struct tee_ioctl_version_data *ver, const void *data)
{
	if (ver->impl_id == TEE_IMPL_ID_OPTEE)
		return 1;
	else
		return 0;
}

int hree_ca_boot(int boot_flag)
{
	struct hpc_tee_device *htdev = &g_htdev;
	struct tee_ioctl_invoke_arg inv_arg = {0};
	struct tee_param param[4] = {0};
	int ret;

	inv_arg.func = TA_CMD_HPC_BOOT;
	inv_arg.session = htdev->session;
	inv_arg.num_params = 4;

	param[0].attr = TEE_IOCTL_PARAM_ATTR_TYPE_MEMREF_INPUT;
	param[0].u.memref.shm = htdev->xr_shm;
	param[0].u.memref.size = htdev->size;
	param[0].u.memref.shm_offs = 0;

	param[1].attr = TEE_IOCTL_PARAM_ATTR_TYPE_VALUE_INPUT;
	param[1].u.value.a = boot_flag;
	ret = tee_client_invoke_func(htdev->ctx, &inv_arg, param);
	if ((ret < 0) || (inv_arg.ret != 0)) {
		hpcerr("i_func error: %x, %x, %x\n", ret, inv_arg.ret, inv_arg.ret_origin);
		ret = -ENODEV;
	}
	return ret;
}

int hree_ca_shutdown(void)
{
	struct hpc_tee_device *htdev = &g_htdev;
	struct tee_ioctl_invoke_arg inv_arg = {0};
	struct tee_param param[4] = {0};
	int ret = 0;

	inv_arg.func = TA_CMD_HPC_SHUTDOWN;
	inv_arg.session = htdev->session;
	inv_arg.num_params = 4;

	ret = tee_client_invoke_func(htdev->ctx, &inv_arg, param);
	if ((ret < 0) || (inv_arg.ret != 0)) {
		hpcerr("i_func error: %x, %x, %x\n", ret, inv_arg.ret, inv_arg.ret_origin);
		return -EINVAL;
	}
	return ret;
}

int hree_ca_load_aonfw(struct hpc_aon_device *hadev)
{
	struct hpc_tee_device *htdev = &g_htdev;
	struct tee_ioctl_invoke_arg inv_arg = {0};
	struct tee_param param[4] = {0};
	int ret;

	inv_arg.func = TA_CMD_HPC_LOAD_AONFW;
	inv_arg.session = htdev->session;
	inv_arg.num_params = 4;

	if (!hadev->imgshm_va) {
		hpcerr("hadev->imgshm_va is null\n");
		return -ENOMEM;
	}

	hadev->imgshm_tee = tee_shm_register(htdev->ctx, (unsigned long)hadev->imgshm_va,
			hadev->imgshm_size, TEE_SHM_DMA_BUF | TEE_SHM_KERNEL_MAPPED);
	if (IS_ERR(hadev->imgshm_tee)) {
		hpcerr("tee shm register failed\n");
		return -ENOMEM;
	}

	param[0].attr = TEE_IOCTL_PARAM_ATTR_TYPE_MEMREF_INPUT;
	param[0].u.memref.shm = hadev->imgshm_tee;
	param[0].u.memref.size = hadev->imgshm_size;
	param[0].u.memref.shm_offs = 0;
	param[1].attr = TEE_IOCTL_PARAM_ATTR_TYPE_VALUE_INPUT;
	param[1].u.value.a = hadev->imgsrc_sfd;
	param[1].u.value.b = hadev->imgdst_sfd;
	param[2].attr = TEE_IOCTL_PARAM_ATTR_TYPE_VALUE_INPUT;
	param[2].u.value.a = hadev->imgrun_sfd;
	param[2].u.value.b = hadev->cipherimg_size;
	ret = tee_client_invoke_func(htdev->ctx, &inv_arg, param);
	if ((ret < 0) || (inv_arg.ret != 0)) {
		hpcerr("i_func error: %x, %x, %x\n", ret, inv_arg.ret, inv_arg.ret_origin);
		ret = -ENODEV;
	}
	if (hadev->imgshm_tee) {
		tee_shm_free(hadev->imgshm_tee);
		hadev->imgshm_tee = NULL;
	}

	return ret;
}

static int hree_ca_probe(struct hpc_tee_device *htdev,
		struct hpc_mem_info *mem, u32 size)
{
	struct tee_ioctl_open_session_arg sess_arg = {0};
	int ret;

	htdev->ctx = tee_client_open_context(NULL, mitee_ctx_match, NULL, NULL);
	if (IS_ERR(htdev->ctx)) {
		hpcerr("tee_client_open_context error\n");
		return -ENODEV;
	}
	export_uuid(sess_arg.uuid, &UUID_INIT(0x8aaaf201, 0x2480, 0x0000, 0xab, 0xe2, 0x00, 0x02, 0xa5, 0xd5, 0xc5, 0x18));
	sess_arg.clnt_login = TEE_IOCTL_LOGIN_REE_KERNEL;
	sess_arg.num_params = 0;

	ret = tee_client_open_session(htdev->ctx, &sess_arg, NULL);
	if ((ret < 0) || (sess_arg.ret != 0)) {
		hpcerr("tee_client_open_session error: %x, %x\n", ret, sess_arg.ret);
		tee_client_close_context(htdev->ctx);
		htdev->ctx = NULL;
		return -EINVAL;
	}

	htdev->session = sess_arg.session;

	htdev->xr_shm = tee_shm_register(htdev->ctx, (unsigned long)mem, size,
			TEE_SHM_DMA_BUF | TEE_SHM_KERNEL_MAPPED);
	if (IS_ERR(htdev->xr_shm)) {
		hpcerr("tee shm register failed\n");
		(void)tee_client_close_session(htdev->ctx, htdev->session);
		tee_client_close_context(htdev->ctx);
		return -ENOMEM;
	}
	htdev->size = size;
	return 0;
}

static int hree_ca_remove(struct hpc_tee_device *htdev)
{
	int ret;

	ret = tee_client_close_session(htdev->ctx, htdev->session);
	if (ret != 0) {
		hpcerr("close session failed, %d\n", ret);
		return ret;
	}

	tee_client_close_context(htdev->ctx);
	htdev->ctx = NULL;
	return ret;
}

int hree_ca_init(struct hpc_mem_info *mem, u32 size)
{
	struct hpc_tee_device *htdev = &g_htdev;

	return hree_ca_probe(htdev, mem, size);
}

int hree_ca_exit(void)
{
	struct hpc_tee_device *htdev = &g_htdev;

	return hree_ca_remove(htdev);
}
