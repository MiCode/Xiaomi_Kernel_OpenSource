// MIUI ADD: Power_ProcessFreeze
/*
 * Copyright (c) Xiaomi Technologies Co., Ltd. 2020. All rights reserved.
 *
 * File name: oem_binder.c
 * Description: millet-binder-driver
 * Author: guchao1@xiaomi.com
 * Version: 1.0
 * Date:  2020/9/9
 */
#define pr_fmt(fmt) "millet_millet-binder: " fmt

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/freezer.h>
#include <linux/ktime.h>
#include <linux/hrtimer.h>
#include <linux/proc_fs.h>
#include <linux/sched.h>
#include "millet.h"
#include "binder_oem.h"

extern int millet_sendmsg(enum MILLET_TYPE type, struct task_struct *t,
		struct millet_data *data);
extern int millet_sendto_user(struct task_struct *tsk,
		struct millet_data *data, struct millet_sock *sk);
extern int register_millet_hook(int type, recv_hook recv_from, send_hook send_to,
		init_hook init);
extern int init_millet_subsystem(int type);
extern int frozen_uid_min;
extern void query_binder_app_stat(int uid);
extern void oem_register_binder_hook(struct oem_binder_hook *set);
extern int reset_isfrozen(int uid, int pid, int found, struct binder_proc *proc);
extern int find_and_clear_piduid(uid_t uid, struct task_struct *tsk, uid_t dstuid);
extern unsigned int millet_binder_switch;
extern int freezebinder_enable;
extern int millet_debug;

static void
__binder_sendto(struct millet_data *data, struct task_struct *dst,
		struct task_struct *src, int caller_tid, bool oneway, int code);

static void
mi_binder_reply_hook(struct task_struct *dst, struct task_struct *src,
		int caller_tid, bool oneway, int code)
{
	struct millet_data data;

	if (unlikely(!dst))
		return;

	get_task_struct(dst);
	if (task_uid(dst).val > frozen_uid_min) {
		put_task_struct(dst);
		return;
	}

	memset(&data, 0, sizeof(struct millet_data));
	data.pri[0] =  BINDER_REPLY;

	get_task_struct(src);
	__binder_sendto(&data, dst, src, caller_tid, oneway, code);
	put_task_struct(src);
	put_task_struct(dst);
}

static bool
is_valid_task_struct(struct task_struct *task) {
	return task != NULL && task_stack_page(task) != NULL && refcount_read(&task->usage) > 0;
}

static void
mi_binder_trans_hook(struct task_struct *dst, struct task_struct *src,
		int caller_tid, bool oneway, int code, struct binder_proc *target_proc)
{
	struct millet_data data;
	int found = 0;
	int is_frozen = false;
	if (unlikely(!dst) || !is_valid_task_struct(dst))
		return;

	get_task_struct(dst);
	if ((task_uid(dst).val <= frozen_uid_min)
			|| (dst->pid == src->pid)) {
		put_task_struct(dst);
		return;
	}
	get_task_struct(src);
	if (!frozen_task_group(dst) && (READ_ONCE(dst->__state) & TASK_FROZEN))
		pr_err("binder_trans_hook dst=%d srcpid=%d\n", task_uid(dst).val,
                       src->pid);
	if (freezebinder_enable == 1 && !oneway && frozen_task_group(dst)) {
		found = find_and_clear_piduid(task_uid(src).val, src, task_uid(dst).val);
		is_frozen = reset_isfrozen(task_uid(src).val, dst->pid, found, target_proc);
		if (found) {
			if (millet_debug && is_frozen == 1)
				pr_err("binder_trans_hook dst=%d srcpid=%d no is_frozen\n", task_uid(dst).val,
                       src->pid);
		}
	}
	memset(&data, 0, sizeof(struct millet_data));
	data.pri[0] =  BINDER_TRANS;
	if ((found && is_frozen == 1) || is_frozen == 2)
		data.pri[0] = BINDER_TRANS_NO_FREEZEBINDER;

	__binder_sendto(&data, dst, src, caller_tid, oneway, code);
	put_task_struct(src);
	put_task_struct(dst);
}

static void
mi_binder_wait4_hook(struct task_struct *dst, struct task_struct *src,
			int caller_tid, bool oneway, int code)
{
	struct millet_data data;

	if (unlikely(!dst))
		return;

	get_task_struct(dst);
	if ((task_uid(dst).val > frozen_uid_min)
			|| (dst->pid == src->pid)) {
		put_task_struct(dst);
		return;
	}

	memset(&data, 0, sizeof(struct millet_data));
	data.pri[0] =  BINDER_THREAD_HAS_WORK;

	get_task_struct(src);
	__binder_sendto(&data, dst, src, caller_tid, oneway, code);
	put_task_struct(src);
	put_task_struct(dst);
}

static void
mi_binder_overflow_hook(struct task_struct *dst, struct task_struct *src,
		int caller_tid, bool oneway, int code)
{
	struct millet_data data;

	if (unlikely(!dst))
		return;

	get_task_struct(dst);
	memset(&data, 0, sizeof(struct millet_data));
	data.pri[0] =  BINDER_BUFF_WARN;
	get_task_struct(src);
	__binder_sendto(&data, dst, src, caller_tid, oneway, code);
	put_task_struct(src);
	put_task_struct(dst);
}


