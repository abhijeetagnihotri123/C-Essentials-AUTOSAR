/**
 * @file fp_demo.c
 * @brief Function pointer patterns in AUTOSAR context
 *
 * Demonstrates:
 *   1. Callback registration and invocation
 *   2. State machine lookup table (array of function pointers)
 *   3. Strategy pattern (runtime algorithm selection)
 *   4. Dispatch table (CAN message ID -> handler mapping)
 */

#include "../fp_types.h"
#include "../Std_Types.h"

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
   SECTION 1: Callback registration pattern
   ============================================================
   The module holds a registry of function pointers. The
   application registers its functions once during init.
   The module calls them at the right time without knowing
   anything about the application code.
   ============================================================ */

CallbackRegistryType demo_registry;
Can_FrameType        demo_rx_frame;
uint16               demo_tx_confirmed_id;
ErrorCodeType        demo_error_notified;
uint8                demo_adc_ch_notified;
Adc_RawValueType     demo_adc_val_notified;
uint8                demo_rx_callback_count;
uint8                demo_tx_callback_count;

/* ---- Application-side callback implementations ---- */

/**
 * @brief Application's CAN Rx handler - registered with the CAN driver
 * The driver calls this whenever a frame arrives.
 */
static void App_CanRxIndication(const Can_FrameType* frame)
{
    demo_rx_frame = *frame;        /* copy the frame for inspection */
    demo_rx_callback_count++;
}

/**
 * @brief Application's Tx confirmation handler
 */
static void App_CanTxConfirm(uint16 txId)
{
    demo_tx_confirmed_id = txId;
    demo_tx_callback_count++;
}

/**
 * @brief Application's error notification handler
 */
static void App_CanErrorNotify(ErrorCodeType errorCode)
{
    demo_error_notified = errorCode;
}

/**
 * @brief Application's ADC completion handler
 */
static void App_AdcConvComplete(uint8 channel, Adc_RawValueType value)
{
    demo_adc_ch_notified  = channel;
    demo_adc_val_notified = value;
}

/* ---- Module-side: registration API ---- */

static Std_ReturnType Can_RegisterCallbacks(
    Can_RxIndicationFnType  rxFn,
    Can_TxConfirmFnType     txFn,
    Can_ErrorNotifyFnType   errFn)
{
    if ((rxFn == NULL_PTR) || (txFn == NULL_PTR) || (errFn == NULL_PTR)) {
        return E_NOT_OK;
    }
    demo_registry.RxCallback      = rxFn;
    demo_registry.TxCallback      = txFn;
    demo_registry.ErrorCallback   = errFn;
    demo_registry.RxRegistered    = TRUE;
    demo_registry.TxRegistered    = TRUE;
    demo_registry.ErrorRegistered = TRUE;
    return E_OK;
}

static void Adc_RegisterCallback(Adc_ConvCompleteFnType fn)
{
    demo_registry.AdcCallback   = fn;
    demo_registry.AdcRegistered = TRUE;
}

/* ---- Module-side: simulate events that trigger callbacks ---- */

static void Can_SimulateRxFrame(uint16 id, uint8 dlc,
                                 uint8 b0, uint8 b1, uint8 b2, uint8 b3)
{
    Can_FrameType frame = { id, dlc,
        { b0, b1, b2, b3, 0u, 0u, 0u, 0u } };

    /* Module calls the registered callback - no knowledge of App code */
    if ((demo_registry.RxRegistered == TRUE) &&
        (demo_registry.RxCallback   != NULL_PTR)) {
        demo_registry.RxCallback(&frame);
    }
}

static void Can_SimulateTxDone(uint16 id)
{
    if ((demo_registry.TxRegistered == TRUE) &&
        (demo_registry.TxCallback   != NULL_PTR)) {
        demo_registry.TxCallback(id);
    }
}

static void Can_SimulateError(ErrorCodeType code)
{
    if ((demo_registry.ErrorRegistered == TRUE) &&
        (demo_registry.ErrorCallback   != NULL_PTR)) {
        demo_registry.ErrorCallback(code);
    }
}

