/**
 * linker_protected.ld
 * 
 * ADVANCED linker script with PROTECTED MEMORY REGIONS
 * 
 * This demonstrates how to separate memory for safety-critical systems.
 * Used in AUTOSAR and other automotive/aerospace applications.
 * 
 * KEY CONCEPT: Memory Protection Units (MPU)
 * Modern MCUs can protect memory regions. This linker script
 * prepares the memory layout for MPU configuration.
 */

/* ============================================
   MEMORY DIRECTIVE - Multiple RAM Regions
   
   We divide the 64KB SRAM into THREE regions:
   
   1. PROTECTED_RAM - Critical data (calibration, safety params)
   2. NORMAL_RAM    - Regular runtime variables
   3. STACK_RAM     - Stack space
   
   WHY? 
   - MPU can protect PROTECTED_RAM from accidental writes
   - Buffer overflows in NORMAL_RAM won't corrupt critical data
   - Stack overflow won't corrupt variables
   ============================================ */

MEMORY
{
    /* Flash - Same as before */
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 256K
    
    /* ========================================
       PROTECTED RAM - 8KB at start of SRAM
       
       Purpose: Store CRITICAL data that must not be corrupted
       Examples:
       - Calibration values
       - Safety state machines
       - Watchdog configuration
       - CRC checksums
       
       Address: 0x20000000 - 0x20001FFF (8KB)
       
       MPU Protection: Can be set to READ-ONLY after init
       ======================================== */
    PROTECTED_RAM (rw) : ORIGIN = 0x20000000, LENGTH = 8K
    
    /* ========================================
       NORMAL RAM - 48KB for regular use
       
       Purpose: Normal runtime variables
       Examples:
       - Loop counters
       - Temporary buffers
       - Non-critical state
       
       Address: 0x20002000 - 0x2000DFFF (48KB)
       ======================================== */
    NORMAL_RAM (rwx) : ORIGIN = 0x20002000, LENGTH = 48K
    
    /* ========================================
       STACK RAM - 8KB at end of SRAM
       
       Purpose: Function call stack
       
       Address: 0x2000E000 - 0x2000FFFF (8KB)
       
       Stack grows DOWN from 0x2000FFFF
       ======================================== */
    STACK_RAM (rw) : ORIGIN = 0x2000E000, LENGTH = 8K
}

/* ============================================
   SECTIONS DIRECTIVE - Where Variables Go
   ============================================ */

SECTIONS
{
    /* ========================================
       CODE SECTION - Same as before
       ======================================== */
    .text :
    {
        KEEP(*(.isr_vector))
        *(.text)
        *(.text*)
        *(.rodata)      /* Regular const data */
        *(.rodata*)
    } > FLASH
    
    /* ========================================
       PROTECTED DATA - Critical variables
       
       This section goes to PROTECTED_RAM!
       
       Which variables go here?
       - Look for variables named *_protected*
       - Look for variables in .data.protected section
       - Variables critical for safety
       ======================================== */
    .protected_data :
    {
        _sprotected = .;              /* Start marker */
        
        /* Pattern matching - put these in protected RAM */
        *(.data.protected)            /* Explicitly marked */
        *(.data.safety*)              /* Safety-related */
        *(.data.*_protected)          /* Named with _protected */
        *(.data.calibration*)         /* Calibration data */
        
        _eprotected = .;              /* End marker */
    } > PROTECTED_RAM AT > FLASH
    
    /* ========================================
       PROTECTED BSS - Uninitialized critical vars
       ======================================== */
    .protected_bss :
    {
        _sprotected_bss = .;
        *(.bss.protected)
        *(.bss.safety*)
        *(.bss.*_protected)
        _eprotected_bss = .;
    } > PROTECTED_RAM
    
    /* ========================================
       NORMAL DATA - Regular initialized variables
       
       This goes to NORMAL_RAM
       All variables NOT in protected sections
       ======================================== */
    .data :
    {
        _sdata = .;
        *(.data)                      /* All remaining .data */
        *(.data*)
        _edata = .;
    } > NORMAL_RAM AT > FLASH
    
    /* ========================================
       NORMAL BSS - Regular uninitialized variables
       ======================================== */
    .bss :
    {
        _sbss = .;
        *(.bss)                       /* All remaining .bss */
        *(.bss*)
        *(COMMON)
        _ebss = .;
    } > NORMAL_RAM
    
    /* ========================================
       STACK - Uses dedicated STACK_RAM region
       ======================================== */
    _estack = ORIGIN(STACK_RAM) + LENGTH(STACK_RAM);
}

/* ============================================
   MEMORY LAYOUT VISUALIZATION:
   
   0x00000000  ┌─────────────────────────┐
               │      FLASH (256KB)      │
               │  - Code (.text)         │
               │  - Const (.rodata)      │
               │  - Init values (.data)  │
   0x0003FFFF  └─────────────────────────┘
   
   0x20000000  ┌─────────────────────────┐
               │  PROTECTED_RAM (8KB)    │ ← CRITICAL DATA
               │  - Calibration          │   MPU: Read-only
               │  - Safety params        │   after init
   0x20001FFF  ├─────────────────────────┤
               │                         │
               │   NORMAL_RAM (48KB)     │ ← REGULAR DATA
               │  - Runtime variables    │   MPU: Read/write
               │  - Buffers              │   freely
               │                         │
   0x2000DFFF  ├─────────────────────────┤
               │    STACK_RAM (8KB)      │ ← STACK
               │  (grows downward)       │   MPU: Stack guard
               │         ↓               │
   0x2000FFFF  └─────────────────────────┘
   
   ============================================ */

/* ============================================
   HOW DOES THE LINKER USE THIS?
   
   1. Compiler creates .o files with sections:
      - .text (code)
      - .data (initialized vars)
      - .bss (uninitialized vars)
      
   2. Linker reads this script and:
      - Matches sections by name pattern
      - Places them in specified memory regions
      - Generates addresses
      
   3. Variable naming matters!
      - If you name a variable "safety_state"
      - It matches pattern "*(.data.safety*)"
      - Linker puts it in PROTECTED_RAM
      - You didn't write ANY special code!
      
   4. Startup code uses the markers:
      - Copies protected data: _sprotected → _eprotected
      - Zeros protected BSS: _sprotected_bss → _eprotected_bss
      - Copies normal data: _sdata → _edata
      - Zeros normal BSS: _sbss → _ebss
   ============================================ */

/* ============================================
   SAFETY BENEFITS:
   
   1. Isolation:
      - Critical data separated from normal data
      - Buffer overflow in normal RAM can't corrupt
        calibration values in protected RAM
   
   2. MPU Protection:
      - After initialization, make PROTECTED_RAM read-only
      - CPU hardware prevents accidental writes
      - Even if software has a bug!
   
   3. Verification:
      - Can checksum PROTECTED_RAM separately
      - Know exactly where critical data lives
      - Tools can verify correct placement
   
   4. AUTOSAR Compliance:
      - Required for ASIL-C and higher
      - Memory protection is mandatory
      - This linker script enables it
   ============================================ */
