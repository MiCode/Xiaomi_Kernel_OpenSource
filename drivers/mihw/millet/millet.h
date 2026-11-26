// MIUI ADD: Power_ProcessFreeze
#ifndef MILLET_H
#define MILLET_H

#include <linux/freezer.h>
#include <net/sock.h>
#include <linux/proc_fs.h>
#include <linux/sched.h>
#include "uapi/millet.h"
#include <linux/cgroup.h>
#include <linux/hashtable.h>
#include <linux/seq_file.h>

#define RET_OK 0
#define RET_ERR -1
#define WARN_AHEAD_MSGS		3
#define RESERVE_ORDER		17
#define WARN_AHEAD_SPACE	(1 << RESERVE_ORDER)
#define CHECK_BUFFER_DETAIL_SAPCE   (1 << 16)
#define LARGE_BUFFER_THRESHOLD      (1 << 15)
#define BUFFER_CHECK_INTERVAL_MS    5000
#define MAGIC_FREEZE_BINDER 111

#define MAX_REC_BLACK_UID 10

struct millet_uid_entry {
	uid_t uid;
	struct hlist_node node;
};

#define DEFINE_MILLET_UID_HASH_OPS(name, hashtable, lock)               \
int name##_add(uid_t uid)                                               \
{                                                                       \
	struct millet_uid_entry *entry, *new_entry;                     \
	unsigned long flags;                                            \
	int ret = 0;                                                    \
                                                                        \
	if (!uid)                                                       \
		return -EINVAL;                                         \
                                                                        \
	spin_lock_irqsave(&(lock), flags);                              \
	hash_for_each_possible(hashtable, entry, node, uid) {           \
		if (entry->uid == uid) {                                \
			spin_unlock_irqrestore(&(lock), flags);         \
			return 0;                                       \
		}                                                       \
	}                                                               \
	spin_unlock_irqrestore(&(lock), flags);                         \
	new_entry = kmalloc(sizeof(*new_entry), GFP_KERNEL);            \
	if (!new_entry)                                                 \
		return -ENOMEM;                                         \
                                                                        \
	new_entry->uid = uid;                                           \
	spin_lock_irqsave(&(lock), flags);                              \
	hash_add(hashtable, &new_entry->node, uid);                     \
	spin_unlock_irqrestore(&(lock), flags);                         \
	return ret;                                                     \
}                                                                       \
                                                                        \
int name##_del(uid_t uid)                                               \
{                                                                       \
	struct millet_uid_entry *entry;                                 \
	unsigned long flags;                                            \
	int ret = -ENOENT;                                              \
                                                                        \
	spin_lock_irqsave(&(lock), flags);                              \
	hash_for_each_possible(hashtable, entry, node, uid) {           \
		if (entry->uid == uid) {                                \
			hash_del(&entry->node);                         \
			ret = 0;                                        \
			break;                                          \
		}                                                       \
	}                                                               \
	spin_unlock_irqrestore(&(lock), flags);                         \
	if (ret == 0) {                                                 \
		kfree(entry);                                           \
	}                                                               \
	return ret;                                                     \
}                                                                       \
                                                                        \
int name##_find(uid_t uid)                                              \
{                                                                       \
	struct millet_uid_entry *entry;                                 \
	unsigned long flags;                                            \
                                                                        \
	if (!uid)                                                       \
		return 0;                                               \
                                                                        \
	spin_lock_irqsave(&(lock), flags);                              \
	hash_for_each_possible(hashtable, entry, node, uid) {           \
		if (entry->uid == uid) {                                \
			spin_unlock_irqrestore(&(lock), flags);         \
			return 1;                                       \
		}                                                       \
	}                                                               \
	spin_unlock_irqrestore(&(lock), flags);                         \
	return 0;                                                       \
}                                                                       \
                                                                        \
