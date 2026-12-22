#ifndef _MINET_IDLETIMER_H_
#define _MINET_IDLETIMER_H_

#include <linux/timer.h>

// #define MAX_IDLETIMER_LABEL_SIZE 28
#define MAX_NAME_LEN (28)

struct mi_idletimer_tg {
	struct list_head entry;
	struct alarm alarm;
	struct timer_list timer;
	struct work_struct work;

	// struct kobject *kobj;
	// struct device_attribute attr;
	char name[MAX_NAME_LEN];

	struct timespec64 delayed_timer_trigger;
	struct timespec64 last_modified_timer;
	struct timespec64 last_suspend_time;
	struct notifier_block pm_nb;

	int timeout;
	unsigned int refcnt;
	u8 timer_type;

	bool work_pending;
	bool send_nl_msg;
	bool active;
	uid_t uid;
	bool suspend_time_valid;
};

// container for minet core
typedef struct _mi_idletimer_tg_info {
	// mi_idletimer_config *config;
	__u32 timeout;

	char label[MAX_NAME_LEN];

	__u8 send_nl_msg;
	__u8 timer_type;

	char iniface[IFNAMSIZ]/*, outiface[IFNAMSIZ]*/;
	unsigned char iniface_mask[IFNAMSIZ]/*, outiface_mask[IFNAMSIZ]*/;

	/* for kernel module internal use only */
	struct mi_idletimer_tg *timer __attribute__((aligned(8)));
} mi_idletimer_tg_info;


typedef struct _mi_idletimer_notify_event {
	char label[MAX_NAME_LEN];
	u8 active;// 0:inactive; 1:active;
	// unnecessary info?
	__u64 time_ns;
	u32 uid;
} mi_idletimer_notify_event;

// dump api
int print_idletimer_info_safe(mi_idletimer_tg_info *info, char *buffer, int buffer_size);

int mi_idletimer_tg_checkentry_v1(/*const */struct _mi_idletimer_tg_info *info);
void mi_idletimer_tg_destroy_v1(struct mi_idletimer_tg* timer);
unsigned int mi_idletimer_tg_target_v1(/*struct sk_buff *skb*/int *puid,
					 /*const */struct mi_idletimer_tg* timer);

/*
 * refer to include/linux/netfilter/x_tables.h
 * This helper is performance critical and must be inlined
 */
static inline unsigned long mi_ifname_compare_aligned(const char *_a,
						   const char *_b,
						   const char *_mask)
{
	const unsigned long *a = (const unsigned long *)_a;
	const unsigned long *b = (const unsigned long *)_b;
	const unsigned long *mask = (const unsigned long *)_mask;
	unsigned long ret;

	ret = (a[0] ^ b[0]) & mask[0];
	if (IFNAMSIZ > sizeof(unsigned long))
		ret |= (a[1] ^ b[1]) & mask[1];
	if (IFNAMSIZ > 2 * sizeof(unsigned long))
		ret |= (a[2] ^ b[2]) & mask[2];
	if (IFNAMSIZ > 3 * sizeof(unsigned long))
		ret |= (a[3] ^ b[3]) & mask[3];
	BUILD_BUG_ON(IFNAMSIZ > 4 * sizeof(unsigned long));
	return ret;
}

#endif /* _MINET_IDLETIMER_H_ */