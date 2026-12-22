// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#define pr_fmt(fmt)            "[shub_reset]:" fmt

#include <linux/atomic.h>
#include <linux/delay.h>
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/module.h>
#include <linux/notifier.h>
#include <linux/of.h>
#include <linux/of_irq.h>
#include <linux/platform_device.h>
#include <linux/pm_wakeup.h>
#include <linux/spinlock.h>
#include <linux/workqueue.h>
#include <soc/xring/ipc/xr_ipc_prot.h>
#include <soc/xring/sensorhub/shub_boot_prepare.h>
#include <soc/xring/sensorhub/shub_notifier.h>
#include <soc/xring/sensorhub/ipc/shub_ipc_drv.h>
#include <soc/xring/sensorhub/firq.h>
#include <dt-bindings/xring/platform-specific/mntn/mdr_public_if.h>
#include <dt-bindings/xring/platform-specific/ipc_cmds_sh_ap.h>
#include <dt-bindings/xring/platform-specific/ipc_tags_sh_ap.h>
#include <dt-bindings/xring/platform-specific/ipc_cmds_lpctrl_ap.h>
#include <dt-bindings/xring/platform-specific/ipc_tags_lpctrl_ap.h>
#include <dt-bindings/xring/platform-specific/sensorhub_dfx.h>
#include <dt-bindings/xring/platform-specific/sensorhub_dts.h>
#include "shub_dfx_priv.h"

#define READ_FLAG_TIMES             (40)
#define SH_OUT_INTR_NODE_NAME       ("xring,sh_out_intr")
#define SH_WDT_INTR_NAME            ("sh_wdt")
#define SH_DFX_WORKQUEUE_NAME       ("shub_dfx_wq")
#define SH_LOCKUP_INTR_NAME         ("sh_lockup")
#define SH_SYSRESETREQ_INTR_NAME    ("sh_sysresetreq")
#define SH_DFX_IRQ_WS_NAME          ("sh_dfx_irq_ws")
#define WAIT_SLEEP_MIN              (10000)
#define WAIT_SLEEP_MAX              (15000)
#define IPC_RETRY_SLEEP_MIN         (1000)
#define IPC_RETRY_SLEEP_MAX         (1500)
#define RESEND_TIMES                (10)
#define SH_CFG_SW_NMI_TRIGGER       (0x1)

#define SH_WDT_REST_VAL             (0x76)
#define NMI_FLAG_OFFSET             (0x4)
#define NSINTR_MASK_OFFSET          (0x10)
#define MASK_ALL_NSINTR             (0x70007)

enum {
	SH_HARDFAULT_NUM = 3,
	SH_MEMFAULT_NUM = 4,
	SH_BUSFAULT_NUM = 5,
	SH_USGFAULT_NUM = 6,
	SH_AITP_NOC_NUM = 241
};

enum {
	SH_STATE_DEFAULT = 0,
	SH_STATE_RESET_BEGIN = 1,
	SH_STATE_RESET_END = 2
};

static int sh_dfx_sh_ipc_cb(struct ipc_pkt *pkt, uint16_t tag, uint8_t cmd, void *arg);
struct sh_dfx_work_struct {
	struct work_struct dfx_work;
	unsigned long action;
};

static void __iomem *g_sh_nmi_base_addr;
static void __iomem *g_sh_wdt_config_addr;
static void __iomem *g_sh_dfx_addr;
static atomic_t g_sh_modid = ATOMIC_INIT(MODID_SHUB_EXCEPTION_START);
static atomic_t g_sh_reset_state = ATOMIC_INIT(SH_STATE_DEFAULT);
static atomic_t g_sh_fast_notify_exec_flag = ATOMIC_INIT(0);
static int g_sh_irq_refcount;
static int g_sh_wdt_irq_num = -1;
static int g_sh_lockup_irq_num = -1;
static int g_sh_sysresetreq_irq_num = -1;
static spinlock_t g_sh_irq_lock;
static struct wakeup_source *g_sh_irq_ws;
static struct device_node *g_sh_irq_node;
static struct workqueue_struct *g_sh_dfx_wq;
static struct ipc_notifier_info g_sh_dfx_msg = {
	.callback = sh_dfx_sh_ipc_cb,
	.arg = NULL,
};

