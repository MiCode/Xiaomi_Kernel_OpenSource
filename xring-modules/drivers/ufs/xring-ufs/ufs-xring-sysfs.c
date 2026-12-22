// SPDX-License-Identifier: GPL-2.0-only
/*
 * UFS Host driver for Xring-UFS
 *
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 *
 */
#include <linux/platform_device.h>
#include <linux/blk-mq.h>
#include <ufs_sys_ctrl.h>
#include <ufs/ufshcd.h>
#include "ufs-xring-sysfs.h"
#include "drivers/ufs/host/ufshcd-pltfrm.h"
#include "ufs-xring.h"
#include "drivers/ufs/core/ufshcd-priv.h"
#include "ufs-xring-platform.h"

#if IS_ENABLED(CONFIG_XRING_DEBUG) || IS_ENABLED(CONFIG_XRING_UFS_DEBUG)
static int get_current_scrambling(struct ufs_hba *hba,
					u32 *scrambling, u32 *peer_scrambling)
{
	int ret = 0;

	down(&hba->host_sem);
	pm_runtime_get_sync(hba->dev);
	ret = ufshcd_dme_peer_get(hba, UIC_ARG_MIB(PA_PEERSCRAMBLING),
				  peer_scrambling);
	if (ret) {
		dev_err(hba->dev, "%s: Failed to get peer scrambling status, ret=%d!\n",
				__func__, ret);
	}

	if (*peer_scrambling == 0x1) {
		dev_info(hba->dev, "%s: Peer device supports scrambling.\n", __func__);
		ret = ufshcd_dme_get(hba, UIC_ARG_MIB(PA_SCRAMBLING), scrambling);
		if (ret) {
			dev_err(hba->dev, "%s: Failed to get UFS HC scrambling status, ret=%d!\n",
				__func__, ret);
		}
	}

	pm_runtime_put_sync(hba->dev);
	up(&hba->host_sem);

	return ret;
}
#endif

static ssize_t power_mode_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	struct ufs_hba *hba = dev_get_drvdata(dev);
	static const char * const names[] = {
		"INVALIDMODE",
		"FASTMODE",
		"SLOWMODE",
		"INVALIDMODE",
		"FASTAUTOMODE",
		"SLOWAUTOMODE",
		"INVALIDMODE",
	};
#if IS_ENABLED(CONFIG_XRING_DEBUG) || IS_ENABLED(CONFIG_XRING_UFS_DEBUG)
	static const char * const scrambles[] = {
		"OFF",
		"ON",
		"PEER_UNSUPPORT",
	};
	u32 scrambling = 0xFFFFFFFF;
	u32 peer_scrambling = 0xFFFFFFFF;
	u32 scrambling_index = 0x0;
	int ret = 0;

	ret = get_current_scrambling(hba, &scrambling, &peer_scrambling);
	if (ret) {
		dev_err(hba->dev, "%s: Failed to get UFS HC scrambling status, ret=%d!\n",
					__func__, ret);
		return -EINVAL;
	}

	dev_info(hba->dev, "%s: peer_scrambling=%u, scrambling=%u.\n",
					__func__, peer_scrambling, scrambling);
	if (peer_scrambling == 0x0) {
		scrambling_index = 2;
	} else if (peer_scrambling == 0x1) {
		if (scrambling == 0x0 || scrambling == 0x1) {
			scrambling_index = scrambling;
		} else {
			dev_err(hba->dev, "%s: Unknown UFS HC scrambling state, scrambling=%u.\n",
					__func__, scrambling);
		}
	} else {
		dev_err(hba->dev, "%s: Unknown peer scrambling state, peer_scrambling=%u.\n",
					__func__, peer_scrambling);
		return -EINVAL;
	}

	/* Print current power info */
	return sysfs_emit(buf,
		"[Rx,Tx]: Gear[%u,%u], Lane[%u,%u], PWR[%s ,%s ], Rate-%c , Scrambling-%s\n",
		hba->pwr_info.gear_rx, hba->pwr_info.gear_tx,
		hba->pwr_info.lane_rx, hba->pwr_info.lane_tx,
		names[hba->pwr_info.pwr_rx],
		names[hba->pwr_info.pwr_tx],
		hba->pwr_info.hs_rate == PA_HS_MODE_B ? 'B' : 'A',
		scrambles[scrambling_index]);
