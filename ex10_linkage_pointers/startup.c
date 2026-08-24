/**
 * @file startup.c
 * @brief Minimal startup code for Cortex-M3
 * 
 * This file:
 * - Defines the vector table
 * - Copies .data from Flash to RAM
 * - Zeros the .bss section
 * - Calls main()
 */

#include <stdint.h>

/* External symbols from linker script */
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;
extern uint32_t _estack;

/* Main function */
extern int main(void);

/* Default handler for unused interrupts */
void Default_Handler(void)
{
    while(1);
}

/* System handlers */
void Reset_Handler(void);
void NMI_Handler(void) __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));

/* Vector table */
__attribute__((section(".isr_vector")))
const uint32_t vector_table[] = {
    (uint32_t)&_estack,        /* Initial stack pointer */
    (uint32_t)Reset_Handler,   /* Reset handler */
    (uint32_t)NMI_Handler,     /* NMI handler */
    (uint32_t)HardFault_Handler, /* Hard fault handler */
    /* Add more handlers as needed */
};

/**
 * @brief Reset handler - Entry point after reset
 * 
 * This function:
 * 1. Copies initialized data from Flash to RAM
 * 2. Zeros uninitialized data (BSS)
 * 3. Calls main()
 */
void Reset_Handler(void)
{
    uint32_t *src, *dst;
    
    /* Copy .data section from Flash to RAM */
    src = &_edata;  /* Load address in Flash */
    dst = &_sdata;  /* Runtime address in RAM */
    
    while (dst < &_edata) {
        *dst++ = *src++;
    }
    
    /* Zero .bss section */
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0;
    }
    
    /* Call main */
    main();
    
    /* Hang if main returns */
    while(1);
}