static void Adc_SimulateConvComplete(uint8 ch, Adc_RawValueType val)
{
    if ((demo_registry.AdcRegistered == TRUE) &&
        (demo_registry.AdcCallback   != NULL_PTR)) {
        demo_registry.AdcCallback(ch, val);
    }
}


/* ============================================================
   SECTION 2: State machine lookup table
   ============================================================
   Instead of a giant switch(state) { case X: ... } block, store
   one function pointer per state in an array. Dispatch by indexing:
       next_state = state_table[current_state](event);
   Adding a new state = adding one row, no existing code changes.
   ============================================================ */

StateHandlerFnType demo_state_table[STATE_NUM_STATES];
StateIdType        demo_current_state;
StateIdType        demo_state_after_init;
StateIdType        demo_state_after_rx;
StateIdType        demo_state_after_error;
StateIdType        demo_state_after_reset;

/* ---- One handler function per state ---- */

static StateIdType State_Uninit_Handler(EventIdType event)
{
    if (event == EVENT_INIT) {
        return STATE_IDLE;       /* Init received -> go idle */
    }
    return STATE_UNINIT;         /* Stay uninit for anything else */
}

static StateIdType State_Idle_Handler(EventIdType event)
{
    switch (event) {
        case EVENT_RX_READY:  return STATE_RECEIVING;
        case EVENT_TX_REQ:    return STATE_TRANSMIT;
        case EVENT_BUS_ERROR: return STATE_ERROR;
        default:              return STATE_IDLE;
    }
}

static StateIdType State_Receiving_Handler(EventIdType event)
{
    switch (event) {
        case EVENT_BUS_ERROR: return STATE_ERROR;
        case EVENT_RESET:     return STATE_IDLE;
        default:              return STATE_IDLE;  /* Frame processed */
    }
}

static StateIdType State_Transmit_Handler(EventIdType event)
{
    switch (event) {
        case EVENT_BUS_ERROR: return STATE_ERROR;
        case EVENT_RESET:     return STATE_IDLE;
        default:              return STATE_IDLE;  /* TX done */
    }
}

static StateIdType State_Error_Handler(EventIdType event)
{
    if (event == EVENT_RESET) {
        return STATE_IDLE;    /* Only a reset recovers from error */
    }
    return STATE_ERROR;       /* Stay in error */
}

/* ---- Dispatch helper ---- */

static StateIdType StateMachine_Dispatch(StateIdType    currentState,
                                         EventIdType    event)
{
    if ((currentState >= STATE_NUM_STATES) ||
        (demo_state_table[currentState] == NULL_PTR)) {
        return STATE_ERROR;
    }
    /* Single-line dispatch - no switch, no if/else chain */
    return demo_state_table[currentState](event);
}


/* ============================================================
   SECTION 3: Strategy pattern
   ============================================================
   A context (here: the signal filter) holds a function pointer
   to the currently selected algorithm. Calling the strategy
   executes whichever algorithm was selected at runtime.
   Adding a new algorithm = writing a new function + registering
   it in the strategy table, no caller code changes.
   ============================================================ */

FilterStrategyFnType demo_active_strategy;
FilterStrategyIdType demo_strategy_id;
uint16               demo_passthrough_result;
uint16               demo_moving_avg_result;
uint16               demo_iir_result;
uint16               demo_clamp_result;

/* ---- Strategy implementations ---- */

/**
 * @brief Pass-through: output = input unchanged
 */
static uint16 Filter_Passthrough(uint16 input, uint32* state)
{
    (void)state;
    return input;
}

/**
 * @brief Simple 4-sample moving average
 * state[0..3]: ring buffer  state[4]: index
 */
static uint16 Filter_MovingAverage(uint16 input, uint32* state)
{
    uint32 sum;
    uint8  idx = (uint8)(state[4] & 0x03u);  /* ring index 0-3 */

    state[idx] = input;
    state[4]   = (uint8)((idx + 1u) & 0x03u);

    sum = state[0] + state[1] + state[2] + state[3];
    return (uint16)(sum >> 2u);  /* divide by 4 */
}

