// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * Copyright (c) 2018 Synopsys, Inc. and/or its affiliates.
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 *
 * Author: Vitor Soares <vitor.soares@synopsys.com>
 */

#include <linux/bitops.h>
#include <linux/clk.h>
#include <linux/completion.h>
#include <linux/err.h>
#include <linux/errno.h>
#include <linux/i3c/master.h>
#include <linux/interrupt.h>
#include <linux/ioport.h>
#include <linux/iopoll.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/reset.h>
#include <linux/slab.h>
#include <linux/version.h>

#include "dw-i3c-master.h"

static u8 even_parity(u8 p)
{
	p ^= p >> 4;
	p &= 0xf;

	return (EVEN_PARITY_VAL >> p) & 1;
}

static bool dw_i3c_master_supports_ccc_cmd(struct i3c_master_controller *m,
					const struct i3c_ccc_cmd *cmd)
{
	if (cmd->ndests > 1)
		return false;

	switch (cmd->id) {
	case I3C_CCC_ENEC(true):
	case I3C_CCC_ENEC(false):
	case I3C_CCC_DISEC(true):
	case I3C_CCC_DISEC(false):
	case I3C_CCC_ENTAS(0, true):
	case I3C_CCC_ENTAS(0, false):
	case I3C_CCC_RSTDAA(true):
	case I3C_CCC_RSTDAA(false):
	case I3C_CCC_ENTDAA:
	case I3C_CCC_SETMWL(true):
	case I3C_CCC_SETMWL(false):
	case I3C_CCC_SETMRL(true):
	case I3C_CCC_SETMRL(false):
	case I3C_CCC_ENTHDR(0):
	case I3C_CCC_SETDASA:
	case I3C_CCC_SETNEWDA:
	case I3C_CCC_GETMWL:
	case I3C_CCC_GETMRL:
	case I3C_CCC_GETPID:
	case I3C_CCC_GETBCR:
	case I3C_CCC_GETDCR:
	case I3C_CCC_GETSTATUS:
	case I3C_CCC_GETMXDS:
	case I3C_CCC_GETHDRCAP:
		return true;
	default:
		return false;
	}
}

static inline struct dw_i3c_master *to_dw_i3c_master(struct i3c_master_controller *master)
{
	return container_of(master, struct dw_i3c_master, base);
}

void dw_i3c_master_disable(struct dw_i3c_master *master)
{
	writel(readl(master->regs + DEVICE_CTRL) & ~DEV_CTRL_ENABLE,
		master->regs + DEVICE_CTRL);
}

void dw_i3c_master_enable(struct dw_i3c_master *master)
{
	u32 dev_ctrl;

	dev_ctrl = readl(master->regs + DEVICE_CTRL);

	/* For now don't support Hot-Join */
	dev_ctrl |= DEV_CTRL_HOT_JOIN_NACK;

	if (master->i2c_slv_prsnt) {
		dev_ctrl |= DEV_CTRL_I2C_SLAVE_PRESENT;

		/* I3C Broadcast Address is not included for Private Transfers */
		dev_ctrl &= (~DEV_CTRL_IBA_INCLUDE);
	}

	writel(dev_ctrl | DEV_CTRL_ENABLE, master->regs + DEVICE_CTRL);

}

static int dw_i3c_master_get_addr_pos(struct dw_i3c_master *master, u8 addr)
{
	int pos;

	for (pos = 0; pos < master->maxdevs; pos++) {
		if (addr == master->devs[pos].addr)
			return pos;
	}

	return -EINVAL;
}

static int dw_i3c_master_get_free_pos(struct dw_i3c_master *master)
{
	if (!(master->free_pos & GENMASK(master->maxdevs - 1, 0)))
		return -ENOSPC;

	return ffs(master->free_pos) - 1;
}

static void dw_i3c_master_wr_tx_fifo(struct dw_i3c_master *master,
					const u8 *bytes, int nbytes)
{
	u32 tmp = 0;

	writesl(master->regs + RX_TX_DATA_PORT, bytes, nbytes / NBYTE);
	if (nbytes & NBYTE_MASK) {
		memcpy(&tmp, bytes + (nbytes & ~NBYTE_MASK), nbytes & NBYTE_MASK);
		writesl(master->regs + RX_TX_DATA_PORT, &tmp, 1);
	}
}

static void dw_i3c_master_read_fifo(struct dw_i3c_master *master, int reg, u8 *bytes, int nbytes)
{
	u32 tmp;

	readsl(master->regs + reg, bytes, nbytes / NBYTE);
	if (nbytes & NBYTE_MASK) {
		readsl(master->regs + reg, &tmp, 1);
		memcpy(bytes + (nbytes & ~NBYTE_MASK), &tmp, nbytes & NBYTE_MASK);
	}
}

static void dw_i3c_master_read_rx_fifo(struct dw_i3c_master *master, u8 *bytes, int nbytes)
{
	return dw_i3c_master_read_fifo(master, RX_TX_DATA_PORT, bytes, nbytes);
}

#if IS_ENABLED(CONFIG_XRING_I3C_IBI)
static void dw_i3c_master_read_ibi_fifo(struct dw_i3c_master *master,
					u8 *bytes, int nbytes)
{
	return dw_i3c_master_read_fifo(master, IBI_QUEUE_STATUS, bytes, nbytes);
}
#endif

static struct dw_i3c_xfer *
dw_i3c_master_alloc_xfer(struct dw_i3c_master *master, unsigned int ncmds)
{
	struct dw_i3c_xfer *xfer = NULL;

	xfer = kzalloc(struct_size(xfer, cmds, ncmds), GFP_KERNEL);
	if (!xfer)
		return NULL;

	INIT_LIST_HEAD(&xfer->node);
	xfer->ncmds = ncmds;
	xfer->ret = -ETIMEDOUT;

	return xfer;
}

static void dw_i3c_master_free_xfer(struct dw_i3c_xfer *xfer)
{
	kfree(xfer);
}

static void dw_i3c_master_start_xfer_locked(struct dw_i3c_master *master)
{
	struct dw_i3c_xfer *xfer = master->xferqueue.cur;
	unsigned int i;
	u32 thld_ctrl;

	if (!xfer)
		return;

	for (i = 0; i < xfer->ncmds; i++) {
		struct dw_i3c_cmd *cmd = &xfer->cmds[i];

		dw_i3c_master_wr_tx_fifo(master, cmd->tx_buf, cmd->tx_len);
	}

	thld_ctrl = readl(master->regs + QUEUE_THLD_CTRL);
	thld_ctrl &= ~QUEUE_THLD_CTRL_RESP_BUF_MASK;
	thld_ctrl |= QUEUE_THLD_CTRL_RESP_BUF(xfer->ncmds);
	writel(thld_ctrl, master->regs + QUEUE_THLD_CTRL);

	for (i = 0; i < xfer->ncmds; i++) {
		struct dw_i3c_cmd *cmd = &xfer->cmds[i];

		writel(cmd->cmd_hi, master->regs + COMMAND_QUEUE_PORT);
		writel(cmd->cmd_lo, master->regs + COMMAND_QUEUE_PORT);
	}
}

static void dw_i3c_master_enqueue_xfer(struct dw_i3c_master *master, struct dw_i3c_xfer *xfer)
{
	unsigned long flags;

	init_completion(&xfer->comp);
	spin_lock_irqsave(&master->xferqueue.lock, flags);
	if (master->xferqueue.cur) {
		list_add_tail(&xfer->node, &master->xferqueue.list);
	} else {
		master->xferqueue.cur = xfer;
		dw_i3c_master_start_xfer_locked(master);
	}
	spin_unlock_irqrestore(&master->xferqueue.lock, flags);
}

static void dw_i3c_master_dequeue_xfer_locked(struct dw_i3c_master *master,
						struct dw_i3c_xfer *xfer)
{
	if (master->xferqueue.cur == xfer) {
		u32 status;

		master->xferqueue.cur = NULL;

		writel(RESET_CTRL_RX_FIFO | RESET_CTRL_TX_FIFO |
			RESET_CTRL_RESP_QUEUE | RESET_CTRL_CMD_QUEUE,
			master->regs + RESET_CTRL);

		readl_poll_timeout_atomic(master->regs + RESET_CTRL, status,
			!status, DEQUEUE_XFER_DELAY_10US, DEQUEUE_XFER_TIMEOUT);
	} else {
		list_del_init(&xfer->node);
	}
}

static void dw_i3c_master_dequeue_xfer(struct dw_i3c_master *master,
					struct dw_i3c_xfer *xfer)
{
	unsigned long flags;

