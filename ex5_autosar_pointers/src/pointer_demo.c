/**
 * @file pointer_demo.c
 * @brief Comprehensive pointer operations demonstration
 * 
 * This file demonstrates ALL pointer operations:
 * 1. Dereference (*) and address-of (&)
 * 2. NULL_PTR handling
 * 3. Pointer arithmetic
 * 4. Array access via base pointer
 * 5. Const pointer variations
 * 
 * AUTOSAR STYLE: Using AUTOSAR type definitions
 */

#include "Platform_Types.h"
#include "Dio_Types.h"

/* ============================================
   GLOBAL VARIABLES FOR DEMONSTRATION
   ============================================ */

/* Simple variables for pointer operations */
Dio_LevelType global_level = STD_HIGH;
Dio_ChannelType global_channel = 5;
Dio_PortType global_port = 2;

/* Array for pointer arithmetic demos */
Dio_ChannelArrayType channel_array = {0, 1, 2, 3, 4, 5, 6, 7};

/* Configuration structure */
Dio_ChannelConfigType channel_config = {
    .ChannelId = 10,
    .PortId = 1,
    .PinPosition = 3,
    .InitialLevel = STD_LOW
};

/* Storage for results (for GDB inspection) */
uint32 demo_addresses[10];
uint32 demo_values[10];
uint32 demo_index = 0;

/* ============================================
   HELPER: Record address and value for inspection
   ============================================ */
static void record_demo_data(void* address, uint32 value)
{
    if (demo_index < 10) {
        demo_addresses[demo_index] = (uint32)address;
        demo_values[demo_index] = value;
        demo_index++;
    }
}

/* ============================================
   DEMONSTRATION 1: Dereference (*) and Address-of (&)
   
   KEY CONCEPTS:
   - & gives you the ADDRESS of a variable
   - * gives you the VALUE at an address
   - They are inverse operations!
   ============================================ */

void demonstrate_dereference_and_address(void)
{
    /* Local variable */
    Dio_LevelType level = STD_HIGH;
    
    /* ========================================
       OPERATION 1: Get address with &
       ======================================== */
    
    Dio_LevelPtrType ptr = &level;
    
    /* Record for GDB inspection */
    record_demo_data(&level, level);
    record_demo_data(ptr, (uint32)ptr);
    
    /* LEARNING POINT:
     * 
     * &level gives us the ADDRESS of level
     * 
     * Example:
     * level is at address 0x2000FFF8
     * &level returns 0x2000FFF8
     * ptr now contains 0x2000FFF8
     * 
     * Visual:
     * 
     * level (at 0x2000FFF8):  [1]  (STD_HIGH)
     *                          ↑
     * ptr (contains):       0x2000FFF8
     */
    
    /* ========================================
       OPERATION 2: Get value with *
       ======================================== */
    
    Dio_LevelType value = *ptr;
    
    /* LEARNING POINT:
     * 
     * *ptr gives us the VALUE at the address stored in ptr
     * 
     * Example:
     * ptr contains 0x2000FFF8
     * *ptr looks at address 0x2000FFF8
     * *ptr returns the value there: 1 (STD_HIGH)
     * value now equals 1
     * 
     * Visual:
     * 
     * ptr contains:         0x2000FFF8
     *                          ↓
     * Memory at 0x2000FFF8: [1]  ← *ptr gets this
     *                        ↓
     * value:                [1]
     */
    
    record_demo_data(&value, value);
    
    /* ========================================
       OPERATION 3: Modify via pointer
       ======================================== */
    
    *ptr = STD_LOW;  /* Change value through pointer */
    
    /* LEARNING POINT:
     * 
     * *ptr = STD_LOW modifies the data at the address
     * 
     * Before: level = 1
     * After:  level = 0
     * 
     * We modified 'level' indirectly through 'ptr'!
     */
    
    record_demo_data(&level, level);  /* level is now STD_LOW */
    
    /* Breakpoint for GDB inspection */
    __asm volatile("nop");
    
    /* Prevent optimization */
    if (value == level) {
        global_level = value;
    }
}

/* ============================================
   DEMONSTRATION 2: NULL_PTR Handling
   
   KEY CONCEPTS:
   - NULL_PTR represents "no valid address"
   - Always check for NULL_PTR before dereferencing!
   - Dereferencing NULL_PTR = crash (hard fault)
   ============================================ */

void demonstrate_null_ptr(void)
{
    Dio_LevelPtrType ptr = NULL_PTR;
    Dio_LevelType result = STD_LOW;
    
    /* ========================================
       SAFE: Check before dereferencing
       ======================================== */
    
    if (ptr != NULL_PTR) {
        /* Only dereference if valid */
        result = *ptr;
    } else {
        /* Handle NULL case */
        result = STD_LOW;  /* Default value */
    }
    
    /* LEARNING POINT:
     * 
     * This pattern is EVERYWHERE in AUTOSAR:
     * 
     * if (ConfigPtr != NULL_PTR) {
     *     // Use the pointer
     * } else {
     *     // Error handling
     * }
     * 
     * WHY?
     * - Prevents crashes
     * - AUTOSAR requirement for safety
     * - Part of defensive programming
     */
    
    record_demo_data(ptr, (uint32)ptr);  /* NULL_PTR = 0x00000000 */
    record_demo_data(&result, result);
    
    /* ========================================
       Now point to valid data
       ======================================== */
    
    ptr = &global_level;
    
    if (ptr != NULL_PTR) {
        result = *ptr;  /* Now safe! */
    }
    
    record_demo_data(ptr, (uint32)ptr);
    record_demo_data(&result, result);
    
    /* Breakpoint for GDB inspection */
    __asm volatile("nop");
    
    /* Prevent optimization */
    if (result != STD_LOW) {
        global_level = result;
    }
}

