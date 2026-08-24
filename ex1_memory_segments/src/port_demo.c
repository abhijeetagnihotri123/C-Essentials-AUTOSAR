/**
 * @file port_demo.c
 * @brief Demonstrates where different variables are stored in memory
 * 
 * This file shows all 5 memory segments you'll encounter:
 * 
 * 1. CODE segment (.text)    - Functions → Flash
 * 2. CONST segment (.rodata) - Const data → Flash  
 * 3. DATA segment (.data)    - Initialized globals → RAM (with Flash copy)
 * 4. BSS segment (.bss)      - Uninitialized globals → RAM only
 * 5. STACK                   - Local variables → RAM
 * 
 * EXERCISE GOAL:
 * After compiling, use objdump to find where each variable is stored.
 * You should be able to explain WHY each variable is in its segment.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/* ============================================
   SEGMENT 1: CONST (.rodata)
   
   Q: Why store configuration in Flash?
   A: Flash is abundant, RAM is scarce!
   
   These variables never change at runtime,
   so keeping them in Flash saves precious RAM.
   ============================================ */

/**
 * Array of pin configuration values
 * 
 * PREDICT: Where will this be stored?
 * - Flash or RAM?
 * - Which objdump section?
 * 
 * After compiling, verify your prediction!
 */
const uint32_t pin_modes[3] = {
    0x00000001,  /* Pin 0: GPIO mode */
    0x00000001,  /* Pin 1: GPIO mode */
    0x00000002   /* Pin 2: UART mode */
};

/**
 * Configuration structure
 * 
 * This is a common pattern in embedded systems:
 * - Configuration data in Flash (const)
 * - Pointers allow flexible access
 */
typedef struct {
    uint32_t magic_number;      /* Validation marker */
    uint16_t num_pins;          /* How many pins configured */
    const uint32_t* pin_modes_ptr;  /* Points to pin_modes array */
} PortConfig;

const PortConfig port_config = {
    .magic_number = 0x504F5254,  /* "PORT" in ASCII hex */
    .num_pins = 3,
    .pin_modes_ptr = pin_modes   /* This pointer is in Flash, 
                                    but points to data also in Flash */
};

/* ============================================
   SEGMENT 2: DATA (.data)
   
   Q: Why does this use BOTH Flash AND RAM?
   A: Needs initial value (stored in Flash)
      AND can change at runtime (needs RAM)
   
   The startup code copies the initial value
   from Flash to RAM before main() runs.
   ============================================ */

/**
 * Error counter - initialized to 0
 * 
 * PREDICT: 
 * - Where is the initial value stored?
 * - Where does it run from?
 * - How much Flash does this use?
 * - How much RAM does this use?
 */
uint32_t error_count = 0;

/* ============================================
   SEGMENT 3: BSS (.bss)
   
   Q: Why is BSS more efficient than DATA?
   A: No initial value means nothing stored in Flash!
      Startup code just zeros this section.
   
   Compare:
   - uint32_t x = 0;  ← Uses Flash + RAM (DATA)
   - uint32_t x;      ← Uses RAM only (BSS)
   ============================================ */

/**
 * Initialization flag - no initial value
 * 
 * PREDICT:
 * - What value does this have at startup?
 * - Flash usage?
 * - RAM usage?
 */
static bool initialized;

/**
 * Access counter - also uninitialized
 * 
 * PREDICT:
 * - Why is this more efficient than error_count?
 * - How much memory do we save?
 */
static uint32_t access_count;

/* ============================================
   SEGMENT 4: CODE (.text)
   
   Functions are executable code, stored in Flash.
   CPU executes directly from Flash (no RAM copy).
   ============================================ */

/**
 * @brief Initialize port driver
 * 
 * This function demonstrates:
 * - Reading const data from Flash
 * - Modifying variables in RAM
 * - Using local variables on stack
 * 
 * @param config Pointer to configuration in Flash
 */
void port_init(const PortConfig* config)
{
    /* SEGMENT 5: STACK
     * 
     * Local variable 'i' is allocated on the stack.
     * Stack is in RAM, but automatically managed.
     * 
     * When function returns, 'i' is deallocated.
     */
    uint16_t i;
    
    /* Validate pointer - defensive programming! */
    if (config == NULL) {
        error_count++;  /* Modify DATA segment variable */
        return;
    }
    
    /* Verify magic number */
    if (config->magic_number != 0x504F5254) {
        error_count++;
        return;
    }
    
    /* Process each pin configuration
     * 
     * NOTE: We're reading from Flash (config->pin_modes_ptr)
     *       but the loop counter 'i' is on stack (RAM)
     */
    for (i = 0; i < config->num_pins; i++) {
        uint32_t mode = config->pin_modes_ptr[i];
        
        /* In a real driver, we'd configure hardware here
         * For this demo, we just access the value */
        (void)mode;  /* Prevent unused variable warning */
    }
    
    /* Update BSS segment variables */
    initialized = true;
    access_count++;
}

/**
 * @brief Get port status
 * 
 * Another function in CODE segment.
 * 
 * @return Number of times port has been accessed
 */
uint32_t port_get_status(void)
{
    if (!initialized) {
        return 0;
    }
    
    access_count++;
    return access_count;
}

/**
 * @brief Get error count
 * 
 * Simple accessor function.
 * 
 * @return Total errors encountered
 */
uint32_t port_get_errors(void)
{
    return error_count;
}

/* ============================================
   MEMORY ANALYSIS QUESTIONS:
   
   After you compile and run objdump, answer:
   
   1. Find pin_modes in the symbol table:
      - What address is it at?
      - What section is it in?
      - How many bytes does it use?
   
   2. Find error_count:
      - Is it in Flash or RAM?
      - Why does it use both?
   
   3. Find initialized:
      - Compare its section to error_count
      - Why is it more efficient?
   
   4. Calculate total memory:
      - Total Flash used by this file?
      - Total RAM used by this file?
      - How would adding const affect these?
   
   5. Stack usage:
      - Can you see 'i' in the symbol table?
      - Why or why not?
      - How much stack does port_init use?
   ============================================ */
