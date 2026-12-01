/**
 * @file bad_types_demo.c
 * @brief Demonstration of problems with primitive C types
 * 
 * This file shows common issues when using int, char, long in 
 * automotive embedded systems:
 * 
 * 1. Platform dependency - sizes vary between targets
 * 2. Unclear intent - what ranges are valid?  
 * 3. Magic numbers - what do return codes mean?
 * 4. No type safety - easy to mix up parameters
 * 5. Poor readability - code review difficulties
 */

#include <stdint.h>   /* Only for minimal compatibility */

/* External UART functions */
extern void uart_puts(const char* str);
extern void uart_put_hex(uint32_t value);
extern void uart_put_decimal(int value);

/* Forward declarations */
static int process_data(int id, int value, int mode);
static int configure_device(char *name, int channel, long frequency);
static int validate_range(int min, int max, int value);

/**
 * @brief Demonstrate primitive type problems
 * 
 * This function shows various issues with using primitive types
 * in embedded automotive software.
 */
void demonstrate_bad_types(void)
{
    uart_puts("=== Part 1: Problems with Primitive Types ===\r\n\r\n");
    
    /* Problem 1: Platform dependency */
    uart_puts("PROBLEM 1: Platform-dependent sizes\r\n");
    uart_puts("sizeof(int): ");
    uart_put_decimal(sizeof(int));
    uart_puts(" bytes - Could be 2 or 4 bytes!\r\n");
    
    uart_puts("sizeof(char): ");
    uart_put_decimal(sizeof(char));
    uart_puts(" bytes - Signed or unsigned?\r\n");
    
    uart_puts("sizeof(long): ");
    uart_put_decimal(sizeof(long));
    uart_puts(" bytes - 4 bytes on 32-bit, 8 on 64-bit!\r\n\r\n");
    
    /* Problem 2: Unclear intent */
    uart_puts("BAD EXAMPLE: Primitive types\r\n");
    uart_puts("Function: process_data(int id, int value, int mode)\r\n");
    
    int result = process_data(300, -50, 2);
    
    uart_puts("Input: id=300, value=-50, mode=2\r\n");
    uart_puts("Problem: What do these numbers mean?\r\n");
    uart_puts("Problem: Is id valid? Is value in range?\r\n");
    uart_puts("Problem: Function returns int - success or failure?\r\n");
    uart_puts("Return: ");
    uart_put_decimal(result);
    uart_puts(" (What does this mean?)\r\n\r\n");
    
    /* Problem 3: Magic numbers everywhere */
    uart_puts("PROBLEM 3: Magic numbers in code\r\n");
    char device_name[] = "CAN0";
    int config_result = configure_device(device_name, 5, 125000);
    
    uart_puts("configure_device(\"CAN0\", 5, 125000)\r\n");
    uart_puts("What is channel 5? What is 125000?\r\n");
    uart_puts("Return code: ");
    uart_put_decimal(config_result);
    uart_puts(" (Success? Failure? What kind?)\r\n\r\n");
    
    /* Problem 4: No type safety */
    uart_puts("PROBLEM 4: Easy to mix up parameters\r\n");
    uart_puts("These function calls compile but make no sense:\r\n");
    uart_puts("process_data(2, 300, -50);  // Wrong parameter order!\r\n");
    uart_puts("process_data(-1, 999999, 0); // Invalid values!\r\n\r\n");
}

/**
 * @brief Example of problematic function with primitive types
 * 
 * PROBLEMS:
 * - int parameters: unclear ranges, could be negative when shouldn't
 * - int return: what does 0 mean? 1? -1?
 * - No input validation clarity
 * - Platform-dependent behavior
 */
static int process_data(int id, int value, int mode)
{
    /* Magic number validation - unclear intent */
    if (id < 0 || id > 255) {
        return -1;  /* What does -1 mean? */
    }
    
    if (value < -100 || value > 100) {
        return -2;  /* What does -2 mean? */
    }
    
    switch(mode) {
        case 0:     /* What is mode 0? */
            /* Some processing */
            break;
        case 1:     /* What is mode 1? */
            /* Different processing */  
            break;
        case 2:     /* What is mode 2? */
            /* Another processing */
            break;
        default:
            return -3;  /* What does -3 mean? */
    }
    
    /* Simulate some processing */
    int processed_value = value * 2;
    (void)processed_value;  /* Prevent unused warning */
    
    return 1;  /* What does 1 mean? Success? */
}

