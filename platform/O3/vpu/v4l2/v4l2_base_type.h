/*
*
*    Copyright 2019 - 2020 VeriSilicon Inc. All Rights Reserved.
*
*
*
*
 */

#ifndef V4L2_BASE_TYPE_H
#define V4L2_BASE_TYPE_H

#ifndef V4L2_DRIVER
#include <stdint.h>
#include <stdio.h>
#ifndef NDEBUG
#include <assert.h>
#endif
#endif

#if 0
typedef int8_t    i8;
typedef uint8_t   u8;
typedef int16_t   i16;
typedef uint16_t  u16;
typedef int32_t   i32;
typedef uint32_t  u32;
typedef int64_t   i64;
typedef uint64_t  u64;
typedef size_t    ptr_t;

typedef       short               Short;
typedef       int                 Int;
typedef       unsigned int        UInt;
#endif

typedef long long unsigned int vpu_addr_t;

#ifndef INLINE
#define INLINE inline
#endif

#ifndef NULL
#ifdef __cplusplus
#define NULL 0
#else
#define NULL ((void *)0)
#endif
#endif

#ifndef ASSERT
#ifndef NDEBUG
#define ASSERT(x) assert(x)
#else
#define ASSERT(x)
#endif
#endif

#endif