	spin_lock_irqsave(&master->xferqueue.lock, flags);
	dw_i3c_master_dequeue_xfer_locked(master, xfer);
	spin_unlock_irqrestore(&master->xferqueue.lock, flags);
}

static void dw_i3c_master_end_xfer_locked(struct dw_i3c_master *master, u32 isr)
{
	struct dw_i3c_xfer *xfer = master->xferqueue.cur;
	int i;
	int ret = 0;
	u32 nresp;
	struct dw_i3c_cmd *cmd = NULL;
	u32 resp;

	if (!xfer)
		return;

	nresp = readl(master->regs + QUEUE_STATUS_LEVEL);
	nresp = QUEUE_STATUS_LEVEL_RESP(nresp);

	for (i = 0; i < nresp; i++) {
		resp = readl(master->regs + RESPONSE_QUEUE_PORT);

		cmd = &xfer->cmds[RESPONSE_PORT_TID(resp)];
		cmd->rx_len = RESPONSE_PORT_DATA_LEN(resp);
		cmd->error = RESPONSE_PORT_ERR_STATUS(resp);

		if (cmd->rx_len && !cmd->error) {
			if (!cmd->rx_buf)
				dev_warn(master->dev, "rx buf NULL, but len: %u ?, resp: 0x%x, isr: 0x%x\n",
					cmd->rx_len, nresp, isr);
			else
				dw_i3c_master_read_rx_fifo(master, cmd->rx_buf, cmd->rx_len);
		}
	}

	for (i = 0; i < nresp; i++) {
		switch (xfer->cmds[i].error) {
		case RESPONSE_NO_ERROR:
			break;
		case RESPONSE_ERROR_PARITY:
		case RESPONSE_ERROR_IBA_NACK:
		case RESPONSE_ERROR_TRANSF_ABORT:
		case RESPONSE_ERROR_CRC:
		case RESPONSE_ERROR_FRAME:
			ret = -EIO;
			break;
		case RESPONSE_ERROR_OVER_UNDER_FLOW:
			ret = -ENOSPC;
			break;
		case RESPONSE_ERROR_I2C_W_NACK_ERR:
		case RESPONSE_ERROR_ADDRESS_NACK:
		default:
			ret = -EINVAL;
			break;
		}
	}

	if (ret < 0) {
		dw_i3c_master_dequeue_xfer_locked(master, xfer);
		writel(readl(master->regs + DEVICE_CTRL) | DEV_CTRL_RESUME,
			master->regs + DEVICE_CTRL);
	}

	xfer->ret = ret;
	complete(&xfer->comp);

	xfer = list_first_entry_or_null(&master->xferqueue.list,
					struct dw_i3c_xfer,
					node);
	if (xfer)
		list_del_init(&xfer->node);

	master->xferqueue.cur = xfer;
	dw_i3c_master_start_xfer_locked(master);
}

int dw_i3c_clk_cfg(struct dw_i3c_master *master)
{
	unsigned long core_rate;
	unsigned long core_period;
	u32 scl_timing;
	u32 hcnt;
	u32 lcnt;

	core_rate = clk_get_rate(master->core_clk);
	if (!core_rate)
		return -EINVAL;

	core_period = DIV_ROUND_UP(1000000000, core_rate);
	pr_debug("i3c, core_rate(clk): %lu, core_period: %lu\n", core_rate, core_period);

	hcnt = DIV_ROUND_UP(I3C_BUS_THIGH_MAX_NS, core_period) - 1;
	if (hcnt < SCL_I3C_TIMING_CNT_MIN)
		hcnt = SCL_I3C_TIMING_CNT_MIN;

	lcnt = DIV_ROUND_UP(core_rate, master->base.bus.scl_rate.i3c) - hcnt;
	if (lcnt < SCL_I3C_TIMING_CNT_MIN)
		lcnt = SCL_I3C_TIMING_CNT_MIN;

	scl_timing = SCL_I3C_TIMING_HCNT(hcnt) | SCL_I3C_TIMING_LCNT(lcnt);
	writel(scl_timing, master->regs + SCL_I3C_PP_TIMING);
	master->i3c_pp_timing = scl_timing;

	pr_debug("i3c, PP_TIMING, hcnt: 0x%x, lcnt: 0x%x, scl_timing: 0x%x\n", hcnt, lcnt, scl_timing);

	/*
	 * In pure i3c mode, MST_FREE represents tCAS. In shared mode, this
	 * will be set up by dw_i2c_clk_cfg as tLOW.
	 */
	if (master->base.bus.mode == I3C_BUS_MODE_PURE) {
		writel(BUS_I3C_MST_FREE(lcnt), master->regs + BUS_FREE_TIMING);
		master->bus_free_timing = BUS_I3C_MST_FREE(lcnt);
	}

	scl_timing = SCL_I3C_TIMING_HCNT(hcnt) | SCL_I3C_TIMING_LCNT(lcnt);
	writel(scl_timing, master->regs + SCL_I3C_OD_TIMING);
	master->i3c_od_timing = scl_timing;

	pr_debug("i3c, OD_TIMING, hcnt: 0x%x, lcnt: 0x%x, scl_timing: 0x%x\n", hcnt, lcnt, scl_timing);

	lcnt = DIV_ROUND_UP(core_rate, I3C_BUS_SDR1_SCL_RATE) - hcnt;
	scl_timing = SCL_EXT_LCNT_1(lcnt);
	lcnt = DIV_ROUND_UP(core_rate, I3C_BUS_SDR2_SCL_RATE) - hcnt;
	scl_timing |= SCL_EXT_LCNT_2(lcnt);
	lcnt = DIV_ROUND_UP(core_rate, I3C_BUS_SDR3_SCL_RATE) - hcnt;
	scl_timing |= SCL_EXT_LCNT_3(lcnt);
	lcnt = DIV_ROUND_UP(core_rate, I3C_BUS_SDR4_SCL_RATE) - hcnt;
	scl_timing |= SCL_EXT_LCNT_4(lcnt);
	writel(scl_timing, master->regs + SCL_EXT_LCNT_TIMING);
	master->ext_lcnt_timing = scl_timing;
	pr_debug("i3c, EXT_LCNT_TIMING, hcnt: 0x%x, lcnt: 0x%x, scl_timing: 0x%x\n", hcnt, lcnt, scl_timing);

	return 0;
}

int dw_i2c_clk_cfg(struct dw_i3c_master *master)
{
	unsigned long core_rate;
	unsigned long core_period;
	u32 hcnt;
	u32 lcnt;
	u32 scl_timing;

	core_rate = clk_get_rate(master->core_clk);
	if (!core_rate)
		return -EINVAL;

	core_period = DIV_ROUND_UP(1000000000, core_rate);
	pr_debug("i2c, core_rate(clk): %lu, core_period: %lu\n", core_rate, core_period);

	lcnt = DIV_ROUND_UP(I3C_BUS_I2C_FMP_TLOW_MIN_NS, core_period);
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
	hcnt = DIV_ROUND_UP(core_rate, I3C_BUS_I2C_FM_PLUS_SCL_MAX_RATE) - lcnt;
#else
	hcnt = DIV_ROUND_UP(core_rate, I3C_BUS_I2C_FM_PLUS_SCL_RATE) - lcnt;
#endif
	scl_timing = SCL_I2C_FMP_TIMING_HCNT(hcnt) |
			SCL_I2C_FMP_TIMING_LCNT(lcnt);
	writel(scl_timing, master->regs + SCL_I2C_FMP_TIMING);
	master->i2c_fmp_timing = scl_timing;

	pr_debug("i2c fmp, hcnt: 0x%x, lcnt: 0x%x, scl_timing: 0x%x\n", hcnt, lcnt, scl_timing);

	lcnt = DIV_ROUND_UP(I3C_BUS_I2C_FM_TLOW_MIN_NS, core_period);
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
	hcnt = DIV_ROUND_UP(core_rate, I3C_BUS_I2C_FM_SCL_MAX_RATE) - lcnt;
#else
	hcnt = DIV_ROUND_UP(core_rate, I3C_BUS_I2C_FM_SCL_RATE) - lcnt;
#endif
	scl_timing = (u32)SCL_I2C_FM_TIMING_HCNT(hcnt) |
			SCL_I2C_FM_TIMING_LCNT(lcnt);
	writel(scl_timing, master->regs + SCL_I2C_FM_TIMING);
	master->i2c_fm_timing = scl_timing;

	pr_debug("i2c fm, hcnt: 0x%x, lcnt: 0x%x, scl_timing: 0x%x\n", hcnt, lcnt, scl_timing);

	writel(BUS_I3C_MST_FREE(lcnt), master->regs + BUS_FREE_TIMING);
	master->bus_free_timing = BUS_I3C_MST_FREE(lcnt);
	writel(readl(master->regs + DEVICE_CTRL) | DEV_CTRL_I2C_SLAVE_PRESENT,
		master->regs + DEVICE_CTRL);
	master->i2c_slv_prsnt = true;

	pr_debug("DEV_CTRL_I2C_SLAVE_PRESENT: 0x%lx\n",
		readl(master->regs + DEVICE_CTRL) & DEV_CTRL_I2C_SLAVE_PRESENT);

	return 0;
}

