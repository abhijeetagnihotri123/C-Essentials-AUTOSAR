/**
 * @file memory_demo.c
 * @brief Demonstrates linker-controlled memory placement
 * 
 * KEY CONCEPT: Variable naming controls memory placement!
 * 
 * This file shows how the LINKER SCRIPT (not C code) decides
 * where variables go in memory based on their NAMES.
 * 
 * IMPORTANT: We're NOT using __attribute__((section()))
 * The linker script pattern matching does ALL the work!
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/* ============================================
   SECTION 1: PROTECTED DATA
   
   These variables have special naming patterns that
   match the linker script rules in linker_protected.ld
   
   Pattern matching in linker script:
   - *(.data.protected)
   - *(.data.safety*)
   - *(.data.*_protected)
   - *(.data.calibration*)
   
   Q: What happens when you compile with linker_basic.ld?
   A: These go to normal SRAM (no protection)
   
   Q: What happens when you compile with linker_protected.ld?
   A: These go to PROTECTED_RAM region!
   
   The SAME C code, different linker script = different placement!
   ============================================ */

/**
 * Safety-critical state machine state
 * 
 * Naming: "safety_" prefix
 * Linker matches: *(.data.safety*)
 * Goes to: PROTECTED_RAM (with linker_protected.ld)
 * 
 * Initial value: 0xCA11AB1E (hexadecimal for "CALIBABLE")
 * Note: In hex, we can only use digits 0-9 and letters A-F
 */
uint32_t safety_state = 0xCA11AB1E;

/**
 * Calibration value for sensor offset
 * 
 * Naming: "calibration_" prefix  
 * Linker matches: *(.data.calibration*)
 * Goes to: PROTECTED_RAM (with linker_protected.ld)
 */
int32_t calibration_sensor_offset = 1234;

/**
 * Watchdog timeout value
 * 
 * Naming: "_protected" suffix
 * Linker matches: *(.data.*_protected)
 * Goes to: PROTECTED_RAM (with linker_protected.ld)
 */
uint32_t watchdog_timeout_protected = 5000;

/**
 * CRC checksum for protected region
 * 
 * Naming: "safety_" prefix
 * Linker matches: *(.data.safety*)
 * Goes to: PROTECTED_RAM (with linker_protected.ld)
 */
uint32_t safety_region_crc = 0xDEADBEEF;

/* ============================================
   SECTION 2: PROTECTED BSS
   
   Same naming patterns, but uninitialized
   These also go to PROTECTED_RAM with protected linker script
   ============================================ */

/**
 * Safety event counter - uninitialized
 * 
 * Naming: "safety_" prefix
 * Linker matches: *(.bss.safety*)
 * Goes to: PROTECTED_RAM BSS section
 */
uint32_t safety_event_count;

/**
 * Protected initialization flag
 * 
 * Naming: "_protected" suffix
 * Linker matches: *(.bss.*_protected)
 * Goes to: PROTECTED_RAM BSS section
 */
bool system_initialized_protected;

/* ============================================
   SECTION 3: NORMAL DATA
   
   These variables use REGULAR names
   They DON'T match any protected patterns
   
   Result:
   - Go to normal SRAM with BOTH linker scripts
   - No special protection
   - Can be freely modified
   ============================================ */

/**
 * Regular runtime counter
 * 
 * Naming: No special pattern
 * Linker matches: *(.data) (catch-all)
 * Goes to: NORMAL_RAM
 */
uint32_t loop_counter = 0;

/**
 * Temporary buffer for processing
 * 
 * Naming: No special pattern
 * Linker matches: *(.data)
 * Goes to: NORMAL_RAM
 */
uint32_t temp_buffer = 0xABCD;

/**
 * Non-critical error count
 * 
 * Naming: No special pattern
 * Goes to: NORMAL_RAM
 */
uint32_t error_count = 100;

/* ============================================
   SECTION 4: NORMAL BSS
   
   Uninitialized regular variables
   ============================================ */

/**
 * Regular state flag
 */
bool processing_active;

/**
 * Runtime calculation result
 */
uint32_t calculation_result;

/* ============================================
   SECTION 5: CONST DATA (Flash)
   
   These always go to Flash regardless of linker script
   ============================================ */

