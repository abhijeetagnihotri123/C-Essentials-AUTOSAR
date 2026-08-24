/**
 * @file main.c
 * @brief Main application for stack growth demonstration
 * 
 * This application demonstrates:
 * 1. Stack pointer initialization
 * 2. Function call stack growth
 * 3. Recursive stack usage
 * 4. AUTOSAR-style stack monitoring
 */

#include <stdint.h>
#include <stdbool.h>

/* External declarations */
extern void function_call_demo(void);
extern void recursive_stack_demo(uint8_t depth);
extern uint32_t get_stack_pointer(void);
extern void print_stack_info(const char* label);
extern uint32_t __stack_start__;
extern uint32_t __stack_end__;

/* Simple UART functions for output
 *
 * NOTE: these are intentionally NOT static. stack_demo.c declares them
 * `extern` and calls them directly -- `static` would give them internal
 * linkage, meaning they'd only be visible inside main.c's own
 * translation unit, and the linker would report "undefined reference
 * to uart_puts" etc. when linking stack_demo.o (exactly what was
 * happening before this fix).
 */
void uart_putchar(char c);
void uart_puts(const char* str);
void uart_put_hex(uint32_t value);

/**
 * @brief Main function - entry point for stack analysis
 * 
 * LEARNING OBJECTIVES:
 * 1. Observe stack pointer at different execution points
 * 2. See how function calls affect stack growth
 * 3. Understand recursive stack consumption
 * 4. Practice AUTOSAR stack monitoring patterns
 */
int main(void)
{
    uint32_t initial_sp, current_sp;
    
    /* Banner */
    uart_puts("\r\n=== ARM Cortex-M3 Stack Growth Analysis ===\r\n");
    uart_puts("Target: TI Stellaris LM3S6965EVB\r\n\r\n");
    
    /* Get initial stack pointer */
    initial_sp = get_stack_pointer();
    uart_puts("Stack Pointer at startup: 0x");
    uart_put_hex(initial_sp);
    uart_puts("\r\n");
    
    uart_puts("Expected: 0x20002000 (top of 8KB RAM)\r\n\r\n");
    
    /* Demonstrate function call chain stack growth */
    uart_puts("=== Function Call Chain Demo ===\r\n");
    function_call_demo();
    
    current_sp = get_stack_pointer();
    uart_puts("Back in main - SP restored to: 0x");
    uart_put_hex(current_sp);
    uart_puts("\r\n\r\n");
    
    /* Demonstrate recursive stack usage */
    uart_puts("=== Recursive Demo (depth=3) ===\r\n");
    recursive_stack_demo(3);
    uart_puts("Recursive demo complete\r\n\r\n");
    
    /* Stack usage analysis */
    uart_puts("=== Stack Pointer Analysis ===\r\n");
    current_sp = get_stack_pointer();
    uart_puts("Current SP: 0x");
    uart_put_hex(current_sp);
    uart_puts("\r\n");
    
    uint32_t stack_used = (uint32_t)&__stack_start__ - current_sp;
    uart_puts("Stack used: ");
    uart_put_hex(stack_used);
    uart_puts(" bytes (0x");
    uart_put_hex(stack_used);
    uart_puts(")\r\n");
    
    uint32_t stack_remaining = current_sp - (uint32_t)&__stack_end__;
    uart_puts("Stack remaining: ");
    uart_put_hex(stack_remaining);
    uart_puts(" bytes\r\n\r\n");
    
    /* AUTOSAR-style stack monitoring */
    uart_puts("=== AUTOSAR Stack Monitoring Demo ===\r\n");
    uint32_t safe_threshold = (uint32_t)&__stack_end__ + 1024;  // 1KB safety margin
    
    uart_puts("Stack high water mark: 0x");
    uart_put_hex(current_sp);
    uart_puts("\r\n");
    
    uart_puts("Safe threshold: 0x");
    uart_put_hex(safe_threshold);
    uart_puts(" (1KB reserved)\r\n");
    
    if (current_sp > safe_threshold) {
        uart_puts("Status: SAFE\r\n");
    } else {
        uart_puts("Status: WARNING - Stack usage critical!\r\n");
    }
    
    uart_puts("\r\n=== Demo Complete ===\r\n");
    uart_puts("Key Observations:\r\n");
    uart_puts("1. Stack grows DOWNWARD (addresses decrease)\r\n");
    uart_puts("2. Each function call pushes frame on stack\r\n");
    uart_puts("3. Recursion multiplies stack usage quickly\r\n");
    uart_puts("4. AUTOSAR requires stack monitoring for safety\r\n\r\n");
    
    /* Infinite loop with breakpoint for GDB analysis */
    while(1) {
        __asm volatile("bkpt #0");
    }
    
    return 0;
}

/* ========================================
   Simple UART Functions for Output
   ======================================== */

/**
 * @brief Send character via UART0
 * 
 * Stellaris UART0 base address: 0x4000C000
 * For QEMU, we use semihosting-like simple output
 */
void uart_putchar(char c)
{
    /* Simple character output for QEMU console */
    volatile uint32_t *uart_data = (volatile uint32_t *)0x4000C000;
    *uart_data = c;
}

/**
 * @brief Send string via UART
 */
void uart_puts(const char* str)
{
    while (*str) {
        uart_putchar(*str++);
    }
}

/**
 * @brief Send 32-bit hex value via UART
 */
void uart_put_hex(uint32_t value)
{
    const char hex_chars[] = "0123456789ABCDEF";
    
    for (int i = 7; i >= 0; i--) {
        uint8_t nibble = (value >> (i * 4)) & 0xF;
        uart_putchar(hex_chars[nibble]);
    }
}