static void enable_sh_out_intr_mask(void)
{
	writel(MASK_ALL_NSINTR, g_sh_nmi_base_addr + NSINTR_MASK_OFFSET);
}

static bool disable_sh_exception_intr(void)
{
	unsigned long flags;
	int count;

	spin_lock_irqsave(&g_sh_irq_lock, flags);
	count = g_sh_irq_refcount;
	if (count == 0) {
		disable_irq_nosync(g_sh_wdt_irq_num);
		disable_irq_nosync(g_sh_lockup_irq_num);
		disable_irq_nosync(g_sh_sysresetreq_irq_num);
		g_sh_irq_refcount++;
	}
	spin_unlock_irqrestore(&g_sh_irq_lock, flags);
	if (count != 0)
		pr_warn("sh disable irq get unexpected count:%d!\n", count);
	return count == 0;
}

static void enable_sh_exception_intr(void)
{
	unsigned long flags;
	int count;

	spin_lock_irqsave(&g_sh_irq_lock, flags);
	count = g_sh_irq_refcount;
	if (count == 1) {
		enable_irq(g_sh_wdt_irq_num);
		enable_irq(g_sh_lockup_irq_num);
		enable_irq(g_sh_sysresetreq_irq_num);
		g_sh_irq_refcount--;
	}
	spin_unlock_irqrestore(&g_sh_irq_lock, flags);
	pr_info("sh enable irq count:%d!\n", count);
}

static void send_nmi_to_sh(void)
{
	writel(SH_CFG_SW_NMI_TRIGGER, g_sh_nmi_base_addr);
}

static uint32_t read_actrl_dfx(const char *propname)
{
	void __iomem *addr_remap;
	uint32_t value;
	uint32_t addr = get_shub_regs_addr(propname);

	if (addr == 0)
		return 0;

	addr_remap = ioremap(addr, SH_REG_DEFAULT_BYTES);
	if (IS_ERR(addr_remap)) {
		pr_err("sh actrl name=%s ioremap fail!\n", propname);
		return 0;
	}
	value = readl(addr_remap);
	iounmap(addr_remap);
	return value;
}

static uint32_t read_nmi_flag_reg(void)
{
	uint32_t res = 0;

	if (shub_get_chip_index() == SHUB_CHIP_INDEX_O1)
		res = readl(g_sh_nmi_base_addr + NMI_FLAG_OFFSET);
	else if (shub_get_chip_index() == SHUB_CHIP_INDEX_O3)
		res = readl(g_sh_dfx_addr);

	return res;
}

static void sh_wdt_restart(void)
{
	writel(SH_WDT_REST_VAL, g_sh_wdt_config_addr);
}

static void sh_recovery_action_worker(struct work_struct *work)
{
	int ret = 0;
	unsigned long action;
	struct sh_dfx_work_struct *data;

	data = container_of(work, struct sh_dfx_work_struct, dfx_work);
	action = data->action;

	if (action == ACTION_SH_RECOVERY_OS_READY)
		atomic_set_release(&g_sh_reset_state, SH_STATE_RESET_END);

	ret = sh_recovery_notifier_call_chain(action);
	pr_info("call recovery chain ret = %d, action=%#lx\n", ret, action);
	kfree(data);

	if (action == ACTION_SH_RECOVERY_OS_READY) {
		for (int i = 0; i < RESEND_TIMES; i++) {
			ret = sh_ipc_send_msg_sync(SH_DFX_AP_SH_VC_ID, TAG_SH_PM_AP_POWER, CMD_SH_PM_AP_FIRST_POWER_ON, NULL, 0);
			if (ret == -EAGAIN || ret == -EBUSY) {
				usleep_range(IPC_RETRY_SLEEP_MIN, IPC_RETRY_SLEEP_MAX);
				continue;
			} else {
				if (ret < 0)
					pr_err("recovery pm ipc failed, ret=%d\n", ret);
				break;
			}
		}
	}
}

