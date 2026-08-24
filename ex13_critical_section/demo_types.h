/**
 * @file demo_types.h
 * @brief All typedefs and extern declarations for Exercise 10
 *
 * Including this in main.c gives GDB full type and variable
 * visibility when stopped at demo_complete().
 */

#ifndef DEMO_TYPES_H
#define DEMO_TYPES_H

#include "Platform_Types.h"
#include "Std_Types.h"
#include "SchM.h"

/* ============================================================
   Shared resource types
   ============================================================ */

/* Simulated CAN TX ring buffer - shared between task and ISR */
#define CAN_TX_BUF_SIZE  8u

typedef struct {
    uint16 id;
    uint8  dlc;
    uint8  data[8];
} Can_TxFrameType;

typedef struct {
    Can_TxFrameType frames[CAN_TX_BUF_SIZE];
    uint8           head;       /* write index (task side)     */
    uint8           tail;       /* read  index (ISR/HW side)   */
    uint8           count;      /* frames currently queued     */
    uint8           overflow;   /* set if write missed due race*/
} Can_TxRingBufType;

/* Simulated ADC result buffer - written by ISR, read by task */
#define ADC_RESULT_SIZE  4u

typedef struct {
    uint16 results[ADC_RESULT_SIZE];
    uint8  ready;               /* 1 when new result available */
    uint8  missed;              /* 1 if task missed a result   */
} Adc_ResultBufType;

/* Generic shared counter - simplest race condition example */
typedef struct {
    uint32 value;
    uint32 expected;            /* what the value should be    */
    uint8  corruption_detected; /* 1 if race corrupted the data*/
} SharedCounterType;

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
   Section 1 — PRIMASK register inspection
   ============================================================ */
extern uint32 demo_primask_before_disable;
extern uint32 demo_primask_after_disable;
extern uint32 demo_primask_after_restore;
extern uint32 demo_primask_nested_outer_save;
extern uint32 demo_primask_nested_inner_save;
extern uint32 demo_primask_after_inner_exit;
extern uint32 demo_primask_after_outer_exit;

/* ============================================================
   Section 2 — Race condition WITHOUT critical section
   ============================================================ */
extern SharedCounterType  demo_unprotected_counter;
extern uint32             demo_race_increment_count;
extern uint8              demo_race_corruption_flag;

/* ============================================================
   Section 3 — Protected access WITH SchM critical section
   ============================================================ */
extern SharedCounterType  demo_protected_counter;
extern uint32             demo_protected_increment_count;
extern uint8              demo_protected_no_corruption;

/* ============================================================
   Section 4 — CAN TX ring buffer with SchM protection
   ============================================================ */
extern Can_TxRingBufType  demo_can_tx_buf;
extern uint8              demo_can_enqueue_count;
extern uint8              demo_can_dequeue_count;
extern uint8              demo_can_no_overflow;

/* ============================================================
   Section 5 — ADC result buffer with SchM protection
   ============================================================ */
extern Adc_ResultBufType  demo_adc_buf;
extern uint16             demo_adc_last_safe_read;
extern uint8              demo_adc_no_torn_read;

/* ============================================================
   Section 6 — Nested critical sections
   ============================================================ */
extern uint8  demo_nested_depth_reached;
extern uint32 demo_nested_primask_log[4]; /* log entry/exit saves */
extern uint8  demo_nested_correctly_restored;

/* ============================================================
   Section 7 — Wrong approach: simple cpsid/cpsie (no save)
   ============================================================ */
extern uint32 demo_wrong_primask_after_inner_cpsie;
extern uint8  demo_wrong_nesting_broken;

/* Demo runner */
extern void critical_section_demo_run(void);

#endif /* DEMO_TYPES_H */