/* ============================================
   DEMONSTRATION 3: Pointer Arithmetic
   
   KEY CONCEPTS:
   - ptr + 1 doesn't add 1 byte, it adds sizeof(*ptr) bytes!
   - ptr++ moves to next element
   - ptr-- moves to previous element
   - (ptr + n) accesses element n positions away
   ============================================ */

void demonstrate_pointer_arithmetic(void)
{
    /* Point to first element of array */
    Dio_ChannelArrayPtrType ptr = channel_array;
    
    /* ========================================
       OPERATION 1: Access via pointer + offset
       ======================================== */
    
    Dio_ChannelType first = *ptr;        /* Same as ptr[0] */
    Dio_ChannelType second = *(ptr + 1); /* Same as ptr[1] */
    Dio_ChannelType third = *(ptr + 2);  /* Same as ptr[2] */
    
    /* LEARNING POINT:
     * 
     * ptr points to address 0x20000000 (example)
     * Dio_ChannelType is uint8 (1 byte)
     * 
     * ptr + 0 = 0x20000000  → value: 0
     * ptr + 1 = 0x20000001  → value: 1  (added 1 byte!)
     * ptr + 2 = 0x20000002  → value: 2  (added 2 bytes!)
     * 
     * Compiler knows sizeof(Dio_ChannelType) = 1 byte
     * So ptr + 1 adds 1 byte automatically!
     */
    
    record_demo_data(ptr, *ptr);
    record_demo_data(ptr + 1, *(ptr + 1));
    record_demo_data(ptr + 2, *(ptr + 2));
    
    /* ========================================
       OPERATION 2: Increment pointer
       ======================================== */
    
    ptr++;  /* Move to next element */
    Dio_ChannelType second_again = *ptr;  /* Now pointing at index 1 */
    
    ptr++;  /* Move to next element */
    Dio_ChannelType third_again = *ptr;   /* Now pointing at index 2 */
    
    /* LEARNING POINT:
     * 
     * ptr++ is shorthand for ptr = ptr + 1
     * 
     * After ptr++, the pointer points to the NEXT element
     * Each increment moves sizeof(Dio_ChannelType) bytes
     */
    
    /* Reset to start */
    ptr = channel_array;
    
    /* ========================================
       OPERATION 3: Loop through array
       ======================================== */
    
    Dio_ChannelType sum = 0;
    
    for (uint8 i = 0; i < 8; i++) {
        sum += *ptr;  /* Get value at current position */
        ptr++;        /* Move to next position */
    }
    
    /* sum should be 0+1+2+3+4+5+6+7 = 28 */
    
    record_demo_data(&sum, sum);
    
    /* Breakpoint for GDB inspection */
    __asm volatile("nop");
    
    /* Prevent optimization */
    if (first + second + third + second_again + third_again + sum == 0) {
        global_channel = 0;
    }
}

/* ============================================
   DEMONSTRATION 4: Array Access via Base Pointer
   
   KEY CONCEPTS:
   - array[i] is EXACTLY THE SAME as *(array + i)
   - Array name = pointer to first element
   - This is why arrays and pointers are similar!
   ============================================ */

void demonstrate_array_base_pointer(void)
{
    /* ========================================
       METHOD 1: Traditional array syntax
       ======================================== */
    
    Dio_ChannelType val0_array = channel_array[0];
    Dio_ChannelType val1_array = channel_array[1];
    Dio_ChannelType val2_array = channel_array[2];
    
    /* ========================================
       METHOD 2: Pointer arithmetic (IDENTICAL!)
       ======================================== */
    
    Dio_ChannelArrayPtrType base = channel_array;
    
    Dio_ChannelType val0_ptr = *(base + 0);
    Dio_ChannelType val1_ptr = *(base + 1);
    Dio_ChannelType val2_ptr = *(base + 2);
    
    /* LEARNING POINT:
     * 
     * These are EXACTLY THE SAME:
     * 
     * channel_array[i]  ≡  *(channel_array + i)
     * 
     * When compiler sees channel_array[i], it converts to:
     * *(channel_array + i)
     * 
     * Array name is just a constant pointer to first element!
     * 
     * Visual:
     * 
     * channel_array:    [0][1][2][3][4][5][6][7]
     *                    ↑  ↑  ↑
     * channel_array+0  --+  |  |
     * channel_array+1  -----+  |
     * channel_array+2  --------+
     */
    
    record_demo_data(&channel_array[0], channel_array[0]);
    record_demo_data(base + 0, *(base + 0));
    
    /* ========================================
       DEMONSTRATION: They're the same!
       ======================================== */
    
    boolean all_equal = TRUE;
    
    if (val0_array != val0_ptr) all_equal = FALSE;
    if (val1_array != val1_ptr) all_equal = FALSE;
    if (val2_array != val2_ptr) all_equal = FALSE;
    
    /* all_equal should be TRUE */
    
    record_demo_data(&all_equal, all_equal);
    
    /* Breakpoint for GDB inspection */
    __asm volatile("nop");
    
    /* Prevent optimization */
    if (all_equal == FALSE) {
        global_channel = 0;
    }
}