static int dw_i3c_master_bus_init(struct i3c_master_controller *m)
{
	struct dw_i3c_master *master = to_dw_i3c_master(m);
	struct i3c_bus *bus = i3c_master_get_bus(m);
	struct i3c_device_info info = { };
	int ret = 0;

	/* configure pinctrl, enable clocks, deassert reset (init phase, skip resume) */
	ret = i3c_runtime_resume(master->dev);
	if (ret < 0) {
		dev_err(master->dev, "error prepare xfer: %d\n", ret);
		return ret;
	}

#if IS_ENABLED(CONFIG_XRING_I3C_IBI)
	ret = master->platform_ops->init(master);
	if (ret)
		goto bus_init_done;
#endif
	if (master->only_i2c && bus->mode != I3C_BUS_MODE_MIXED_FAST) {
		pr_info("%u, change to %u (I3C_BUS_MODE_MIXED_FAST)\n",
				bus->mode, I3C_BUS_MODE_MIXED_FAST);
		bus->mode = I3C_BUS_MODE_MIXED_FAST;
	}

	switch (bus->mode) {
	case I3C_BUS_MODE_MIXED_FAST:
	case I3C_BUS_MODE_MIXED_LIMITED:
		ret = dw_i2c_clk_cfg(master);
		if (ret)
			goto bus_init_done;
		fallthrough;
	case I3C_BUS_MODE_PURE:
		ret = dw_i3c_clk_cfg(master);
		if (ret)
			goto bus_init_done;
		break;
	default:
		ret = -EINVAL;
		goto bus_init_done;
	}

	/* configure interrupt threshold and enable interrupts */
	dw_i3c_master_set_intr_regs(master);

	ret = i3c_master_get_free_addr(m, 0);
	if (ret < 0)
		goto bus_init_done;

	dev_dbg(master->dev, "%s, DEV_ADDR_DYNAMIC_ADDR_VALID | DEV_ADDR_DYNAMIC(ret) : 0x%lx, ret: %d\n",
		__func__, DEV_ADDR_DYNAMIC_ADDR_VALID | DEV_ADDR_DYNAMIC(ret), ret);

	writel(DEV_ADDR_DYNAMIC_ADDR_VALID | DEV_ADDR_DYNAMIC(ret),
		master->regs + DEVICE_ADDR);

	memset(&info, 0, sizeof(info));
	info.dyn_addr = ret;
	master->master_dyn_addr = ret;

	pr_debug("info.dyn_addr: 0x%x, info.static_addr: 0x%x\n",
			info.dyn_addr, info.static_addr);

	ret = i3c_master_set_info(&master->base, &info);
	if (ret)
		goto bus_init_done;

	dw_i3c_master_enable(master);

bus_init_done:
	i3c_runtime_suspend(master->dev);

	return ret;
}

static void dw_i3c_master_bus_cleanup(struct i3c_master_controller *m)
{
	struct dw_i3c_master *master = to_dw_i3c_master(m);

	if (m->init_done != true) {
		pr_info("During the registration process, deassert CRG after.\n");
		return;
	}

	dw_i3c_master_disable(master);
}

static int dw_i3c_ccc_set(struct dw_i3c_master *master, struct i3c_ccc_cmd *ccc)
{
	struct dw_i3c_xfer *xfer = NULL;
	struct dw_i3c_cmd *cmd = NULL;
	int ret;
	int pos = 0;

	if (ccc->id & I3C_CCC_DIRECT) {
		pos = dw_i3c_master_get_addr_pos(master, ccc->dests[0].addr);
		if (pos < 0) {
			dev_err(master->dev, "ccc set, ccc->dests[0].addr: 0x%x\n",
					ccc->dests[0].addr);
			return pos;
		}
	}

	xfer = dw_i3c_master_alloc_xfer(master, 1);
	if (!xfer)
		return -ENOMEM;

	cmd = xfer->cmds;
	cmd->tx_buf = ccc->dests[0].payload.data;
	cmd->tx_len = ccc->dests[0].payload.len;

	cmd->cmd_hi = (u32)COMMAND_PORT_ARG_DATA_LEN(ccc->dests[0].payload.len) |
			COMMAND_PORT_TRANSFER_ARG;

	cmd->cmd_lo = COMMAND_PORT_CP |
			COMMAND_PORT_DEV_INDEX(pos) |
			COMMAND_PORT_CMD(ccc->id) |
			COMMAND_PORT_TOC |
			COMMAND_PORT_ROC;

	dw_i3c_master_enqueue_xfer(master, xfer);
	if (!wait_for_completion_timeout(&xfer->comp, XFER_TIMEOUT))
		dw_i3c_master_dequeue_xfer(master, xfer);

	ret = xfer->ret;
	if (xfer->cmds[0].error == RESPONSE_ERROR_IBA_NACK)
		ccc->err = I3C_ERROR_M2;

	dw_i3c_master_free_xfer(xfer);

	return ret;
}

static int dw_i3c_ccc_get(struct dw_i3c_master *master, struct i3c_ccc_cmd *ccc)
{
	struct dw_i3c_xfer *xfer = NULL;
	struct dw_i3c_cmd *cmd = NULL;
	int ret;
	int pos;

	pos = dw_i3c_master_get_addr_pos(master, ccc->dests[0].addr);
	if (pos < 0)
		return pos;

	xfer = dw_i3c_master_alloc_xfer(master, 1);
	if (!xfer)
		return -ENOMEM;

	cmd = xfer->cmds;
	cmd->rx_buf = ccc->dests[0].payload.data;
	cmd->rx_len = ccc->dests[0].payload.len;

	cmd->cmd_hi = (u32)COMMAND_PORT_ARG_DATA_LEN(ccc->dests[0].payload.len) |
			COMMAND_PORT_TRANSFER_ARG;

	cmd->cmd_lo = COMMAND_PORT_READ_TRANSFER |
			COMMAND_PORT_CP |
			COMMAND_PORT_DEV_INDEX(pos) |
			COMMAND_PORT_CMD(ccc->id) |
			COMMAND_PORT_TOC |
			COMMAND_PORT_ROC;

	dw_i3c_master_enqueue_xfer(master, xfer);
	if (!wait_for_completion_timeout(&xfer->comp, XFER_TIMEOUT))
		dw_i3c_master_dequeue_xfer(master, xfer);

	ret = xfer->ret;
	if (xfer->cmds[0].error == RESPONSE_ERROR_IBA_NACK)
		ccc->err = I3C_ERROR_M2;
	dw_i3c_master_free_xfer(xfer);

	return ret;
}

static int dw_i3c_master_send_ccc_cmd(struct i3c_master_controller *m,
					struct i3c_ccc_cmd *ccc)
{
	struct dw_i3c_master *master = to_dw_i3c_master(m);
	int ret = 0;

	if (ccc->id == I3C_CCC_ENTDAA)
		return -EINVAL;

	/* check system suspend state */
	if (atomic_read(&master->i3c_sr_sta) == XR_I3C_SR_SUSPEND) {
		dev_err(master->dev, "i3c_sr_sta: %d, system suspend.\n", XR_I3C_SR_SUSPEND);
		return -ESHUTDOWN;
	}

	/* acquire xfer_lock, mutual exclusion with suspend/resume */
	mutex_lock(&master->xfer_lock);

	/* acquire hw spinlock, mutual exclusion with ISP/sensorhub */
	if (master->hwspin_lock) {
		ret = i3c_hardware_spinlock(master);
		if (ret < 0) {
			dev_err(master->dev, "check request hwspinlock\n");
			mutex_unlock(&master->xfer_lock);
			return ret;
		}
	}

	ret = i3c_runtime_resume(master->dev);
	if (ret < 0) {
		if (master->hwspin_lock)
			hwspin_unlock_raw(master->hwspin_lock);

		mutex_unlock(&master->xfer_lock);
		return ret;
	}

	master->i3c_status = XR_I3C_IRQ_EXIT;
	if (ccc->rnw)
		ret = dw_i3c_ccc_get(master, ccc);
	else
		ret = dw_i3c_ccc_set(master, ccc);

	/* mark transfer done */
	i3c_irq_lock(master, XR_I3C_TRANS_DONE);

	/* enter idle */
	i3c_runtime_suspend(master->dev);

