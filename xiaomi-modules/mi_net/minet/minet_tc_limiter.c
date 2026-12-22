#include <linux/ip.h>
#include <net/ipv6.h>
#include <uapi/linux/netfilter_ipv4.h>
#include <linux/netfilter.h>
#include <net/netfilter/nf_conntrack.h>

// #include "minet_idletimer.h"
#include "minet_debug.h"
#include "minet_tc_limiter.h"
#include "minet_nl.h"

#define UNUSED(x) (void)(x)

#define INIT_TIMEOUT 3
#define TC_IDLETIMER_NAME "tc_high"
#define MAX_TC_LIST_NUM 512

typedef struct _tc_app_info {
	u8 type;
	u32 uid_aid;
	struct list_head head;
} tc_app_info;

typedef struct _tc_app_head {
	u32 cnt;
	rwlock_t lock;
	// tc_app_info
	struct list_head head;
} tc_app_head;


static tc_app_head m_tc_list;
static mi_idletimer_tg_info m_idletimer_info = {0};

// enable/disable config begin
atomic_t m_tc_enable = ATOMIC_INIT(TC_CONFIG_VERSION_DISABLE);

/**
 * tc limiter ct mark config
 * default value sync with TrafficController.cpp
 */
static u32 m_tc_mask = 0x30000000;
static u32 m_white_mark = 0x10000000;
static u32 m_black_mark = 0x20000000;

/**
 * android system uid definition
 */
// default value sync with AID_USER_OFFSET. user should set it in config
static u32 m_user_offset = 100000;
// default value sync with AID_APP_START. user should set it in config
static u32 m_app_start = 10000;
static inline bool __attribute__((unused)) is_system_uid(u32 uid) {
    // MIN_SYSTEM_UID is AID_ROOT == 0, so uint32_t is *always* >= 0
    // MAX_SYSTEM_UID is AID_NOBODY == 9999, while AID_APP_START == 10000
    return ((uid % m_user_offset) < m_app_start);
}

static inline int __attribute__((unused)) get_appid(u32 uid) {
    /*
     * A given app is guaranteed to have the same app ID in all the profiles in
     * which it is installed, and install permission is granted to app for all
     * user at install time so we only check the appId part of a request uid at
     * run time. See UserHandle#isSameApp for detail.
     */
    return (uid & 0xffffffff) % m_user_offset;  // == PER_USER_RANGE == 100000
}
// enable/disable config end

void tl_after_filter_in(struct sk_buff *skb, u32 uid) {
	struct list_head *p = NULL;
	struct list_head *n = NULL;
	tc_app_info *pos = NULL;
	const char *indev = NULL;
	u32 enable = (u32)atomic_read(&m_tc_enable);
	u32 appid = get_appid(uid);
	bool match_high = false;
	bool match_white = is_system_uid(uid);
	bool match_temp_white = false;
	bool match_black = false;
	unsigned long ret;

	if (enable == TC_CONFIG_VERSION_DISABLE) {
		minet_dbg("%s tc is disable", __func__);
		return;
	}

	if(skb == NULL || skb->dev == NULL) {
		return;
	}
	indev = skb->dev->name;
	if (indev == NULL) {
		return;
	}
	ret = mi_ifname_compare_aligned(indev, m_idletimer_info.iniface, m_idletimer_info.iniface_mask);
	if (ret != 0) {
		minet_dbg("%s indev:%s not match %s", __func__, indev, m_idletimer_info.iniface);
		return;
	}
	
	read_lock_bh(&m_tc_list.lock);
	if (!list_empty(&m_tc_list.head)) {
		list_for_each_safe(p, n, &m_tc_list.head) {
			pos = list_entry(p, tc_app_info, head);
			// check uid
			if (uid == pos->uid_aid) {
				minet_dbg("%s found same uid:%u", __func__, uid);
				match_high = (pos->type & TC_LIST_HIGH) != 0;
				match_temp_white = (pos->type & TC_LIST_TEMP_WHITE) != 0;
				match_white = (pos->type & TC_LIST_WHITE) != 0;
				match_black = (pos->type & TC_LIST_BLACK) != 0;
			}
			// check appid
			if (appid/*get_appid(uid)*/ == pos->uid_aid) {
				minet_dbg("%s found same appid:%u", __func__, uid);
				// match_white = (pos->type & TC_LIST_WHITE) != 0;
				// match_black = (pos->type & TC_LIST_BLACK) != 0;
			}
		}
	}
	read_unlock_bh(&m_tc_list.lock);
	if (match_high) {
		minet_dbg("%s match high", __func__);
		mi_idletimer_tg_target_v1(/*skb*/&uid, m_idletimer_info.timer);
	}
	if (match_white) {
		minet_dbg("%s match white", __func__);
	}
	if (match_temp_white) {
		minet_dbg("%s match temp white", __func__);
	}
	if (match_black) {
		minet_dbg("%s match black", __func__);
	}
	return;
}

