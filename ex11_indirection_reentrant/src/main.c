/**
 * @file main.c
 * @brief Entry point for Exercise 9
 *
 * Includes demo_types.h which pulls in all typedefs and extern
 * declarations. GDB stopped at demo_complete() can resolve every
 * type name and demo_* variable from this compilation unit.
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
    indirection_demo_run();
    demo_complete();

    while (1) {
        /* idle */
    }

    return 0;
}