int recovery_msg_handler(unsigned long action)
{
	bool ret;
	struct sh_dfx_work_struct *data;

	pr_warn("recovery handler action=%#lx\n", action);
	if (g_sh_dfx_wq == NULL)
		return -EINVAL;

	data = kzalloc(sizeof(struct sh_dfx_work_struct), GFP_ATOMIC);
	if (data == NULL)
		return -ENOMEM;

	data->action = action;
	INIT_WORK(&data->dfx_work, sh_recovery_action_worker);
	ret = queue_work(g_sh_dfx_wq, &data->dfx_work);
	pr_warn("recovery handler exit ret=%d\n", ret);
	return 0;
}
EXPORT_SYMBOL(recovery_msg_handler);

static int sh_dfx_sh_ipc_cb(struct ipc_pkt *pkt, uint16_t tag, uint8_t cmd, void *arg)
{
	int ret = 0;

	pr_debug("get sh ipc tag = %#x, cmd = %#x!\n", tag, cmd);

	if (tag != TAG_SH_DFX) {
		pr_warn("tag=%u not dfx tag\n", tag);
		return -1;
	}

	pr_debug("call work queue\n");
	switch (cmd) {
	case CMD_SH_DFX_ALARM:
		sh_dmd_report(pkt);
		break;
	default:
		pr_warn("unknown dfx cmd:%u\n", cmd);
	}

	return ret;
}

static void sh_reset_notifier_action(void)
{
	int ret = 0;

	ret = sh_reset_notifier_call_chain(ACTION_SH_RESET);
	pr_info("call reset chain ret = %d!\n", ret);
}

static void send_ipc_to_lp(int cmd_type)
{
	int ret = 0;

	pr_info("send ipc to lpcore and cmd_type = %d!\n", cmd_type);
	for (int i = 0; i < RESEND_TIMES; i++) {
		ret = ap_ipc_send_sync(SH_DFX_AP_LP_VC_ID, TAG_LP_SH_RST, cmd_type, NULL, 0);
		if ((ret == -EAGAIN) || (ret == -EBUSY)) {
			usleep_range(IPC_RETRY_SLEEP_MIN, IPC_RETRY_SLEEP_MAX);
			continue;
		} else {
			pr_info("send ipc ret = %d!\n", ret);
			break;
		}
	}
}

static int query_nmi_done(uint32_t value, uint16_t try_times)
{
	int ret = -1;
	uint32_t value_flag_done;

	do {
		value_flag_done = read_nmi_flag_reg() & SH_FLAG_LOGS_MASK;
		if (value_flag_done == value) {
			ret = 0;
			pr_info("try time: %d\n", try_times);
			break;
		}
		usleep_range(WAIT_SLEEP_MIN, WAIT_SLEEP_MAX);
	} while ((try_times > 0) && (try_times--));

	return ret;
}

void sh_notify_to_reset(void)
{
	int ret = -1;
	int state = atomic_read_acquire(&g_sh_reset_state);

	pr_info("call shub reset, state:%d.\n", state);
	if (state == SH_STATE_RESET_BEGIN) {
		pr_warn("call reset, but shub reset is running, ignore!\n");
		return;
	}

	__pm_stay_awake(g_sh_irq_ws);
	if (shub_get_chip_index() == SHUB_CHIP_INDEX_O1) {
		enable_sh_out_intr_mask();
		sh_wdt_restart();
	}
	sh_reset_notifier_action();

	atomic_set_release(&g_sh_reset_state, SH_STATE_RESET_BEGIN);
	send_ipc_to_lp(CMD_LP_SH_RST);
	if (shub_get_chip_index() == SHUB_CHIP_INDEX_O3) {
		ret = query_nmi_done(SH_RST_DONE_LP, READ_FLAG_TIMES);
		enable_sh_exception_intr();
		pr_info("lp rst shub loop ret = %d!\n", ret);
	}
	__pm_relax(g_sh_irq_ws);
}

