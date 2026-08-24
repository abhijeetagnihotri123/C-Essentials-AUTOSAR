/**
 * @file main.c
 * @brief Entry point for Exercise 7: Function Pointer Patterns
 *
 * Includes fp_demo.h -> fp_types.h so GDB stopped here at
 * demo_complete() can resolve all types and demo_* variables.
 */

#include "../Platform_Types.h"
#include "../Std_Types.h"
#include "../fp_demo.h"    /* pulls in fp_types.h + all extern decls */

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
    fp_demo_run();
    demo_complete();

    while (1) {
        /* idle */
    }

    return 0;
}
