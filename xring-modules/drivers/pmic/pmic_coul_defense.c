// SPDX-License-Identifier: GPL-2.0-only
/*
 * BCL PMIC COUL defense
 *
 * Copyright (C) 2026-2027 XiaoMi, Inc.
 *
 */
#define pr_fmt(fmt)     "COUL_DEFENSE: " fmt
#define dev_fmt(fmt)    pr_fmt(fmt)

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/of_platform.h>
#include <linux/regmap.h>
#include <linux/interrupt.h>
#include <linux/ktime.h>
#include <linux/hrtimer.h>
#include <linux/spinlock.h>
#include <linux/debugfs.h>
#include <linux/version.h>
#include <soc/xring/xr_timestamp.h>
#include <soc/xring/xr_pmic_coul.h>

#define COUL0_ID 0
#define COUL1_ID 1
#define S_OC_DURATION_MS_MIN   500
#define COUL_SAMPLE_PERIOD_MS  16
#define CONTINUOUS_OC_TH       (2 * COUL_SAMPLE_PERIOD_MS)

/* coul reg definition */
#define PMIC_COUL0_REG_VBD_MASK  0x10d4
#define PMIC_COUL0_REG_VBD_EVENT 0x10d5
#define PMIC_COUL0_REG_OC_TH     0x10b8

#define PMIC_COUL1_REG_VBD_MASK  0x12d3
#define PMIC_COUL1_REG_VBD_EVENT 0x12d4
#define PMIC_COUL1_REG_OC_TH     0x12b8

#define PMIC_COUL_OC_TH_REG_LEN  3

struct coul_irq_trace_info {
	u64  t_cur;       /* unit: us */
	bool is_t_start;
	bool is_continous_irq;
	int  continous_irq_cnt;
};
#define COUL_IRQ_TRACE_NUM 256

struct pmic_coul_oc_info {
	u32 defense_en;
	u32 coul_id;
	u32 current_ma;
	u32 duration_ms;
	u32 t_lf_us;     /* time of low freq */
	int irq_num;
	u32 cnt_max;     /* cnt_max = duration_ms / COUL_SAMPLE_PERIOD_MS */
	u32 cnt;         /* continous oc irq cnt */
	u64 t_cur;       /* unit: us */
	u64 t_last;      /* unit: us */
	u64 t_start;     /* unit: us, the time received the oc irq when cnt is 0 */

	struct coul_irq_trace_info irq_trace_info[COUL_IRQ_TRACE_NUM];
	int    irq_trace_idx;

	struct hrtimer lf_timer;
};

enum coul_oc_type {
	COUL_S_OC = 0,
	COUL_MS_OC = 1,
};

struct coul_oc_trace_info {
	enum coul_oc_type oc_type;
	u64 t_start;
	u64 t_vbd_triggered;  /* t_vbd_triggered - t_start is the actual oc duration */
	u32 t_real_lf_us;    /* the actual low freq duration */
};

#define COUL_OC_TRACE_NUM 64

struct pmic_coul_defense_info {
	struct device *dev;
	struct regmap *pmic_reg;
	struct dentry *debugfs_root;
	spinlock_t     param_lock;
	struct pmic_coul_oc_info s_oc;
	struct pmic_coul_oc_info ms_oc;
	bool   s_oc_aborted_by_ms_oc;

	struct coul_oc_trace_info trace_buffer[COUL_OC_TRACE_NUM];
	int    trace_buffer_idx;
};

static int set_coul_vbd_enable(struct pmic_coul_defense_info *defense_info,
		int coul_id, bool en);

static int coul_defense_of_parse_dts(struct platform_device *pdev,
		struct pmic_coul_defense_info *defense_info)
{
	struct device_node *np = pdev->dev.of_node;
	int coul0_oc_irq = 0;
	int coul1_oc_irq = 0;
	int ret;

	/* get s_oc param */
	ret = of_property_read_u32(np, "s_oc_coul_id",
			&defense_info->s_oc.coul_id);
	if (ret < 0) {
		dev_err(&pdev->dev, "Fail to get s_oc_coul_id, ret=%d\n", ret);
		return ret;
	}