/**
 * Configuration structure in Flash
 */
const uint32_t config_values[4] = {
    0x11111111,
    0x22222222,
    0x33333333,
    0x44444444
};

/* ============================================
   FUNCTIONS (CODE segment)
   ============================================ */

/**
 * @brief Initialize safety-critical system
 * 
 * This function initializes protected data.
 * After this runs, an MPU could make PROTECTED_RAM read-only!
 */
void safety_init(void)
{
    /* Initialize safety state */
    safety_state = 0xCA11AB1E;
    safety_event_count = 0;
    
    /* Mark as initialized */
    system_initialized_protected = true;
    
    /* Calculate CRC of protected region (simplified) */
    safety_region_crc = safety_state + 
                        (uint32_t)calibration_sensor_offset + 
                        watchdog_timeout_protected;
}

/**
 * @brief Normal runtime processing
 * 
 * This function modifies NORMAL variables.
 * Works fine even if PROTECTED_RAM is read-only.
 */
void normal_processing(void)
{
    if (!processing_active) {
        processing_active = true;
    }
    
    /* Update normal counters */
    loop_counter++;
    
    /* Do some calculation */
    calculation_result = loop_counter * 2;
    
    /* Use config from Flash */
    calculation_result += config_values[0];
}

/**
 * @brief Simulate safety event
 * 
 * PROBLEM: This tries to modify protected data!
 * 
 * With MPU enabled and PROTECTED_RAM set to read-only,
 * this would trigger a memory fault!
 */
void safety_event_handler(void)
{
    /* This is SAFE - reading protected data is OK */
    uint32_t current_state = safety_state;
    
    /* This is DANGEROUS - writing to protected data!
     * 
     * If MPU is configured correctly, this line would
     * trigger a HardFault exception.
     * 
     * In this demo (without MPU), it works but shows
     * the VULNERABILITY of unprotected systems.
     */
    safety_event_count++;  /* Writing to PROTECTED_RAM! */
    
    (void)current_state;  /* Prevent unused warning */
}

/**
 * @brief Demonstrate buffer overflow scenario
 * 
 * Shows WHY we need memory protection!
 */
void demonstrate_overflow_risk(void)
{
    /* Imagine this buffer overflow in normal RAM:
     * 
     * uint8_t buffer[16];
     * memcpy(buffer, data, 100);  // Oops! 100 > 16!
     * 
     * With linker_basic.ld:
     * - Overflow could corrupt safety_state!
     * - No protection, all in same SRAM
     * 
     * With linker_protected.ld:
     * - Protected data is in separate region
     * - Overflow in NORMAL_RAM can't reach PROTECTED_RAM
     * - Safety data remains intact!
     */
    
    /* For demo, just increment normal counter */
    error_count++;
}

/* ============================================
   MEMORY ANALYSIS QUESTIONS:
   
   After compiling with BOTH linker scripts, compare:
   
   1. With linker_basic.ld:
      - All variables in one SRAM region?
      - What are the addresses?
      - Are protected and normal vars mixed?
   
   2. With linker_protected.ld:
      - Are protected vars at 0x20000000-0x20001FFF?
      - Are normal vars at 0x20002000-0x2000DFFF?
      - Clear separation?
   
   3. Look at symbols.txt:
      - Find safety_state address
      - Find loop_counter address
      - How far apart are they?
   
   4. Think about safety:
      - Can overflow in temp_buffer reach safety_state?
      - How does memory layout affect this?
   
   5. Real-world application:
      - How would you configure MPU for this layout?
      - What regions would be read-only?
      - When would you set the protection?
   ============================================ */

/* ============================================
   KEY LEARNING POINTS:
   
   1. LINKER SCRIPT controls placement, NOT C code
      - Same .c file
      - Different .ld file
      - Different memory layout!
   
   2. NAMING CONVENTIONS matter
      - "safety_" prefix → protected
      - "calibration_" prefix → protected
      - Regular names → normal RAM
   
   3. MEMORY PROTECTION requires planning
      - Design memory regions
      - Write linker script
      - Use consistent naming
      - Configure MPU at runtime
   
   4. VERIFICATION is essential
      - Use objdump to verify placement
      - Check addresses match expectations
      - Ensure separation is maintained
   ============================================ */
