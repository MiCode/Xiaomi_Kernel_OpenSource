/* mqs_event.h - 对外导出头文件
 *
 * 其他内核模块只需包含此头文件即可调用 mqs_report_event
 */

#ifndef MQS_EVENT_H
#define MQS_EVENT_H

#include <linux/types.h>
#include <linux/module.h>
#include <linux/kernel.h>

/* 事件字段长度常量 */
#define EVENT_LEN       16
#define EVENT_STR_LEN   32
#define EVENT_LOG_PATH  64

#if IS_ENABLED(CONFIG_MQS_EVENT)
/* 外部声明, 实现在 mqs_device.c */
extern void mqs_report_event(const char *exception,
							const char *sub_exception,
							const char *log_path);
#else
/* 修复: 内联函数需要static修饰, 且无返回值 */
static inline void mqs_report_event(const char *exception,
							const char *sub_exception,
							const char *log_path)
{
	(void)exception;
	(void)sub_exception;
	(void)log_path;
}
#endif

#endif /* MQS_EVENT_H */
