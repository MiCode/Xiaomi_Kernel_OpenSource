// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2007 Ben Dooks
 * Copyright (c) 2008 Simtec Electronics
 *     Ben Dooks <ben@simtec.co.uk>, <ben-linux@fluff.org>
 * Copyright (c) 2013 Tomasz Figa <tomasz.figa@gmail.com>
 * Copyright (c) 2017 xring Electronics Co., Ltd.
 *
 * PWM driver for xring SoCs
 */
#include <linux/bitops.h>
#include <linux/clk.h>
#include <linux/export.h>
#include <linux/err.h>
#include <linux/io.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/pwm.h>
#include <linux/slab.h>
#include <linux/spinlock.h>
#include <linux/time.h>
#include <linux/reset.h>
#include <linux/version.h>
#include <dt-bindings/xring/platform-specific/pwm.h>
#include <dt-bindings/xring/platform-specific/peri_crg.h>
#include <linux/dmaengine.h>
#include <linux/dma-mapping.h>
#include <linux/scatterlist.h>
#include <linux/completion.h>
#include <linux/interrupt.h>
#include <linux/math.h>
#include <linux/init.h>
#include <linux/property.h>
#include <linux/miscdevice.h>
#include <linux/delay.h>
#include <linux/uaccess.h>
#include <linux/pinctrl/consumer.h>
#include <dt-bindings/xring/platform-specific/dma/xr_dma_consumer.h>

#define PWM_CR_POLARITY_HIGH		1
#define PWM_CR_ENABLE			0

#define ENLARGEMENT_FACTOR		100

#define CLK_FREQ			1920000

/* pwm frequency: 20 ~ 30 Hz */
#define PWM_FREQ_MIN			20
#define PWM_FREQ_MAX			30

/* pwm step accuracy: 6 ~ 13 */
#define PWM_STEP_ACCURACY_MIN		6
#define PWM_STEP_DEFAULT		13
#define PWM_STEP_ACCURACY_MAX		14

#define PWM_NUM				1

#define PWM_DMA_MAX_SG_NUM		5

struct dma_tx_msg {
	u32			num;
	u8			*dma_buf;
};

struct xr_pwm_dma {
	struct dma_chan		*tx_fifo_chan;
	struct dma_slave_config	tx_config;
	struct dma_tx_msg	dma_tx_msgs[PWM_DMA_MAX_SG_NUM];
	struct scatterlist	tx_data_sg[PWM_DMA_MAX_SG_NUM];
	struct dma_async_tx_descriptor	*tx_desc;
};

#define XR_PWM_DMA_TRANSFER_TIMEOUT		100000  /* ms */
#define PWM_DMA_BLOCK_SIZE			(3 * 1024 * 1024) /* 3 Mbytes */
#define PWM_DMA_MAX_SIZE			(13 * 1024 * 1024) /* 13 Mbytes */
#define CMD_DMA_WIDTH_4BYTE(x)			((x) * DMA_SLAVE_BUSWIDTH_4_BYTES)

#define XR_PWM_CLK_NUMS				2
#define XR_PCLK_PREFIX_NAME			"pclk"
#define XR_PCLK_PREFIX_LEN			4
#define XR_PWM_PERID_INVALID			2 /* tmpdebug pwm dma use period == 2 (pwm not use) */

#ifdef pr_fmt
#undef pr_fmt
#endif
#define pr_fmt(fmt)		"XR_WPM[%s:%d]: " fmt, __func__, __LINE__

/**
 * struct xring_pwm_chip - private data of PWM chip
 * @chip:		generic PWM chip
 * @base:		base address of mapped PWM registers
 * @base_clk:		base clock used to drive the timers
 */
struct xring_pwm_chip {
	struct pwm_chip *chip;
	void __iomem *base;
	struct clk *base_clk;
	struct clk *base_pclk;
	spinlock_t lock;
	struct reset_control *rst;
	struct xr_pwm_dma *pwm_dma;
	struct completion dma_complete;
	resource_size_t ip_paddr;
	int irq;
	struct device *dev;
	bool has_ir_mode;
	bool use_ir_mode;
	struct pinctrl *pinctrl;
	bool pinctrl_inited;
};

/**
 * struct xring_pwm_channel - private data of PWM channel
 * @period_ns:	current period in nanoseconds programmed to the hardware
 * @duty_ns:	current duty time in nanoseconds programmed to the hardware
 * @step_accuracy:	it affects the accuracy of the pwm
 */
struct xring_pwm_channel {
	int period_ns;
	int duty_ns;
	int step_accuracy;
};

/**
 * struct xring_pwm_register_data - data of pwm register
 * @pwm_period:  the value of pwm_period register
 * @step_period:  the value of step_period register
 * @pulse_width_value:  the value of pulse_width_value register
 * @pwm_cr:  the value of pwm_cr register
 */
struct xring_pwm_register_data {
	int pwm_period;
	int step_period;
	int pulse_width_value;
	int pwm_cr;
};

struct xring_pwm_register_data *reg_data;
struct xring_pwm_chip *g_chip;
static DEFINE_MUTEX(ir_dma_mutex);


static inline struct xring_pwm_chip *to_xring_pwm_chip(struct pwm_chip *chip)
{
	return pwmchip_get_drvdata(chip);
}

static int xring_pwm_pinsctrl(struct xring_pwm_chip *chip, const char *name)
{
	struct pinctrl_state *state;
	int ret;

	if (!chip || !chip->dev) {
		pr_err("pwm chip not initialized.\n");
		return -ENODEV;
	}

	if (!chip->has_ir_mode)
		return 0;

	if (!chip->pinctrl_inited) {
		chip->pinctrl = devm_pinctrl_get(chip->dev);
		if (IS_ERR(chip->pinctrl))
			return -EIO;

		chip->pinctrl_inited = true;
	}

	state = pinctrl_lookup_state(chip->pinctrl, name);
	if (IS_ERR(state))
		return -EIO;

	ret = pinctrl_select_state(chip->pinctrl, state);
	if (ret < 0)
		return -EIO;

	return 0;
}