	/* release hw spinlock */
	if (master->hwspin_lock)
		hwspin_unlock_raw(master->hwspin_lock);

	/* release xfer_lock */
	mutex_unlock(&master->xfer_lock);

	return ret;
}

int dw_i3c_master_daa(struct i3c_master_controller *m)
{
	struct dw_i3c_master *master = to_dw_i3c_master(m);
	struct dw_i3c_xfer *xfer = NULL;
	struct dw_i3c_cmd *cmd = NULL;
	u32 olddevs;
	u32 newdevs;
	u8 p;
	u8 last_addr = 0;
	int ret;
	int pos;

	if (master->only_i2c) {
		pr_info("only i2c mode, not do DAA\n");
		return 0;
	}

	olddevs = ~(master->free_pos);

	ret = i3c_runtime_resume(master->dev);
	if (ret < 0) {
		dev_err(master->dev, "error prepare xfer: %d\n", ret);
		return ret;
	}

	/* Prepare DAT before launching DAA. */
	for (pos = 0; pos < master->maxdevs; pos++) {
		if (olddevs & BIT(pos))
			continue;

		ret = i3c_master_get_free_addr(m, last_addr + 1);
		if (ret < 0) {
			ret = -ENOSPC;
			goto daa_done;
		}

		master->devs[pos].addr = ret;
		p = even_parity(ret);
		last_addr = ret;
		ret |= (p << 7);

		dev_info(master->dev, "%s, DEV_ADDR_TABLE_DYNAMIC_ADDR(0x%x): 0x%lx, datstartaddr: 0x%x, pos: %u\n",
			__func__, ret, DEV_ADDR_TABLE_DYNAMIC_ADDR(ret), master->datstartaddr, pos);

		writel(DEV_ADDR_TABLE_DYNAMIC_ADDR(ret),
			master->regs +
			DEV_ADDR_TABLE_LOC(master->datstartaddr, pos));
	}

	xfer = dw_i3c_master_alloc_xfer(master, 1);
	if (!xfer) {
		ret = -ENOMEM;
		goto daa_done;
	}

	pos = dw_i3c_master_get_free_pos(master);
	if (pos < 0) {
		dw_i3c_master_free_xfer(xfer);
		ret = pos;
		goto daa_done;
	}
	cmd = &xfer->cmds[0];
	cmd->cmd_hi = 0x1;
	cmd->cmd_lo = COMMAND_PORT_DEV_COUNT(master->maxdevs - pos) |
			COMMAND_PORT_DEV_INDEX(pos) |
			COMMAND_PORT_CMD(I3C_CCC_ENTDAA) |
			COMMAND_PORT_ADDR_ASSGN_CMD |
			COMMAND_PORT_TOC |
			COMMAND_PORT_ROC;

	master->i3c_status = XR_I3C_IRQ_EXIT;
	dw_i3c_master_enqueue_xfer(master, xfer);
	if (!wait_for_completion_timeout(&xfer->comp, XFER_TIMEOUT))
		dw_i3c_master_dequeue_xfer(master, xfer);

	if (cmd->rx_len >= master->maxdevs) {
		dev_err(master->dev, "hardware bus have some error, set rx_len: %u -> %u\n",
			cmd->rx_len, master->maxdevs - 1);
		cmd->rx_len = master->maxdevs - 1;
	}
	newdevs = GENMASK(master->maxdevs - cmd->rx_len - 1, 0);
	newdevs &= ~olddevs;

	for (pos = 0; pos < master->maxdevs; pos++) {
		if (newdevs & BIT(pos))
			i3c_master_add_i3c_dev_locked(m, master->devs[pos].addr);
	}

	dw_i3c_master_free_xfer(xfer);

daa_done:
	/* mark transfer done */
	i3c_irq_lock(master, XR_I3C_TRANS_DONE);

	/* enter idle */
	i3c_runtime_suspend(master->dev);

	return ret;
}

static int dw_i3c_master_priv_xfers(struct i3c_dev_desc *dev,
				struct i3c_priv_xfer *i3c_xfers,
				int i3c_nxfers)
{
	struct dw_i3c_i2c_dev_data *data = i3c_dev_get_master_data(dev);
	struct i3c_master_controller *m = i3c_dev_get_master(dev);
	struct dw_i3c_master *master = to_dw_i3c_master(m);
	unsigned int nrxwords = 0;
	unsigned int ntxwords = 0;
	struct dw_i3c_xfer *xfer = NULL;
	int i;
	int ret = 0;
	struct dw_i3c_cmd *cmd = NULL;

	/* invalid transfer count */
	if (!i3c_nxfers)
		return 0;

	/* invalid device data */
	if (!data) {
		dev_err(master->dev, "data is NULL, please check slave sattus.\n");
		return -EINVAL;
	}

	/* too many transfers and DMA not supported */
	if (i3c_nxfers > master->caps.cmdfifodepth && !master->support_dma)
		return -ENOTSUPP;

	for (i = 0; i < i3c_nxfers; i++) {
		if (i3c_xfers[i].rnw)
			nrxwords += DIV_ROUND_UP(i3c_xfers[i].len, NRX_WORDS_DIV_BASE);
		else
			ntxwords += DIV_ROUND_UP(i3c_xfers[i].len, NRX_WORDS_DIV_BASE);
	}

	/* data exceeds HW FIFO depth and DMA not supported */
	if ((ntxwords > master->caps.datafifodepth ||
	     nrxwords > master->caps.datafifodepth) &&
	    !master->support_dma)
		return -ENOTSUPP;

	/* check system suspend state */
	if (atomic_read(&master->i3c_sr_sta) == XR_I3C_SR_SUSPEND) {
		dev_err(master->dev, "i3c_sr_sta: %d, system suspend.\n", XR_I3C_SR_SUSPEND);
		return -ESHUTDOWN;
	}

	/* acquire xfer_lock, mutual exclusion with suspend/resume */
	mutex_lock(&master->xfer_lock);

	/* acquire hw spinlock, mutual exclusion with ISP/sensorhub */
	if (master->hwspin_lock) {
		ret = i3c_hardware_spinlock(master);
		if (ret < 0) {
			dev_err(master->dev, "check request hwspinlock\n");
			mutex_unlock(&master->xfer_lock);
			return ret;
		}
	}

	/* enable clocks, deassert reset, configure IO */
	ret = i3c_runtime_resume(master->dev);
	if (ret < 0) {
		dev_err(master->dev, "error prepare xfer: %d\n", ret);
		if (master->hwspin_lock)
			hwspin_unlock_raw(master->hwspin_lock);
		mutex_unlock(&master->xfer_lock);
		return ret;
	}

	/* data transfer */

	if (master->support_dma) {
		if (nrxwords > DMA_THRESHOLD_LEVEL || ntxwords > DMA_THRESHOLD_LEVEL) {
			i3c_irq_lock(master, XR_I3C_IRQ_EXIT);
			ret = xr_i3c_dma_xfers(dev, i3c_xfers, i3c_nxfers);
			if (ret < 0)
				dev_err(master->dev, "dma mode, transfer failed: %d\n", ret);

			goto done;
		}
	}

	xfer = dw_i3c_master_alloc_xfer(master, i3c_nxfers);
	if (!xfer) {
		ret = -ENOMEM;
		dev_err(master->dev, "alloc xfer failed\n");
		goto done;
	}

	for (i = 0; i < i3c_nxfers; i++) {
		cmd = &xfer->cmds[i];

		cmd->cmd_hi = (u32)COMMAND_PORT_ARG_DATA_LEN(i3c_xfers[i].len) |
			COMMAND_PORT_TRANSFER_ARG;

		if (i3c_xfers[i].rnw) {
			cmd->rx_buf = i3c_xfers[i].data.in;
			cmd->rx_len = i3c_xfers[i].len;
			cmd->cmd_lo = COMMAND_PORT_READ_TRANSFER |
					COMMAND_PORT_SPEED(dev->info.max_read_ds);

		} else {
			cmd->tx_buf = i3c_xfers[i].data.out;
			cmd->tx_len = i3c_xfers[i].len;
			cmd->cmd_lo =
				COMMAND_PORT_SPEED(dev->info.max_write_ds);
		}

		cmd->cmd_lo |= COMMAND_PORT_TID(i) |
				COMMAND_PORT_DEV_INDEX(data->index) |
				COMMAND_PORT_ROC;

		if (i == (i3c_nxfers - 1))
			cmd->cmd_lo |= COMMAND_PORT_TOC;
	}

	master->i3c_status = XR_I3C_IRQ_EXIT;
	writel(INTR_ALL, master->regs + INTR_STATUS);
	writel(INTR_MASTER_MASK, master->regs + INTR_STATUS_EN);
	writel(INTR_MASTER_MASK, master->regs + INTR_SIGNAL_EN);

	dw_i3c_master_enqueue_xfer(master, xfer);
	if (!wait_for_completion_timeout(&xfer->comp, XFER_TIMEOUT)) {
		i3c_irq_lock(master, XR_I3C_RECOVERING);
		dw_i3c_master_dequeue_xfer(master, xfer);
		ret = readl(master->regs + DEV_ADDR_TABLE_LOC(master->datstartaddr, data->index));
		dev_err(master->dev, "timed out, addr table, index: %u, addr: 0x%x\n", data->index, ret);
	}

	for (i = 0; i < i3c_nxfers; i++) {
		cmd = &xfer->cmds[i];

		if (i3c_xfers[i].rnw)
			i3c_xfers[i].len = cmd->rx_len;
	}

	ret = xfer->ret;

	dw_i3c_master_free_xfer(xfer);

done:
	/* mark transfer done */
	i3c_irq_lock(master, XR_I3C_TRANS_DONE);

	/* enter idle */
	i3c_runtime_suspend(master->dev);

	/* release hw spinlock */
	if (master->hwspin_lock)
		hwspin_unlock_raw(master->hwspin_lock);

	/* release xfer_lock */
	mutex_unlock(&master->xfer_lock);

	return ret;
}

