/*
*
*    Copyright 2019 - 2020 VeriSilicon Inc. All Rights Reserved.
*
*
*
*
 */

#ifndef _HANTRO_MUTEX_H_
#define _HANTRO_MUTEX_H_

#include "vsi_compiler.h"

#define PTHREADS
#if defined PTHREADS
#include <pthread.h>

typedef pthread_mutex_t _HANTROMutex;

static INLINE void _hantroInitMutex(_HANTROMutex *m) {
  pthread_mutex_init(m, NULL);
}

static INLINE void _hantroDestroyMutex(_HANTROMutex *m) {
  pthread_mutex_destroy(m);
}

static INLINE void _hantroLockMutex(_HANTROMutex *m) { pthread_mutex_lock(m); }

static INLINE void _hantroUnlockMutex(_HANTROMutex *m) {
  pthread_mutex_unlock(m);
}

#define _HANTRO_MUTEX_INITIALIZER PTHREAD_MUTEX_INITIALIZER
#define _HANTRO_DECLARE_MUTEX(m) _HANTROMutex m = _HANTRO_MUTEX_INITIALIZER

#else

typedef int _HANTROMutex;
static INLINE void _hantroInitMutex(_HANTROMutex *m) { (void)m; }
static INLINE void _hantroDestroyMutex(_HANTROMutex *m) { (void)m; }
static INLINE void _hantroLockMutex(_HANTROMutex *m) { (void)m; }
static INLINE void _hantroUnlockMutex(_HANTROMutex *m) { (void)m; }

#define _HANTRO_MUTEX_INITIALIZER 0
#define _HANTRO_DECLARE_MUTEX(m) _HANTROMutex m = _HANTRO_MUTEX_INITIALIZER

#endif

#endif
