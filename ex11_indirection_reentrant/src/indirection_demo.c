/**
 * @file indirection_demo.c
 * @brief Multi-level indirection, observer pattern, reentrant/non-reentrant
 *
 * SECTION 1: Multi-level indirection
 *   uint16***  - three levels of pointer chaining
 *   Can_Frame**- pointer to pointer to struct (handle pattern)
 *   FnPtr*     - pointer to a function pointer (switchable dispatch)
 *   const RouteEntry** - two-level routing table indirection
 *
 * SECTION 2: Observer pattern (callback array)
 *   An array of function pointers per channel. Any module can subscribe.
 *   The publisher iterates the array and calls every registered observer.
 *   Adding/removing observers does not change the publisher.
 *
 * SECTION 3: Reentrant vs Non-reentrant
 *   Non-reentrant: relies on module-static state. If called again before
 *   the first call completes (ISR, recursive, or concurrent), the state
 *   is corrupted - the 'busy' flag catches the collision.
 *   Reentrant:     all state lives in a caller-supplied context struct.
 *   Every call operates on independent data - safe to call from any context.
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
   SECTION 1 variables
   ============================================================ */
uint16  demo_value_a = 0x1111u;
uint16  demo_value_b = 0x2222u;

uint16*   demo_ptr1      = NULL_PTR;
uint16**  demo_ptr2      = NULL_PTR;
uint16*** demo_ptr3      = NULL_PTR;

uint16 demo_deref1 = 0u;
uint16 demo_deref2 = 0u;
uint16 demo_deref3 = 0u;

uint16 demo_written_via_ptr1 = 0u;
uint16 demo_written_via_ptr2 = 0u;
uint16 demo_written_via_ptr3 = 0u;

Can_FrameType  demo_frame_a = { 0x100u, 4u, {0x11,0x22,0x33,0x44,0,0,0,0} };
Can_FrameType  demo_frame_b = { 0x200u, 8u, {0xAA,0xBB,0xCC,0xDD,0,0,0,0} };
Can_FrameType* demo_frame_ptr     = NULL_PTR;
Can_FrameType** demo_frame_ptr_ptr = NULL_PTR;
Can_IdType     demo_id_via_ptrptr  = 0u;

ProcessFnType  demo_active_fn   = NULL_PTR;
ProcessFnType  demo_fn_array[2] = { NULL_PTR, NULL_PTR };
FnPtrPtr_Type  demo_fn_ptr_ptr  = NULL_PTR;
uint8          demo_fn_call_count = 0u;
uint8          demo_fn_switched   = 0u;

/* const routing table in Flash */
static Std_ReturnType Route_HandleEngine(Can_FrameType* f)
{ (void)f; return E_OK; }

static Std_ReturnType Route_HandleBrake(Can_FrameType* f)
{ (void)f; return E_OK; }

static Std_ReturnType Route_HandleDiag(Can_FrameType* f)
{ (void)f; return E_OK; }

const Can_RouteEntryType demo_route_table[ROUTE_TABLE_SIZE] = {
    { 0x100u, 8u, Route_HandleEngine },
    { 0x200u, 4u, Route_HandleBrake  },
    { 0x7DFu, 8u, Route_HandleDiag   },
};

RouteEntryPtr_Type    demo_route_ptr     = NULL_PTR;
RouteEntryPtrPtr_Type demo_route_ptr_ptr = NULL_PTR;
Can_IdType            demo_matched_id    = 0u;
uint8                 demo_route_match_count = 0u;


/* ============================================================
   SECTION 2 variables and callbacks
   ============================================================ */
ObserverChannelType demo_channels[NUM_CHANNELS];

uint8  demo_obs_voltage_1_count  = 0u;
uint8  demo_obs_voltage_2_count  = 0u;
uint8  demo_obs_temp_1_count     = 0u;
uint8  demo_obs_pressure_1_count = 0u;
uint16 demo_obs_last_voltage     = 0u;
uint16 demo_obs_last_temp        = 0u;
uint8  demo_notify_count_voltage = 0u;
uint8  demo_notify_count_temp    = 0u;

/* ---- Observer callback implementations ---- */
/* Each represents a different module that subscribed to a channel */

static void BatteryMgr_OnVoltage(EventCodeType event, uint16 value)
{
    (void)event;
    demo_obs_last_voltage = value;
    demo_obs_voltage_1_count++;
}

