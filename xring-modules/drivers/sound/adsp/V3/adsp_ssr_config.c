// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2016-2021, The Linux Foundation. All rights reserved.
 */

#include <linux/vmalloc.h>
#include <linux/clk.h>
#include <linux/delay.h>
#include <linux/gpio.h>
#include <linux/of_gpio.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/io.h>
#include <linux/module.h>
#include <linux/input.h>
#include <linux/interrupt.h>
#include <linux/of_device.h>
#include <linux/of.h>
#include <linux/of_irq.h>
#include <linux/proc_fs.h>
#include <linux/workqueue.h>
#include <linux/mutex.h>
#include <soc/xring/ipc/xr_rproc.h>
#include <soc/xring/ipc/xr_ipc_prot.h>
#include <dt-bindings/xring/platform-specific/ipc_resource.h>
#include <dt-bindings/xring/platform-specific/ipc_tags_lpctrl_ap.h>
#include <dt-bindings/xring/platform-specific/dfx_memory_layout.h>
#include "adsp_boot_driver.h"
#include "adsp_ssr_driver.h"
#include "xr-acore.h"
#include "xr-audio-ipc.h"
#include "xr-audio-log.h"
#include "xr-audio-mailbox.h"
#include "xr-common-ctrl.h"
#include "xrisp_edr_common.h"

static struct adsp_mdr_item adsp_mdr_talbe[] = {
	{.core = 0, .except_excause = 0, .mdr_exception_type = MODID_ADSP_0_ILLEGAL_INSTRUCTION},
	{.core = 0, .except_excause = 2, .mdr_exception_type = MODID_ADSP_0_FETCH_ERR},
	{.core = 0, .except_excause = 3, .mdr_exception_type = MODID_ADSP_0_LOAD_ERR},
	{.core = 0, .except_excause = 6, .mdr_exception_type = MODID_ADSP_0_DIVIDE_BY_ZERO},
	{.core = 0, .except_excause = 7, .mdr_exception_type = MODID_ADSP_0_ILLEGAL_NEXT_PC_VALUE},
	{.core = 0, .except_excause = 9, .mdr_exception_type = MODID_ADSP_0_UNALIGNED_LOAD},
	{.core = 0, .except_excause = 20, .mdr_exception_type = MODID_ADSP_0_MEM_NOT_FETCH},
	{.core = 0, .except_excause = 28, .mdr_exception_type = MODID_ADSP_0_MEM_NOT_LOAD},
	{.core = 0, .except_excause = 29, .mdr_exception_type = MODID_ADSP_0_MEM_NOT_STORE},
	{.core = 0, .except_excause = 32, .mdr_exception_type = MODID_ADSP_0_WRITE_ERR},
	{.core = 0, .except_excause = 33, .mdr_exception_type = MODID_ADSP_0_WDT},
	{.core = 0, .except_excause = 34, .mdr_exception_type = MODID_ADSP_0_IPC_TIMEOUT},
	{.core = 0, .except_excause = 35, .mdr_exception_type = MODID_ADSP_0_VOTEMSG_ERROR},
	{.core = 0, .except_excause = 36, .mdr_exception_type = MODID_ADSP_0_ERROR_BRANCH},
	{.core = 0, .except_excause = 37, .mdr_exception_type = MODID_ADSP_0_STACK_OVERFLOW},
	{.core = 0, .except_excause = 39, .mdr_exception_type = MODID_ADSP_NNE_INFER_ERROR},
	{.core = 0, .except_excause = 40, .mdr_exception_type = MODID_ADSP_NNE_INFER_TIMEOUT},
	{.core = 1, .except_excause = 0, .mdr_exception_type = MODID_ADSP_1_ILLEGAL_INSTRUCTION},
	{.core = 1, .except_excause = 2, .mdr_exception_type = MODID_ADSP_1_FETCH_ERR},
	{.core = 1, .except_excause = 3, .mdr_exception_type = MODID_ADSP_1_LOAD_ERR},
	{.core = 1, .except_excause = 6, .mdr_exception_type = MODID_ADSP_1_DIVIDE_BY_ZERO},
	{.core = 1, .except_excause = 7, .mdr_exception_type = MODID_ADSP_1_ILLEGAL_NEXT_PC_VALUE},
	{.core = 1, .except_excause = 9, .mdr_exception_type = MODID_ADSP_1_UNALIGNED_LOAD},
	{.core = 1, .except_excause = 20, .mdr_exception_type = MODID_ADSP_1_MEM_NOT_FETCH},
	{.core = 1, .except_excause = 28, .mdr_exception_type = MODID_ADSP_1_MEM_NOT_LOAD},
	{.core = 1, .except_excause = 29, .mdr_exception_type = MODID_ADSP_1_MEM_NOT_STORE},
	{.core = 1, .except_excause = 32, .mdr_exception_type = MODID_ADSP_1_WRITE_ERR},
	{.core = 1, .except_excause = 33, .mdr_exception_type = MODID_ADSP_1_WDT},
	{.core = 1, .except_excause = 34, .mdr_exception_type = MODID_ADSP_1_IPC_TIMEOUT},
	{.core = 1, .except_excause = 35, .mdr_exception_type = MODID_ADSP_1_VOTEMSG_ERROR},
	{.core = 1, .except_excause = 36, .mdr_exception_type = MODID_ADSP_1_ERROR_BRANCH},
	{.core = 1, .except_excause = 37, .mdr_exception_type = MODID_ADSP_1_STACK_OVERFLOW},
};