static int xring_pwm_enable(struct pwm_chip *chip, struct pwm_device *pwm)
{
	struct xring_pwm_chip *xring_chip;
	unsigned long flags;
	u32 tcon;

	if (chip == NULL) {
		pr_err("Structure pointer pwm_chip should not be empty\n");
		return -EINVAL;
	}
	if (pwm == NULL) {
		pr_err("Structure pointer pwm_device should not be empty\n");
		return -EINVAL;
	}

	xring_chip = to_xring_pwm_chip(chip);
	if (xring_chip == NULL) {
		pr_err("Failed to obtain the chip of the pwm\n");
		return -ENODEV;
	}
	spin_lock_irqsave(&xring_chip->lock, flags);
	tcon = readl(xring_chip->base + PWM_CTRL);
	tcon |= BIT(PWM_CR_ENABLE);
	writel(tcon, xring_chip->base + PWM_CTRL);
	spin_unlock_irqrestore(&xring_chip->lock, flags);

	return 0;
}

static void xring_pwm_disable(struct pwm_chip *chip, struct pwm_device *pwm)
{
	struct xring_pwm_chip *xring_chip;
	unsigned long flags;
	u32 tcon;

	if (chip == NULL) {
		pr_err("Structure pointer pwm_chip should not be empty\n");
		return;
	}
	if (pwm == NULL) {
		pr_err("Structure pointer pwm_device should not be empty\n");
		return;
	}

	xring_chip = to_xring_pwm_chip(chip);
	if (xring_chip == NULL) {
		pr_err("Failed to obtain the chip of the pwm\n");
		return;
	}
	spin_lock_irqsave(&xring_chip->lock, flags);
	tcon = readl(xring_chip->base + PWM_CTRL);
	tcon &= ~BIT(PWM_CR_ENABLE);
	writel(tcon, xring_chip->base + PWM_CTRL);
	spin_unlock_irqrestore(&xring_chip->lock, flags);
}

/*Calculated PWM period*/
static int calc_pwm_period(unsigned long clk_freq, unsigned long pwm_freq)
{
	if (pwm_freq == 0) {
		pr_err("The dividend cannot be 0\n");
		return -EINVAL;
	} else {
		return (clk_freq / pwm_freq);
	}
}

/*Calculate the period value of the stepping precision*/
static int calc_step_period(unsigned long clk_freq, unsigned long pwm_freq, int step_accuracy)
{
	unsigned long temp;
	uint64_t dividend;

	temp = pwm_freq * (int_pow(2, step_accuracy) - 1);
	if (temp == 0) {
		pr_err("The dividend cannot be 0\n");
		return -EINVAL;
	}

	dividend = (uint64_t)clk_freq + temp / 2;
	return (dividend / temp);
}

/*Calculate the PWM pulse width period value*/
static int calc_pulse_width_value(int pwm_period, int step_period, int ratio)
{
	uint64_t numerator, denominator, result;

	if (step_period == 0) {
		pr_err("The dividend cannot be 0\n");
		return -EINVAL;
	}

	numerator = (uint64_t)ratio * pwm_period;
	denominator = (uint64_t)step_period * ENLARGEMENT_FACTOR;
	numerator += denominator / 2;
	result = numerator / denominator;

	if (result > INT_MAX) {
		pr_err("Result overflow: %llu\n", result);
		return -EOVERFLOW;
	}

	return (int)result;
}

static u32 pwm_get_clk_rate_hz(struct pwm_chip *chip)
{
	int ret;
	u32 dummy_clk = 0;
	struct xring_pwm_chip *xring_chip;

	xring_chip = to_xring_pwm_chip(chip);
	ret = device_property_read_u32(xring_chip->dev, "dummy-core-clk", &dummy_clk);
	if (!ret && dummy_clk) {
		dev_info(xring_chip->dev, "debug, dummy-core-clk: %u\n", dummy_clk);
		return dummy_clk;
	}

	return clk_get_rate(xring_chip->base_clk);
}

