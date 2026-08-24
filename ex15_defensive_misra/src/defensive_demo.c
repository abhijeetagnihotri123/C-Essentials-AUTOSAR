/**
 * @file defensive_demo.c
 * @brief Defensive coding practices and MISRA C in AUTOSAR context
 *
 * MISRA C:2012 rules referenced throughout:
 *
 *   Rule 10.1  - Operands shall not be of an inappropriate essential type
 *   Rule 10.3  - Value shall not be assigned to object with narrower type
 *   Rule 10.4  - Both operands of arithmetic op shall have same type category
 *   Rule 10.6  - Value of composite expression shall not be assigned to wider type
 *   Rule 14.4  - Controlling expression shall be essentially boolean
 *   Rule 15.5  - Function with non-void return type: every path returns a value
 *   Rule 16.4  - Every switch shall have a default clause
 *   Rule 16.6  - Every switch shall have at least two switch-clauses
 *   Rule 17.2  - Functions shall not call themselves directly or indirectly
 *
 * AUTOSAR defensive pattern:
 *   Every public API function follows this template:
 *
 *     Std_ReturnType Module_Function(TypeA paramA, TypeB* paramB)
 *     {
 *         // 1. Check module initialised
 *         // 2. Validate all parameters (NULL, range, length)
 *         // 3. Report violations via Det_ReportError()
 *         // 4. Return E_NOT_OK on any violation
 *         // 5. Perform the actual work
 *         // 6. Return E_OK
 *     }
 */

#include "../demo_types.h"

/* ============================================================
   DWARF reference variables
   ============================================================ */
uint8   ref_uint8   = 0xAAu;
uint16  ref_uint16  = 0xBBBBu;
uint32  ref_uint32  = 0xCCCCCCCCu;
sint8   ref_sint8   = -1;
sint16  ref_sint16  = -1;
sint32  ref_sint32  = -1;
boolean ref_boolean = TRUE;

/* ============================================================
   DET storage
   ============================================================ */
Det_ErrorRecordType g_det_records[DET_MAX_RECORDS] = {{ 0u, 0u, 0u, 0u }};
uint8               g_det_record_count = 0u;

/* ============================================================
   Section 1 variables
   ============================================================ */
Std_ReturnType  demo_null_ptr_caught   = E_OK;
Std_ReturnType  demo_valid_ptr_result  = E_NOT_OK;
uint8           demo_null_det_triggered = 0u;
Sensor_DataType demo_sensor_good = { 2048u, 165u, 3u, TRUE };

/* ============================================================
   Section 2 variables
   ============================================================ */
Std_ReturnType demo_range_bad_low  = E_OK;
Std_ReturnType demo_range_bad_high = E_OK;
Std_ReturnType demo_range_good     = E_NOT_OK;
uint8          demo_range_det_count = 0u;
uint16         demo_accepted_value  = 0u;

/* ============================================================
   Section 3 variables
   ============================================================ */
OverflowCheckType demo_u8_add_overflow   = { 0u, 0u, 0u };
OverflowCheckType demo_u16_mul_overflow  = { 0u, 0u, 0u };
OverflowCheckType demo_s16_sub_underflow = { 0u, 0u, 0u };
OverflowCheckType demo_u32_accumulate    = { 0u, 0u, 0u };

/* ============================================================
   Section 4 variables
   ============================================================ */
uint16 demo_narrow_bad_result  = 0u;
uint16 demo_narrow_good_result = 0u;
sint32 demo_mixed_sign_bad     = 0;
uint32 demo_mixed_sign_safe    = 0u;
uint8  demo_controlling_expr_ok = 0u;
uint32 demo_composite_bad      = 0u;
uint32 demo_composite_good     = 0u;

/* ============================================================
   Section 5 variables
   ============================================================ */
uint8        demo_switch_missing_default = 0u;
uint8        demo_switch_with_default    = 0u;
uint8        demo_switch_det_on_default  = 0u;
uint8        demo_switch_all_enums       = 0u;
Fsm_StateType demo_fsm_state_in  = FSM_IDLE;
Fsm_StateType demo_fsm_state_out = FSM_UNINIT;

/* ============================================================
   Section 6 variables
   ============================================================ */
