/**
 * @file startup.c
 * @brief Startup code with support for protected memory regions
 * 
 * This startup code is enhanced to handle:
 * 1. Normal .data and .bss sections
 * 2. Protected .data and .bss sections
 * 
 * LEARNING POINT:
 * The linker script defines the symbols (_sdata, _edata, etc.)
 * This C code uses those symbols to initialize memory correctly.
 */

#include <stdint.h>
#include <stddef.h>

/* ============================================
   External symbols from linker script
   
   These are NOT variables - they're MARKERS!
   The linker sets their addresses, we don't
   use their values.
   
   Usage: &_sdata gives us the address
   ============================================ */

/* Normal data section markers */
extern uint32_t _sdata;    /* Start of .data in RAM */
extern uint32_t _edata;    /* End of .data in RAM */
extern uint32_t _sbss;     /* Start of .bss */
extern uint32_t _ebss;     /* End of .bss */

/* Protected data section markers  
 * (only exist when using linker_protected.ld)
 * 
 * We use weak symbols so they can be missing when using linker_basic.ld
 * If the linker doesn't find them, they default to 0 (NULL)
 */
extern uint32_t _sprotected __attribute__((weak));
extern uint32_t _eprotected __attribute__((weak));
extern uint32_t _sprotected_bss __attribute__((weak));
extern uint32_t _eprotected_bss __attribute__((weak));

/* Stack pointer */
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

/* ============================================
   Vector table
   ============================================ */
__attribute__((section(".isr_vector")))
const uint32_t vector_table[] = {
    (uint32_t)&_estack,           /* Initial stack pointer */
    (uint32_t)Reset_Handler,      /* Reset handler */
    (uint32_t)NMI_Handler,        /* NMI handler */
    (uint32_t)HardFault_Handler,  /* Hard fault handler */
};

/**
 * @brief Reset handler - Entry point after reset
 * 
 * This function MUST:
 * 1. Copy initialized data from Flash to RAM
 * 2. Zero uninitialized data (BSS)
 * 3. Call main()
 * 
 * Enhanced to handle BOTH normal and protected sections!
 */
void Reset_Handler(void)
{
    uint32_t *dst;
    
    /* ========================================
       STEP 1: Initialize PROTECTED data
       (only if using linker_protected.ld)
       
       The __attribute__((weak)) on the extern declarations
       means these symbols can be missing. If linker_basic.ld
       is used, they'll be 0 (NULL).
       
       We check if they exist before using them!
       ======================================== */
    
    /* Check if protected sections exist in the linker script */
    if (&_sprotected != NULL && &_eprotected != NULL) {
        /* Copy protected .data from Flash to PROTECTED_RAM */
        dst = &_sprotected;
        while (dst < &_eprotected) {
            *dst++ = 0;  /* Simplified - real code would copy from Flash */
        }
    }
    
    /* Check if protected BSS section exists */
    if (&_sprotected_bss != NULL && &_eprotected_bss != NULL) {
        /* Zero protected .bss section */
        dst = &_sprotected_bss;
        while (dst < &_eprotected_bss) {
            *dst++ = 0;
        }
    }
    
    /* ========================================
       STEP 2: Initialize NORMAL data
       (works with both linker scripts)
       ======================================== */
    
    /* Copy normal .data from Flash to NORMAL_RAM */
    dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = 0;  /* Simplified */
    }
    
    /* Zero normal .bss section */
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0;
    }
    
    /* ========================================
       STEP 3: Call main
       ======================================== */
    main();
    
    /* If main returns, hang */
    while(1);
}

/* ============================================
   LEARNING QUESTIONS:
   
   1. What happens if we DON'T copy .data from Flash?
      - Variables wouldn't have correct initial values!
      - Random garbage in RAM
   
   2. What happens if we DON'T zero .bss?
      - Uninitialized variables have random values
      - C standard requires them to be zero!
   
   3. Why do protected and normal sections initialize separately?
      - They're in different RAM regions
      - Allows MPU to protect them differently
      - Can verify each region independently
   
   4. When would you set up MPU?
      - After data initialization (in main or before)
      - Before running application code
      - To protect PROTECTED_RAM from writes
   
   5. What happens if startup code has a bug?
      - EVERYTHING breaks!
      - This code runs BEFORE main()
      - Mistakes here are hard to debug
      - That's why it's kept simple and well-tested
   ============================================ */