static int xring_pwm_config(struct pwm_chip *chip, struct pwm_device *pwm,
			      int duty_ns, int period_ns)
{
	unsigned long clk_rate;
	unsigned long pwm_freq;
	unsigned long flags;
	int pwm_period, step_period, pulse_width_value, ratio;
	struct xring_pwm_chip *xring_chip;
	struct xring_pwm_channel xring_chan;
	u32 val;
	int ret;

	if (chip == NULL) {
		pr_err("Structure pointer pwm_chip should not be empty\n");
		return -EINVAL;
	}
	if (pwm == NULL) {
		pr_err("Structure pointer pwm_device should not be empty\n");
		return -EINVAL;
	}

	xring_chip = to_xring_pwm_chip(chip);
	if (xring_chip == NULL) {
		pr_err("Failed to obtain the chip of the pwm\n");
		return -ENODEV;
	}

	ret = device_property_read_u32(xring_chip->dev, "accuracy", &xring_chan.step_accuracy);
	if (ret)
		xring_chan.step_accuracy = PWM_STEP_DEFAULT;

	if (period_ns > NSEC_PER_SEC || duty_ns > period_ns) {
		dev_err(xring_chip->dev,
			"Invalid period_ns(%d) or duty_ns(%d), please check it\n",
			period_ns, duty_ns);
		return -EINVAL;
	}
	if (xring_chan.step_accuracy < PWM_STEP_ACCURACY_MIN
		|| xring_chan.step_accuracy > PWM_STEP_ACCURACY_MAX) {
		dev_err(xring_chip->dev, "Invalid step_accuracy(%d), please check it\n"
			, xring_chan.step_accuracy);
		return -EINVAL;
	}
	xring_chan.duty_ns = duty_ns;
	xring_chan.period_ns = period_ns;

	clk_rate = (unsigned long)pwm_get_clk_rate_hz(chip);
	pwm_freq = NSEC_PER_SEC / period_ns;
	ratio = (duty_ns / (period_ns / ENLARGEMENT_FACTOR));

	if (pwm_freq < PWM_FREQ_MIN || pwm_freq > PWM_FREQ_MAX) {
		dev_err(xring_chip->dev, "Invalid pwm_freq = %lu, please check it\n", pwm_freq);
		return -EINVAL;
	}

	pwm_period = calc_pwm_period(clk_rate, pwm_freq);
	step_period = calc_step_period(clk_rate, pwm_freq, xring_chan.step_accuracy);
	pulse_width_value = calc_pulse_width_value(pwm_period, step_period, ratio);

	dev_info(xring_chip->dev, "clk_rate:%lu, pwm_freq:%lu, step_accuracy:%d, ratio:%d\n",
		clk_rate, pwm_freq, xring_chan.step_accuracy, ratio);
	dev_info(xring_chip->dev, "pwm_period=%d, step_period=%d, pulse_width_value=%d\n",
		pwm_period, step_period, pulse_width_value);

	spin_lock_irqsave(&xring_chip->lock, flags);

	/* select pwm mode */
	val = readl(xring_chip->base + PWM_CTRL);
	val &= ~BIT(PWM_CTRL_IRC_MODE_SHIFT);
	writel(val, xring_chip->base + PWM_CTRL);

	writel(pwm_period - 1, xring_chip->base + PWM_PERIOD);
	writel(step_period - 1, xring_chip->base + PWM_STEP);
	writel(pulse_width_value, xring_chip->base + PWM_PULSE_WIDTH);
	spin_unlock_irqrestore(&xring_chip->lock, flags);
	return 0;
}

static int xring_pwm_set_polarity(struct pwm_chip *chip,
				    struct pwm_device *pwm,
				    enum pwm_polarity polarity)
{
	struct xring_pwm_chip *xring_chip;
	u32 val;
	unsigned long flags;

	if (chip == NULL) {
		pr_err("Structure pointer pwm_chip should not be empty\n");
		return -EINVAL;
	}
	if (pwm == NULL) {
		pr_err("Structure pointer pwm_device should not be empty\n");
		return -EINVAL;
	}

	xring_chip = to_xring_pwm_chip(chip);
	if (xring_chip == NULL) {
		pr_err("Failed to obtain the chip of the pwm\n");
		return -ENODEV;
	}
	spin_lock_irqsave(&xring_chip->lock, flags);
	val = readl(xring_chip->base + PWM_CTRL);
	if (polarity == PWM_POLARITY_INVERSED)
		val &= ~BIT(PWM_CR_POLARITY_HIGH);  /* PWM_CTL[1], pwm_lev: 0-low; 1-high */
	else
		val |= BIT(PWM_CR_POLARITY_HIGH);
	writel(val, xring_chip->base + PWM_CTRL);
	spin_unlock_irqrestore(&xring_chip->lock, flags);
	return 0;
}

static void xring_pwm_release_dma(struct xring_pwm_chip *chip)
{
	if (chip && chip->pwm_dma && chip->pwm_dma->tx_fifo_chan) {
		dma_release_channel(chip->pwm_dma->tx_fifo_chan);
		chip->pwm_dma->tx_fifo_chan = NULL;
	}
}

static int config_dma_tx_chan(struct xring_pwm_chip *chip)
{
	int ret;
	struct xr_dma_peripheral_config tx_peri_cfg = {0};

	chip->pwm_dma->tx_config.dst_addr = (dma_addr_t)(chip->ip_paddr + PWM_TX_DATA);
	chip->pwm_dma->tx_config.dst_addr_width = DMA_SLAVE_BUSWIDTH_4_BYTES;
	chip->pwm_dma->tx_config.direction = DMA_MEM_TO_DEV;

	tx_peri_cfg.dma_per_cfg_flag = USE_DMA_PER_CFG;
	tx_peri_cfg.force_abort = DMA_CHAN_FORCE_ABORT;
	tx_peri_cfg.src_msize = DMA_MSIZE_BURST_TRANS_LEN_1;
	tx_peri_cfg.dst_msize = DMA_MSIZE_BURST_TRANS_LEN_1;
	tx_peri_cfg.custom_msize_flag = DMA_CHAN_CUSTOM_MSIZE;
	chip->pwm_dma->tx_config.peripheral_config = &tx_peri_cfg;
	chip->pwm_dma->tx_config.peripheral_size = sizeof(tx_peri_cfg);

	ret = dmaengine_slave_config(chip->pwm_dma->tx_fifo_chan, &chip->pwm_dma->tx_config);
	if (ret < 0)
		dev_err(chip->dev, "can't configure tx channel (%d)\n", ret);

	return ret;
}

static void pwm_dma_tx_callback(void *data)
{
	struct xring_pwm_chip *chip = (struct xring_pwm_chip *)data;

	complete(&chip->dma_complete);
}

static void fill_dma_buffer(u32 cmd_dma_buf_size, u8 *dma_tx_buf)
{
	u32 i;

	for (i = 0; i < cmd_dma_buf_size; i++)
		dma_tx_buf[i] = 0xA5;
}

static int xring_pwm_get_dma_sg_num(u32 size, u32 *m_size, u32 *n_size)
{
	*m_size = size / PWM_DMA_BLOCK_SIZE;
	*n_size = size % PWM_DMA_BLOCK_SIZE;

	if (*n_size == 0)
		return *m_size;
	else
		return (*m_size + 1);
}

