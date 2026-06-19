//------------------------------------------------------------------------------
// @file
// EFI Platform definitions
//
// Copyright (c) 2025-2026, DTI Technologies s.r.o. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//------------------------------------------------------------------------------
#ifndef _H_EFI_PLATFORM_DEFS
#define _H_EFI_PLATFORM_DEFS
//------------------------------------------------------------------------------

#if defined(__clang__)
#define COMPILER_CLANG
#elif defined(__GNUC__) || defined(__GNUG__)
#define COMPILER_GCC
#elif defined(_MSC_VER)
#define COMPILER_MSC
#define COMPILER_MSVC
#else
#error "Compiler detection failed!"
#endif

#if defined(COMPILER_MSVC)
#include <stdint.h>
#include <intrin.h>
#elif defined(COMPILER_GCC)
#include <stdint.h>
#include <stddef.h>
#include <stdarg.h>
#endif

#ifndef UNREFERENCED_PARAMETER
#define UNREFERENCED_PARAMETER(P) (P)
#endif

#if defined(COMPILER_CLANG) || defined(COMPILER_GCC)
#define DEPRECATED(func) func __attribute__ ((deprecated))
#elif defined(COMPILER_MSVC)
#define DEPRECATED(func) __declspec(deprecated) func
#else
#pragma message("WARNING: You need to implement DEPRECATED for this compiler")
#define DEPRECATED(func) func
#endif

#ifdef COMPILER_MSVC
#define __PRETTY_FUNCTION__ __FUNCSIG__
#endif

#if defined(COMPILER_GCC)
#ifndef asm_volatile_goto
#define asm_volatile_goto(x...)	do { asm goto(x); asm (""); } while (0)
#endif
#endif

#if defined(__sparc__)
#define ALIGNMENT_STRICT
#endif

#if defined(__x86_64__) || defined(_M_IA64) || defined(_M_X64)
  #define MACHINE64
  #define MACHINE_64
  #define MACHINE_X86
  #define MACHINE_X86_64
#elif defined(i386) || defined(__i386__) || defined(__i386) || defined(_M_IX86)
  #define MACHINE32
  #define MACHINE_32
  #define MACHINE_X86
  #define MACHINE_X86_32
#elif defined(__aarch64__) || defined(_M_ARM64)
  #define MACHINE64
  #define MACHINE_64
  #define MACHINE_ARM
  #define MACHINE_ARM64
#elif defined(__arm__) || defined(_M_ARM)
  #define MACHINE32
  #define MACHINE_32
  #define MACHINE_ARM
  #define MACHINE_ARM32
#elif defined(__riscv64) || (defined(__riscv) && defined(__riscv_xlen) && (__riscv_xlen == 64))
  #define MACHINE64
  #define MACHINE_64
  #define MACHINE_RISCV
  #define MACHINE_RISCV64
#elif defined(__loongarch64)
  #define MACHINE64
  #define MACHINE_64
  #define MACHINE_LOONGARCH
  #define MACHINE_LOONGARCH64
#else
  #error "CPU detection failed!"
#endif

#ifdef _WIN32
  #define ENDIAN_LITTLE
#else
  #if defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
    #define ENDIAN_BIG
  #elif defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
    #define ENDIAN_LITTLE
  #elif defined(__BYTE_ORDER) && (__BYTE_ORDER == __BIG_ENDIAN)
    #define ENDIAN_BIG
  #elif defined(__BYTE_ORDER) && (__BYTE_ORDER == __LITTLE_ENDIAN)
    #define ENDIAN_LITTLE
  #elif defined(__BIG_ENDIAN__) && (__BIG_ENDIAN__ == 1)
    #define ENDIAN_BIG
  #elif defined(__LITTLE_ENDIAN__) && (__LITTLE_ENDIAN__ == 1)
    #define ENDIAN_LITTLE
  #else
    #error "Endian detection failed!"
  #endif
#endif

#define _D_DEF_SYS_PAGESIZE                                4096

