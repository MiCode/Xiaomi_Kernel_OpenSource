// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 */
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/debugfs.h>
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/slab.h>
#include <linux/vmalloc.h>
#include <linux/types.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/of_irq.h>
#include <linux/irq.h>
#include <linux/ktime.h>
#include <linux/sched/clock.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/delay.h>
#include <linux/workqueue.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/workqueue.h>
#include <linux/io.h>
#include <linux/jiffies.h>
#include <linux/device.h>
#include <linux/string.h>
#include <linux/kstrtox.h>

#include "xrisp_top.h"
#include "xrisp_ramlog_common.h"
#include "xrisp_wdt_common.h"
#include "xrisp_fatal_common.h"
#include "xrisp_fatal_plat.h"
#include "xrisp_ipc_common.h"
#include "xrisp_edr_common.h"
#include <dt-bindings/xring/platform-specific/isp_edr_interface.h>

#define MAX_WAIT_COREDUMP_TIME   10
static void __iomem *buffer_base;
static uint32_t __iomem *fatal_flag;
static struct delayed_work fatal_check_work;
static struct workqueue_struct *fatal_check_wq;
static bool rproc_powerup;
static DEFINE_MUTEX(monitor_lock);
int fatal_count;
static struct class *xrisp_fatal_class;
static struct device *xrisp_fatal_dev;
static bool xrisp_fatal_monitor = true;
bool log_info_dump = true;

static const char * const fw_submodules[] = {"PANIC", "FE", "BE", "PE", "CVE", "MIPI", "PERI"};
static const char * const drv_submodules[] = {"MCU"};
static const char * const hal_submodules[] = {"RCI"};

//PANIC
static const char * const fw_panic_names[] = {
	"ISP_FW_OS_PANIC",                        // error_type=1
	"ISP_FW_OS_WDT",                          // error_type=2
	"ISP_FW_OS_ASSERT",                       // error_type=3
};

//FE
static const char * const fw_fe_error_names[] = {
	"ISP_FW_FE_ROUTER_SDI0_VBUS",        // error_type=1
	"ISP_FW_FE_ROUTER_SDI1_VBUS",        // error_type=2
	"ISP_FW_FE_ROUTER_SDI2_VBUS",        // error_type=3
	"ISP_FW_FE_ROUTER_SDI3_VBUS",        // error_type=4
	"ISP_FW_FE_ROUTER_SDI4_VBUS",        // error_type=5
	"ISP_FW_FE_ROUTER_SDI5_VBUS",        // error_type=6
	"ISP_FW_FE_ROUTER_SDI0_BUF_FULL",    // error_type=7
	"ISP_FW_FE_ROUTER_SDI1_BUF_FULL",    // error_type=8
	"ISP_FW_FE_ROUTER_SDI2_BUF_FULL",    // error_type=9
	"ISP_FW_FE_ROUTER_SDI3_BUF_FULL",    // error_type=10
	"ISP_FW_FE_ROUTER_SDI4_BUF_FULL",    // error_type=11
	"ISP_FW_FE_ROUTER_SDI5_BUF_FULL",    // error_type=12
	"ISP_FW_FE_ROUTER_DATA_DMA_WRITE",   // error_type=13
	"ISP_FW_FE0_DATA_DMA_WRITE",         // error_type=14
	"ISP_FW_FE1_DATA_DMA_WRITE",         // error_type=15
	"ISP_FW_FE2_DATA_DMA_WRITE",         // error_type=16
	"ISP_FW_FE0_IP",                     // error_type=17
	"ISP_FW_FE1_IP",                     // error_type=18
	"ISP_FW_FE2_IP",                     // error_type=19
	"ISP_FW_FE0_CMD_DMA_TIMEOUT",        // error_type=20
	"ISP_FW_FE1_CMD_DMA_TIMEOUT",        // error_type=21
	"ISP_FW_FE2_CMD_DMA_TIMEOUT",        // error_type=22
};

