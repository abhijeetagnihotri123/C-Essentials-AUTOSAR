/**
 * linker.ld for Exercise 3: Stack Growth Demonstration
 * TI Stellaris LM3S6965EVB (ARM Cortex-M3)
 * 
 * This linker script is designed to make stack behavior VISIBLE.
 * 
 * KEY LEARNING POINT:
 * The stack starts at the TOP of RAM and grows DOWNWARD.
 * We'll prove this by observing variable addresses in GDB!
 */

MEMORY
{
    /* Flash memory - 256KB */
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 256K
    
    /* SRAM memory - 64KB
     * 
     * IMPORTANT: Stack grows DOWN from the top!
     * 
     * Memory Layout:
     * 0x20000000 ┌─────────────────┐ ← Start of RAM
     *            │                 │
     *            │  .data / .bss   │ ← Variables grow UP
     *            │                 │
     *            │  (free space)   │
     *            │                 │
     *            │                 │
     *            │   Stack         │ ← Stack grows DOWN
     * 0x20010000 └─────────────────┘ ← End of RAM (top of stack)
     */
    SRAM (rwx) : ORIGIN = 0x20000000, LENGTH = 64K
}

SECTIONS
{
    /* CODE segment in Flash */
    .text :
    {
        KEEP(*(.isr_vector))
        *(.text)
        *(.text*)
        *(.rodata)
        *(.rodata*)
    } > FLASH
    
    /* DATA segment - initialized variables */
    .data :
    {
        _sdata = .;
        *(.data)
        *(.data*)
        _edata = .;
    } > SRAM AT > FLASH

    /* Flash address where .data's initial values actually live.
     * Reset_Handler needs this to copy real initializers from Flash
     * to RAM -- without it, there's no way for C code to know where
     * the Flash-resident copy of .data starts, and "copying" .data
     * degrades into just zeroing it (silently discarding any nonzero
     * initial values). */
    _sidata = LOADADDR(.data);
    
    /* BSS segment - uninitialized variables */
    .bss :
    {
        _sbss = .;
        *(.bss)
        *(.bss*)
        *(COMMON)
        _ebss = .;
    } > SRAM
    
    /* ========================================
       STACK - The Star of This Exercise!
       
       Stack Pointer (SP) starts here and grows DOWN.
       
       Formula: _estack = top of RAM
       
       ARM Cortex-M3 behavior:
       - SP initialized to _estack at reset
       - Function call: SP decreases (pushes data)
       - Function return: SP increases (pops data)
       
       Q: Why does stack grow downward?
       A: ARM architecture design. It's a convention,
          but it's consistent across ARM cores.
       ======================================== */
    
    /* Stack pointer starts at TOP of RAM and grows DOWN */
    _estack = ORIGIN(SRAM) + LENGTH(SRAM);
    
    /* For this exercise, let's also mark where stack region begins
     * This helps students visualize the stack area */
    _sstack = _ebss;  /* Stack starts after BSS */
}

/* ============================================
   VISUALIZATION OF MEMORY LAYOUT:
   
   FLASH (0x00000000 - 0x0003FFFF):
   ┌─────────────────────────────────┐
   │ .text (CODE)                    │
   │ .rodata (CONST)                 │
   │ .data loadable image            │
   └─────────────────────────────────┘
   
   SRAM (0x20000000 - 0x2000FFFF):
   
   0x20000000  ┌─────────────────────┐
               │ .data               │ ← Initialized globals
   0x20000XXX  ├─────────────────────┤
               │ .bss                │ ← Uninitialized globals
   0x20000YYY  ├─────────────────────┤
               │                     │
               │  (Unused/Heap)      │ ← Free space
               │                     │
   0x2000ZZZZ  ├─────────────────────┤
               │      ↓ STACK ↓      │ ← Stack grows DOWN
               │                     │
               │  Local variables    │
               │  Return addresses   │
               │  Saved registers    │
   0x20010000  └─────────────────────┘ ← _estack (SP starts here)
                     ↑
                Initial Stack Pointer
   
   KEY INSIGHT:
   When main() is called, SP ≈ 0x20010000
   When main() calls func1(), SP decreases (e.g., 0x2000FFF0)
   When func1() calls func2(), SP decreases more (e.g., 0x2000FFE0)
   
   Stack is growing DOWNWARD (from high addresses to low)!
   ============================================ */
