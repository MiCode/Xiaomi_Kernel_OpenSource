/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (C) 2024 XiaoMi, Inc.
 */
#ifndef __DDR_DEVFREQ_H__
#define __DDR_DEVFREQ_H__

#define DVFS_OK_BUF_LEN		120

int ddr_get_cur_bandwidth(unsigned long *bandwidth_mbytes_ps);
int ddr_get_max_bandwidth(unsigned long *bandwidth_mbytes_ps);

/**
 * @brief Get the current frequency of DDR
 * @param freq_hz Output parameter to store the current frequency in Hz
 * @return int Returns the return value of current ddr freq
 */
int ddr_get_current_freq_hz(unsigned long *freq_hz);

/**
 * @brief Get ISP or DPU dvfs_ok timeout information
 * @param buf Buffer for storing the string of timeout information
 * @param buf_size Size of the buffer, should be at least DVFS_OK_BUF_MAX_LEN
 * @return Returns the number of characters on success, or a negative number on failure
 */
int get_dvfs_ok_tout_info(char *buf, unsigned int buf_size);

/**
 * @brief Get the maximum temperature vote value for DDR
 *
 * @param vote_val Output parameter to store the maximum temperature vote value
 * @return int Returns vote_mng_mode2_get_max's return value
 *         -EINVAL: vote_val parameter is NULL
 *         -ENODEV: DDR devfreq module not initialized
 *         -EFAULT: vote manager not available
 */
int ddr_get_temperature_vote_max(unsigned int *vote_val);

#endif /* __DDR_DEVFREQ_H__ */
