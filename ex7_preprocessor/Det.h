/**
 * @file Det.h
 * @brief Development Error Tracer (simplified)
 * 
 * DEMONSTRATES: Multiline macros using the do-while(0) pattern,
 * which is the AUTOSAR-standard way to write function-like macros
 * that contain multiple statements.
 * 
 * WHY do-while(0)?
 *   Without it, this code breaks in unexpected ways:
 * 
 *     #define BAD_REPORT(e)  { log(e); count++; }
 * 
 *     if (error)
 *         BAD_REPORT(error);
 *     else
 *         other();
 * 
 *   After preprocessing, the ';' after BAD_REPORT terminates the
 *   'if' statement. The 'else' becomes orphaned -> compile error.
 * 
 *   The do-while(0) wrapper gives the macro a single-statement
 *   form so it can be used anywhere a statement is expected.
 */

#ifndef DET_H
#define DET_H

#include "Platform_Types.h"
#include "Std_Types.h"

/* Global DET state - definitions in macro_demo.c */
extern uint16 g_det_last_module;
extern uint8  g_det_last_instance;
extern uint8  g_det_last_api;
extern uint8  g_det_last_error;
extern uint32 g_det_error_count;

/**
 * @brief AUTOSAR DET error reporting macro (multiline)
 * 
 * Multiple statements, wrapped in do-while(0) so the macro behaves
 * like a single statement syntactically. The trailing backslash
 * is the C line-continuation marker - it joins the next line to
 * this one during preprocessing.
 */
#define DET_REPORT_ERROR(ModuleId, InstanceId, ApiId, ErrorId)   \
    do {                                                          \
        g_det_last_module   = (ModuleId);                         \
        g_det_last_instance = (InstanceId);                       \
        g_det_last_api      = (ApiId);                            \
        g_det_last_error    = (ErrorId);                          \
        g_det_error_count++;                                      \
    } while (0)

/**
 * @brief Parameter check helper - used heavily in AUTOSAR drivers
 * 
 * Demonstrates #if based conditional compilation: in a production
 * build with CAN_DEV_ERROR_DETECT = STD_OFF, this becomes a no-op
 * with zero code size and zero runtime cost.
 */
#include "Can_Cfg.h"   /* For CAN_DEV_ERROR_DETECT */

#if (CAN_DEV_ERROR_DETECT == STD_ON)
    #define DET_CHECK_PARAM(condition, ModuleId, ApiId, ErrorId)  \
        do {                                                       \
            if (!(condition)) {                                    \
                DET_REPORT_ERROR((ModuleId), 0, (ApiId), (ErrorId)); \
            }                                                      \
        } while (0)
#else
    /* Production build: empty macro - compiles away entirely */
    #define DET_CHECK_PARAM(condition, ModuleId, ApiId, ErrorId)   ((void)0)
#endif

#endif /* DET_H */
