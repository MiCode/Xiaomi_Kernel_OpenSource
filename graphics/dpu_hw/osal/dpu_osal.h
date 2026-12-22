/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2023-2026 XRing Technologies Co., Ltd.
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

#ifndef _DPU_OSAL_H_
#define _DPU_OSAL_H_

#if defined(__KERNEL__) || defined(__LINUX__)
#define STR_FMT "%s"
#else /* UEFI */
#define STR_FMT "%a"
#endif

/**
 * dpu_log.h need to be implemented in their respective display frameworks
 * The following func/macro must be defined
 * DSI_DEBUG(msg, ...)
 * DPU_ERROR(msg, ...)
 */
#include "dpu_log.h"

/**
 * dpu_reg_ops.h need to be implemented in their respective display frameworks
 * The following func/macro must be defined
 * #define DPU_REG_WRITE(hw, offset, val, force_cpu_write)
 * #define DPU_BIT_WRITE(hw, offset, val, bit_start, bit_num, force_cpu_write)
 * #define DPU_BITMASK_WRITE(hw, offset, val, bit_start, bit_mask, force_cpu_write)
 * #define DPU_BIT_WRITE_NO_LOG(hw, offset, val, bit_start, bit_num)
 * #define DPU_REG_READ(hw, offset)
 * #define DPU_BIT_READ(hw, offset, bit_start, bit_num)
 * #define DPU_USLEEP(us)
 * #define DPU_MSLEEP(ms)
 * #define DPU_WRITE_REG(addr, value)
 * #define DPU_READ_POLL_TIMEOUT(hw, offset, val, cond, delay_us, timeout_us)
 * #define DPU_READ_POLL_TIMEOUT_ATOMIC(hw, offset, val, cond, delay_us, timeout_us)
 */
#include "dpu_reg_ops.h"


#ifdef __LINUX__

#include <string.h>
#include <stdlib.h>

typedef uint64_t DPU_IOMEM;

#define fallthrough                     __attribute__((__fallthrough__))
#define dpu_mem_cpy memcpy
#define __maybe_unused
#define min_t(type, x, y) ((type)(x) > (type)(y) ? (type)(y) : (type)(x))
#define max_t(type, x, y) ((type)(x) > (type)(y) ? (type)(x) : (type)(y))

#elif defined __KERNEL__
#include <linux/ktime.h>
#include <linux/printk.h>
#include <linux/types.h>
#include <linux/delay.h>
#include <linux/kernel.h>
#include <linux/io.h>
#include <linux/bitops.h>
#include <linux/arm-smccc.h>
#include <dt-bindings/xring/common/smc_id/bl31_smc_id.h>

typedef void __iomem * DPU_IOMEM;

static inline void dpu_reg_write_bare(struct dpu_hw_blk_reg_map *hw,
		uint32_t offset, uint32_t value)
{
	if (!hw || !hw->paddr || !hw->vaddr) {
		DPU_ERROR("hw is invalid\n");
		return;
	}

	writel(value, hw->vaddr + offset);
	DPU_REG_DEBUG("[W] addr:0x%08x value:0x%08x\n", hw->paddr + offset, value);
}

static inline uint32_t dpu_reg_read_bare(struct dpu_hw_blk_reg_map *hw,
		uint32_t offset)
{
	if (!hw || !hw->paddr || !hw->vaddr) {
		DPU_ERROR("hw is invalid\n");
		return 0;
	}

	uint32_t value = readl(hw->vaddr + offset);
	DPU_REG_DEBUG("[R] addr:0x%08x value:0x%08x\n", hw->paddr + offset, value);
	return value;
}

#define DPU_REG_WRITE_BARE(hw, offset, value) dpu_reg_write_bare((hw), (offset), (value))
#define DPU_REG_READ_BARE(hw, offset) dpu_reg_read_bare((hw), (offset))
#define DPU_REG_WRITE_BARE_NO_LOG(hw, offset, value) writel((value), (hw)->vaddr + (offset))
#define DPU_REG_READ_BARE_NO_LOG(hw, offset) readl((hw)->vaddr + (offset))

#define DPU_READ_POLL_TIMEOUT_BARE(addr, val, cond, delay_us, timeout_us) \
	readl_poll_timeout((addr), (val), (cond), (delay_us), (timeout_us))

#define WRITE_AFTER_READ_REG(hw, addr, val, mask) \
	do { \
		unsigned int _mask = (unsigned int)(mask); \
		unsigned int old_val = DPU_REG_READ_BARE(hw, addr); \
		unsigned int new_val; \
		new_val = old_val & ~(_mask); \
		new_val |= (val & _mask); \
		DPU_REG_WRITE_BARE(hw, addr, new_val); \
	} while (0)

#define REG_MAP(mapped_addr, addr, len) \
	do { \
		(mapped_addr) = ioremap((addr), (len)); \
		if (!(mapped_addr)) \
			DPU_ERROR("addr:0x%x map failed\n", (addr)); \
	} while (0)