static int dw_i3c_master_reattach_i3c_dev(struct i3c_dev_desc *dev, u8 old_dyn_addr)
{
	struct dw_i3c_i2c_dev_data *data = i3c_dev_get_master_data(dev);
	struct i3c_master_controller *m = i3c_dev_get_master(dev);
	struct dw_i3c_master *master = to_dw_i3c_master(m);
	int pos;

	pos = dw_i3c_master_get_free_pos(master);

	if (data->index >= pos && pos >= 0) {
		writel(0, master->regs + DEV_ADDR_TABLE_LOC(master->datstartaddr, data->index));

		master->devs[data->index].addr = 0;
		master->free_pos |= BIT(data->index);

		data->index = pos;
		master->devs[pos].addr = dev->info.dyn_addr;
		master->free_pos &= ~BIT(pos);
	}

	writel(DEV_ADDR_TABLE_DYNAMIC_ADDR(dev->info.dyn_addr),
		master->regs + DEV_ADDR_TABLE_LOC(master->datstartaddr, data->index));

	dev_info(master->dev, "static_addr: 0x%x, dyn_addr: 0x%x\n",
				dev->info.static_addr, dev->info.dyn_addr);

	master->devs[data->index].addr = dev->info.dyn_addr;

	return 0;
}

static int dw_i3c_master_attach_i3c_dev(struct i3c_dev_desc *dev)
{
	struct i3c_master_controller *m = i3c_dev_get_master(dev);
	struct dw_i3c_master *master = to_dw_i3c_master(m);
	struct dw_i3c_i2c_dev_data *data = NULL;
	int pos;

	pos = dw_i3c_master_get_free_pos(master);
	if (pos < 0)
		return pos;

	data = kzalloc(sizeof(*data), GFP_KERNEL);
	if (!data)
		return -ENOMEM;

	data->index = pos;
	master->devs[pos].addr = dev->info.dyn_addr ? : dev->info.static_addr;
	master->free_pos &= ~BIT(pos);
	i3c_dev_set_master_data(dev, data);

	writel(DEV_ADDR_TABLE_DYNAMIC_ADDR(master->devs[pos].addr),
		master->regs + DEV_ADDR_TABLE_LOC(master->datstartaddr, data->index));

	dev_info(master->dev,
		"%s, TABLE ADDR: 0x%lx, index: %u, addr: 0x%x, static: 0x%x, dyn: 0x%x\n",
		__func__, DEV_ADDR_TABLE_DYNAMIC_ADDR(master->devs[pos].addr),
		data->index, master->devs[pos].addr, dev->info.static_addr,
		dev->info.dyn_addr);

	return 0;
}

static void dw_i3c_master_detach_i3c_dev(struct i3c_dev_desc *dev)
{
	struct dw_i3c_i2c_dev_data *data = i3c_dev_get_master_data(dev);
	struct i3c_master_controller *m = i3c_dev_get_master(dev);
	struct dw_i3c_master *master = to_dw_i3c_master(m);

	writel(0, master->regs + DEV_ADDR_TABLE_LOC(master->datstartaddr, data->index));

	i3c_dev_set_master_data(dev, NULL);
	master->devs[data->index].addr = 0;
	master->free_pos |= BIT(data->index);
	kfree(data);
}
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
static int
dw_i3c_master_i2c_xfers(struct i2c_dev_desc *dev, struct i2c_msg *i2c_xfers, int i2c_nxfers)
#else
static int
dw_i3c_master_i2c_xfers(struct i2c_dev_desc *dev, const struct i2c_msg *i2c_xfers, int i2c_nxfers)
#endif
{
	struct dw_i3c_i2c_dev_data *data = i2c_dev_get_master_data(dev);
	struct i3c_master_controller *m = i2c_dev_get_master(dev);
	struct dw_i3c_master *master = to_dw_i3c_master(m);
	unsigned int nrxwords = 0;
	unsigned int ntxwords = 0;
	struct dw_i3c_xfer *xfer = NULL;
	int i;
	int ret = 0;
	struct dw_i3c_cmd *cmd = NULL;

	/* invalid transfer count */
	if (!i2c_nxfers)
		return 0;

	/* invalid device data */
	if (!data) {
		dev_err(master->dev, "data is NULL, please check slave sattus.\n");
		return -EINVAL;
	}

	/* too many transfers */
	if (i2c_nxfers > master->caps.cmdfifodepth)
		return -ENOTSUPP;

	/* calculate total data words */
	for (i = 0; i < i2c_nxfers; i++) {
		if (i2c_xfers[i].flags & I2C_M_RD)
			nrxwords += DIV_ROUND_UP(i2c_xfers[i].len, 4);
		else
			ntxwords += DIV_ROUND_UP(i2c_xfers[i].len, 4);
	}

	/* data exceeds FIFO depth */
	if (ntxwords > master->caps.datafifodepth || nrxwords > master->caps.datafifodepth)
		return -ENOTSUPP;

	/* check system suspend state */
	if (atomic_read(&master->i3c_sr_sta) == XR_I3C_SR_SUSPEND) {
		dev_err(master->dev, "i3c_sr_sta: %d, system suspend.\n", XR_I3C_SR_SUSPEND);
		return -ESHUTDOWN;
	}

	/* acquire xfer_lock, mutual exclusion with suspend/resume */
	mutex_lock(&master->xfer_lock);

	/* acquire hw spinlock, mutual exclusion with other subsystems */
	if (master->hwspin_lock) {
		ret = i3c_hardware_spinlock(master);
		if (ret < 0) {
			dev_err(master->dev, "check request hwspinlock\n");
			mutex_unlock(&master->xfer_lock);
			return ret;
		}
	}

	/* enable clocks, deassert reset, configure IO */
	ret = i3c_runtime_resume(master->dev);
	if (ret < 0) {
		dev_err(master->dev, "error prepare xfer: %d\n", ret);
		if (master->hwspin_lock)
			hwspin_unlock_raw(master->hwspin_lock);
		mutex_unlock(&master->xfer_lock);
		return ret;
	}

	xfer = dw_i3c_master_alloc_xfer(master, i2c_nxfers);
	if (!xfer) {
		ret = -ENOMEM;
		goto i2c_done;
	}

	for (i = 0; i < i2c_nxfers; i++) {
		cmd = &xfer->cmds[i];

		cmd->cmd_hi = (u32)COMMAND_PORT_ARG_DATA_LEN(i2c_xfers[i].len) |
			COMMAND_PORT_TRANSFER_ARG;

		cmd->cmd_lo = COMMAND_PORT_TID(i) |
				COMMAND_PORT_DEV_INDEX(data->index) |
				COMMAND_PORT_ROC;

		if (i2c_xfers[i].flags & I2C_M_RD) {
			cmd->cmd_lo |= COMMAND_PORT_READ_TRANSFER;
			cmd->rx_buf = i2c_xfers[i].buf;
			cmd->rx_len = i2c_xfers[i].len;
		} else {
			cmd->tx_buf = i2c_xfers[i].buf;
			cmd->tx_len = i2c_xfers[i].len;
		}

		if (i == (i2c_nxfers - 1))
			cmd->cmd_lo |= COMMAND_PORT_TOC;
	}

	master->i3c_status = XR_I3C_IRQ_EXIT;
	writel(INTR_ALL, master->regs + INTR_STATUS);
	writel(INTR_MASTER_MASK, master->regs + INTR_STATUS_EN);
	writel(INTR_MASTER_MASK, master->regs + INTR_SIGNAL_EN);

	dw_i3c_master_enqueue_xfer(master, xfer);
	if (!wait_for_completion_timeout(&xfer->comp, XFER_TIMEOUT)) {
		dev_err(master->dev, "i2c transfer timedout. slave: 0x%x\n", dev->addr);
		i3c_irq_lock(master, XR_I3C_RECOVERING);
		dw_i3c_master_dequeue_xfer(master, xfer);
		i3c_bus_recovery(master);
	}

	ret = xfer->ret;
	dw_i3c_master_free_xfer(xfer);
	i3c_irq_lock(master, XR_I3C_TRANS_DONE);
i2c_done:
	i3c_runtime_suspend(master->dev);

	/* release hw spinlock */
	if (master->hwspin_lock)
		hwspin_unlock_raw(master->hwspin_lock);

	/* release xfer_lock */
	mutex_unlock(&master->xfer_lock);

	return ret;
}

