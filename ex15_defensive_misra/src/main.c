/**
 * @file main.c
 * @brief Entry point for Exercise 12: Defensive Coding and MISRA C
 *
 * Includes demo_types.h -> Det.h -> Platform_Types.h / Std_Types.h
 * GDB stopped at demo_complete() can resolve every type and
 * demo_* variable from this compilation unit.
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
    defensive_demo_run();
    demo_complete();

    while (1) {
        /* idle */
    }

    return 0;
}
