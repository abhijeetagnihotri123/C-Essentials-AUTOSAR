/**
 * @file linker.ld
 * @brief Linker script for TI Stellaris LM3S6965EVB
 * 
 * Memory layout for AUTOSAR type demonstration:
 * - Flash: 256KB at 0x00000000
 * - RAM:   64KB  at 0x20000000
 * - Stack: 8KB   at top of RAM
 */

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 256K
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 64K
}

/* Stack configuration */
/* Main Stack (MSP) - 2K */
PROVIDE(__stack_size__ = 2K);
PROVIDE(__stack_start__ = ORIGIN(RAM) + LENGTH(RAM));
PROVIDE(__stack_end__ = __stack_start__ - __stack_size__);

/* Task 1 Stack (PSP) - 1K */
PROVIDE(__t1_stack_size__ = 1K);
PROVIDE(__t1_stack_start__ = __stack_end__);
PROVIDE(__t1_stack_end__ = __t1_stack_start__ - __t1_stack_size__);

/* Task 2 Stack (PSP) - 1K */
PROVIDE(__t2_stack_size__ = 1K);
PROVIDE(__t2_stack_start__ = __t1_stack_end__);
PROVIDE(__t2_stack_end__ = __t2_stack_start__ - __t2_stack_size__);

/* Task 3 Stack (PSP) - 1K */
PROVIDE(__t3_stack_size__ = 1K);
PROVIDE(__t3_stack_start__ = __t2_stack_end__);
PROVIDE(__t3_stack_end__ = __t3_stack_start__ - __t3_stack_size__);

/* Task 4 Stack (PSP) - 1K */
PROVIDE(__t4_stack_size__ = 1K);
PROVIDE(__t4_stack_start__ = __t3_stack_end__);
PROVIDE(__t4_stack_end__ = __t4_stack_start__ - __t4_stack_size__);

/* Idle Stack (PSP) - 1K */
PROVIDE(__idle_stack_size__ = 1K);
PROVIDE(__idle_stack_start__ = __t4_stack_end__);
PROVIDE(__idle_stack_end__ = __idle_stack_start__ - __idle_stack_size__);


/* Scheduler task Stack - 1K */
PROVIDE(__scheduler_stack_size__ = 1K);
PROVIDE(__scheduler_stack_start__ = __idle_stack_end__);
PROVIDE(__scheduler_stack_end__ = __scheduler_stack_start__ - __scheduler_stack_size__);



SECTIONS
{
    /* Interrupt vector table */
    .isr_vector :
    {
        KEEP(*(.isr_vector))
        . = ALIGN(4);
    } > FLASH

    /* Code and constants in Flash */
    .text :
    {
        *(.text)
        *(.text.*)
        *(.rodata)
        *(.rodata.*)
        . = ALIGN(4);
        _etext = .;
    } > FLASH

    /* Initialized data (copied from Flash to RAM at startup) */
    .data : 
    {
        _sidata = LOADADDR(.data); /*use this instead of _etext as it is much*/ 
        _sdata = .;
        *(.data)
        *(.data.*)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT>FLASH
    /* Uninitialized data (zeroed at startup) */
    .bss :
    {
        _sbss = .;
        *(.bss)
        *(.bss.*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > RAM

    /* Stack area
     *
     * NOTE: this section deliberately does NOT try to "reserve" the
     * heap/stack gap by advancing the location counter with something
     * like ". = . + (__stack_end__ - __heap_start__);". That expression
     * is self-referential (it depends on '.' both directly and via
     * __heap_start__, which was just derived from '.'), and GNU ld
     * evaluates location-counter expressions across MULTIPLE passes
     * while resolving final addresses. On a later pass this can resolve
     * inconsistently and produce a small backward step -- exactly the
     * "cannot move location counter backwards" error. Reserving the gap
     * between __bss_end__ and the stack top doesn't actually require
     * moving '.' at all, since that address range isn't occupied by any
     * real section content -- it's just free RAM the stack will grow
     * down into at runtime. See the plain symbol assignments below,
     * outside any section body, which never touch the location counter.
     */
    .stack (NOLOAD) :
    {
        . = ALIGN(8);
    } > RAM

    /* Debug sections (not loaded to target) */
    .debug_info     0 : { *(.debug_info) }
    .debug_abbrev   0 : { *(.debug_abbrev) }
    .debug_line     0 : { *(.debug_line) }
    .debug_str      0 : { *(.debug_str) }
    .debug_frame    0 : { *(.debug_frame) }
}

/* Heap/stack boundary symbols.
 *
 * These are plain top-level assignments, NOT inside a SECTIONS output
 * block, so they never move the location counter -- they just label
 * addresses that are already fully known from __bss_end__ (set above)
 * and __stack_end__/__stack_start__ (computed from ORIGIN/LENGTH near
 * the top of this file). This sidesteps the multi-pass evaluation issue
 * entirely.
 */
__heap_start__ = _ebss;
__heap_end__   = __stack_end__;

/* Memory region symbols */
PROVIDE(__flash_start__ = ORIGIN(FLASH));
PROVIDE(__flash_size__ = LENGTH(FLASH));
PROVIDE(__ram_start__ = ORIGIN(RAM));
PROVIDE(__ram_size__ = LENGTH(RAM));
