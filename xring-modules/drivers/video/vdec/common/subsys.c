// SPDX-License-Identifier: GPL-2.0  OR BSD-3-Clause
/*
 * Copyright (c) 2015, Verisilicon Inc. - All Rights Reserved
 *
 ********************************************************************************
 *
 * GPL-2.0
 *
 ********************************************************************************
 *
 * This program is free software; you can redistribute it and/or modify it under
 * the terms of the GNU General Public License as published by the Free Software
 * Foundation; version 2.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along with
 * this program; if not, write to the Free Software Foundation, Inc., 51 Franklin
 * Street, Fifth Floor, Boston, MA 02110-1301, USA.
 *
 ********************************************************************************
 *
 * Alternatively, This software may be distributed under the terms of
 * BSD-3-Clause, in which case the following provisions apply instead of the ones
 * mentioned above :
 *
 ********************************************************************************
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice, this
 * list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 * this list of conditions and the following disclaimer in the documentation
 * and/or other materials provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its contributors
 * may be used to endorse or promote products derived from this software without
 * specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 */
#include "subsys.h"
/* subsystem configuration */
#include "subsys_cfg.h"
#include "klog.h"

#ifdef CONFIG_XRING_VPU
#include <linux/platform_device.h>
#include <linux/of_device.h>
#include <linux/interrupt.h>
#include <linux/of.h>
#include <asm/irq.h>

#define VCMD_IRQ_NAME "vdec_irq"

int ParseVpuDtsiInfo(struct subsys_config *subsys,
		int *subsys_num, int *vcmd, struct device *dev)
{
	int num = ARRAY_SIZE(subsys_array);
	int i, j;
	int irq = -1;
	struct device_node *vdec_node = NULL;
	struct resource *res = NULL;
	int vcmd_irq_flags;
	struct platform_device *pdev = to_platform_device(dev);

	vcmd_irq_flags = 0;
	memset(subsys, 0, sizeof(subsys[0]) * MAX_SUBSYS_NUM);
	for (i = 0; i < MAX_SUBSYS_NUM; i++) {
		subsys[i].base_addr = (i < num) ? subsys_array[i].base : 0;
		subsys[i].irq = -1;
		for (j = 0; j < HW_CORE_MAX; j++) {
			subsys[i].submodule_offset[j] = 0xffff;
			subsys[i].submodule_iosize[j] = 0;
			subsys[i].submodule_hwregs[j] = NULL;
		}
	}

	/* read outstanding value from dts */
	vdec_node = of_find_compatible_node(NULL, NULL, "xring,vpu-dec");

	if (vdec_node) {
		if (of_property_read_u32(vdec_node, "vcmd-offset",
				&subsys[0].submodule_offset[HW_VCMD])) {
			xring_vdec_klog(XRING_LOGLVL_ERROR, "failed to get vcmd-offset\n");
			return -EINVAL;
		}
		if (of_property_read_u16(vdec_node, "vcmd-size",
				&subsys[0].submodule_iosize[HW_VCMD])) {
			xring_vdec_klog(XRING_LOGLVL_ERROR, "failed to get vcmd-size\n");
			return -EINVAL;
		}
		if (of_property_read_u32(vdec_node, "axife-offset",
				&subsys[0].submodule_offset[HW_AXIFE])) {
			xring_vdec_klog(XRING_LOGLVL_ERROR, "failed to get axife-offset\n");
			return -EINVAL;
		}
		if (of_property_read_u16(vdec_node, "axife-size",
				&subsys[0].submodule_iosize[HW_AXIFE])) {
			xring_vdec_klog(XRING_LOGLVL_ERROR, "failed to get axife-size\n");
			return -EINVAL;
		}
		if (of_property_read_u32(vdec_node, "main-offset",
				&subsys[0].submodule_offset[HW_VCD])) {
			xring_vdec_klog(XRING_LOGLVL_ERROR, "failed to get main-offset\n");
			return -EINVAL;
		}
		if (of_property_read_u16(vdec_node, "main-size",
				&subsys[0].submodule_iosize[HW_VCD])) {
			xring_vdec_klog(XRING_LOGLVL_ERROR, "failed to get main-size\n");
			return -EINVAL;
		}

		xring_vdec_klog(XRING_LOGLVL_INFO, "vcmd(0x%x, 0x%x), axife(0x%x, 0x%x), vcd(0x%x, 0x%x)\n",
				subsys[0].submodule_offset[HW_VCMD],
				subsys[0].submodule_iosize[HW_VCMD],
				subsys[0].submodule_offset[HW_AXIFE],
				subsys[0].submodule_iosize[HW_AXIFE],
				subsys[0].submodule_offset[HW_VCD],
				subsys[0].submodule_iosize[HW_VCD]);

		irq = platform_get_irq_byname(pdev, VCMD_IRQ_NAME);
		if (irq < 0) {
			xring_vdec_klog(XRING_LOGLVL_ERROR, "failed to get vdec_irq");
			return -EINVAL;
		}
		subsys[0].irq = irq;
		xring_vdec_klog(XRING_LOGLVL_INFO, "get IRQ = %d\n", irq);
		vcmd_irq_flags = irqd_get_trigger_type(irq_get_irq_data(irq));

		res = platform_get_resource_byname(pdev, IORESOURCE_MEM, "vpu_dec0");
		if (!res) {
			xring_vdec_klog(XRING_LOGLVL_ERROR, "failed to get memory resource\n");
			return -EINVAL;
		}
		subsys[0].base_addr = res->start;
		xring_vdec_klog(XRING_LOGLVL_INFO, "subsys[0].base_addr[0x%lx]\n", subsys[0].base_addr);
	} else {
		xring_vdec_klog(XRING_LOGLVL_ERROR, "find compatible node failed\n");
		return -EINVAL;
	}

	*vcmd = (subsys[0].submodule_iosize[HW_VCMD] > 0) ? 1 : 0;
	subsys[0].subsys_type = 2;
	*subsys_num = num;
	xring_vdec_klog(XRING_LOGLVL_INFO, "memory: 0x%llx, hantrodec: vcmd = %d\n", res->start, *vcmd);
	return 0;
}
#endif