static irqreturn_t sh_reset_thread(int irq, void *data)
{
	int modid = atomic_read_acquire(&g_sh_modid);

	pr_info("thread go, irq num = %d, modid = %#x\n", irq, modid);
	sh_mdr_error_notify(modid);
	return IRQ_HANDLED;
}

void sh_trigger_loop_dump(char *path)
{
	int ret = -1, state;
	uint32_t var_dfx, var_flag, var_status = 0;

	var_dfx = read_actrl_dfx(SH_REGS_NAME_DFX_DOT);
	var_flag = readl(g_sh_dfx_addr);
	if (shub_get_chip_index() == SHUB_CHIP_INDEX_O1)
		var_status = read_actrl_dfx(SH_REGS_NAME_SH_STATUS);
	pr_info("call shub dump, dfx:%#x, flag:%#x, status:%#x.\n", var_dfx, var_flag, var_status);

	state = atomic_read_acquire(&g_sh_reset_state);
	if (state == SH_STATE_RESET_BEGIN) {
		pr_warn("call dump, but shub reset is running, ignore!\n");
		return;
	}

	__pm_stay_awake(g_sh_irq_ws);
	if (shub_get_chip_index() == SHUB_CHIP_INDEX_O1) {
		enable_sh_out_intr_mask();
		sh_wdt_restart();
	}
	send_nmi_to_sh();

	pr_info("nmi flag reg=%#x after ap send nmi.\n", read_nmi_flag_reg());
	ret = query_nmi_done(SH_LOGS_DONE_SH, READ_FLAG_TIMES);
	pr_info("nmi flag reg=%#x after sh save logs.\n", read_nmi_flag_reg());

	if (ret != 0) {
		pr_warn("send ipc to lpcore to save log!\n");
		send_ipc_to_lp(CMD_LP_SH_LOG);
		ret = query_nmi_done(SH_LOGS_DONE_LP, READ_FLAG_TIMES);
		pr_info("nmi flag reg=%#x after lp save logs.\n", read_nmi_flag_reg());
	}
	sh_notify_hal_savelogs(SH_SAVE_TYPE_ALL, path);
	usleep_range(WAIT_SLEEP_MIN, WAIT_SLEEP_MAX);
	pr_info("loop ret = %d!\n", ret);
	__pm_relax(g_sh_irq_ws);
}

static int sh_get_fault_errcode(uint32_t irq_num)
{
	int ret = MODID_SHUB_HARDFAULT;

	if (shub_get_chip_index() == SHUB_CHIP_INDEX_O1)
		ret = MODID_SHUB_WDT;

	switch (irq_num) {
	case SH_HARDFAULT_NUM:
		ret = MODID_SHUB_HARDFAULT;
		break;
	case SH_MEMFAULT_NUM:
		ret = MODID_SHUB_MEMFAULT;
		break;
	case SH_BUSFAULT_NUM:
		ret = MODID_SHUB_BUSFAULT;
		break;
	case SH_USGFAULT_NUM:
		ret = MODID_SHUB_USGFAULT;
		break;
	case SH_AITP_NOC_NUM:
		ret = WRAP_MODID_SHUB_AITP_ERR;
		break;
	default:
		pr_warn("no related errcode for sh irq=%u, use default errcode!\n", irq_num);
	}

	return ret;
}

