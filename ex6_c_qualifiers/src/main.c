/**
 * @file main.c
 * @brief Entry point for Exercise 4 - C qualifiers demo
 * 
 * Flow:
 *   1. Call qualifier_demo_run() to populate all demo_* variables
 *   2. Hit demo_complete() - GDB breaks here (all data is ready)
 *   3. Idle in while(1) - no bkpt instruction (avoids GDB trap loop)
 */

#include "../Platform_Types.h"
#include "../Std_Types.h"

extern void qualifier_demo_run(void);

/**
 * @brief Marker function - GDB breakpoint target
 * 
 * GDB places a breakpoint here via gdb_commands.txt. By the time
 * execution reaches this function, all demo variables have been
 * populated by qualifier_demo_run(), so they're safe to inspect.
 */
void demo_complete(void)
{
    __asm volatile("nop");
}

int main(void)
{
    qualifier_demo_run();   /* Populate all demo_* variables */
    demo_complete();        /* GDB breakpoint lands here */

    /* Idle forever - NO bkpt instruction (avoids GDB trap loop) */
    while (1) {
        /* In production code: WFI (wait for interrupt) */
    }

    return 0;
}