static int xring_pwm_dma_trans(struct pwm_chip *chip)
{
	u32 cmd_dma_buf_size, m_size, n_size;
	dma_addr_t buf_dma_addr;
	int ret = 0;
	dma_cookie_t tx_cookie;
	unsigned long flags;
	unsigned long timeout;
	u32 val;
	int tx_sg_num, i;
	int mapped_sg_num = 0;
	struct xring_pwm_chip *xring_chip = to_xring_pwm_chip(chip);

	reinit_completion(&xring_chip->dma_complete);

	ret = config_dma_tx_chan(xring_chip);
	if (ret < 0) {
		pr_err("can't configure tx channel, ret = %d\n", ret);
		return ret;
	}

	cmd_dma_buf_size = PWM_DMA_MAX_SIZE;

	tx_sg_num = xring_pwm_get_dma_sg_num(cmd_dma_buf_size, &m_size, &n_size);
	if (tx_sg_num > PWM_DMA_MAX_SG_NUM || tx_sg_num == 0) {
		dev_err(xring_chip->dev, "tx sg num(%d) > PWM_DMA_MAX_SG_NUM(%d)\n",
			tx_sg_num, PWM_DMA_MAX_SG_NUM);
		return -EINVAL;
	}

	sg_init_table(xring_chip->pwm_dma->tx_data_sg, tx_sg_num);

	for (i = 0; i < tx_sg_num; i++) {
		if (i == m_size)
			xring_chip->pwm_dma->dma_tx_msgs[i].num = n_size;
		else
			xring_chip->pwm_dma->dma_tx_msgs[i].num = PWM_DMA_BLOCK_SIZE;

		xring_chip->pwm_dma->dma_tx_msgs[i].dma_buf =
			kzalloc(xring_chip->pwm_dma->dma_tx_msgs[i].num, GFP_KERNEL);
		if (!xring_chip->pwm_dma->dma_tx_msgs[i].dma_buf) {
			dev_err(xring_chip->dev, "alloc dma buf failed at sg[%d]\n", i);
			ret = -ENOMEM;
			goto cmd_map_error;
		}

		fill_dma_buffer(xring_chip->pwm_dma->dma_tx_msgs[i].num,
			xring_chip->pwm_dma->dma_tx_msgs[i].dma_buf);
		buf_dma_addr = dma_map_single(xring_chip->pwm_dma->tx_fifo_chan->device->dev,
			(void *)xring_chip->pwm_dma->dma_tx_msgs[i].dma_buf,
			xring_chip->pwm_dma->dma_tx_msgs[i].num,
			DMA_TO_DEVICE);
		if (dma_mapping_error(xring_chip->pwm_dma->tx_fifo_chan->device->dev, buf_dma_addr)) {
			dev_err(xring_chip->dev, "tx cmd/data buf, DMA mapping failed\n");
			ret = -ENOMEM;
			goto cmd_map_error;
		}

		sg_dma_address(&xring_chip->pwm_dma->tx_data_sg[i]) = buf_dma_addr;
		sg_dma_len(&xring_chip->pwm_dma->tx_data_sg[i]) = xring_chip->pwm_dma->dma_tx_msgs[i].num;
		mapped_sg_num++;
	}

	dev_dbg(xring_chip->dev, "alloc tx buff okay, tx_sg_num:%d, m_size:%u, n_size:%u\n",
		tx_sg_num, m_size, n_size);

	xring_chip->pwm_dma->tx_desc = dmaengine_prep_slave_sg(xring_chip->pwm_dma->tx_fifo_chan,
		xring_chip->pwm_dma->tx_data_sg, tx_sg_num, DMA_MEM_TO_DEV,
		DMA_PREP_INTERRUPT | DMA_CTRL_ACK);
	if (!xring_chip->pwm_dma->tx_desc) {
		dev_err(xring_chip->dev, "tx cmd/data buf, DMA prepare failed\n");
		ret = -ENOMEM;
		goto tx_pre_error;
	}

	xring_chip->pwm_dma->tx_desc->callback = pwm_dma_tx_callback;
	xring_chip->pwm_dma->tx_desc->callback_param = (void *)(xring_chip);

	tx_cookie = dmaengine_submit(xring_chip->pwm_dma->tx_desc);
	if (dma_submit_error(tx_cookie)) {
		dev_err(xring_chip->dev, "DMA submit failed\n");
		ret = -EIO;
		goto tx_pre_error;
	}

	spin_lock_irqsave(&xring_chip->lock, flags);

	/* disable pwm */
	val = readl(xring_chip->base + PWM_CTRL);
	val &= ~BIT(PWM_CR_ENABLE);
	writel(val, xring_chip->base + PWM_CTRL);

	/* select ir mode */
	val = readl(xring_chip->base + PWM_CTRL);
	val |= BIT(PWM_CTRL_IRC_MODE_SHIFT);
	writel(val, xring_chip->base + PWM_CTRL);

	/* unmask intr */
	writel(0, xring_chip->base + PWM_INTR_INT_MASK);

	/* enable pwm */
	val = readl(xring_chip->base + PWM_CTRL);
	val |= BIT(PWM_CR_ENABLE);
	writel(val, xring_chip->base + PWM_CTRL);

	spin_unlock_irqrestore(&xring_chip->lock, flags);

	dma_async_issue_pending(xring_chip->pwm_dma->tx_fifo_chan);

	timeout = wait_for_completion_timeout(&xring_chip->dma_complete,
		XR_PWM_DMA_TRANSFER_TIMEOUT);
	if (!timeout) {
		dev_err(xring_chip->dev, "pwm dma transfer timed out\n");
		ret = -ETIMEDOUT;
		dmaengine_terminate_sync(xring_chip->pwm_dma->tx_fifo_chan);
	}

tx_pre_error:
	xring_chip->pwm_dma->tx_desc = NULL;
	tx_cookie = 0;
cmd_map_error:
	for (i = 0; i < tx_sg_num; i++) {
		if (xring_chip->pwm_dma->dma_tx_msgs[i].dma_buf) {
			if (i < mapped_sg_num)
				dma_unmap_single(xring_chip->pwm_dma->tx_fifo_chan->device->dev,
					sg_dma_address(&xring_chip->pwm_dma->tx_data_sg[i]),
					sg_dma_len(&xring_chip->pwm_dma->tx_data_sg[i]),
					DMA_TO_DEVICE);
			kfree(xring_chip->pwm_dma->dma_tx_msgs[i].dma_buf);
			xring_chip->pwm_dma->dma_tx_msgs[i].dma_buf = NULL;
			xring_chip->pwm_dma->dma_tx_msgs[i].num = 0;
		}
	}
	dev_dbg(xring_chip->dev, "end, ret:%d.\n", ret);
	return ret;
}

