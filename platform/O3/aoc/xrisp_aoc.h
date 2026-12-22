/* SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note */

#ifndef UAPI_XRISP_AOC_H
#define UAPI_XRISP_AOC_H

#include <linux/types.h>
#include <linux/ioctl.h>

#define XRING_CMD_AOC_NR	    (0x40)
#define XRING_IOC_AOC_SLC	    _IOWR('X', XRING_CMD_AOC_NR, struct aoc_slc_config)
#define XRING_IOC_AOC_GET_MEM	    _IOWR('X', (XRING_CMD_AOC_NR + 1), struct aoc_dfx_mem)
#define XRING_IOC_AOC_SET_MODEL_STATUS	            _IOWR('X', (XRING_CMD_AOC_NR + 2), struct aoc_load_status)
#define XRING_IOC_AOC_SET_SENSORBIN_STATUS	    _IOWR('X', (XRING_CMD_AOC_NR + 3), struct aoc_load_status)
#define XRING_IOC_AOC_GET_LOAD_STATUS	            _IOWR('X', (XRING_CMD_AOC_NR + 4), struct aoc_load_status)

struct aoc_slc_config {
	__u32 enable;
};

struct aoc_dfx_mem {
	__u64 paddr;
	__u32 size;
};

struct aoc_load_status {
	__u32 model_load;
	__u32 sensorbin_load;
};
#endif
