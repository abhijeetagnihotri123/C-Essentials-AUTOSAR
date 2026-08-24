/**
 * @file module_a.c
 * @brief Implementation of Module A
 * 
 * This file demonstrates AUTOSAR module encapsulation:
 * 
 *   PUBLIC (declared extern in module_a.h):
 *     - module_a_shared_counter  - visible from other files
 *     - module_a_version          - visible from other files
 *     - ModuleA_*() functions     - called from other modules
 * 
 *   PRIVATE (static - only visible within this file):
 *     - module_a_internal_state   - other files CANNOT access this
 *     - ModuleA_UpdateState()     - internal helper, not exposed
 * 
 * Why this matters in AUTOSAR:
 *   Proper encapsulation prevents other modules from accidentally
 *   corrupting internal state. Only the public API can be used.
 */

#include "module_a.h"

/* ============================================================
   PUBLIC variables - no 'static', so they have EXTERNAL linkage
   Other files can access these via 'extern' declarations.
   ============================================================ */

uint32 module_a_shared_counter = 0;
uint8  module_a_version = 0x12;   /* Module version: v1.2 */


/* ============================================================
   PRIVATE variables - 'static' means INTERNAL linkage
   Other files CANNOT see or access these, even with extern.
   ============================================================ */

static uint32 module_a_internal_state = 0;
static uint8  module_a_private_flag   = 0;


/* ============================================================
   PRIVATE function - 'static' makes it internal to this file
   Cannot be called from other files.
   ============================================================ */

static void ModuleA_UpdateState(void)
{
    module_a_internal_state++;
    module_a_private_flag = (uint8)(module_a_internal_state & 0x01);
}

/**
 * @brief Demonstrates 'static local' variable
 * 
 * The 'call_count' variable:
 *   - Is initialized ONCE (at program load)
 *   - PERSISTS across function calls (not re-initialized on each call)
 *   - Is NOT visible outside this function
 * 
 * This is different from file-scope static (which is about linkage).
 * Local static is about storage duration (persistent like a global)
 * combined with block scope (visible only in the function).
 */
static uint32 ModuleA_CountCalls(void)
{
    static uint32 call_count = 0;   /* Persists across calls */
    call_count++;
    return call_count;
}


/* ============================================================
   PUBLIC API implementations
   These match the prototypes in module_a.h
   ============================================================ */

void ModuleA_IncrementCounter(void)
{
    /* Call the private helper - allowed because we're in the same file */
    ModuleA_UpdateState();
    
    /* Track how many times we were called (static local) */
    (void)ModuleA_CountCalls();
    
    /* Update the public counter */
    module_a_shared_counter++;
}

uint32 ModuleA_GetCounter(void)
{
    return module_a_shared_counter;
}

uint32 ModuleA_GetInternalState(void)
{
    /* Public API to read private state - controlled access */
    return module_a_internal_state;
}
