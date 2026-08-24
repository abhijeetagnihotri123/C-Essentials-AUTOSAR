/**
 * @file critical_section_demo.c
 * @brief Critical section implementation in AUTOSAR context
 *
 * ARM Cortex-M3 target: TI Stellaris LM3S6965EVB (QEMU)
 *
 * SECTIONS:
 *   1. PRIMASK register - the ARM mechanism behind critical sections
 *   2. Race condition WITHOUT a critical section (shows the problem)
 *   3. Protected access WITH SchM_Enter/Exit (shows the solution)
 *   4. CAN TX ring buffer protected by SchM_Enter_Can_TX_BUFFER_AREA
 *   5. ADC result buffer protected by SchM_Enter_Adc_RESULT_AREA
 *   6. Nested critical sections (correct save/restore approach)
 *   7. Wrong approach: plain cpsid/cpsie without save/restore
 *
 * KEY INSIGHT:
 *   On ARM Cortex-M3, disabling interrupts is done via PRIMASK.
 *   The correct pattern is ALWAYS:
 *     saved = read PRIMASK; cpsid i; ...work...; write PRIMASK = saved
 *   NOT:
 *     cpsid i; ...work...; cpsie i   (breaks nesting!)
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
   PRIMASK save storage (defined here, declared extern in SchM.h)
   ============================================================ */
uint32 can_tx_saved_primask = 0u;
uint32 can_rx_saved_primask = 0u;
uint32 adc_saved_primask    = 0u;
uint32 demo_saved_primask   = 0u;

/* ============================================================
   Section 1 variables
   ============================================================ */
uint32 demo_primask_before_disable    = 0u;
uint32 demo_primask_after_disable     = 0u;
uint32 demo_primask_after_restore     = 0u;
uint32 demo_primask_nested_outer_save = 0u;
uint32 demo_primask_nested_inner_save = 0u;
uint32 demo_primask_after_inner_exit  = 0u;
uint32 demo_primask_after_outer_exit  = 0u;

/* ============================================================
   Section 2 variables
   ============================================================ */
SharedCounterType demo_unprotected_counter  = { 0u, 0u, 0u };
uint32            demo_race_increment_count = 0u;
uint8             demo_race_corruption_flag = 0u;

/* ============================================================
   Section 3 variables
   ============================================================ */
SharedCounterType demo_protected_counter        = { 0u, 0u, 0u };
uint32            demo_protected_increment_count = 0u;
uint8             demo_protected_no_corruption   = 0u;

/* ============================================================
   Section 4 variables
   ============================================================ */
Can_TxRingBufType demo_can_tx_buf       = { {{0u,0u,{0}}}, 0u, 0u, 0u, 0u };
uint8             demo_can_enqueue_count = 0u;
uint8             demo_can_dequeue_count = 0u;
uint8             demo_can_no_overflow   = 0u;

/* ============================================================
   Section 5 variables
   ============================================================ */
Adc_ResultBufType demo_adc_buf          = { {0u}, 0u, 0u };
uint16            demo_adc_last_safe_read = 0u;
uint8             demo_adc_no_torn_read   = 0u;

/* ============================================================
   Section 6 variables
   ============================================================ */
uint8  demo_nested_depth_reached       = 0u;
uint32 demo_nested_primask_log[4]      = { 0u, 0u, 0u, 0u };
uint8  demo_nested_correctly_restored  = 0u;

/* ============================================================
   Section 7 variables
   ============================================================ */
uint32 demo_wrong_primask_after_inner_cpsie = 0u;
uint8  demo_wrong_nesting_broken            = 0u;


/* ============================================================
   Helper: simulate an ISR mid-operation by calling a function
   that modifies shared state. In a real system this would be
   triggered by hardware. We simulate the interleaving to show
   the race without needing actual interrupt hardware in QEMU.
   ============================================================ */
static void Simulated_ISR_IncrementCounter(SharedCounterType* ctr)
{
    /* ISR reads, modifies, and writes back - same as the task.
       Without a critical section both can read the same stale value. */
    uint32 temp = ctr->value;     /* read  */
    temp = temp + 1u;             /* modify */
    ctr->value = temp;            /* write  */
}

static void Simulated_ISR_WriteAdcResult(Adc_ResultBufType* buf,
                                          uint8 ch, uint16 val)
{
    buf->results[ch & (ADC_RESULT_SIZE - 1u)] = val;
    buf->ready = 1u;
}


