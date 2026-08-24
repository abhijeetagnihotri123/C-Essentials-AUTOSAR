/**
 * @file module_a.h
 * @brief Public interface for Module A
 * 
 * Demonstrates AUTOSAR module header pattern:
 *   - Declares 'extern' variables (defined in module_a.c)
 *   - Declares public function prototypes
 *   - Other modules include this to access Module A's public API
 * 
 * What's NOT here: internal helpers, static variables, private state.
 */

#ifndef MODULE_A_H
#define MODULE_A_H

#include "../Platform_Types.h"
#include "../Std_Types.h"

/* ============================================================
   EXTERN variable declarations
   
   These tell the compiler "a variable with this name exists
   somewhere else - the linker will resolve it."
   
   The actual definitions are in module_a.c
   ============================================================ */

extern uint32 module_a_shared_counter;   /* Publicly readable/writable */
extern uint8  module_a_version;          /* Publicly readable */

/* ============================================================
   Public function prototypes
   ============================================================ */

/**
 * @brief Increments the shared counter and updates internal state
 */
extern void ModuleA_IncrementCounter(void);

/**
 * @brief Returns the current value of the shared counter
 */
extern uint32 ModuleA_GetCounter(void);

/**
 * @brief Returns the private internal state (exposed via this getter)
 * 
 * Note: The actual variable is 'static' inside module_a.c and cannot
 * be accessed directly from other files. This getter is the only way.
 */
extern uint32 ModuleA_GetInternalState(void);

#endif /* MODULE_A_H */