static uint32_t get_adsp_mdr_num_by_type(int core, int subtype)
{
	int table_size = 0;
	int i = 0;

	if ((core != 0) && (core != 1)) {
		AUD_LOG_ERR(AUD_DSP, "adsp core only support 0 or 1, cur core %d", core);
		return 0;
	}

	table_size = sizeof(adsp_mdr_talbe) / sizeof(struct adsp_mdr_item);
	for (i = 0; i < table_size; i++) {
		if ((adsp_mdr_talbe[i].core == core) && (adsp_mdr_talbe[i].except_excause == subtype))
			return adsp_mdr_talbe[i].mdr_exception_type;
	}

	return (core == 0) ? MODID_ADSP_0_OTHER : MODID_ADSP_1_OTHER;
}


static void adsp_clear_mark_reg(void)
{
	unsigned int adsp_mark_reg;
	struct xr_adsp_ssr_dev *adsp_ssr_device = NULL;

	adsp_ssr_device = get_adsp_ssr_dev();
	if (adsp_ssr_device == NULL) {
		AUD_LOG_ERR(AUD_DSP, "adsp ssr device is null");
		return;
	}

	adsp_mark_reg = adsp_reg_read32(adsp_ssr_device->adsp_mark_reg);
	adsp_mark_reg &= ~1;
	adsp_reg_write32(adsp_ssr_device->adsp_mark_reg, adsp_mark_reg);
}

int adsp_reset(int core, int subtype)
{
	uint32_t modid_adsp_exception = 0;
	struct xr_adsp_ssr_dev *adsp_ssr_device = NULL;

	adsp_ssr_device = get_adsp_ssr_dev();
	if (adsp_ssr_device == NULL) {
		AUD_LOG_ERR(AUD_DSP, "adsp ssr device is null");
		return 0;
	}

	if (adsp_ssr_device->adsp_reset_process == true)
		return 0;

	modid_adsp_exception = get_adsp_mdr_num_by_type(core, subtype);
	if (modid_adsp_exception == 0) {
		AUD_LOG_ERR(AUD_DSP, "get modid failed, core = %d, subtype = %d", core, subtype);
		return 0;
	}

	adsp_ssr_device->adsp_reset_process = true;
	adsp_ssr_device->core = core;
	/* trigger adsp reset */
	mdr_system_error(modid_adsp_exception, 0, 0);

	return 0;
}

static void adsp_reset_func_dual(void)
{
	int ret;
	int index = 0;
	int adsp_a_flag;
	int adsp_power_status;
	int lpcore_notify = 1;
	struct xr_adsp_ssr_dev *adsp_ssr_device = NULL;

	adsp_ssr_device = get_adsp_ssr_dev();
	if (adsp_ssr_device == NULL) {
		AUD_LOG_ERR(AUD_DSP, "adsp ssr device is null");
		return;
	}

	AUD_LOG_INFO(AUD_DSP, "adsp reset dual work start");

	/* 1. adsp poweroff */
	mutex_lock(&adsp_ssr_device->power_dump_mutex);
	adsp_power_status = get_adsp_power_status();
	if (adsp_power_status == true) {
		ret = adsp_poweroff();
		if (ret < 0) {
			AUD_LOG_ERR(AUD_DSP, "acpu vote off adsp failed, ret = %d", ret);
			mutex_unlock(&adsp_ssr_device->power_dump_mutex);
			return;
		}
	}

	/* 2. send ipc to lpcore */
	ret = ap_ipc_send_sync(IPC_VC_PERI_NS_AP_LP_COMMON0, TAG_LP_AUDIO_RST, 0,
		&lpcore_notify, sizeof(int));
	if (ret < 0) {
		AUD_LOG_ERR(AUD_DSP, "send ipc msg to lpcore failed");
		mutex_unlock(&adsp_ssr_device->power_dump_mutex);
		return;
	}

	/* 3. wait lpcore reset done */
	index = 0;
	adsp_a_flag = adsp_reg_read32(adsp_ssr_device->adsp_mark_reg) & 0x1;  /* 0x1 the first bit*/
	while (!adsp_a_flag) {
		usleep_range(1000, 2000);
		index++;
		/* 0x1 the first bit */
		adsp_a_flag = adsp_reg_read32(adsp_ssr_device->adsp_mark_reg) & 0x1;
		if (index >= 50) {
			AUD_LOG_ERR(AUD_DSP, "lpcore not response adsp reset request");
			mutex_unlock(&adsp_ssr_device->power_dump_mutex);
			return;
		}
	}

	/* 4. clear adsp_mark_reg */
	adsp_clear_mark_reg();

	/* 5. clear adsp power status */
	adsp_reg_write32(adsp_ssr_device->audsys_power_state, 0x0);

	/* 6. poweron adsp */
	if (adsp_power_status == true) {
		ret = adsp_poweron();
		if (ret < 0) {
			AUD_LOG_ERR(AUD_DSP, "acpu vote on adsp failed, please notice this problem");
			mutex_unlock(&adsp_ssr_device->power_dump_mutex);
			return;
		}
	}

	mutex_unlock(&adsp_ssr_device->power_dump_mutex);

	AUD_LOG_INFO(AUD_DSP, "adsp reset dual work finish");
	msleep(ADSP_RESET_WAIT_TIME);
}

