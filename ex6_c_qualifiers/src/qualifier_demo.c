/**
 * @file qualifier_demo.c
 * @brief Demonstrates typedef scenarios, const, and volatile in AUTOSAR style
 * 
 * Sections:
 *   1. typedef - All common scenarios (alias, struct, enum, fn pointer, array)
 *   2. static local - counter persisting between calls
 *   3. extern - accessing variables from module_a
 *   4. const - data in Flash (.rodata)
 *   5. volatile - optimization barrier (hardware register pattern)
 *   6. Pointer qualifiers - const *, * const, const * const
 * 
 * Inspect with GDB: make gdb (loads gdb_commands.txt automatically)
 */

#include "../Platform_Types.h"
#include "../Std_Types.h"
#include "module_a.h"


/* ============================================================
   DWARF type reference variables
   Ensures every AUTOSAR type has debug info so GDB can resolve them.
   ============================================================ */

uint8   ref_uint8   = 0xAA;
uint16  ref_uint16  = 0xBBBB;
uint32  ref_uint32  = 0xCCCCCCCC;
sint8   ref_sint8   = -1;
sint16  ref_sint16  = -1;
sint32  ref_sint32  = -1;
boolean ref_boolean = TRUE;


/* ============================================================
   SECTION 1: typedef - All possible scenarios
   ============================================================
   
   typedef creates an alias for an existing type. Used heavily in
   AUTOSAR for:
     - Module-specific type names (Can_IdType, Adc_ValueType)
     - Function pointer types (callbacks)
     - Portable abstractions (hide platform details)
   ============================================================ */

/* Scenario 1: Alias for a primitive type */
typedef uint16 Can_IdType;
typedef uint8  Can_DlcType;

/* Scenario 2: typedef for a struct */
typedef struct {
    Can_IdType  id;
    Can_DlcType length;
    uint8       data[8];
} Can_PduType;

/* Scenario 3: typedef for an enum */
typedef enum {
    CAN_UNINIT = 0,
    CAN_READY,
    CAN_BUSY,
    CAN_ERROR
} Can_StateType;

/* Scenario 4: typedef for a function pointer (callback) */
typedef void (*Can_RxCallbackType)(Can_IdType id, const uint8* data, Can_DlcType len);

/* Scenario 5: typedef for a fixed-size array */
typedef uint8 Can_DataBuffer_8[8];

/* Scenario 6: typedef combining struct with other typedefs inside */
typedef struct {
    Can_StateType        state;
    Can_PduType          lastPdu;
    Can_RxCallbackType   rxCallback;
    Can_DataBuffer_8     rxBuffer;
} Can_ControllerType;

/* Scenario 7: typedef for a pointer to const data */
typedef const uint8* Can_ReadOnlyDataPtr;


/* Variables using each typedef - so GDB can resolve them */
Can_IdType           tdef_can_id       = 0x123;
Can_DlcType          tdef_can_dlc      = 8;
Can_PduType          tdef_can_pdu      = { 0x100, 4, {0x11, 0x22, 0x33, 0x44, 0, 0, 0, 0} };
Can_StateType        tdef_can_state    = CAN_READY;
Can_DataBuffer_8     tdef_can_buf      = {0xA, 0xB, 0xC, 0xD, 0xE, 0xF, 0x10, 0x11};
Can_ControllerType   tdef_can_ctrl;
Can_ReadOnlyDataPtr  tdef_read_ptr     = NULL_PTR;


/* Example callback function - matches Can_RxCallbackType */
static void demo_rx_handler(Can_IdType id, const uint8* data, Can_DlcType len)
{
    /* Would process received CAN frame here.
       Cast to void to suppress unused-parameter warnings. */
    (void)id;
    (void)data;
    (void)len;
}

Can_RxCallbackType tdef_rx_callback = demo_rx_handler;


/* ============================================================
   SECTION 2: static - file scope and local scope
   ============================================================ */

/* File-scope static: internal linkage (other files can't see this) */
static uint32 module_private_counter = 0;

/* File-scope static function: private to this file */
static void increment_private_counter(void)
{
    module_private_counter++;
}

/**
 * @brief Demonstrates 'static local' - variable persists across calls
 * 
 * Without 'static', call_count would be a normal local variable:
 *   - Initialized to 0 on EVERY call
 *   - Always returns 1
 * 
 * With 'static':
 *   - Initialized to 0 ONCE at program load
 *   - Keeps its value between calls
 *   - Returns 1, 2, 3, 4, ... on successive calls
 */
uint32 StaticLocal_CountCalls(void)
{
    static uint32 call_count = 0;
    call_count++;
    return call_count;
}


/* ============================================================
   SECTION 3: extern - accessing variables from other files
   ============================================================
   
   The 'extern' keyword declares a variable that is defined in
   another translation unit (another .c file). The linker resolves
   the reference at link time.
   
   These are declared in module_a.h, defined in module_a.c.
   We include the header to get the declarations.
   ============================================================ */

/* module_a_shared_counter and module_a_version come from module_a.h */


/* ============================================================
   SECTION 4: const - Data placed in Flash (.rodata)
   ============================================================ */

/* const scalar - in Flash */
const uint32 const_flash_magic = 0xDEADBEEF;

