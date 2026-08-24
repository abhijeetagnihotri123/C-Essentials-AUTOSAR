/**
 * @file startup.c
 * @brief Minimal startup code for TI Stellaris LM3S6965EVB
 * 
 * This startup code:
 * 1. Sets up the interrupt vector table
 * 2. Initializes RAM (.data and .bss sections)
 * 3. Calls main() function
 */

#include <stdint.h>

/* External symbols from linker script */
extern uint32_t __stack_start__;
extern uint32_t __data_start__, __data_end__, __text_end__;
extern uint32_t __bss_start__, __bss_end__;

/* Forward declarations */
void Reset_Handler(void);
void Default_Handler(void);
int main(void);

/**
 * @brief Interrupt vector table
 * 
 * ARM Cortex-M3 vector table format.
 */
__attribute__((section(".isr_vector")))
const void * vector_table[] = {
    &__stack_start__,               /* Initial Stack Pointer */
    Reset_Handler,                  /* Reset Handler */
    Default_Handler,                /* NMI Handler */
    Default_Handler,                /* Hard Fault Handler */
    Default_Handler,                /* MPU Fault Handler */
    Default_Handler,                /* Bus Fault Handler */
    Default_Handler,                /* Usage Fault Handler */
    0,                              /* Reserved */
    0,                              /* Reserved */
    0,                              /* Reserved */
    0,                              /* Reserved */
    Default_Handler,                /* SVCall Handler */
    Default_Handler,                /* Debug Monitor Handler */
    0,                              /* Reserved */
    Default_Handler,                /* PendSV Handler */
    Default_Handler,                /* SysTick Handler */
};

/**
 * @brief Reset handler - first code executed after reset
 */
void Reset_Handler(void)
{
    uint32_t *src, *dst;
    
    /* Copy initialized data from Flash to RAM */
    src = &__text_end__;
    dst = &__data_start__;
    while (dst < &__data_end__) {
        *dst++ = *src++;
    }
    
    /* Zero uninitialized data in RAM */
    dst = &__bss_start__;
    while (dst < &__bss_end__) {
        *dst++ = 0;
    }
    
    /* Call main function */
    main();
    
    /* Should never return */
    while(1) {
        __asm volatile("nop");
    }
}

/**
 * @brief Default interrupt handler
 *
 * NOTE: deliberately does NOT use "bkpt". BKPT is a debug-trap
 * instruction -- it only does something useful when a debugger is
 * attached to catch it (e.g. under `make debug` + GDB). Under a
 * headless run (`make run`, no debugger attached), executing BKPT
 * itself immediately faults. Since this handler is wired to every
 * fault/exception vector -- including HardFault itself -- that means:
 * some exception fires -> enters here -> BKPT faults -> tries to
 * escalate to HardFault -> HardFault vector is ALSO this handler ->
 * BKPT faults again -> unrecoverable double-fault lockup. That's
 * exactly the "Lockup: can't escalate 3 to HardFault" crash this
 * project was hitting under `make run`.
 *
 * A plain spin loop is safe in both cases: under `make debug` you can
 * still attach GDB, interrupt it manually (Ctrl+C), and inspect
 * registers/call stack to see which vector got you here -- you just
 * don't get an automatic breakpoint. Under `make run` it simply halts
 * instead of crashing.
 */
void Default_Handler(void)
{
    /* Infinite loop - indicates unexpected interrupt/fault.
     * Safe to hit with or without a debugger attached. */
    while(1) {
        __asm volatile("nop");
    }
}