#else
	return sysfs_emit(buf,
		"[Rx,Tx]: Gear[%d,%d], Lane[%d,%d], PWR[%s,%s], Rate-%c\n",
		hba->pwr_info.gear_rx, hba->pwr_info.gear_tx,
		hba->pwr_info.lane_rx, hba->pwr_info.lane_tx,
		names[hba->pwr_info.pwr_rx],
		names[hba->pwr_info.pwr_tx],
		hba->pwr_info.hs_rate == PA_HS_MODE_B ? 'B' : 'A');
#endif
}

#if IS_ENABLED(CONFIG_XRING_DEBUG) || IS_ENABLED(CONFIG_XRING_UFS_DEBUG)
static bool convert_to_u32(const char *source,
			const char * const attr_list[], int num_attr_list, u32 *target)
{
	int index;

	for (index = 0; index < num_attr_list; index++) {
		if (strcmp(source, attr_list[index]) == 0) {
			*target = index;
			return true;
		}
	}

	return false;
}

static int get_power_mode_pwr_rx_tx(struct ufs_hba *hba,
					const char *source, u32 *target, bool is_rx)
{
	static const char * const names[] = {
		"INVALIDMODE",
		"FASTMODE",
		"SLOWMODE",
		"INVALIDMODE",
		"FASTAUTOMODE",
		"SLOWAUTOMODE",
		"INVALIDMODE",
		"DONTCHANGE",
	};

	if (!convert_to_u32(source, names, ARRAY_SIZE(names), target)) {
		dev_err(hba->dev, "%s: Invalid value for pwr_rx!\n", __func__);
		return -EINVAL;
	}

	if (*target == UNCHANGED) {
		if (is_rx)
			*target = hba->pwr_info.pwr_rx;
		else
			*target = hba->pwr_info.pwr_tx;
	}

	return 0;
}

static int get_power_mode_hs_rate(struct ufs_hba *hba,
					const char *source, u32 *target)
{
	static const char * const rates[] = {
		"DONTCHANGE",
		"A",
		"B",
	};

	if (!convert_to_u32(source, rates, ARRAY_SIZE(rates), target)) {
		dev_err(hba->dev, "%s: Invalid value for hs_rate!\n", __func__);
		return -EINVAL;
	}

	if (*target == PA_HS_MODE_UNCHANGE)
		*target = hba->pwr_info.hs_rate;

	return 0;
}

static int get_power_mode_scrambling(struct ufs_hba *hba,
					const char *source, u32 *target)
{
	static const char * const scrambles[] = {
		"OFF",
		"ON",
		"DONTCHANGE",
	};
	int ret = 0;
	u32 peer_scrambling = 0xFFFFFFFF;

	if (!convert_to_u32(source, scrambles, ARRAY_SIZE(scrambles), target)) {
		dev_err(hba->dev, "%s: Invalid value for scrambling!\n", __func__);
		return -EINVAL;
	}

	if (*target == PA_SCRAMBLING_UNCHANGE) {
		ret = get_current_scrambling(hba, target, &peer_scrambling);
		if (ret) {
			dev_err(hba->dev, "%s: Failed to get UFS HC scrambling status, ret=%d!\n",
				__func__, ret);
			return -EINVAL;
		}
	}

	return 0;
}