BoolCheckType demo_bool_check_if    = { FALSE, 0u };
BoolCheckType demo_bool_check_while = { FALSE, 0u };
uint8         demo_non_bool_control_risk = 0u;
uint8         demo_bool_control_safe     = 0u;

/* ============================================================
   Section 7 variables
   ============================================================ */
uint16 demo_safe_array[SAFE_ARRAY_SIZE] =
    { 100u, 200u, 300u, 400u, 500u, 600u, 700u, 800u };
BoundsCheckType demo_bounds_normal   = { 0u, 0u };
BoundsCheckType demo_bounds_edge     = { 0u, 0u };
BoundsCheckType demo_bounds_overflow = { 0u, 0u };

/* ============================================================
   Section 8 variables
   ============================================================ */
Can_PduType    demo_can_pdu           = { 0x123u, 8u, {0x11,0x22,0x33,0x44,0x55,0x66,0x77,0x88} };
Std_ReturnType demo_can_send_null_ptr = E_OK;
Std_ReturnType demo_can_send_bad_dlc  = E_OK;
Std_ReturnType demo_can_send_bad_id   = E_OK;
Std_ReturnType demo_can_send_good     = E_NOT_OK;
uint8          demo_api_det_total     = 0u;


/* ============================================================
   Limits and constants
   ============================================================ */
#define SENSOR_RAW_MIN     ((uint16)0u)
#define SENSOR_RAW_MAX     ((uint16)4095u)
#define SENSOR_CHANNEL_MAX ((uint8)15u)
#define CAN_MAX_STANDARD_ID ((uint16)0x7FFu)
#define CAN_MAX_DLC         ((uint8)8u)
#define U8_MAX_VAL          ((uint8)0xFFu)
#define U16_MAX_VAL         ((uint16)0xFFFFu)


/* ============================================================
   SECTION 1: NULL pointer defensive checks
   ============================================================
   
   MISRA Rule 18.1: A pointer shall not point to an element beyond
   the end of an array object.
   AUTOSAR standard: Every pointer parameter must be validated before
   dereferencing. Report via DET and return E_NOT_OK immediately.
   
   BAD (no check):
     void Sensor_Process(Sensor_DataType* data) {
         data->isValid = TRUE;   // CRASH if data is NULL
     }
   
   GOOD (defensive check):
     Std_ReturnType Sensor_Process(Sensor_DataType* data) {
         if (data == NULL_PTR) {
             Det_ReportError(..., DET_E_PARAM_POINTER);
             return E_NOT_OK;
         }
         data->isValid = TRUE;
         return E_OK;
     }
   ============================================================ */

/* GOOD: AUTOSAR-compliant function with NULL check */
static Std_ReturnType Sensor_Process(Sensor_DataType* data)
{
    /* MISRA Rule 14.4: controlling expression shall be boolean */
    if (data == NULL_PTR) {
        Det_ReportError(MODULE_ID_DEFENSIVE, 0u, 0x01u, DET_E_PARAM_POINTER);
        return E_NOT_OK;   /* immediate exit - no further access */
    }

    /* Safe to dereference - pointer is validated */
    data->isValid    = (uint8)(data->rawValue <= SENSOR_RAW_MAX ? TRUE : FALSE);
    data->scaledValue = (uint16)((uint32)data->rawValue * 10u / 40u);
    return E_OK;
}

static void Demo_NullPointerChecks(void)
{
    Sensor_DataType sensor_local = { 1600u, 0u, 2u, FALSE };
    uint8 det_before = g_det_record_count;

    /* Call with NULL pointer - should be caught */
    demo_null_ptr_caught = Sensor_Process(NULL_PTR);
    /* E_NOT_OK and DET record added */

    demo_null_det_triggered = (g_det_record_count > det_before) ? 1u : 0u;

    /* Call with valid pointer - should succeed */
    demo_valid_ptr_result = Sensor_Process(&sensor_local);
    /* E_OK, data is modified */

    demo_sensor_good = sensor_local;
}


/* ============================================================
   SECTION 2: Parameter range validation
   ============================================================
   
   AUTOSAR pattern: validate EVERY parameter for:
     - NULL (for pointers)
     - Minimum bound (for numeric values)
     - Maximum bound (for numeric values)
     - Valid enum range (for enum parameters)
   
   Return E_NOT_OK and report to DET for any violation.
   The actual work must NOT execute if any parameter is invalid.
   ============================================================ */

