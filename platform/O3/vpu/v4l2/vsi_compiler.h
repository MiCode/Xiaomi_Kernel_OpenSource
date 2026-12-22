/*
*
*    Copyright 2019 - 2020 VeriSilicon Inc. All Rights Reserved.
*
*
*
*
 */

#ifndef _VSI_COMPILER_H_
#define _VSI_COMPILER_H_

#if defined(__GNUC__)
#ifndef INLINE
#define INLINE __inline__
#endif
#elif (__STDC_VERSION__ >= 199901L)
#ifndef INLINE
#define INLINE inline
#endif
#else
#ifndef INLINE
#define INLINE
#endif
#endif

#if defined(__GNUC__)
#define DLL_HIDDEN __attribute__((visibility("hidden")))
#define DLL_EXPORT __attribute__((visibility("default")))
#else
#define DLL_HIDDEN
#define DLL_EXPORT
#endif

#endif