static int get_power_mode_gear_rx_tx(struct ufs_hba *hba,
							struct ufs_pa_layer_attr *pwr_info)
{
	if (pwr_info->pwr_rx == FAST_MODE || pwr_info->pwr_rx == FASTAUTO_MODE) {
		if (pwr_info->gear_rx == UFS_HS_DONT_CHANGE) {
			pwr_info->gear_rx = hba->pwr_info.gear_rx;
		} else if (pwr_info->gear_rx < UFS_HS_G1 || pwr_info->gear_rx > UFS_HS_G5) {
			dev_err(hba->dev, "%s: Invalid value for gear_rx:%d, pwr_rx=%u!!\n",
				__func__, pwr_info->gear_rx, pwr_info->pwr_rx);
			return -EINVAL;
		}
	} else if (pwr_info->pwr_rx == SLOW_MODE || pwr_info->pwr_rx == SLOWAUTO_MODE) {
		if (pwr_info->gear_rx == UFS_PWM_DONT_CHANGE) {
			pwr_info->gear_rx = hba->pwr_info.gear_rx;
		} else if (pwr_info->gear_rx < UFS_PWM_G1 || pwr_info->gear_rx > UFS_PWM_G7) {
			dev_err(hba->dev, "%s: Invalid value for gear_rx:%d, pwr_rx=%u!!\n",
				__func__, pwr_info->gear_rx, pwr_info->pwr_rx);
			return -EINVAL;
		}
	} else {
		dev_err(hba->dev, "%s: Invalid value for pwr_rx: %d!\n",
			__func__, pwr_info->pwr_rx);
		return -EINVAL;
	}

	if (pwr_info->pwr_tx == FAST_MODE || pwr_info->pwr_tx == FASTAUTO_MODE) {
		if (pwr_info->gear_tx == UFS_HS_DONT_CHANGE) {
			pwr_info->gear_tx = hba->pwr_info.gear_tx;
		} else if (pwr_info->gear_tx < UFS_HS_G1 || pwr_info->gear_tx > UFS_HS_G5) {
			dev_err(hba->dev, "%s: Invalid value for gear_tx:%d, pwr_tx=%u!\n",
				__func__, pwr_info->gear_tx, pwr_info->pwr_tx);
			return -EINVAL;
		}
	} else if (pwr_info->pwr_tx == SLOW_MODE || pwr_info->pwr_tx == SLOWAUTO_MODE) {
		if (pwr_info->gear_tx == UFS_PWM_DONT_CHANGE) {
			pwr_info->gear_tx = hba->pwr_info.gear_tx;
		} else if (pwr_info->gear_tx < UFS_PWM_G1 || pwr_info->gear_tx > UFS_PWM_G7) {
			dev_err(hba->dev, "%s: Invalid value for gear_tx:%d, pwr_tx=%u!\n",
				__func__, pwr_info->gear_tx, pwr_info->pwr_tx);
			return -EINVAL;
		}
	} else {
		dev_err(hba->dev, "%s: Invalid value for pwr_tx: %d!\n",
			__func__, pwr_info->pwr_tx);
		return -EINVAL;
	}

	return 0;
}

static int get_power_mode_lane_rx_tx(struct ufs_hba *hba,
							struct ufs_pa_layer_attr *pwr_info)
{
	if (pwr_info->lane_rx == UFS_LANE_DONT_CHANGE) {
		pwr_info->lane_rx = hba->pwr_info.lane_rx;
	} else if (pwr_info->lane_rx < UFS_LANE_1 || pwr_info->lane_rx > UFS_LANE_2) {
		dev_err(hba->dev, "%s: Invalid value for lane_rx: %d!\n",
			__func__, pwr_info->lane_rx);
		return -EINVAL;
	}

	if (pwr_info->lane_tx == UFS_LANE_DONT_CHANGE) {
		pwr_info->lane_tx = hba->pwr_info.lane_tx;
	} else if (pwr_info->lane_tx < UFS_LANE_1 || pwr_info->lane_tx > UFS_LANE_2) {
		dev_err(hba->dev, "%s: Invalid value for lane_tx: %d!\n",
			__func__, pwr_info->lane_tx);
		return -EINVAL;
	}