static tc_app_info *create_new_app(tc_app_head *head)
{
	tc_app_info *tai;

	if (head == NULL) {
		minet_err("%s NULL", __func__);
		return NULL;
	}

	tai = kmalloc(sizeof(tc_app_info), GFP_ATOMIC);
	if (tai == NULL)
		return tai;
	memset(tai, 0, sizeof(tc_app_info));
	list_add_tail(&tai->head, &head->head);
	head->cnt ++;

	return tai;
}

int add_tc_app(u32/*uid_t*/ uid_aid, u8 type)
{
	struct list_head *p = NULL;
	struct list_head *n = NULL;
	tc_app_info *app_info = NULL;
	tc_app_info *pos = NULL;
	u8 old_type = 0;
	int ret = 0;

	write_lock_bh(&m_tc_list.lock);
	if (!list_empty(&m_tc_list.head)) {
		list_for_each_safe(p, n, &m_tc_list.head) {
			pos = list_entry(p, tc_app_info, head);
			if(uid_aid == pos->uid_aid) {
				old_type = pos->type;
				pos->type = old_type | type;
				minet_dbg("%s found same app:%u change type from 0x%x to 0x%x", __func__, uid_aid, old_type, pos->type);
				goto finish_add;
			}
		}
	}
	if (MAX_TC_LIST_NUM <= m_tc_list.cnt) {
		minet_err("%s tc list is full", __func__);
		ret = -1;
		goto finish_add;
	}
	app_info = create_new_app(&m_tc_list);
	if (app_info) {
		app_info->uid_aid = uid_aid;
		app_info->type = type;
		minet_dbg("%s add new app:%u type:0x%x", __func__, uid_aid, type);
	} else {
		minet_err("%s create new app failed", __func__);
		ret = -1;
		goto finish_add;
	}

finish_add:
	write_unlock_bh(&m_tc_list.lock);
	return ret;
}

static void destroy_app(tc_app_head *head, tc_app_info *info)
{
	if (head == NULL) {
		minet_err("%s NULL head", __func__);
		return;
	}
	if (info == NULL) {
		minet_err("%s NULL info", __func__);
		return;
	}

	list_del_init(&info->head);
	kfree(info);
	head->cnt --;
}

static int del_tc_app(u32/*uid_t*/ uid_aid, u8 type)
{
	struct list_head *p = NULL;
	struct list_head *n = NULL;
	tc_app_info *pos = NULL;
	u8 old_type = 0;
	int ret = 0;

	write_lock_bh(&m_tc_list.lock);
	if (!list_empty(&m_tc_list.head)) {
		list_for_each_safe(p, n, &m_tc_list.head) {
			pos = list_entry(p, tc_app_info, head);
			if(uid_aid == pos->uid_aid) {
				old_type = pos->type;
				pos->type = old_type & ~type;
				minet_dbg("%s found same app:%u change type from 0x%x to 0x%x", __func__, uid_aid, old_type, pos->type);
				if (pos->type == 0) {
					// remove from list
					destroy_app(&m_tc_list, pos);
					minet_dbg("%s remove app:%u", __func__, uid_aid);
				}
				goto finish_del;
			}
		}
	}

	minet_err("%s not found app:%u", __func__, uid_aid);
	ret = -1;

finish_del:
	write_unlock_bh(&m_tc_list.lock);
	return ret;
}