#if defined(MACHINE_ARM32)
#define _D_DEF_SYS_LEVEL1_DCACHE_LINESIZE                  32
#else
#define _D_DEF_SYS_LEVEL1_DCACHE_LINESIZE                  64
#endif

#if defined(COMPILER_MSC)
#if defined(MACHINE_ARM)
#define _M_unn_Prefetch(Addr, RW, Loc)      __prefetch(Addr)
#else
#define _M_unn_Prefetch(Addr, RW, Loc)
#endif
#else
#define _M_unn_Prefetch(Addr, RW, Loc)      __builtin_prefetch(Addr, RW, Loc)
#endif

#if !defined(EFIAPI)
#if defined(MACHINE_X86)
#if defined(COMPILER_MSVC)
#define EFIAPI __cdecl
#else
#define EFIAPI __attribute__((ms_abi))
#endif
#else
#define EFIAPI
#endif
#endif

#define _INT_SIZE_OF(n)                     ((sizeof(n) + sizeof(UINTN) - 1) &~(sizeof(UINTN) - 1))

#if defined(COMPILER_MSC)
#include <stdarg.h>
#endif

#if defined(_M_ARM64) && (defined(__GNUC__) || defined(__clang__))
typedef char *VA_LIST;
#define VA_START(ap, x)                     __va_start(&ap, &x, _INT_SIZE_OF(x), __alignof(x), &x)
#define VA_ARG(ap, t)                       (*(t *)((ap += _INT_SIZE_OF(t) + ((-(INTN)ap) & (sizeof(t) - 1))) - _INT_SIZE_OF(t)))
#define VA_END(ap)                          (ap = (VA_LIST)0)
#define VA_COPY(dst, src)                   ((void)((dst) = (src)))
#elif defined(MACHINE_X86_64) && (defined(__GNUC__) || defined(__clang__))
typedef __builtin_ms_va_list                VA_LIST;
#define VA_START(ap, x)                     __builtin_ms_va_start(ap, x)
#define VA_ARG(ap, t)                       ((sizeof(t) < sizeof(UINTN)) ? (t)(__builtin_va_arg(ap, UINTN)) : (t)(__builtin_va_arg(ap, t)))
#define VA_END(ap)                          __builtin_ms_va_end(ap)
#define VA_COPY(dst, src)                   __builtin_ms_va_copy(dst, src)
#else
#define VA_LIST                             va_list
#define VA_START(ap, x)                     va_start(ap, x)
#define VA_ARG(ap, t)                       ((sizeof(t) < sizeof(UINTN)) ? (t)(va_arg(ap, UINTN)) : (t)(va_arg(ap, t)))
#define VA_END(ap)                          va_end(ap)
#define VA_COPY(dst, src)                   va_copy(dst, src)
#endif

#ifndef PRIu8
#define PRIu8                "hhu"
#endif
#ifndef PRIu16
#define PRIu16               "hu"
#endif
#ifndef PRIu32
#define PRIu32               "lu"
#endif
#ifndef PRIu64
#define PRIu64               "llu"
#endif
#ifndef PRIuPTR
#define PRIuPTR              "Id"
#endif

#ifndef PRId8
#define PRId8                "hhd"
#endif
#ifndef PRId16
#define PRId16               "hd"
#endif
#ifndef PRId32
#define PRId32               "ld"
#endif
#ifndef PRId64
#define PRId64               "lld"
#endif
#ifndef PRIdPTR
#define PRIdPTR              "Iu"
#endif

#ifndef PRIx8
#define PRIx8                "hhx"
#endif
#ifndef PRIx16
#define PRIx16               "hx"
#endif
#ifndef PRIx32
#define PRIx32               "lx"
#endif
#ifndef PRIx64
#define PRIx64               "llx"
#endif
#ifndef PRIxPTR
#define PRIxPTR              "Ix"
#endif

#ifndef PRIX8
#define PRIX8                "hhX"
#endif
#ifndef PRIX16
#define PRIX16               "hX"
#endif
#ifndef PRIX32
#define PRIX32               "lX"
#endif
#ifndef PRIX64
#define PRIX64               "llX"
#endif
#ifndef PRIXPTR
#define PRIXPTR              "IX"
#endif

