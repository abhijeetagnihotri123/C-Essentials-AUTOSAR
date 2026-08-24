/**
 * linker_basic.ld
 * 
 * This is the BASIC linker script from Exercise 1.
 * It has simple memory layout with no protection or special regions.
 * 
 * LEARNING GOALS:
 * - Understand MEMORY directive (defines available memory)
 * - Understand SECTIONS directive (places code/data)
 * - See default variable placement
 * 
 * This is your STARTING POINT. You'll modify this in the exercise!
 */

/* ============================================
   MEMORY DIRECTIVE
   
   Q: What does this section define?
   A: The physical memory regions available on the chip
   
   Format:
   name (permissions) : ORIGIN = address, LENGTH = size
   
   Permissions:
   r = readable
   w = writable  
   x = executable
   ============================================ */

MEMORY
{
    /* Flash memory - 256KB starting at address 0x00000000 
     * Used for: CODE and CONST data
     * Permissions: rx (readable, executable)
     */
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 256K
    
    /* SRAM memory - 64KB starting at address 0x20000000
     * Used for: DATA, BSS, STACK
     * Permissions: rwx (readable, writable, executable)
     * 
     * NOTE: In this basic version, ALL RAM is treated the same.
     * There's no distinction between:
     * - Regular variables
     * - Critical variables  
     * - Protected data
     * 
     * QUESTION: Is this safe for critical systems?
     * THINK: What if a bug corrupts memory?
     */
    SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 64K
}

/* ============================================
   SECTIONS DIRECTIVE
   
   Q: What does this section define?
   A: WHERE to place different parts of your program
   
   The linker reads your compiled .o files and arranges
   them into these sections.
   ============================================ */

SECTIONS
{
    /* ========================================
       .text SECTION - CODE segment
       Goes to: FLASH
       Contains: All function code
       ======================================== */
    .text :
    {
        KEEP(*(.isr_vector))  /* Vector table MUST be first */
        *(.text)              /* All function code */
        *(.text*)             /* All function code variants */
        *(.rodata)            /* Read-only data (const) */
        *(.rodata*)           /* Read-only data variants */
    } > FLASH
    
    /* The "> FLASH" means: put this section in FLASH memory */
    
    /* ========================================
       .data SECTION - Initialized variables
       Goes to: SRAM (but initial values stored in FLASH)
       Contains: Global variables with initial values
       ======================================== */
    .data :
    {
        _sdata = .;           /* Mark start of data in RAM */
        *(.data)              /* All initialized data */
        *(.data*)
        _edata = .;           /* Mark end of data */
    } > SRAM AT > FLASH
    
    /* The "> SRAM AT > FLASH" means:
     * - Run from SRAM (runtime address)
     * - But store initial values in FLASH (load address)
     * - Startup code copies FLASH → SRAM
     */
    
    /* ========================================
       .bss SECTION - Uninitialized variables  
       Goes to: SRAM
       Contains: Global variables without initial values
       ======================================== */
    .bss :
    {
        _sbss = .;            /* Mark start of BSS */
        *(.bss)               /* All uninitialized data */
        *(.bss*)
        *(COMMON)
        _ebss = .;            /* Mark end of BSS */
    } > SRAM
    
    /* Startup code zeros this section before main() */
    
    /* ========================================
       STACK - Grows downward from top of RAM
       ======================================== */
    _estack = ORIGIN(SRAM) + LENGTH(SRAM);
}

/* ============================================
   PROBLEMS WITH THIS BASIC LAYOUT:
   
   1. ALL variables go to same SRAM region
      - No distinction between critical vs non-critical
      - A buffer overflow can corrupt anything!
   
   2. NO memory protection
      - If code writes to wrong address, it can damage
        critical configuration or state variables
   
   3. NO separation of concerns
      - Configuration mixed with runtime state
      - Hard to protect or verify critical data
   
   QUESTION: How can we improve this for safety-critical
   systems like automotive (AUTOSAR)?
   
   HINT: Think about separating memory into regions...
   ============================================ */
