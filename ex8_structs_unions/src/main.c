/**
 * @file main.c
 * @brief Entry point for Exercise 6: Structs, Unions, Bitfields
 *
 * Includes struct_demo.h which pulls in struct_types.h.
 * This ensures that when GDB stops here at demo_complete(),
 * it has full visibility into all types (Padded_BadLayout,
 * Can_ConfigType, etc.) and all extern demo_* variables.
 */

#include "../Platform_Types.h"
#include "../Std_Types.h"
#include "../struct_demo.h"   /* Pulls in struct_types.h + all extern decls */

/**
 * @brief GDB breakpoint target.
 * All demo_* variables are populated when execution reaches here.
 * Because main.c includes struct_demo.h -> struct_types.h, GDB
 * can resolve all type names and variable names from this context.
 */
void demo_complete(void)
{
    __asm volatile("nop");
}

int main(void)
{
    struct_demo_run();
    demo_complete();

    while (1) {
        /* idle */
    }

    return 0;
}
