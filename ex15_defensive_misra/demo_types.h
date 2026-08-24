/**
 * @file demo_types.h
 * @brief All typedefs and extern declarations for Exercise 12
 *
 * Including this in main.c gives GDB full visibility into all
 * types and demo_* variables when stopped at demo_complete().
 */

#ifndef DEMO_TYPES_H
#define DEMO_TYPES_H

#include "Platform_Types.h"
#include "Std_Types.h"
#include "Det.h"

/* ============================================================
   Supporting types
   ============================================================ */

/* Sensor data type - used across multiple sections */
typedef struct {
    uint16 rawValue;      /* 0..4095 (12-bit ADC)    */
    uint16 scaledValue;   /* physical unit            */
    uint8  channelId;     /* 0..15                    */
    uint8  isValid;       /* 1 = valid, 0 = not       */
} Sensor_DataType;

/* CAN PDU descriptor */
typedef struct {
    uint16  id;
    uint8   dlc;
    uint8   data[8];
} Can_PduType;

/* State machine state */
typedef enum {
    FSM_UNINIT   = 0u,
    FSM_IDLE     = 1u,
    FSM_RUNNING  = 2u,
    FSM_ERROR    = 3u,
    FSM_SHUTDOWN = 4u
} Fsm_StateType;

/* MISRA-compliant boolean expression result holder */
typedef struct {
    boolean result;
    uint8   violation_detected;
} BoolCheckType;

/* Overflow detection result */
typedef struct {
    uint32  safe_result;        /* result when overflow avoided  */
    uint32  unsafe_result;      /* result without protection     */
    uint8   overflow_prevented; /* 1 = overflow was caught       */
} OverflowCheckType;

/* Array bounds check result */
typedef struct {
    uint16  safe_value;         /* read via bounds-checked access */
    uint8   out_of_bounds_caught; /* 1 = bad index caught         */
} BoundsCheckType;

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
   Section 1 — NULL pointer defensive checks
   ============================================================ */
extern Std_ReturnType  demo_null_ptr_caught;       /* E_NOT_OK when NULL passed */
extern Std_ReturnType  demo_valid_ptr_result;       /* E_OK when valid ptr passed */
extern uint8           demo_null_det_triggered;    /* DET was called for NULL */
extern Sensor_DataType demo_sensor_good;

/* ============================================================
   Section 2 — Parameter range validation
   ============================================================ */
extern Std_ReturnType  demo_range_bad_low;         /* value below minimum     */
extern Std_ReturnType  demo_range_bad_high;        /* value above maximum     */
extern Std_ReturnType  demo_range_good;            /* value within range      */
extern uint8           demo_range_det_count;       /* how many DET calls made */
extern uint16          demo_accepted_value;        /* only set when valid     */

/* ============================================================
   Section 3 — Integer overflow and underflow prevention
   ============================================================ */
extern OverflowCheckType  demo_u8_add_overflow;
extern OverflowCheckType  demo_u16_mul_overflow;
extern OverflowCheckType  demo_s16_sub_underflow;
extern OverflowCheckType  demo_u32_accumulate;

/* ============================================================
   Section 4 — MISRA C type conversion rules
   ============================================================ */

/* Rule 10.3: No narrowing without explicit cast */
extern uint16  demo_narrow_bad_result;   /* truncated silently    */
extern uint16  demo_narrow_good_result;  /* explicit cast + check */

/* Rule 10.4: No mixed-sign arithmetic */
extern sint32  demo_mixed_sign_bad;      /* comparison undefined  */
extern uint32  demo_mixed_sign_safe;     /* explicit promotion     */

/* Rule 10.1: No implicit conversion in controlling expression */
extern uint8   demo_controlling_expr_ok; /* boolean only in if()  */

/* Rule 10.6: No composite expression assigned to wider type without cast */
extern uint32  demo_composite_bad;
extern uint32  demo_composite_good;

/* ============================================================
   Section 5 — Switch statement completeness (MISRA Rule 16.x)
   ============================================================ */
extern uint8   demo_switch_missing_default; /* no default = bad  */
extern uint8   demo_switch_with_default;    /* correct pattern   */
extern uint8   demo_switch_det_on_default;  /* DET in default    */
extern uint8   demo_switch_all_enums;       /* covers all cases  */
extern Fsm_StateType  demo_fsm_state_in;
extern Fsm_StateType  demo_fsm_state_out;

/* ============================================================
   Section 6 — Boolean controlling expressions (MISRA Rule 14.4)
   ============================================================ */
extern BoolCheckType demo_bool_check_if;
extern BoolCheckType demo_bool_check_while;
extern uint8         demo_non_bool_control_risk;  /* demonstrates risk */
extern uint8         demo_bool_control_safe;

/* ============================================================
   Section 7 — Array bounds protection
   ============================================================ */
#define SAFE_ARRAY_SIZE  8u
extern uint16          demo_safe_array[SAFE_ARRAY_SIZE];
extern BoundsCheckType demo_bounds_normal;
extern BoundsCheckType demo_bounds_edge;
extern BoundsCheckType demo_bounds_overflow;

/* ============================================================
   Section 8 — Defensive API patterns combined
   ============================================================ */
extern Can_PduType     demo_can_pdu;
extern Std_ReturnType  demo_can_send_null_ptr;
extern Std_ReturnType  demo_can_send_bad_dlc;
extern Std_ReturnType  demo_can_send_bad_id;
extern Std_ReturnType  demo_can_send_good;
extern uint8           demo_api_det_total;

/* DET log accessible from main.c */
extern Det_ErrorRecordType  g_det_records[DET_MAX_RECORDS];
extern uint8                g_det_record_count;

/* Demo runner */
extern void defensive_demo_run(void);

#endif /* DEMO_TYPES_H */
