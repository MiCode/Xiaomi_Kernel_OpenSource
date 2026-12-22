// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#include <linux/i3c/master.h>
#include <linux/platform_device.h>
#include <linux/clk.h>
#include <linux/err.h>
#include <linux/errno.h>
#include <linux/atomic.h>
#include <linux/delay.h>
#include <linux/gpio/consumer.h>
#include <soc/xring/xr_hwspinlock.h>

#include "dw-i3c-master.h"

#define RECOVERY_NDELAY		5000
#define RECOVERY_CLK_CNT	9
#define RECOVERY_LOOP		(RECOVERY_CLK_CNT * 2)

int i3c_irq_lock(struct dw_i3c_master *master, u32 state)
{
	unsigned long flags;

	if (!master) {
		pr_err("i3c controller not initialized.\n");
		return -EINVAL;
	}

	spin_lock_irqsave(&master->irq_running_lock, flags);
	master->i3c_status = state;
	spin_unlock_irqrestore(&master->irq_running_lock, flags);

	return 0;
}

int i3c_prepare_clk(struct dw_i3c_master *master, u8 flag)
{
	int ret = 0;

	/**
	 * Optional interface clock.
	 * clk_prepare_enable <---> clk_disable_unprepare
	 */
	switch (flag) {
	case I3C_CLK_PREPARE_ENABLE:
		ret = clk_prepare_enable(master->pclk);
		if (ret)
			return ret;

		ret = clk_prepare_enable(master->core_clk);
		if (ret) {
			clk_disable_unprepare(master->pclk);
			return ret;
		}

		master->clk_cnt++;
		pr_debug("i3c-%u, I3C_CLK_PREPARE_ENABLE, clk_cnt: %u\n", master->i3c_bus_id, master->clk_cnt);

		return ret;
	case I3C_CLK_DISABLE_UNPREPARE:
		clk_disable_unprepare(master->core_clk);
		clk_disable_unprepare(master->pclk);

		master->clk_cnt--;
		pr_debug("i3c-%u, I3C_CLK_DISABLE_UNPREPARE, clk_cnt: %u\n", master->i3c_bus_id, master->clk_cnt);

		return 0;
	case I3C_CLK_ENABLE:
		ret = clk_enable(master->pclk);
		if (ret)
			return ret;

		ret = clk_enable(master->core_clk);
		if (ret) {
			clk_disable(master->pclk);
			return ret;
		}

		master->clk_cnt++;
		pr_debug("i3c-%u, I3C_CLK_ENABLE, clk_cnt: %u\n", master->i3c_bus_id, master->clk_cnt);

		return ret;
	case I3C_CLK_DISABLE:
		clk_disable(master->core_clk);
		clk_disable(master->pclk);

		master->clk_cnt--;
		pr_debug("i3c-%u, I3C_CLK_DISABLE, clk_cnt: %u\n", master->i3c_bus_id, master->clk_cnt);

		return 0;
	default:
		dev_err(master->dev, "invalid clk cmd.\n");
		ret = -EINVAL;
		break;
	}

	return ret;
}

int i3c_pinsctrl(struct dw_i3c_master *master, const char *name)
{
	struct pinctrl_state *state;
	int ret;

	if (!master) {
		pr_err("i3c controller not initialized.\n");
		return -ENODEV;
	}

	if (master->share_pinctrl)
		return 0;

	if (master->pinctrl_flag != PINCTRL_ALREADY_INIT) {
		master->pinctrl = devm_pinctrl_get(master->dev);
		if (IS_ERR(master->pinctrl))
			return PINCTRL_CONFIG_ERROR;

		master->pinctrl_flag = PINCTRL_ALREADY_INIT;
	}

	state = pinctrl_lookup_state(master->pinctrl, name);
	if (IS_ERR(state)) {
		devm_pinctrl_put(master->pinctrl);
		master->pinctrl_flag = 0;
		return PINCTRL_CONFIG_ERROR;
	}

	ret = pinctrl_select_state(master->pinctrl, state);
	if (ret < 0) {
		devm_pinctrl_put(master->pinctrl);
		master->pinctrl_flag = 0;
		return PINCTRL_CONFIG_ERROR;
	}

	return 0;
}

