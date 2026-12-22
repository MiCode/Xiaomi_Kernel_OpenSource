#include <linux/list.h>
#include <linux/mutex.h>
#include <linux/timer.h>
#include <linux/suspend.h>
#include <linux/version.h>
#include <linux/workqueue.h>
#include <net/sock.h>
#include <net/inet_sock.h>

#include "minet_idletimer.h"
#include "minet_debug.h"
#include "minet_nl.h"

#define NLMSG_MAX_SIZE 64

// TODO use mutex if using rcu
// minet_core write locked
static DEFINE_MUTEX(list_mutex);
static LIST_HEAD(idletimer_tg_list);
static DEFINE_SPINLOCK(timestamp_lock);

static bool check_for_delayed_trigger(struct mi_idletimer_tg *timer,
				      struct timespec64 *ts)
{
	bool state;
	struct timespec64 temp;
	spin_lock_bh(&timestamp_lock);
	timer->work_pending = false;
	if ((ts->tv_sec - timer->last_modified_timer.tv_sec) > timer->timeout ||
	    timer->delayed_timer_trigger.tv_sec != 0) {
		state = false;
		temp.tv_sec = timer->timeout;
		temp.tv_nsec = 0;
		if (timer->delayed_timer_trigger.tv_sec != 0) {
			temp = timespec64_add(timer->delayed_timer_trigger,
					      temp);
			ts->tv_sec = temp.tv_sec;
			ts->tv_nsec = temp.tv_nsec;
			timer->delayed_timer_trigger.tv_sec = 0;
			timer->work_pending = true;
			schedule_work(&timer->work);
			minet_dbg("%s re-schedule", __func__);
		} else {
			temp = timespec64_add(timer->last_modified_timer, temp);
			ts->tv_sec = temp.tv_sec;
			ts->tv_nsec = temp.tv_nsec;
		}
	} else {
		state = timer->active;
	}
	spin_unlock_bh(&timestamp_lock);
	return state;
}

static void notify_netlink_uevent(const char *iface, struct mi_idletimer_tg *timer)
{
	char iface_msg[NLMSG_MAX_SIZE];
	char state_msg[NLMSG_MAX_SIZE];
	char timestamp_msg[NLMSG_MAX_SIZE];
	char uid_msg[NLMSG_MAX_SIZE];
	// char *envp[] = { iface_msg, state_msg, timestamp_msg, uid_msg, NULL };
	int res;
	struct timespec64 ts;
	u64 time_ns;
	bool state;
	mi_idletimer_notify_event event = {0};

	res = snprintf(iface_msg, NLMSG_MAX_SIZE, "INTERFACE=%s",
		       iface);
	if (NLMSG_MAX_SIZE <= res) {
		iface_msg[0] = '\0';
		minet_err("iface_msg too long (%d)\n", res);
		// return;
	}

	ts = ktime_to_timespec64(ktime_get_boottime());
	state = check_for_delayed_trigger(timer, &ts);
	res = snprintf(state_msg, NLMSG_MAX_SIZE, "STATE=%s",
		       state ? "active" : "inactive");

	if (NLMSG_MAX_SIZE <= res) {
		state_msg[0] = '\0';
		minet_err("state_msg too long (%d)\n", res);
		// return;
	}

	if (state) {
		res = snprintf(uid_msg, NLMSG_MAX_SIZE, "UID=%u", timer->uid);
		if (NLMSG_MAX_SIZE <= res) {
			uid_msg[0] = '\0';
			minet_err("uid_msg too long (%d)\n", res);
		}
	} else {
		res = snprintf(uid_msg, NLMSG_MAX_SIZE, "UID=");
		if (NLMSG_MAX_SIZE <= res) {
			uid_msg[0] = '\0';
			minet_err("uid_msg too long (%d)\n", res);
		}
	}

	time_ns = timespec64_to_ns(&ts);
	res = snprintf(timestamp_msg, NLMSG_MAX_SIZE, "TIME_NS=%llu", time_ns);
	if (NLMSG_MAX_SIZE <= res) {
		timestamp_msg[0] = '\0';
		minet_err("timestamp_msg too long (%d)\n", res);
	}

	// pr_debug("putting nlmsg: <%s> <%s> <%s> <%s>\n", iface_msg, state_msg,
	// 	 timestamp_msg, uid_msg);
	// kobject_uevent_env(idletimer_tg_kobj, KOBJ_CHANGE, envp);
	minet_dbg("putting nlmsg: <%s> <%s> <%s> <%s>\n", iface_msg, state_msg,
		 timestamp_msg, uid_msg);
	// mi_idletimer_notify_event
	memcpy(event.label, timer->name, MAX_NAME_LEN);
	event.active = state ? 1 : 0;
	event.time_ns = time_ns;
	event.uid = timer->uid;
	minet_idletimer_notify(&event, sizeof(event));
	return;
}