/**
 * @brief IIR (exponential moving average): y = (7*y + x) / 8
 * state[0]: previous output (fixed-point x8)
 */
static uint16 Filter_IIR(uint16 input, uint32* state)
{
    uint32 prev = state[0];
    state[0] = ((7u * prev) + (uint32)input) >> 3u;  /* / 8 */
    return (uint16)(state[0]);
}

/**
 * @brief Hard clamp to 12-bit ADC range (0 - 4095)
 */
static uint16 Filter_Clamp(uint16 input, uint32* state)
{
    (void)state;
    if (input > 4095u) { return 4095u; }
    return input;
}

/* Strategy lookup table: indexed by FilterStrategyIdType */
static const FilterStrategyFnType filter_strategy_table[FILTER_NUM_STRATEGIES] = {
    Filter_Passthrough,     /* FILTER_PASSTHROUGH */
    Filter_MovingAverage,   /* FILTER_MOVING_AVG  */
    Filter_IIR,             /* FILTER_IIR         */
    Filter_Clamp,           /* FILTER_CLAMP       */
};

static Std_ReturnType Filter_SetStrategy(FilterStrategyIdType id)
{
    if (id >= FILTER_NUM_STRATEGIES) {
        return E_NOT_OK;
    }
    demo_active_strategy = filter_strategy_table[id];
    demo_strategy_id     = id;
    return E_OK;
}

static uint16 Filter_Apply(uint16 input, uint32* state)
{
    if (demo_active_strategy == NULL_PTR) {
        return input;
    }
    return demo_active_strategy(input, state);  /* call selected strategy */
}


/* ============================================================
   SECTION 4: CAN message dispatch table
   ============================================================
   Maps each accepted CAN ID to a handler function. The driver
   iterates the table for every received frame and calls the
   first matching handler. No switch(id) needed anywhere.
   Adding a new message = adding one row to the table.
   ============================================================ */

uint8  demo_dispatch_matched_count;
uint16 demo_dispatch_last_matched_id;
uint8  demo_dispatch_no_handler_count;

/* ---- Per-message handler functions ---- */

static Std_ReturnType Handle_EngineSpeed(const Can_FrameType* frame)
{
    /* In real code: unpack RPM from frame->Data and store */
    (void)frame;
    return E_OK;
}

static Std_ReturnType Handle_BrakeStatus(const Can_FrameType* frame)
{
    (void)frame;
    return E_OK;
}

static Std_ReturnType Handle_DoorState(const Can_FrameType* frame)
{
    (void)frame;
    return E_OK;
}

static Std_ReturnType Handle_OBD_FuncReq(const Can_FrameType* frame)
{
    (void)frame;
    return E_OK;
}

static Std_ReturnType Handle_DiagPhysReq(const Can_FrameType* frame)
{
    (void)frame;
    return E_OK;
}

/* ---- The dispatch table (const: in Flash) ---- */
const Can_DispatchEntryType demo_dispatch_table[DISPATCH_TABLE_SIZE] = {
    { 0x100u, 8u, Handle_EngineSpeed  },
    { 0x200u, 4u, Handle_BrakeStatus  },
    { 0x300u, 2u, Handle_DoorState    },
    { 0x7DFu, 8u, Handle_OBD_FuncReq },
    { 0x7E0u, 8u, Handle_DiagPhysReq },
};

/* ---- Dispatcher: walk table, call matching handler ---- */
static Std_ReturnType Can_Dispatch(const Can_FrameType* frame)
{
    uint8 i;
    for (i = 0u; i < DISPATCH_TABLE_SIZE; i++) {
        if (demo_dispatch_table[i].AcceptId == frame->Id) {
            if ((demo_dispatch_table[i].ExpectedDlc == 0u) ||
                (demo_dispatch_table[i].ExpectedDlc == frame->Dlc)) {
                demo_dispatch_matched_count++;
                demo_dispatch_last_matched_id = frame->Id;
                return demo_dispatch_table[i].Handler(frame); /* dispatch */
            }
        }
    }
    demo_dispatch_no_handler_count++;
    return E_NOT_OK;   /* no match */
}


