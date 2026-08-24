/**
 * @file demo_types.h
 * @brief All typedefs and extern declarations for Exercise 9
 *
 * Including this single header in main.c ensures GDB can resolve
 * every type name and demo_* variable when stopped at demo_complete().
 *
 * Sections:
 *   1. Multi-level indirection types (pointer-to-pointer, ptr-to-fn-ptr)
 *   2. Observer pattern types       (callback arrays)
 *   3. Reentrant / non-reentrant types
 */

#ifndef DEMO_TYPES_H
#define DEMO_TYPES_H

#include "Platform_Types.h"
#include "Std_Types.h"

/* ============================================================
   Common supporting types
   ============================================================ */

typedef uint16 Can_IdType;
typedef uint8  Can_DlcType;

typedef struct {
    Can_IdType Id;
    Can_DlcType Dlc;
    uint8 Data[8];
} Can_FrameType;

typedef uint16 Adc_ValueType;
typedef uint8  Adc_ChannelType;

/* Generic event passed to observers */
typedef uint8 EventCodeType;

/* ============================================================
   SECTION 1: Multi-level indirection
   ============================================================ */

/* Level 1: pointer to a value */
typedef uint16*                     Ptr1_Type;

/* Level 2: pointer to a pointer to a value */
typedef uint16**                    Ptr2_Type;

/* Level 3: pointer to a pointer to a pointer to a value */
typedef uint16***                   Ptr3_Type;

/* Pointer to a struct */
typedef Can_FrameType*              FramePtr_Type;

/* Pointer to a pointer to a struct */
typedef Can_FrameType**             FramePtrPtr_Type;

/* Function pointer type (base) */
typedef Std_ReturnType (*ProcessFnType)(Can_FrameType* frame);

/* Pointer to a function pointer */
typedef ProcessFnType*              FnPtrPtr_Type;

/* Pointer to a const config struct (read-only handle) */
typedef struct {
    Can_IdType    AcceptId;
    Can_DlcType   MinDlc;
    ProcessFnType Handler;
} Can_RouteEntryType;

typedef const Can_RouteEntryType*   RouteEntryPtr_Type;    /* ptr to one entry  */
typedef const Can_RouteEntryType**  RouteEntryPtrPtr_Type; /* ptr to ptr: handle*/

/* ============================================================
   SECTION 2: Observer pattern types
   ============================================================ */

/* Maximum observers per event channel */
#define MAX_OBSERVERS  4u
#define NUM_CHANNELS   3u

/* One observer callback */
typedef void (*ObserverFnType)(EventCodeType event, uint16 value);

/* Channel IDs */
#define CH_VOLTAGE   ((uint8)0u)
#define CH_TEMP      ((uint8)1u)
#define CH_PRESSURE  ((uint8)2u)

/* Channel descriptor: holds the observer array */
typedef struct {
    ObserverFnType observers[MAX_OBSERVERS]; /* callback array          */
    uint8          count;                    /* registered observer cnt */
    uint8          channelId;               /* which channel           */
    uint16         lastValue;               /* most recent reading      */
} ObserverChannelType;

/* ============================================================
   SECTION 3: Reentrant / Non-reentrant types
   ============================================================ */

/* Simulated ISR interrupt flag (volatile: set by "hardware") */
extern volatile uint8 g_isr_triggered;

/* Shared resource protected by a non-reentrant function */
typedef struct {
    uint32 totalSamples;
    uint32 sumAccumulator;
    uint16 lastValue;
    uint8  busy;              /* non-zero if a call is in progress */
} SharedAccumType;

/* Per-call context for the reentrant version (no shared state) */
typedef struct {
    uint32 localSum;
    uint32 localCount;
    uint16 localMin;
    uint16 localMax;
} RentrantCtxType;

/* ============================================================
   DWARF reference variables
   ============================================================ */
extern uint8   ref_uint8;
extern uint16  ref_uint16;
extern uint32  ref_uint32;
extern sint8   ref_sint8;
extern sint16  ref_sint16;
extern sint32  ref_sint32;
extern boolean ref_boolean;

/* ============================================================
   Section 1 extern declarations
   ============================================================ */
extern uint16              demo_value_a;
extern uint16              demo_value_b;
extern uint16*             demo_ptr1;           /* &demo_value_a            */
extern uint16**            demo_ptr2;           /* &demo_ptr1               */
extern uint16***           demo_ptr3;           /* &demo_ptr2               */

/* Values reached by dereferencing at each level */
extern uint16              demo_deref1;         /* *demo_ptr1               */
extern uint16              demo_deref2;         /* **demo_ptr2              */
extern uint16              demo_deref3;         /* ***demo_ptr3             */

/* Write through each level */
extern uint16              demo_written_via_ptr1;
extern uint16              demo_written_via_ptr2;
extern uint16              demo_written_via_ptr3;

/* Pointer-to-pointer to struct */
extern Can_FrameType       demo_frame_a;
extern Can_FrameType       demo_frame_b;
extern Can_FrameType*      demo_frame_ptr;      /* points to frame_a or b  */
extern Can_FrameType**     demo_frame_ptr_ptr;  /* points to demo_frame_ptr*/
extern Can_IdType          demo_id_via_ptrptr;  /* (**pp).Id               */

/* Function pointer + pointer-to-function-pointer */
extern ProcessFnType       demo_active_fn;
extern ProcessFnType       demo_fn_array[2];
extern FnPtrPtr_Type       demo_fn_ptr_ptr;     /* points into fn_array    */
extern uint8               demo_fn_call_count;
extern uint8               demo_fn_switched;

/* Routing table indirection */
#define ROUTE_TABLE_SIZE  3u
extern const Can_RouteEntryType  demo_route_table[ROUTE_TABLE_SIZE];
extern RouteEntryPtr_Type        demo_route_ptr;     /* ptr to one entry    */
extern RouteEntryPtrPtr_Type     demo_route_ptr_ptr; /* ptr to ptr to entry */
extern Can_IdType                demo_matched_id;
extern uint8                     demo_route_match_count;

/* ============================================================
   Section 2 extern declarations
   ============================================================ */
extern ObserverChannelType  demo_channels[NUM_CHANNELS];

/* Per-observer hit counters (filled by each callback) */
extern uint8   demo_obs_voltage_1_count;
extern uint8   demo_obs_voltage_2_count;
extern uint8   demo_obs_temp_1_count;
extern uint8   demo_obs_pressure_1_count;
extern uint16  demo_obs_last_voltage;
extern uint16  demo_obs_last_temp;

/* Notification counts */
extern uint8   demo_notify_count_voltage;
extern uint8   demo_notify_count_temp;

/* ============================================================
   Section 3 extern declarations
   ============================================================ */
extern SharedAccumType  demo_shared_accum;

/* Non-reentrant call results */
extern uint32  demo_nonreentrant_result_1;
extern uint32  demo_nonreentrant_result_2;
extern uint8   demo_nonreentrant_collision_detected;

/* Reentrant call results (each call gets its own context) */
extern RentrantCtxType  demo_reentrant_ctx_1;
extern RentrantCtxType  demo_reentrant_ctx_2;
extern uint8            demo_reentrant_no_collision;

/* Demo runner */
extern void indirection_demo_run(void);

#endif /* DEMO_TYPES_H */
