/* SPDX-License-Identifier: GPL-2.0  WITH Linux-syscall-note OR BSD-3-Clause */

#ifndef __VCX_AXIFE_H__
#define __VCX_AXIFE_H__

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __FREERTOS__
#elif defined(__linux__)
#include <linux/ioctl.h>
#include <linux/types.h>
#endif

#define AXI_REG0_SW_HWCFG               (0 * 4)
#define AXI_REG10_SW_FRONTEND_EN        (10 * 4)
#define AXI_REG10_SW_RESET              (10 * 4)
#define AXI_REG11_SW_WORK_MODE          (11 * 4)
#define AXI_REG35_SW_FLUSH_EN           (35 * 4)

u32 AXIFEEnable(u8 *hwregs, u32 mode);
int AXIFEFlush(u8 *hwregs);

#ifdef __cplusplus
}
#endif

#endif