void mdr_adsp_reset(u32 modid, u32 etype, u64 coreid, void *data)
{
	AUD_LOG_INFO(AUD_DSP, "mdr adsp reset enter");
	struct xr_adsp_ssr_dev *adsp_ssr_device = NULL;

	adsp_ssr_device = get_adsp_ssr_dev();
	if (adsp_ssr_device == NULL) {
		AUD_LOG_ERR(AUD_DSP, "adsp ssr device is null");
		return;
	}

	if (adsp_ssr_device->reset_switch) {
		adsp_ssr_pre_recovery();
		adsp_reset_func_dual();
		adsp_ssr_post_recovery();
	}

	AUD_LOG_INFO(AUD_DSP, "mdr adsp reset exit");
}

void mdr_adsp_dump(u32 modid, u32 etype, u64 coreid, char *log_path,
				pfn_cb_dump_done pfn_cb, void *data)

{
	int ret;
	void *log_addr = NULL;
	void *mdr_addr = NULL;

	AUD_LOG_INFO(AUD_DSP, "mdr adsp dump enter");

	mdr_addr = ioremap_wc(DFX_MEM_AUDIO_ADDR, DFX_MEM_AUDIO_SIZE);
	log_addr = ioremap_wc(PHONE_DSP_CORE0_UNCACHELOG_ADDR, DSP_UNCACHELOG_SIZE);

	memset(mdr_addr, 0, DFX_MEM_AUDIO_SIZE);
	memcpy(mdr_addr, log_addr, DSP_UNCACHELOG_SIZE);

	ret = edr_drv_submit_api_sync(XRING_S_AUDIO, AUDIO_PANIC, EDR_LOGCAT, log_path);
	if (ret < 0)
		AUD_LOG_ERR(AUD_DSP, "catch logcat failed.");
	else
		AUD_LOG_INFO(AUD_DSP, "catch logcat success.");

	AUD_LOG_INFO(AUD_DSP, "mdr adsp dump exit");
}