/* const array - lookup table, placed in Flash */
const uint16 const_temp_lookup[16] = {
    0, 100, 200, 300, 400, 500, 600, 700,
    800, 900, 1000, 1100, 1200, 1300, 1400, 1500
};

/* const struct - AUTOSAR configuration pattern */
typedef struct {
    Can_IdType   MessageId;
    Can_DlcType  DataLength;
    uint8        Priority;
    uint16       Timeout_ms;
} Can_MsgConfigType;

const Can_MsgConfigType const_can_config[3] = {
    { 0x100, 8, 1,  50 },
    { 0x200, 4, 2, 100 },
    { 0x300, 2, 3, 200 }
};

/* Non-const counterpart for comparison - in RAM (.data) */
Can_MsgConfigType ram_can_config[3] = {
    { 0x100, 8, 1,  50 },
    { 0x200, 4, 2, 100 },
    { 0x300, 2, 3, 200 }
};


/* ============================================================
   SECTION 5: volatile - Prevents compiler optimization
   ============================================================
   
   'volatile' tells the compiler: "This value can change at any
   time, outside of my control. Always read it from memory, never
   cache it in a register."
   
   Required for:
     - Hardware registers (changed by hardware, not by code)
     - Variables shared with ISRs (changed asynchronously)
     - Memory-mapped I/O
   ============================================================ */

/* Simulated hardware register (in real code: at a specific address) */
volatile uint32 volatile_status_reg = 0;

/* Read-only hardware register: const volatile
   - volatile: always re-read, hardware may have changed it
   - const:    our code is not allowed to write to it    */
const volatile uint32 const_volatile_id_reg = 0x1234ABCD;

/* Pointer to a hardware register at a fixed address.
   In real Stellaris code:
     #define GPIO_PORTA_DATA_R  (*(volatile uint32*)0x400043FC)
   For this demo we point to our own simulated register. */
volatile uint32* hw_reg_ptr = &volatile_status_reg;


/* ============================================================
   SECTION 6: Pointer qualifier variations
   ============================================================
   
   Three distinct pointer types - the position of 'const' matters!
   
     const uint8 *p         - pointer to const data
                              p can change, *p cannot
   
     uint8 * const p        - const pointer to data
                              p cannot change, *p can
   
     const uint8 * const p  - const pointer to const data
                              neither can change
   ============================================================ */

static uint8 data_a = 0x55;
static uint8 data_b = 0xAA;

/* Can point elsewhere, but cannot modify *ptr */
const uint8 *ptr_to_const = &data_a;

/* Cannot point elsewhere, but can modify *ptr */
uint8 * const const_ptr = &data_a;

/* Neither pointer nor data can be modified through it */
const uint8 * const const_ptr_to_const = &data_a;


/* ============================================================
   Result variables for GDB inspection
   ============================================================ */

uint32 demo_static_call1;
uint32 demo_static_call2;
uint32 demo_static_call3;
uint32 demo_extern_counter;
uint32 demo_extern_state;
uint8  demo_version;
uint8  demo_val_via_ptr_to_const;
uint8  demo_val_via_const_ptr;
uint32 demo_volatile_after_writes;


/* ============================================================
   Demo runner - populates all demo_* variables for GDB inspection
   ============================================================ */
void qualifier_demo_run(void)
{
    /* --- static local --- */
    demo_static_call1 = StaticLocal_CountCalls();  /* 1 */
    demo_static_call2 = StaticLocal_CountCalls();  /* 2 */
    demo_static_call3 = StaticLocal_CountCalls();  /* 3 */

    /* --- file-scope static: call the private function --- */
    increment_private_counter();
    increment_private_counter();
    /* module_private_counter is now 2 */

    /* --- extern: use the public API of module_a --- */
    ModuleA_IncrementCounter();
    ModuleA_IncrementCounter();
    ModuleA_IncrementCounter();
    demo_extern_counter = ModuleA_GetCounter();       /* 3 */
    demo_extern_state   = ModuleA_GetInternalState(); /* 3 */
    demo_version        = module_a_version;           /* 0x12 (direct extern access) */

    /* --- pointer qualifiers --- */
    demo_val_via_ptr_to_const = *ptr_to_const;   /* OK: read via ptr-to-const */
    /* *ptr_to_const = 0x11; */                  /* ERROR: cannot write through ptr-to-const */

    *const_ptr = 0x77;                            /* OK: data itself is writable */
    demo_val_via_const_ptr = *const_ptr;
    /* const_ptr = &data_b; */                   /* ERROR: pointer itself is const */

    /* --- volatile: compiler must not optimize these away --- */
    volatile_status_reg = 0x1;
    volatile_status_reg = 0x2;
    volatile_status_reg = 0x3;
    demo_volatile_after_writes = volatile_status_reg;

    /* --- Populate nested typedef'd struct --- */
    tdef_can_ctrl.state      = CAN_BUSY;
    tdef_can_ctrl.lastPdu    = tdef_can_pdu;
    tdef_can_ctrl.rxCallback = tdef_rx_callback;
    tdef_can_ctrl.rxBuffer[0] = 0xDE;
    tdef_can_ctrl.rxBuffer[1] = 0xAD;

    /* --- Invoke the callback via function-pointer typedef --- */
    if (tdef_rx_callback != NULL_PTR) {
        tdef_rx_callback(tdef_can_pdu.id, tdef_can_pdu.data, tdef_can_pdu.length);
    }
}
