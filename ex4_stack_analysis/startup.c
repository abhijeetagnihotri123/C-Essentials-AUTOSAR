/**
 * @file startup.c
 * @brief Minimal startup code for TI Stellaris LM3S6965EVB
 * 
 * This startup code:
 * 1. Sets up the interrupt vector table
 * 2. Initializes RAM (.data and .bss sections)
 * 3. Configures stack pointer
 * 4. Calls main()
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
 * First entry is initial stack pointer.
 * Second entry is reset handler address.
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
    /* External Interrupts (not used in this demo) */
};

/**
 * @brief Reset handler - first code executed after reset
 * 
 * LEARNING POINT:
 * This function runs before main(). It sets up the C runtime
 * environment by copying initial values to RAM and zeroing
 * uninitialized variables.
 */
void Reset_Handler(void)
{
    uint32_t *src, *dst;
    
    /* Copy initialized data from Flash to RAM (.data section) */
    src = &__text_end__;
    dst = &__data_start__;
    while (dst < &__data_end__) {
        *dst++ = *src++;
    }
    
    /* Zero uninitialized data in RAM (.bss section) */
    dst = &__bss_start__;
    while (dst < &__bss_end__) {
        *dst++ = 0;
    }
    
    /* Call main function */
    main();
    
    /* Should never return, but if it does, loop forever */
    while(1) {
        __asm volatile("nop");
    }
}

/**
 * @brief Default interrupt handler
 * 
 * All unused interrupts point here.
 * In a real AUTOSAR system, this would report the error
 * to the Diagnostic Event Manager.
 */
void Default_Handler(void)
{
    /* Infinite loop - indicates unexpected interrupt */
    while(1) {
        __asm volatile("nop");  
    }
}
