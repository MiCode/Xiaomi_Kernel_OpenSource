#ifndef _MISCORE_MAIN_H_
#define _MISCORE_MAIN_H_

#include <linux/atomic.h>

extern atomic_t miscore_debug;
#define MISCORE "miscore:"

#define MISCORE_INFO(fmt, args...) \
do { \
    printk(KERN_INFO MISCORE fmt, ##args); \
} while (0)

#define MISCORE_DEBUG(fmt, args...) \
do { \
    if (atomic_read(&miscore_debug)) \
        printk(KERN_INFO MISCORE fmt, ##args); \
} while (0)

void miscore_handle_score_enable(struct nlattr *nla);
void miscore_handle_foreground_app(struct nlattr *nla);
void miscore_handle_link_change(struct nlattr *nla);
void miscore_handle_period_change(struct nlattr *nla);

#endif