//BE
static const char * const fw_be_error_names[] = {
	"ISP_FW_BE_DATA_DMA_WRITE_ERROR",         // error_type=1
	"ISP_FW_BE_DATA_DMA_READ_ERROR",          // error_type=2
	"ISP_FW_BE_CMD_DMA_ERROR",                // error_type=3
	"ISP_FW_BE_INT0_CFG_ERROR",               // error_type=4
};

//PE
static const char * const fw_pe_error_names[] = {
	"ISP_FW_PE_DATA_DMA_WRITE_ERROR",         // error_type=1
	"ISP_FW_PE_DATA_DMA_READ_ERROR",          // error_type=2
	"ISP_FW_PE_CMD_DMA_ERROR",                // error_type=3
	"ISP_FW_PE_INT0_CFG_ERROR",               // error_type=4
};

//CVE
static const char * const fw_cve_error_names[] = {
	"ISP_FW_CVE_GA_DATA_DMA_WRITE_ERROR",     // error_type=1
	"ISP_FW_CVE_GA_DATA_DMA_READ_ERROR",      // error_type=2
	"ISP_FW_CVE_GA_DATA_FTPTDET_ERROR",       // error_type=3
	"ISP_FW_CVE_GA_DATA_FTPTMTCH_ERROR",      // error_type=4
	"ISP_FW_CVE_GA_DATA_PTSMAPPING_ERROR",    // error_type=5
	"ISP_FW_CVE_GA_DATA_HESTIMATION_ERROR",   // error_type=6
	"ISP_FW_CVE_GA_DATA_MFNR_ERROR",          // error_type=7
	"ISP_FW_CVE_LA_DATA_DMA_WRITE_ERROR",     // error_type=8
	"ISP_FW_CVE_LA_DATA_DMA_READ_ERROR",      // error_type=9
	"ISP_FW_CVE_LA_DATA_WARPCVE_ERROR",       // error_type=10
	"ISP_FW_CVE_LA_DATA_SLIC_ERROR",          // error_type=11
	"ISP_FW_CVE_LA_DATA_OF_ERROR",            // error_type=12
};

//MIPI
static const char * const fw_mipi_error_names[] = {
	"ISP_FW_MIPI_RX_ERROR",                   // error_type=1
	"ISP_FW_MIPI_HSRX_TO_ERROR",              // error_type=2
	"ISP_FW_MIPI_DESKEW_ERROR",               // error_type=3
	"ISP_FW_MIPI_PHY01_ERROR",                // error_type=4
	"ISP_FW_MIPI_PHY02_ERROR",                // error_type=5
	"ISP_FW_MIPI_CSI2_ERROR",                 // error_type=6
	"ISP_FW_MIPI_FRAME_ERROR",                // error_type=7
	"ISP_FW_MIPI_LINE_ERROR",                 // error_type=8
	"ISP_FW_MIPI_SDI_HD_FIFO_ERROR",          // error_type=9
	"ISP_FW_MIPI_SDI_PLD_FIFO_ERROR",         // error_type=10
	"ISP_FW_MIPI_SDI_WC_ERROR",               // error_type=11
	"ISP_FW_MIPI_SDI_BUF_ERROR",              // error_type=12
};

//peri
static const char * const fw_peri_error_names[] = {
	"ISP_FW_I2C_ERROR",                       // error_type=0
	"ISP_FW_I3C_ERROR",                       // error_type=1
};

//drv
static const char * const drv_error_names[] = {
	"ISP_DRV_FW_BOOT_ERROR",                  // error_type=1
	"ISP_DRV_BUF_ALLOC_MAP_ERROR",            // error_type=2
	"ISP_DRV_BUF_MAP_ERROR",                  // error_type=3
	"ISP_DRV_IOVA_REGION_ALLOC_ERROR",        // error_type=4
	"ISP_DRV_SENSOR_POWER_UP_ERROR",          // error_type=5
};

//hal
static const char * const hal_error_names[] = {
	"ISP_RCI_TIMEOUT_ERROR",                  // error_type=1
};

