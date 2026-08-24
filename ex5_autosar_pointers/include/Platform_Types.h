/**
 * @file Platform_Types.h
 * @brief AUTOSAR-style platform type definitions
 * 
 * This header defines basic data types following AUTOSAR conventions.
 * In real AUTOSAR, this file is provided by the platform vendor.
 * 
 * LEARNING GOALS:
 * - Understand AUTOSAR type naming conventions
 * - See why typedefs improve portability
 * - Learn standard AUTOSAR types (uint8, uint16, uint32, etc.)
 */

#ifndef PLATFORM_TYPES_H
#define PLATFORM_TYPES_H

/* ============================================
   CPU TYPE DEFINITIONS
   
   AUTOSAR defines CPU types for different architectures
   ============================================ */

#define CPU_TYPE_8       8   /* 8-bit CPU */
#define CPU_TYPE_16     16   /* 16-bit CPU */
#define CPU_TYPE_32     32   /* 32-bit CPU */

/* ARM Cortex-M3 is 32-bit */
#define CPU_TYPE        CPU_TYPE_32

/* ============================================
   BYTE ORDER DEFINITIONS
   ============================================ */

#define MSB_FIRST       0    /* Big Endian */
#define LSB_FIRST       1    /* Little Endian */

/* ARM Cortex-M3 is Little Endian */
#define CPU_BYTE_ORDER  LSB_FIRST

/* ============================================
   BOOLEAN TYPE
   
   AUTOSAR defines boolean as uint8 with TRUE/FALSE
   ============================================ */

typedef unsigned char boolean;

#ifndef TRUE
#define TRUE    ((boolean)1)
#endif

#ifndef FALSE
#define FALSE   ((boolean)0)
#endif

/* ============================================
   INTEGER TYPES
   
   AUTOSAR uses explicit-width integer types.
   These are portable across platforms.
   
   NAMING CONVENTION:
   - uint8  = unsigned 8-bit integer
   - sint8  = signed 8-bit integer
   - uint16 = unsigned 16-bit integer
   - sint16 = signed 16-bit integer
   - etc.
   
   WHY?
   - "int" size varies by platform (16-bit? 32-bit?)
   - AUTOSAR code must be portable
   - Explicit width prevents surprises!
   ============================================ */

typedef unsigned char       uint8;
typedef signed char         sint8;
typedef unsigned short      uint16;
typedef signed short        sint16;
typedef unsigned long       uint32;
typedef signed long         sint32;

/* ============================================
   FLOAT TYPES
   ============================================ */

typedef float               float32;
typedef double              float64;

/* ============================================
   POINTER TYPES
   
   AUTOSAR defines special types for pointers.
   These indicate the target type clearly.
   ============================================ */

typedef uint8*              uint8_ptr;
typedef const uint8*        uint8_const_ptr;
typedef sint8*              sint8_ptr;
typedef const sint8*        sint8_const_ptr;

typedef uint16*             uint16_ptr;
typedef const uint16*       uint16_const_ptr;
typedef sint16*             sint16_ptr;
typedef const sint16*       sint16_const_ptr;

typedef uint32*             uint32_ptr;
typedef const uint32*       uint32_const_ptr;
typedef sint32*             sint32_ptr;
typedef const sint32*       sint32_const_ptr;

/* ============================================
   NULL POINTER
   
   AUTOSAR uses NULL_PTR instead of NULL
   
   WHY?
   - Explicit: Shows AUTOSAR code
   - Type-safe: Can be defined differently per platform
   - Consistent: Same across all AUTOSAR code
   ============================================ */

#ifndef NULL_PTR
#define NULL_PTR ((void*)0)
#endif

/* ============================================
   LEARNING QUESTIONS:
   
   1. Why does AUTOSAR use uint8 instead of "unsigned char"?
      Answer: Portability! uint8 is ALWAYS 8 bits.
              "unsigned char" could theoretically vary.
   
   2. Why separate sint8 and uint8?
      Answer: Signed vs unsigned matters!
              uint8: 0-255
              sint8: -128 to 127
   
   3. Why NULL_PTR instead of NULL?
      Answer: AUTOSAR convention for clarity.
              Shows this is AUTOSAR-compliant code.
   
   4. What's the difference between uint8* and uint8_ptr?
      Answer: None functionally! uint8_ptr is a typedef.
              Makes code more readable and consistent.
   ============================================ */

#endif /* PLATFORM_TYPES_H */