#ifndef PRI_FLOAT
#define PRI_FLOAT            "f"
#endif
#ifndef PRI_DOUBLE
#ifdef COMPILER_MSC
#define PRI_DOUBLE           "f"
#else
#define PRI_DOUBLE           "lf"
#endif
#endif
#ifndef PRI_LDBL
#define PRI_LDBL             "Lf"
#endif

#ifndef PRIuN
#ifdef MACHINE_64
#define PRIuN                PRIu64
#else
#define PRIuN                PRIu32
#endif
#endif

#ifndef PRIdN
#ifdef MACHINE_64
#define PRIdN                PRId64
#else
#define PRIdN                PRId32
#endif
#endif

#ifndef PRIxN
#ifdef MACHINE_64
#define PRIxN                PRIx64
#else
#define PRIxN                PRIx32
#endif
#endif

#ifndef PRIXN
#ifdef MACHINE_64
#define PRIXN                PRIX64
#else
#define PRIXN                PRIX32
#endif
#endif

#ifndef __EMULATE
#define NEWLINE              "\r\n"
#elif _WIN32
#define NEWLINE              "\r\n"
#else
#define NEWLINE              "\n"
#endif

#ifdef COMPILER_MSC
  #define _M_FORCEINLINE               __forceinline
  #define _M_NOINLINE                  __declspec(noinline)
  #define _M_NORETURN                  __declspec(noreturn)
#else
  #define _M_FORCEINLINE               inline __attribute__((always_inline))
  #define _M_NOINLINE                  __attribute__((noinline))
  #define _M_NORETURN                  __attribute__((noreturn))
#endif

#ifndef UINT8_MAX
#define UINT8_MAX                      0xFF
#endif
#ifndef UINT16_MAX
#define UINT16_MAX                     0xFFFF
#endif
#ifndef UINT32_MAX
#define UINT32_MAX                     0xFFFFFFFF
#endif
#ifndef UINT64_MAX
#define UINT64_MAX                     0xFFFFFFFFFFFFFFFFULL
#endif

#ifndef VOID
typedef void               VOID;
#endif

#ifndef NULL
#if (defined(__cplusplus) && __cplusplus >= 201103L) || (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L)
#define NULL               nullptr
#else
#define NULL               ((VOID *)0)
#endif
#endif

#ifdef COMPILER_MSC
typedef signed __int8      SINT8;                          // size = 1
typedef unsigned __int8    UINT8;                          // size = 1
typedef signed __int16     SINT16;                         // size = 2
typedef unsigned __int16   UINT16;                         // size = 2
typedef signed __int32     SINT32;                         // size = 4
typedef unsigned __int32   UINT32;                         // size = 4
typedef signed __int64     SINT64;                         // size = 8
typedef unsigned __int64   UINT64;                         // size = 8
#ifdef __int128
typedef signed __int128    SINT128;                        // size = 16
typedef unsigned __int128  UINT128;                        // size = 16
#endif
#else
typedef int8_t             SINT8;                          // size = 1
typedef uint8_t            UINT8;                          // size = 1
typedef int16_t            SINT16;                         // size = 2
typedef uint16_t           UINT16;                         // size = 2
typedef int32_t            SINT32;                         // size = 4
typedef uint32_t           UINT32;                         // size = 4
typedef int64_t            SINT64;                         // size = 8
typedef uint64_t           UINT64;                         // size = 8
#ifdef __int128_t
typedef __int128_t         SINT128;                        // size = 16
typedef __uint128_t        UINT128;                        // size = 16
#endif
#endif

#ifndef __int128
typedef struct             SINT128 {
    SINT64                 s_Lo;
    SINT64                 s_Hi;
} SINT128;
typedef struct             UINT128 {
    UINT64                 s_Lo;
    UINT64                 s_Hi;
} UINT128;
#endif