static void idletimer_tg_work(struct work_struct *work)
{
	struct mi_idletimer_tg *timer = container_of(work, struct mi_idletimer_tg,
						  work);

	// sysfs_notify(idletimer_tg_kobj, NULL, timer->attr.attr.name);

	if (timer->send_nl_msg)
		notify_netlink_uevent(/*timer->attr.attr.name*/"wlan0", timer);
}

static void idletimer_tg_expired(struct timer_list *t)
{
#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
	struct mi_idletimer_tg *timer = timer_container_of(timer, t, timer);
#else
	struct mi_idletimer_tg *timer = from_timer(timer, t, timer);
#endif

	// pr_debug("timer %s expired\n", timer->attr.attr.name);
	minet_dbg("timer %s expired\n", timer->name);

	spin_lock_bh(&timestamp_lock);
	timer->active = false;
	timer->work_pending = true;
	schedule_work(&timer->work);
	spin_unlock_bh(&timestamp_lock);
}

static int idletimer_resume(struct notifier_block *notifier,
			    unsigned long pm_event, void *unused)
{
	struct timespec64 ts;
	unsigned long time_diff, now = jiffies;
	struct mi_idletimer_tg *timer = container_of(notifier,
						  struct mi_idletimer_tg, pm_nb);
	if (!timer)
		return NOTIFY_DONE;

	minet_dbg("idletimer_resume %lu", pm_event);
	switch (pm_event) {
	case PM_SUSPEND_PREPARE:
		timer->last_suspend_time =
			ktime_to_timespec64(ktime_get_boottime());
		timer->suspend_time_valid = true;
		break;
	case PM_POST_SUSPEND:
		if (!timer->suspend_time_valid)
			break;
		timer->suspend_time_valid = false;

		spin_lock_bh(&timestamp_lock);
		if (!timer->active) {
			spin_unlock_bh(&timestamp_lock);
			break;
		}
		/* since jiffies are not updated when suspended now represents
		 * the time it would have suspended */
		if (time_after(timer->timer.expires, now)) {
			ts = ktime_to_timespec64(ktime_get_boottime());
			ts = timespec64_sub(ts, timer->last_suspend_time);
			time_diff = timespec64_to_jiffies(&ts);
			if (timer->timer.expires > (time_diff + now)) {
#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
				mod_timer(&timer->timer,
					  (timer->timer.expires - time_diff));
#else
				mod_timer_pending(&timer->timer,
						  (timer->timer.expires - time_diff));
#endif
			} else {
#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
				timer_delete(&timer->timer);
#else
				del_timer(&timer->timer);
#endif
				timer->timer.expires = 0;
				timer->active = false;
				timer->work_pending = true;
				schedule_work(&timer->work);
			}
		}
		spin_unlock_bh(&timestamp_lock);
		break;
	default:
		break;
	}
	return NOTIFY_DONE;
}

// static enum alarmtimer_restart idletimer_tg_alarmproc(struct alarm *alarm,
// 							  ktime_t now)
// {
// 	struct mi_idletimer_tg *timer = alarm->data;

// 	// pr_debug("alarm %s expired\n", timer->attr.attr.name);
// 	schedule_work(&timer->work);
// 	return ALARMTIMER_NORESTART;
// }

static
struct mi_idletimer_tg *__idletimer_tg_find_by_label(const char *label)
{
	struct mi_idletimer_tg *entry = NULL;

	list_for_each_entry(entry, &idletimer_tg_list, entry) {
		if (!strcmp(label, entry->name))
			return entry;
	}
	// pr_debug("not found %s\n", label);
	minet_dbg("not found %s\n", label);

	return NULL;
}

static int idletimer_tg_helper(struct _mi_idletimer_tg_info *info)
{
	if (info->timeout == 0) {
		// pr_debug("timeout value is zero\n");
		minet_err("timeout value is zero\n");
		return -EINVAL;
	}
	if (info->timeout >= INT_MAX / 1000) {
		// pr_debug("timeout value is too big\n");
		minet_err("timeout value is too big\n");
		return -EINVAL;
	}
	if (info->label[0] == '\0' ||
	    strnlen(info->label,
		    MAX_NAME_LEN) == MAX_NAME_LEN) {
		// pr_debug("label is empty or not nul-terminated\n");
		minet_err("label is empty or not nul-terminated\n");
		return -EINVAL;
	}
	return 0;
}

