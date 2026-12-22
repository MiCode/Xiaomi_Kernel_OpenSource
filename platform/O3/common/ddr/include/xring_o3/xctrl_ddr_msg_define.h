/* SPDX-License-Identifier: GPL-2.0-or-later */

#ifndef __XCTRL_DDR_MSG_DEFINE_H__
#define __XCTRL_DDR_MSG_DEFINE_H__
enum XCTRL_DDR_NB_CMD {
	NB_CMD_DVFS_PRINT = 1,
	NB_CMD_ACCESS_TEST = 2,
	NB_CMD_END,
};
enum KERNEL_COMMU_CMD {
	KC_CMD_PT = 1,
	KC_CMD_MONITOR = 2,
	KC_CMD_PERF = 3,
	KC_CMD_END,
};
#endif