typedef SINT8              INT8;
typedef SINT16             INT16;
typedef SINT32             INT32;
typedef SINT64             INT64;
typedef SINT128            INT128;

#ifdef MACHINE_64
typedef INT64              INTN;                           // Native int, on 64-bit size=8
typedef SINT64             SINTN;                          // Native sint, on 64-bit size=8
typedef UINT64             UINTN;                          // Native uint, on 64-bit size=8
typedef UINT64             UINTP;                          // Native pointer size integer
#else
typedef INT32              INTN;                           // Native int, on 32-bit size=4
typedef SINT32             SINTN;                          // Native sint, on 32-bit size=4
typedef UINT32             UINTN;                          // Native uint, on 32-bit size=4
typedef UINT32             UINTP;                          // Native pointer size integer
#endif

#ifndef _WINDOWS_
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L
typedef _Bool              BOOLEAN;
#else
typedef UINT8              BOOLEAN;
#endif
#endif

#ifndef TRUE
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
#define TRUE               true
#define FALSE              false
#else
#define TRUE               ((BOOLEAN)1)
#define FALSE              ((BOOLEAN)0)
#endif
#endif

typedef UINT16             WCHAR;
typedef unsigned char      BYTE;
typedef unsigned short int WORD;
typedef unsigned long      DWORD;
typedef unsigned short     USHORT;

typedef unsigned char      UCHAR8;
#ifdef _WIN32
typedef wchar_t            UCHAR16;
typedef UINT32             UCHAR32;
#else
typedef UINT16             UCHAR16;
typedef UINT32             UCHAR32;
#endif

typedef char               CHAR8;
typedef UCHAR16            CHAR16;
typedef UCHAR32            CHAR32;

typedef long double        LDBL;

#ifdef MACHINE_64
typedef UINT64             UPTR;
#else
typedef UINT32             UPTR;
#endif

#define ABS(Input)         (((Input) < 0) ? ((Input) * -1) : (Input))

#define _M_IsBitSet(Input, Param)      ((Input & (Param)) == (Param))

#ifdef _WIN32
#define _M_ReorderBytes16(Input)       (UINT16)_byteswap_ushort((UINT16)(Input))
#define _M_ReorderBytes32(Input)       (UINT32)_byteswap_ulong((UINT32)(Input))
#define _M_ReorderBytes64(Input)       (UINT64)_byteswap_uint64((UINT64)(Input))
#else
#define _M_ReorderBytes16(Input)       __builtin_bswap16((UINT16)Input)
#define _M_ReorderBytes32(Input)       __builtin_bswap32((UINT32)Input)
#define _M_ReorderBytes64(Input)       __builtin_bswap64((UINT64)Input)
#endif
// Contingency
#ifdef _FOR_POSTERITY
#define _M_ReorderBytes16(Input)     (UINT16)((Input >> 8) | (Input << 8))
#define _M_ReorderBytes32(Input)     (UINT32)((Input >> 24) | ((Input >> 8) & 0x0000FF00UL) | ((Input << 8) & 0x00FF0000UL) | (Input << 24))
#define _M_ReorderBytes64(Input)     (UINT64)((Input >> 56) | ((Input >> 40) & 0x000000000000FF00ULL) | ((Input >> 24) & 0x0000000000FF0000ULL) | ((Input >>  8) & 0x00000000FF000000ULL) | \
                                               ((Input <<  8) & 0x000000FF00000000ULL) | ((Input << 24) & 0x0000FF0000000000ULL) | ((Input << 40) & 0x00FF000000000000ULL) | (Input << 56))
#endif

#ifdef ENDIAN_LITTLE
#define _M_ToBE16(Input)               _M_ReorderBytes16(Input)
#define _M_ToBE32(Input)               _M_ReorderBytes32(Input)
#define _M_ToBE64(Input)               _M_ReorderBytes64(Input)
#define _M_ToLE16(Input)               (UINT16)Input
#define _M_ToLE32(Input)               (UINT32)Input
#define _M_ToLE64(Input)               (UINT64)Input
#else
#define _M_ToBE16(Input)               (UINT16)Input
#define _M_ToBE32(Input)               (UINT32)Input
#define _M_ToBE64(Input)               (UINT64)Input
#define _M_ToLE16(Input)               _M_ReorderBytes16(Input)
#define _M_ToLE32(Input)               _M_ReorderBytes32(Input)
#define _M_ToLE64(Input)               _M_ReorderBytes64(Input)
#endif

