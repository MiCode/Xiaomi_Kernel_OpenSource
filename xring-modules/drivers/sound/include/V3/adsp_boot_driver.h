/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2023 XiaoMi, Inc.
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

#ifndef ADSP_BOOT_DRIVER_H_
#define ADSP_BOOT_DRIVER_H_

#include <linux/platform_device.h>
#include <linux/regulator/consumer.h>
#include <dt-bindings/xring/platform-specific/fcm_acpu_address_map.h>
#include <dt-bindings/xring/platform-specific/lpis_actrl.h>

#define AUDSYS_POWEROFF_FLOW_DOWN	(ACPU_LPIS_ACTRL + LPIS_ACTRL_ASP_POWER_STATUS)
#define AUDSYS_POWER_STATE (ACPU_LPIS_ACTRL + LPIS_ACTRL_AUDSYS_POWERON_TIME)
#define ACPU2ADSP_INTERRPUT_LOCK (ACPU_LPIS_ACTRL + LPIS_ACTRL_ACPU2ADSP_INTERRPUT_LOCK)
#define AUDSYS_POWER_STATE_MASK (0x000000ff)

#define AUDSYS_POWERON_STATE					0x1
#define AUDSYS_PREPARE_POWERDOWN				0x2
#define AUDSYS_ADSP_VOTE_SHUTDOWN				0x3
#define WAIT_AUDSYS_POWERON_DONE_TIMEOUT		(10 * 1000)
#define WAIT_AUDSYS_POWEROFF_FLOW_DOWN_TIMEOUT	(10 * 1000)
#define ADSP_BOOT_RETRY_TIME					0x1
#define ADSP_IMAGE_SIZE                         0xF00000

struct adsp_boot_dev {
	/* adsp vote regulator */
	struct regulator *adsp_boot_reg;

	/* audsys poweroff flow finish flag */
	void __iomem *audsys_poweroff_flow_down;

	/* audsys power status */
	void __iomem *audsys_power_state;

	/* acpu2adsp interrupt lock reg */
	void __iomem *acpu2adsp_interupt_lock_reg;

	/* adsp run addr */
	void __iomem *adsp_run_addr;

	bool power_status;
	bool vote_status;
	int dev_type;
};

#define ADSP_IOC_MAGIC 'l'

enum adsp_ioc_num {
	COPY_ADSP_IMG = 0,
	ADSP_POWERON,
	ADSP_POWEROFF,
	ADSP_POWER_ON_OFF,
	IOC_BOUNDARY,
};

#define ADSP_IOC_WR_COPY_ADSP_IMG			_IOW(ADSP_IOC_MAGIC, COPY_ADSP_IMG, void *)
#define ADSP_IOC_WR_ADSP_POWERON			_IOW(ADSP_IOC_MAGIC, ADSP_POWERON, void *)
#define ADSP_IOC_WR_ADSP_POWEROFF			_IOW(ADSP_IOC_MAGIC, ADSP_POWEROFF, void *)

void *get_adsp_boot_dev(void);
unsigned int get_audsys_power_off_flow_done(void);
unsigned int get_audsys_power_status(void);
int adsp_boot_driver_initialize(struct platform_device *pdev);
int adsp_boot_driver_uninitialize(void);
int get_adsp_power_status(void);
int adsp_poweron(void);
int adsp_poweroff(void);
int get_device_snd_type(void);

#endif //_ADSP_BOOT_DRIVER_H_