// int idletimer_tg_create_v1(struct mi_idletimer_tg* timer, int timeout)
static int idletimer_tg_create_v1(struct _mi_idletimer_tg_info *info)
{
	int ret;

	info->timer = kzalloc(sizeof(*info->timer), GFP_KERNEL);
	if (!info->timer) {
		ret = -ENOMEM;
		goto out;
	}

	// ret = idletimer_check_sysfs_name(info->label, sizeof(info->label));
	// if (ret < 0)
	// 	goto out_free_timer;

	// sysfs_attr_init(&timer->attr.attr);
	// timer->attr.attr.name = kstrdup(info->label, GFP_KERNEL);
	// if (!timer->attr.attr.name) {
	// 	ret = -ENOMEM;
	// 	goto out_free_timer;
	// }
	// timer->attr.attr.mode = 0444;
	// timer->attr.show = idletimer_tg_show;
	strncpy(info->timer->name, info->label, MAX_NAME_LEN);

	// ret = sysfs_create_file(idletimer_tg_kobj, &timer->attr.attr);
	// if (ret < 0) {
	// 	pr_debug("couldn't add file to sysfs\n");
	// 	goto out_free_attr;
	// }

	// /*  notify userspace  */
	// kobject_uevent(idletimer_tg_kobj,KOBJ_ADD);

	list_add(&info->timer->entry, &idletimer_tg_list);
	// pr_debug("timer type value is %u\n", info->timer_type);
	info->timer->timer_type = 0;
	info->timer->refcnt = 1;
	info->timer->send_nl_msg = true;
	info->timer->active = true;
	info->timer->timeout = info->timeout;

	info->timer->delayed_timer_trigger.tv_sec = 0;
	info->timer->delayed_timer_trigger.tv_nsec = 0;
	info->timer->work_pending = false;
	info->timer->uid = 0;
	info->timer->last_modified_timer =
		ktime_to_timespec64(ktime_get_boottime());

	info->timer->pm_nb.notifier_call = idletimer_resume;
	ret = register_pm_notifier(&info->timer->pm_nb);
	if (ret)
		printk(KERN_WARNING "[%s] Failed to register pm notifier %d\n",
		       __func__, ret);

	INIT_WORK(&info->timer->work, idletimer_tg_work);

	// if (timer->timer_type & XT_IDLETIMER_ALARM) {
	// 	ktime_t tout;
	// 	alarm_init(&timer->alarm, ALARM_BOOTTIME,
	// 		   idletimer_tg_alarmproc);
	// 	timer->alarm.data = timer;
	// 	tout = ktime_set(timeout, 0);
	// 	alarm_start_relative(&timer->alarm, tout);
	// } else {
		timer_setup(&info->timer->timer, idletimer_tg_expired, 0);
		mod_timer(&info->timer->timer,
			  msecs_to_jiffies(info->timer->timeout * 1000) + jiffies);
	// }

	return 0;

// out_free_attr:
// 	kfree(info->timer->attr.attr.name);
// out_free_timer:
// 	kfree(timer);
out:
	return ret;
}

static void reset_timer(struct mi_idletimer_tg * const info_timer,
			const __u32 info_timeout,
			/*struct sk_buff *skb*/int *puid)
{
	unsigned long now = jiffies;
	bool timer_prev;

	spin_lock_bh(&timestamp_lock);
	timer_prev = info_timer->active;
	info_timer->active = true;
	minet_dbg("Resetting timer %s\n", info_timer->name);
	/* timer_prev is used to guard overflow problem in time_before*/
	if (!timer_prev/* || time_before(info_timer->timer.expires, now)*/) {
		minet_dbg("Starting Checkentry timer (Expired, Jiffies): %lu, %lu\n",
			 info_timer->timer.expires, now);

		/* Stores the uid resposible for waking up the radio */
		// TODO found dead lock in sk callback lock
		// if (skb && (skb->sk)) {
		// 	info_timer->uid = from_kuid_munged(current_user_ns(),
		// 					   sock_i_uid(skb_to_full_sk(skb)));
		// }
		if (puid) {
			info_timer->uid = *puid;
		}

		minet_dbg("%s info_timer->work_pending:%s", __func__, (info_timer->work_pending ? "true" : "false"));
		/* checks if there is a pending inactive notification*/
		if (info_timer->work_pending)
			info_timer->delayed_timer_trigger = info_timer->last_modified_timer;
		else {
			info_timer->work_pending = true;
			schedule_work(&info_timer->work);
		}
	}

	info_timer->last_modified_timer = ktime_to_timespec64(ktime_get_boottime());
	mod_timer(&info_timer->timer, msecs_to_jiffies(info_timeout * 1000) + now);
	spin_unlock_bh(&timestamp_lock);
}

