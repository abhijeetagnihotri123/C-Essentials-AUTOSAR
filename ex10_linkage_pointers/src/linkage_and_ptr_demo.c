/**
 * @file linkage_and_ptr_demo.c
 * @brief Linkage verification + structure pointer arithmetic demo
 *
 * SECTION A: Linkage result variables (populated after running modules)
 *
 * SECTION B: Structure pointer arithmetic
 *   Shows how a pointer to a struct element advances by sizeof(struct)
 *   with each increment, enabling array traversal without index arithmetic.
 *
 *   AUTOSAR use case: walking a const configuration table (in Flash) to
 *   find a matching entry, accumulate statistics, or find extrema.
 *
 *   Key operations:
 *     ptr++          advances by sizeof(*ptr) bytes
 *     ptr + N        same as &array[N]  (no multiplication visible)
 *     ptr->member    same as (*ptr).member
 *     (uint8*)ptr    cast to byte pointer - shows raw byte offset
 *     offsetof       manual member-offset calculation without stddef.h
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
   Demo variables - Section 1/2/3 (linkage and circular dep)
   ============================================================ */
SharedEventType  demo_event_from_sensor = { SENSOR_MODULE_ID, 0u, 0u };
SharedEventType  demo_event_to_actuator = { ACTUATOR_MODULE_ID, 0u, 0u };
Std_ReturnType   demo_sensor_init_result;
Std_ReturnType   demo_actuator_init_result;
Sensor_ValueType demo_sensor_reading;
Actuator_CmdType demo_actuator_command;
uint8            demo_sensor_call_count;
uint8            demo_actuator_call_count;

/* ============================================================
   Demo variables - Section 4 (pointer arithmetic)
   ============================================================ */

/* const arrays in Flash - walked by pointer arithmetic */
const Ecu_NodeDescType demo_ecu_nodes[ECU_NODE_COUNT] = {
    { 0u, 0u, 0x1000u, 1200u, 400u },  /* Node 0: CAN, reading=1200 */
    { 1u, 0u, 0x2000u, 2500u, 600u },  /* Node 1: CAN, reading=2500 */
    { 2u, 1u, 0x3000u, 800u,  200u },  /* Node 2: LIN, reading=800  */
    { 3u, 2u, 0x4000u, 3900u, 900u },  /* Node 3: FlexRay           */
};

const Can_PduDescType demo_can_pdus[CAN_PDU_COUNT] = {
    { 0x100u, 8u, {0x11,0x22,0x33,0x44,0,0,0,0}, 7u },
    { 0x200u, 4u, {0xAA,0xBB,0,0,0,0,0,0},        3u },
    { 0x300u, 2u, {0x55,0x66,0,0,0,0,0,0},        5u },
    { 0x7DFu, 8u, {0x02,0x01,0x00,0x00,0,0,0,0},  6u },
    { 0x7E0u, 8u, {0x10,0x03,0x00,0x00,0,0,0,0},  4u },
};

uint32 demo_sizeof_ecu_node;
uint32 demo_sizeof_can_pdu;
uint32 demo_ptr_step_bytes;
uint16 demo_node_id_via_ptr;
uint16 demo_node_id_via_arith;
uint32 demo_total_base_addr_sum;
uint16 demo_highest_reading;
uint8  demo_high_priority_count;
uint16 demo_pdu_id_at_offset2;
uint32 demo_offset_of_LastReading;
uint32 demo_offset_of_LastCommand;
uint32 demo_offset_of_Priority_in_pdu;


/* ============================================================
   Demo runner
   ============================================================ */