/* ============================================
   DEMONSTRATION 5: Const Pointer Variations
   
   KEY CONCEPTS:
   - Pointer to const: can't modify data
   - Const pointer: can't change where it points
   - Const pointer to const: nothing can change!
   ============================================ */

void demonstrate_const_pointers(void)
{
    Dio_LevelType level = STD_HIGH;
    Dio_LevelType another_level = STD_LOW;
    
    /* ========================================
       VARIATION 1: Normal pointer (no const)
       ======================================== */
    
    Dio_LevelPtrType ptr1 = &level;
    
    *ptr1 = STD_LOW;      /* ✓ Can modify data */
    ptr1 = &another_level; /* ✓ Can reassign pointer */
    
    /* BOTH operations are allowed! */
    
    /* ========================================
       VARIATION 2: Pointer to const data
       const Dio_LevelType* ptr2
       ======================================== */
    
    Dio_LevelConstPtrType ptr2 = &level;
    
    /* *ptr2 = STD_LOW; */    /* ✗ COMPILER ERROR: Can't modify const data */
    ptr2 = &another_level;    /* ✓ Can reassign pointer */
    
    /* Can change WHERE ptr2 points, but not the data it points to */
    
    /* ========================================
       VARIATION 3: Const pointer to data
       Dio_LevelType* const ptr3
       ======================================== */
    
    Dio_LevelPtrConstType ptr3 = &level;
    
    *ptr3 = STD_LOW;          /* ✓ Can modify data */
    /* ptr3 = &another_level; */  /* ✗ COMPILER ERROR: Can't reassign const pointer */
    
    /* Can change the data, but pointer itself is fixed */
    
    /* ========================================
       VARIATION 4: Const pointer to const data
       const Dio_LevelType* const ptr4
       ======================================== */
    
    Dio_LevelConstPtrConstType ptr4 = &level;
    
    /* *ptr4 = STD_LOW; */         /* ✗ COMPILER ERROR: Can't modify const data */
    /* ptr4 = &another_level; */   /* ✗ COMPILER ERROR: Can't reassign const pointer */
    
    /* NOTHING can change! Maximum protection! */
    
    /* ========================================
       REAL-WORLD USAGE IN AUTOSAR
       ======================================== */
    
    /* Example: Configuration pointer (ROM data, never changes)
     * 
     * const Dio_ChannelConfigType* const ConfigPtr = &RomConfig;
     * 
     * ConfigPtr points to ROM data:
     * - Can't modify config (it's in ROM!)
     * - Can't change pointer (always points to same config!)
     * 
     * This is VERY common in AUTOSAR!
     */
    
    record_demo_data(ptr1, *ptr1);
    record_demo_data(ptr2, *ptr2);
    record_demo_data(ptr3, *ptr3);
    record_demo_data(ptr4, *ptr4);
    
    /* Breakpoint for GDB inspection */
    __asm volatile("nop");
    
    /* Prevent optimization */
    if (level != another_level) {
        global_level = level;
    }
}

/* ============================================
   SUMMARY FUNCTION
   
   This runs all demonstrations in sequence
   ============================================ */

void run_all_pointer_demonstrations(void)
{
    /* Reset demo tracking */
    demo_index = 0;
    
    /* Run each demonstration */
    demonstrate_dereference_and_address();
    demonstrate_null_ptr();
    demonstrate_pointer_arithmetic();
    demonstrate_array_base_pointer();
    demonstrate_const_pointers();
}

/* ============================================
   LEARNING QUESTIONS:
   
   After running in GDB, answer these:
   
   1. Dereference & Address:
      - What's the relationship between & and *?
      - If ptr = &var, does *ptr == var?
      - Can you modify var through ptr?
   
   2. NULL_PTR:
      - What value is NULL_PTR? (check in GDB!)
      - Why check before dereferencing?
      - What happens if you dereference NULL?
   
   3. Pointer Arithmetic:
      - If ptr is uint8*, what's (ptr + 1) - ptr in bytes?
      - If ptr is uint32*, what's (ptr + 1) - ptr in bytes?
      - Why does the type matter?
   
   4. Array Base Pointer:
      - Is arr[3] the same as *(arr + 3)?
      - What does the array name represent?
      - Can you increment an array name? Why not?
   
   5. Const Pointers:
      - What can you change with "const T* ptr"?
      - What can you change with "T* const ptr"?
      - When would you use each variation?
   ============================================ */
