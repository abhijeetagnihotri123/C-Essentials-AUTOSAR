/**
 * @file main.c
 * @brief Entry point for Exercise 5 - Preprocessor demo
 */

#include "../Platform_Types.h"
#include "../Std_Types.h"

extern void macro_demo_run(void);

/**
 * @brief Marker function - GDB breakpoint target.
 * By the time this is reached, all demo_* variables are populated.
 */
void demo_complete(void)
{
    __asm volatile("nop");
}

int main(void)
{
    macro_demo_run();
    demo_complete();

    while (1) {
        /* idle */
    }

    return 0;
}
