// Copyright (c) 2026 - Tom Smeets <tom@tsmeets.nl>
// type.h - Basic constant size type definitions
#pragma once

// Shorthands for unsigned types
typedef unsigned long  ulong;
typedef unsigned int   uint;
typedef unsigned short ushort;
typedef unsigned char  uchar;

// Fixed size types
typedef __UINT8_TYPE__ u8;
typedef __UINT16_TYPE__ u16;
typedef __UINT32_TYPE__ u32;
typedef __UINT64_TYPE__ u64;
typedef __INT8_TYPE__ i8;
typedef __INT16_TYPE__ i16;
typedef __INT32_TYPE__ i32;
typedef __INT64_TYPE__ i64;

// Limits
#define U8_MAX ((u8)0xff)
#define I8_MAX ((i8)0x7f)
#define I8_MIN ((i8)0x80)

#define U16_MAX ((u16)0xffff)
#define I16_MAX ((i16)0x7fff)
#define I16_MIN ((i16)0x8000)

#define U32_MAX ((u32)0xffffffff)
#define I32_MAX ((i32)0x7fffffff)
#define I32_MIN ((i32)0x80000000)

#define U64_MAX ((u32)0xffffffffffffffff)
#define I64_MAX ((i32)0x7fffffffffffffff)
#define I64_MIN ((i32)0x8000000000000000)

// Floats
typedef float f32;
typedef double f64;

// Special types
typedef __INTPTR_TYPE__ intptr_t;

// Size Type
typedef __SIZE_TYPE__ size_t;
#define SIZE_KB ((size_t)1 << 10)
#define SIZE_MB ((size_t)1 << 20)
#define SIZE_GB ((size_t)1 << 30)

// Boolean
#if __STDC_VERSION__ <= 201710L && !__cplusplus
typedef _Bool bool;
#define true 1
#define false 0
#endif
static_assert(sizeof(bool) == 1);

#define array_count(x) (sizeof(x) / sizeof((x)[0]))
