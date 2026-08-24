/**
 * @file stack_demo.c
 * @brief Stack growth demonstration functions
 * 
 * This file contains functions that demonstrate:
 * 1. How stack grows downward through function calls
 * 2. Stack frame allocation for local variables
 * 3. Recursive function stack consumption
 * 4. Stack pointer manipulation and monitoring
 */

#include <stdint.h>
#include <stdbool.h>

/* External UART functions */
extern void uart_puts(const char* str);
extern void uart_put_hex(uint32_t value);

/**
 * @brief Minimal freestanding memset
 *
 * This build uses -nostdlib, so the real libc memset() is never linked
 * in. However, GCC (especially at -O0) frequently implements array
 * zero-initializers like `uint32_t recursive_data[8] = {0};` (see
 * recursive_stack_demo() below) as an implicit call to memset() rather
 * than unrolling the stores -- this is standard, expected GCC codegen
 * behavior, not a bug in the demo code. Without libc, that call has
 * nothing to link against, producing "undefined reference to `memset`".
 * A tiny local implementation resolves it without pulling in libc.
 */
void *memset(void *s, int c, uint32_t n)
{
    unsigned char *p = (unsigned char *)s;
    while (n--) {
        *p++ = (unsigned char)c;
    }
    return s;
}

/* Forward declarations */
static void level1_function(void);
static void level2_function(void);
static void level3_function(void);
static void print_address_info(const char* function_name, void* local_var_addr);

/**
 * @brief Get current stack pointer value
 * 
 * This inline assembly function reads the current stack pointer.
 * Used throughout the demo to show stack growth.
 * 
 * @return Current stack pointer value
 */
uint32_t get_stack_pointer(void)
{
    uint32_t sp;
    __asm volatile("mov %0, sp" : "=r" (sp));
    return sp;
}

/**
 * @brief Print stack information with label
 * 
 * AUTOSAR pattern: Centralized logging with context.
 * 
 * @param label Description of current execution context
 */
void print_stack_info(const char* label)
{
    uart_puts(label);
    uart_puts(" - SP: 0x");
    uart_put_hex(get_stack_pointer());
    uart_puts("\r\n");
}

/**
 * @brief Main function call chain demonstration
 * 
 * This function starts a chain of function calls to show
 * how the stack grows downward with each call.
 */
void function_call_demo(void)
{
    print_stack_info("function_call_demo entry");
    level1_function();
    print_stack_info("function_call_demo exit");
}

/**
 * @brief First level function
 * 
 * LEARNING POINTS:
 * 1. Local variables are allocated on stack
 * 2. Function parameters and return address also use stack
 * 3. Stack pointer decreases (goes to lower addresses)
 */
static void level1_function(void)
{
    /* Local variables consume stack space */
    uint32_t local_data[4] = {0xDEADBEEF, 0x12345678, 0xAABBCCDD, 0x87654321};
    volatile uint16_t level1_marker = 0xABC1;
    
    print_address_info("Level 1", (void*)&level1_marker);
    
    /* Call next level - stack will grow deeper */
    level2_function();
    
    /* Prevent compiler from optimizing away local variables */
    local_data[0] = level1_marker;
    (void)local_data;  /* Suppress unused variable warning */
}

/**
 * @brief Second level function
 * 
 * Notice: This function's local variables will have LOWER
 * addresses than level1_function's variables.
 */
static void level2_function(void)
{
    /* More local variables */
    uint8_t buffer[16];
    volatile uint16_t level2_marker = 0xABC2;
    
    /* Initialize buffer to prevent optimization */
    for (uint8_t i = 0; i < 16; i++) {
        buffer[i] = i + 0xA0;
    }
    
    print_address_info("Level 2", (void*)&level2_marker);
    
    /* Go deeper - addresses will be even lower */
    level3_function();
    
    /* Use variables to prevent optimization */
    buffer[0] = (uint8_t)level2_marker;
    (void)buffer;
}

/**
 * @brief Third level function
 * 
 * This function will have the LOWEST addresses of the three,
 * demonstrating downward stack growth.
 */