static int xring_pwm_ir_dma_trans(const char __user *buf, size_t count)
{
	u32 cmd_dma_buf_size, m_size, n_size;
	dma_addr_t buf_dma_addr;
	dma_cookie_t tx_cookie;
	unsigned long flags;
	unsigned long timeout;
	int tx_sg_num = 0;
	int mapped_sg_num = 0;
	size_t offset = 0;
	int ret = 0;
	u32 val;
	int i;

	if (!g_chip || !g_chip->pwm_dma)
		return -ENODEV;

	if (!buf || count == 0)
		return -EINVAL;

	if (count > PWM_DMA_MAX_SIZE) {
		dev_err(g_chip->dev, "count(%zu) exceeds max size(%u)\n",
			count, PWM_DMA_MAX_SIZE);
		return -EINVAL;
	}

	if (!IS_ALIGNED(count, DMA_SLAVE_BUSWIDTH_4_BYTES)) {
		dev_err(g_chip->dev, "count(%zu) not 4-byte aligned\n", count);
		return -EINVAL;
	}

	reinit_completion(&g_chip->dma_complete);

	g_chip->use_ir_mode = true;

	ret = config_dma_tx_chan(g_chip);
	if (ret < 0) {
		dev_err(g_chip->dev, "can't configure tx channel (%d)\n", ret);
		return ret;
	}

	cmd_dma_buf_size = count;

	tx_sg_num = xring_pwm_get_dma_sg_num(cmd_dma_buf_size, &m_size, &n_size);
	if (tx_sg_num > PWM_DMA_MAX_SG_NUM || tx_sg_num == 0) {
		dev_err(g_chip->dev, "tx sg num(%d) > PWM_DMA_MAX_SG_NUM(%d)\n",
			tx_sg_num, PWM_DMA_MAX_SG_NUM);
		return -EINVAL;
	}

	sg_init_table(g_chip->pwm_dma->tx_data_sg, tx_sg_num);

	for (i = 0; i < tx_sg_num; i++) {
		if (i == m_size)
			g_chip->pwm_dma->dma_tx_msgs[i].num = n_size;
		else
			g_chip->pwm_dma->dma_tx_msgs[i].num = PWM_DMA_BLOCK_SIZE;

		g_chip->pwm_dma->dma_tx_msgs[i].dma_buf =
			kzalloc(g_chip->pwm_dma->dma_tx_msgs[i].num, GFP_KERNEL);
		if (!g_chip->pwm_dma->dma_tx_msgs[i].dma_buf) {
			dev_err(g_chip->dev, "alloc dma buf failed at sg[%d]\n", i);
			ret = -ENOMEM;
			goto cmd_map_error;
		}

		if (copy_from_user(g_chip->pwm_dma->dma_tx_msgs[i].dma_buf,
				   buf + offset,
				   g_chip->pwm_dma->dma_tx_msgs[i].num)) {
			dev_err(g_chip->dev, "copy_from_user failed at sg[%d]\n", i);
			ret = -EFAULT;
			goto cmd_map_error;
		}
		offset += g_chip->pwm_dma->dma_tx_msgs[i].num;

		buf_dma_addr = dma_map_single(g_chip->pwm_dma->tx_fifo_chan->device->dev,
			(void *)g_chip->pwm_dma->dma_tx_msgs[i].dma_buf,
			g_chip->pwm_dma->dma_tx_msgs[i].num,
			DMA_TO_DEVICE);
		if (dma_mapping_error(g_chip->pwm_dma->tx_fifo_chan->device->dev, buf_dma_addr)) {
			dev_err(g_chip->dev, "tx cmd/data buf, DMA mapping failed\n");
			ret = -ENOMEM;
			goto cmd_map_error;
		}
		sg_dma_address(&g_chip->pwm_dma->tx_data_sg[i]) = buf_dma_addr;
		sg_dma_len(&g_chip->pwm_dma->tx_data_sg[i]) = g_chip->pwm_dma->dma_tx_msgs[i].num;
		mapped_sg_num++;
	}

	dev_dbg(g_chip->dev, "alloc tx buff okay, tx_sg_num:%d, m_size:%u, n_size:%u\n",
		tx_sg_num, m_size, n_size);

	g_chip->pwm_dma->tx_desc = dmaengine_prep_slave_sg(g_chip->pwm_dma->tx_fifo_chan,
		g_chip->pwm_dma->tx_data_sg, tx_sg_num, DMA_MEM_TO_DEV,
		DMA_PREP_INTERRUPT | DMA_CTRL_ACK);
	if (!g_chip->pwm_dma->tx_desc) {
		dev_err(g_chip->dev, "tx cmd/data buf, DMA prepare failed\n");
		ret = -ENOMEM;
		goto tx_pre_error;
	}

	g_chip->pwm_dma->tx_desc->callback = pwm_dma_tx_callback;
	g_chip->pwm_dma->tx_desc->callback_param = (void *)(g_chip);

	tx_cookie = dmaengine_submit(g_chip->pwm_dma->tx_desc);
	if (dma_submit_error(tx_cookie)) {
		dev_err(g_chip->dev, "DMA submit failed\n");
		ret = -EIO;
		goto tx_pre_error;
	}

	spin_lock_irqsave(&g_chip->lock, flags);

	/* disable pwm */
	val = readl(g_chip->base + PWM_CTRL);
	val &= ~BIT(PWM_CR_ENABLE);
	writel(val, g_chip->base + PWM_CTRL);

	/* select ir mode */
	val = readl(g_chip->base + PWM_CTRL);
	val |= BIT(PWM_CTRL_IRC_MODE_SHIFT);
	writel(val, g_chip->base + PWM_CTRL);

	/* unmask intr */
	writel(0x1, g_chip->base + PWM_INTR_INT_MASK);

	/* enable pwm */
	val = readl(g_chip->base + PWM_CTRL);
	val |= BIT(PWM_CR_ENABLE);
	writel(val, g_chip->base + PWM_CTRL);

	spin_unlock_irqrestore(&g_chip->lock, flags);

	dma_async_issue_pending(g_chip->pwm_dma->tx_fifo_chan);

	timeout = wait_for_completion_timeout(&g_chip->dma_complete,
		XR_PWM_DMA_TRANSFER_TIMEOUT);
	if (!timeout) {
		dev_err(g_chip->dev, "pwm dma transfer timed out\n");
		ret = -ETIMEDOUT;
		dmaengine_terminate_sync(g_chip->pwm_dma->tx_fifo_chan);
	}

tx_pre_error:
	g_chip->pwm_dma->tx_desc = NULL;
	tx_cookie = 0;
cmd_map_error:
	for (i = 0; i < tx_sg_num; i++) {
		if (g_chip->pwm_dma->dma_tx_msgs[i].dma_buf) {
			if (i < mapped_sg_num)
				dma_unmap_single(g_chip->pwm_dma->tx_fifo_chan->device->dev,
					sg_dma_address(&g_chip->pwm_dma->tx_data_sg[i]),
					sg_dma_len(&g_chip->pwm_dma->tx_data_sg[i]),
					DMA_TO_DEVICE);
			kfree(g_chip->pwm_dma->dma_tx_msgs[i].dma_buf);
			g_chip->pwm_dma->dma_tx_msgs[i].dma_buf = NULL;
			g_chip->pwm_dma->dma_tx_msgs[i].num = 0;
		}
	}

	return ret;
}