irqreturn_t adsp_wdt_timeout_inr_handler(int irq, void *dev_id)
{
	struct xr_adsp_ssr_dev *adsp_ssr_device = NULL;

	AUD_LOG_DBG(AUD_DSP, "acpu receive wdt timeout intr from adsp irq = %d", irq);

	adsp_ssr_device = get_adsp_ssr_dev();
	if (adsp_ssr_device == NULL) {
		AUD_LOG_ERR(AUD_CORE, "adsp ssr device is null");
		return -EFAULT;
	}

	if ((adsp_ssr_device->adsp_wdt_pause_reg == NULL) ||
		(adsp_ssr_device->adsp_wdt_clear_reg == NULL)) {
		AUD_LOG_INFO(AUD_CORE, "adsp wdt reg not mmap");
		return 0;
	}

	adsp_reg_write32(adsp_ssr_device->adsp_wdt_pause_reg, 0xC000);
	adsp_reg_write32(adsp_ssr_device->adsp_wdt_clear_reg, 0xC000);

	return IRQ_HANDLED;
}
static int adsp_phone_dump(char __user *buf, int core_id)
{
	void *ddr_addr = NULL;
	void *tcm_addr = NULL;
	int ddr_size = 0;
	int tcm_size = 0;
	int dump_size = 0;
	int i;
	struct {
		unsigned long mem;
		int size;
	} core1_ddr[] = {
		{ PHONE_DSP_CORE1_DDR0_MEM, PHONE_DSP_CORE1_DDR0_SIZE },
		{ PHONE_DSP_CORE1_DDR1_MEM, PHONE_DSP_CORE1_DDR1_SIZE },
		{ PHONE_DSP_CORE1_DDR2_MEM, PHONE_DSP_CORE1_DDR2_SIZE },
		{ PHONE_DSP_CORE1_DDR3_MEM, PHONE_DSP_CORE1_DDR3_SIZE },
	};

	AUD_LOG_INFO(AUD_DSP, "enter");
	if (core_id == 0) {
		ddr_addr = ioremap_wc(PHONE_DSP_CORE0_DDR_MEM, PHONE_DSP_CORE0_DDR_SIZE);
		tcm_addr = ioremap_wc(PHONE_DSP_CORE0_TCM_MEM, PHONE_DSP_CORE0_TCM_SIZE);
		ddr_size = PHONE_DSP_CORE0_DDR_SIZE;
		tcm_size = PHONE_DSP_CORE0_TCM_SIZE;
	} else {
		tcm_addr = ioremap_wc(PHONE_DSP_CORE1_TCM_MEM, PHONE_DSP_CORE1_TCM_SIZE);
		tcm_size = PHONE_DSP_CORE1_TCM_SIZE;

		/* dump core1 ddr in 4 segments */
		for (i = 0; i < ARRAY_SIZE(core1_ddr); i++) {
			ddr_addr = ioremap_wc(core1_ddr[i].mem, core1_ddr[i].size);
			if (ddr_addr) {
				if (copy_to_user(buf + dump_size, ddr_addr, core1_ddr[i].size)) {
					AUD_LOG_ERR(AUD_DSP, "copy core1 ddr%d to user failed", i);
					iounmap(ddr_addr);
					return 0;
				}
				dump_size += core1_ddr[i].size;
				iounmap(ddr_addr);
			}
		}

		if (tcm_addr) {
			if (copy_to_user(buf + dump_size, tcm_addr, tcm_size)) {
				AUD_LOG_ERR(AUD_DSP, "copy tcm to user failed");
				iounmap(tcm_addr);
				return 0;
			}
			dump_size += tcm_size;
			iounmap(tcm_addr);
		}

		AUD_LOG_INFO(AUD_DSP, "exit");
		return dump_size;
	}

	if (ddr_addr) {
		if (copy_to_user(buf, ddr_addr, ddr_size)) {
			AUD_LOG_ERR(AUD_DSP, "copy ddr to user failed");
			return 0;
		}
		dump_size += ddr_size;
	}

	if (tcm_addr) {
		if (copy_to_user(buf + dump_size, tcm_addr, tcm_size)) {
			AUD_LOG_ERR(AUD_DSP, "copy tcm to user failed");
			return 0;
		}
		dump_size += tcm_size;
	}

	if (ddr_addr)
		iounmap(ddr_addr);

	if (tcm_addr)
		iounmap(tcm_addr);

	AUD_LOG_INFO(AUD_DSP, "exit");
	return dump_size;
}

ssize_t adsp_dump_read(struct file *file, char __user *buf, size_t size, loff_t *ppos)
{
	struct xr_adsp_ssr_dev *adsp_ssr_device = NULL;
	unsigned int audsys_power_status;
	int core_id;
	int adsp_power_status;
	int dump_size = 0;

	AUD_LOG_INFO(AUD_DSP, "enter, size %zu", size);

	if (buf == NULL) {
		AUD_LOG_ERR(AUD_DSP, "buf is null");
		return 0;
	}

	adsp_ssr_device = get_adsp_ssr_dev();
	if (adsp_ssr_device == NULL) {
		AUD_LOG_ERR(AUD_CORE, "adsp ssr device is null");
		return -EFAULT;
	}
	core_id = adsp_ssr_device->core;

	adsp_reg_write32(adsp_ssr_device->acpu2adsp_interupt_lock_reg, 0x1);

	mutex_lock(&adsp_ssr_device->power_dump_mutex);

	adsp_power_status = get_adsp_power_status();
	if (adsp_power_status == false) {
		AUD_LOG_ERR(AUD_DSP, "adsp is poweroff cannot dump\n");
		mutex_unlock(&adsp_ssr_device->power_dump_mutex);
		return 0;
	}

	audsys_power_status = get_audsys_power_status();
	if ((audsys_power_status != AUDSYS_POWERON_STATE) &&
		(audsys_power_status != AUDSYS_PREPARE_POWERDOWN)) {
		AUD_LOG_ERR(AUD_DSP, "adsp sys is poweroff cannot dump\n");
		mutex_unlock(&adsp_ssr_device->power_dump_mutex);
		return 0;
	}

	dump_size = adsp_phone_dump(buf, core_id);
	mutex_unlock(&adsp_ssr_device->power_dump_mutex);

	AUD_LOG_INFO(AUD_DSP, "exit");

	return dump_size;
}