int i3c_generic_scl_recovery(struct dw_i3c_master *master)
{
	int i = 0;
	int scl = 1; /* default high */
	int ret = 0;

	if (!master) {
		pr_err("i3c controller not initialized.\n");
		return -EINVAL;
	}

	if (!master->scl_gpiod && !master->sda_gpiod) {
		dev_err(master->dev, "no i3c gpio recovery mode.\n");
		return 0;
	}

	ret = i3c_pinsctrl(master, PINCTRL_STATE_SLEEP);  /* gpio mode */
	if (ret < 0) {
		dev_warn(master->dev, "pins are not configured to gpio, ret = %d\n", ret);
		return ret;
	}

	/* SCL high, SDA high */
	gpiod_direction_output(master->scl_gpiod, scl);
	ndelay(RECOVERY_NDELAY);
	gpiod_direction_output(master->sda_gpiod, scl);
	ndelay(RECOVERY_NDELAY);

	/**
	 * By this time SCL is high, as we need to give 9 falling-rising edges.
	 * M3: SDA must stay high while SCL toggles to release stuck slaves.
	 */
	while (i < RECOVERY_LOOP) {
		scl = !scl;
		gpiod_direction_output(master->scl_gpiod, scl);
		ndelay(RECOVERY_NDELAY);
		i++;
	}

	ret = i3c_pinsctrl(master, PINCTRL_STATE_DEFAULT); /* SDA/SCL mode */
	if (ret < 0) {
		dev_warn(master->dev, "pins are not configured to i3c, ret = %d\n", ret);
		return ret;
	}

	return ret;
}

int i3c_init_recovery_info(struct dw_i3c_master *master)
{
	int ret = 0;

	if (!master) {
		pr_err("i3c controller not initialized.\n");
		return -EINVAL;
	}

	master->scl_gpiod = devm_gpiod_get_optional(master->dev, "scl", GPIOD_OUT_HIGH);
	if (IS_ERR_OR_NULL(master->scl_gpiod)) {
		ret = PTR_ERR(master->scl_gpiod);
		dev_err(master->dev, "dts not config scl gpio, ret = %d\n", ret);
		return -ENOTSUPP;
	}

	master->sda_gpiod = devm_gpiod_get_optional(master->dev, "sda", GPIOD_IN);
	if (IS_ERR(master->sda_gpiod)) {
		ret = PTR_ERR(master->sda_gpiod);
		dev_err(master->dev, "dts not config sda gpio ret = %d\n", ret);
		return -ENOTSUPP;
	}

	dev_info(master->dev, "running with gpio recovery mode! scl%s",
			master->sda_gpiod ? ",sda" : "");

	return ret;
}

static void dw_i3c_master_restore_timing_regs(struct dw_i3c_master *master)
{
	writel(master->i3c_pp_timing, master->regs + SCL_I3C_PP_TIMING);
	writel(master->bus_free_timing, master->regs + BUS_FREE_TIMING);
	writel(master->i3c_od_timing, master->regs + SCL_I3C_OD_TIMING);
	writel(master->ext_lcnt_timing, master->regs + SCL_EXT_LCNT_TIMING);

	if (master->i2c_slv_prsnt) {
		writel(master->i2c_fmp_timing, master->regs + SCL_I2C_FMP_TIMING);
		writel(master->i2c_fm_timing, master->regs + SCL_I2C_FM_TIMING);
	}
}

void dw_i3c_master_set_intr_regs(struct dw_i3c_master *master)
{
	u32 thld_ctrl;

	thld_ctrl = readl(master->regs + QUEUE_THLD_CTRL);
	thld_ctrl &= ~(QUEUE_THLD_CTRL_RESP_BUF_MASK |
			QUEUE_THLD_CTRL_IBI_STAT_MASK |
			QUEUE_THLD_CTRL_IBI_DATA_MASK);
	thld_ctrl |= XR_IBI_STATUS_THLD | XR_IBI_DATA_THLD;
	writel(thld_ctrl, master->regs + QUEUE_THLD_CTRL);

	thld_ctrl = readl(master->regs + DATA_BUFFER_THLD_CTRL);
	thld_ctrl &= ~DATA_BUFFER_THLD_CTRL_RX_BUF;
	writel(thld_ctrl, master->regs + DATA_BUFFER_THLD_CTRL);

	writel(INTR_ALL, master->regs + INTR_STATUS);
	writel(INTR_MASTER_MASK, master->regs + INTR_STATUS_EN);
	writel(INTR_MASTER_MASK, master->regs + INTR_SIGNAL_EN);

#if IS_ENABLED(CONFIG_XRING_I3C_IBI)
	master->sir_rej_mask = IBI_REQ_REJECT_ALL;
	writel(master->sir_rej_mask, master->regs + IBI_SIR_REQ_REJECT);
	writel(master->sir_rej_mask, master->regs + IBI_MR_REQ_REJECT);
#endif
}

