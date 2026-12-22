// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2023-2025 XRing Technologies Co., Ltd.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */
#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/MemoryAllocationLib.h>
#include "SmmuDxe.h"
#include "dpu_mmu.h"
#include "dpu_log.h"
#include "dpu_hw_dmmu_tbu_ops.h"
#include "dpu_hw_mmu_top_ops.h"
#include "litexdm.h"

static SMMU_DEVICE *Smmu = NULL;
static EFI_SMMU_DXE_PROTOCOL *SmmuProtocol = NULL;

static int g_dpu_dmmu_en = 0;
enum dpu_smmu_mode g_dpu_smmu_en_mode = DPU_SMMU_MODE_GLOBAL_BYPASS;

static uint64_t dpu_smmu_global_bypass(void)
{
	EFI_STATUS Status;

	Status = gBS->LocateProtocol (
				&gEfiSmmuDxeProtocolGuid,
				NULL,
				(VOID **)&SmmuProtocol
				);
	if (EFI_ERROR(Status)) {
		DPU_ERROR("SMMU protocol locate failed!\n");
		Status = -EFI_ABORTED;
		goto err;
	}

	Status = SmmuProtocol->SmmuTcuPowerOn(SMMU_DPU_SUBSYS);
	if (Status) {
		DPU_ERROR("Smmu tcu power on failed!\n");
		Status = -EFI_ABORTED;
		goto err;
	}

	for (int i = TBU0; i <= TBU6; i++) {
		Status = SmmuProtocol->SmmuTbuPowerOn(SMMU_DPU_SUBSYS, i);
		if (Status) {
			DPU_ERROR("Smmu tbu%d power on failed!\n", i);
			Status = -EFI_ABORTED;
			goto err;
		}
	}

	SmmuProtocol->SmmuGetDevice(&Smmu, SMMU_DPU_SUBSYS);
	SmmuProtocol->SmmuSetGlobalBypass(SmmuProtocol, Smmu);

err:
	DPU_INFO("-\n");
	return Status;
}

static uint64_t dpu_smmu_global_bypass_deinit(void)
{
	EFI_STATUS Status;

	if (!SmmuProtocol) {
		DPU_ERROR("SmmuProtocol is nullptr!\n");
		Status = -EFI_ABORTED;
		goto err;
	}

	for (int i = TBU0; i <= TBU6; i++) {
		Status = SmmuProtocol->SmmuTbuPowerOff(SMMU_DPU_SUBSYS, i);
		if (Status) {
			DPU_ERROR("Smmu tbu%d power off failed!\n", i);
			Status = -EFI_ABORTED;
			goto err;
		}
	}

	Status = SmmuProtocol->SmmuTcuPowerOff(SMMU_DPU_SUBSYS);
	if (Status) {
		DPU_ERROR("Smmu tcu power off failed!\n");
		Status = -EFI_ABORTED;
	}

err:
	DPU_INFO("-\n");
	return Status;
}

uint64_t dpu_mmu_init(void)
{
	struct mmu_top_param param = {0};
	EFI_STATUS Status = EFI_SUCCESS;

	DPU_INFO("dmmu_en:%d, smmu_mode:%d\n", g_dpu_dmmu_en, g_dpu_smmu_en_mode);

	param.dmmu_en = g_dpu_dmmu_en;
	param.smmu_en_mode = g_dpu_smmu_en_mode;
	dpu_hw_mmu_top_init(&param, 0);
	dpu_hw_mmu_top_init(&param, 1);
	dpu_hw_mmu_top_init(&param, 2);

	dpu_hw_smmu_irq_ctrl(true);

	switch (g_dpu_smmu_en_mode) {
		case DPU_SMMU_MODE_TBU_BYPASS:
			break;
		case DPU_SMMU_MODE_GLOBAL_BYPASS:
			Status = dpu_smmu_global_bypass();
			break;
		default:
			DPU_ERROR("Smmu mode error!\n");
			Status = -EFI_UNSUPPORTED;
			break;
	}
	return Status;
}

uint64_t dpu_mmu_deinit(void)
{
	EFI_STATUS Status = EFI_SUCCESS;

	switch (g_dpu_smmu_en_mode){
		case DPU_SMMU_MODE_TBU_BYPASS:
			break;
		case DPU_SMMU_MODE_GLOBAL_BYPASS:
			Status = dpu_smmu_global_bypass_deinit();
			break;
		default:
			DPU_ERROR("Smmu mode error!\n");
			Status = -EFI_UNSUPPORTED;
			break;
	}
	return Status;
}

void dpu_mmu_tbu_bypass(struct dpu_hw_blk *hw)
{
	struct framebuffer_info fb_info = {0};

	DPU_DEBUG("+\n");

	dpu_mem_set(&fb_info, 0, sizeof(fb_info));

	fb_info.dmmu_en = g_dpu_dmmu_en;
	fb_info.smmu_en_mode = g_dpu_smmu_en_mode;
	fb_info.master_type = MODULE_LEFT_RDMA;
	dpu_mmu_tbu_config(hw, &fb_info);

	DPU_DEBUG("-\n");
}