int adsp_send_debug_intr_reset(void)
{
	struct xr_adsp_ssr_dev *adsp_ssr_device = NULL;
	unsigned int audsys_power_status;

	adsp_ssr_device = get_adsp_ssr_dev();
	if (adsp_ssr_device == NULL) {
		AUD_LOG_ERR(AUD_CORE, "adsp ssr device is null");
		return -EFAULT;
	}

	if (adsp_ssr_device->adsp_reset_process == true) {
		AUD_LOG_INFO(AUD_DSP, "adsp in exception process, do not inject repeate");
		return 0;
	}

	adsp_reg_write32(adsp_ssr_device->acpu2adsp_interupt_lock_reg, 0x1);

	audsys_power_status = get_audsys_power_status();
	if ((audsys_power_status != AUDSYS_POWERON_STATE) &&
		(audsys_power_status != AUDSYS_PREPARE_POWERDOWN)) {
		AUD_LOG_ERR(AUD_DSP, "adsp sys is poweroff cannot send debug to adsp core0\n");
		return 0;
	}

	adsp_reg_write32(adsp_ssr_device->adsp_0_debug_intr_trigger_reg,
		AUDIO_SYS_M_INTR_FROM_ACPU_VALUE);

	AUD_LOG_INFO(AUD_DSP, "send debug intr to core0");

	msleep(1000);

	adsp_reset(0, ADSP_ASSERT_SUBTYPE_IPC_TIMEOUT);

	return 0;
}

int adsp_core0_wdt_exception_injection(void)
{
	int ret;
	struct xring_aud_msg adsp_wdt_except_inject_msg = {0};
	struct xr_adsp_ssr_dev *adsp_ssr_device = NULL;
	int *adsp_core = NULL;

	adsp_ssr_device = get_adsp_ssr_dev();
	if (adsp_ssr_device == NULL) {
		AUD_LOG_ERR(AUD_CORE, "adsp ssr device is null");
		return 0;
	}

	if (adsp_ssr_device->adsp_reset_process == true) {
		AUD_LOG_INFO(AUD_DSP, "adsp in exception process, do not inject repeate");
		return 0;
	}

	adsp_core = (int *)&adsp_wdt_except_inject_msg.data[0];
	*adsp_core = 0;

	adsp_wdt_except_inject_msg.header.scene_id = (uint8_t)ADSP_SCENE_NONE;
	adsp_wdt_except_inject_msg.header.ins_id = 0;
	adsp_wdt_except_inject_msg.header.cmd_id = ADSP_DEBUG_CTRL;
	adsp_wdt_except_inject_msg.header.func_id = ADSP_DEBUG_CTRL_ASK_DSP_WDT;
	adsp_wdt_except_inject_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(int);
	adsp_wdt_except_inject_msg.header.result = 0;

	ret = adsp_ssr_device->ssr_ipc->ops->send(adsp_ssr_device->ssr_ipc,
		(unsigned int *)&adsp_wdt_except_inject_msg, adsp_wdt_except_inject_msg.header.len);

	AUD_LOG_INFO(AUD_DSP, "trigger adsp wdt exception to core0");
	return 0;
}

int adsp_core0_panic_exception_injection(void)
{
	int ret;
	struct xring_aud_msg adsp_panic_except_inject_msg = {0};
	struct xr_adsp_ssr_dev *adsp_ssr_device = NULL;
	int *adsp_core = NULL;

	adsp_ssr_device = get_adsp_ssr_dev();
	if (adsp_ssr_device == NULL) {
		AUD_LOG_ERR(AUD_CORE, "adsp ssr device is null");
		return 0;
	}

	if (adsp_ssr_device->adsp_reset_process == true) {
		AUD_LOG_INFO(AUD_DSP, "adsp in exception process, do not inject repeate");
		return 0;
	}

	adsp_core = (int *)&adsp_panic_except_inject_msg.data[0];
	*adsp_core = 0;

	adsp_panic_except_inject_msg.header.scene_id = (uint8_t)ADSP_SCENE_NONE;
	adsp_panic_except_inject_msg.header.ins_id = 0;
	adsp_panic_except_inject_msg.header.cmd_id = ADSP_DEBUG_CTRL;
	adsp_panic_except_inject_msg.header.func_id = ADSP_DEBUG_CTRL_ASK_DSP_ASSERT;
	adsp_panic_except_inject_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(int);
	adsp_panic_except_inject_msg.header.result = 0;

	ret = adsp_ssr_device->ssr_ipc->ops->send(adsp_ssr_device->ssr_ipc,
		(unsigned int *)&adsp_panic_except_inject_msg, adsp_panic_except_inject_msg.header.len);

	AUD_LOG_INFO(AUD_DSP, "trigger adsp panic exception to core0");
	return 0;
}