static int dw_i3c_master_attach_i2c_dev(struct i2c_dev_desc *dev)
{
	struct i3c_master_controller *m = i2c_dev_get_master(dev);
	struct dw_i3c_master *master = to_dw_i3c_master(m);
	struct dw_i3c_i2c_dev_data *data = NULL;
	int pos;

	pos = dw_i3c_master_get_free_pos(master);
	if (pos < 0)
		return pos;

	data = kzalloc(sizeof(*data), GFP_KERNEL);
	if (!data)
		return -ENOMEM;

	data->index = pos;
	master->devs[pos].addr = dev->addr;
	master->devs[pos].is_i2c_addr = true;
	master->free_pos &= ~BIT(pos);
	i2c_dev_set_master_data(dev, data);

	writel(DEV_ADDR_TABLE_LEGACY_I2C_DEV |
		DEV_ADDR_TABLE_STATIC_ADDR(dev->addr),
		master->regs + DEV_ADDR_TABLE_LOC(master->datstartaddr, data->index));

	return 0;
}

static void dw_i3c_master_detach_i2c_dev(struct i2c_dev_desc *dev)
{
	struct dw_i3c_i2c_dev_data *data = i2c_dev_get_master_data(dev);
	struct i3c_master_controller *m = i2c_dev_get_master(dev);
	struct dw_i3c_master *master = to_dw_i3c_master(m);

	writel(0, master->regs + DEV_ADDR_TABLE_LOC(master->datstartaddr, data->index));

	i2c_dev_set_master_data(dev, NULL);
	master->devs[data->index].addr = 0;
	master->free_pos |= BIT(data->index);
	kfree(data);
}

#if IS_ENABLED(CONFIG_XRING_I3C_IBI)
static int dw_i3c_master_request_ibi(struct i3c_dev_desc *dev, const struct i3c_ibi_setup *req)
{
	struct dw_i3c_i2c_dev_data *data = i3c_dev_get_master_data(dev);
	struct i3c_master_controller *m = i3c_dev_get_master(dev);
	struct dw_i3c_master *master = to_dw_i3c_master(m);
	unsigned long flags;

	data->ibi_pool = i3c_generic_ibi_alloc_pool(dev, req);
	if (IS_ERR(data->ibi_pool))
		return PTR_ERR(data->ibi_pool);

	spin_lock_irqsave(&master->devs_lock, flags);
	master->devs[data->index].ibi_dev = dev;
	spin_unlock_irqrestore(&master->devs_lock, flags);

	return 0;
}

static void dw_i3c_master_free_ibi(struct i3c_dev_desc *dev)
{
	struct dw_i3c_i2c_dev_data *data = i3c_dev_get_master_data(dev);
	struct i3c_master_controller *m = i3c_dev_get_master(dev);
	struct dw_i3c_master *master = to_dw_i3c_master(m);
	unsigned long flags;

	spin_lock_irqsave(&master->devs_lock, flags);
	master->devs[data->index].ibi_dev = NULL;
	spin_unlock_irqrestore(&master->devs_lock, flags);

	i3c_generic_ibi_free_pool(data->ibi_pool);
	data->ibi_pool = NULL;
}

static void dw_i3c_master_set_sir_enabled(struct dw_i3c_master *master,
				struct i3c_dev_desc *dev, u8 idx, bool enable)
{
	unsigned long flags;
	u32 dat_entry;
	u32 reg;
	bool global;

	dat_entry = DEV_ADDR_TABLE_LOC(master->datstartaddr, idx);

	spin_lock_irqsave(&master->devs_lock, flags);
	reg = readl(master->regs + dat_entry);
	if (enable) {
		reg &= ~DEV_ADDR_TABLE_SIR_REJECT;
		if (dev->info.bcr & I3C_BCR_IBI_PAYLOAD)
			reg |= DEV_ADDR_TABLE_IBI_MDB;
	} else {
		reg |= DEV_ADDR_TABLE_SIR_REJECT;
	}
	master->platform_ops->set_dat_ibi(master, dev, enable, &reg);
	writel(reg, master->regs + dat_entry);

	reg = readl(master->regs + IBI_SIR_REQ_REJECT);
	if (enable) {
		global = reg == 0xffffffff;
		reg &= ~BIT(idx);
	} else {
		global = reg == 0;
		reg |= BIT(idx);
	}
	writel(reg, master->regs + IBI_SIR_REQ_REJECT);

	if (global) {
		reg = readl(master->regs + INTR_STATUS_EN);
		reg &= ~INTR_IBI_THLD_STAT;
		if (enable)
			reg |= INTR_IBI_THLD_STAT;
		writel(reg, master->regs + INTR_STATUS_EN);

		reg = readl(master->regs + INTR_SIGNAL_EN);
		reg &= ~INTR_IBI_THLD_STAT;
		if (enable)
			reg |= INTR_IBI_THLD_STAT;
		writel(reg, master->regs + INTR_SIGNAL_EN);
	}

	spin_unlock_irqrestore(&master->devs_lock, flags);
}

static int dw_i3c_master_enable_ibi(struct i3c_dev_desc *dev)
{
	struct dw_i3c_i2c_dev_data *data = i3c_dev_get_master_data(dev);
	struct i3c_master_controller *m = i3c_dev_get_master(dev);
	struct dw_i3c_master *master = to_dw_i3c_master(m);
	int rc;

	dw_i3c_master_set_sir_enabled(master, dev, data->index, true);

	rc = i3c_master_enec_locked(m, dev->info.dyn_addr, I3C_CCC_EVENT_SIR);

	if (rc)
		dw_i3c_master_set_sir_enabled(master, dev, data->index, false);

	return rc;
}

static int dw_i3c_master_disable_ibi(struct i3c_dev_desc *dev)
{
	struct dw_i3c_i2c_dev_data *data = i3c_dev_get_master_data(dev);
	struct i3c_master_controller *m = i3c_dev_get_master(dev);
	struct dw_i3c_master *master = to_dw_i3c_master(m);
	int rc;

	rc = i3c_master_disec_locked(m, dev->info.dyn_addr, I3C_CCC_EVENT_SIR);
	if (rc)
		return rc;

	dw_i3c_master_set_sir_enabled(master, dev, data->index, false);

	return 0;
}

static void dw_i3c_master_recycle_ibi_slot(struct i3c_dev_desc *dev, struct i3c_ibi_slot *slot)
{
	struct dw_i3c_i2c_dev_data *data = i3c_dev_get_master_data(dev);

	i3c_generic_ibi_recycle_slot(data->ibi_pool, slot);
}

static void dw_i3c_master_drain_ibi_queue(struct dw_i3c_master *master, int len)
{
	int i;

	for (i = 0; i < DIV_ROUND_UP(len, 4); i++)
		readl(master->regs + IBI_QUEUE_STATUS);
}