	return 0;
}

static int get_power_mode_attr(struct ufs_hba *hba, const char *buf,
					struct ufs_pa_layer_attr *pwr_info, u32 *scrambling)
{
	char pwr_rx[50] = { 0 };
	char pwr_tx[50] = { 0 };
	char hs_rate[50] = { 0 };
	char scramble[50] = { 0 };
	int ret = 0;

	ret = sscanf(buf, "[Rx,Tx]: Gear[%u,%u], Lane[%u,%u], PWR[%20s ,%20s ], Rate-%10s , Scrambling-%10s",
		&pwr_info->gear_rx, &pwr_info->gear_tx, &pwr_info->lane_rx,
		&pwr_info->lane_tx, pwr_rx, pwr_tx, hs_rate, scramble);
	if (ret != 8) {
		dev_err(hba->dev, "%s: Invalid input format for UFS power_mode:%s, ret = %d!\n",
			__func__, buf, ret);
		return -EINVAL;
	}

	dev_info(hba->dev,
		"%s:[Rx,Tx]: Gear[%u,%u], Lane[%u,%u], PWR[%s ,%s ], Rate-%s , Scrambling-%s\n",
		__func__, pwr_info->gear_rx, pwr_info->gear_tx,
		pwr_info->lane_rx, pwr_info->lane_tx,
		pwr_rx, pwr_tx,
		hs_rate, scramble);

	if (get_power_mode_pwr_rx_tx(hba, pwr_rx, &pwr_info->pwr_rx, true)) {
		dev_err(hba->dev, "%s: Invalid input attribute value for pwr_rx=%s!\n",
			__func__, pwr_rx);
		return -EINVAL;
	}

	if (get_power_mode_pwr_rx_tx(hba, pwr_tx, &pwr_info->pwr_tx, false)) {
		dev_err(hba->dev, "%s: Invalid input attribute value for pwr_tx=%s!\n",
			__func__, pwr_tx);
		return -EINVAL;
	}

	if (get_power_mode_hs_rate(hba, hs_rate, &pwr_info->hs_rate)) {
		dev_err(hba->dev, "%s: Invalid input attribute value for hs_rate=%s!\n",
			__func__, hs_rate);
		return -EINVAL;
	}

	if (get_power_mode_scrambling(hba, scramble, scrambling)) {
		dev_err(hba->dev, "%s: Invalid input attribute value for scrambling=%s!\n",
			__func__, scramble);
		return -EINVAL;
	}

	if (get_power_mode_gear_rx_tx(hba, pwr_info)) {
		dev_err(hba->dev, "%s: Invalid input attribute value for Gear[%d,%d]!\n",
			__func__, pwr_info->gear_rx, pwr_info->gear_tx);
		return -EINVAL;
	}

	if (get_power_mode_lane_rx_tx(hba, pwr_info)) {
		dev_err(hba->dev, "%s: Invalid input attribute value for Lane[%d,%d]!\n",
			__func__, pwr_info->lane_rx, pwr_info->lane_tx);
		return -EINVAL;
	}

	return 0;
}

/*
 * Determine the number of pending commands by counting the bits in the SCSI
 * device budget maps. This approach has been selected because a bit is set in
 * the budget map before scsi_host_queue_ready() checks the host_self_blocked
 * flag. The host_self_blocked flag can be modified by calling
 * scsi_block_requests() or scsi_unblock_requests().
 */
static u32 xring_ufshcd_pending_cmds(struct ufs_hba *hba)
{
	const struct scsi_device *sdev;
	u32 pending = 0;

	lockdep_assert_held(hba->host->host_lock);
	__shost_for_each_device(sdev, hba->host)
		pending += sbitmap_weight(&sdev->budget_map);

	return pending;
}

