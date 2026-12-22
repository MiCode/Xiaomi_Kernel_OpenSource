/*
 * Copyright (C) 2024 XiaoMi, Inc.
 *
 * Description: ABSTRACT, definition header file for dfx_partition
 */

#ifndef __DFX_PARTITION_PUB_H__
#define __DFX_PARTITION_PUB_H__

#define DFX_PART_NAME		"dfx"
#define DFX_HEADER_SIZE		(4 * 1024)
#define DFX_BLOCK_SIZE		(516 * 1024)
#define DFX_BLOCK_NUMBER	(10)
#define DFX_MAGIC_NUMBER	(0x395768A2)
#define DFX_UEFI_DUMP_MAGIC	(0x13467925)
#define DFX_PART_SIZE		(DFX_HEADER_SIZE + (DFX_BLOCK_NUMBER * DFX_BLOCK_SIZE))
#define DFX_PART_OFFSET		(0)
#define DFX_PART_TOTAL_SIZE	(10 * 1024 * 1024)
#define DFX_MDRMEM_OFFSET	(DFX_PART_OFFSET + DFX_PART_TOTAL_SIZE)
#define DFX_MDRMEM_SIZE		(8 * 1024 *1024)
#define DFX_KERNEL_OFFSET	(DFX_MDRMEM_OFFSET + DFX_MDRMEM_SIZE)
#define DFX_KERNEL_SIZE		(1 * 1024 * 1024)
#define DFX_PSTORE_OFFSET	(DFX_KERNEL_OFFSET + DFX_KERNEL_SIZE)
#define DFX_PSTORE_SIZE		(2 * 1024 * 1024)
#define DFX_MEMDUMP_OFFSET	(DFX_PSTORE_OFFSET + DFX_PSTORE_SIZE)
#define DFX_MEMDUMP_SIZE	(20 * 1024 * 1024)
#define DFX_UEFI_DUMP_OFFSET	(DFX_MEMDUMP_OFFSET + DFX_MEMDUMP_SIZE)
#define DFX_UEFI_DUMP_SIZE	(96 * 1024 * 1024)
#define DFX_MINIDUMP_OFFSET	(DFX_UEFI_DUMP_OFFSET + DFX_UEFI_DUMP_SIZE)
#define DFX_MINIDUMP_SIZE	(100 * 1024 * 1024)
#define DFX_RSV_OFFSET		(DFX_MINIDUMP_OFFSET + DFX_MINIDUMP_SIZE)
#define DFX_RSV_SIZE		(62 * 1024 * 1024)
#define DFX_PART_END_OFFSET	(300 * 1024 * 1024)

struct dfx_header_info {
	unsigned int magic_number;
	unsigned int total_block;
	unsigned int cur_block;
	unsigned int need_save_block;
	unsigned int block_info_addr[DFX_BLOCK_NUMBER];
	unsigned int block_size;
	unsigned int rsv_addr;
	unsigned int uefi_dump_magic;
	unsigned int uefi_dump_size;
};

struct block_info {
	unsigned long long rtc_time;
	unsigned long long boot_time;
	unsigned int coreid;
	unsigned int log_addr;
	unsigned int log_size;
	unsigned int boot_keypoint;
	unsigned int reboot_type;
	unsigned int reboot_subtype;
};

#endif