static irqreturn_t sh_wdt_handler(int irq, void *data)
{
	uint32_t value_irq;
	int state;
	bool is_need_disable_irq;

	pr_debug("sh_wdt_irq trigger, irq num = %d !\n", irq);
	if (shub_get_chip_index() == SHUB_CHIP_INDEX_O1) {
		enable_sh_out_intr_mask();
		sh_wdt_restart();
	} else if (shub_get_chip_index() == SHUB_CHIP_INDEX_O3) {
		is_need_disable_irq = disable_sh_exception_intr();
		if (!is_need_disable_irq)
			return IRQ_HANDLED;
		sh_reset_fast_notifier_call_chain(ACTION_SH_FAULT_FAST_NOTIFY);
	}

	state = atomic_read_acquire(&g_sh_reset_state);
	if (state == SH_STATE_RESET_BEGIN)
		atomic_set_release(&g_sh_reset_state, SH_STATE_RESET_END);

	if (shub_get_chip_index() == SHUB_CHIP_INDEX_O1) {
		value_irq = read_nmi_flag_reg() & SH_FLAG_IRQ_NUM_MASK;
		atomic_set_release(&g_sh_modid, sh_get_fault_errcode(value_irq));
	} else if (shub_get_chip_index() == SHUB_CHIP_INDEX_O3) {
		atomic_set_release(&g_sh_modid, (int)(MODID_SHUB_WDT));
	}

	return IRQ_WAKE_THREAD;
}

static irqreturn_t sh_lockup_handler(int irq, void *data)
{
	uint32_t var;
	int state;
	bool is_need_disable_irq;

	pr_debug("sh_lockup_irq trigger, irq num = %d !\n", irq);
	if (shub_get_chip_index() == SHUB_CHIP_INDEX_O1) {
		var = readl(g_sh_dfx_addr);
		if (var == FLAG_SH_RESET_POWER_DOWN) {
			pr_warn("sh power down, ig rst\n");
			return IRQ_HANDLED;
		}
		enable_sh_out_intr_mask();
		sh_wdt_restart();
	} else if (shub_get_chip_index() == SHUB_CHIP_INDEX_O3) {
		is_need_disable_irq = disable_sh_exception_intr();
		if (!is_need_disable_irq)
			return IRQ_HANDLED;
		sh_reset_fast_notifier_call_chain(ACTION_SH_FAULT_FAST_NOTIFY);
	}

	state = atomic_read_acquire(&g_sh_reset_state);
	if (state == SH_STATE_RESET_BEGIN)
		atomic_set_release(&g_sh_reset_state, SH_STATE_RESET_END);

	atomic_set_release(&g_sh_modid, (int)(MODID_SHUB_LOCKUP));
	return IRQ_WAKE_THREAD;
}

static irqreturn_t sh_fault_sysresetreq_handler(int irq, void *data)
{
	uint32_t value_irq;
	int state;
	bool is_need_disable_irq;

	pr_debug("sh sysresetreq irq trigger, irq num = %d!\n", irq);
	is_need_disable_irq = disable_sh_exception_intr();
	if (!is_need_disable_irq)
		return IRQ_HANDLED;

	if (!atomic_read(&g_sh_fast_notify_exec_flag))
		sh_reset_fast_notifier_call_chain(ACTION_SH_FAULT_FAST_NOTIFY);
	else
		atomic_set(&g_sh_fast_notify_exec_flag, 0);
	state = atomic_read_acquire(&g_sh_reset_state);
	if (state == SH_STATE_RESET_BEGIN)
		atomic_set_release(&g_sh_reset_state, SH_STATE_RESET_END);

	value_irq = (read_nmi_flag_reg() & SH_FLAG_IRQ_NUM_MASK) >> SH_FLAG_IRQ_NUM_SHIFT;
	atomic_set_release(&g_sh_modid, sh_get_fault_errcode(value_irq));
	return IRQ_WAKE_THREAD;
}