/* ============================================================
   Demo runner - populates all demo_* variables
   ============================================================ */
void fp_demo_run(void)
{
    uint32      filter_state[5] = {0u, 0u, 0u, 0u, 0u};
    Can_FrameType test_frame;
    uint8 i;

    /* ---- Section 1: Callback registration ---- */
    demo_rx_callback_count  = 0u;
    demo_tx_callback_count  = 0u;

    Can_RegisterCallbacks(App_CanRxIndication,
                          App_CanTxConfirm,
                          App_CanErrorNotify);
    Adc_RegisterCallback(App_AdcConvComplete);

    /* Simulate events - module calls our callbacks */
    Can_SimulateRxFrame(0x100u, 4u, 0xDE, 0xAD, 0xBE, 0xEF);
    Can_SimulateRxFrame(0x200u, 2u, 0x11, 0x22, 0x00, 0x00);
    Can_SimulateTxDone(0x300u);
    Can_SimulateError(0x05u);
    Adc_SimulateConvComplete(3u, 0xABCu);

    /* ---- Section 2: State machine lookup table ---- */

    /* Populate the handler table */
    demo_state_table[STATE_UNINIT]    = State_Uninit_Handler;
    demo_state_table[STATE_IDLE]      = State_Idle_Handler;
    demo_state_table[STATE_RECEIVING] = State_Receiving_Handler;
    demo_state_table[STATE_TRANSMIT]  = State_Transmit_Handler;
    demo_state_table[STATE_ERROR]     = State_Error_Handler;

    /* Run state transitions */
    demo_current_state    = STATE_UNINIT;
    demo_state_after_init =
        StateMachine_Dispatch(demo_current_state, EVENT_INIT);    /* -> IDLE */

    demo_state_after_rx =
        StateMachine_Dispatch(STATE_IDLE, EVENT_RX_READY);        /* -> RECEIVING */

    demo_state_after_error =
        StateMachine_Dispatch(STATE_IDLE, EVENT_BUS_ERROR);       /* -> ERROR */

    demo_state_after_reset =
        StateMachine_Dispatch(STATE_ERROR, EVENT_RESET);          /* -> IDLE */

    /* ---- Section 3: Strategy pattern ---- */

    /* Passthrough */
    Filter_SetStrategy(FILTER_PASSTHROUGH);
    demo_passthrough_result = Filter_Apply(2048u, filter_state);  /* 2048 */

    /* Moving average - prime with several samples */
    Filter_SetStrategy(FILTER_MOVING_AVG);
    for (i = 0u; i < 4u; i++) {
        filter_state[i] = 0u;
    }
    filter_state[4] = 0u;
    (void)Filter_Apply(1000u, filter_state);
    (void)Filter_Apply(2000u, filter_state);
    (void)Filter_Apply(3000u, filter_state);
    demo_moving_avg_result = Filter_Apply(4000u, filter_state);   /* 2500 */

    /* IIR */
    Filter_SetStrategy(FILTER_IIR);
    filter_state[0] = 0u;
    (void)Filter_Apply(4096u, filter_state);
    demo_iir_result = Filter_Apply(4096u, filter_state);          /* ~= 910 */

    /* Clamp */
    Filter_SetStrategy(FILTER_CLAMP);
    demo_clamp_result = Filter_Apply(65535u, filter_state);       /* 4095 */

    /* ---- Section 4: Dispatch table ---- */
    demo_dispatch_matched_count    = 0u;
    demo_dispatch_no_handler_count = 0u;

    /* Known IDs - should match handlers */
    test_frame.Id = 0x100u; test_frame.Dlc = 8u;
    (void)Can_Dispatch(&test_frame);

    test_frame.Id = 0x200u; test_frame.Dlc = 4u;
    (void)Can_Dispatch(&test_frame);

    test_frame.Id = 0x7DFu; test_frame.Dlc = 8u;
    (void)Can_Dispatch(&test_frame);

    /* Unknown ID - no handler registered */
    test_frame.Id = 0x555u; test_frame.Dlc = 4u;
    (void)Can_Dispatch(&test_frame);
}
