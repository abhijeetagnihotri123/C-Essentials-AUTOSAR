/**
 * @file MacroUtils.h
 * @brief Function-like macros and common utilities
 * 
 * Demonstrates:
 *   - Safe function-like macros (fully parenthesized)
 *   - Bit-manipulation macros
 *   - Intentionally UNSAFE macros (for the pitfalls demo)
 */

#ifndef MACRO_UTILS_H
#define MACRO_UTILS_H

#include "Platform_Types.h"

/* ============================================================
   SAFE function-like macros
   
   RULES for safe macros:
     1. Parenthesize EVERY parameter reference:     ((a) ...)
     2. Parenthesize the ENTIRE expansion:           ((...))
     3. Use do-while(0) for multi-statement macros
     4. Avoid side effects in arguments (++, --, function calls)
   ============================================================ */

#define MIN(a, b)          (((a) < (b)) ? (a) : (b))
#define MAX(a, b)          (((a) > (b)) ? (a) : (b))
#define SQUARE(x)          ((x) * (x))
#define ABS(x)             (((x) < 0) ? -(x) : (x))
#define DOUBLE(x)          ((x) + (x))
#define ARRAY_SIZE(arr)    (sizeof(arr) / sizeof((arr)[0]))

/* Byte / word splitting */
#define GET_HIGH_BYTE(x)   ((uint8)(((uint16)(x) >> 8) & 0xFFu))
#define GET_LOW_BYTE(x)    ((uint8)((uint16)(x) & 0xFFu))
#define MAKE_WORD(hi, lo)  ((uint16)(((uint16)(hi) << 8) | ((uint8)(lo))))

/* Bit manipulation - useful for hardware register access */
#define SET_BIT(reg, bit)    ((reg) |=  (1u << (bit)))
#define CLEAR_BIT(reg, bit)  ((reg) &= ~(1u << (bit)))
#define TOGGLE_BIT(reg, bit) ((reg) ^=  (1u << (bit)))
#define GET_BIT(reg, bit)    (((reg) >> (bit)) & 0x1u)

/* ============================================================
   UNSAFE macros - PRESENT FOR EDUCATIONAL PURPOSES ONLY
   
   DO NOT USE THESE IN PRODUCTION. They illustrate classic
   pitfalls. See pitfalls demo for what goes wrong.
   ============================================================ */

/* BAD: no parentheses around parameter.
   BAD_SQUARE(1+2) expands to  1+2*1+2  = 5    (wrong; expected 9) */
#define BAD_SQUARE(x)     x*x

/* BAD: no parentheses around full expansion.
   10 * BAD_DOUBLE(5) expands to  10 * (5)+(5) = 55  (wrong; expected 100) */
#define BAD_DOUBLE(x)     (x)+(x)

/* BAD: not wrapped in do-while(0).
   if (cond) BAD_MULTI(a); else ...  breaks the else binding */
#define BAD_MULTI(x)      { g_pitfall_counter++; g_pitfall_last = (x); }

#endif /* MACRO_UTILS_H */
