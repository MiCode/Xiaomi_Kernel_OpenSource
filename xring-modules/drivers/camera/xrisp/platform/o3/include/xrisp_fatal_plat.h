/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */

#ifndef XRING_EDR_FATAL_PLAT_H
#define XRING_EDR_FATAL_PLAT_H

#define SHARED_BUFFER_PHYS    0xD50C0000
#define BUFFER_SIZE           (256 * 1024)
#define FLAG_OFFSET           (BUFFER_SIZE - 8)
#define FATAL_MAGIC            0xDEADBEEF

#endif