	ret = of_property_read_u32(np, "s_oc_defense_en",
			&defense_info->s_oc.defense_en);
	if (ret < 0) {
		dev_err(&pdev->dev, "Fail to get s_oc_defense_en, ret=%d\n", ret);
		return ret;
	}

	ret = of_property_read_u32(np, "s_oc_current_ma",
			&defense_info->s_oc.current_ma);
	if (ret < 0) {
		dev_err(&pdev->dev, "Fail to get s_oc_current_ma, ret=%d\n", ret);
		return ret;
	}

	ret = of_property_read_u32(np, "s_oc_duration",
			&defense_info->s_oc.duration_ms);
	if (ret < 0) {
		dev_err(&pdev->dev, "Fail to get s_oc_duration, ret=%d\n", ret);
		return ret;
	}

	ret = of_property_read_u32(np, "s_oc_t_lf_us",
			&defense_info->s_oc.t_lf_us);
	if (ret < 0) {
		dev_err(&pdev->dev, "Fail to get s_oc_t_lf_us, ret=%d\n", ret);
		return ret;
	}

	/* get ms_oc param */
	ret = of_property_read_u32(np, "ms_oc_coul_id",
			&defense_info->ms_oc.coul_id);
	if (ret < 0) {
		dev_err(&pdev->dev, "Fail to get ms_oc_coul_id, ret=%d\n", ret);
		return ret;
	}

	ret = of_property_read_u32(np, "ms_oc_defense_en",
			&defense_info->ms_oc.defense_en);
	if (ret < 0) {
		dev_err(&pdev->dev, "Fail to get ms_oc_defense_en, ret=%d\n", ret);
		return ret;
	}

	ret = of_property_read_u32(np, "ms_oc_current_ma",
			&defense_info->ms_oc.current_ma);
	if (ret < 0) {
		dev_err(&pdev->dev, "Fail to get ms_oc_current_ma, ret=%d\n", ret);
		return ret;
	}

	ret = of_property_read_u32(np, "ms_oc_duration",
			&defense_info->ms_oc.duration_ms);
	if (ret < 0) {
		dev_err(&pdev->dev, "Fail to get ms_oc_duration, ret=%d\n", ret);
		return ret;
	}

	ret = of_property_read_u32(np, "ms_oc_t_lf_us",
			&defense_info->ms_oc.t_lf_us);
	if (ret < 0) {
		dev_err(&pdev->dev, "Fail to get ms_oc_t_lf_us, ret=%d\n", ret);
		return ret;
	}

	/* get irq */
	coul0_oc_irq = platform_get_irq_byname(pdev, "coul0_oc");
	if (coul0_oc_irq < 0) {
		dev_err(&pdev->dev, "get coul0_oc irq failed(%d)\n", ret);
		return ret;
	}
	coul1_oc_irq = platform_get_irq_byname(pdev, "coul1_oc");
	if (coul1_oc_irq < 0) {
		dev_err(&pdev->dev, "get coul1_oc irq failed(%d)\n", ret);
		return ret;
	}

	if (defense_info->s_oc.coul_id == COUL0_ID)
		defense_info->s_oc.irq_num = coul0_oc_irq;
	else if (defense_info->s_oc.coul_id == COUL1_ID)
		defense_info->s_oc.irq_num = coul1_oc_irq;
	else {
		dev_err(&pdev->dev, "invalid s_oc_coul_id %u\n",
				defense_info->s_oc.coul_id);
		return -EINVAL;
	}

	if (defense_info->ms_oc.coul_id == COUL0_ID)
		defense_info->ms_oc.irq_num = coul0_oc_irq;
	else if (defense_info->ms_oc.coul_id == COUL1_ID)
		defense_info->ms_oc.irq_num = coul1_oc_irq;
	else {
		dev_err(&pdev->dev, "invalid ms_oc_coul_id %u\n",
				defense_info->ms_oc.coul_id);
		return -EINVAL;
	}

	/* param check */
	if (defense_info->s_oc.defense_en != 0 &&
			defense_info->s_oc.defense_en != 1) {
		dev_err(&pdev->dev, "invalid s_oc_defense_en %u\n",
				defense_info->s_oc.defense_en);
		return -EINVAL;
	}
	if (defense_info->ms_oc.defense_en != 0 &&
			defense_info->ms_oc.defense_en != 1) {
		dev_err(&pdev->dev, "invalid ms_oc_defense_en %u\n",
				defense_info->ms_oc.defense_en);
		return -EINVAL;
	}