int adsp_core1_send_debug_intr_reset(void)
{
	struct xr_adsp_ssr_dev *adsp_ssr_device = NULL;
	struct xring_aud_msg adsp_poweron_core1_msg = {0};
	unsigned int audsys_power_status;

	adsp_ssr_device = get_adsp_ssr_dev();
	if (adsp_ssr_device == NULL) {
		AUD_LOG_ERR(AUD_CORE, "adsp ssr device is null");
		return -EFAULT;
	}

	if (adsp_ssr_device->adsp_reset_process == true) {
		AUD_LOG_INFO(AUD_DSP, "adsp in exception process, do not inject repeate");
		return 0;
	}

	adsp_reg_write32(adsp_ssr_device->acpu2adsp_interupt_lock_reg, 0x1);

	audsys_power_status = get_audsys_power_status();
	if ((audsys_power_status != AUDSYS_POWERON_STATE) &&
		(audsys_power_status != AUDSYS_PREPARE_POWERDOWN)) {
		AUD_LOG_ERR(AUD_DSP, "adsp sys is poweroff cannot send debug to adsp core1\n");
		return 0;
	}

	adsp_poweron_core1_msg.header.scene_id = (uint8_t)ADSP_SCENE_NONE;
	adsp_poweron_core1_msg.header.ins_id = 0;
	adsp_poweron_core1_msg.header.cmd_id = ADSP_SYS_CTRL;
	adsp_poweron_core1_msg.header.func_id = ADSP_SYS_CTRL_POWERON_CORE1;
	adsp_poweron_core1_msg.header.len = sizeof(struct xring_aud_msg_header);
	adsp_poweron_core1_msg.header.result = 0;

	adsp_ssr_device->ssr_ipc->ops->send(adsp_ssr_device->ssr_ipc,
		(unsigned int *)&adsp_poweron_core1_msg, adsp_poweron_core1_msg.header.len);

	msleep(1000);

	adsp_reg_write32(adsp_ssr_device->adsp_1_debug_intr_trigger_reg,
		AUDIO_SYS_M_INTR_FROM_ACPU_VALUE);

	AUD_LOG_INFO(AUD_DSP, "send debug intr to core1");

	return 0;
}

int adsp_core1_wdt_exception_injection(void)
{
	int ret;
	struct xring_aud_msg adsp_wdt_except_inject_msg = {0};
	struct xr_adsp_ssr_dev *adsp_ssr_device = NULL;
	int *adsp_core = NULL;

	adsp_ssr_device = get_adsp_ssr_dev();
	if (adsp_ssr_device == NULL) {
		AUD_LOG_ERR(AUD_CORE, "adsp ssr device is null");
		return 0;
	}

	if (adsp_ssr_device->adsp_reset_process == true) {
		AUD_LOG_INFO(AUD_DSP, "adsp in exception process, do not inject repeate");
		return 0;
	}

	adsp_core = (int *)&adsp_wdt_except_inject_msg.data[0];
	*adsp_core = 1;

	adsp_wdt_except_inject_msg.header.scene_id = (uint8_t)ADSP_SCENE_NONE;
	adsp_wdt_except_inject_msg.header.ins_id = 0;
	adsp_wdt_except_inject_msg.header.cmd_id = ADSP_DEBUG_CTRL;
	adsp_wdt_except_inject_msg.header.func_id = ADSP_DEBUG_CTRL_ASK_DSP_WDT;
	adsp_wdt_except_inject_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(int);
	adsp_wdt_except_inject_msg.header.result = 0;

	ret = adsp_ssr_device->ssr_ipc->ops->send(adsp_ssr_device->ssr_ipc,
		(unsigned int *)&adsp_wdt_except_inject_msg, adsp_wdt_except_inject_msg.header.len);

	AUD_LOG_INFO(AUD_DSP, "trigger adsp wdt exception to core1");
	return 0;
}

int adsp_core1_panic_exception_injection(void)
{
	int ret;
	struct xring_aud_msg adsp_panic_except_inject_msg = {0};
	struct xr_adsp_ssr_dev *adsp_ssr_device = NULL;
	int *adsp_core = NULL;

	adsp_ssr_device = get_adsp_ssr_dev();
	if (adsp_ssr_device == NULL) {
		AUD_LOG_ERR(AUD_CORE, "adsp ssr device is null");
		return 0;
	}

	if (adsp_ssr_device->adsp_reset_process == true) {
		AUD_LOG_INFO(AUD_DSP, "adsp in exception process, do not inject repeate");
		return 0;
	}

	adsp_core = (int *)&adsp_panic_except_inject_msg.data[0];
	*adsp_core = 1;

	adsp_panic_except_inject_msg.header.scene_id = (uint8_t)ADSP_SCENE_NONE;
	adsp_panic_except_inject_msg.header.ins_id = 0;
	adsp_panic_except_inject_msg.header.cmd_id = ADSP_DEBUG_CTRL;
	adsp_panic_except_inject_msg.header.func_id = ADSP_DEBUG_CTRL_ASK_DSP_ASSERT;
	adsp_panic_except_inject_msg.header.len = sizeof(struct xring_aud_msg_header) + sizeof(int);
	adsp_panic_except_inject_msg.header.result = 0;

	ret = adsp_ssr_device->ssr_ipc->ops->send(adsp_ssr_device->ssr_ipc,
		(unsigned int *)&adsp_panic_except_inject_msg, adsp_panic_except_inject_msg.header.len);

	AUD_LOG_INFO(AUD_DSP, "trigger adsp panic exception to core1");
	return 0;
}