#define REG_UNMAP(addr) \
	do { \
		if (addr) { \
			iounmap(addr); \
			(addr) = NULL; \
		} \
	} while (0)
#define dpu_mem_cpy memcpy
#else /* UEFI */

#include <Uefi.h>
#include <Library/BaseLib.h>
#include <Base.h>
#include <Uefi/UefiBaseType.h>
#include <Library/BaseMemoryLib.h>
#include <Library/ArmSmcLib.h>
#include <smc_id/bl2_smc_id.h>

#define BIT(a) (1UL << (a))

typedef uint32_t DPU_IOMEM;
typedef uint64_t UINTPTR;

#define DIV_ROUND_UP(n, d) (((n) + (d) - 1) / (d))

#ifndef usleep_range
#define usleep_range(us, us_max) dpu_usleep_range(us, us_max)
#endif

#define DPU_READ_POLL_TIMEOUT_BARE(addr, val, cond, delay_us, timeout_us) 0

static inline void dpu_reg_write_bare(struct dpu_hw_blk_reg_map *hw,
		uint32_t offset, uint32_t value)
{
	if (!hw) {
		DPU_ERROR("hw is null\n");
		return;
	}

	*(volatile uint32_t *)(UINTPTR)(hw->vaddr + offset) = value;
	DPU_REG_DEBUG("[W] addr:0x%08x value:0x%08x\n", (hw->paddr + offset), value);
}

static inline uint32_t dpu_reg_read_bare(struct dpu_hw_blk_reg_map *hw,
		uint32_t offset)
{
	if (!hw) {
		DPU_ERROR("hw is null\n");
		return 0;
	}

	uint32_t value = *(volatile uint32_t *)(uintptr_t)(hw->vaddr + offset);
	DPU_DEBUG("[R] addr:0x%08x value:0x%08x\n", hw->paddr + offset, value);
	return value;
}

#define DPU_REG_WRITE_BARE(hw, offset, value) dpu_reg_write_bare((hw), (offset), (value))
#define DPU_REG_READ_BARE(hw, offset) dpu_reg_read_bare((hw), (offset))
#define DPU_REG_WRITE_BARE_NO_LOG(hw, offset, value) \
	(*(volatile uint32_t *)(UINTPTR)((hw)->vaddr + (offset)) = (value))
#define DPU_REG_READ_BARE_NO_LOG(hw, offset) \
	(*(volatile uint32_t *)(UINTPTR)((hw)->vaddr + (offset)))
#define WRITE_AFTER_READ_REG(hw, addr, val, mask) \
	do { \
		unsigned int _mask = (unsigned int)(mask); \
		unsigned int old_val = DPU_REG_READ_BARE(hw, addr); \
		unsigned int new_val; \
		new_val = old_val & ~(_mask); \
		new_val |= (val & _mask); \
		DPU_REG_WRITE_BARE(hw, addr, new_val); \
	} while (0)

#define __maybe_unused                  __attribute__((__unused__))
#define fallthrough                     __attribute__((__fallthrough__))

#define REG_MAP(mapped_addr, addr, len) \
	do { \
		(mapped_addr) = (addr); \
	} while (0)

#define REG_UNMAP(addr) \
	do { \
		if (addr) \
			addr = 0; \
	} while (0)

#ifndef memcpy
#define memcpy(dst, src, size) CopyMem(dst, src, size)
#endif

#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))

#endif /* __KERNEL__ */

/*
 * if the display framework does not define some unnecessary functions,
 * the following macros are defined to avoid compilation failures
 */
#ifndef DPU_WARN
#define DPU_WARN
#endif

#ifndef DPU_INFO
#define DPU_INFO
#endif

#define EPERM  1        /* Operation not permitted */
#define ENOENT  2       /* No such file or directory */
#define ESRCH  3        /* No such process */
#define EINTR  4        /* Interrupted system call */
#define EIO  5	        /* I/O error */
#define ENXIO  6        /* No such device or address */
#define E2BIG  7        /* Argument list too long */
#define ENOEXEC  8      /* Exec format error */
#define EBADF  9        /* Bad file number */
#define ECHILD 10       /* No child processes */
#define EAGAIN 11       /* Try again */
#define ENOMEM 12       /* Out of memory */
#define EACCES 13       /* Permission denied */
#define EFAULT 14       /* Bad address */
#define ENOTBLK 15      /* Block device required */
#define EBUSY 16        /* Device or resource busy */
#define EEXIST 17       /* File exists */
#define EXDEV 18        /* Cross-device link */
#define ENODEV 19       /* No such device */
#define ENOTDIR 20      /* Not a directory */
#define EISDIR 21       /* Is a directory */
#define EINVAL 22       /* Invalid argument */
#define ENFILE 23       /* File table overflow */
#define EMFILE 24       /* Too many open files */
#define ENOTTY 25       /* Not a typewriter */

// #define DPU_MMU_ENABLE

#endif /* _DPU_OSAL_H */