	if (defense_info->s_oc.duration_ms < S_OC_DURATION_MS_MIN) {
		dev_err(&pdev->dev, "invalid s_oc_duration %u < %u\n",
				defense_info->s_oc.duration_ms, S_OC_DURATION_MS_MIN);
		return -EINVAL;
	}

	if (defense_info->s_oc.duration_ms < defense_info->ms_oc.duration_ms) {
		dev_err(&pdev->dev, "invalid s_oc_duration %u < ms_oc_duration %u\n",
				defense_info->s_oc.duration_ms,
				defense_info->ms_oc.duration_ms);
		return -EINVAL;
	}

	/* calculate cnt_max */
	defense_info->s_oc.cnt_max = defense_info->s_oc.duration_ms / COUL_SAMPLE_PERIOD_MS;

	if (defense_info->ms_oc.duration_ms < COUL_SAMPLE_PERIOD_MS)
		defense_info->ms_oc.cnt_max = 1;
	else
		defense_info->ms_oc.cnt_max = defense_info->ms_oc.duration_ms / COUL_SAMPLE_PERIOD_MS;

	return 0;
}

static int set_coul_vbd_enable(struct pmic_coul_defense_info *defense_info,
		int coul_id, bool en)
{
	u16 vbd_mask_reg_addr = 0;
	u16 vbd_event_reg_addr = 0;
	u8 reg_val = 0;
	int ret;

	switch (coul_id) {
	case COUL0_ID:
		vbd_mask_reg_addr = PMIC_COUL0_REG_VBD_MASK;
		vbd_event_reg_addr = PMIC_COUL0_REG_VBD_EVENT;
		break;
	case COUL1_ID:
		vbd_mask_reg_addr = PMIC_COUL1_REG_VBD_MASK;
		vbd_event_reg_addr = PMIC_COUL1_REG_VBD_EVENT;
		break;
	default:
		dev_err(defense_info->dev, "invalid coul_id %d\n", coul_id);
		return -EINVAL;
	}

	if (en)
		reg_val = 0;  /* unmask coul vbd */
	else
		reg_val = 1;  /* mask coul vbd */

	ret = regmap_write(defense_info->pmic_reg, vbd_mask_reg_addr, reg_val);
	if (ret) {
		dev_err(defense_info->dev, "coul[%d] %s vbd_en failed(%d)\n",
				coul_id, (en ? "enable" : "disable"), ret);
		return ret;
	}

	if (!en) {
		/* clear event, w1c */
		ret = regmap_write(defense_info->pmic_reg, vbd_event_reg_addr, 0x1);
		if (ret) {
			dev_err(defense_info->dev, "coul[%d] clear vbd event failed(%d)\n",
					coul_id, ret);
			return ret;
		}
	}

	return 0;
}

static void _oc_lf_timer_handler(struct pmic_coul_defense_info *defense_info,
		struct pmic_coul_oc_info *oc_info, enum coul_oc_type type)
{
	ktime_t t_now_us;
	int trace_idx;

	t_now_us = ktime_to_us(xr_timestamp_gettime());

	set_coul_vbd_enable(defense_info, oc_info->coul_id, false);

	trace_idx = defense_info->trace_buffer_idx;
	defense_info->trace_buffer[trace_idx].oc_type = type;
	defense_info->trace_buffer[trace_idx].t_start = oc_info->t_start;
	defense_info->trace_buffer[trace_idx].t_vbd_triggered = oc_info->t_cur;
	defense_info->trace_buffer[trace_idx].t_real_lf_us = t_now_us - oc_info->t_cur;
	defense_info->trace_buffer_idx = (trace_idx + 1) % COUL_OC_TRACE_NUM;

	if (type == COUL_S_OC)
		pr_debug("s_oc_triggered\n");
	else
		pr_debug("ms_oc_triggered\n");

	if (defense_info->s_oc_aborted_by_ms_oc) {
		defense_info->s_oc_aborted_by_ms_oc = false;
		pr_debug("s_oc aborted by ms_oc\n");
	}
}

