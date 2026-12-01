/**
 * @file Platform_Types.h
 * @brief AUTOSAR platform-specific type definitions
 * 
 * This file provides hardware-specific type definitions that ensure
 * consistent behavior across different microcontroller platforms.
 * 
 * Target: ARM Cortex-M3 (TI Stellaris LM3S6965EVB)
 * Compiler: GCC ARM
 */

#ifndef PLATFORM_TYPES_H
#define PLATFORM_TYPES_H

/**
 * @brief CPU type definition
 */
#define CPU_TYPE_8      8u    /**< 8-bit CPU */
#define CPU_TYPE_16     16u   /**< 16-bit CPU */
#define CPU_TYPE_32     32u   /**< 32-bit CPU */
#define CPU_TYPE_64     64u   /**< 64-bit CPU */

/**
 * @brief Bit order definition
 */
#define MSB_FIRST       0u    /**< Most significant bit first (big endian) */
#define LSB_FIRST       1u    /**< Least significant bit first (little endian) */

/**
 * @brief Byte order definition
 */
#define HIGH_BYTE_FIRST 0u    /**< High byte first (big endian) */
#define LOW_BYTE_FIRST  1u    /**< Low byte first (little endian) */

/* Platform configuration for ARM Cortex-M3 */
#define CPU_TYPE            CPU_TYPE_32
#define CPU_BIT_ORDER       LSB_FIRST
#define CPU_BYTE_ORDER      LOW_BYTE_FIRST

/**
 * @brief Standard AUTOSAR integer types
 * 
 * These types guarantee consistent size across all platforms.
 * No more platform-dependent int, char, long!
 */

/* Unsigned integer types */
typedef unsigned char       uint8;      /**< 0 to 255 */
typedef unsigned short      uint16;     /**< 0 to 65535 */
typedef unsigned long       uint32;     /**< 0 to 4294967295 */
typedef unsigned long long  uint64;     /**< 0 to 18446744073709551615 */

/* Signed integer types */
typedef signed char         sint8;      /**< -128 to 127 */
typedef signed short        sint16;     /**< -32768 to 32767 */
typedef signed long         sint32;     /**< -2147483648 to 2147483647 */
typedef signed long long    sint64;     /**< -9223372036854775808 to 9223372036854775807 */

/* Floating point types */
typedef float               float32;    /**< IEEE 754 32-bit float */
typedef double              float64;    /**< IEEE 754 64-bit double */

/* Boolean type */
typedef unsigned char       boolean;    /**< TRUE/FALSE values */

/**
 * @brief Optimized integer types for specific platform
 * 
 * These types are optimized for the target CPU architecture.
 * For ARM Cortex-M3, 32-bit operations are most efficient.
 */
typedef uint32              uint8_least;   /**< Fastest uint8 for this CPU */
typedef uint32              uint16_least;  /**< Fastest uint16 for this CPU */
typedef uint32              uint32_least;  /**< Fastest uint32 for this CPU */

typedef sint32              sint8_least;   /**< Fastest sint8 for this CPU */
typedef sint32              sint16_least;  /**< Fastest sint16 for this CPU */
typedef sint32              sint32_least;  /**< Fastest sint32 for this CPU */

/* Type for CPU registers (platform-optimized) */
typedef volatile uint32     VarLenType;

/**
 * @brief Memory class definitions
 * 
 * These define where variables should be placed in memory.
 * Used by AUTOSAR memory mapping.
 */
#define AUTOMATIC       /* Automatic storage (stack) */
#define TYPEDEF         /* Type definitions */
#define NULL_PTR        ((void*)0)  /**< Null pointer definition */

/**
 * @brief Compiler abstraction
 */
#define INLINE          inline      /**< Inline function keyword */
#define LOCAL_INLINE    static inline   /**< Local inline function */

/**
 * @brief Memory and pointer qualifiers
 */
#define P2VAR(ptrtype, memclass, ptrclass) \
    ptrtype *   /**< Pointer to variable */

#define P2CONST(ptrtype, memclass, ptrclass) \
    const ptrtype * /**< Pointer to constant */

#define CONSTP2VAR(ptrtype, memclass, ptrclass) \
    ptrtype * const /**< Constant pointer to variable */

#define CONSTP2CONST(ptrtype, memclass, ptrclass) \
    const ptrtype * const   /**< Constant pointer to constant */

#define P2FUNC(rettype, ptrclass, fctname) \
    rettype (*fctname)  /**< Pointer to function */

#define CONST(type, memclass) \
    const type  /**< Constant declaration */

#define VAR(type, memclass) \
    type    /**< Variable declaration */

/* Function declaration macros */
#define FUNC(rettype, memclass) rettype     /**< Function declaration */

/* Memory class keywords (for future memory mapping) */
#define CALIBRATION_RAM
#define CALIBRATION_ROM  
#define APPLICATION_RAM
#define APPLICATION_ROM

#endif /* PLATFORM_TYPES_H */
