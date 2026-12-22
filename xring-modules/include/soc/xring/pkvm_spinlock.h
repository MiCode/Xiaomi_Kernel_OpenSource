/* SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Copyright (C) 2025 XiaoMi, Inc.
 * Description: EL2 spinlock module
 * Create time: 2025-07-21
 */
#ifndef __XKIP_SPINLOCK_H
#define __XKIP_SPINLOCK_H
#include <asm/kvm_pkvm_module.h>

struct hyp_spinlock {
	u32 owner;
	u32 next;
} __aligned(8);

#define SPINLOCK_INIT ((struct hyp_spinlock) { 0, 0 })

static inline void hyp_spinlock_init(struct hyp_spinlock *lock)
{
	lock->owner = 0;
	lock->next = 0;
}

static inline void hyp_spin_lock(struct hyp_spinlock *lock)
{
	u32 owner;
	u32 next;
	u32 temp;

	(void)lock;
	__asm__ volatile("prfm	pstl1strm, %3\n"
			 /* atomically increment the next ticket. */
			 "1:\n"
			 /* assign lock->next to next */
			 "ldaxr	%w0, %3\n"
			 /* assign next + 1 to owner */
			 "add	%w1, %w0, 1\n"
			 /* assign owner to lock->next, operation result is saved to temp */
			 "stxr	%w2, %w1, %3\n"
			 /* check temp is 0 or not */
			 "cbnz	%w2, 1b\n"
			 /* wait for your turn */
			 "2:\n"
			 /* assign lock->owner to owner */
			 "ldar	%w1, %4\n"
			 /* check the next is equal to owner or not */
			 "cmp	%w0, %w1\n"
			 "b.eq	3f\n"
			 /* spin on the owner. */
			 "wfe\n"
			 "b 2b\n"
			 /* we got the lock. Critical section starts here. */
			 "3:\n"
			 : "=&r"(next), "=&r"(owner), "=&r"(temp)
			 : "Q"(lock->next), "Q"(lock->owner)
			 : "memory");
}

static inline void hyp_spin_unlock(struct hyp_spinlock *lock)
{
	u32 temp;

	__asm__ volatile("ldr	%w0, %1\n"
			 "add	%w0, %w0, 1\n"
			 /*
			  * increment lock's owner with release semantics. This triggers an
			  * event which wakes up other threads waiting on a lock.
			  */
			 "stlr	%w0, %1\n"
			 "dsb	ish\n"
			 "sev\n"
			 : "=&r"(temp)
			 : "Q"(lock->owner)
			 : "memory");
}

#endif