static enum hrtimer_restart s_oc_lf_timer_handler(struct hrtimer *timer)
{
	struct pmic_coul_defense_info *defense_info;
	struct pmic_coul_oc_info *oc_info;

	oc_info = container_of(timer, struct pmic_coul_oc_info, lf_timer);
	defense_info = container_of(oc_info, struct pmic_coul_defense_info, s_oc);

	_oc_lf_timer_handler(defense_info, oc_info, COUL_S_OC);

	return HRTIMER_NORESTART;
}

static enum hrtimer_restart ms_oc_lf_timer_handler(struct hrtimer *timer)
{
	struct pmic_coul_defense_info *defense_info;
	struct pmic_coul_oc_info *oc_info;

	oc_info = container_of(timer, struct pmic_coul_oc_info, lf_timer);
	defense_info = container_of(oc_info, struct pmic_coul_defense_info, ms_oc);

	_oc_lf_timer_handler(defense_info, oc_info, COUL_MS_OC);

	return HRTIMER_NORESTART;
}

static void coul_defense_irq_trace(struct pmic_coul_oc_info *oc_info,
		bool is_continous_irq)
{
	int trace_idx;

	trace_idx = oc_info->irq_trace_idx;
	oc_info->irq_trace_info[trace_idx].t_cur = oc_info->t_cur;
	oc_info->irq_trace_info[trace_idx].is_t_start = (oc_info->t_cur == oc_info->t_start);
	oc_info->irq_trace_info[trace_idx].is_continous_irq = is_continous_irq;
	oc_info->irq_trace_info[trace_idx].continous_irq_cnt = oc_info->cnt;
	oc_info->irq_trace_idx = (trace_idx + 1) % COUL_IRQ_TRACE_NUM;
}

static irqreturn_t coul_defense_irq_handle(int irq, void *data)
{
	struct pmic_coul_defense_info *defense_info;
	struct device *dev;
	struct pmic_coul_oc_info *oc_info;
	bool is_ms_oc_irq = false;
	s64 t_delta_ms = 0;
	ktime_t t_lf_ktime;
	unsigned long flags;

	defense_info = (struct pmic_coul_defense_info *)data;
	dev = defense_info->dev;

	if (irq == defense_info->s_oc.irq_num)
		oc_info = &defense_info->s_oc;
	else {
		oc_info = &defense_info->ms_oc;
		is_ms_oc_irq = true;
	}

	spin_lock_irqsave(&defense_info->param_lock, flags);
	if (!oc_info->defense_en)
		goto irq_handled;

	/* get the current time */
	oc_info->t_cur = ktime_to_us(xr_timestamp_gettime());

	if (oc_info->cnt) {
		t_delta_ms = (oc_info->t_cur - oc_info->t_last) / USEC_PER_MSEC;
		if (t_delta_ms >= 2 * CONTINUOUS_OC_TH) {
			/* non continuous irq, clear the cnt */
			oc_info->cnt = 0;
			oc_info->t_last = 0;
			coul_defense_irq_trace(oc_info, false);
			goto irq_handled;
		}
	} else {
		/* record the first time when received oc irq */
		oc_info->t_start = oc_info->t_cur;
	}
	oc_info->cnt++;
	coul_defense_irq_trace(oc_info, true);

	/* check the over current duration */
	if (oc_info->cnt >= oc_info->cnt_max) {
		/* enable the vbd, trigger the vdcs low freq */
		set_coul_vbd_enable(defense_info, oc_info->coul_id, true);
		if (is_ms_oc_irq && defense_info->s_oc.cnt) {
			/* ms_oc interrupt the s_oc process flow */
			defense_info->s_oc.cnt = 0;
			defense_info->s_oc.t_last = 0;
			defense_info->s_oc_aborted_by_ms_oc = true;
		}

		/* delay t_lf_us and disable coul_vbd */
		t_lf_ktime = ktime_add_us(0, oc_info->t_lf_us);
		hrtimer_start(&oc_info->lf_timer, t_lf_ktime, HRTIMER_MODE_REL);

		/* clear cnt and t_last */
		oc_info->cnt = 0;
		oc_info->t_last = 0;
	} else {
		oc_info->t_last = oc_info->t_cur;
	}

irq_handled:
	spin_unlock_irqrestore(&defense_info->param_lock, flags);
	return IRQ_HANDLED;
}