static void Logger_OnVoltage(EventCodeType event, uint16 value)
{
    (void)event;
    (void)value;
    demo_obs_voltage_2_count++;
}

static void FaultMgr_OnTemp(EventCodeType event, uint16 value)
{
    (void)event;
    demo_obs_last_temp = value;
    demo_obs_temp_1_count++;
}

static void Diag_OnPressure(EventCodeType event, uint16 value)
{
    (void)event;
    (void)value;
    demo_obs_pressure_1_count++;
}

/* ---- Observer channel API ---- */

static void ObsCh_Init(ObserverChannelType* ch, uint8 id)
{
    uint8 i;
    ch->channelId = id;
    ch->count     = 0u;
    ch->lastValue = 0u;
    for (i = 0u; i < MAX_OBSERVERS; i++) {
        ch->observers[i] = NULL_PTR;
    }
}

static Std_ReturnType ObsCh_Subscribe(ObserverChannelType* ch,
                                       ObserverFnType fn)
{
    if ((ch == NULL_PTR) || (fn == NULL_PTR)) {
        return E_NOT_OK;
    }
    if (ch->count >= MAX_OBSERVERS) {
        return E_NOT_OK;     /* channel is full */
    }
    /* Store function pointer in next free slot of the array */
    ch->observers[ch->count] = fn;
    ch->count++;
    return E_OK;
}

static Std_ReturnType ObsCh_Unsubscribe(ObserverChannelType* ch,
                                         ObserverFnType fn)
{
    uint8 i, j;
    if ((ch == NULL_PTR) || (fn == NULL_PTR)) {
        return E_NOT_OK;
    }
    for (i = 0u; i < ch->count; i++) {
        if (ch->observers[i] == fn) {
            /* Compact the array - shift remaining entries left */
            for (j = i; j < (ch->count - 1u); j++) {
                ch->observers[j] = ch->observers[j + 1u];
            }
            ch->observers[ch->count - 1u] = NULL_PTR;
            ch->count--;
            return E_OK;
        }
    }
    return E_NOT_OK;   /* not found */
}

static void ObsCh_Notify(ObserverChannelType* ch,
                          EventCodeType event, uint16 value)
{
    uint8 i;
    if (ch == NULL_PTR) { return; }
    ch->lastValue = value;
    /* Iterate the callback array and call every registered observer */
    for (i = 0u; i < ch->count; i++) {
        if (ch->observers[i] != NULL_PTR) {
            ch->observers[i](event, value);  /* call observer */
        }
    }
}


/* ============================================================
   SECTION 3 variables and functions
   ============================================================ */
volatile uint8 g_isr_triggered = 0u;

SharedAccumType demo_shared_accum = { 0u, 0u, 0u, 0u };

uint32 demo_nonreentrant_result_1 = 0u;
uint32 demo_nonreentrant_result_2 = 0u;
uint8  demo_nonreentrant_collision_detected = 0u;

RentrantCtxType demo_reentrant_ctx_1 = { 0u, 0u, 0xFFFFu, 0u };
RentrantCtxType demo_reentrant_ctx_2 = { 0u, 0u, 0xFFFFu, 0u };
uint8 demo_reentrant_no_collision = 1u;

/*
 * NON-REENTRANT function
 * ======================
 * Uses module-level static state (demo_shared_accum).
 * If called from main AND from an ISR before the first call
 * completes, both calls corrupt the same 'busy' flag, sum, and count.
 *
 * AUTOSAR annotation: non-reentrant functions must not be called
 * from multiple contexts without a critical section guard.
 *
 * The 'busy' flag here simulates what happens when an ISR fires
 * mid-execution and re-enters this function.
 */
static uint32 Accum_AddSample_NonReentrant(uint16 sample)
{
    uint32 result;

    /* Check re-entry: if busy is already set, a previous call
       hasn't finished. This is the collision. */
    if (demo_shared_accum.busy != 0u) {
        demo_nonreentrant_collision_detected = 1u;
        return 0u;   /* return garbage - state is corrupt */
    }

    demo_shared_accum.busy = 1u;  /* mark in-progress */

    /* --- Simulate ISR firing HERE in the demo ---
       In a real system the ISR would fire between any two instructions.
       We simulate it by calling the function a second time inside.
       In the real scenario the ISR would call this same function.      */
    if (g_isr_triggered == 0u) {
        g_isr_triggered = 1u;
        /* Simulated ISR re-enters - this sets collision flag */
        demo_nonreentrant_result_2 = Accum_AddSample_NonReentrant(sample);
    }

    demo_shared_accum.sumAccumulator += sample;
    demo_shared_accum.totalSamples++;
    demo_shared_accum.lastValue = sample;

    result = demo_shared_accum.sumAccumulator;
    demo_shared_accum.busy = 0u;
    return result;
}

