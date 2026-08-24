/**
 * @file struct_demo.c
 * @brief Implementation for Exercise 6 - struct/union/bitfield demo
 *
 * All type definitions are in struct_types.h so they are visible
 * to GDB from any compilation unit (including main.c).
 */

#include "../struct_types.h"
#include "../Std_Types.h"

/* DWARF reference variables */
uint8   ref_uint8   = 0xAAu;
uint16  ref_uint16  = 0xBBBBu;
uint32  ref_uint32  = 0xCCCCCCCCu;
sint8   ref_sint8   = -1;
sint16  ref_sint16  = -1;
sint32  ref_sint32  = -1;
boolean ref_boolean = TRUE;

/* Config tables - const: placed in Flash (.rodata) */
const Port_PinDescType Port_PinConfig[PORT_NUM_PINS] = {
    { { .bits = { 1u, 0u, 1u, 0u, 0u } }, 0u, 0u },
    { { .bits = { 1u, 0u, 1u, 1u, 0u } }, 1u, 1u },
    { { .bits = { 0u, 1u, 0u, 0u, 0u } }, 2u, 0u },
    { { .bits = { 0u, 1u, 0u, 0u, 0u } }, 3u, 0u },
    { { .bits = { 1u, 0u, 2u, 0u, 1u } }, 4u, 1u },
    { { .bits = { 0u, 2u, 0u, 0u, 0u } }, 5u, 0u },
    { { .bits = { 1u, 0u, 0u, 0u, 0u } }, 6u, 0u },
    { { .bits = { 1u, 0u, 0u, 0u, 1u } }, 7u, 1u },
};

const Can_RxMsgDescType Can_RxMsgTable[CAN_NUM_RX_MSGS] = {
    { 0x100u, 8u, 0u, FALSE },
    { 0x200u, 4u, 1u, FALSE },
    { 0x300u, 2u, 2u, FALSE },
    { 0x7DFu, 8u, 3u, FALSE },
};

/* Hardware register simulation */
volatile Can_StatusRegType hw_can_status_reg;

/* Demo result variables */
Can_PduType             demo_pdu;
Can_ConfigType          demo_can_config;
Padded_BadLayout        demo_bad;
Padded_GoodLayout       demo_good;
Padded_Packed           demo_packed;
uint32                  demo_sizeof_bad;
uint32                  demo_sizeof_good;
uint32                  demo_sizeof_packed;
uint32                  demo_offsetof_timestamp_bad;
uint32                  demo_offsetof_timestamp_good;
Can_StatusBitsType      demo_can_status_bits;
Port_PinConfigBitsType  demo_pin_cfg_bits;
Can_StatusRegType       demo_status_reg;
uint32                  demo_raw_after_bit_write;
uint32                  demo_rx_err_after_raw_write;
uint8                   demo_output_pin_count;
uint8                   demo_input_pin_count;
uint16                  demo_found_obd_id;
uint8                   demo_can_rx_dlc_sum;