static void dw_i3c_master_handle_ibi_sir(struct dw_i3c_master *master, u32 status)
{
	struct dw_i3c_i2c_dev_data *data = NULL;
	struct i3c_ibi_slot *slot = NULL;
	struct i3c_dev_desc *dev = NULL;
	unsigned long flags;
	u8 addr;
	u8 len;
	int idx;

	addr = IBI_QUEUE_IBI_ADDR(status);
	len = IBI_QUEUE_STATUS_DATA_LEN(status);

	/*
	 * We be tempted to check the error status in bit 30; however, due
	 * to the PEC errata workaround on some platform implementations (see
	 * ast2600_i3c_set_dat_ibi()), those will almost always have a PEC
	 * error on IBI payload data, as well as losing the last byte of
	 * payload.
	 *
	 * If we implement error status checking on that bit, we may need
	 * a new platform op to validate it.
	 */

	spin_lock_irqsave(&master->devs_lock, flags);
	idx = dw_i3c_master_get_addr_pos(master, addr);
	if (idx < 0) {
		dev_dbg_ratelimited(&master->base.dev, "IBI from unknown addr 0x%x\n", addr);
		goto err_drain;
	}

	dev = master->devs[idx].ibi_dev;
	if (!dev || !dev->ibi) {
		dev_dbg_ratelimited(&master->base.dev, "IBI from non-requested dev idx %d\n", idx);
		goto err_drain;
	}

	data = i3c_dev_get_master_data(dev);
	slot = i3c_generic_ibi_get_free_slot(data->ibi_pool);
	if (!slot) {
		dev_dbg_ratelimited(&master->base.dev, "No IBI slots available\n");
		goto err_drain;
	}

	if (dev->ibi->max_payload_len < len) {
		dev_dbg_ratelimited(&master->base.dev,
				"IBI payload len %d greater than max %d\n",
				len, dev->ibi->max_payload_len);
		i3c_generic_ibi_recycle_slot(data->ibi_pool, slot);
		goto err_drain;
	}

	if (len) {
		dw_i3c_master_read_ibi_fifo(master, slot->data, len);
		slot->len = len;
	}
	i3c_master_queue_ibi(dev, slot);

	spin_unlock_irqrestore(&master->devs_lock, flags);

	return;

err_drain:
	dw_i3c_master_drain_ibi_queue(master, len);

	spin_unlock_irqrestore(&master->devs_lock, flags);
}

/* "ibis": referring to In-Band Interrupts, and not
 * https://en.wikipedia.org/wiki/Australian_white_ibis. The latter should
 * not be handled.
 */
static void dw_i3c_master_irq_handle_ibis(struct dw_i3c_master *master)
{
	u32 i;
	u32 len;
	u32 n_ibis;
	u32 reg;

	reg = readl(master->regs + QUEUE_STATUS_LEVEL);
	n_ibis = QUEUE_STATUS_IBI_STATUS_CNT(reg);
	if (!n_ibis)
		return;

	for (i = 0; i < n_ibis; i++) {
		reg = readl(master->regs + IBI_QUEUE_STATUS);

		if (IBI_TYPE_SIRQ(reg)) {
			dw_i3c_master_handle_ibi_sir(master, reg);
		} else {
			len = IBI_QUEUE_STATUS_DATA_LEN(reg);
			dev_info(&master->base.dev,
				"unsupported IBI type 0x%lx len %d\n",
				IBI_QUEUE_STATUS_IBI_ID(reg), len);
			dw_i3c_master_drain_ibi_queue(master, len);
		}
	}
}

/* default platform ops implementations */
static int dw_i3c_platform_init_nop(struct dw_i3c_master *i3c)
{
	return 0;
}

static void dw_i3c_platform_set_dat_ibi_nop(struct dw_i3c_master *i3c,
					struct i3c_dev_desc *dev,
					bool enable, u32 *dat)
{
}

static const struct dw_i3c_platform_ops dw_i3c_platform_ops_default = {
	.init = dw_i3c_platform_init_nop,
	.set_dat_ibi = dw_i3c_platform_set_dat_ibi_nop,
};
#endif

static irqreturn_t dw_i3c_master_irq_handler(int irq, void *dev_id)
{
	struct dw_i3c_master *master = dev_id;
	u32 status;
	unsigned long flags;

	spin_lock_irqsave(&master->irq_running_lock, flags);
	if (master->i3c_status == XR_I3C_TRANS_DONE ||
		master->i3c_status == XR_I3C_RECOVERING) {
		spin_unlock_irqrestore(&master->irq_running_lock, flags);
		dev_err(master->dev, "master->i3c_status: 0x%x\n", master->i3c_status);
		return IRQ_HANDLED;
	}

	master->i3c_status = XR_I3C_IRQ_RUNING;

	status = readl(master->regs + INTR_STATUS);
	if (!(status & readl(master->regs + INTR_STATUS_EN))) {
		writel(INTR_ALL, master->regs + INTR_STATUS);
		master->i3c_status = XR_I3C_IRQ_EXIT;
		spin_unlock_irqrestore(&master->irq_running_lock, flags);
		dev_err(master->dev, "irq status: 0x%x\n", status);
		return IRQ_NONE;
	}

	if ((status & INTR_TRANSFER_ERR_STAT) && (master->support_dma == true)) {
		i3c_dma_irq_handler(master);
		writel(0x0, master->regs + INTR_SIGNAL_EN);  /* disable all intr signal */
		writel(INTR_TRANSFER_ERR_STAT, master->regs + INTR_STATUS);
		master->i3c_status = XR_I3C_IRQ_EXIT;
		spin_unlock_irqrestore(&master->irq_running_lock, flags);
		return IRQ_HANDLED;
	}

	spin_lock(&master->xferqueue.lock);
	dw_i3c_master_end_xfer_locked(master, status);
	if (status & INTR_TRANSFER_ERR_STAT)
		writel(INTR_TRANSFER_ERR_STAT, master->regs + INTR_STATUS);
	spin_unlock(&master->xferqueue.lock);

#if IS_ENABLED(CONFIG_XRING_I3C_IBI)
	if (status & INTR_IBI_THLD_STAT)
		dw_i3c_master_irq_handle_ibis(master);
#endif

	master->i3c_status = XR_I3C_IRQ_EXIT;
	spin_unlock_irqrestore(&master->irq_running_lock, flags);

	return IRQ_HANDLED;
}

static const struct i3c_master_controller_ops dw_mipi_i3c_ops = {
	.bus_init = dw_i3c_master_bus_init,
	.bus_cleanup = dw_i3c_master_bus_cleanup,
	.attach_i3c_dev = dw_i3c_master_attach_i3c_dev,
	.reattach_i3c_dev = dw_i3c_master_reattach_i3c_dev,
	.detach_i3c_dev = dw_i3c_master_detach_i3c_dev,
	.do_daa = dw_i3c_master_daa,
	.supports_ccc_cmd = dw_i3c_master_supports_ccc_cmd,
	.send_ccc_cmd = dw_i3c_master_send_ccc_cmd,
	.priv_xfers = dw_i3c_master_priv_xfers,
	.attach_i2c_dev = dw_i3c_master_attach_i2c_dev,
	.detach_i2c_dev = dw_i3c_master_detach_i2c_dev,
	.i2c_xfers = dw_i3c_master_i2c_xfers,
#if IS_ENABLED(CONFIG_XRING_I3C_IBI)
	.request_ibi = dw_i3c_master_request_ibi,
	.free_ibi = dw_i3c_master_free_ibi,
	.enable_ibi = dw_i3c_master_enable_ibi,
	.disable_ibi = dw_i3c_master_disable_ibi,
	.recycle_ibi_slot = dw_i3c_master_recycle_ibi_slot,
#endif
};

int dw_i3c_common_probe(struct dw_i3c_master *master,
			struct platform_device *pdev)
{
	int ret;
	int int_flag = 0;
	struct resource *mem = NULL;

	master->dev = &pdev->dev;

#if IS_ENABLED(CONFIG_XRING_I3C_IBI)
	if (!master->platform_ops)
		master->platform_ops = &dw_i3c_platform_ops_default;
#endif

	master->regs = devm_platform_get_and_ioremap_resource(pdev, 0, &mem);
	if (IS_ERR(master->regs))
		return PTR_ERR(master->regs);

	master->ip_paddr = mem->start;
	master->data_fifo_addr = (dma_addr_t)(master->ip_paddr + RX_TX_DATA_PORT);
	master->cmd_fifo_addr = (dma_addr_t)(master->ip_paddr + COMMAND_QUEUE_PORT);
	master->resp_fifo_addr = (dma_addr_t)(master->ip_paddr + RESPONSE_QUEUE_PORT);

	master->clk_cnt = 0;
	master->rst_cnt = 0;

	master->core_clk = devm_clk_get(&pdev->dev, "clk_i3c");
	if (IS_ERR(master->core_clk))
		return PTR_ERR(master->core_clk);

	master->pclk = devm_clk_get(&pdev->dev, "pclk_i3c");
	if (IS_ERR(master->pclk))
		return PTR_ERR(master->pclk);

	master->prst = devm_reset_control_get_optional_exclusive(&pdev->dev, "prst");
	if (IS_ERR(master->prst))
		return PTR_ERR(master->prst);

	master->core_rst = devm_reset_control_get_optional_exclusive(&pdev->dev, "rst");
	if (IS_ERR(master->core_rst))
		return PTR_ERR(master->core_rst);

