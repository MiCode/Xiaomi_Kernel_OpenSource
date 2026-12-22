/*
 * THP Shared Memory Layout Definition
 *
 * 统一定义 THP 共享内存区域的偏移和大小，Driver / BP / AP 三方共用。
 * 修改此处即全局生效，无需逐文件维护。
 *
 * SHM_THP 区域总览 (96KB):
 *   offset 0x0000: SHM_TOUCH_DATA       (算法共享数据, 最大 92KB)
 *   offset 0x17000: send_event_data_t    (报点, FIRQ 通道)
 *   offset 0x17000 + sizeof(send_event_data_t): send_log_event_data_t (日志)
 *   offset 0x18000: 区域结束
 */

#ifndef __XIAOMI_TOUCH_SHM_H__
#define __XIAOMI_TOUCH_SHM_H__

/* MAP前地址 */
#define THP_SHM_ADDR            (0x24570000)

/* MAP后地址 */
#define THP_SHM_SH_ADDR         (0x84570000)

/* SHM_TOUCH_DATA 放置在基址 + 0x0000, 16K 对齐 */
#define THP_SHM_OFFSET          (0x0000)

/* FIRQ 报点/日志区偏移 (从 SHM 基址算起, 偏移92K) */
#define THP_EVENT_OFFSET        (0x17000)  /* 92KB */

/* 报点 SHM 绝对地址 = 基址 + 偏移 */
#define THP_EVENT_ADDR          (THP_SHM_ADDR + THP_EVENT_OFFSET)
#define THP_EVENT_ADDR_MAP      (THP_SHM_SH_ADDR + THP_EVENT_OFFSET)

/* FIRQ 缓冲区大小 */
#define THP_EVENT_BUF_SIZE      (0x400)    /* 1KB, send_event_data_t */

#define THP_LOG_BUF_SIZE        (0x400)    /* 1KB, send_log_event_data_t */

/* SHM_TOUCH_DATA 可用空间大小 (从基址到 EVENT 区之前) */
#define THP_SHM_TOUCH_DATA_SIZE (THP_EVENT_OFFSET)  /* 92KB */

#endif /* __XIAOMI_TOUCH_SHM_H__ */