/**
 * @brief Another problematic function
 * 
 * PROBLEMS:
 * - char* could be null, no obvious checking
 * - int channel: what's the valid range?
 * - long frequency: platform-dependent size
 * - Return codes inconsistent with other functions
 */
static int configure_device(char *name, int channel, long frequency)
{
    /* Inconsistent parameter validation */
    if (channel < 1 || channel > 8) {
        return 0;   /* 0 means failure here, but success in process_data! */
    }
    
    if (frequency < 10000 || frequency > 1000000) {
        return 2;   /* Different error code scheme */
    }
    
    /* No null pointer check for name */
    /* In real code, this could crash */
    (void)name;  /* Just to avoid unused warning */
    
    /* Simulate configuration */
    return 1;    /* 1 means success here */
}

/**
 * @brief Validation function with unclear semantics
 */
static int validate_range(int min, int max, int value)
{
    /* What if min > max? */
    /* What if they're equal? */
    /* Should this return boolean or error code? */
    
    if (value >= min && value <= max) {
        return 1;   /* Success */
    } else {
        return 0;   /* Failure */
    }
}

/**
 * @brief Show problems with enum-less state management
 */
void demonstrate_bad_state_management(void)
{
    uart_puts("PROBLEM 5: State management without enums\r\n");
    
    /* Magic numbers for states - unclear meaning */
    int can_state = 0;      /* What does 0 mean? */
    int adc_status = 2;     /* What does 2 mean? */
    int pwm_mode = 3;       /* What does 3 mean? */
    
    uart_puts("Current states (magic numbers):\r\n");
    uart_puts("  CAN state: ");
    uart_put_decimal(can_state);
    uart_puts(" (Unknown meaning)\r\n");
    
    uart_puts("  ADC status: ");
    uart_put_decimal(adc_status);
    uart_puts(" (Unknown meaning)\r\n");
    
    uart_puts("  PWM mode: ");
    uart_put_decimal(pwm_mode);
    uart_puts(" (Unknown meaning)\r\n\r\n");
    
    /* State transitions with magic numbers */
    if (can_state == 2) {           /* What is state 2? */
        can_state = 1;              /* What is state 1? */
    }
    
    if (adc_status != 0) {          /* What is status 0? */
        adc_status = 3;             /* What is status 3? */
    }
    
    uart_puts("Problems with this approach:\r\n");
    uart_puts("  ❌ Code reviewers can't understand intent\r\n");
    uart_puts("  ❌ Easy to use wrong magic number\r\n");
    uart_puts("  ❌ No compiler checking of valid values\r\n");
    uart_puts("  ❌ Maintenance nightmare\r\n");
    uart_puts("  ❌ Safety risk in automotive systems\r\n\r\n");
}

/**
 * @brief Show inconsistent return code patterns
 */
void demonstrate_inconsistent_returns(void)
{
    uart_puts("PROBLEM 6: Inconsistent return codes\r\n");
    uart_puts("Different functions, different conventions:\r\n\r\n");
    
    /* Function 1: 0 = success */
    uart_puts("Function 1 returns 0 for success:\r\n");
    if (validate_range(10, 50, 25) == 1) {  /* But this returns 1 for success! */
        uart_puts("  validate_range(): 1 (success)\r\n");
    }
    
    /* Function 2: 1 = success */  
    uart_puts("Function 2 returns 1 for success:\r\n");
    if (process_data(100, 25, 1) == 1) {
        uart_puts("  process_data(): 1 (success)\r\n");
    }
    
    /* Function 3: different error codes */
    uart_puts("Function 3 has different error meanings:\r\n");
    uart_puts("  configure_device(): 0=fail, 1=ok, 2=bad_freq\r\n\r\n");
    
    uart_puts("In AUTOSAR, ALL functions should return:\r\n");
    uart_puts("  E_OK (0x00) for success\r\n");
    uart_puts("  E_NOT_OK (0x01) for failure\r\n");
    uart_puts("  Plus module-specific error codes if needed\r\n\r\n");
}
