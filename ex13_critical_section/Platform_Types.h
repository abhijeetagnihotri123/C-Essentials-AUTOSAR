/**
 * @file Platform_Types.h
 * @brief AUTOSAR Platform Types for ARM Cortex-M3
 * 
 * This file defines the platform-specific integer types with
 * guaranteed sizes. Using these types instead of int/char/long
 * makes code portable across different microcontrollers.
 * 
 * PROBLEM being solved:
 *   - 'int' size varies (16-bit on some MCUs, 32-bit on others)
 *   - 'char' signedness is implementation-defined
 *   - 'long' is 4 bytes on 32-bit, 8 bytes on 64-bit systems
 * 
 * SOLUTION:
 *   - Fixed-width types with explicit signedness
 *   - Same code behavior on ALL platforms
 */

#ifndef PLATFORM_TYPES_H
#define PLATFORM_TYPES_H

/* CPU type for ARM Cortex-M3 */
#define CPU_TYPE_32    32
#define CPU_TYPE       CPU_TYPE_32

/* Byte order for ARM Cortex-M3 */
#define LOW_BYTE_FIRST  1
#define HIGH_BYTE_FIRST 0
#define CPU_BYTE_ORDER  LOW_BYTE_FIRST

/* ====================================
   AUTOSAR Standard Integer Types
   These have GUARANTEED sizes on ALL platforms
   ==================================== */

/* Unsigned types */
typedef unsigned char       uint8;    /* 0 to 255 */
typedef unsigned short      uint16;   /* 0 to 65535 */
typedef unsigned long       uint32;   /* 0 to 4294967295 */

/* Signed types */
typedef signed char         sint8;    /* -128 to 127 */
typedef signed short        sint16;   /* -32768 to 32767 */
typedef signed long         sint32;   /* -2147483648 to 2147483647 */

/* Boolean type - explicit, no confusion with int */
typedef unsigned char       boolean;

/* Floating point */
typedef float               float32;
typedef double              float64;

/* Boolean values */
#ifndef TRUE
#define TRUE    ((boolean)1)
#endif

#ifndef FALSE
#define FALSE   ((boolean)0)
#endif

/* Null pointer for AUTOSAR compatibility */
#ifndef NULL_PTR
#define NULL_PTR ((void*)0)
#endif

#endif /* PLATFORM_TYPES_H */