static void
__binder_sendto(struct millet_data *data, struct task_struct *dst,
		struct task_struct *src, int caller_tid, bool oneway, int code)
{
	data->mod.k_priv.binder.trans.src_task = src;
	data->mod.k_priv.binder.trans.caller_tid = caller_tid;
	data->mod.k_priv.binder.trans.dst_task = dst;
	data->mod.k_priv.binder.trans.tf_oneway = oneway;
	data->mod.k_priv.binder.trans.code = code;
	millet_sendmsg(BINDER_TYPE, dst, data);
}

static void
mi_query_binder_st_hook(int uid, struct task_struct *tsk, int tid, int pid,
		enum BINDER_STAT reason)
{
	struct millet_data data;
	memset(&data, 0, sizeof(struct millet_data));

	data.uid = uid;
	data.mod.k_priv.binder.stat.task = tsk;
	data.mod.k_priv.binder.stat.tid = tid;
	data.mod.k_priv.binder.stat.pid = pid;
	data.mod.k_priv.binder.stat.reason = reason;
	millet_sendmsg(BINDER_ST_TYPE, tsk, &data);
}

static int binder_sendmsg(struct task_struct *tsk,
		struct millet_data *data, struct millet_sock *sk)
{
	int ret = 0;
	int found;
	struct task_struct *src_task;
	struct task_struct *dst_task;
	if (!sk || !data || !tsk) {
		pr_err("%s input invalid\n", __FUNCTION__);
		return RET_ERR;
	}

	data->msg_type = MSG_TO_USER;
	data->owner = BINDER_TYPE;
	src_task = (struct task_struct *)data->mod.k_priv.binder.trans.src_task;
	data->mod.k_priv.binder.trans.caller_pid = task_pid_nr(src_task);
	data->mod.k_priv.binder.trans.caller_uid = task_uid(src_task).val;
	dst_task = (struct task_struct *)data->mod.k_priv.binder.trans.dst_task;
	data->mod.k_priv.binder.trans.dst_pid = task_pid_nr(dst_task);
	data->uid = task_uid(dst_task).val;
	if (frozen_task_group(tsk)) {
		if (freezebinder_enable == 0 || data->pri[0] == BINDER_BUFF_WARN || data->pri[0] == BINDER_TRANS_NO_FREEZEBINDER) {
			ret = millet_sendto_user(tsk, data, sk);
		} else {
			found = find_and_clear_piduid(data->mod.k_priv.binder.trans.caller_uid, src_task, data->uid);
			if (found == 0)
				data->pri[0] = MAGIC_FREEZE_BINDER + data->pri[0];
			if (millet_debug)
				pr_err("bindersend found=%d srcuid=%d srcpid=%d uid=%d oneway=%d\n",
                                       found, task_uid(src_task).val, task_pid_nr(src_task),
                                       data->uid, data->mod.k_priv.binder.trans.tf_oneway);
			if (found || !data->mod.k_priv.binder.trans.tf_oneway)
				ret = millet_sendto_user(tsk, data, sk);
		}
	}
	return ret;
}

static void binder_init_millet(struct millet_sock *sk)
{
	if (sk) {
		sk->mod[BINDER_TYPE].monitor = BINDER_TYPE;
		atomic_set(&sk->mod[BINDER_TYPE].has_init, 1);
	}
}
static int binder_st_sendmsg(struct task_struct *tsk,
		struct millet_data *data, struct millet_sock *sk)

{
	int ret = RET_OK;
	struct task_struct *task_node;

	if (!sk || !data || !tsk) {
		pr_err("%s input invalid\n", __FUNCTION__);
		return RET_ERR;
	}

	task_node = (struct task_struct *)(data->mod.k_priv.binder.stat.task);
	data->msg_type = MSG_TO_USER;
	data->owner = BINDER_ST_TYPE;
	//data->uid = task_uid(task_node).val;
	ret = millet_sendto_user(tsk, data, sk);

	return ret;
}

static void binder_st_init_millet(struct millet_sock *sk)
{
	if (sk) {
		sk->mod[BINDER_ST_TYPE].monitor = BINDER_TYPE;
		atomic_set(&sk->mod[BINDER_ST_TYPE].has_init, 1);
	}
}

static void binder_recv_hook(void *data, unsigned int len)
{
	struct millet_userconf *payload = (struct millet_userconf *)data;
	int uid = payload->mod.u_priv.binder_st.uid;

	query_binder_app_stat(uid);
}

static void get_oem_binder_hook(struct oem_binder_hook *set)
{
	set->oem_wahead_thresh = WARN_AHEAD_MSGS;
	set->oem_wahead_space = WARN_AHEAD_SPACE;
	set->oem_reply_hook = mi_binder_reply_hook;
	set->oem_trans_hook = mi_binder_trans_hook;
	set->oem_wait4_hook = mi_binder_wait4_hook;
	set->oem_query_st_hook = mi_query_binder_st_hook;
	set->oem_buf_overflow_hook = mi_binder_overflow_hook;
}

static int __init init_millet_binder_drv(void)
{
	struct oem_binder_hook oem_set;

	pr_err("enter init_millet_binder_drv func!\n");


	get_oem_binder_hook(&oem_set);
	oem_register_binder_hook(&oem_set);
	register_millet_hook(BINDER_TYPE, NULL,
			binder_sendmsg, binder_init_millet);
	init_millet_subsystem(BINDER_TYPE);
	register_millet_hook(BINDER_ST_TYPE, binder_recv_hook,
			binder_st_sendmsg, binder_st_init_millet);
	init_millet_subsystem(BINDER_ST_TYPE);
	return 0;
}

module_init(init_millet_binder_drv);

MODULE_LICENSE("GPL");
// END Power_ProcessFreeze
