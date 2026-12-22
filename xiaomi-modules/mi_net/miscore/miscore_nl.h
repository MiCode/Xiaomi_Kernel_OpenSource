#ifndef _MISCORE_NL_H_
#define _MISCORE_NL_H_

 #include <net/genetlink.h>

enum {
    MISCORE_CMD_UNSPEC,
    MISCORE_CMD_CONFIG_DL,
    MISCORE_CMD_REPORT_UL,
    __MISCORE_CMD_MAX,
    MISCORE_CMD_MAX = __MISCORE_CMD_MAX - 1,
};

enum {
    MISCORE_ATTR_UNSPEC,
    MISOCRE_ATTR_SCORE_ENABLE,
    MISCORE_ATTR_FOREGROUND_APP,
    MISCORE_ATTR_LINK_CHANGE,
    MISCORE_ATTR_PERIOD_CHANGE,
    MISSORE_ATTR_SCORE_REPORT,
    __MISCORE_ATTR_MAX,
    MISCORE_ATTR_MAX = __MISCORE_ATTR_MAX - 1,
};

extern int miscore_nl_init(void);
extern void miscore_nl_exit(void);
extern int miscore_nl_send_msg(void *data, int len, u8 cmd, u8 attr);

#endif