/*
 * REENTRANT function
 * ==================
 * ALL state lives in the caller-supplied 'ctx' parameter.
 * Two simultaneous callers each pass their OWN context struct.
 * Their data never intersects - no collision possible.
 *
 * AUTOSAR annotation: reentrant functions may be called from
 * multiple contexts simultaneously without synchronisation.
 *
 * Identified by AUTOSAR as:
 *   Can be invoked concurrently from different tasks/ISRs
 *   because it has no dependency on shared or global state.
 */
static uint32 Accum_AddSample_Reentrant(RentrantCtxType* ctx,
                                         uint16 sample)
{
    if (ctx == NULL_PTR) { return 0u; }

    /* All state is local to the passed context - no shared memory */
    ctx->localSum += sample;
    ctx->localCount++;

    if (sample < ctx->localMin) { ctx->localMin = sample; }
    if (sample > ctx->localMax) { ctx->localMax = sample; }

    return ctx->localSum;
}


/* ============================================================
   Demo runner
   ============================================================ */
void indirection_demo_run(void)
{
    uint8 i;
    Can_FrameType test_frame = { 0x100u, 8u, {0,0,0,0,0,0,0,0} };

    /* =======================================================
       SECTION 1: Multi-level indirection
       ======================================================= */

    /* --- Level 1: single pointer --- */
    demo_ptr1  = &demo_value_a;    /* ptr1 -> value_a */
    demo_deref1 = *demo_ptr1;      /* reads value_a via 1 dereference */

    /* Write through the pointer */
    *demo_ptr1 = 0xAAAAu;
    demo_written_via_ptr1 = demo_value_a;  /* confirm value changed */

    /* --- Level 2: pointer to pointer --- */
    demo_ptr2  = &demo_ptr1;       /* ptr2 -> ptr1 -> value_a */
    demo_deref2 = **demo_ptr2;     /* reads value_a via 2 dereferences */

    /* Write through two levels */
    **demo_ptr2 = 0xBBBBu;
    demo_written_via_ptr2 = demo_value_a;  /* confirm change */

    /* --- Level 3: pointer to pointer to pointer --- */
    demo_ptr3  = &demo_ptr2;       /* ptr3 -> ptr2 -> ptr1 -> value_a */
    demo_deref3 = ***demo_ptr3;    /* reads value_a via 3 dereferences */

    /* Write through three levels */
    ***demo_ptr3 = 0xCCCCu;
    demo_written_via_ptr3 = demo_value_a;  /* confirm change */

    /* --- Pointer to pointer to struct: handle pattern --- */
    demo_frame_ptr     = &demo_frame_a;   /* ptr -> frame_a  */
    demo_frame_ptr_ptr = &demo_frame_ptr; /* ptrptr -> ptr -> frame_a */

    /* Access via double dereference */
    demo_id_via_ptrptr = (*demo_frame_ptr_ptr)->Id;  /* == frame_a.Id */

    /* Redirect the handle to frame_b without touching the pointer-to-pointer */
    demo_frame_ptr = &demo_frame_b;
    /* Now (*demo_frame_ptr_ptr)->Id == frame_b.Id through same ptr-ptr */

    /* --- Function pointer + pointer to function pointer --- */
    demo_fn_array[0] = Route_HandleEngine;
    demo_fn_array[1] = Route_HandleDiag;

    /* Point to first slot */
    demo_fn_ptr_ptr = &demo_fn_array[0];

    /* Call via the pointer-to-function-pointer */
    if (*demo_fn_ptr_ptr != NULL_PTR) {
        (*demo_fn_ptr_ptr)(&test_frame);
        demo_fn_call_count++;
    }

    /* Advance the pointer-to-function-pointer to the second slot */
    demo_fn_ptr_ptr++;            /* moves by sizeof(ProcessFnType) */
    demo_fn_switched = 1u;

    if (*demo_fn_ptr_ptr != NULL_PTR) {
        (*demo_fn_ptr_ptr)(&test_frame);
        demo_fn_call_count++;
    }

    /* --- Two-level routing table indirection --- */
    demo_route_ptr     = &demo_route_table[0];  /* ptr to first entry */
    demo_route_ptr_ptr = &demo_route_ptr;        /* ptr to that ptr    */

    /* Dispatch loop - two levels of indirection for the table lookup */
    demo_route_match_count = 0u;
    for (i = 0u; i < ROUTE_TABLE_SIZE; i++) {
        /* Advance the first pointer - the second level pointer follows */
        demo_route_ptr = &demo_route_table[i];

        if ((*demo_route_ptr_ptr)->AcceptId == 0x100u ||
            (*demo_route_ptr_ptr)->AcceptId == 0x7DFu) {
            demo_matched_id = (*demo_route_ptr_ptr)->AcceptId;
            (void)(*demo_route_ptr_ptr)->Handler(&test_frame);
            demo_route_match_count++;
        }
    }

    /* =======================================================
       SECTION 2: Observer pattern (callback arrays)
       ======================================================= */

    /* Initialise all channels */
    for (i = 0u; i < NUM_CHANNELS; i++) {
        ObsCh_Init(&demo_channels[i], i);
    }

    /* Subscribe observers to channels
       Multiple observers can subscribe to the same channel.
       Publisher doesn't know or care which modules subscribed. */
    (void)ObsCh_Subscribe(&demo_channels[CH_VOLTAGE],  BatteryMgr_OnVoltage);
    (void)ObsCh_Subscribe(&demo_channels[CH_VOLTAGE],  Logger_OnVoltage);
    (void)ObsCh_Subscribe(&demo_channels[CH_TEMP],     FaultMgr_OnTemp);
    (void)ObsCh_Subscribe(&demo_channels[CH_PRESSURE], Diag_OnPressure);

    /* Publish events - every subscriber on the channel gets called */
    ObsCh_Notify(&demo_channels[CH_VOLTAGE], 0x01u, 3300u);  /* 3.3 V */
    ObsCh_Notify(&demo_channels[CH_VOLTAGE], 0x01u, 3350u);
    demo_notify_count_voltage = 2u;

    ObsCh_Notify(&demo_channels[CH_TEMP],    0x02u, 850u);   /* 85.0 C */
    demo_notify_count_temp = 1u;

    /* Unsubscribe one observer and verify it stops receiving */
    (void)ObsCh_Unsubscribe(&demo_channels[CH_VOLTAGE], Logger_OnVoltage);
    ObsCh_Notify(&demo_channels[CH_VOLTAGE], 0x01u, 3400u);  /* 3rd notify */

    /* After unsubscribe:
       voltage_1_count = 3  (BatteryMgr received all 3)
       voltage_2_count = 2  (Logger unsubscribed before 3rd notify) */

    /* =======================================================
       SECTION 3: Reentrant vs Non-reentrant
       ======================================================= */

    /* Non-reentrant: first call - will trigger simulated ISR re-entry */
    g_isr_triggered = 0u;
    demo_shared_accum.busy          = 0u;
    demo_shared_accum.sumAccumulator = 0u;
    demo_shared_accum.totalSamples   = 0u;

    demo_nonreentrant_result_1 =
        Accum_AddSample_NonReentrant(1000u);
    /* demo_nonreentrant_collision_detected will be 1 */
    /* demo_nonreentrant_result_2 will be 0 (collision return) */

    /* Reentrant: two independent contexts, no collision */
    demo_reentrant_ctx_1.localSum   = 0u;
    demo_reentrant_ctx_1.localCount = 0u;
    demo_reentrant_ctx_1.localMin   = 0xFFFFu;
    demo_reentrant_ctx_1.localMax   = 0u;

    demo_reentrant_ctx_2.localSum   = 0u;
    demo_reentrant_ctx_2.localCount = 0u;
    demo_reentrant_ctx_2.localMin   = 0xFFFFu;
    demo_reentrant_ctx_2.localMax   = 0u;

    /* Both callers run concurrently (simulated sequentially here) */
    (void)Accum_AddSample_Reentrant(&demo_reentrant_ctx_1, 500u);
    (void)Accum_AddSample_Reentrant(&demo_reentrant_ctx_2, 800u);
    (void)Accum_AddSample_Reentrant(&demo_reentrant_ctx_1, 700u);
    (void)Accum_AddSample_Reentrant(&demo_reentrant_ctx_2, 200u);

    /* ctx_1: sum=1200, count=2, min=500, max=700
       ctx_2: sum=1000, count=2, min=200, max=800
       Neither context was corrupted by the other. */
    demo_reentrant_no_collision = 1u;
}
