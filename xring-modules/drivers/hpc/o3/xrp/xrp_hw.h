/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Copyright (C) 2023-2026 XiaoMi, Inc.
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

#ifndef XRP_HW
#define XRP_HW

#include <linux/elf.h>
#include <linux/irqreturn.h>
#include <linux/platform_device.h>
#include <linux/types.h>

struct xvp;

struct xrp_hw_ops {

	int (*enable)(void *hw_arg);

	void (*disable)(void *hw_arg);

	void (*reset)(void *hw_arg);

	void (*disreset)(void *hw_arg);

	void (*release)(void *hw_arg);

	void (*halt)(void *hw_arg);

	void *(*get_hw_sync_data)(void *hw_arg, size_t *sz);

	void (*send_irq)(void *hw_arg);

	bool (*cacheable)(void *hw_arg, unsigned long pfn, unsigned long n_pages);

	void (*dma_sync_for_device)(void *hw_arg,
				    void *vaddr, phys_addr_t paddr,
				    unsigned long sz, unsigned int flags);

	void (*dma_sync_for_cpu)(void *hw_arg,
				 void *vaddr, phys_addr_t paddr,
				 unsigned long sz, unsigned int flags);

	void (*memcpy_tohw)(void __iomem *dst, const void *src, size_t sz);

	void (*memset_hw)(void __iomem *dst, int c, size_t sz);

	bool (*panic_check)(void *hw_arg);

	long (*load_fw_segment)(void *hw_arg,
				const void *image,
				Elf32_Phdr *phdr);

	long (*free_fw_segment)(void *hw_arg,
				const void *image,
				Elf32_Phdr *phdr);

	void *(*alloc_host)(void *hw_arg, size_t sz);

	void (*free_host)(void *hw_arg, void *p);

	long (*copy_to_alloc)(void *hw_arg,
			      const void *p, unsigned long sz,
			      phys_addr_t paddr);

	long (*copy_from_alloc)(void *hw_arg,
				void *p, unsigned long sz,
				phys_addr_t paddr);

	long (*copy_to_alloc_user)(void *hw_arg,
				   unsigned long vaddr, unsigned long sz,
				   phys_addr_t paddr);

	long (*copy_from_alloc_user)(void *hw_arg,
				     unsigned long vaddr, unsigned long sz,
				     phys_addr_t paddr);

	long (*property_read_string)(void *hw_arg,
				     const char *name,
				     const char **val);

	long (*property_read_u32_array)(void *hw_arg,
					const char *name,
					u32 *val, size_t nval);

};

enum xrp_init_flags {

	XRP_INIT_USE_HOST_IRQ = 0x1,

	XRP_INIT_NO_DIRECT_MAPPING = 0x2,
};

long xrp_init(struct platform_device *pdev, enum xrp_init_flags flags,
	      const struct xrp_hw_ops *hw, void *hw_arg);

long xrp_acpi_init_v0(struct platform_device *pdev, enum xrp_init_flags flags,
		      const struct xrp_hw_ops *hw, void *hw_arg);

long xrp_init_v1(struct platform_device *pdev, enum xrp_init_flags flags,
		 const struct xrp_hw_ops *hw, void *hw_arg);

long xrp_init_cma(struct platform_device *pdev, enum xrp_init_flags flags,
		  const struct xrp_hw_ops *hw, void *hw_arg);

int xrp_deinit(struct platform_device *pdev);

int xrp_deinit_hw(struct platform_device *pdev, void **hw_arg);

irqreturn_t xrp_irq_handler(int irq, struct xvp *xvp);

int xrp_runtime_resume(struct device *dev);

int xrp_runtime_suspend(struct device *dev);
int hpc_smc_xrp0_pwon(void);
int hpc_smc_xrp0_pwoff(void);
int hpc_smc_xrp0_disreset(void);
int hpc_smc_xrp0_reset(void);
int hpc_smc_xrp0_halt(void);
int hpc_smc_xrp0_release(void);
int xrp_set_domain(struct device *dev, void *domain);
void *xrp_get_sysram_vaddr(void);
void xrp_dma_buf_end_cpu_access(void);
void xrp_dma_buf_begin_cpu_access(void);
uint32_t xrp_get_vdsp_case_num_tmp(void);

#endif
