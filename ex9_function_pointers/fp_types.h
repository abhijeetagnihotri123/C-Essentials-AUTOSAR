/**
 * @file fp_types.h
 * @brief All function pointer typedefs and supporting types for Exercise 7
 *
 * AUTOSAR pattern: Every function pointer type gets a typedef with a
 * module-prefixed name. This makes signatures self-documenting and
 * lets GDB resolve types from any compilation unit (including main.c).
 *
 * Sections:
 *   1. Callback function pointer types         (notification pattern)
 *   2. State handler function pointer type     (state machine / lookup table)
 *   3. Strategy function pointer types         (strategy pattern)
 *   4. Dispatch table entry type               (array of function pointers)
 */

#ifndef FP_TYPES_H
#define FP_TYPES_H

#include "Platform_Types.h"
#include "Std_Types.h"

/* ============================================================
   Supporting data types shared across all sections
   ============================================================ */

/* CAN frame representation */
typedef struct {
    uint16 Id;
    uint8  Dlc;
    uint8  Data[8];
} Can_FrameType;

/* ADC result */
typedef uint16 Adc_RawValueType;   /* 0 - 4095 for 12-bit ADC */

/* Generic event ID */
typedef uint8 EventIdType;

/* Error code passed to error callbacks */
typedef uint8 ErrorCodeType;

/* ============================================================
   SECTION 1: Callback function pointer types
   ============================================================
   Each typedef names the exact signature the caller must provide.
   AUTOSAR modules declare their callback types in their public
   header so the application knows what to implement.
   ============================================================ */

/**
 * @brief CAN Rx indication callback
 * Called by the CAN driver every time a frame arrives.
 * @param frame  Pointer to received frame (valid only during this call)
 */
typedef void (*Can_RxIndicationFnType)(const Can_FrameType* frame);

/**
 * @brief CAN Tx confirmation callback
 * Called after a frame has been successfully transmitted.
 * @param txId   CAN ID of the frame that was sent
 */
typedef void (*Can_TxConfirmFnType)(uint16 txId);

/**
 * @brief Error notification callback
 * Called when the CAN controller detects a bus error.
 * @param errorCode  Module-specific error code
 */
typedef void (*Can_ErrorNotifyFnType)(ErrorCodeType errorCode);

/**
 * @brief ADC conversion complete callback
 * Called when a conversion group finishes.
 * @param channel  ADC channel that completed
 * @param value    Raw ADC result
 */
typedef void (*Adc_ConvCompleteFnType)(uint8 channel, Adc_RawValueType value);

/* ============================================================
   SECTION 2: State handler type  (lookup table / state machine)
   ============================================================
   All state handler functions share the same signature so they
   can be stored in an array indexed by state number.
   ============================================================ */

typedef uint8 StateIdType;   /* State index into the handler table */

/**
 * @brief State handler function pointer
 * Every state implements this signature.
 * @param event  Incoming event that triggered the state transition
 * @return       Next state ID
 */
typedef StateIdType (*StateHandlerFnType)(EventIdType event);

/* State IDs */
#define STATE_UNINIT    ((StateIdType)0u)
#define STATE_IDLE      ((StateIdType)1u)
#define STATE_RECEIVING ((StateIdType)2u)
#define STATE_TRANSMIT  ((StateIdType)3u)
#define STATE_ERROR     ((StateIdType)4u)
#define STATE_NUM_STATES ((uint8)5u)

/* Event IDs */
#define EVENT_INIT      ((EventIdType)0u)
#define EVENT_RX_READY  ((EventIdType)1u)
#define EVENT_TX_REQ    ((EventIdType)2u)
#define EVENT_BUS_ERROR ((EventIdType)3u)
#define EVENT_RESET     ((EventIdType)4u)

/* ============================================================
   SECTION 3: Strategy pattern types
   ============================================================
   A "strategy" is a family of algorithms with identical signatures.
   The caller selects which algorithm to use at runtime.
   ============================================================ */

/**
 * @brief Signal filtering strategy function pointer
 * Different filter algorithms (moving average, median, IIR) all
 * implement this same signature - caller switches between them.
 * @param input   Raw ADC reading
 * @param state   Per-filter state (running sum, history buffer, etc.)
 * @return        Filtered output value
 */
typedef uint16 (*FilterStrategyFnType)(uint16 input, uint32* state);

/* Strategy selector enum */
typedef enum {
    FILTER_PASSTHROUGH = 0,  /* No filtering  */
    FILTER_MOVING_AVG,       /* Moving average over last N samples */
    FILTER_IIR,              /* Infinite impulse response (exponential) */
    FILTER_CLAMP,            /* Hard clamp to valid range */
    FILTER_NUM_STRATEGIES
} FilterStrategyIdType;

/* ============================================================
   SECTION 4: Dispatch table types
   ============================================================
   Maps a CAN message ID to a handler function.
   The driver walks this table for each received frame and calls
   the matching handler — no giant if/else or switch needed.
   ============================================================ */

/**
 * @brief CAN message handler function pointer
 * Each application message registers a handler with this signature.
 * @param frame  Received CAN frame (caller-owned, read-only)
 * @return E_OK if handled, E_NOT_OK if rejected
 */
typedef Std_ReturnType (*Can_MsgHandlerFnType)(const Can_FrameType* frame);

/**
 * @brief One entry in the CAN message dispatch table
 */
typedef struct {
    uint16               AcceptId;    /* CAN ID this handler accepts  */
    uint8                ExpectedDlc; /* 0 = accept any length        */
    Can_MsgHandlerFnType Handler;     /* Function to call on match     */
} Can_DispatchEntryType;

#define DISPATCH_TABLE_SIZE  5u       /* Number of entries in the demo table */

/* ============================================================
   Callback registration record (used in Section 1 demo)
   ============================================================ */
typedef struct {
    Can_RxIndicationFnType  RxCallback;
    Can_TxConfirmFnType     TxCallback;
    Can_ErrorNotifyFnType   ErrorCallback;
    Adc_ConvCompleteFnType  AdcCallback;
    boolean                 RxRegistered;
    boolean                 TxRegistered;
    boolean                 ErrorRegistered;
    boolean                 AdcRegistered;
} CallbackRegistryType;

#endif /* FP_TYPES_H */