int adsp_nne_exception_injection(void)
{
	int ret;
	struct xring_aud_msg adsp_nne_except_inject_msg = {0};
	struct xr_adsp_ssr_dev *adsp_ssr_device = NULL;

	adsp_ssr_device = get_adsp_ssr_dev();
	if (adsp_ssr_device == NULL) {
		AUD_LOG_ERR(AUD_CORE, "adsp ssr device is null");
		return 0;
	}

	if (adsp_ssr_device->adsp_reset_process == true) {
		AUD_LOG_INFO(AUD_DSP, "adsp in exception process, do not inject repeate");
		return 0;
	}

	adsp_nne_except_inject_msg.header.scene_id = (uint8_t)ADSP_SCENE_NONE;
	adsp_nne_except_inject_msg.header.ins_id = 0;
	adsp_nne_except_inject_msg.header.cmd_id = ADSP_DEBUG_CTRL;
	adsp_nne_except_inject_msg.header.func_id = ADSP_DEBUG_CTRL_ASK_DSP_NNE;
	adsp_nne_except_inject_msg.header.len = sizeof(struct xring_aud_msg_header);
	adsp_nne_except_inject_msg.header.result = 0;

	ret = adsp_ssr_device->ssr_ipc->ops->send(adsp_ssr_device->ssr_ipc,
		(unsigned int *)&adsp_nne_except_inject_msg, adsp_nne_except_inject_msg.header.len);

	AUD_LOG_INFO(AUD_DSP, "trigger adsp nne exception");
	return 0;
}

int adsp_exception_injection(int except_type)
{
	int ret = 0;

	AUD_LOG_INFO(AUD_DSP, "adsp exception inject, except type is %d", except_type);
	switch (except_type) {
	case 0:
		adsp_reset(0, ADSP_ASSERT_SUBTYPE_WDT);
		break;
	case 1:
		adsp_core0_wdt_exception_injection();
		break;
	case 2:
		adsp_core0_panic_exception_injection();
		break;
	case 3:
		adsp_send_debug_intr_reset();
		break;
	case 4:
		adsp_core1_wdt_exception_injection();
		break;
	case 5:
		adsp_core1_panic_exception_injection();
		break;
	case 6:
		adsp_core1_send_debug_intr_reset();
		break;
	case 7:
		adsp_nne_exception_injection();
		break;
	default:
		AUD_LOG_ERR(AUD_DSP, "audio exception inject type not support %d", except_type);
		ret = -EFAULT;
		break;
	}

	return ret;
}

