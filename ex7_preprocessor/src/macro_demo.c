/**
 * @file macro_demo.c
 * @brief Demonstrates preprocessor directives and macro usage in AUTOSAR
 * 
 * Covers:
 *   1. #include order significance
 *   2. Including the SAME header twice (guards prevent damage)
 *   3. Header guards in action
 *   4. Multiline macros with do-while(0)
 *   5. Function-like macros
 *   6. #if and #ifndef conditional compilation
 *   7. Classic macro pitfalls
 * 
 * Every demo populates 'demo_*' variables for GDB inspection.
 */

/* ============================================================
   INCLUDE ORDER - deliberately shown from general to specific
   
   General order convention (both C and AUTOSAR):
     1. Platform abstractions (portability layer)
     2. Standard type definitions
     3. Module configuration
     4. Module API
     5. Utility / helper headers
   ============================================================ */
#include "../Platform_Types.h"    /* 1. Platform (uint8, boolean) */
#include "../Std_Types.h"         /* 2. Standard (E_OK, Std_ReturnType) */
#include "../Can_Cfg.h"           /* 3. CAN configuration constants */
#include "../Can.h"               /* 4. CAN module API */
#include "../Det.h"               /* 5. Error reporting helpers */
#include "../MacroUtils.h"        /* 5. Function-like macros */

/* ============================================================
   INCLUDING THE SAME HEADER TWICE
   
   This is safe because Can.h has header guards:
     #ifndef CAN_H
     #define CAN_H
     ...
     #endif
   
   On the second inclusion, CAN_H is already defined, so the
   body is skipped. Without guards, this would cause
   "redefinition of Can_StateType" errors.
   ============================================================ */
#include "../Can.h"               /* Second time - guards make this OK */


/* ============================================================
   DWARF type reference variables
   Ensures GDB has debug info for every AUTOSAR platform type.
   ============================================================ */
uint8   ref_uint8   = 0xAA;
uint16  ref_uint16  = 0xBBBB;
uint32  ref_uint32  = 0xCCCCCCCC;
sint8   ref_sint8   = -1;
sint16  ref_sint16  = -1;
sint32  ref_sint32  = -1;
boolean ref_boolean = TRUE;


/* ============================================================
   Extern variable definitions required by Det.h & Can.h
   ============================================================ */
uint16 g_det_last_module   = 0;
uint8  g_det_last_instance = 0;
uint8  g_det_last_api      = 0;
uint8  g_det_last_error    = 0;
uint32 g_det_error_count   = 0;

/* Defined here because Can.h declared it extern */
Can_StateType can_state = { {0}, {{0}}, 0 };

/* Used by BAD_MULTI macro (pitfall demo) */
uint32 g_pitfall_counter = 0;
uint32 g_pitfall_last    = 0;


/* ============================================================
   DEMO RESULT VARIABLES - for GDB inspection
   ============================================================ */

/* #if / #ifndef outcomes - computed at compile time */
const uint8  demo_max_channels       = CAN_MAX_CHANNELS;
const uint8  demo_max_messages       = CAN_MAX_MESSAGES;
const uint16 demo_timeout_ms         = CAN_TIMEOUT_MS;
const uint8  demo_version_major      = CAN_VERSION_MAJOR;

/* Function-like macro results */
uint32 demo_min_result;
uint32 demo_max_result;
uint32 demo_square_result;
uint32 demo_abs_result;
uint8  demo_high_byte;
uint8  demo_low_byte;
uint16 demo_made_word;
uint32 demo_array_size;
uint32 demo_bit_ops_register;

/* Pitfall outcomes - GOOD vs BAD versions */
uint32 demo_good_square_1plus2;   /* SQUARE(1+2)     -> 9   */
uint32 demo_bad_square_1plus2;    /* BAD_SQUARE(1+2) -> 5   */
uint32 demo_good_10x_double5;     /* 10*DOUBLE(5)    -> 100 */
uint32 demo_bad_10x_double5;      /* 10*BAD_DOUBLE(5)-> 55  */

/* Double-evaluation pitfall */
uint32 demo_side_effect_counter;     /* incremented once when used safely */
uint32 demo_double_eval_counter;     /* incremented TWICE due to macro */
uint32 demo_double_eval_max;

/* DET (multiline macro) outcomes */
uint8  demo_det_error_count_before;
uint8  demo_det_error_count_after;
uint16 demo_det_last_module_recorded;


/* ============================================================
   HELPER - used to demonstrate side-effect pitfall
   ============================================================ */
static uint32 counter_with_side_effect(uint32* counter_ptr)
{
    (*counter_ptr)++;
    return *counter_ptr;
}


/* ============================================================
   #if conditional compilation
   
   Because CAN_VERSION_INFO_API is STD_ON in Can_Cfg.h,
   the implementation below is compiled in. If it were
   STD_OFF, this function wouldn't exist in the binary.
   ============================================================ */