/* ============================================================
   SECTION 1: PRIMASK register inspection
   ============================================================
   
   PRIMASK is a 1-bit Cortex-M3 register:
     0 = all maskable interrupts enabled  (normal)
     1 = all maskable interrupts disabled (critical section)
   
   We read it with MRS, write it with MSR.
   CPSID i  is a shorthand for MSR primask, #1
   CPSIE i  is a shorthand for MSR primask, #0
   ============================================================ */
static void Demo_PrimaskInspection(void)
{
    uint32 saved;

    /* Read PRIMASK before we touch it - should be 0 (interrupts enabled) */
    demo_primask_before_disable = SchM_ReadPrimask();

    /* Disable interrupts and read PRIMASK again - should now be 1 */
    saved = SchM_EnterCritical();
    demo_primask_after_disable = SchM_ReadPrimask();

    /* Restore and read again - should be back to 0 */
    SchM_ExitCritical(saved);
    demo_primask_after_restore = SchM_ReadPrimask();
}


/* ============================================================
   SECTION 2: Race condition WITHOUT a critical section
   ============================================================
   
   Demonstrates a read-modify-write race.
   
   Task reads value = 10.
   ISR fires,  increments value to 11.
   Task writes its stale 10+1 = 11  ->  one increment lost.
   
   We simulate this interleaving manually. In real hardware
   this would happen unpredictably with actual interrupts.
   ============================================================ */
static void Demo_RaceCondition(void)
{
    uint32 i;
    uint32 temp;

    demo_unprotected_counter.value    = 0u;
    demo_unprotected_counter.expected = 20u;  /* 10 task + 10 ISR increments */

    for (i = 0u; i < 10u; i++) {
        /* Task side: read-modify-write WITHOUT disabling interrupts */
        temp = demo_unprotected_counter.value;   /* READ  */

        /* *** ISR fires HERE on EVERY iteration, between read and write ***
         * ISR reads the same value the task just read, increments it,
         * and writes back. Then the task writes its stale (temp+1),
         * overwriting the ISR's result. Each ISR increment is lost.    */
        Simulated_ISR_IncrementCounter(&demo_unprotected_counter);

        temp = temp + 1u;                        /* MODIFY (stale temp) */
        demo_unprotected_counter.value = temp;   /* WRITE  (overwrites ISR) */
    }

    demo_race_increment_count = 20u;  /* intended total: 10 task + 10 ISR */

    /* Detect corruption: expected 20, got ~10 (all ISR increments lost) */
    if (demo_unprotected_counter.value != demo_unprotected_counter.expected) {
        demo_unprotected_counter.corruption_detected = 1u;
        demo_race_corruption_flag = 1u;
    }
}


/* ============================================================
   SECTION 3: Protected access WITH SchM critical section
   ============================================================
   
   Identical operation to Section 2 but wrapped in
   SchM_Enter_Demo_SHARED_RESOURCE / SchM_Exit_Demo_SHARED_RESOURCE.
   
   The interrupt is disabled between read and write, so the ISR
   cannot interleave. No increment is lost.
   ============================================================ */
static void Demo_ProtectedAccess(void)
{
    uint32 i;
    uint32 temp;

    demo_protected_counter.value    = 0u;
    demo_protected_counter.expected = 20u;  /* 10 task + 10 ISR increments */

    for (i = 0u; i < 10u; i++) {
        /* Enter critical section: interrupts disabled, ISR cannot preempt */
        SchM_Enter_Demo_SHARED_RESOURCE();

        temp = demo_protected_counter.value;   /* READ  */
        temp = temp + 1u;                      /* MODIFY */
        demo_protected_counter.value = temp;   /* WRITE  */

        /* Exit critical section: interrupts re-enabled */
        SchM_Exit_Demo_SHARED_RESOURCE();

        /* ISR fires HERE - safely in the gap between complete operations.
         * Reads the already-updated value, increments it correctly.
         * No stale read, no lost update.                               */
        Simulated_ISR_IncrementCounter(&demo_protected_counter);
    }

    demo_protected_increment_count = 20u;

    /* No corruption: value == 20 (10 task + 10 ISR, none lost) */
    if (demo_protected_counter.value == demo_protected_counter.expected) {
        demo_protected_counter.corruption_detected = 0u;
        demo_protected_no_corruption = 1u;
    }
}