static void clear_tc_app(void)
{
	struct list_head *p = NULL;
	struct list_head *n = NULL;
	tc_app_info *pos = NULL;

	write_lock_bh(&m_tc_list.lock);
	if (!list_empty(&m_tc_list.head)) {
		list_for_each_safe(p, n, &m_tc_list.head) {
			pos = list_entry(p, tc_app_info, head);
			// remove from list
			destroy_app(&m_tc_list, pos);
		}
	}
	write_unlock_bh(&m_tc_list.lock);
	minet_info("%s clear all", __func__);

	return;
}

/**
 * for netlink interface
 */
int minet_set_tc_enable(void *arg, int len, struct genl_info *info)
{
	tc_set_config *tsc = NULL;
	tc_reply_common reply = {0};
	u32 enable = TC_CONFIG_VERSION_DISABLE;

	enable = (u32)atomic_read(&m_tc_enable);
	reply.version = enable;
	reply.payload_len = 0;

	if (arg == NULL) {
		minet_err("%s NULL", __func__);
		reply.error_code = TC_REPLY_INVALID_PARAM;
		goto finish_enable;
	}

	// check length
	minet_dbg("%s len:%d %zu %zu", __func__, len, sizeof(tc_set_config), NLMSG_SPACE(sizeof(tc_set_config)));
	if (len != sizeof(tc_set_config)) {
		minet_err("%s unexpected len:%d expected length:%zu", __func__, len, sizeof(tc_set_config));
		reply.error_code = TC_REPLY_INVALID_PARAM;
		goto finish_enable;
	}

	tsc = (tc_set_config *)arg;
	minet_dbg("%s version:%u", __func__, tsc->version);
	minet_dbg("%s mask:0x%0x white_mark:0x%0x black_mark:0x%0x aid_user_offset:%u aid_app_start:%u",
			__func__, tsc->mask, tsc->white_mark, tsc->black_mark, tsc->aid_user_offset, tsc->aid_app_start);

	// check param
	if (tsc->version > TC_CONFIG_VERSION_SUPPORT) {
		minet_err("%s unsupported version:%u max version:%u", __func__, tsc->version, TC_CONFIG_VERSION_SUPPORT);
		reply.error_code = TC_REPLY_INVALID_PARAM;
		goto finish_enable;
	}

	if (enable == TC_CONFIG_VERSION_DISABLE && tsc->version != TC_CONFIG_VERSION_DISABLE) {
		// switch on
		m_tc_mask = tsc->mask;
		m_white_mark = tsc->white_mark;
		m_black_mark = tsc->black_mark;
		m_user_offset = tsc->aid_user_offset;
		m_app_start = tsc->aid_app_start;
		atomic_set(&m_tc_enable, tsc->version);
		reply.version = tsc->version;
		// reset timer
		mi_idletimer_tg_target_v1(NULL, m_idletimer_info.timer);
		minet_info("%s switch on", __func__);
	}
	else if (tsc->version == TC_CONFIG_VERSION_DISABLE) {
		// switch off
		if (enable != TC_CONFIG_VERSION_DISABLE) {
			atomic_set(&m_tc_enable, TC_CONFIG_VERSION_DISABLE);
			reply.version = tsc->version;
			minet_info("%s switch off", __func__);
		} else {
			minet_info("%s already off", __func__);
		}
	} else {
		minet_err("%s already enable version:%u can not enable version:%u", __func__, enable, tsc->version);
		reply.error_code = TC_REPLY_REENABLE;
		goto finish_enable;
	}

	// return 0;
finish_enable:
	return minet_nl_reply(&reply, sizeof(tc_reply_common), info, MINET_CMD_TC_REPLY, MINET_ATTR_COMMON);
}

