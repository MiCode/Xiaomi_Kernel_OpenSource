/*
 * Copyright (C) 2023 XiaoMi, Inc.
 *
 * License version 2, as published by the Free Software Foundation, and
 *
 * GNU General Public License for more details.
 */

#ifndef __XR_RESET_OP_H__
#define __XR_RESET_OP_H__

#define XR_RST_OP_ASSERT    0
#define XR_RST_OP_DEASSERT  1
#define XR_RST_OP_RESET     2
#define XR_RST_OP_STATUS    3
#define XR_RST_OP_CNT       4

#define RST_BIT(n)     (1 << (n))

#define SCR_W1S_OFFSET 0
#define SCR_W1C_OFFSET 4
#define SCR_RO_OFFSET  8

#define SCR_RESET_ASSERT(base, offset, shift) \
		RST_WRITE((base) + (offset) + SCR_W1C_OFFSET, RST_BIT(shift))

#define SCR_RESET_DEASSERT(base, offset, shift) \
		RST_WRITE((base) + (offset) + SCR_W1S_OFFSET, RST_BIT(shift))

#define SCR_RESET_STATUS(base, offset, shift) \
		!!(RST_READ((base) + (offset) + SCR_RO_OFFSET) & RST_BIT(shift))

#endif
