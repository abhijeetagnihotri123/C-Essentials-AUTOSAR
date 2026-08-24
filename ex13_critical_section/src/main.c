/**
 * @file main.c
 * @brief Entry point for Exercise 10: Critical Sections in AUTOSAR
 *
 * Includes demo_types.h -> SchM.h -> Platform_Types.h / Std_Types.h
 * GDB stopped at demo_complete() can resolve every type and
 * demo_* variable from this compilation unit context.
 */

#include "../Platform_Types.h"
#include "../Std_Types.h"
#include "../demo_types.h"

void demo_complete(void)
{
    __asm volatile("nop");
}

int main(void)
{
    critical_section_demo_run();
    demo_complete();

    while (1) {
        /* idle */
    }

    return 0;
}