static void dw_i3c_master_restore_addrs(struct dw_i3c_master *master)
{
	u32 pos, reg_val;

	writel(DEV_ADDR_DYNAMIC_ADDR_VALID | DEV_ADDR_DYNAMIC(master->master_dyn_addr),
		master->regs + DEVICE_ADDR);

	/* can be skipped for 1-to-1 mapping */
	for (pos = 0; pos < master->maxdevs; pos++) {
		if (master->free_pos & BIT(pos))
			continue;

		if (master->devs[pos].is_i2c_addr)
			reg_val = DEV_ADDR_TABLE_LEGACY_I2C_DEV |
				DEV_ADDR_TABLE_STATIC_ADDR(master->devs[pos].addr);
		else
			reg_val = DEV_ADDR_TABLE_DYNAMIC_ADDR(master->devs[pos].addr);

		writel(reg_val, master->regs + DEV_ADDR_TABLE_LOC(master->datstartaddr, pos));
	}
}

static int i3c_master_init(struct dw_i3c_master *master)
{
	/* restore scl/sda timing */
	dw_i3c_master_restore_timing_regs(master);

	/* configure interrupt threshold and enable interrupts */
	dw_i3c_master_set_intr_regs(master);

	/* restore device address table */
	dw_i3c_master_restore_addrs(master);

	/* enable controller */
	dw_i3c_master_enable(master);

	return 0;
}

int i3c_runtime_suspend(struct device *dev)
{
	struct dw_i3c_master *master = dev_get_drvdata(dev);
	int ret;

	if (master->base.init_done != true) {
		pr_debug("i3c-%u, registering, defer suspend\n", master->i3c_bus_id);
		return 0;
	}

	/* disable irq at GIC level, no sleep */
	disable_hardirq(master->irq);

	/* disable controller */
	dw_i3c_master_disable(master);

	/* disable clocks */
	ret = i3c_prepare_clk(master, I3C_CLK_DISABLE);
	if (ret) {
		dev_err(dev, "prepare clk failed, ret = %d\n", ret);
		return ret;
	}

	/* configure pins for low power */
	ret = i3c_pinsctrl(master, PINCTRL_STATE_SLEEP);
	if (ret < 0)
		dev_warn(dev, "pins are not configured to sleep, ret = %d\n", ret);

	/* pinctrl failure is non-fatal here, critical ops already done */
	return 0;
}

int i3c_runtime_resume(struct device *dev)
{
	struct dw_i3c_master *master = dev_get_drvdata(dev);
	int ret;

	if (master->base.init_done != true) {
		pr_debug("i3c-%u, registering, already resume\n", master->i3c_bus_id);
		return 0;
	}

	/* configure pins to default (I3C function) */
	ret = i3c_pinsctrl(master, PINCTRL_STATE_DEFAULT);
	if (ret < 0) {
		dev_err(dev, "pins are not configured to default, ret = %d\n", ret);
		return ret;
	}

	/* deassert reset */
	ret = i3c_deassert_rst(master, true);
	if (ret < 0) {
		dev_err(master->dev, "assert rst/prst failed, ret = %d\n", ret);
		goto deassert_rst_faild;
	}

	/* enable clocks */
	ret = i3c_prepare_clk(master, I3C_CLK_ENABLE);
	if (ret) {
		dev_err(dev, "prepare clk failed, ret = %d\n", ret);
		goto clk_en_faild;
	}

	/* restore registers */
	dw_i3c_master_set_intr_regs(master);
	dw_i3c_master_restore_timing_regs(master);
	dw_i3c_master_restore_addrs(master);

	/* enable irq after controller configured, before enable */
	enable_irq(master->irq);

	/* enable controller */
	dw_i3c_master_enable(master);

	return 0;

clk_en_faild:
	i3c_deassert_rst(master, false);
deassert_rst_faild:
	i3c_pinsctrl(master, PINCTRL_STATE_SLEEP);

	return ret;
}

int i3c_deassert_rst(struct dw_i3c_master *master, bool deassert)
{
	int ret = 0;

	if (deassert) {
		ret = reset_control_deassert(master->prst);
		if (ret < 0) {
			dev_err(master->dev, "Couldn't deassert prst control: %d\n", ret);
			return ret;
		}

		ret = reset_control_deassert(master->core_rst);
		if (ret < 0) {
			dev_err(master->dev, "Couldn't deassert rst control: %d\n", ret);
			return ret;
		}

		master->rst_cnt++;
		return ret;
	}

	ret = reset_control_assert(master->prst);
	if (ret < 0) {
		dev_err(master->dev, "%s, Couldn't assert prst: %d\n", __func__, ret);
		return ret;
	}

	ret = reset_control_assert(master->core_rst);
	if (ret < 0) {
		dev_err(master->dev, "%s, Couldn't assert rst: %d\n", __func__, ret);
		return ret;
	}
	master->rst_cnt--;

	return ret;
}

