/**
 * @file main.c
 * @brief Entry point for Exercise 8
 *
 * Includes demo_types.h which aggregates:
 *   Platform_Types.h -> Std_Types.h -> Circ_CommonTypes.h
 *   -> Sensor_Module.h -> Actuator_Module.h
 *
 * This gives GDB full type and variable visibility when stopped
 * at demo_complete() in this compilation unit.
 */

#include "../Platform_Types.h"
#include "../Std_Types.h"
#include "../demo_types.h"   /* all types + extern decls */

/**
 * @brief GDB breakpoint target.
 * All demo_* variables are populated when execution reaches here.
 */
void demo_complete(void)
{
    __asm volatile("nop");
}

int main(void)
{
    linkage_and_ptr_demo_run();
    demo_complete();

    while (1) {
        /* idle */
    }

    return 0;
}
