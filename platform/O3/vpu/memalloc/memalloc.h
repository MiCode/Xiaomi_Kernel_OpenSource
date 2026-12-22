/*
 * Copyright (c) 2015, Verisilicon Inc. - All Rights Reserved
 * Copyright (c) 2011-2014, Google Inc. - All Rights Reserved
 *
 *
 *
 *
 *
 * the terms of the GNU General Public License as published by the Free Software
 *
 * FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along with
 *
 *
 *
 *
 *
 *
 *
 *
 *
 */

#ifndef MEMALLOC_H
#define MEMALLOC_H

#include <linux/ioctl.h>

#undef PDEBUG
#ifdef MEMALLOC_DEBUG
#ifdef __KERNEL__

#define PDEBUG(fmt, args...) pr_info("memalloc: " fmt, ##args)
#else

#define PDEBUG(fmt, args...) fprintf(stderr, fmt, ##args)
#endif
#else
#define PDEBUG(fmt, args...)
#endif

#define MEMALLOC_IOC_MAGIC 'k'

#define MEMALLOC_IOCXGETBUFFER    _IOWR(MEMALLOC_IOC_MAGIC, 1, MemallocParams*)
#define MEMALLOC_IOCSFREEBUFFER   _IOW(MEMALLOC_IOC_MAGIC, 2, unsigned long*)
#define MEMALLOC_IOCGMEMBASE	  _IOR(MEMALLOC_IOC_MAGIC, 3, unsigned long *)
#ifdef PCIE_EN
#define MEMALLOC_SYNC_TO_FPGA   _IO(MEMALLOC_IOC_MAGIC, 4)
#define MEMALLOC_SYNC_FROM_FPGA   _IO(MEMALLOC_IOC_MAGIC, 5)
#endif

#define MEMALLOC_IOCHARDRESET     _IO(MEMALLOC_IOC_MAGIC, 15)
#define MEMALLOC_IOC_MAXNR 15

typedef struct {
	unsigned long bus_address;
#ifdef PCIE_EN
	unsigned long iova;
#endif
	unsigned int size;
	unsigned long translation_offset;
	unsigned int mem_type;
} MemallocParams;

#endif
