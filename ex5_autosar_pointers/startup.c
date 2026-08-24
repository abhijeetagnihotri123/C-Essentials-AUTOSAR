/**
 * @file startup.c
 * @brief Startup code for ex4_autosar_pointers (TI Stellaris LM3S6965EVB)
 *
 * NOTE ON PROVENANCE: the previous version of this file was copy/pasted
 * from ex3_stack_analysis (its own header comment said so directly) and
 * had two real bugs as a result:
 *
 *   1. The vector table only had 4 entries (SP, Reset, NMI, HardFault).
 *      Cortex-M3 needs 16. Any exception in the missing range
 *      (MemManage, BusFault, UsageFault, SVCall, DebugMon, PendSV,
 *      SysTick) would read past the end of the array and jump to
 *      whatever bytes the linker happened to place next in Flash --
 *      i.e. execute garbage as code.
 *
 *   2. Reset_Handler's ".data copy" loop actually zeroed .data instead
 *      of copying it from Flash -- it never referenced a Flash load
 *      address at all. Fixed alongside the linker script, which now
 *      exposes _sidata (the real Flash address of .data's initializer
 *      image) via LOADADDR(.data).
 */

#include <stdint.h>

/* Linker script symbols */
extern uint32_t _sidata;              /* Flash: where .data's initial values live */
extern uint32_t _sdata, _edata;       /* RAM: .data bounds */
extern uint32_t _sbss, _ebss;         /* RAM: .bss bounds */
extern uint32_t _estack;              /* RAM: top of stack */

/* Forward declarations */
void Reset_Handler(void);
void Default_Handler(void);
extern int main(void);

/**
 * @brief Interrupt vector table (ARM Cortex-M3, full 16 entries)
 */
__attribute__((section(".isr_vector")))
const void * vector_table[] = {
    &_estack,           /* 0:  Initial Stack Pointer */
    Reset_Handler,       /* 1:  Reset Handler */
    Default_Handler,     /* 2:  NMI Handler */
    Default_Handler,     /* 3:  Hard Fault Handler */
    Default_Handler,     /* 4:  MPU Fault Handler */
    Default_Handler,     /* 5:  Bus Fault Handler */
    Default_Handler,     /* 6:  Usage Fault Handler */
    0,                    /* 7:  Reserved */
    0,                    /* 8:  Reserved */
    0,                    /* 9:  Reserved */
    0,                    /* 10: Reserved */
    Default_Handler,     /* 11: SVCall Handler */
    Default_Handler,     /* 12: Debug Monitor Handler */
    0,                    /* 13: Reserved */
    Default_Handler,     /* 14: PendSV Handler */
    Default_Handler,     /* 15: SysTick Handler */
};

/**
 * @brief Reset handler - first code executed after reset
 */
void Reset_Handler(void)
{
    uint32_t *src, *dst;

    /* Copy initialized data from Flash (_sidata) to RAM (.data) */
    src = &_sidata;
    dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }

    /* Zero uninitialized data in RAM (.bss) */
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0;
    }

    /* Call main function */
    main();

    /* Should never return, but if it does, loop forever */
    while (1) {
        __asm volatile("nop");
    }
}

/**
 * @brief Default interrupt handler
 *
 * NOTE: deliberately does NOT use "bkpt". BKPT is a debug-trap
 * instruction -- it only does something useful when a debugger is
 * attached to catch it. Under a headless run (no debugger), executing
 * BKPT itself immediately faults; since this handler is wired to
 * every fault/exception vector including HardFault itself, that can
 * cascade into an unrecoverable double-fault lockup. A plain spin
 * loop is safe whether or not a debugger is attached -- you can still
 * attach GDB and interrupt it manually (Ctrl+C) to see which vector
 * got you here.
 */
void Default_Handler(void)
{
    while (1) {
        __asm volatile("nop");
    }
}