/*
 * Convert subsys_array & core_array to subsys_config array
 */
void CheckSubsysCoreArray(struct subsys_config *subsys, int *subsys_num, int *vcmd)
{
	int num = ARRAY_SIZE(subsys_array);
	int i, j, index = 0;

	memset(subsys, 0, sizeof(subsys[0]) * MAX_SUBSYS_NUM);
	for (i = 0; i < num; i++) {
		index = subsys_array[i].index;
		subsys[index].base_addr = subsys_array[i].base + HW_BASE_ADDRESS;
		subsys[index].irq = -1;
		for (j = 0; j < HW_CORE_MAX; j++) {
			subsys[index].submodule_offset[j] = 0xffff;
			subsys[index].submodule_iosize[j] = 0;
			subsys[index].submodule_hwregs[j] = NULL;
		}
	}

	for (i = 0; i < ARRAY_SIZE(core_array); i++) {
		if (!subsys[core_array[i].subsys].base_addr) {
			/* undefined subsystem */
			continue;
		}
		if (core_array[i].core_type == HW_VCDJ)
			core_array[i].core_type = HW_VCD;
		subsys[core_array[i].subsys].submodule_offset[core_array[i].core_type] =
			core_array[i].offset;
		subsys[core_array[i].subsys].submodule_iosize[core_array[i].core_type] =
			core_array[i].iosize;
		if (subsys[core_array[i].subsys].irq != -1 &&
			core_array[i].irq != -1) {
			if (subsys[core_array[i].subsys].irq !=
				core_array[i].irq) {
				vdec_klog(LOGLVL_BRIEF, "hw core type %d irq %d != subsystem irq %d\n",
					core_array[i].core_type,
					core_array[i].irq,
					subsys[core_array[i].subsys].irq);
				vdec_klog(LOGLVL_BRIEF, "hw cores of a subsystem should have same irq\n");
			}
		} else if (core_array[i].irq != -1) {
			subsys[core_array[i].subsys].irq = core_array[i].irq;
		}
		subsys[core_array[i].subsys].has_apbfilter[core_array[i].core_type] =
			core_array[i].has_apb;
		/* vcmd found */
		if (core_array[i].core_type == HW_VCMD)
			*vcmd = 1;
		else if (core_array[i].core_type == HW_VCD)
			subsys[core_array[i].subsys].subsys_type = DECODER_TYPE; /* vcd */
	}

	vdec_klog(LOGLVL_CONFIG, "vcmd = %d\n", *vcmd);

	*subsys_num = num;
}