#if (CAN_VERSION_INFO_API == STD_ON)
void Can_GetVersionInfo(uint8* major, uint8* minor)
{
    if (major != NULL_PTR) {
        *major = CAN_VERSION_MAJOR;
    }
    if (minor != NULL_PTR) {
        *minor = CAN_VERSION_MINOR;
    }
}
#endif


/* ============================================================
   #ifndef - define only if not already defined
   ============================================================ */
#ifndef BUFFER_SIZE
    #define BUFFER_SIZE  16u   /* Default if user didn't specify via -D flag */
#endif

uint8 demo_buffer[BUFFER_SIZE];    /* Array sized by macro */


/* ============================================================
   Main demo runner - populates all demo_* variables
   ============================================================ */
void macro_demo_run(void)
{
    uint32 local;
    uint32 side_effect_counter;

    /* -------- Function-like macros (SAFE versions) -------- */
    demo_min_result         = MIN(10u, 20u);           /* 10 */
    demo_max_result         = MAX(10u, 20u);           /* 20 */
    demo_square_result      = SQUARE(7u);              /* 49 */
    demo_abs_result         = ABS(-42);                /* 42 */
    demo_high_byte          = GET_HIGH_BYTE(0xABCDu);  /* 0xAB */
    demo_low_byte           = GET_LOW_BYTE(0xABCDu);   /* 0xCD */
    demo_made_word          = MAKE_WORD(0x12u, 0x34u); /* 0x1234 */
    demo_array_size         = ARRAY_SIZE(demo_buffer); /* BUFFER_SIZE = 16 */

    /* -------- Bit manipulation macros -------- */
    local = 0u;
    SET_BIT(local, 0);    /* 0x01 */
    SET_BIT(local, 3);    /* 0x09 */
    SET_BIT(local, 7);    /* 0x89 */
    CLEAR_BIT(local, 3);  /* 0x81 */
    TOGGLE_BIT(local, 1); /* 0x83 */
    demo_bit_ops_register = local;                     /* 0x83 */

    /* -------- Pitfall: missing parens around parameter -------- */
    demo_good_square_1plus2 = SQUARE(1 + 2);           /* (1+2)*(1+2) = 9   */
    demo_bad_square_1plus2  = BAD_SQUARE(1 + 2);       /* 1+2*1+2     = 5   */

    /* -------- Pitfall: missing parens around whole expansion -------- */
    demo_good_10x_double5 = 10u * DOUBLE(5u);          /* 10*((5)+(5)) = 100 */
    demo_bad_10x_double5  = 10u * BAD_DOUBLE(5u);      /* 10*(5)+(5)   = 55  */

    /* -------- Pitfall: double evaluation of side-effecting args --------
     *
     * MAX(a, b) expands to ((a) > (b) ? (a) : (b)).
     * The argument 'a' appears TWICE in the expansion. If 'a' has
     * side effects (like a function call with increment), those
     * side effects happen TWICE.
     *
     * Safe version: call the side-effecting function FIRST, store
     * in a variable, pass the variable to the macro.
     */
    side_effect_counter = 0u;
    /* Safe: single call stored in local first */
    local = counter_with_side_effect(&side_effect_counter);
    demo_side_effect_counter = side_effect_counter;    /* 1 - called once */

    /* Unsafe: function call directly in macro argument - gets called TWICE
     * (once for the comparison, once for the "true" branch of ?:) */
    side_effect_counter = 0u;
    demo_double_eval_max = MAX(counter_with_side_effect(&side_effect_counter), 0u);
    demo_double_eval_counter = side_effect_counter;    /* 2 - called twice! */

    /* -------- Multiline macro: DET_REPORT_ERROR -------- */
    demo_det_error_count_before = (uint8)g_det_error_count;

    /* This single macro-call expands into multiple assignments + counter++
       but behaves like a single statement thanks to do-while(0) */
    DET_REPORT_ERROR(CAN_MODULE_ID, 0u, 0x42u, 0x10u);

    /* Can be used safely in if/else without braces - do-while(0) guarantees it */
    if (demo_max_channels > 0u)
        DET_REPORT_ERROR(CAN_MODULE_ID, 0u, 0x43u, 0x11u);
    else
        DET_REPORT_ERROR(CAN_MODULE_ID, 0u, 0x44u, 0x12u);

    demo_det_error_count_after       = (uint8)g_det_error_count;
    demo_det_last_module_recorded    = g_det_last_module;

    /* -------- DET_CHECK_PARAM - #if controlled -------- */
    /* CAN_DEV_ERROR_DETECT is STD_ON, so this generates actual code
       that will trip because 'channel > CAN_MAX_CHANNELS' is true. */
    DET_CHECK_PARAM((99u < CAN_MAX_CHANNELS), CAN_MODULE_ID, 0x50u, 0x20u);
}