/*
 * Wait until all pending SCSI commands and TMFs have finished or the timeout
 * has expired.
 *
 * Return: 0 upon success; -EBUSY upon timeout.
 */
static int xring_ufshcd_wait_for_doorbell_clr(struct ufs_hba *hba,
					u64 wait_timeout_us)
{
	unsigned long flags;
	int ret = 0;
	u32 tm_doorbell;
	u32 tr_pending;
	bool timeout = false, do_last_check = false;
	ktime_t start;

	ufshcd_hold(hba);
	spin_lock_irqsave(hba->host->host_lock, flags);
	/*
	 * Wait for all the outstanding tasks/transfer requests.
	 * Verify by checking the doorbell registers are clear.
	 */
	start = ktime_get();
	do {
		if (hba->ufshcd_state != UFSHCD_STATE_OPERATIONAL) {
			ret = -EBUSY;
			goto out;
		}

		tm_doorbell = ufshcd_readl(hba, REG_UTP_TASK_REQ_DOOR_BELL);
		tr_pending = xring_ufshcd_pending_cmds(hba);
		if (!tm_doorbell && !tr_pending) {
			timeout = false;
			break;
		} else if (do_last_check) {
			break;
		}

		spin_unlock_irqrestore(hba->host->host_lock, flags);
		io_schedule_timeout(msecs_to_jiffies(20));
		if (ktime_to_us(ktime_sub(ktime_get(), start)) >
		    wait_timeout_us) {
			dev_info(hba->dev, "%s: Failed to wait for doorbell clr, tr_pending = %u !\n",
				__func__, tr_pending);
			timeout = true;
			/*
			 * We might have scheduled out for long time so make
			 * sure to check if doorbells are cleared by this time
			 * or not.
			 */
			do_last_check = true;
		}
		spin_lock_irqsave(hba->host->host_lock, flags);
	} while (tm_doorbell || tr_pending);

	if (timeout) {
		dev_err(hba->dev,
			"%s: timedout waiting for doorbell to clear (tm=0x%x, tr=0x%x)\n",
			__func__, tm_doorbell, tr_pending);
		ret = -EBUSY;
	}
out:
	spin_unlock_irqrestore(hba->host->host_lock, flags);
	ufshcd_release(hba);
	return ret;
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
static void xring_ufshcd_scsi_unblock_requests(struct ufs_hba *hba)
{
	if (atomic_dec_and_test(&hba->scsi_block_reqs_cnt))
		scsi_unblock_requests(hba->host);
}

static void xring_ufshcd_scsi_block_requests(struct ufs_hba *hba)
{
	if (atomic_inc_return(&hba->scsi_block_reqs_cnt) == 1)
		scsi_block_requests(hba->host);
}
#else
static void xring_ufshcd_scsi_unblock_requests(struct ufs_hba *hba)
{
	blk_mq_unquiesce_tagset(&hba->host->tag_set);
}

static void xring_ufshcd_scsi_block_requests(struct ufs_hba *hba)
{
	blk_mq_quiesce_tagset(&hba->host->tag_set);
}
#endif
/*
 * Wait until all pending SCSI commands and TMFs have finished or the timeout
 * has expired.
 *
 * Return: 0 upon success; -EBUSY upon timeout.
 */
static int ufshcd_power_mode_change_prepare(struct ufs_hba *hba, u64 timeout_us)
{
	int ret = 0;

	xring_ufshcd_scsi_block_requests(hba);

	if (xring_ufshcd_wait_for_doorbell_clr(hba, timeout_us)) {
		ret = -EBUSY;
		xring_ufshcd_scsi_unblock_requests(hba);
		goto out;
	}

	/* let's not get into low power until clock scaling is completed */
	ufshcd_hold(hba);

out:
	return ret;
}

static void ufshcd_power_mode_change_unprepare(struct ufs_hba *hba)
{
	xring_ufshcd_scsi_unblock_requests(hba);
	ufshcd_release(hba);
}

static int ufshcd_power_mode_change(struct ufs_hba *hba,
					struct ufs_pa_layer_attr *pwr_info, u32 scrambling)
{
	int ret = 0;
	u32 peer_scrambling = 0xFFFFFFFF;
#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
	enum ufshcd_pmc_policy force_pmc = UFSHCD_PMC_POLICY_DONT_FORCE;
#endif
	ret =  ufshcd_power_mode_change_prepare(hba, DOORBELL_CLR_TOUT_US);
	if (ret) {
		dev_err(hba->dev, "%s: Failed to prepare for power mode change,ret= %d\n",
			__func__, ret);
		return ret;
	}

	down(&hba->host_sem);
	pm_runtime_get_sync(hba->dev);

	/* Check whether the peer supports scrambling */
	ret = ufshcd_dme_peer_get(hba, UIC_ARG_MIB(PA_PEERSCRAMBLING),
				  &peer_scrambling);
	if (ret) {
		dev_err(hba->dev, "%s: Failed to get peer scrambling status, ret=%d!\n",
			__func__, ret);
	}

	if (peer_scrambling == 0x1) {
		ret = ufshcd_dme_set(hba, UIC_ARG_MIB(PA_SCRAMBLING), scrambling);
		if (ret)
			dev_err(hba->dev, "%s: Failed to set scrambling!,ret= %d\n", __func__, ret);
#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
		hba->force_pmc = 1;
#else
		force_pmc = UFSHCD_PMC_POLICY_FORCE;
#endif
	} else if (peer_scrambling == 0x0) {
		dev_info(hba->dev, "%s: Not set scrambling because peer don't support scrambling!\n",
			__func__);
	} else {
		dev_err(hba->dev, "%s: Unknown peer scrambling state, peer_scrambling=%u\n",
			__func__, peer_scrambling);
	}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	ret = ufshcd_config_pwr_mode(hba, pwr_info);
#else
	ret = ufshcd_config_pwr_mode(hba, pwr_info, force_pmc);
#endif
	if (ret) {
		dev_err(hba->dev, "%s: Failed to switch power mode to target,ret= %d\n",
			__func__, ret);
	}
	pm_runtime_put_sync(hba->dev);
	up(&hba->host_sem);

	ufshcd_power_mode_change_unprepare(hba);
	return ret;
}

static int switch_to_pwm_g1(struct ufs_hba *hba,
			struct ufs_pa_layer_attr *pwr_info, u32 scrambling)
{
	int ret = 0;
	struct ufs_pa_layer_attr slow_mode_pwr_info = { 0 };

	slow_mode_pwr_info.gear_rx = UFS_PWM_G1;
	slow_mode_pwr_info.gear_tx = UFS_PWM_G1;
	slow_mode_pwr_info.lane_rx = pwr_info->lane_rx;
	slow_mode_pwr_info.lane_tx = pwr_info->lane_tx;
	slow_mode_pwr_info.pwr_rx = SLOW_MODE;
	slow_mode_pwr_info.pwr_tx = SLOW_MODE;

	ret = ufshcd_power_mode_change(hba, &slow_mode_pwr_info, scrambling);
	return ret;
}

static ssize_t power_mode_store(struct device *dev, struct device_attribute *attr,
			   const char *buf, size_t count)
{
	struct ufs_hba *hba = dev_get_drvdata(dev);
	struct ufs_pa_layer_attr pwr_info = { 0 };
	u32 scrambling = 0;
	int ret = 0;

	ret = get_power_mode_attr(hba, buf, &pwr_info, &scrambling);
	if (ret) {
		dev_err(hba->dev, "%s: Failed to get power mode attribute (ret = %d)\n",
			__func__, ret);
		return ret;
	}

	dev_info(hba->dev,
		"%s:[Rx,Tx]: Gear[%u,%u], Lane[%u,%u], PWR[%u,%u], Rate-%u, Scrambling-%u\n",
		__func__, pwr_info.gear_rx, pwr_info.gear_tx,
		pwr_info.lane_rx, pwr_info.lane_tx,
		pwr_info.pwr_rx, pwr_info.pwr_tx,
		pwr_info.hs_rate, scrambling);

	/*
	 * Switch between different rate types, we first cut back to the lower speed:
	 * Rate-A  --> Rate-B
	 * Rate-B  --> Rate-A
	 */
	if ((pwr_info.pwr_rx == FAST_MODE || pwr_info.pwr_rx == FASTAUTO_MODE ||
			pwr_info.pwr_tx == FAST_MODE || pwr_info.pwr_tx == FASTAUTO_MODE) &&
			pwr_info.hs_rate != hba->pwr_info.hs_rate) {
		ufs_set_hs_mode(pwr_info.hs_rate);

		ufs_set_work_mode(UFS_PWM_MODE);
		dev_info(hba->dev, "%s: Switch to different rate, need to switch slow mode:PWM_G1.\n",
			__func__);
		ret = switch_to_pwm_g1(hba, &pwr_info, scrambling);
		if (ret) {
			dev_err(hba->dev, "%s: Failed switch to SLOW_MODE (ret = %d)\n",
				__func__, ret);
			return ret;
		}
	}

	ufs_set_work_mode(UFS_HS_MODE);
	if (pwr_info.pwr_rx == SLOW_MODE || pwr_info.pwr_rx == SLOWAUTO_MODE ||
			pwr_info.pwr_tx == SLOW_MODE || pwr_info.pwr_tx == SLOWAUTO_MODE) {
		ufs_set_work_mode(UFS_PWM_MODE);
	}
	dev_info(hba->dev, "%s: Start switching to target power mode.\n", __func__);
	ret = ufshcd_power_mode_change(hba, &pwr_info, scrambling);
	if (ret) {
		dev_err(hba->dev, "%s: Failed to change power mode (ret = %d)\n",
			__func__, ret);
	}

	return ret < 0 ? (ssize_t)ret : count;
}
static DEVICE_ATTR_RW(power_mode);
#else
static DEVICE_ATTR_RO(power_mode);
#endif

static ssize_t bootlu_sel_show(struct device *dev, struct device_attribute *attr,
			  char *buf)
{
	int ret;
	uint value;
	struct ufs_hba *hba = dev_get_drvdata(dev);

	down(&hba->host_sem);
	pm_runtime_get_sync(hba->dev);
	ret = ufshcd_query_attr_retry(hba, UPIU_QUERY_OPCODE_READ_ATTR,
		QUERY_ATTR_IDN_BOOT_LU_EN, 0, 0, &value);
	pm_runtime_put_sync(hba->dev);
	up(&hba->host_sem);
	if (ret) {
		dev_err(hba->dev, "%s: Failed to read bootlu attr (ret = %d)\n", __func__, ret);
		goto out;
	}
	ret = sysfs_emit(buf, "%d\n", value);

out:
	return ret;
}

static ssize_t bootlu_sel_store(struct device *dev, struct device_attribute *attr,
			   const char *buf, size_t count)
{
	struct ufs_hba *hba = dev_get_drvdata(dev);
	unsigned int bootlu_sel;
	ssize_t ret;

	if (kstrtouint(buf, 0, &bootlu_sel))
		return -EINVAL;

	if (bootlu_sel != 1 && bootlu_sel != 2)
		return -EINVAL;

	down(&hba->host_sem);
	pm_runtime_get_sync(hba->dev);
	ret = ufshcd_query_attr_retry(hba, UPIU_QUERY_OPCODE_WRITE_ATTR,
		QUERY_ATTR_IDN_BOOT_LU_EN, 0, 0, &bootlu_sel);
	pm_runtime_put_sync(hba->dev);
	up(&hba->host_sem);
	return ret < 0 ? ret : count;
}
static DEVICE_ATTR_RW(bootlu_sel);

static ssize_t hibern8_stat_show(struct device *dev,
				 struct device_attribute *attr, char *buf)
{
	u32 stat;
	int ret;
	struct ufs_hba *hba = dev_get_drvdata(dev);
	struct ufs_xring_host *host = ufshcd_get_variant(hba);

	down(&hba->host_sem);
	ufshcd_hold(hba);

	stat = xr_ufs_readl(host->ufs_sctrl_mmio, UFS_SYS_CTRL_DWC_UFSHC_STAT);
	ufshcd_release(hba);
	up(&hba->host_sem);
	if (stat & BIT(5))
		ret = sysfs_emit(buf, "h8 state.\n");
	else
		ret = sysfs_emit(buf, "work state.\n");

	return ret;
}
static DEVICE_ATTR_RO(hibern8_stat);

static ssize_t device_temp_show(struct device *dev,
				 struct device_attribute *attr, char *buf)
{
	int ret;
	uint value = 0;
	struct ufs_hba *hba = dev_get_drvdata(dev);

	if (hba->caps & UFSHCD_CAP_TEMP_NOTIF) {
		down(&hba->host_sem);
		pm_runtime_get_sync(hba->dev);
		ret = ufshcd_query_attr_retry(hba, UPIU_QUERY_OPCODE_READ_ATTR,
			QUERY_ATTR_IDN_CASE_ROUGH_TEMP, 0, 0, &value);
		pm_runtime_put_sync(hba->dev);
		up(&hba->host_sem);
		if (ret) {
			dev_err(hba->dev, "%s: Failed to read temp attr (ret = %d)\n", __func__, ret);
			goto out;
		}
	}
	ret = sysfs_emit(buf, "%d\n", value - 80);

out:
	return ret;
}
static DEVICE_ATTR_RO(device_temp);

static ssize_t throtting_stat_show(struct device *dev,
				 struct device_attribute *attr, char *buf)
{
	int ret;
	uint value;
	struct ufs_hba *hba = dev_get_drvdata(dev);

	down(&hba->host_sem);
	pm_runtime_get_sync(hba->dev);
	ret = ufshcd_query_attr_retry(hba, UPIU_QUERY_OPCODE_READ_ATTR,
		QUERY_ATTR_IDN_THROTTING_STATUS, 0, 0, &value);
	pm_runtime_put_sync(hba->dev);
	up(&hba->host_sem);
	if (ret) {
		dev_err(hba->dev, "%s: Failed to read throtting_stat attr (ret = %d)\n", __func__, ret);
		goto out;
	}

	ret = sysfs_emit(buf, "%d\n", value);

out:
	return ret;
}
static DEVICE_ATTR_RO(throtting_stat);


static struct attribute *ufs_xring_sysfs_attrs[] = {
	&dev_attr_power_mode.attr,
	&dev_attr_bootlu_sel.attr,
	&dev_attr_hibern8_stat.attr,
	&dev_attr_device_temp.attr,
	&dev_attr_throtting_stat.attr,
	NULL
};

static const struct attribute_group ufs_xring_sysfs_group = {
	.name = "xring-ufs",
	.attrs = ufs_xring_sysfs_attrs,
};

int ufs_xring_init_sysfs(struct ufs_hba *hba)
{
	int ret;

	ret = sysfs_create_group(&hba->dev->kobj, &ufs_xring_sysfs_group);
	if (ret)
		dev_err(hba->dev, "%s: Failed to create xring sysfs group (ret = %d)\n",
				__func__, ret);

	ret = sysfs_create_link(&hba->dev->parent->kobj, &hba->dev->kobj, "ufshc");
	if (ret)
		dev_err(hba->dev, "%s: Failed to create xring sysfs link (ret = %d)\n",
				__func__, ret);

	return ret;
}