int mi_idletimer_tg_checkentry_v1(/*const */struct _mi_idletimer_tg_info *info)
{
	int ret;

	// check info
	if (info == NULL) {
		minet_err("%s NULL info", __func__);
		return -EINVAL;
	}
	// pr_debug("checkentry info %s\n", info->label);
	minet_dbg("checkentry info %s\n", info->label);

	ret = idletimer_tg_helper(info);
	if(ret < 0)
	{
		// pr_debug("checkentry helper return invalid\n");
		minet_err("checkentry helper return invalid");
		return -EINVAL;
	}

	// if (info->timer_type > XT_IDLETIMER_ALARM) {
	// 	pr_debug("invalid value for timer type\n");
	// 	return -EINVAL;
	// }

	if (info->send_nl_msg > 1) {
		// pr_debug("invalid value for send_nl_msg\n");
		minet_err("invalid value for send_nl_msg");
		return -EINVAL;
	}

	mutex_lock(&list_mutex);

	info->timer = __idletimer_tg_find_by_label(info->label);
	if (info->timer) {
		// if (info->timer->timer_type != info->timer_type) {
		// 	pr_debug("Adding/Replacing rule with same label and different timer type is not allowed\n");
		// 	mutex_unlock(&list_mutex);
		// 	return -EINVAL;
		// }

		info->timer->refcnt++;
		// TODO reconfigure timeout?
		// if (info->timer_type & XT_IDLETIMER_ALARM) {
		// 	/* calculate remaining expiry time */
		// 	ktime_t tout = alarm_expires_remaining(&info->timer->alarm);
		// 	struct timespec64 ktimespec = ktime_to_timespec64(tout);

		// 	if (ktimespec.tv_sec > 0) {
		// 		pr_debug("time_expiry_remaining %lld\n",
		// 			 ktimespec.tv_sec);
		// 		alarm_start_relative(&info->timer->alarm, tout);
		// 	}
		// } else {
			reset_timer(info->timer, info->timer->timeout, NULL);
		// }
		minet_dbg("increased refcnt of timer %s to %u\n",
			 info->timer->name, info->timer->refcnt);
	} else {
		ret = idletimer_tg_create_v1(info);
		if (ret < 0) {
			minet_dbg("failed to create timer\n");
			mutex_unlock(&list_mutex);
			return ret;
		}
	}

	mutex_unlock(&list_mutex);
	return 0;
}

/*
 * The actual xt_tables plugin.
 * TODO get uid from core if necessary?
 */
unsigned int mi_idletimer_tg_target_v1(/*struct sk_buff *skb*/int *puid,
					 /*const */struct mi_idletimer_tg* timer)
{
	// const struct idletimer_tg_info_v1 *info = par->targinfo;
	// remove unnecessary code: active and work will update in reset_timer with mutex locked
#if 0
	unsigned long now = jiffies;
#endif

	pr_debug("resetting timer %s, timeout period %u\n",
		 timer->name, timer->timeout);

	// if (info->timer->timer_type & XT_IDLETIMER_ALARM) {
	// 	ktime_t tout = ktime_set(info->timeout, 0);
	// 	alarm_start_relative(&info->timer->alarm, tout);
	// } else {
	// remove unnecessary code: active and work will update in reset_timer with mutex locked
	#if 0
		timer->active = true;

		if (time_before(timer->timer.expires, now)) {
			schedule_work(&timer->work);
			pr_debug("Starting timer %s (Expired, Jiffies): %lu, %lu\n",
				 timer->name, timer->timer.expires, now);
		}
	#endif

		/* TODO: Avoid modifying timers on each packet */
		reset_timer(timer, timer->timeout, /*skb*/puid);
	// }

	// return XT_CONTINUE;
	return 0;
}