static ssize_t xrisp_trigger_error_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
	char *input = kstrndup(buf, count, GFP_KERNEL);

	mdr_submit_control = false;
	if (!input)
		return -ENOMEM;
	char *parts[4];
	int i = 0;
	char *token = strsep(&input, ":");

	while (token && i < 4) {
		parts[i++] = token;
		token = strsep(&input, ":");
	}
	if (i != 3 && i != 4) {
		edr_err("Invalid format. Expected <module_id>:<submodule_id>:<error_type>:<submit_control>\n");
		kfree(input);
		return -EINVAL;
	}
	if (i == 4) {
		int submit_control;

		if (kstrtoint(parts[3], 10, &submit_control) || (submit_control != 0 && submit_control != 1)) {
			edr_err("Invalid submit_control: %s (must be 0 or 1)\n", parts[3]);
			kfree(input);
			return -EINVAL;
		}
		mdr_submit_control = (submit_control == 1);
	}
	int module_id, submodule_id, error_type;

	if (kstrtoint(parts[0], 10, &module_id) ||
	    kstrtoint(parts[1], 10, &submodule_id) ||
	    kstrtoint(parts[2], 10, &error_type)) {
		edr_err("Failed to parse input: %s:%s:%s\n", parts[0], parts[1], parts[2]);
		kfree(input);
		return -EINVAL;
	}

	const char *error_name = "unknown";
	const char *submodule_name = "unknown";

	switch (module_id) {
	case 1:
		if (submodule_id < 1 || submodule_id > ARRAY_SIZE(fw_submodules)) {
			edr_err("Invalid submodule_id %d for FW\n", submodule_id);
			kfree(input);
			return -EINVAL;
		}
		submodule_name = fw_submodules[submodule_id-1];
		switch (submodule_id) {
		case 1:
			if (error_type < 1 || error_type > ARRAY_SIZE(fw_panic_names)) {
				edr_err("Invalid error_type %d for FW_PANIC (valid range: 1-%zu)", error_type, ARRAY_SIZE(fw_panic_names));
				kfree(input);
				return -EINVAL;
			}
			error_name = fw_panic_names[error_type-1];
			break;
		case 2:
			if (error_type < 1 || error_type > ARRAY_SIZE(fw_fe_error_names)) {
				edr_err("Invalid error_type %d for FW_FE_ERROR (valid range: 1-%zu)", error_type, ARRAY_SIZE(fw_fe_error_names));
				kfree(input);
				return -EINVAL;
			}
			error_name = fw_fe_error_names[error_type-1];
			break;
		case 3:
			if (error_type < 1 || error_type > ARRAY_SIZE(fw_be_error_names)) {
				edr_err("Invalid error_type %d for FW_BE_ERROR (valid range: 1-%zu)", error_type, ARRAY_SIZE(fw_be_error_names));
				kfree(input);
				return -EINVAL;
			}
			error_name = fw_be_error_names[error_type-1];
			break;
		case 4:
			if (error_type < 1 || error_type > ARRAY_SIZE(fw_pe_error_names)) {
				edr_err("Invalid error_type %d for FW_PE_ERROR (valid range: 1-%zu)", error_type, ARRAY_SIZE(fw_pe_error_names));
				kfree(input);
				return -EINVAL;
			}
			error_name = fw_pe_error_names[error_type-1];
			break;
		case 5:
			if (error_type < 1 || error_type > ARRAY_SIZE(fw_cve_error_names)) {
				edr_err("Invalid error_type %d for FW_CVE_ERROR (valid range: 1-%zu)", error_type, ARRAY_SIZE(fw_cve_error_names));
				kfree(input);
				return -EINVAL;
			}
			error_name = fw_cve_error_names[error_type-1];
			break;
		case 6:
			if (error_type < 1 || error_type > 6 * ARRAY_SIZE(fw_mipi_error_names)) {
				edr_err("Invalid error_type %d for FW_MIPI_ERROR (valid range: 1-%zu)", error_type, 6 * ARRAY_SIZE(fw_mipi_error_names));
				kfree(input);
				return -EINVAL;
			}
			error_name = fw_mipi_error_names[(error_type - 1) %  ARRAY_SIZE(fw_mipi_error_names)];
			break;
		case 7:
			if (error_type < 1 || error_type > ARRAY_SIZE(fw_peri_error_names)) {
				edr_err("Invalid error_type %d for FW_PERI_ERROR (valid range: 1-%zu)\n", error_type, ARRAY_SIZE(fw_mipi_error_names));
				kfree(input);
				return -EINVAL;
			}
			error_name = fw_peri_error_names[error_type-1];
			break;
		default:
			edr_err("Unsupported submodule_id %d for FW\n", submodule_id);
			kfree(input);
			return -EINVAL;
		}
		struct EdrIpcAp2Isp msg = {0};

		msg.opcode = EDR_MSG_OPCODE_RECOVERY;
		msg.faultinfo.submodule_id = submodule_id;
		msg.faultinfo.error_type = error_type;
		edr_info("fault inject: submodule_id[%d]error_type[%d]", msg.faultinfo.submodule_id, msg.faultinfo.error_type);
		edr_ipc_send(&msg, sizeof(struct EdrIpcAp2Isp), 1);
		break;
	case 2:
		if (submodule_id < 1 || submodule_id > ARRAY_SIZE(drv_submodules)) {
			edr_err("Invalid submodule_id %d for DRV", submodule_id);
			kfree(input);
			return -EINVAL;
		}
		if (error_type < 1 || error_type > ARRAY_SIZE(drv_error_names)) {
			edr_err("Invalid error_type %d for drv_ERROR (valid range: 1-%zu)", error_type, ARRAY_SIZE(drv_error_names));
			kfree(input);
			return -EINVAL;
		}
		uint32_t log_info = EDR_RAMLOG | EDR_LOGCAT | EDR_KERNEL_KMSG | EDR_OFFLINELOG;

		submodule_name = drv_submodules[submodule_id-1];
		error_name = drv_error_names[error_type-1];
		switch (error_type) {
		case 1:
			edr_drv_submit_api(EDR_MCU, EDR_FW_BOOT_ERROR, log_info, 1, 1, 0);
			break;
		case 2:
			edr_drv_submit_api(EDR_MCU, EDR_BUF_ALLOC_ERROR, log_info, 1, 1, 0);
			break;
		case 3:
			edr_drv_submit_api(EDR_MCU, EDR_BUF_MAP_ERROR, log_info, 1, 1, 0);
			break;
		case 4:
			edr_drv_submit_api(EDR_MCU, EDR_IOVA_REGION_ALLOC_ERROR, log_info, 1, 1, 0);
			break;
		case 5:
			edr_drv_submit_api(EDR_MCU, EDR_SENSOR_POWER_UP_ERROR, log_info, 1, 1, 0);
			break;
		default:
			break;
		}
		break;
	case 3:
		if (submodule_id != 1) {
			edr_err("Invalid submodule_id %d for HAL", submodule_id);
			kfree(input);
			return -EINVAL;
		}
		if (error_type < 1 || error_type > ARRAY_SIZE(hal_error_names)) {
			edr_err("Invalid error_type %d for hal_ERROR (valid range: 1-%zu)", error_type, ARRAY_SIZE(hal_error_names));
			kfree(input);
			return -EINVAL;
		}
		uint32_t log = EDR_RAMLOG | EDR_LOGCAT | EDR_KERNEL_KMSG | EDR_OFFLINELOG;

		submodule_name = hal_submodules[submodule_id-1];
		error_name = hal_error_names[error_type-1];
		edr_drv_submit_api(EDR_CDI, EDR_TIMEOUT_ERROR, log, 1, 2, 0);
		break;
	default:
		edr_err("Unknown module_id: %d", module_id);
		kfree(input);
		return -EINVAL;
	}
	edr_info("Triggered error: module=%d, submodule=%d(%s), error_type=%d(%s)", module_id, submodule_id, submodule_name, error_type, error_name);
	kfree(input);
	return count;
}