static int xring_pwm_apply(struct pwm_chip *chip, struct pwm_device *pwm,
			      const struct pwm_state *state)
{
	int err;
	struct xring_pwm_chip *xring_chip = to_xring_pwm_chip(chip);

	if (state->period == XR_PWM_PERID_INVALID && xring_chip->has_ir_mode) {
		err = xring_pwm_dma_trans(chip);
		if (err)
			dev_err(xring_chip->dev, "pwm dma transfer failed\n");

		return err;
	}

	if (state->polarity != pwm->state.polarity) {
		if (pwm->state.enabled) {
			xring_pwm_disable(chip, pwm);
			pwm->state.enabled = false;
		}

		err = xring_pwm_set_polarity(chip, pwm, state->polarity);
		if (err)
			return err;

		pwm->state.polarity = state->polarity;
	}

	if (state->period != pwm->state.period ||
		state->duty_cycle != pwm->state.duty_cycle) {
		err = xring_pwm_config(pwm->chip, pwm,
					state->duty_cycle,
					state->period);
		if (err)
			return err;

		pwm->state.duty_cycle = state->duty_cycle;
		pwm->state.period = state->period;
	}
	if (state->enabled != pwm->state.enabled) {
		if (state->enabled) {
			err = xring_pwm_enable(chip, pwm);
			if (err)
				return err;
		} else {
			xring_pwm_disable(chip, pwm);
		}
		pwm->state.enabled = state->enabled;
	}
	return 0;
}

static const struct pwm_ops xring_pwm_ops = {
	.apply			= xring_pwm_apply,
};

static int xring_pwm_crg_config(struct device *dev)
{
	int ret;
	struct xring_pwm_chip *chip = dev_get_drvdata(dev);

	if (!chip) {
		pr_err("chip is SULL, please check drvdata.\n");
		return -EINVAL;
	}

	ret = reset_control_deassert(chip->rst);
	if (ret < 0) {
		dev_err(dev, "%s Couldn't deassert rst control: %d\n", __func__, ret);
		return ret;
	}

	ret = clk_prepare_enable(chip->base_pclk);
	if (ret < 0) {
		dev_err(dev, "failed to enable pwm_pclk\n");
		return ret;
	}

	ret = clk_prepare_enable(chip->base_clk);
	if (ret < 0) {
		dev_err(dev, "failed to enable pwm_clk\n");
		clk_disable_unprepare(chip->base_pclk);
		return ret;
	}

	ret = clk_set_rate(chip->base_clk, CLK_FREQ);
	if (ret < 0)
		dev_err(dev, "failed to set pwm_clk rate, used default.\n");

	return 0;
}

static struct pwm_device *xring_pwm_xlate(struct pwm_chip *chip,
					     const struct of_phandle_args *args)
{
	if (args->args[0] >= chip->npwm)
		return ERR_PTR(-EINVAL);

	return of_pwm_xlate_with_flags(chip, args);
}