int minet_set_tc_list(void *arg, int len, struct genl_info *info)
{
	tc_set_app *tsa = NULL;
	UNUSED(info);

	if (arg == NULL) {
		minet_err("%s NULL", __func__);
		return -1;
	}

	// check length
	minet_dbg("%s len:%d %zu %zu", __func__, len, sizeof(tc_set_app), NLMSG_SPACE(sizeof(tc_set_app)));
	if (len != sizeof(tc_set_app)) {
		minet_err("%s unexpected len:%d expected length:%zu", __func__, len, sizeof(tc_set_app));
		return -1;
	}

	tsa = (tc_set_app *)arg;
	minet_dbg("%s type:%u opt:%u uid_aid:%u", __func__, tsa->type, tsa->opt, tsa->uid_aid);
	if (tsa->type & ~TC_LIST_MASK) {
		minet_err("%s invalid type:%d", __func__, tsa->type);
		return -1;
	}

	if (tsa->opt == TC_LIST_OPT_ADD) {
		minet_dbg("%s add %d", __func__, tsa->uid_aid);
		return add_tc_app(tsa->uid_aid, tsa->type);
	} else if (tsa->opt == TC_LIST_OPT_REMOVE) {
		minet_dbg("%s del %d", __func__, tsa->uid_aid);
		return del_tc_app(tsa->uid_aid, tsa->type);
	} else if (tsa->opt == TC_LIST_OPT_CLEAR) {
		minet_dbg("%s clear", __func__);
		clear_tc_app();
	} else {
		minet_err("%s invalid opt:%d", __func__, tsa->opt);
		return -1;
	}

	return 0;
}