static int sh_firq_cb(uint32_t buf_addr, uint32_t buf_size)
{
	sh_notify_hal_savelogs(SH_SAVE_TYPE_LOG, NULL);
	return 0;
}

static int sh_fast_firq_cb(uint32_t buf_addr, uint32_t buf_size)
{
	pr_debug("sh fast firq call\n");
	atomic_set(&g_sh_fast_notify_exec_flag, 1);
	sh_reset_fast_notifier_call_chain(ACTION_SH_FAULT_FAST_NOTIFY);
	return 0;
}

static int sh_dfx_wq_init(void)
{
	g_sh_dfx_wq = create_singlethread_workqueue(SH_DFX_WORKQUEUE_NAME);
	if (g_sh_dfx_wq == NULL) {
		pr_err("dfx create wq failed\n");
		return -EAGAIN;
	}
	return 0;
}

static int sh_dfx_ipc_register(void)
{
	int ret;

	ret = sh_register_recv_notifier(SH_DFX_AP_SH_VC_ID, TAG_SH_DFX, &g_sh_dfx_msg);
	if (ret != 0)
		pr_err("sh ipc register ret = %d!\n", ret);

	return ret;
}

static int sh_registers_remap_init(void)
{
	uint32_t addr = 0;
	int ret = 0;

	addr = get_shub_regs_addr(SH_REGS_NAME_SH_NMI);
	if (addr == 0) {
		pr_err("shub get null addr, reg name=%s\n", SH_REGS_NAME_SH_NMI);
		ret = -ENOENT;
		goto _err_nmi_map;
	}
	g_sh_nmi_base_addr = ioremap(addr, SH_CFG_DFX_REGS_SIZE);
	if (IS_ERR(g_sh_nmi_base_addr)) {
		pr_err("shub nmi ioremap fail!\n");
		ret = -EINVAL;
		goto _err_nmi_map;
	}

	if (shub_get_chip_index() == SHUB_CHIP_INDEX_O1) {
		addr = get_shub_regs_addr(SH_REGS_NAME_SH_WD);
		if (addr == 0) {
			pr_err("shub get null addr reg name=%s\n", SH_REGS_NAME_SH_WD);
			ret = -ENOENT;
			goto _err_wdt_map;
		}
		g_sh_wdt_config_addr = ioremap(addr, SH_REG_DEFAULT_BYTES);
		if (IS_ERR(g_sh_wdt_config_addr)) {
			pr_err("shub wdt ioremap fail!\n");
			ret = -EINVAL;
			goto _err_wdt_map;
		}
	}

	addr = get_shub_regs_addr(SH_REGS_NAME_DFX_DUMP);
	if (addr == 0) {
		pr_err("shub get null addr reg name=%s\n", SH_REGS_NAME_DFX_DUMP);
		ret = -ENOENT;
		goto _err_actrl_map;
	}
	g_sh_dfx_addr = ioremap(addr, SH_REG_DEFAULT_BYTES);
	if (IS_ERR(g_sh_dfx_addr)) {
		pr_err("shub  actrl ioremap fail!\n");
		ret = -EINVAL;
		goto _err_actrl_map;
	}
	return 0;

_err_actrl_map:
	if (shub_get_chip_index() == SHUB_CHIP_INDEX_O1)
		iounmap(g_sh_wdt_config_addr);
_err_wdt_map:
	iounmap(g_sh_nmi_base_addr);
_err_nmi_map:
	return ret;
}

static void sh_registers_unmap(void)
{
	iounmap(g_sh_nmi_base_addr);
	if (shub_get_chip_index() == SHUB_CHIP_INDEX_O1)
		iounmap(g_sh_wdt_config_addr);
	iounmap(g_sh_dfx_addr);
}

static void sh_set_irqs_wakeup(int irq_num)
{
	int ret = enable_irq_wake(irq_num);

	if (ret)
		pr_err("enable sh irq=%d wakeup err%d\n", irq_num, ret);
}