static ssize_t xrisp_trigger_error_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t count);
static struct device_attribute trigger_error_attr = __ATTR(trigger_error, 0200, NULL, xrisp_trigger_error_store);

static void xrisp_fatal_check(struct work_struct *work)
{
	bool should_continue = true;
	uint16_t type;
	uint16_t subtype;
	uint32_t log_info;
	u8 *excep_data = NULL;
	struct edr_msg panic_data = { 0 };

	if (fatal_count == 1)
		return;
	if (!wdt_buf) {
		edr_info("wdt buf not init, yet");
		return;
	}
	mutex_lock(&monitor_lock);
	if (!rproc_powerup || (atomic_read(&rproc_stop)) == 1)	 {
		mutex_unlock(&monitor_lock);
		return;
	}
	mutex_unlock(&monitor_lock);
	uint32_t val = ioread32(fatal_flag);

	if (val == FATAL_MAGIC) {
		fatal_count++;
		edr_err("FW fatal Detected! Value: 0x%x; count:%d", val, fatal_count);
		disable_irq_nosync(wdt_irq);
		atomic_set(&fw_panic_flag, 1);
		excep_data = wdt_buf;
		subtype = *excep_data;
		if (subtype == FW_WDT_HANG)
			subtype = EDR_WDT_ERROR;
		else
			subtype = EDR_PANIC_ERROR;

		log_info = EDR_RAMLOG | EDR_MM_DUMP | EDR_LOGCAT | EDR_KERNEL_KMSG | EDR_OFFLINELOG | EDR_DDR_STATUS;
		//must catch coredump, even zero
		type = EDR_FW_OS;
		panic_data.opcode                             = EDR_MSG_OPCODE_EXCEPTION_EVENT;
		panic_data.mdr_needed                         = 1;
		panic_data.exception_event.need_callback      = 1;
		panic_data.exception_event.dev_id             = -1;
		panic_data.exception_event.main_type          = type;
		panic_data.exception_event.sub_type           = subtype;
		panic_data.exception_event.log_dump_mask      = log_info;

		edr_fw_submit_api(&panic_data);
		enable_irq(wdt_irq);
		should_continue = false;
	}
	//internal 10ms
	if (should_continue)
		schedule_delayed_work(&fatal_check_work, msecs_to_jiffies(10));
}
void xring_fatal_monitor_enable(void)
{
	if (!xrisp_fatal_monitor)
		return;
	mutex_lock(&monitor_lock);
	rproc_powerup = true;
	mutex_unlock(&monitor_lock);
	fatal_count = 0;
	schedule_delayed_work(&fatal_check_work, 0);
}
void xring_fatal_monitor_disable(void)
{
	if (!xrisp_fatal_monitor)
		return;
	mutex_lock(&monitor_lock);
	rproc_powerup = false;
	mutex_unlock(&monitor_lock);
	cancel_delayed_work_sync(&fatal_check_work);
}