/* ============================================================
   SECTION 4: CAN TX ring buffer with SchM protection
   ============================================================
   
   A ring buffer shared between:
     - Task side: enqueues frames (producer)
     - ISR side:  dequeues frames for HW transmission (consumer)
   
   'head' and 'count' are modified by the task.
   'tail' and 'count' are modified by the ISR.
   'count' is shared - MUST be protected.
   ============================================================ */

static Std_ReturnType Can_TxBuf_Enqueue(Can_TxRingBufType* buf,
                                         uint16 id, uint8 dlc,
                                         const uint8* data)
{
    uint8 i;
    Std_ReturnType ret;

    /* Protect: task modifies head and count */
    SchM_Enter_Can_TX_BUFFER_AREA();

    if (buf->count >= CAN_TX_BUF_SIZE) {
        buf->overflow = 1u;
        ret = E_NOT_OK;
    } else {
        buf->frames[buf->head].id  = id;
        buf->frames[buf->head].dlc = dlc;
        for (i = 0u; i < 8u && i < dlc; i++) {
            buf->frames[buf->head].data[i] = data[i];
        }
        buf->head = (uint8)((buf->head + 1u) & (CAN_TX_BUF_SIZE - 1u));
        buf->count++;
        ret = E_OK;
    }

    SchM_Exit_Can_TX_BUFFER_AREA();
    return ret;
}

static Std_ReturnType Can_TxBuf_Dequeue(Can_TxRingBufType* buf,
                                          Can_TxFrameType* out)
{
    Std_ReturnType ret;

    /* Protect: ISR modifies tail and count */
    SchM_Enter_Can_TX_BUFFER_AREA();

    if (buf->count == 0u) {
        ret = E_NOT_OK;
    } else {
        *out = buf->frames[buf->tail];
        buf->tail = (uint8)((buf->tail + 1u) & (CAN_TX_BUF_SIZE - 1u));
        buf->count--;
        ret = E_OK;
    }

    SchM_Exit_Can_TX_BUFFER_AREA();
    return ret;
}

static void Demo_CanTxBuffer(void)
{
    uint8 tx_data[8] = {0x11u, 0x22u, 0x33u, 0x44u,
                        0x55u, 0x66u, 0x77u, 0x88u};
    Can_TxFrameType dequeued;
    uint8 i;

    /* Task enqueues 5 frames */
    for (i = 0u; i < 5u; i++) {
        tx_data[0] = (uint8)(i + 1u);
        if (Can_TxBuf_Enqueue(&demo_can_tx_buf,
                               (uint16)(0x100u + i), 8u,
                               tx_data) == E_OK) {
            demo_can_enqueue_count++;
        }
    }

    /* ISR dequeues 3 frames */
    for (i = 0u; i < 3u; i++) {
        if (Can_TxBuf_Dequeue(&demo_can_tx_buf, &dequeued) == E_OK) {
            demo_can_dequeue_count++;
        }
    }

    demo_can_no_overflow = (demo_can_tx_buf.overflow == 0u) ? 1u : 0u;
}


/* ============================================================
   SECTION 5: ADC result buffer with SchM protection
   ============================================================
   
   ISR writes a 16-bit result. Task reads it.
   Without protection a task could read the high byte of a new
   result and the low byte of the previous result (torn read).
   
   On Cortex-M3 a 16-bit access is atomic only if aligned.
   For multi-field structs the update of 'results' + 'ready'
   spans multiple instructions and MUST be protected.
   ============================================================ */

static void Demo_AdcResult(void)
{
    uint16 safe_value;

    /* Simulate ISR writing a new ADC result */
    SchM_Enter_Adc_RESULT_AREA();
    Simulated_ISR_WriteAdcResult(&demo_adc_buf, 0u, 0x0ABCu);
    SchM_Exit_Adc_RESULT_AREA();

    /* Task reads the result safely */
    SchM_Enter_Adc_RESULT_AREA();

    if (demo_adc_buf.ready != 0u) {
        safe_value         = demo_adc_buf.results[0];
        demo_adc_buf.ready = 0u;  /* consume the result */
        SchM_Exit_Adc_RESULT_AREA();

        demo_adc_last_safe_read = safe_value;
        demo_adc_no_torn_read   = 1u;
    } else {
        SchM_Exit_Adc_RESULT_AREA();
    }
}