static int sh_dfx_irq_init(void)
{
	int ret = 0;
	uint32_t irqflags = IRQF_TRIGGER_HIGH | IRQF_ONESHOT;

	g_sh_irq_node = of_find_compatible_node(NULL, NULL, SH_OUT_INTR_NODE_NAME);
	if (!g_sh_irq_node) {
		pr_err("shub find dfx node fail!\n");
		ret = -EINVAL;
		goto _err_node;
	}

	g_sh_irq_ws = wakeup_source_register(NULL, SH_DFX_IRQ_WS_NAME);
	if (!g_sh_irq_ws) {
		pr_err("fail reg sh irq wakeup source\n");
		ret = -EINVAL;
		goto _err_ws_reg;
	}

	g_sh_wdt_irq_num = of_irq_get(g_sh_irq_node, 1);
	g_sh_lockup_irq_num = of_irq_get(g_sh_irq_node, 0);
	if ((g_sh_wdt_irq_num <= 0) || (g_sh_lockup_irq_num <= 0)) {
		pr_err("shub fail get irq num wdt=%d, lockup=%d!\n", g_sh_wdt_irq_num, g_sh_lockup_irq_num);
		ret = -EINVAL;
		goto _err_irq_get;
	}

	if (shub_get_chip_index() == SHUB_CHIP_INDEX_O3) {
		g_sh_sysresetreq_irq_num = of_irq_get(g_sh_irq_node, 2);
		if (g_sh_sysresetreq_irq_num <= 0) {
			pr_err("shub fail get irq num sysresetreq=%d!\n", g_sh_sysresetreq_irq_num);
			ret = -EINVAL;
			goto _err_irq_get;
		}
	}

	spin_lock_init(&g_sh_irq_lock);
	ret = request_threaded_irq(g_sh_wdt_irq_num, sh_wdt_handler, sh_reset_thread,
		irqflags, SH_WDT_INTR_NAME, NULL);
	if (ret) {
		pr_err("shub request sh_wdt irq fail ret=%d!\n", ret);
		goto _err_irq_get;
	} else
		sh_set_irqs_wakeup(g_sh_wdt_irq_num);

	ret = request_threaded_irq(g_sh_lockup_irq_num, sh_lockup_handler, sh_reset_thread,
		irqflags, SH_LOCKUP_INTR_NAME, NULL);
	if (ret) {
		pr_err("shub request sh_lockup irq fail ret=%d!\n", ret);
		goto _err_irqs_req_step1;
	} else
		sh_set_irqs_wakeup(g_sh_lockup_irq_num);

	if (shub_get_chip_index() == SHUB_CHIP_INDEX_O3) {
		ret = request_threaded_irq(g_sh_sysresetreq_irq_num, sh_fault_sysresetreq_handler, sh_reset_thread,
				irqflags, SH_SYSRESETREQ_INTR_NAME, NULL);
		if (ret) {
			pr_err("shub request sh_sysresetreq irq fail ret=%d!\n", ret);
			goto _err_irqs_req_step2;
		} else
			sh_set_irqs_wakeup(g_sh_sysresetreq_irq_num);
	}

	return 0;

_err_irqs_req_step2:
	disable_irq_wake(g_sh_lockup_irq_num);
	free_irq(g_sh_lockup_irq_num, NULL);
_err_irqs_req_step1:
	disable_irq_wake(g_sh_wdt_irq_num);
	free_irq(g_sh_wdt_irq_num, NULL);
_err_irq_get:
	wakeup_source_unregister(g_sh_irq_ws);
	g_sh_irq_ws = NULL;
_err_ws_reg:
	of_node_put(g_sh_irq_node);
	g_sh_irq_node = NULL;
_err_node:
	return ret;
}