static ssize_t xrisp_log_info_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	return sprintf(buf, "%d\n", log_info_dump);
}
static ssize_t xrisp_log_info_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
	int val;
	int ret;

	ret = kstrtoint(buf, 0, &val);
	if (ret) {
		edr_err("Invalid value for edr log info\n");
		return ret;
	}
	log_info_dump = (val != 0);
	edr_info("edr log info dump: %s\n", log_info_dump ? "enabled" : "disabled");
	return count;
}
static struct device_attribute xrisp_log_info_attr = {
	.show = xrisp_log_info_show,
	.store = xrisp_log_info_store,
	.attr = {
		.mode = 0644,
		.name = "log_info",
	},
};

static bool get_log_info_dump(void)
{
	return log_info_dump;
}

static ssize_t xrisp_fatal_monitor_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	return sprintf(buf, "%d\n", xrisp_fatal_monitor);
}
static ssize_t xrisp_fatal_monitor_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
	int val;
	int ret;

	ret = kstrtoint(buf, 0, &val);
	if (ret) {
		edr_err("Invalid value for edr fatal monitor\n");
		return ret;
	}
	xrisp_fatal_monitor = (val != 0);
	edr_info("edr fatal monitor: %s\n", xrisp_fatal_monitor ? "enabled" : "disabled");
	return count;
}
static struct device_attribute xrisp_fatal_enable_attr = {
	.show = xrisp_fatal_monitor_show,
	.store = xrisp_fatal_monitor_store,
	.attr = {
		.mode = 0644,
		.name = "monitor_enable",
	},
};

