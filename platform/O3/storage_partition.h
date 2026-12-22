/* SPDX-License-Identifier: GPL-2.0 */

#ifndef __STORAGE_PARTITION_H__
#define __STORAGE_PARTITION_H__

#define DEFAULT_TOTAL_RESERVED_DISK_SIZE_GB       (16U)
#define DEFAULT_TOTAL_RESERVED_DISK_SIZE_KB       (DEFAULT_TOTAL_RESERVED_DISK_SIZE_GB * 1024 * 1024U)

#define VP_MARGIN_DISK_SIZE_KB               (128 * 1024U)
#define VP_VDISCRETE_DISK_SIZE_KB            (3 * 1024 * 1024U + 760 * 1024U)
#define VP_VSYNC_DISK_SIZE_KB                (128 * 1024U)

#define VP_KDUMP_HEADER_SIZE_KB               (100 * 1024U)

#endif
