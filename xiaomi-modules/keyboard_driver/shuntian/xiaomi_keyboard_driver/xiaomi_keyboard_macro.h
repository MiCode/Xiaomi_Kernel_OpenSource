#ifndef _XIAOMI_KEYBOARD_MACRO_H_
#define _XIAOMI_KEYBOARD_MACRO_H_

#include <linux/rtc.h>

#define MI_KB_TAG "xiaomi-keyboard"
#define DEBUG_LEVEL (7)
#define INFO_LEVEL (5)
#define ERROR_LEVEL (3)
#define ALERT_LEVEL (1)
extern int debug_level;
#define FIELD_HOST (0x80)
#define FIELD_803X (0x18)
#define FIELD_176X (0x38)

#define STREAM_TO_UINT8(u8, p)      \
    {                               \
        u8 = (unsigned char)(*(p)); \
        (p) += 1;                   \
    }
#define STREAM_TO_UINT16(u16, p)                                                \
    {                                                                           \
        u16 = ((unsigned short)(*(p)) + (((unsigned short)(*((p) + 1))) << 8)); \
        (p) += 2;                                                               \
    }

#define MI_KB_DEBUG(fmt, args...)                                       \
do {                                                                    \
    if (debug_level >= DEBUG_LEVEL)                                      \
    {                                                                   \
        struct timespec64 tv;                                           \
        unsigned long local_time;                                       \
        struct rtc_time tm;                                             \
        ktime_get_real_ts64(&tv);                                       \
        local_time = (u32)(tv.tv_sec - (sys_tz.tz_minuteswest * 60));   \
        rtc_time64_to_tm(local_time, &tm);                              \
        pr_info("[%02d:%02d:%02d.%03zu] [%s] %s %d: " fmt, tm.tm_hour, tm.tm_min, tm.tm_sec, tv.tv_nsec/1000000, MI_KB_TAG, __func__, __LINE__, ##args);	\
    }                                                                   \
} while (0)

#define MI_KB_LOG(fmt, args...)                                     \
do {                                                                \
    struct timespec64 tv;                                           \
    unsigned long local_time;                                       \
    struct rtc_time tm;                                             \
    ktime_get_real_ts64(&tv);                                       \
    local_time = (u32)(tv.tv_sec - (sys_tz.tz_minuteswest * 60));   \
    rtc_time64_to_tm(local_time, &tm);                              \
    pr_info("[%02d:%02d:%02d.%03zu] [%s] %s %d: " fmt, tm.tm_hour, tm.tm_min, tm.tm_sec, tv.tv_nsec/1000000, MI_KB_TAG, __func__, __LINE__, ##args);	\
} while (0)

#define MI_KB_ERR(fmt, args...)                                     \
do {                                                                \
    struct timespec64 tv;                                           \
    unsigned long local_time;                                       \
    struct rtc_time tm;                                             \
    ktime_get_real_ts64(&tv);                                       \
    local_time = (u32)(tv.tv_sec - (sys_tz.tz_minuteswest * 60));   \
    rtc_time64_to_tm(local_time, &tm);                              \
    pr_err("[%02d:%02d:%02d.%03zu] [%s] %s %d: [DIS-TF-KEYBOARD] " fmt, tm.tm_hour, tm.tm_min, tm.tm_sec, tv.tv_nsec/1000000, MI_KB_TAG, __func__, __LINE__, ##args);	\
} while (0)

static inline void rawdata_show(const char *descp, char *buf, size_t size)
{
    int i = 0;
    char display[300] = {0};

    if (!descp)
        return;

    strcat(display, "[[[");
    for (i = 0; i < (size > 30 ? 30 : size); i++)
    {
        char str[4] = {0};
        snprintf(str, sizeof(str), "%02X", buf[i]);
        strcat(display, str);
    }
    strcat(display, "]]]");

    MI_KB_LOG("%s -> %s\n", descp, display);
}

static inline void rawdata_show_debug(const char *descp, char *buf, size_t size)
{
    int i = 0;
    char display[300] = {0};

    if (!descp)
        return;

    strcat(display, "[[[");
    for (i = 0; i < (size > 30 ? 30 : size); i++)
    {
        char str[4] = {0};
        snprintf(str, sizeof(str), "%02X", buf[i]);
        strcat(display, str);
    }
    strcat(display, "]]]");

    MI_KB_DEBUG("%s -> %s\n", descp, display);
}

#endif