static int coul_defense_init(struct pmic_coul_defense_info *defense_info)
{
	struct device *dev = defense_info->dev;
	int ret;

	spin_lock_init(&defense_info->param_lock);

#if (LINUX_VERSION_CODE < KERNEL_VERSION(6, 18, 0))
	hrtimer_init(&defense_info->s_oc.lf_timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
	defense_info->s_oc.lf_timer.function = s_oc_lf_timer_handler;
	hrtimer_init(&defense_info->ms_oc.lf_timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
	defense_info->ms_oc.lf_timer.function = ms_oc_lf_timer_handler;
#else
	hrtimer_setup(&defense_info->s_oc.lf_timer, s_oc_lf_timer_handler, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
	hrtimer_setup(&defense_info->ms_oc.lf_timer, ms_oc_lf_timer_handler, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
#endif

	ret = coul_drv_set_oc_th(defense_info->s_oc.coul_id, defense_info->s_oc.current_ma);
	if (ret) {
		dev_err(dev, "Fail to set coul%d s_oc th %d mA\n",
				defense_info->s_oc.coul_id,
				defense_info->s_oc.current_ma);
		return ret;
	}
	ret = coul_drv_set_oc_th(defense_info->ms_oc.coul_id, defense_info->ms_oc.current_ma);
	if (ret) {
		dev_err(dev, "Fail to set coul%d ms_oc th %d mA\n",
				defense_info->ms_oc.coul_id,
				defense_info->ms_oc.current_ma);
		return ret;
	}

	/* register irq */
	ret = devm_request_threaded_irq(dev, defense_info->s_oc.irq_num,
			coul_defense_irq_handle, NULL,
			IRQF_ONESHOT, "coul_s_oc", defense_info);
	if (ret < 0) {
		dev_err(dev, "Fail to request coul_s_oc irq %d\n",
				defense_info->s_oc.irq_num);
		return ret;
	}

	ret = devm_request_threaded_irq(dev, defense_info->ms_oc.irq_num,
			coul_defense_irq_handle, NULL,
			IRQF_ONESHOT, "coul_ms_oc", defense_info);
	if (ret < 0) {
		dev_err(dev, "Fail to request coul_ms_oc irq %d\n",
				defense_info->ms_oc.irq_num);
		return ret;
	}

	return 0;
}

static void coul_defense_deinit(struct pmic_coul_defense_info *defense_info)
{
}

static const struct of_device_id pmic_coul_defense_match_table[] = {
	{ .compatible = "xring,pmic_coul_defense", },
	{}
};
MODULE_DEVICE_TABLE(of, pmic_coul_defense_match_table);

static int pmic_coul_defense_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct pmic_coul_defense_info *defense_info;
	struct regmap *regmap;
	int ret;

	defense_info = devm_kzalloc(dev, sizeof(*defense_info), GFP_KERNEL);
	if (!defense_info)
		return -ENOMEM;

	regmap = dev_get_regmap(dev->parent, NULL);
	if (!regmap) {
		dev_err(dev, "dev_get_regmap failed\n");
		return -ENODEV;
	}
	defense_info->pmic_reg = regmap;

	defense_info->dev = dev;
	platform_set_drvdata(pdev, defense_info);

	/* parse dts */
	ret = coul_defense_of_parse_dts(pdev, defense_info);
	if (ret)
		return ret;

	ret = coul_defense_init(defense_info);
	if (ret)
		return ret;

	return 0;
}

static void pmic_coul_defense_remove(struct platform_device *pdev)
{
	struct pmic_coul_defense_info *defense_info;

	defense_info = platform_get_drvdata(pdev);

	coul_defense_deinit(defense_info);
}

static struct platform_driver pmic_coul_defense_driver = {
	.driver = {
		.name = "coul_defense",
		.of_match_table = pmic_coul_defense_match_table,
	},
	.probe = pmic_coul_defense_probe,
	.remove = pmic_coul_defense_remove,
};

module_platform_driver(pmic_coul_defense_driver);

MODULE_DESCRIPTION("X-Ring PMIC COUL DEFENSE Driver");
MODULE_LICENSE("GPL v2");
