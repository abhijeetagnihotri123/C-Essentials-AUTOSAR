/**
 * @file linker.ld
 * @brief Linker script for TI Stellaris LM3S6965EVB
 * 
 * Memory layout for stack analysis exercise:
 * - Flash: 256KB at 0x00000000
 * - RAM:   64KB  at 0x20000000
 * - Stack: 8KB   at top of RAM (grows downward)
 */

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 256K
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 64K
}

/* Stack configuration for analysis */
PROVIDE(__stack_size__ = 8K);
PROVIDE(__stack_start__ = ORIGIN(RAM) + LENGTH(RAM));
PROVIDE(__stack_end__ = __stack_start__ - __stack_size__);

SECTIONS
{
    /* Code and constants in Flash */
    .text :
    {
        KEEP(*(.isr_vector))
        *(.text)
        *(.text.*)
        *(.rodata)
        *(.rodata.*)
        . = ALIGN(4);
        __text_end__ = .;
    } > FLASH

    /* Initialized data (copied from Flash to RAM at startup) */
    .data : AT(__text_end__)
    {
        __data_start__ = .;
        *(.data)
        *(.data.*)
        . = ALIGN(4);
        __data_end__ = .;
    } > RAM

    /* Uninitialized data (zeroed at startup) */
    .bss :
    {
        __bss_start__ = .;
        *(.bss)
        *(.bss.*)
        *(COMMON)
        . = ALIGN(4);
        __bss_end__ = .;
    } > RAM

    /* Stack grows downward from top of RAM
     *
     * NOTE: this section deliberately does NOT try to "reserve" the
     * heap/stack gap by advancing the location counter with something
     * like ". = . + (__stack_end__ - __heap_start__);". That expression
     * is self-referential (it depends on '.' both directly and via
     * __heap_start__, which was just derived from '.'), and GNU ld
     * evaluates location-counter expressions across MULTIPLE passes
     * while resolving final addresses. On a later pass this can resolve
     * inconsistently -- producing either a small backward step
     * ("cannot move location counter backwards") or, as seen here, a
     * wildly wrong huge value that makes the section appear to overflow
     * RAM by hundreds of megabytes. Reserving the gap between
     * __bss_end__ and the stack top doesn't actually require moving '.'
     * at all, since that address range isn't occupied by any real
     * section content -- it's just free RAM the stack grows down into
     * at runtime. See the plain symbol assignments below, outside any
     * section body, which never touch the location counter.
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
 * Plain top-level assignments, NOT inside a SECTIONS output block, so
 * they never move the location counter -- they just label addresses
 * already fully known from __bss_end__ (set above) and
 * __stack_end__/__stack_start__ (computed from ORIGIN/LENGTH near the
 * top of this file).
 */
__heap_start__ = __bss_end__;
__heap_end__   = __stack_end__;

/* Exported symbols for stack monitoring */
PROVIDE(__flash_start__ = ORIGIN(FLASH));
PROVIDE(__flash_size__ = LENGTH(FLASH));
PROVIDE(__ram_start__ = ORIGIN(RAM));
PROVIDE(__ram_size__ = LENGTH(RAM));