int xring_fatal_monitor_init(void)
{
	int ret;
	//create class
	xrisp_fatal_class = class_create("xrisp_fatal");
	if (IS_ERR(xrisp_fatal_class)) {
		edr_err("Failed to create xrisp_fatal class\n");
		return PTR_ERR(xrisp_fatal_class);
	}
	//create device
	xrisp_fatal_dev = device_create(xrisp_fatal_class, NULL, MKDEV(0, 0), NULL, "xrisp_fatal");
	if (IS_ERR(xrisp_fatal_dev)) {
		edr_err("Failed to create xrisp_fatal device\n");
		ret = PTR_ERR(xrisp_fatal_dev);
		goto destroy_class;
	}
	//create fatal monitor attr
	ret = device_create_file(xrisp_fatal_dev, &xrisp_fatal_enable_attr);
	if (ret) {
		edr_err("Failed to create fatal monitor attribute\n");
		goto destroy_device;
	}
	//create log info dump attr
	ret = device_create_file(xrisp_fatal_dev, &xrisp_log_info_attr);
	if (ret) {
		edr_err("Failed to create fatal log info attribute\n");
		goto destroy_device;
	}
	//create trigger error attr
	ret = device_create_file(xrisp_fatal_dev, &trigger_error_attr);
	if (ret) {
		edr_err("Failed to create trigger_error attribute\n");
		goto destroy_device;
	}
	buffer_base = ioremap(SHARED_BUFFER_PHYS, BUFFER_SIZE);
	if (!buffer_base) {
		edr_err("ioremap failed for shared buffer\n");
		return -ENOMEM;
	}
	fatal_flag = buffer_base + FLAG_OFFSET;
	fatal_check_wq = create_singlethread_workqueue("xrisp_fatal_check");
	if (!fatal_check_wq) {
		iounmap(buffer_base);
		return -ENOMEM;
	}
	INIT_DELAYED_WORK(&fatal_check_work, xrisp_fatal_check);
	rproc_powerup = false;
	register_log_info_callback(get_log_info_dump);
	edr_info("Edr fatal monitor driver loaded\n");
	return 0;
destroy_device:
	device_destroy(xrisp_fatal_class, MKDEV(0, 0));
destroy_class:
	class_destroy(xrisp_fatal_class);
	return ret;
}
void xring_fatal_monitor_exit(void)
{
	cancel_delayed_work_sync(&fatal_check_work);
	destroy_workqueue(fatal_check_wq);
	iounmap(buffer_base);
	//remove file
	device_remove_file(xrisp_fatal_dev, &xrisp_fatal_enable_attr);
	device_remove_file(xrisp_fatal_dev, &xrisp_log_info_attr);
	device_remove_file(xrisp_fatal_dev, &trigger_error_attr);
	//destroy device
	device_destroy(xrisp_fatal_class, MKDEV(0, 0));
	//destroy class
	class_destroy(xrisp_fatal_class);
	edr_info("Edr fatal monitor driver unloaded\n");
}
MODULE_AUTHOR("fang jun<fangjun3@xiaomi.com>");
MODULE_DESCRIPTION("x-ring edr fatal monitor");
MODULE_LICENSE("GPL v2");