void mi_idletimer_tg_destroy_v1(struct mi_idletimer_tg* timer)
{
	// const struct idletimer_tg_info_v1 *info = par->targinfo;

	// pr_debug("destroy targinfo %s\n", info->label);
	if (timer == NULL) {
		minet_err("%s NULL timer", __func__);
		return;
	}

	mutex_lock(&list_mutex);

	if (--timer->refcnt == 0) {
		// pr_debug("deleting timer %s\n", info->label);

		list_del(&timer->entry);
		// if (timer->timer_type & XT_IDLETIMER_ALARM) {
		// 	alarm_cancel(&timer->alarm);
		// } else {
			// 292a089d78d3e2f7944e60bb897c977785a321e3 : treewide: Convert del_timer*() to timer_shutdown*()
			// f571faf6e443b6011ccb585d57866177af1f643c : timers: Provide timer_shutdown[_sync]()
			// https://lore.kernel.org/all/20221123201625.314230270@linutronix.de/
			// timer_shutdown_sync(&timer->timer);
			// del_timer_sync(&timer->timer);
			// timer_shutdown_sync add in 6.2, refer to:
			// https://cdn.kernel.org/pub/linux/kernel/v6.x/ChangeLog-6.2
			// 0a1d4434db5f86c50018fe0aab299ac97dc15b76 : Merge tag 'timers-core-2022-12-10'
			// 292a089d78d3e2f7944e60bb897c977785a321e3 : treewide: Convert del_timer*() to timer_shutdown*()
			// android kernel gki release:
			// android14-6.1 -> android15-6.6
			// refer to: https://source.android.com/docs/core/architecture/kernel/gki-android15-6_6-release-builds?hl=zh-cn
			// >= 6.2 so at least android15-6.6
		#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 6, 0))
			timer_shutdown_sync(&timer->timer);
		#else
			del_timer_sync(&timer->timer);
		#endif
		// }
		// sysfs_remove_file(idletimer_tg_kobj, &info->timer->attr.attr);
		unregister_pm_notifier(&timer->pm_nb);
		cancel_work_sync(&timer->work);
		// kfree(info->timer->attr.attr.name);
		kfree(timer);
	} else {
		minet_dbg("decreased refcnt of timer %s to %u\n",
			 timer->name, timer->refcnt);
	}

	mutex_unlock(&list_mutex);
}

// dump api
int print_idletimer_info_safe(mi_idletimer_tg_info *info, char *buffer, int buffer_size)
{
	/**
	 * timeout: 10 + 1
	 * label: MAX_NAME_LEN + 1
	 * send_nl_msg: 3 + 1
	 * timer_type: 3 + 1
	 * iniface: IFNAMSIZ + 1
	 * iniface_mask: (4 + 1)* IFNAMSIZ + 2(for {})
	 * \0: 1
	 * e.g: "4294967295 label 255 255 wlan {0xff 0xff 0xff 0xff 
	 *       0xff 0xff 0xff 0xff 0xff 0xff 0xff 0xff 0xff 0xff 0xff 0xff }"
	 */
	#define _CONTENT_SIZE (11 + (MAX_NAME_LEN + 1) + 4 + 4 + (IFNAMSIZ + 1) + (4 + 1)* IFNAMSIZ + 2 + 1)
	char _content[_CONTENT_SIZE] = {0};
	char *content = _content;
	int size = _CONTENT_SIZE;
	int len = 0;
	int i;
	if (info == NULL) {
		minet_info("%s null info", __func__);
		return 0;
	}

	if (buffer != NULL && buffer_size >= size) {
		size = buffer_size;
		content = buffer;
	}

	len += snprintf(content + len, size - len, "%u ", info->timeout);
	len += snprintf(content + len, (MAX_NAME_LEN < size - len ? MAX_NAME_LEN : size - len), "%s", info->label);
	len += snprintf(content + len, size - len, " ");
	len += snprintf(content + len, size - len, "%u ", info->send_nl_msg);
	len += snprintf(content + len, size - len, "%u ", info->timer_type);
	len += snprintf(content + len, (IFNAMSIZ < size - len ? IFNAMSIZ : size - len), "%s", info->iniface);
	len += snprintf(content + len, size - len, " ");
	len += snprintf(content + len, size - len, "{");
	for (i = 0; i < IFNAMSIZ; i++) {
		len += snprintf(content + len, size - len, "0x%02x ", info->iniface_mask[i]);
	}
	len += snprintf(content + len, size - len, "}");
	content[size - 1] = '\0';
	minet_info("dump info{%s} size:%d len:%d", content, size, len);
	return len;
}