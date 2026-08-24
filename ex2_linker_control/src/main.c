/**
 * @file main.c
 * @brief Main application for memory protection demonstration
 * 
 * This application demonstrates the difference between:
 * 1. linker_basic.ld - All variables in one SRAM region
 * 2. linker_protected.ld - Protected vs normal RAM regions
 */

#include <stdint.h>
#include <stdbool.h>

/* External functions from memory_demo.c */
extern void safety_init(void);
extern void normal_processing(void);
extern void safety_event_handler(void);
extern void demonstrate_overflow_risk(void);

/* External variables - for inspection in GDB */
extern uint32_t safety_state;
extern int32_t calibration_sensor_offset;
extern uint32_t watchdog_timeout_protected;
extern uint32_t safety_region_crc;
extern uint32_t safety_event_count;
extern bool system_initialized_protected;

extern uint32_t loop_counter;
extern uint32_t temp_buffer;
extern uint32_t error_count;
extern bool processing_active;
extern uint32_t calculation_result;

/**
 * @brief Main function
 * 
 * EXPERIMENT:
 * Compile this program twice:
 * 1. make basic    (uses linker_basic.ld)
 * 2. make protected (uses linker_protected.ld)
 * 
 * Then compare the memory addresses in analysis files!
 */
int main(void)
{
    /* Initialize safety-critical system */
    safety_init();
    
    /* Do some normal processing */
    for (uint32_t i = 0; i < 5; i++) {
        normal_processing();
    }
    
    /* Simulate a safety event */
    safety_event_handler();
    
    /* Demonstrate overflow risk scenario */
    demonstrate_overflow_risk();
    
    /* Main loop with breakpoint for inspection */
    while (1) {
        /* GDB BREAKPOINT
         * 
         * When you hit this breakpoint, examine variable addresses:
         * 
         * (gdb) print &safety_state
         * (gdb) print &loop_counter
         * 
         * COMPARE addresses between basic and protected builds:
         * 
         * With linker_basic.ld:
         * - All variables in 0x20000000-0x2000FFFF range
         * - Mixed together, no separation
         * 
         * With linker_protected.ld:
         * - safety_state near 0x20000000 (PROTECTED_RAM)
         * - loop_counter near 0x20002000 (NORMAL_RAM)
         * - Clear 8KB separation!
         */
        __asm volatile("bkpt #0");
    }
    
    return 0;
}
