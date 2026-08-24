/**
 * @file main.c
 * @brief Main application entry point
 * 
 * This simple main function:
 * 1. Calls port_init with configuration from Flash
 * 2. Enters infinite loop with breakpoint
 * 
 * The breakpoint allows you to inspect memory in GDB.
 */

#include <stdint.h>

/* External declarations from port_demo.c */
typedef struct {
    uint32_t magic_number;
    uint16_t num_pins;
    const uint32_t* pin_modes_ptr;
} PortConfig;

extern const PortConfig port_config;
extern void port_init(const PortConfig* config);
extern uint32_t port_get_status(void);

/**
 * @brief Main function
 * 
 * LEARNING POINT:
 * Notice we pass &port_config to port_init().
 * - port_config lives in Flash (it's const)
 * - We pass its ADDRESS (a pointer)
 * - port_init can read from Flash through this pointer
 */
int main(void)
{
    /* Initialize port driver
     * 
     * QUESTION: What does &port_config mean?
     * ANSWER: "Address of port_config"
     * 
     * This gives port_init() a pointer to our
     * configuration data in Flash.
     */
    port_init(&port_config);
    
    /* Get status (just to exercise the function) */
    uint32_t status = port_get_status();
    
    /* Prevent compiler from optimizing away */
    (void)status;
    
    /* Infinite loop with breakpoint
     * 
     * The breakpoint instruction (bkpt) causes the
     * processor to halt. When running in QEMU with GDB,
     * this is where you can inspect variables.
     * 
     * In GDB, you can:
     * - print &port_config  (see Flash address)
     * - print &error_count  (see RAM address)
     * - print status        (see value)
     */
    while(1) {
        __asm volatile("bkpt #0");
    }
    
    return 0;
}
