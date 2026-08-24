/**
 * @file struct_demo.h
 * @brief Public declarations for struct_demo.c
 *
 * Including this in main.c gives GDB visibility into all demo
 * variables and all types when stopped anywhere in the program.
 */

#ifndef STRUCT_DEMO_H
#define STRUCT_DEMO_H

#include "struct_types.h"

/* DWARF reference variables */
extern uint8   ref_uint8;
extern uint16  ref_uint16;
extern uint32  ref_uint32;
extern sint8   ref_sint8;
extern sint16  ref_sint16;
extern sint32  ref_sint32;
extern boolean ref_boolean;

/* Config tables (const - in Flash) */
extern const Port_PinDescType   Port_PinConfig[PORT_NUM_PINS];
extern const Can_RxMsgDescType  Can_RxMsgTable[CAN_NUM_RX_MSGS];

/* Hardware register simulation */
extern volatile Can_StatusRegType hw_can_status_reg;

/* Section 1 */
extern Can_PduType          demo_pdu;

/* Section 2 */
extern Can_ConfigType       demo_can_config;

/* Section 3 */
extern Padded_BadLayout     demo_bad;
extern Padded_GoodLayout    demo_good;
extern Padded_Packed        demo_packed;
extern uint32               demo_sizeof_bad;
extern uint32               demo_sizeof_good;
extern uint32               demo_sizeof_packed;
extern uint32               demo_offsetof_timestamp_bad;
extern uint32               demo_offsetof_timestamp_good;

/* Section 4 */
extern Can_StatusBitsType      demo_can_status_bits;
extern Port_PinConfigBitsType  demo_pin_cfg_bits;

/* Section 5 */
extern Can_StatusRegType  demo_status_reg;
extern uint32             demo_raw_after_bit_write;
extern uint32             demo_rx_err_after_raw_write;

/* Section 6 */
extern uint8   demo_output_pin_count;
extern uint8   demo_input_pin_count;
extern uint16  demo_found_obd_id;
extern uint8   demo_can_rx_dlc_sum;

/* Demo runner */
extern void struct_demo_run(void);

#endif /* STRUCT_DEMO_H */