int xr_i3c_suspend(struct device *dev)
{
	struct dw_i3c_master *master = dev_get_drvdata(dev);
	unsigned long time, timeout;
	int ret = 0;

	dev_info(dev, "%s ++\n", __func__);

	/* mark suspend in progress */
	atomic_xchg(&master->i3c_sr_sta, XR_I3C_SR_SUSPEND);

	/* acquire xfer_lock to exclude ongoing transfers */
	timeout = jiffies + msecs_to_jiffies(I3C_SR_WAIT_XFER_TIMEOUT);
	while (!mutex_trylock(&master->xfer_lock)) {
		time = jiffies;
		if (time_after(time, timeout)) {
			dev_warn(dev, "%s: mutex_trylock timeout fail.\n", __func__);
			atomic_xchg(&master->i3c_sr_sta, XR_I3C_SR_RESUME);
			return -EAGAIN;
		}

		/* 1 ~ 2ms */
		usleep_range(1000, 2000);
	}

	dev_info(dev, "%s --\n", __func__);

	return ret;
}

int xr_i3c_resume(struct device *dev)
{
	struct dw_i3c_master *master = dev_get_drvdata(dev);
	int ret = 0;

	dev_info(dev, "%s ++\n", __func__);

	/* mark resumed */
	atomic_xchg(&master->i3c_sr_sta, XR_I3C_SR_RESUME);

	/* release xfer_lock */
	mutex_unlock(&master->xfer_lock);

	dev_info(dev, "%s --\n", __func__);

	return ret;
}

int i3c_bus_recovery(struct dw_i3c_master *master)
{
	int ret = 0;

	if (!master) {
		pr_err("invalid parameter.\n");
		return -EINVAL;
	}

	dev_err(master->dev, "%s, +++\n", __func__);

	if (master->share_pinctrl) {
		dev_warn(master->dev, "share-pinctrl, skip gpio recovery\n");
		return 0;
	}

	ret = i3c_prepare_clk(master, I3C_CLK_DISABLE);
	if (ret) {
		dev_err(master->dev, "disable clk failed, ret = %d\n", ret);
		return ret;
	}

	ret = i3c_deassert_rst(master, false);
	if (ret) {
		dev_err(master->dev, "assert rst/prst failed, ret = %d\n", ret);
		goto err_clk_disable;
	}

	ret = i3c_generic_scl_recovery(master);
	if (ret) {
		dev_err(master->dev, "scl recovery failed, ret = %d\n", ret);
		goto err_deassert;
	}

	ret = i3c_deassert_rst(master, true);
	if (ret) {
		dev_err(master->dev, "deassert rst/prst failed, ret = %d\n", ret);
		goto err_deassert;
	}

	ret = i3c_prepare_clk(master, I3C_CLK_ENABLE);
	if (ret) {
		dev_err(master->dev, "enable clk failed, ret = %d\n", ret);
		goto err_clk_enable;
	}

	ret = i3c_master_init(master);
	if (ret) {
		dev_err(master->dev, "master init failed, ret = %d\n", ret);
		goto err_master_init;
	}

	dev_err(master->dev, "%s, ---\n", __func__);

	return 0;

err_master_init:
	i3c_prepare_clk(master, I3C_CLK_DISABLE);
	i3c_deassert_rst(master, false);
	return ret;

err_clk_enable:
	i3c_deassert_rst(master, false);
	return ret;

err_deassert:
	i3c_deassert_rst(master, true);
	i3c_prepare_clk(master, I3C_CLK_ENABLE);
	return ret;

err_clk_disable:
	i3c_prepare_clk(master, I3C_CLK_ENABLE);
	return ret;
}

int i3c_hardware_spinlock(struct dw_i3c_master *master)
{
	int ret = 0;
	struct hwspinlock *hwlock = master->hwspin_lock;
	unsigned long time, timeout;
	uint32_t cur_mid_r = 0;
	int lock_id = master->hw_spinlock_id;

	if (!hwlock) {
		dev_err(master->dev, "Invalid hardware spinlock\n");
		return -ENODEV;
	}

	timeout = jiffies + msecs_to_jiffies(GET_HARDWARE_LOCK_TIMEOUT);

	do {
		ret = hwspin_trylock_raw(hwlock);
		if (ret == 0)  /* 0: success */
			break;

		time = jiffies;
		if (time_after(time, timeout)) {
			ret = xr_get_hwspinlock_mid(lock_id, &cur_mid_r);
			if (ret) {
				dev_err(master->dev, "Get hwspinlock(%d) mid failed\n",
					lock_id);
				return -EINVAL;
			}
			dev_err(master->dev, "Get hwspinlock(%d) timeout, used by %d\n",
				lock_id, cur_mid_r);
			return -EBUSY;
		}
		/* sleep 1000~2000 us */
		usleep_range(1000, 2000);
	} while (ret < 0);

	return ret;
}
