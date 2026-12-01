/**
 * @file main.c
 * @brief Main application for AUTOSAR type system demonstration
 * 
 * This application demonstrates:
 * 1. Problems with primitive C types (int, char, long)
 * 2. AUTOSAR standard types (uint8, uint16, uint32, boolean)
 * 3. Module-specific types (CanId_Type, Adc_ValueType, etc.)
 * 4. Standard return codes (Std_ReturnType, E_OK, E_NOT_OK)
 * 5. Meaningful enumerations vs magic numbers
 */

#include <stdint.h>
#include <stddef.h>
#include "Std_Types.h"
#include "Platform_Types.h"

/* External function declarations */
extern void demonstrate_bad_types(void);
extern void demonstrate_bad_state_management(void);
extern void demonstrate_inconsistent_returns(void);
extern void demonstrate_good_types(void);
extern void demonstrate_module_types(void);
extern void demonstrate_enumerations(void);
extern void demonstrate_return_codes(void);
extern void demonstrate_type_safety_summary(void);
extern void initialize_modules(void);

/* UART functions for output */
void uart_putchar(char c);
void uart_puts(const char* str);
void uart_put_hex(uint32_t value);
void uart_put_decimal(int value);

/**
 * @brief Main function - AUTOSAR type demonstration
 * 
 * LEARNING OBJECTIVES:
 * 1. See problems with primitive types
 * 2. Understand AUTOSAR type benefits
 * 3. Learn module-specific type patterns
 * 4. Master standard return code usage
 * 5. Apply enumeration best practices
 */
int main(void)
{
    /* Initialize UART for output */
    /* (In real AUTOSAR, this would be done through proper module initialization) */
    
    /* Demo banner */
    uart_puts("\r\n=== AUTOSAR Type System Demonstration ===\r\n");
    uart_puts("Target: TI Stellaris LM3S6965EVB\r\n\r\n");
    
    // /* Part 1: Show problems with primitive types */
    demonstrate_bad_types();
    demonstrate_bad_state_management();
    demonstrate_inconsistent_returns();
    
    // /* Initialize AUTOSAR modules for good examples */
    // initialize_modules();
    
    // /* Part 2: Show AUTOSAR type solutions */
    demonstrate_good_types();
    demonstrate_module_types();
    demonstrate_enumerations();
    demonstrate_return_codes();
    demonstrate_type_safety_summary();
    
    // /* Infinite loop with breakpoint for analysis */
    while(1) {
        __asm volatile("bkpt #0");
    }

    return 0;
}

/* ========================================
   UART Functions for Demo Output
   ======================================== */

/**
 * @brief Send character via UART0
 * 
 * Simple character output for QEMU console.
 * In real AUTOSAR system, this would use proper UART driver.
 */
void uart_putchar(char c)
{
    /* Simple output for QEMU */
    volatile uint32_t *uart_data = (volatile uint32_t *)0x4000C000;
    *uart_data = (uint32_t)c;
}

/**
 * @brief Send string via UART
 * 
 * @param str Null-terminated string to send
 */
void uart_puts(const char* str)
{
    if (str == NULL) {
        return;  /* Defensive programming - check for null pointer */
    }
    
    while (*str != '\0') {
        uart_putchar(*str);
        str++;
    }
}

/**
 * @brief Send 32-bit hex value via UART
 * 
 * @param value Value to display in hexadecimal
 */
void uart_put_hex(uint32_t value)
{
    const char hex_chars[] = "0123456789ABCDEF";
    
    for (int8_t i = 7; i >= 0; i--) {
        uint8_t nibble = (uint8_t)((value >> (i * 4)) & 0xFu);
        uart_putchar(hex_chars[nibble]);
    }
}

/**
 * @brief Send decimal integer via UART
 * 
 * @param value Integer value to display
 */
void uart_put_decimal(int value)
{
    if (value < 0) {
        uart_putchar('-');
        value = -value;
    }
    
    if (value == 0) {
        uart_putchar('0');
        return;
    }
    
    /* Convert to string (simple implementation) */
    char buffer[12];  /* Enough for 32-bit int */
    uint8_t pos = 0;
    
    while (value > 0) {
        buffer[pos] = (char)('0' + (value % 10));
        value /= 10;
        pos++;
    }
    
    /* Print digits in reverse order */
    for (int8_t i = (int8_t)(pos - 1u); i >= 0; i--) {
        uart_putchar(buffer[i]);
    }
}

/**
 * @brief Demonstrate type size analysis
 * 
 * This function can be called from GDB to examine type sizes
 * and verify AUTOSAR type consistency.
 */
void analyze_type_sizes(void)
{
    /* These variables can be examined in GDB */
    static const uint8  test_uint8  = 255u;
    static const uint16 test_uint16 = 65535u;  
    static const uint32 test_uint32 = 4294967295u;
    static const sint8  test_sint8  = -128;
    static const sint16 test_sint16 = -32768;
    static const sint32 test_sint32 = -2147483648;
    static const boolean test_bool_true = TRUE;
    static const boolean test_bool_false = FALSE;
    
    /* Prevent compiler optimization */
    volatile uint8 dummy = test_uint8 + test_uint16 + test_uint32 + 
                           test_sint8 + test_sint16 + test_sint32 +
                           test_bool_true + test_bool_false;
    (void)dummy;
}

/**
 * @brief Demonstrate enum value analysis
 * 
 * This function provides enum values that can be examined in GDB
 * to understand enumeration implementation.
 */
void analyze_enum_values(void)
{
    /* Example enumerations for GDB analysis */
    typedef enum {
        DEMO_STATE_INIT = 0,
        DEMO_STATE_READY = 1,
        DEMO_STATE_RUNNING = 2,
        DEMO_STATE_ERROR = 3
    } Demo_StateType;
    
    /* Example return codes */
    static const Std_ReturnType demo_ok = E_OK;
    static const Std_ReturnType demo_not_ok = E_NOT_OK;
    
    /* Example state values */
    static const Demo_StateType demo_init = DEMO_STATE_INIT;
    static const Demo_StateType demo_ready = DEMO_STATE_READY;
    static const Demo_StateType demo_running = DEMO_STATE_RUNNING;
    static const Demo_StateType demo_error = DEMO_STATE_ERROR;
    
    /* Prevent optimization */
    volatile uint8 dummy = demo_ok + demo_not_ok + demo_init + 
                           demo_ready + demo_running + demo_error;
    (void)dummy;
}