void linkage_and_ptr_demo_run(void)
{
    /* =========================================================
       SECTION 1 & 2: External vs internal linkage
       ========================================================= */

    /* Init both modules */
    demo_sensor_init_result   = Sensor_Init();
    demo_actuator_init_result = Actuator_Init();

    /* Run sensor several times to accumulate state */
    Sensor_MainFunction();    /* call_count=1, RawValue=800  */
    Sensor_MainFunction();    /* call_count=2, RawValue=1100 */
    Sensor_MainFunction();    /* call_count=3, RawValue=1400 */
    demo_sensor_call_count = 3u;

    demo_sensor_reading = Sensor_GetValue();   /* filtered value */

    /* Actuator reads Sensor_RawValue (extern) directly */
    Actuator_MainFunction();
    demo_actuator_call_count = 1u;
    demo_actuator_command    = Actuator_CurrentCmd;

    /* Explicit cross-module command */
    (void)Actuator_SetCommand(750u);

    /* Populate shared event (circular dep demo result) */
    demo_event_from_sensor.SourceModule = SENSOR_MODULE_ID;
    demo_event_from_sensor.EventCode    = EVENT_THRESHOLD_HI;
    demo_event_from_sensor.Payload      = Sensor_GetValue();

    demo_event_to_actuator.SourceModule = SENSOR_MODULE_ID;
    demo_event_to_actuator.EventCode    = EVENT_THRESHOLD_LO;
    demo_event_to_actuator.Payload      = Actuator_CurrentCmd;

    /* =========================================================
       SECTION 4: Structure pointer arithmetic
       ========================================================= */

    /* --- sizeof: how far does ptr++ actually move? --- */
    demo_sizeof_ecu_node = (uint32)sizeof(Ecu_NodeDescType);  /* 8  bytes */
    demo_sizeof_can_pdu  = (uint32)sizeof(Can_PduDescType);   /* 12 bytes */

    /* --- Pointer step size demonstration --- */
    {
        const Ecu_NodeDescType* p1 = &demo_ecu_nodes[0];
        const Ecu_NodeDescType* p2 = &demo_ecu_nodes[1];
        /* Distance in bytes = sizeof(Ecu_NodeDescType) */
        demo_ptr_step_bytes = (uint32)((uint8*)p2 - (uint8*)p1);
    }

    /* --- Accessing via pointer vs index: identical result --- */
    {
        const Ecu_NodeDescType* ptr = demo_ecu_nodes; /* points to [0] */

        /* ptr->NodeId == demo_ecu_nodes[0].NodeId */
        demo_node_id_via_ptr = ptr->NodeId;      /* NodeId of node 0 */

        /* (ptr + 2)->NodeId == demo_ecu_nodes[2].NodeId */
        demo_node_id_via_arith = (ptr + 2u)->NodeId;  /* NodeId of node 2 */
    }

    /* --- Walking the array with ptr++ to accumulate sum --- */
    {
        const Ecu_NodeDescType* ptr = demo_ecu_nodes;
        uint8 i;
        demo_total_base_addr_sum = 0u;
        demo_highest_reading     = 0u;

        for (i = 0u; i < ECU_NODE_COUNT; i++) {
            /* ptr->member: dereference and access field */
            demo_total_base_addr_sum += ptr->BaseAddress;

            if (ptr->LastReading > demo_highest_reading) {
                demo_highest_reading = ptr->LastReading;
            }

            ptr++;   /* advance by sizeof(Ecu_NodeDescType) bytes */
        }
        /* demo_total_base_addr_sum = 0x1000+0x2000+0x3000+0x4000 = 0xA000 */
        /* demo_highest_reading     = 3900 (node 3) */
    }

    /* --- CAN PDU array: count high-priority and find by offset --- */
    {
        const Can_PduDescType* ptr = demo_can_pdus;
        uint8 i;
        demo_high_priority_count = 0u;

        for (i = 0u; i < CAN_PDU_COUNT; i++) {
            if (ptr->Priority >= 5u) {
                demo_high_priority_count++;
            }
            ptr++;
        }
        /* Access 3rd entry (index 2) via pointer arithmetic */
        demo_pdu_id_at_offset2 = (demo_can_pdus + 2u)->Id;  /* 0x300 */
    }

    /* --- Manual offsetof (no stddef.h in bare-metal) ---
     *
     * offsetof(Type, member) = address_of_member - address_of_struct_start
     * We use a pointer to element [0] as a reference base.
     */
    {
        const Ecu_NodeDescType* base = &demo_ecu_nodes[0];

        /* Cast both to byte pointer to get raw byte distance */
        demo_offset_of_LastReading =
            (uint32)((const uint8*)&base->LastReading - (const uint8*)base);

        demo_offset_of_LastCommand =
            (uint32)((const uint8*)&base->LastCommand - (const uint8*)base);
    }

    {
        const Can_PduDescType* base = &demo_can_pdus[0];

        demo_offset_of_Priority_in_pdu =
            (uint32)((const uint8*)&base->Priority - (const uint8*)base);
    }
}
