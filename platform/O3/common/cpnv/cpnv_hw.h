/* SPDX-License-Identifier: GPL-2.0-or-later */

#ifndef __CPNV_HW_H__
#define __CPNV_HW_H__

#define CPNV_NV_MAGIC		'c'

#define CPNV_DIY_FREQ_SCALE	1000

enum CPNV_REBOOT_INFO {
	CPNV_REBOOT_NORMAL = 0,
	CPNV_TEST_PASS,
	CPNV_TEST_FAIL,
	CPNV_REBOOT_EXCEPTION
};

struct cpnv_hw_volt_profile {
	uint16_t is_added:1;
	uint16_t is_modified:1;
	uint16_t need_test:1;
	uint16_t oc_freq:1;
	uint16_t volt_mv:12;
} __attribute__((packed));

struct cpnv_hw_diy_freqs {
	uint16_t freqs_mhz[CPNV_DIY_FREQ_MAX_NUM];
} __attribute__((packed));

struct cpnv_hw_device_header {
	uint64_t device_id:4;
	uint64_t profile_cnt:8;
	uint64_t diy_new_profile_cnt:3;
	uint64_t has_diy_profile:1;
	uint64_t diy_freq_base_volt:36;
	uint64_t reserve:4;
	uint64_t magic:8;
} __attribute__((packed));

struct cpnv_hw_flags {
	uint16_t diy_enable:1;
	uint16_t need_self_check:1;
	uint16_t self_check_running:1;
	uint16_t reboot_info:3;
	uint16_t efuse_sim:4;
	uint16_t factory_test_status:1;
	uint16_t reserve:1;
	uint16_t device_cnt:4;
} __attribute__((packed));

#endif