int adsp_ssr_driver_initialize(struct platform_device *pdev)
{
	int ret = 0;
	struct xr_adsp_ssr_dev *adsp_ssr_dev = NULL;

	adsp_ssr_dev = get_adsp_ssr_dev();
	if (adsp_ssr_dev == NULL) {
		AUD_LOG_ERR(AUD_CORE, "adsp ssr device is null");
		return -EINVAL;
	}

	adsp_ssr_dev->reset_switch = true;

	/* Initialize mutex for DSP power and dump operations */
	mutex_init(&adsp_ssr_dev->power_dump_mutex);

	adsp_ssr_dev->irqno_wdt0 = platform_get_irq_optional(pdev, 0);
	if (adsp_ssr_dev->irqno_wdt0 < 0) {
		AUD_LOG_ERR(AUD_DSP, "cannot get irq, irq = %d", adsp_ssr_dev->irqno_wdt0);
		ret = -IRQ_NONE;
		return ret;
	}

	ret = request_irq(adsp_ssr_dev->irqno_wdt0, adsp_wdt_timeout_inr_handler,
		IRQF_SHARED, pdev->name, &pdev->dev);
	if (ret) {
		AUD_LOG_ERR(AUD_DSP, "cannot request intr, irq = %d, ret = %d", adsp_ssr_dev->irqno_wdt0, ret);
		ret = -IRQ_NONE;
		return ret;
	}
	AUD_LOG_DBG(AUD_DSP, "wdt0 %d", adsp_ssr_dev->irqno_wdt0);

	adsp_ssr_dev->irqno_wdt1 = platform_get_irq_optional(pdev, 1);
	if (adsp_ssr_dev->irqno_wdt1 < 0) {
		AUD_LOG_ERR(AUD_DSP, "cannot get irq, irq = %d", adsp_ssr_dev->irqno_wdt1);
		ret = -IRQ_NONE;
		return ret;
	}
	AUD_LOG_DBG(AUD_DSP, "wdt1 %d", adsp_ssr_dev->irqno_wdt1);

	ret = request_irq(adsp_ssr_dev->irqno_wdt1, adsp_wdt_timeout_inr_handler,
		IRQF_SHARED, pdev->name, &pdev->dev);
	if (ret) {
		AUD_LOG_ERR(AUD_DSP, "cannot request intr, irq = %d, ret = %d", adsp_ssr_dev->irqno_wdt1, ret);
		ret = -IRQ_NONE;
		return ret;
	}

	adsp_ssr_dev->adsp_0_debug_intr_trigger_reg = ioremap(AUD_0_SYS_M_INTR_FROM_ACPU,
					IOREMAP_REGISTER_SIZE);
	AUD_LOG_DBG(AUD_DSP, "AUD_0_SYS_M_INTR_FROM_ACPU addr is 0x%x",
		AUD_0_SYS_M_INTR_FROM_ACPU);
	if (!adsp_ssr_dev->adsp_0_debug_intr_trigger_reg) {
		AUD_LOG_ERR(AUD_DSP, "can't remap AUD_0_SYS_M_INTR_FROM_ACPU");
		ret = -EINVAL;
		return ret;
	}

	adsp_ssr_dev->adsp_1_debug_intr_trigger_reg = ioremap(AUD_1_SYS_M_INTR_FROM_ACPU,
						IOREMAP_REGISTER_SIZE);
	AUD_LOG_DBG(AUD_DSP, "AUD_1_SYS_M_INTR_FROM_ACPU addr is 0x%x",
		AUD_1_SYS_M_INTR_FROM_ACPU);
	if (!adsp_ssr_dev->adsp_1_debug_intr_trigger_reg) {
		AUD_LOG_ERR(AUD_DSP, "can't remap AUD_1_SYS_M_INTR_FROM_ACPU");
		ret = -EINVAL;
		iounmap(adsp_ssr_dev->adsp_0_debug_intr_trigger_reg);
		return ret;
	}


	adsp_ssr_dev->adsp_wdt_pause_reg = ioremap(AUD_SYS_WDT_INIT,
						IOREMAP_REGISTER_SIZE);
	AUD_LOG_DBG(AUD_DSP, "AUD_SYS_WDT_CONTROL addr is 0x%x",
		AUD_SYS_WDT_INIT);
	if (!adsp_ssr_dev->adsp_wdt_pause_reg) {
		AUD_LOG_ERR(AUD_DSP, "can't remap AUD_SYS_WDT_INIT");
		iounmap(adsp_ssr_dev->adsp_0_debug_intr_trigger_reg);
		iounmap(adsp_ssr_dev->adsp_1_debug_intr_trigger_reg);
		ret = -EINVAL;
		return ret;
	}

	adsp_ssr_dev->adsp_wdt_clear_reg = ioremap(AUD_SYS_WDT_DEINIT,
							IOREMAP_REGISTER_SIZE);
	AUD_LOG_DBG(AUD_DSP, "AUD_SYS_WDT_CLEAR addr is 0x%x",
		AUD_SYS_WDT_DEINIT);
	if (!adsp_ssr_dev->adsp_wdt_clear_reg) {
		AUD_LOG_ERR(AUD_DSP, "can't remap AUD_SYS_WDT_DEINIT");
		iounmap(adsp_ssr_dev->adsp_0_debug_intr_trigger_reg);
		iounmap(adsp_ssr_dev->adsp_1_debug_intr_trigger_reg);
		iounmap(adsp_ssr_dev->adsp_wdt_pause_reg);
		ret = -EINVAL;
		return ret;
	}

	adsp_ssr_dev->acpu2adsp_interupt_lock_reg = ioremap(ACPU2ADSP_INTERRPUT_LOCK,
							IOREMAP_REGISTER_SIZE);
	AUD_LOG_DBG(AUD_DSP, "ACPU2ADSP_INTERRPUT_LOCK addr is 0x%x",
		ACPU2ADSP_INTERRPUT_LOCK);
	if (!adsp_ssr_dev->acpu2adsp_interupt_lock_reg) {
		AUD_LOG_ERR(AUD_DSP, "can't remap ACPU2ADSP_INTERRPUT_LOCK");
		iounmap(adsp_ssr_dev->adsp_0_debug_intr_trigger_reg);
		iounmap(adsp_ssr_dev->adsp_1_debug_intr_trigger_reg);
		iounmap(adsp_ssr_dev->adsp_wdt_pause_reg);
		iounmap(adsp_ssr_dev->adsp_wdt_clear_reg);
		ret = -EINVAL;
		return ret;
	}

	return 0;
}
