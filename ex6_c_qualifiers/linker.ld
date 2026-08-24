/**
 * Linker Script for TI Stellaris LM3S6965EVB
 * Defines memory layout for Cortex-M3
 */

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 256K
    SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 64K
}

SECTIONS
{
    /* CODE segment - functions go here */
    .text :
    {
        KEEP(*(.isr_vector))  /* Vector table first */
        *(.text)              /* Program code */
        *(.text*)
        *(.rodata)            /* Read-only data */
        *(.rodata*)
    } > FLASH

    /* DATA segment - initialized variables */
    .data :
    {
        _sdata = .;           /* Start of data in RAM */
        *(.data)
        *(.data*)
        _edata = .;           /* End of data */
    } > SRAM AT > FLASH

    /* BSS segment - uninitialized variables */
    .bss :
    {
        _sbss = .;            /* Start of BSS */
        *(.bss)
        *(.bss*)
        *(COMMON)
        _ebss = .;            /* End of BSS */
    } > SRAM

    /* Stack grows down from top of RAM */
    _estack = ORIGIN(SRAM) + LENGTH(SRAM);
}