static void sh_dfx_irq_free(void)
{
	disable_irq_wake(g_sh_lockup_irq_num);
	free_irq(g_sh_lockup_irq_num, NULL);
	disable_irq_wake(g_sh_wdt_irq_num);
	free_irq(g_sh_wdt_irq_num, NULL);
	if (shub_get_chip_index() == SHUB_CHIP_INDEX_O3) {
		disable_irq_wake(g_sh_sysresetreq_irq_num);
		free_irq(g_sh_sysresetreq_irq_num, NULL);
	}
	if (g_sh_irq_ws) {
		wakeup_source_unregister(g_sh_irq_ws);
		g_sh_irq_ws = NULL;
	}
	if (g_sh_irq_node) {
		of_node_put(g_sh_irq_node);
		g_sh_irq_node = NULL;
	}
}

static int sh_dfx_firq_init(void)
{
	int ret = firq_sh_recv_cb_register(SH_DFX_FIRQ_CHANNEL, sh_firq_cb);

	if (ret < 0) {
		pr_warn("firq register cb ret:%d fail!\n", ret);
		return ret;
	}

	ret = firq_sh_irq_cb_register(4, sh_fast_firq_cb);
	if (ret < 0) {
		pr_warn("firq register irq cb ret:%d fail!\n", ret);
		firq_sh_recv_cb_unregister(SH_DFX_FIRQ_CHANNEL);
		return ret;
	}
	return 0;
}

static void sh_dfx_firq_free(void)
{
	int ret = firq_sh_recv_cb_unregister(SH_DFX_FIRQ_CHANNEL);

	if (ret < 0)
		pr_warn("call firq unreg cb fail ret:%d!\n", ret);

	ret = firq_sh_irq_cb_unregister(4);
	if (ret < 0)
		pr_warn("call firq unreg firq cb fail ret:%d!\n", ret);
}

static int sh_reset_init(void)
{
	int ret = 0;

	pr_info("init go!\n");
	ret = sh_registers_remap_init();
	if (ret != 0)
		goto _err_remap;

	ret = sh_dfx_irq_init();
	if (ret != 0)
		goto _err_irqs_req;

	ret = sh_dfx_firq_init();
	if (ret < 0) {
		pr_warn("firq int ret:%d!\n", ret);
		goto _err_firq_init;
	}

	ret = sh_dfx_wq_init();
	if (ret < 0)
		goto _err_wq_init;

	ret = sh_dfx_ipc_register();
	if (ret != 0)
		goto _err_recovery_init;

	ret = sh_mdr_register();
	if (ret < 0)
		pr_warn("mdr reg ret = %d!\n", ret);

	ret = sh_dmd_register();
	if (ret < 0)
		pr_warn("dmd reg ret = %d!\n", ret);

	ret = sh_log_dev_init();
	if (ret < 0)
		pr_warn("log dev init ret = %d!\n", ret);

	pr_info("init success !\n");
	return 0;

_err_recovery_init:
	destroy_workqueue(g_sh_dfx_wq);
_err_wq_init:
	sh_dfx_firq_free();
_err_firq_init:
	sh_dfx_irq_free();
_err_irqs_req:
	sh_registers_unmap();
_err_remap:
	return ret;
}

static void sh_reset_exit(void)
{
	int ret = 0;

	pr_info("sh reset exit\n");
	destroy_workqueue(g_sh_dfx_wq);
	sh_dfx_irq_free();
	sh_dfx_firq_free();
	sh_registers_unmap();
	ret = sh_unregister_recv_notifier(SH_DFX_AP_SH_VC_ID, TAG_SH_DFX, &g_sh_dfx_msg);
	pr_info("call ipc unreg ret = %d!\n", ret);
	sh_mdr_unregister();
	sh_dmd_unregister();
	sh_log_dev_exit();
}

module_init(sh_reset_init);
module_exit(sh_reset_exit);

MODULE_DESCRIPTION("Shub DFX driver");
MODULE_LICENSE("Dual BSD/GPL");