static irqreturn_t xring_pwm_irq_handler(int this_irq, void *dev_id)
{
	struct xring_pwm_chip *chip = dev_id;
	unsigned long flags;
	u32 stat = 0, mask = 0, tcon;

	spin_lock_irqsave(&chip->lock, flags);

	/* read pwm irq stat & mask */
	stat = readl(chip->base + PWM_INTR_INT_STATUS);
	mask = readl(chip->base + PWM_INTR_INT_MASK);

	/* disable pwm */
	tcon = readl(chip->base + PWM_CTRL);
	tcon &= ~BIT(PWM_CR_ENABLE);
	writel(tcon, chip->base + PWM_CTRL);

	/* clear pwm irq */
	writel(BIT(PWM_INTR_INT_RAW_DMA_INTR_RAW_SHIFT), chip->base + PWM_INTR_INT_RAW);
	spin_unlock_irqrestore(&chip->lock, flags);

	if (stat)
		dev_err(chip->dev, "PWM IR irq mask: 0x%x, status: 0x%x\n", mask, stat);

	return IRQ_HANDLED;
}

static ssize_t pwm_ir_write(struct file *filp, const char __user *buf,
				size_t count, loff_t *f_pos)
{
	ssize_t status;
	int ret;

	if (!g_chip)
		return -ENODEV;

	mutex_lock(&ir_dma_mutex);

	/* switch pinctrl to default (PWM function) before DMA transfer */
	ret = xring_pwm_pinsctrl(g_chip, PINCTRL_STATE_DEFAULT);
	if (ret < 0) {
		dev_err(g_chip->dev, "pinctrl switch to default failed: %d\n", ret);
		mutex_unlock(&ir_dma_mutex);
		return ret;
	}

	status = xring_pwm_ir_dma_trans(buf, count);

	/* switch pinctrl to sleep (GPIO mode) after DMA transfer */
	ret = xring_pwm_pinsctrl(g_chip, PINCTRL_STATE_SLEEP);
	if (ret < 0)
		dev_err(g_chip->dev, "pinctrl switch to sleep failed: %d\n", ret);

	mutex_unlock(&ir_dma_mutex);

	return status ? status : count;
}

static long pwm_ir_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
	return 0;
}

const struct file_operations xring_pwm_ir_fops = {
	.owner = THIS_MODULE,
	.write = pwm_ir_write,
	.unlocked_ioctl = pwm_ir_ioctl,
};

struct miscdevice xring_pwm_ir = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "ir_spi",
	.fops = &xring_pwm_ir_fops
};


static int xring_pwm_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct xring_pwm_chip *chip;
	struct pwm_chip *pwmc;
	int ret;
	int i;
	const char *clk_name = NULL;
	unsigned long irq_flags;
	struct resource *mem = NULL;

	pwmc = devm_pwmchip_alloc(&pdev->dev, PWM_NUM, sizeof(*chip));
	if (IS_ERR(pwmc))
		return PTR_ERR(pwmc);

	chip = to_xring_pwm_chip(pwmc);
	g_chip = chip;

	reg_data = devm_kcalloc(&pdev->dev, 1, sizeof(*reg_data), GFP_KERNEL);
	if (!reg_data)
		return -ENOMEM;

	chip->pwm_dma = devm_kzalloc(dev, sizeof(struct xr_pwm_dma), GFP_KERNEL);
	if (!chip->pwm_dma)
		return -ENOMEM;

	init_completion(&chip->dma_complete);

	spin_lock_init(&chip->lock);

	pwmc->ops = &xring_pwm_ops;
	pwmc->of_xlate = xring_pwm_xlate;
	chip->dev = &pdev->dev;
	chip->chip = pwmc;
	chip->use_ir_mode = false;
	chip->pinctrl_inited = false;

	chip->base = devm_platform_get_and_ioremap_resource(pdev, 0, &mem);
	if (IS_ERR(chip->base)) {
		dev_err(dev, "failed to map pwm registers\n");
		return PTR_ERR(chip->base);
	}

	chip->ip_paddr = mem->start;
	platform_set_drvdata(pdev, chip);

	for (i = 0; i < XR_PWM_CLK_NUMS; i++) {
		ret = of_property_read_string_index(
					dev->of_node,
					"clock-names",
					i,
					&clk_name);
		if (ret < 0) {
			dev_err(dev, "clock-names get failed.\n");
			return ret;
		}

		if (memcmp(clk_name, XR_PCLK_PREFIX_NAME, XR_PCLK_PREFIX_LEN) == 0) {
			chip->base_pclk = devm_clk_get(dev, clk_name);
			if (IS_ERR(chip->base_pclk)) {
				dev_err(dev, "failed to get pwm pclk\n");
				return PTR_ERR(chip->base_pclk);
			}
		} else {
			chip->base_clk = devm_clk_get(dev, clk_name);
			if (IS_ERR(chip->base_clk)) {
				dev_err(dev, "failed to get pwm clk\n");
				return PTR_ERR(chip->base_clk);
			}
		}
	}

	chip->rst = devm_reset_control_get_exclusive(&pdev->dev, "rst");
	if (IS_ERR(chip->rst))  {
		dev_err(&pdev->dev, "Couldn't get rst control\n");
		goto get_rst_fail;
	}

	ret = xring_pwm_crg_config(dev);
	if (ret < 0) {
		dev_err(dev, "failed to config crg\n");
		goto crg_cfg_fail;
	}

	chip->has_ir_mode = device_property_present(chip->dev, "has-ir-mode");
	if (chip->has_ir_mode) {
		dev_info(&pdev->dev, "has ir mode\n");

		chip->irq = platform_get_irq(pdev, 0);
		irq_flags = IRQF_SHARED | IRQF_COND_SUSPEND;
		ret = devm_request_irq(dev, chip->irq,
					xring_pwm_irq_handler, irq_flags,
					dev_name(dev), chip);
		if (ret) {
			dev_err(dev, "failed to request IRQ %d\n", chip->irq);
			goto irq_req_fail;
		}

		chip->pwm_dma->tx_fifo_chan = dma_request_chan(dev, "pwmtx");
		if (IS_ERR(chip->pwm_dma->tx_fifo_chan)) {
			ret = PTR_ERR(chip->pwm_dma->tx_fifo_chan);
			dev_err(dev, "can't get the tx channel, %d\n", ret);
			chip->pwm_dma->tx_fifo_chan = NULL;
			goto dma_chan_req_fail;
		}

		ret = config_dma_tx_chan(chip);
		if (ret < 0) {
			dev_err(dev, "probe can't configure tx channel (%d)\n", ret);
			xring_pwm_release_dma(chip);
			goto dma_chan_cfg_fail;
		}
	}

	ret = pwmchip_add(chip->chip);
	if (ret < 0) {
		dev_err(dev, "failed to register PWM chip, ret = %d\n", ret);
		goto pwmc_add_fail;
	}

	ret = misc_register(&xring_pwm_ir);
	if (ret < 0) {
		pr_err("pwm test device register error.\n");
		goto misc_reg_fail;
	}
	pr_info("pwm ir device registered\n");

	return ret;

