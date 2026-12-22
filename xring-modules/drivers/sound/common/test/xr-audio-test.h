/* SPDX-License-Identifier: GPL-2.0 */

#ifndef XR_AUDIO_TEST_H_
#define XR_AUDIO_TEST_H_

#include <linux/types.h>
#include <linux/debugfs.h>
#include <linux/module.h>
#include <linux/string.h>

#define ITEM_NAME_SIZE    50

typedef int (*cmd_handler_t)(const char __user *ubuf, size_t count);

struct audio_drv_case {
	char *test_cmd;
	cmd_handler_t handler;
};

enum test_id {
	T_P_IPC_ID = 0,
	T_PV_IPC_ID,
	T_MEM_ID,
	T_ADSP_PON_ID,
	T_ADSP_POFF_ID,
	T_ID_MAX,
};

struct test_flag {
	enum test_id id;
	char *name;
	unsigned int start_flag;
	unsigned int pass_flag;
};

ssize_t audio_drv_test_result_show(void **buf);
int xr_audio_test_handler(const char __user *ubuf, size_t count);
int xr_audio_test_init(void);
void xr_audio_test_exit(void);

#endif //_XR_AUDIO_TEST_H_

