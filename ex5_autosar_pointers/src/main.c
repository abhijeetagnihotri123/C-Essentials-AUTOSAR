/**
 * @file main.c
 * @brief Main application for AUTOSAR pointer demonstrations
 * 
 * This program runs through all pointer operations:
 * - Dereference (*) and address-of (&)
 * - NULL_PTR handling
 * - Pointer arithmetic
 * - Array access via base pointer
 * - Const pointer variations
 */

#include "Platform_Types.h"
#include "Dio_Types.h"

/* External functions from pointer_demo.c */
extern void demonstrate_dereference_and_address(void);
extern void demonstrate_null_ptr(void);
extern void demonstrate_pointer_arithmetic(void);
extern void demonstrate_array_base_pointer(void);
extern void demonstrate_const_pointers(void);
extern void run_all_pointer_demonstrations(void);

/* External data for inspection */
extern uint32 demo_addresses[10];
extern uint32 demo_values[10];
extern uint32 demo_index;

/**
 * @brief Main function
 * 
 * Runs all pointer demonstrations with breakpoints for inspection
 */
int main(void)
{
    /* ========================================
       INTRODUCTION BREAKPOINT
       
       Before running demos, let's understand what we'll see.
       
       GDB Commands:
       (gdb) print sizeof(uint8)
       (gdb) print sizeof(uint16)
       (gdb) print sizeof(uint32)
       (gdb) print sizeof(uint8*)
       
       OBSERVE:
       - All pointer types are same size (4 bytes on ARM Cortex-M3)
       - But what they point TO has different sizes!
       ======================================== */
    
    /* NOTE: was `__asm volatile("bkpt #0");`. `make gdb` sets a
     * breakpoint on `main` (a function-name breakpoint, not a raw
     * trap instruction), and this line is the first real statement
     * in main() -- so GDB's breakpoint and this bkpt sat at the exact
     * same address. Stepping past GDB's own breakpoint required
     * executing the real underlying instruction, which was itself a
     * debug trap with no debugger-side handler for it -- causing
     * `continue` to hang indefinitely. A plain nop is a safe no-op
     * for GDB to land on and step past. */
    __asm volatile("nop");
    
    /* ========================================
       RUN ALL DEMONSTRATIONS
       
       Each demo has its own breakpoint.
       Step through and examine variables!
       ======================================== */
    
    run_all_pointer_demonstrations();
    
    /* ========================================
       FINAL ANALYSIS BREAKPOINT
       
       GDB Commands:
       (gdb) print demo_addresses
       (gdb) print demo_values
       (gdb) print demo_index
       
       ANALYZE:
       - How many operations were recorded?
       - What do the addresses look like?
       - Can you match addresses to variables?
       ======================================== */
    
    __asm volatile("nop");
    
    /* Main loop */
    while (1) {
        __asm volatile("nop");
    }
    
    return 0;
}