/* ============================================================
   SECTION 6: Nested critical sections (correct approach)
   ============================================================
   
   Scenario: outer function enters a critical section.
             inside it calls an inner function that ALSO enters
             a critical section.
   
   With save/restore (correct):
     outer:  saved_outer = PRIMASK (= 0); cpsid i   -> PRIMASK = 1
     inner:  saved_inner = PRIMASK (= 1); cpsid i   -> PRIMASK = 1
     inner:  PRIMASK = saved_inner (= 1)             -> PRIMASK = 1 (still disabled!)
     outer:  PRIMASK = saved_outer (= 0)             -> PRIMASK = 0 (re-enabled)
   
   WITHOUT save/restore (wrong - Section 7):
     outer:  cpsid i               -> PRIMASK = 1
     inner:  cpsid i               -> PRIMASK = 1
     inner:  cpsie i               -> PRIMASK = 0  !! ENABLED TOO EARLY !!
     outer:  cpsie i               -> PRIMASK = 0
   ============================================================ */

static void Inner_CriticalOperation(void)
{
    uint32 inner_saved;

    /* Inner section: save current PRIMASK (may already be 1 from outer) */
    inner_saved = SchM_EnterCritical();
    demo_nested_primask_log[2] = inner_saved;           /* log inner save */
    demo_nested_primask_log[3] = SchM_ReadPrimask();    /* confirm disabled */

    demo_nested_depth_reached = 2u;

    /* Restore inner - this writes back 1 (outer's disabled state) */
    SchM_ExitCritical(inner_saved);
    demo_primask_after_inner_exit = SchM_ReadPrimask();
    /* PRIMASK is still 1 (disabled) because inner saved 1 */
}

static void Demo_NestedCriticalSections(void)
{
    uint32 outer_saved;

    /* Outer section: save PRIMASK (should be 0 = enabled) */
    outer_saved = SchM_EnterCritical();
    demo_nested_primask_log[0] = outer_saved;           /* log outer save  */
    demo_nested_primask_log[1] = SchM_ReadPrimask();    /* confirm disabled */
    demo_nested_depth_reached  = 1u;

    /* Call inner function that also uses a critical section */
    Inner_CriticalOperation();

    /* After inner exits, PRIMASK should still be 1 (we are still in outer) */

    /* Outer exit: restore to 0 (interrupts re-enabled) */
    SchM_ExitCritical(outer_saved);
    demo_primask_after_outer_exit = SchM_ReadPrimask();
    /* PRIMASK is now 0 (enabled) - outer restore took effect */

    if ((demo_primask_after_inner_exit == 1u) &&
        (demo_primask_after_outer_exit == 0u)) {
        demo_nested_correctly_restored = 1u;
    }

    demo_primask_nested_outer_save = outer_saved;
}


/* ============================================================
   SECTION 7: Wrong approach - plain cpsid/cpsie (no save)
   ============================================================
   
   This section shows what goes WRONG when you don't save/restore.
   The inner cpsie re-enables interrupts while the outer section
   still thinks they are disabled. This creates a window where
   an ISR can corrupt shared data inside the outer section.
   ============================================================ */
static void Wrong_InnerCritical(void)
{
    /* WRONG: disable without saving */
    __asm volatile("cpsid i" : : : "memory");

    /* ... inner work ... */

    /* WRONG: always enables, even if outer had already disabled */
    __asm volatile("cpsie i" : : : "memory");

    /* After this cpsie, PRIMASK is 0 regardless of outer state */
    demo_wrong_primask_after_inner_cpsie = SchM_ReadPrimask();
}

static void Demo_WrongNesting(void)
{
    /* Outer: disable interrupts */
    __asm volatile("cpsid i" : : : "memory");

    /* PRIMASK is 1 here - correct */

    /* Call inner which does cpsid + cpsie wrongly */
    Wrong_InnerCritical();

    /* PRIMASK is now 0! The inner cpsie already enabled interrupts.
       But we are still inside the "outer critical section"!
       An ISR can now fire and corrupt our shared data.           */

    if (demo_wrong_primask_after_inner_cpsie == 0u) {
        /* Interrupts got enabled inside the outer critical section */
        demo_wrong_nesting_broken = 1u;
    }

    /* Outer: try to restore - but interrupts are already enabled */
    __asm volatile("cpsie i" : : : "memory");
}


/* ============================================================
   Demo runner
   ============================================================ */
void critical_section_demo_run(void)
{
    Demo_PrimaskInspection();
    Demo_RaceCondition();
    Demo_ProtectedAccess();
    Demo_CanTxBuffer();
    Demo_AdcResult();
    Demo_NestedCriticalSections();
    Demo_WrongNesting();
}