/* GOOD: checks both lower and upper bounds explicitly */
static Std_ReturnType Sensor_SetRawValue(uint8   channel,
                                          uint16  rawValue,
                                          uint16* result)
{
    /* Parameter 1: channel must be in range 0..15 */
    if (channel > SENSOR_CHANNEL_MAX) {
        Det_ReportError(MODULE_ID_DEFENSIVE, 0u, 0x02u, DET_E_PARAM_VALUE);
        return E_NOT_OK;
    }

    /* Parameter 2: rawValue must be in 12-bit ADC range */
    if (rawValue > SENSOR_RAW_MAX) {
        Det_ReportError(MODULE_ID_DEFENSIVE, 0u, 0x02u, DET_E_PARAM_VALUE);
        return E_NOT_OK;
    }

    /* Parameter 3: result pointer must not be NULL */
    if (result == NULL_PTR) {
        Det_ReportError(MODULE_ID_DEFENSIVE, 0u, 0x02u, DET_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    /* All parameters validated - safe to execute */
    *result = rawValue;
    (void)channel;   /* used in real HW access */
    return E_OK;
}

static void Demo_RangeValidation(void)
{
    uint16 out = 0u;
    uint8 det_before = g_det_record_count;

    /* Test 1: channel too high */
    demo_range_bad_low = Sensor_SetRawValue(255u, 2000u, &out);
    /* E_NOT_OK, DET triggered */

    /* Test 2: raw value out of 12-bit range */
    demo_range_bad_high = Sensor_SetRawValue(0u, 5000u, &out);
    /* E_NOT_OK, DET triggered */

    /* Test 3: valid parameters */
    demo_range_good = Sensor_SetRawValue(3u, 2048u, &out);
    /* E_OK */

    demo_range_det_count = (uint8)(g_det_record_count - det_before);
    demo_accepted_value  = out;   /* 2048 - only set on valid call */
}


/* ============================================================
   SECTION 3: Integer overflow / underflow prevention
   ============================================================
   
   MISRA Rule 12.1: The precedence of operators within expressions
   should be made explicit.
   MISRA Rule 12.2: The right-hand operand of a shift operator shall
   lie in the range zero to one less than the width in bits.
   
   Overflow is undefined behaviour for signed types (MISRA 12.4).
   For unsigned types it wraps, which is also usually wrong.
   
   AUTOSAR pattern: before any arithmetic, check if the result
   would overflow. Either saturate, return E_NOT_OK, or use a
   wider type for the intermediate calculation.
   ============================================================ */

/* GOOD: saturating addition for uint8 */
static uint8 U8_SaturatingAdd(uint8 a, uint8 b)
{
    uint16 wide = (uint16)a + (uint16)b;  /* wider type for intermediate */
    if (wide > (uint16)U8_MAX_VAL) {
        return U8_MAX_VAL;   /* saturate at maximum */
    }
    return (uint8)wide;      /* MISRA Rule 10.3: explicit narrow cast */
}

/* GOOD: checked multiplication for uint16 */
static Std_ReturnType U16_CheckedMul(uint16 a, uint16 b,
                                      uint16* result)
{
    uint32 wide = (uint32)a * (uint32)b;  /* wider intermediate */
    if (wide > (uint32)U16_MAX_VAL) {
        Det_ReportError(MODULE_ID_OVERFLOW, 0u, 0x01u, DET_E_OVERFLOW);
        *result = U16_MAX_VAL;  /* saturate */
        return E_NOT_OK;
    }
    *result = (uint16)wide;
    return E_OK;
}

/* GOOD: checked subtraction that prevents underflow */
static uint32 U32_SafeSubtract(uint32 a, uint32 b)
{
    if (b > a) {
        Det_ReportError(MODULE_ID_OVERFLOW, 0u, 0x02u, DET_E_OVERFLOW);
        return 0u;     /* clamp to zero, not undefined wrap */
    }
    return (a - b);
}

static void Demo_OverflowPrevention(void)
{
    uint16 mul_result = 0u;

    /* uint8 overflow: 200 + 100 = 300, but uint8 max = 255 */
    demo_u8_add_overflow.unsafe_result  = (uint32)((uint8)(200u + 100u)); /* 44 - wraps! */
    demo_u8_add_overflow.safe_result    = (uint32)U8_SaturatingAdd(200u, 100u); /* 255 */
    demo_u8_add_overflow.overflow_prevented =
        (demo_u8_add_overflow.safe_result == 255u) ? 1u : 0u;

    /* uint16 multiply overflow: 0x200 * 0x200 = 0x40000, but max = 0xFFFF */
    demo_u16_mul_overflow.unsafe_result = (uint32)((uint16)(0x200u * 0x200u)); /* wraps to 0 */
    (void)U16_CheckedMul(0x200u, 0x200u, &mul_result);
    demo_u16_mul_overflow.safe_result   = (uint32)mul_result;  /* 0xFFFF saturated */
    demo_u16_mul_overflow.overflow_prevented =
        (mul_result == U16_MAX_VAL) ? 1u : 0u;

    /* uint32 subtraction underflow: 100 - 200 would wrap */
    demo_s16_sub_underflow.unsafe_result    = (uint32)(100u - 200u); /* 0xFFFFFF9C wraps */
    demo_s16_sub_underflow.safe_result      = U32_SafeSubtract(100u, 200u); /* 0 clamped */
    demo_s16_sub_underflow.overflow_prevented =
        (demo_s16_sub_underflow.safe_result == 0u) ? 1u : 0u;

    /* uint32 accumulation: use wide intermediate */
    {
        uint16 samples[4] = { 0xF000u, 0xF000u, 0xF000u, 0xF000u };
        uint32 safe_sum = 0u;
        uint16 unsafe_sum = 0u;
        uint8 i;
        for (i = 0u; i < 4u; i++) {
            safe_sum   += (uint32)samples[i];  /* promote to uint32 first */
            unsafe_sum  = (uint16)(unsafe_sum + samples[i]); /* wraps in uint16 */
        }
        demo_u32_accumulate.safe_result   = safe_sum;    /* 0x3C000 correct  */
        demo_u32_accumulate.unsafe_result = (uint32)unsafe_sum; /* 0xC000 wrong */
        demo_u32_accumulate.overflow_prevented =
            (safe_sum != (uint32)unsafe_sum) ? 1u : 0u;
    }
}


/* ============================================================
   SECTION 4: MISRA C type conversion rules
   ============================================================
   
   Rule 10.3: Value shall not be assigned to a narrower essential type
   Rule 10.4: Both arithmetic operands shall have the same type category
   Rule 10.6: Composite expression shall not be assigned to wider type
              without explicit cast (the U suffix issue)
   ============================================================ */
static void Demo_TypeConversions(void)
{
    /* Rule 10.3: narrowing conversion */
    uint32 wide_val = 0x0001FF00u;

    /* BAD: implicit narrowing, loses the upper bits silently */
    demo_narrow_bad_result = (uint16)wide_val;   /* 0xFF00 - partial data! */
    /* In real code this would be assigned without the cast, which
       violates Rule 10.3. We show it with the cast for clarity.    */

    /* GOOD: check that narrowing is safe before doing it */
    if (wide_val <= (uint32)U16_MAX_VAL) {
        demo_narrow_good_result = (uint16)wide_val;
    } else {
        demo_narrow_good_result = U16_MAX_VAL;  /* explicit saturation */
        Det_ReportError(MODULE_ID_MISRA, 0u, 0x01u, DET_E_OVERFLOW);
    }

    /* Rule 10.4: mixed signed/unsigned comparison is dangerous
       sint32 x = -1; uint32 y = 1;
       x < y is TRUE in signed, but -1 as uint32 is 0xFFFFFFFF > 1 */
    {
        sint32 neg_val = -1;
        uint32 pos_val = 1u;

        /* BAD: mixed sign comparison - undefined behaviour for > < */
        /* To show the risk without actually triggering UB, we cast explicitly */
        demo_mixed_sign_bad = (sint32)((uint32)neg_val > pos_val ? 1 : 0);
        /* This evaluates TRUE because (uint32)-1 = 0xFFFFFFFF > 1 */

        /* GOOD: cast to a common type first */
        demo_mixed_sign_safe =
            ((uint32)neg_val > pos_val) ? 1u : 0u;
        /* Same result but intention is explicit */
    }

    /* Rule 14.4: controlling expression shall be essentially boolean */
    {
        uint8 flag = 2u;  /* not 0 or 1 */

        /* BAD: using a non-boolean integer as controlling expression */
        demo_non_bool_control_risk = 0u;
        if (flag != 0u) {          /* MISRA compliant: explicit boolean test */
            demo_non_bool_control_risk = 1u;
        }

        /* GOOD: ensure controlling expression is boolean */
        boolean is_active = (flag != 0u);  /* convert to boolean once */
        demo_bool_control_safe = 0u;
        if (is_active == TRUE) {
            demo_bool_control_safe = 1u;
        }
        demo_controlling_expr_ok = demo_bool_control_safe;
    }

    /* Rule 10.6: composite expression assigned to wider type
       The expression 'a + b' is evaluated in the type of a and b.
       If a and b are uint16 and the sum overflows, the result is
       wrong BEFORE being assigned to uint32.                       */
    {
        uint16 a = 0xF000u;
        uint16 b = 0x2000u;

        /* BAD: arithmetic in uint16, THEN widened - too late! */
        demo_composite_bad = (uint32)(a + b);  /* 0xF000+0x2000=0x1000 wraps */

        /* GOOD: promote BEFORE arithmetic */
        demo_composite_good = (uint32)a + (uint32)b;  /* 0x11000 correct */
    }
}


/* ============================================================
   SECTION 5: Switch statement completeness (MISRA Rule 16.x)
   ============================================================
   
   Rule 16.4: Every switch statement shall have a default clause.
   Rule 16.6: Every switch statement shall have at least two
              switch-clauses (a single case + default counts).
   Rule 16.5: A default label shall appear as either the first or
              the last switch label of a switch statement.
   
   AUTOSAR pattern: default clause always calls Det_ReportError
   to catch unexpected state/value combinations during development.
   ============================================================ */

static uint8 Fsm_ProcessEvent_Bad(Fsm_StateType state)
{
    /* BAD: no default clause - MISRA Rule 16.4 violation
       If an unexpected state is passed, nothing happens silently.
       No error is reported. Behaviour is undefined.               */
    switch (state) {
        case FSM_IDLE:    return 1u;
        case FSM_RUNNING: return 2u;
        case FSM_ERROR:   return 3u;
        /* FSM_UNINIT and FSM_SHUTDOWN silently fall through! */
    }
    return 0u;  /* Rule 15.5: ensure all paths return */
}

static uint8 Fsm_ProcessEvent_Good(Fsm_StateType state)
{
    /* GOOD: every case covered, default catches unexpected values */
    switch (state) {
        case FSM_UNINIT:
            return 0u;

        case FSM_IDLE:
            return 1u;

        case FSM_RUNNING:
            return 2u;

        case FSM_ERROR:
            return 3u;

        case FSM_SHUTDOWN:
            return 4u;

        default:
            /* This should never be reached if Fsm_StateType is used correctly.
               In development builds, DET will catch it.                       */
            Det_ReportError(MODULE_ID_SWITCH, 0u, 0x01u, DET_E_PARAM_VALUE);
            return 0xFFu;
    }
}

static void Demo_SwitchCompleteness(void)
{
    uint8 det_before = g_det_record_count;

    demo_fsm_state_in = FSM_RUNNING;

    /* Both calls process the same state */
    demo_switch_missing_default = Fsm_ProcessEvent_Bad(demo_fsm_state_in);
    demo_switch_with_default    = Fsm_ProcessEvent_Good(demo_fsm_state_in);

    /* FSM_RUNNING returns 2 from both - same for known states */

    /* Now pass an unexpected value to both functions */
    /* Cast to show what happens with an out-of-range enum value */
    {
        Fsm_StateType bad_state = (Fsm_StateType)99u;  /* not a valid enum */

        demo_switch_det_on_default = Fsm_ProcessEvent_Good(bad_state);
        /* default clause fires, DET record added */
    }

    demo_switch_all_enums = 1u;  /* confirms all enums were covered by Good version */

    /* One DET record should have been added for the bad state */
    demo_switch_det_on_default = (uint8)(g_det_record_count - det_before);
}


/* ============================================================
   SECTION 6: Boolean controlling expressions (MISRA Rule 14.4)
   ============================================================
   
   Rule 14.4: The controlling expression of an if statement, the
   controlling expression of an iteration-statement, and each
   operand of logical-and or logical-or shall be essentially boolean.
   
   PROBLEM:
     uint8 status = get_status();  // returns 0, 1, 2, 3 ...
     if (status) { ... }           // MISRA violation: not boolean
   
   Reads like "if status is truthy" but misses the intent.
   What if status == 2 means error, and 0 means success?
   Then "if (status)" accidentally catches errors.
   
   SOLUTION:
     if (status == MODULE_STATUS_OK) { ... }   // explicit intent
     if (status != 0u) { ... }                 // explicit boolean
   ============================================================ */
static void Demo_BooleanExpressions(void)
{
    uint8 sensor_count = 4u;
    uint8 loop_counter = 0u;
    boolean all_valid  = TRUE;
    uint16  val = 512u;

    /* BAD: integer used as controlling expression in if */
    /* (shown commented - would trigger compiler warning with -Wbad-function-cast) */
    /*
     * if (sensor_count) { ... }   MISRA 14.4 violation
     */

    /* GOOD: explicit boolean test */
    demo_bool_check_if.result = FALSE;
    if (sensor_count > 0u) {   /* essentially boolean: > returns 0 or 1 */
        demo_bool_check_if.result = TRUE;
    }
    demo_bool_check_if.violation_detected = 0u;  /* no violation */

    /* GOOD: while loop with boolean condition */
    demo_bool_check_while.result = FALSE;
    while (loop_counter < sensor_count) {  /* essentially boolean */
        loop_counter++;
        if (val > SENSOR_RAW_MAX) {
            all_valid = FALSE;
        }
    }
    demo_bool_check_while.result = all_valid;
    demo_bool_check_while.violation_detected = 0u;

    /* Demonstrate risk: non-boolean in controlling expression */
    {
        uint8 error_code = 2u;   /* 2 = specific error, not "truthy/falsy" */

        demo_non_bool_control_risk = 0u;

        /* BAD intent: developer meant to check "is there an error?" */
        /* if (error_code) - catches 2 (error) but also 1 (warn) and 3 (fatal) */
        /* GOOD: be explicit about which values are errors */
        if ((error_code == 1u) || (error_code == 2u) || (error_code == 3u)) {
            demo_non_bool_control_risk = 1u;  /* correctly detects error */
        }
    }
}


/* ============================================================
   SECTION 7: Array bounds protection
   ============================================================
   
   MISRA Rule 18.1: A pointer resulting from arithmetic on a pointer
   operand shall address an element of the same array as that pointer.
   
   AUTOSAR pattern: always validate array indices before use.
   If the index is invalid, report via DET and return E_NOT_OK.
   Never rely on the caller to provide valid indices.
   ============================================================ */

/* GOOD: bounds-checked array read */
static Std_ReturnType SafeArray_Read(const uint16* arr,
                                      uint8 size,
                                      uint8 index,
                                      uint16* value)
{
    if (arr == NULL_PTR) {
        Det_ReportError(MODULE_ID_ARRAY, 0u, 0x01u, DET_E_PARAM_POINTER);
        return E_NOT_OK;
    }
    if (value == NULL_PTR) {
        Det_ReportError(MODULE_ID_ARRAY, 0u, 0x01u, DET_E_PARAM_POINTER);
        return E_NOT_OK;
    }
    /* MISRA Rule 14.4: index < size is essentially boolean */
    if (index >= size) {
        Det_ReportError(MODULE_ID_ARRAY, 0u, 0x01u, DET_E_BOUNDS);
        return E_NOT_OK;
    }
    *value = arr[index];   /* safe: index is validated */
    return E_OK;
}

static void Demo_BoundsChecking(void)
{
    uint16 read_val = 0u;

    /* Normal access - index 3, value 400 */
    demo_bounds_normal.out_of_bounds_caught = 0u;
    if (SafeArray_Read(demo_safe_array, SAFE_ARRAY_SIZE, 3u, &read_val) == E_OK) {
        demo_bounds_normal.safe_value = read_val;  /* 400 */
    }

    /* Edge access - last valid index (7), value 800 */
    demo_bounds_edge.out_of_bounds_caught = 0u;
    if (SafeArray_Read(demo_safe_array, SAFE_ARRAY_SIZE, 7u, &read_val) == E_OK) {
        demo_bounds_edge.safe_value = read_val;  /* 800 */
    }

    /* Out-of-bounds access - index 8 (one past end) */
    demo_bounds_overflow.out_of_bounds_caught = 0u;
    if (SafeArray_Read(demo_safe_array, SAFE_ARRAY_SIZE,
                        SAFE_ARRAY_SIZE, &read_val) != E_OK) {
        /* E_NOT_OK returned, DET triggered, read_val not modified */
        demo_bounds_overflow.out_of_bounds_caught = 1u;
        demo_bounds_overflow.safe_value = 0u;  /* no data read */
    }
}


/* ============================================================
   SECTION 8: Defensive API pattern — complete CAN send function
   ============================================================
   
   Combines ALL defensive techniques into one AUTOSAR-style API:
     1. NULL pointer check on all pointer parameters
     2. Range check on all value parameters
     3. State check (module initialised)
     4. Det_ReportError for every violation
     5. Early return E_NOT_OK on first violation
     6. Single successful path returning E_OK
     7. All paths return a value (MISRA Rule 15.5)
   ============================================================ */

static boolean g_can_initialised = FALSE;

static Std_ReturnType Can_SendFrame(const Can_PduType* pdu)
{
    /* MISRA Rule 15.5: every code path must return a value.
       We list the checks in order and return immediately on failure.
       The successful path at the bottom is reached only if all pass. */

    /* Check 1: module state */
    if (g_can_initialised == FALSE) {
        Det_ReportError(MODULE_ID_MISRA, 0u, 0x10u, DET_E_UNINIT);
        return E_NOT_OK;
    }

    /* Check 2: pointer not NULL */
    if (pdu == NULL_PTR) {
        Det_ReportError(MODULE_ID_MISRA, 0u, 0x10u, DET_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    /* Check 3: CAN ID in 11-bit standard range */
    if (pdu->id > CAN_MAX_STANDARD_ID) {
        Det_ReportError(MODULE_ID_MISRA, 0u, 0x10u, DET_E_PARAM_VALUE);
        return E_NOT_OK;
    }

    /* Check 4: DLC within CAN specification (0..8) */
    if (pdu->dlc > CAN_MAX_DLC) {
        Det_ReportError(MODULE_ID_MISRA, 0u, 0x10u, DET_E_PARAM_LENGTH);
        return E_NOT_OK;
    }

    /* All checks passed - perform the operation */
    /* (In real driver: write to CAN controller hardware registers) */
    (void)pdu;

    return E_OK;  /* MISRA 15.5: non-void function returns expression */
}

static void Demo_DefensiveApiPattern(void)
{
    uint8 det_before = g_det_record_count;
    Can_PduType bad_pdu = { 0x800u, 9u, {0u} };  /* invalid id and dlc */

    /* Test 1: NULL pointer */
    demo_can_send_null_ptr = Can_SendFrame(NULL_PTR);
    /* E_NOT_OK, DET: E_UNINIT (uninit check fires first) */

    /* Initialise module */
    g_can_initialised = TRUE;

    /* Test 2: NULL pointer again (uninit check passes now) */
    demo_can_send_null_ptr = Can_SendFrame(NULL_PTR);
    /* E_NOT_OK, DET: E_PARAM_POINTER */

    /* Test 3: DLC too large */
    bad_pdu.id  = 0x123u;
    bad_pdu.dlc = 9u;
    demo_can_send_bad_dlc = Can_SendFrame(&bad_pdu);
    /* E_NOT_OK, DET: E_PARAM_LENGTH */

    /* Test 4: ID out of 11-bit range */
    bad_pdu.id  = 0x800u;
    bad_pdu.dlc = 4u;
    demo_can_send_bad_id = Can_SendFrame(&bad_pdu);
    /* E_NOT_OK, DET: E_PARAM_VALUE */

    /* Test 5: all parameters valid */
    demo_can_send_good = Can_SendFrame(&demo_can_pdu);
    /* E_OK */

    demo_api_det_total = (uint8)(g_det_record_count - det_before);
}


/* ============================================================
   Demo runner
   ============================================================ */
void defensive_demo_run(void)
{
    Demo_NullPointerChecks();
    Demo_RangeValidation();
    Demo_OverflowPrevention();
    Demo_TypeConversions();
    Demo_SwitchCompleteness();
    Demo_BooleanExpressions();
    Demo_BoundsChecking();
    Demo_DefensiveApiPattern();
}
