/**
 * @file demo_types.h
 * @brief Aggregates all types and extern declarations for GDB visibility
 *
 * Including this single header in main.c ensures that when GDB stops
 * at demo_complete(), every type name and demo_* variable is resolvable
 * from the main.c compilation unit context.
 */

#ifndef DEMO_TYPES_H
#define DEMO_TYPES_H

#include "Platform_Types.h"
#include "Std_Types.h"
#include "Circ_CommonTypes.h"
#include "Sensor_Module.h"
#include "Actuator_Module.h"

/* ============================================================
   Pointer arithmetic types
   ============================================================ */

/* ECU node descriptor - used for pointer arithmetic traversal */
typedef struct {
    uint8            NodeId;       /* ECU node number 0-15         */
    uint8            BusType;      /* 0=CAN, 1=LIN, 2=FlexRay      */
    uint16           BaseAddress;  /* node base address (simulated) */
    Sensor_ValueType LastReading;  /* most recent sensor value      */
    Actuator_CmdType LastCommand;  /* most recent actuator command  */
} Ecu_NodeDescType;                /* 8 bytes, no padding           */

/* CAN PDU type for pointer arithmetic demo */
typedef struct {
    uint16 Id;
    uint8  Dlc;
    uint8  Data[8];
    uint8  Priority;
} Can_PduDescType;                 /* 12 bytes                      */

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
   Section 1 — External linkage variables (from Sensor_Module.c)
   (these are re-declared here via the header include above)
   Section 2 — Internal linkage variables live in .c files only
   ============================================================ */

/* ============================================================
   Section 3 — Circular dependency demo variables
   ============================================================ */
extern SharedEventType  demo_event_from_sensor;
extern SharedEventType  demo_event_to_actuator;
extern Std_ReturnType   demo_sensor_init_result;
extern Std_ReturnType   demo_actuator_init_result;
extern Sensor_ValueType demo_sensor_reading;
extern Actuator_CmdType demo_actuator_command;

/* ============================================================
   Section 4 — Pointer arithmetic demo variables
   ============================================================ */
#define ECU_NODE_COUNT   4u
#define CAN_PDU_COUNT    5u

extern const Ecu_NodeDescType  demo_ecu_nodes[ECU_NODE_COUNT];
extern const Can_PduDescType   demo_can_pdus[CAN_PDU_COUNT];

/* sizeof results stored for GDB inspection */
extern uint32  demo_sizeof_ecu_node;
extern uint32  demo_sizeof_can_pdu;

/* Pointer traversal results */
extern uint32  demo_ptr_step_bytes;       /* bytes per ptr++ step        */
extern uint16  demo_node_id_via_ptr;      /* NodeId read by ptr+index    */
extern uint16  demo_node_id_via_arith;    /* NodeId read by (ptr+2)->Id  */
extern uint32  demo_total_base_addr_sum;  /* sum of all node base addrs  */
extern uint16  demo_highest_reading;      /* max LastReading via pointer  */
extern uint8   demo_high_priority_count;  /* PDUs with Priority >= 5     */
extern uint16  demo_pdu_id_at_offset2;    /* Id of 3rd PDU via ptr arith */

/* Member offset calculations */
extern uint32  demo_offset_of_LastReading;   /* byte offset in Ecu_NodeDescType */
extern uint32  demo_offset_of_LastCommand;
extern uint32  demo_offset_of_Priority_in_pdu;

/* Linkage inspection results */
extern uint8   demo_sensor_call_count;
extern uint8   demo_actuator_call_count;

/* Demo runner */
extern void linkage_and_ptr_demo_run(void);

#endif /* DEMO_TYPES_H */
