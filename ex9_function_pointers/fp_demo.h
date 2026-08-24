/**
 * @file fp_demo.h
 * @brief Public declarations for fp_demo.c
 *
 * Including this in main.c gives GDB full visibility into all
 * demo variables and types when stopped at demo_complete().
 */

#ifndef FP_DEMO_H
#define FP_DEMO_H

#include "fp_types.h"

/* DWARF reference variables */
extern uint8   ref_uint8;
extern uint16  ref_uint16;
extern uint32  ref_uint32;
extern sint8   ref_sint8;
extern sint16  ref_sint16;
extern sint32  ref_sint32;
extern boolean ref_boolean;

/* ---- Section 1: Callback pattern ---- */
extern CallbackRegistryType  demo_registry;
extern Can_FrameType         demo_rx_frame;
extern uint16                demo_tx_confirmed_id;
extern ErrorCodeType         demo_error_notified;
extern uint8                 demo_adc_ch_notified;
extern Adc_RawValueType      demo_adc_val_notified;
extern uint8                 demo_rx_callback_count;
extern uint8                 demo_tx_callback_count;

/* ---- Section 2: Lookup table / state machine ---- */
extern StateHandlerFnType    demo_state_table[STATE_NUM_STATES];
extern StateIdType           demo_current_state;
extern StateIdType           demo_state_after_init;
extern StateIdType           demo_state_after_rx;
extern StateIdType           demo_state_after_error;
extern StateIdType           demo_state_after_reset;

/* ---- Section 3: Strategy pattern ---- */
extern FilterStrategyFnType  demo_active_strategy;
extern FilterStrategyIdType  demo_strategy_id;
extern uint16                demo_passthrough_result;
extern uint16                demo_moving_avg_result;
extern uint16                demo_iir_result;
extern uint16                demo_clamp_result;

/* ---- Section 4: Dispatch table ---- */
extern const Can_DispatchEntryType  demo_dispatch_table[DISPATCH_TABLE_SIZE];
extern uint8                        demo_dispatch_matched_count;
extern uint16                       demo_dispatch_last_matched_id;
extern uint8                        demo_dispatch_no_handler_count;

/* Demo runner */
extern void fp_demo_run(void);

#endif /* FP_DEMO_H */