int minet_dump_tc_list(void *arg, int len, struct genl_info *info)
{
	struct list_head *p = NULL;
	struct list_head *n = NULL;
	tc_app_info *pos = NULL;
	static bool dumping = false;
	int ret = 0;
	int dump_cnt = 0;
	tc_dump_config config = {0};
	tc_dump_app_list *app_list = NULL;
	u8 *p_app_list = NULL;
	size_t app_list_len = 0;
	size_t fill_list_len = 0;

	if (dumping) {
		minet_info("%s already dumping", __func__);
		goto dump_return;
	}
	dumping = true;
	minet_info("MINET TC MODULE DUMP");
	// config
	config.version = atomic_read(&m_tc_enable);
	minet_info("tc_enable:%u", config.version);
	config.mask = m_tc_mask;
	config.white_mark = m_white_mark;
	config.black_mark = m_black_mark;
	config.aid_user_offset = m_user_offset;
	config.aid_app_start = m_app_start;
	config.max_version = TC_CONFIG_VERSION_SUPPORT;
	minet_info("tc_mask:0x%0x white_mark:0x%0x black_mark:0x%0x aid_user_offset:%u aid_app_start:%u max_ver:%u",
			config.mask, config.white_mark, config.black_mark, config.aid_user_offset, config.aid_app_start, config.max_version);
	dump_cnt++;
	// idletimer
	config.timeout = m_idletimer_info.timeout;
	memcpy(config.label, m_idletimer_info.label, MAX_NAME_LEN);
	memcpy(config.iniface, m_idletimer_info.iniface, IFNAMSIZ);
	memcpy(config.iniface_mask, m_idletimer_info.iniface_mask, IFNAMSIZ);
	print_idletimer_info_safe(&m_idletimer_info, NULL, 0);
	dump_cnt++;
	// tc list
	read_lock_bh(&m_tc_list.lock);
	// TC_DUMP_APP_LIST_VERSION
	app_list_len = sizeof(tc_dump_app_list) + (sizeof(u32) + sizeof(u8)) * m_tc_list.cnt;
	fill_list_len = app_list_len;
	minet_dbg("app_list_len:%zu", app_list_len);
	app_list = kzalloc(app_list_len, GFP_ATOMIC);
	if (app_list == NULL) {
		minet_err("%s alloc app_list failed", __func__);
		app_list_len = 0;
		fill_list_len = 0;
	}
	else {
		app_list->ver = TC_DUMP_APP_LIST_VERSION;
		app_list->count = m_tc_list.cnt;
		p_app_list = (u8 *)(app_list + 1);
		app_list_len -= sizeof(tc_dump_app_list);
		minet_dbg("check app_list:%p p_app_list:%p app_list_len:%zu", app_list, p_app_list, app_list_len);
		dump_cnt++;
	}
	minet_info("m_tc_list.cnt:%u", m_tc_list.cnt);
	if (!list_empty(&m_tc_list.head)) {
		list_for_each_safe(p, n, &m_tc_list.head) {
			pos = list_entry(p, tc_app_info, head);
			minet_info("uid_aid:%u type:0x%0x", pos->uid_aid, pos->type);
			if (p_app_list && app_list_len >= sizeof(u32)) {
				memcpy(p_app_list, &pos->uid_aid, sizeof(u32));
				p_app_list += sizeof(u32);
				app_list_len -= sizeof(u32);
			}
			if (p_app_list && app_list_len >= sizeof(u8)) {
				memcpy(p_app_list, &pos->type, sizeof(u8));
				p_app_list += sizeof(u8);
				app_list_len -= sizeof(u8);
			}
		}
	}
	minet_dbg("last app_list:%p p_app_list:%p app_list_len:%zu", app_list, p_app_list, app_list_len);
	read_unlock_bh(&m_tc_list.lock);
	// return dump info to user
	minet_info("MINET TC MODULE DUMP modules count:%d END", dump_cnt);
	// reply config
	ret = minet_nl_reply(&config, sizeof(tc_dump_config), info, MINET_CMD_TC_REPLY, MINET_ATTR_DUMP_TC_CONFIG);
	if (ret) {
		minet_err("%s reply config failed", __func__);
	}
	if (app_list && app_list_len == 0) {
		// reply app_list
		ret = minet_nl_reply(app_list, fill_list_len, info, MINET_CMD_TC_REPLY, MINET_ATTR_DUMP_TC_LIST);
		if (ret) {
			minet_err("%s reply applist failed", __func__);
		}
	}
	ret = minet_nl_reply(&dump_cnt, sizeof(int), info, MINET_CMD_TC_REPLY, MINET_ATTR_DUMP_END);
	if (ret) {
		minet_err("%s reply applist failed", __func__);
	}
	dumping = false;
dump_return:
	// print_idletimer_info_safe(&m_idletimer_info, NULL, 0);
	// read_lock_bh(&m_tc_list.lock);
	// read_unlock_bh(&m_tc_list.lock);
	if (app_list) {
		kfree(app_list);
	}
	return 0;
}

/**
 * module init/exit
 */
int __init minet_tc_limiter_init(void) {
	int ret = 0;

	// init tc_list
	rwlock_init(&m_tc_list.lock);
	INIT_LIST_HEAD(&m_tc_list.head);
	// init idletimer
	m_idletimer_info.timeout = INIT_TIMEOUT;
	strncpy(m_idletimer_info.label, TC_IDLETIMER_NAME, MAX_NAME_LEN);
	m_idletimer_info.send_nl_msg = 1;
	m_idletimer_info.timer_type = 0;
	strncpy(m_idletimer_info.iniface, "wlan0", IFNAMSIZ);
	m_idletimer_info.iniface_mask[0] = 0xff;
	m_idletimer_info.iniface_mask[1] = 0xff;
	m_idletimer_info.iniface_mask[2] = 0xff;
	m_idletimer_info.iniface_mask[3] = 0xff;
	m_idletimer_info.iniface_mask[4] = 0xff;
	m_idletimer_info.iniface_mask[5] = 0xff;// only wlan0
	if (mi_idletimer_tg_checkentry_v1(&m_idletimer_info)) {
		minet_err("%s checkentry failed", __func__);
		ret = -1;
		goto idletimer_err;
	}

idletimer_err:
	return ret;
}

void minet_tc_limiter_finit(void) {
	clear_tc_app();
	mi_idletimer_tg_destroy_v1(m_idletimer_info.timer);
}