/* SPDX-License-Identifier: GPL-2.0 */

#ifndef __BOOTUP_TRACK_COMMON_H__
#define __BOOTUP_TRACK_COMMON_H__

#define BOOTUP_TRACK_DATA_HDR_MAGIC 0x5A5A5A5A

#define BOOTROM_THRESHOLD 600
#define XLOADER_THRESHOLD 600
#define UEFI_THRESHOLD 3000
#define KERNEL_THRESHOLD 1700
#define ANDROID_THRESHOLD 20000
#define DDR_FULL_BOOT_TIME 6000

#define TRACK_BCP_A_NODE_PATH_NAME    "/dev/block/by-name/bcp_a"
#define TRACK_DATA_PARTITION_NAME_A "bcp_a"
#define TRACK_DATA_PARTITION_NAME_B "bcp_b"
#define TRACK_DATA_SLOT_A 0
#define TRACK_DATA_SLOT_B 1
#define BOOTUP_BCP_TRACK_DATA_HDR_MAGIC 0x42435034
#define BOOTUP_BCP_TRACK_DATA_SIZE 0x80E
#define BOOTUP_BCP_TRACK_DATA_OFFSET 0x800
#define BOOTUP_GBL_PANIC_NUM 4

enum bootup_stage {
    STAGE_BOOTROM = 0,
    STAGE_XLOADER,
    STAGE_UEFI,
    STAGE_KERNEL,
    STAGE_ANDROID,
    STAGE_MAX
};

enum bootup_track_event {
    BOOTUP_TRACK_EVENT_AUTH,
    BOOTUP_TRACK_EVENT_BOOT_TIMEOUT,
    BOOTUP_TRACK_EVENT_BOOT_FLASH,
    BOOTUP_TRACK_EVENT_BOOT_RETRY,
    BOOTUP_TRACK_EVENT_BOOT_GBL_PANIC,
    BOOTUP_TRACK_EVENT_BOOT_MULTI_CORE,
};

struct bootup_bcp_track_data {
    uint32_t magic;
    uint8_t  flash_state;
    uint8_t  boot_rom_retry_count_a;
    uint8_t  boot_rom_retry_count_b;
    uint8_t  boot_xloader_retry_count_a;
    uint8_t  boot_xloader_retry_count_b;
    uint8_t  boot_uefi_retry_count_a;
    uint8_t  boot_uefi_retry_count_b;
    uint8_t  gbl_panic_type;
    uint8_t  gbl_panic_state;
    uint8_t  multi_core_state;
} __attribute__((packed));

struct bootup_track_data {
    uint32_t magic;
    uint32_t auth_state;
    uint64_t boot_time[STAGE_MAX];
    uint8_t  stayed_in_fastboot;
    uint8_t  ddr_fullboot;
} __attribute__((packed));

#endif