#ifdef ENDIAN_LITTLE
#define _M_FromBE16(Input)             _M_ReorderBytes16(Input)
#define _M_FromBE32(Input)             _M_ReorderBytes32(Input)
#define _M_FromBE64(Input)             _M_ReorderBytes64(Input)
#define _M_FromLE16(Input)             (UINT16)Input
#define _M_FromLE32(Input)             (UINT32)Input
#define _M_FromLE64(Input)             (UINT64)Input
#else
#define _M_FromBE16(Input)             (UINT16)Input
#define _M_FromBE32(Input)             (UINT32)Input
#define _M_FromBE64(Input)             (UINT64)Input
#define _M_FromLE16(Input)             _M_ReorderBytes16(Input)
#define _M_FromLE32(Input)             _M_ReorderBytes32(Input)
#define _M_FromLE64(Input)             _M_ReorderBytes64(Input)
#endif

#if defined(_WIN32) && defined(_MSC_VER) || defined(__ICC)
#define _M_RotateLeft16(i,n)           _rotl(i,n)
#define _M_RotateRight16(i,n)          _rotr(i,n)
#define _M_RotateLeft32(i,n)           _lrotl(i,n)
#define _M_RotateRight32(i,n)          _lrotr(i,n)
#define _M_RotateLeft64(i,n)           _rotl64(i,n)
#define _M_RotateRight64(i,n)          _rotr64(i,n)
#elif defined(__GNUC__) && __GNUC__>=2
#define _M_RotateLeft16(i,n)           _rotl(i,n)
#define _M_RotateRight16(i,n)          _rotr(i,n)
#define _M_RotateLeft32(i,n)           _lrotl(i,n)
#define _M_RotateRight32(i,n)          _lrotr(i,n)
#define _M_RotateLeft64(i,n)           (((i) << (n)) | ((i) >> (64 - (n))))
#define _M_RotateRight64(i,n)          (((i) >> (n)) | ((i) << (64 - (n))))
#else
#define _M_RotateLeft16(i,n)           (((i) << (n)) | ((i) >> (16 - (n))))
#define _M_RotateRight16(i,n)          (((i) >> (n)) | ((i) << (16 - (n))))
#define _M_RotateLeft32(i,n)           (((i) << (n)) | ((i) >> (32 - (n))))
#define _M_RotateRight32(i,n)          (((i) >> (n)) | ((i) << (32 - (n))))
#define _M_RotateLeft64(i,n)           (((i) << (n)) | ((i) >> (64 - (n))))
#define _M_RotateRight64(i,n)          (((i) >> (n)) | ((i) << (64 - (n))))
#endif

#ifdef MACHINE_64
#define _M_RotateLeft(i,n)             _M_RotateLeft64(i,n)
#define _M_RotateRight(i,n)            _M_RotateRight64(i,n)
#else
#define _M_RotateLeft(i,n)             _M_RotateLeft32(i,n)
#define _M_RotateRight(i,n)            _M_RotateRight64(i,n)
#endif

//------------------------------------------------------------------------------

#ifdef _WIN32
#define _M_LIKELY(x)                   x
#define _M_UNLIKELY(x)                 x
#else
#define _M_LIKELY(x)                   __builtin_expect(!!(x),1)
#define _M_UNLIKELY(x)                 __builtin_expect(!!(x),0)
#endif

#define _M_Min(a,b)                    (((a) < (b)) ? (a) : (b))
#define _M_Max(a,b)                    (((a) > (b)) ? (a) : (b))

//------------------------------------------------------------------------------
#endif // _H_EFI_PLATFORM_DEFS
//------------------------------------------------------------------------------