void struct_demo_run(void)
{
    uint8 i;

    /* Section 1 */
    demo_pdu.MessageId  = 0x1A2u;
    demo_pdu.DataLength = 4u;
    demo_pdu.Priority   = 3u;
    demo_pdu.Data[0]    = 0xDEu;
    demo_pdu.Data[1]    = 0xADu;
    demo_pdu.Data[2]    = 0xBEu;
    demo_pdu.Data[3]    = 0xEFu;

    /* Section 2 */
    demo_can_config.NumControllers                      = 2u;
    demo_can_config.Controllers[0].ControllerId         = 0u;
    demo_can_config.Controllers[0].Timing.BaudRateKbps  = 500u;
    demo_can_config.Controllers[0].Timing.SamplePoint   = 75u;
    demo_can_config.Controllers[0].Timing.SyncJumpWidth = 1u;
    demo_can_config.Controllers[0].MaxRxObjects         = 16u;
    demo_can_config.Controllers[0].MaxTxObjects         = 8u;
    demo_can_config.Controllers[1].ControllerId         = 1u;
    demo_can_config.Controllers[1].Timing.BaudRateKbps  = 250u;
    demo_can_config.Controllers[1].Timing.SamplePoint   = 80u;
    demo_can_config.Controllers[1].Timing.SyncJumpWidth = 2u;
    demo_can_config.Controllers[1].MaxRxObjects         = 8u;
    demo_can_config.Controllers[1].MaxTxObjects         = 4u;

    /* Section 3 */
    demo_bad.flag_a        = 0xAAu;
    demo_bad.sensor_value  = 0x1234u;
    demo_bad.flag_b        = 0xBBu;
    demo_bad.timestamp     = 0xDEADBEEFu;
    demo_good.timestamp    = 0xDEADBEEFu;
    demo_good.sensor_value = 0x1234u;
    demo_good.flag_a       = 0xAAu;
    demo_good.flag_b       = 0xBBu;
    demo_packed.flag_a       = 0xAAu;
    demo_packed.sensor_value = 0x1234u;
    demo_packed.flag_b       = 0xBBu;
    demo_packed.timestamp    = 0xDEADBEEFu;
    demo_sizeof_bad    = (uint32)sizeof(Padded_BadLayout);
    demo_sizeof_good   = (uint32)sizeof(Padded_GoodLayout);
    demo_sizeof_packed = (uint32)sizeof(Padded_Packed);
    demo_offsetof_timestamp_bad  =
        (uint32)&demo_bad.timestamp  - (uint32)&demo_bad;
    demo_offsetof_timestamp_good =
        (uint32)&demo_good.timestamp - (uint32)&demo_good;

    /* Section 4 */
    demo_can_status_bits.BusOff       = 0u;
    demo_can_status_bits.ErrorPassive = 0u;
    demo_can_status_bits.ErrorWarning = 1u;
    demo_can_status_bits.TxPending    = 1u;
    demo_can_status_bits.RxReady      = 0u;
    demo_can_status_bits.WakeupEvent  = 0u;
    demo_can_status_bits.Reserved     = 0u;
    demo_can_status_bits.TxErrorCount = 12u;
    demo_can_status_bits.RxErrorCount = 0u;
    demo_pin_cfg_bits.Direction = 1u;
    demo_pin_cfg_bits.PullMode  = 0u;
    demo_pin_cfg_bits.DriveStr  = 2u;
    demo_pin_cfg_bits.InitLevel = 1u;
    demo_pin_cfg_bits.Reserved  = 0u;

    /* Section 5 */
    demo_status_reg.value             = 0u;
    demo_status_reg.bits.ErrorWarning = 1u;
    demo_status_reg.bits.TxPending    = 1u;
    demo_status_reg.bits.TxErrorCount = 12u;
    demo_raw_after_bit_write          = demo_status_reg.value;
    demo_status_reg.value             = 0x0C001004u;
    demo_rx_err_after_raw_write       = demo_status_reg.bits.RxErrorCount;
    hw_can_status_reg.value               = 0u;
    hw_can_status_reg.bits.TxErrorCount   = 5u;
    hw_can_status_reg.bits.RxErrorCount   = 2u;

    /* Section 6 */
    demo_output_pin_count = 0u;
    demo_input_pin_count  = 0u;
    for (i = 0u; i < PORT_NUM_PINS; i++) {
        if (Port_PinConfig[i].Config.bits.Direction == 1u) {
            demo_output_pin_count++;
        } else {
            demo_input_pin_count++;
        }
    }
    demo_found_obd_id   = 0u;
    demo_can_rx_dlc_sum = 0u;
    for (i = 0u; i < CAN_NUM_RX_MSGS; i++) {
        demo_can_rx_dlc_sum = (uint8)(demo_can_rx_dlc_sum +
                                      Can_RxMsgTable[i].DlcExpected);
        if (Can_RxMsgTable[i].MessageId == 0x7DFu) {
            demo_found_obd_id = Can_RxMsgTable[i].MessageId;
        }
    }
}