static void level3_function(void)
{
    /* Large local structure to show significant stack usage */
    struct {
        uint32_t signature;
        uint16_t version;
        uint8_t  data[32];
        uint32_t checksum;
    } demo_struct;
    
    volatile uint16_t level3_marker = 0xABC3;
    
    /* Initialize structure */
    demo_struct.signature = 0xCAFEBABE;
    demo_struct.version = 123;
    demo_struct.checksum = 0x12345678;
    for (uint8_t i = 0; i < 32; i++) {
        demo_struct.data[i] = i * 2;
    }
    
    print_address_info("Level 3", (void*)&level3_marker);
    
    /* Calculate and display address differences */
    uart_puts("\r\nStack growth analysis:\r\n");
    uart_puts("Level 3 has LOWEST addresses (deepest stack)\r\n");
    uart_puts("Level 1 has HIGHEST addresses (shallowest stack)\r\n");
    uart_puts("Stack grows DOWNWARD: Level1 → Level2 → Level3\r\n\r\n");
    
    /* Use variables to prevent optimization */
    demo_struct.data[0] = (uint8_t)level3_marker;
    (void)demo_struct;
}

/**
 * @brief Recursive function to demonstrate stack multiplication
 * 
 * AUTOSAR WARNING: Recursive functions should be avoided or 
 * strictly bounded in safety-critical automotive systems.
 * 
 * @param depth Recursion depth remaining
 */
void recursive_stack_demo(uint8_t depth)
{
    /* Each recursion level consumes additional stack */
    uint32_t recursive_data[8] = {0};  // 32 bytes
    volatile uint16_t recursion_marker = 0x1000 + depth;
    
    /* Initialize data */
    for (uint8_t i = 0; i < 8; i++) {
        recursive_data[i] = (uint32_t)depth << (i * 4);
    }
    
    uart_puts("Recursion depth ");
    uart_put_hex(depth);
    uart_puts(", local at: 0x");
    uart_put_hex((uint32_t)&recursion_marker);
    uart_puts("\r\n");
    
    if (depth > 1) {
        /* Continue recursion - each call uses ~40-50 bytes */
        recursive_stack_demo(depth - 1);
    } else {
        /* Base case - show total stack consumption */
        uart_puts("\r\nPer-recursion stack usage: ~40-50 bytes\r\n");
        uart_puts("Total recursive stack used: ");
        uart_put_hex(depth * 45);  // Approximate
        uart_puts(" bytes\r\n\r\n");
    }
    
    /* Prevent optimization */
    recursive_data[0] = recursion_marker;
    (void)recursive_data;
}

/**
 * @brief Helper function to print variable address information
 * 
 * @param function_name Name of the calling function
 * @param local_var_addr Address of a local variable
 */
static void print_address_info(const char* function_name, void* local_var_addr)
{
    uart_puts(function_name);
    uart_puts(" - Local var address: 0x");
    uart_put_hex((uint32_t)local_var_addr);
    uart_puts("\r\n");
}

/**
 * @brief Advanced stack analysis function
 * 
 * This function demonstrates AUTOSAR-style stack monitoring
 * that would be used in production automotive code.
 */
bool check_stack_usage_safe(void)
{
    extern uint32_t __stack_start__;
    extern uint32_t __stack_end__;
    
    uint32_t current_sp = get_stack_pointer();
    uint32_t stack_size = (uint32_t)&__stack_start__ - (uint32_t)&__stack_end__;
    uint32_t stack_used = (uint32_t)&__stack_start__ - current_sp;
    
    /* AUTOSAR typically requires 80% maximum stack usage */
    uint32_t safe_limit = (stack_size * 8) / 10;  // 80% of total
    
    return (stack_used < safe_limit);
}

/**
 * @brief Get maximum stack usage percentage
 * 
 * AUTOSAR pattern: Return status values rather than using printf
 * to avoid additional stack consumption in monitoring functions.
 * 
 * @return Stack usage as percentage (0-100)
 */
uint8_t get_stack_usage_percent(void)
{
    extern uint32_t __stack_start__;
    extern uint32_t __stack_end__;
    
    uint32_t current_sp = get_stack_pointer();
    uint32_t stack_size = (uint32_t)&__stack_start__ - (uint32_t)&__stack_end__;
    uint32_t stack_used = (uint32_t)&__stack_start__ - current_sp;
    
    /* Calculate percentage safely (avoid overflow) */
    return (uint8_t)((stack_used * 100) / stack_size);
}