	/* deassert reset */
	ret = i3c_deassert_rst(master, true);
	if (ret < 0) {
		dev_err(master->dev, "deassert rst/prst failed, ret = %d\n", ret);
		return ret;
	}

	/* enable clocks */
	ret = i3c_prepare_clk(master, I3C_CLK_PREPARE_ENABLE);
	if (ret)
		goto err_disable_core_clk;

	pr_info("clk_cnt: %u, rst_cnt: %u\n", master->clk_cnt, master->rst_cnt);

	spin_lock_init(&master->xferqueue.lock);
	INIT_LIST_HEAD(&master->xferqueue.list);
	spin_lock_init(&master->irq_running_lock);
	master->i3c_status = XR_I3C_TRANS_DONE;
	mutex_init(&master->xfer_lock);

	ret = device_property_read_u32(master->dev, "hw-spinlock", &master->hw_spinlock_id);
	if (!ret && master->hw_spinlock_id) {
		master->hwspin_lock = hwspin_lock_request_specific(master->hw_spinlock_id);
		if (!master->hwspin_lock) {
			dev_err(master->dev, "hwspin_lock request error, id: %u\n", master->hw_spinlock_id);
			ret = -EBUSY;
			goto request_hwlock_failed;
		}
		dev_info(master->dev, "hwspin_lock request id: %u\n", master->hw_spinlock_id);
	}

	ret = device_property_read_u32(master->dev, "i3c-id", &master->i3c_bus_id);
	if (!ret) {
		master->base.bus.id = master->i3c_bus_id;
		pr_debug("i3c-id: %u\n", master->i3c_bus_id);
	}

	/* clear and register interrupts */
	writel(INTR_ALL, master->regs + INTR_STATUS);
	master->irq = platform_get_irq(pdev, 0);
	ret = devm_request_irq(&pdev->dev, master->irq,
				dw_i3c_master_irq_handler, int_flag,
				dev_name(&pdev->dev), master);
	if (ret)
		goto err_assert_rst;

	/* keep IRQ-to-GIC path enabled during init */
	pr_debug("request irq and register success\n");

	platform_set_drvdata(pdev, master);

	/* Information regarding the FIFOs/QUEUEs depth */
	ret = readl(master->regs + QUEUE_STATUS_LEVEL);
	master->caps.cmdfifodepth = QUEUE_STATUS_LEVEL_CMD(ret);

	ret = readl(master->regs + DATA_BUFFER_STATUS_LEVEL);
	master->caps.datafifodepth = DATA_BUFFER_STATUS_LEVEL_TX(ret);

	dev_dbg(&pdev->dev, "master->caps.cmdfifodepth: 0x%x, master->caps.datafifodepth: 0x%x\n",
		master->caps.cmdfifodepth, master->caps.datafifodepth);

	ret = readl(master->regs + DEVICE_ADDR_TABLE_POINTER);
	master->datstartaddr = ret;  /* s32 to u16, 0x280 */
	master->maxdevs = ret >> DEV_ADDR_TABLE_DEPTH_OFFSET; /* 0x8 */
	master->free_pos = GENMASK(master->maxdevs - 1, 0); /* 0xFF */

	dev_dbg(&pdev->dev, "master->datstartaddr: 0x%x\n", master->datstartaddr);
	dev_dbg(&pdev->dev, "master->maxdevs: 0x%x, master->free_pos: 0x%x\n", master->maxdevs, master->free_pos);

	/**
	 * For i2c devices that support the i3c mode, if only the i2c mode is used,
	 * this attribute can be added in the DTS to prevent the device from entering the i3c mode.
	 */
	master->only_i2c = false;
	ret = device_property_read_bool(master->dev, "i2c-mode");
	if (ret) {
		dev_dbg(&pdev->dev, "only i2c mode\n");
		master->only_i2c = true;
	}

	master->share_pinctrl = false;
	ret = device_property_read_bool(master->dev, "share-pinctrl");
	if (ret) {
		dev_dbg(&pdev->dev, "i3c - share pinctrl\n");
		master->share_pinctrl = true;
	}

	ret = i3c_init_recovery_info(master);
	if (ret) {
		master->scl_gpiod = NULL;
		master->sda_gpiod = NULL;
		dev_dbg(&pdev->dev, "i3c not support recovery.\n");
	}

	ret = i3c_master_register(&master->base, &pdev->dev, &dw_mipi_i3c_ops, false);
	if (ret)
		goto err_assert_rst;

	ret = xr_i3c_dma_init(master);
	if (ret)
		dev_warn(&pdev->dev, "dma init failed: %d\n", ret);

	ret = xr_i3c_debugfs_init(master);
	if (ret)
		dev_warn(&pdev->dev, "debugfs init failed: %d\n", ret);

	/* disable IRQ at GIC level before entering idle */
	disable_hardirq(master->irq);

	/* disable clocks */
	ret = i3c_prepare_clk(master, I3C_CLK_DISABLE);
	if (ret < 0) {
		i3c_deassert_rst(master, false);
		return ret;
	}

	/* assert reset */
	ret = i3c_deassert_rst(master, false);
	if (ret < 0) {
		dev_err(master->dev, "assert rst/prst failed, ret = %d\n", ret);
		return ret;
	}

	pr_info("clk_cnt: %u, rst_cnt: %u\n", master->clk_cnt, master->rst_cnt);

	dev_info(&pdev->dev, "i3c-%u (core bus: %u) init success, init_done: %u\n",
			master->i3c_bus_id, master->base.bus.id, master->base.init_done);

	return 0;

err_assert_rst:
	i3c_deassert_rst(master, false);

	if (master->hwspin_lock)
		hwspin_lock_free(master->hwspin_lock);

request_hwlock_failed:
err_disable_core_clk:
	i3c_prepare_clk(master, I3C_CLK_DISABLE_UNPREPARE);

	dev_err(&pdev->dev, "i3c-%u init failed, clk_cnt: %u, rst_cnt: %u\n",
			master->i3c_bus_id, master->clk_cnt, master->rst_cnt);

	return ret;
}
EXPORT_SYMBOL_GPL(dw_i3c_common_probe);

void dw_i3c_common_remove(struct dw_i3c_master *master)
{
	int ret;

	xr_i3c_cleanup_debugfs(master);
	xr_i3c_release_dma(master);

	if (master->hwspin_lock)
		hwspin_lock_free(master->hwspin_lock);

	ret = i3c_deassert_rst(master, true);
	if (ret < 0) {
		dev_err(master->dev, "deassert rst/prst failed, ret = %d\n", ret);
		return;
	}

	ret = i3c_prepare_clk(master, I3C_CLK_ENABLE);
	if (ret) {
		dev_err(master->dev, "prepare clk failed, ret = %d\n", ret);
		i3c_deassert_rst(master, false);
		return;
	}

	i3c_master_unregister(&master->base);

	i3c_prepare_clk(master, I3C_CLK_DISABLE_UNPREPARE);

	i3c_deassert_rst(master, false);
}
EXPORT_SYMBOL_GPL(dw_i3c_common_remove);

/* base platform implementation */

static int dw_i3c_probe(struct platform_device *pdev)
{
	struct dw_i3c_master *master = NULL;

	master = devm_kzalloc(&pdev->dev, sizeof(*master), GFP_KERNEL);
	if (!master)
		return -ENOMEM;

	return dw_i3c_common_probe(master, pdev);
}

static void dw_i3c_remove(struct platform_device *pdev)
{
	struct dw_i3c_master *master = platform_get_drvdata(pdev);

	dw_i3c_common_remove(master);
}

static const struct dev_pm_ops xr_i3c_pm_ops = {
	NOIRQ_SYSTEM_SLEEP_PM_OPS(xr_i3c_suspend, xr_i3c_resume)
};

static const struct of_device_id dw_i3c_master_of_match[] = {
	{ .compatible = "snps,dw-i3c-master-1.00a", },
	{},
};
MODULE_DEVICE_TABLE(of, dw_i3c_master_of_match);

static struct platform_driver dw_i3c_driver = {
	.probe = dw_i3c_probe,
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0)
	.remove = dw_i3c_remove,
#else
	.remove_new = dw_i3c_remove,
#endif
	.driver = {
		.name = "dw-i3c-master",
		.of_match_table = dw_i3c_master_of_match,
		.pm = &xr_i3c_pm_ops,
	},
};
module_platform_driver(dw_i3c_driver);

MODULE_AUTHOR("Vitor Soares <vitor.soares@synopsys.com>");
MODULE_AUTHOR("Hu Wei <huwei19@xiaomi.com>");
MODULE_DESCRIPTION("DesignWare MIPI I3C driver");
MODULE_LICENSE("GPL v2");