misc_reg_fail:
	pwmchip_remove(chip->chip);
pwmc_add_fail:
dma_chan_cfg_fail:
	if (!IS_ERR(chip->pwm_dma->tx_fifo_chan))
		dma_release_channel(chip->pwm_dma->tx_fifo_chan);
	chip->pwm_dma->tx_fifo_chan = NULL;

dma_chan_req_fail:
irq_req_fail:
	if (!IS_ERR(chip->base_clk))
		clk_disable_unprepare(chip->base_clk);
	if (!IS_ERR(chip->base_pclk))
		clk_disable_unprepare(chip->base_pclk);

crg_cfg_fail:
get_rst_fail:
	return ret;
}

static void xring_pwm_remove(struct platform_device *pdev)
{
	struct xring_pwm_chip *chip = platform_get_drvdata(pdev);

	misc_deregister(&xring_pwm_ir);
	g_chip = NULL;

	xring_pwm_release_dma(chip);

	pwmchip_remove(chip->chip);
	if (!IS_ERR(chip->base_pclk))
		clk_disable_unprepare(chip->base_pclk);
	if (!IS_ERR(chip->base_clk))
		clk_disable_unprepare(chip->base_clk);
}

#ifdef CONFIG_PM_SLEEP
static int xring_pwm_suspend(struct device *dev)
{
	struct xring_pwm_chip *our_chip = dev_get_drvdata(dev);

	dev_info(dev, "%s ++\n", __func__);

	reg_data->pwm_cr = readl(our_chip->base + PWM_CTRL);
	reg_data->pwm_period = readl(our_chip->base + PWM_PERIOD);
	reg_data->step_period = readl(our_chip->base + PWM_STEP);
	reg_data->pulse_width_value = readl(our_chip->base + PWM_PULSE_WIDTH);

	if (!IS_ERR(our_chip->base_pclk))
		clk_disable_unprepare(our_chip->base_pclk);
	if (!IS_ERR(our_chip->base_clk))
		clk_disable_unprepare(our_chip->base_clk);

	dev_info(dev, "%s --\n", __func__);
	return 0;
}

static int xring_pwm_resume(struct device *dev)
{
	unsigned long flags;
	struct xring_pwm_chip *our_chip = dev_get_drvdata(dev);
	u32 val;

	dev_info(dev, "%s ++\n", __func__);

	xring_pwm_crg_config(dev);

	spin_lock_irqsave(&our_chip->lock, flags);
	if (our_chip->use_ir_mode) {
		dev_info(dev, "%s ir mode resume\n", __func__);

		/* disable pwm */
		val = readl(our_chip->base + PWM_CTRL);
		val &= ~BIT(PWM_CR_ENABLE);
		writel(val, our_chip->base + PWM_CTRL);

		/* select ir mode */
		val = readl(our_chip->base + PWM_CTRL);
		val |= BIT(PWM_CTRL_IRC_MODE_SHIFT);
		writel(val, our_chip->base + PWM_CTRL);

		/* unmask intr */
		writel(0x1, our_chip->base + PWM_INTR_INT_MASK);

		/* enable pwm */
		val = readl(our_chip->base + PWM_CTRL);
		val |= BIT(PWM_CR_ENABLE);
		writel(val, our_chip->base + PWM_CTRL);
	} else {
		writel(reg_data->pwm_cr, our_chip->base + PWM_CTRL);
		writel(reg_data->pwm_period, our_chip->base + PWM_PERIOD);
		writel(reg_data->step_period, our_chip->base + PWM_STEP);
		writel(reg_data->pulse_width_value, our_chip->base + PWM_PULSE_WIDTH);
	}
	spin_unlock_irqrestore(&our_chip->lock, flags);
	dev_info(dev, "%s --\n", __func__);
	return 0;
}
#endif
static SIMPLE_DEV_PM_OPS(xring_pwm_pm_ops, xring_pwm_suspend, xring_pwm_resume);

static const struct of_device_id xring_pwm_matches[] = {
	{ .compatible = "xring,pwm",},
	{},
};
MODULE_DEVICE_TABLE(of, xring_pwm_matches);

static struct platform_driver xring_pwm_driver = {
	.driver		= {
		.name	= "xring-pwm",
		.pm	= &xring_pwm_pm_ops,
		.of_match_table = of_match_ptr(xring_pwm_matches),
	},
	.probe		= xring_pwm_probe,
	.remove		= xring_pwm_remove,
};
module_platform_driver(xring_pwm_driver);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("PWM driver");
MODULE_ALIAS("platform:xring-pwm");