int name##_find_and_clear(uid_t uid)                                    \
{                                                                       \
	struct millet_uid_entry *entry;                                 \
	unsigned long flags;                                            \
	int ret = 0;                                                    \
                                                                        \
	if (!uid)                                                       \
		return 0;                                               \
                                                                        \
	spin_lock_irqsave(&(lock), flags);                              \
	hash_for_each_possible(hashtable, entry, node, uid) {           \
		if (entry->uid == uid) {                                \
			hash_del(&entry->node);                         \
			ret = 1;                                        \
			break;                                          \
		}                                                       \
	}                                                               \
	spin_unlock_irqrestore(&(lock), flags);                         \
	if (ret) {                                                      \
		kfree(entry);                                           \
	}                                                               \
	return ret;                                                     \
}                                                                       \
                                                                        \
void name##_clear(void)                                                 \
{                                                                       \
	struct millet_uid_entry *entry;                                 \
	struct hlist_node *tmp;                                         \
	HLIST_HEAD(gc_list);                                            \
	unsigned long flags;                                            \
	int bkt;                                                        \
                                                                        \
	spin_lock_irqsave(&(lock), flags);                              \
	hash_for_each_safe(hashtable, bkt, tmp, entry, node) {          \
		hash_del(&entry->node);                                 \
		hlist_add_head(&entry->node, &gc_list);                 \
	}                                                               \
	spin_unlock_irqrestore(&(lock), flags);                         \
                                                                        \
	hlist_for_each_entry_safe(entry, tmp, &gc_list, node) {         \
		hlist_del(&entry->node);                                \
		kfree(entry);                                           \
	}                                                               \
}                                                                       \
                                                                        \
void name##_show(struct seq_file *m, char *sep)                         \
{                                                                       \
	struct millet_uid_entry *entry;                                 \
	unsigned long flags;                                            \
	int bkt;                                                        \
	uid_t uids[128];                                                \
	int count = 0;                                                  \
	int i;                                                          \
                                                                        \
	spin_lock_irqsave(&(lock), flags);                              \
	hash_for_each(hashtable, bkt, entry, node) {                    \
		if (count < ARRAY_SIZE(uids))                           \
			uids[count++] = entry->uid;                     \
	}                                                               \
	spin_unlock_irqrestore(&(lock), flags);                         \
                                                                        \
	for (i = 0; i < count; i++)                                     \
		seq_printf(m, "%d%s", (int)uids[i], sep);               \
}

int core_uid_hash_add(uid_t uid);
int core_uid_hash_del(uid_t uid);
int core_uid_hash_find(uid_t uid);
int core_uid_hash_find_and_clear(uid_t uid);
void core_uid_hash_clear(void);
void core_uid_hash_show(struct seq_file *m, char *sep);

int uid_rec_hash_add(uid_t uid);
int uid_rec_hash_del(uid_t uid);
int uid_rec_hash_find(uid_t uid);
int uid_rec_hash_find_and_clear(uid_t uid);
void uid_rec_hash_clear(void);
void uid_rec_hash_show(struct seq_file *m, char *sep);

struct millet_sock;
typedef void (*recv_hook)(void *data, unsigned int len);
typedef int (*send_hook)(struct task_struct *tsk,
		struct millet_data *data, struct millet_sock *sk);
typedef void (*init_hook)(struct millet_sock *sk);

struct millet_sock {
	struct sock *sock;

	struct mod_info {
		int id;
		enum MILLET_TYPE monitor;
		atomic_t port;
		atomic_t loop_init;
		recv_hook recv_from;
		send_hook send_to;
		init_hook init;
		spinlock_t lock;
		struct {
			u64 send_suc;
			u64 send_fail;
			u64 runtime;
		} stat;
		char name[NAME_MAXLEN];
		void *priv;
		atomic_t has_init;
	} mod[MILLET_TYPES_NUM];
};

static inline bool cgroup_task_freeze(struct task_struct *task)
{
	bool ret;
	if (task->flags & PF_KTHREAD)
		return false;
	rcu_read_lock();
	ret = test_bit(CGRP_FREEZE, &task_dfl_cgroup(task)->flags);
	rcu_read_unlock();
	return ret;
}
static inline int frozen_task_group(struct task_struct *task)
{
	return (freezing(task) || cgroup_task_freeze(task) || cgroup_task_frozen(task));
}
#endif
// END Power_ProcessFreeze
