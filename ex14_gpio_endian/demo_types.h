/**
 * @file demo_types.h
 * @brief All typedefs and extern declarations for Exercise 11
 *
 * Including this in main.c gives GDB full type and variable
 * visibility when stopped at demo_complete().
 */

#ifndef DEMO_TYPES_H
#define DEMO_TYPES_H

#include "Platform_Types.h"
#include "Std_Types.h"
#include "lm3s6965_regs.h"

/* ============================================================
   GPIO types (AUTOSAR Port/Dio module style)
   ============================================================ */

typedef uint8 Port_PinType;          /* Pin number 0-7              */
typedef uint8 Port_PinLevelType;     /* STD_HIGH or STD_LOW         */
typedef uint8 Port_PinDirectionType; /* PORT_PIN_IN or PORT_PIN_OUT */
typedef uint8 Dio_PortLevelType;     /* 8-bit port value            */

#define PORT_PIN_IN             0u
#define PORT_PIN_OUT            1u

/* GPIO register snapshot - captured after each write for GDB inspection */
typedef struct {
    uint32 rcgc2_value;      /* clock gating register value    */
    uint32 dir_value;        /* direction register value       */
    uint32 den_value;        /* digital enable register value  */
    uint32 data_written;     /* value written to data register */
    uint32 data_readback;    /* value read back from register  */
    uint8  write_read_match; /* 1 if write == readback         */
} Gpio_RegSnapshotType;

/* ============================================================
   Endianness types
   ============================================================ */

/* A union to inspect the byte layout of a 32-bit value */
typedef union {
    uint32 word;
    uint16 half[2];
    uint8  bytes[4];
} EndianProbeType;

/* A union to inspect the byte layout of a 16-bit value */
typedef union {
    uint16 word;
    uint8  bytes[2];
} EndianProbe16Type;

/* CAN signal byte-order types (AUTOSAR Com module terminology) */
typedef enum {
    COM_INTEL_BYTE_ORDER    = 0,   /* Little-endian (Intel format)   */
    COM_MOTOROLA_BYTE_ORDER = 1    /* Big-endian    (Motorola format) */
} Com_ByteOrderType;

/* A raw 8-byte CAN frame payload */
typedef uint8 Can_PayloadType[8];

/* Packed network/diagnostic frame (big-endian byte order - like UDS/OBD) */
typedef struct {
    uint8 byte0;   /* Most significant byte first (network order) */
    uint8 byte1;
    uint8 byte2;
    uint8 byte3;
} BigEndian_Packed32Type;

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
   Section 1 — GPIO register access (memory-mapped I/O)
   ============================================================ */

/* Snapshots of register values read back after each operation */
extern Gpio_RegSnapshotType  demo_porta_snapshot;
extern Gpio_RegSnapshotType  demo_portb_snapshot;

/* Specific register-level results for GDB */
extern uint32  demo_gpio_dir_before;     /* DIR register before config  */
extern uint32  demo_gpio_dir_after;      /* DIR register after config   */
extern uint32  demo_gpio_den_after;      /* DEN register after config   */
extern uint32  demo_gpio_data_0xAA;      /* data register after 0xAA    */
extern uint32  demo_gpio_data_0x55;      /* data register after 0x55    */
extern uint32  demo_gpio_data_0xF0;      /* data register after 0xF0    */
extern uint8   demo_gpio_toggle_result;  /* result of bit toggle        */

/* ============================================================
   Section 2 — Little Endian (native ARM Cortex-M3)
   ============================================================ */

/* Test value: 0x12345678
   In little-endian memory layout:
     address+0 = 0x78  (LSB first)
     address+1 = 0x56
     address+2 = 0x34
     address+3 = 0x12  (MSB last)  */
extern EndianProbeType   demo_le_probe32;
extern EndianProbe16Type demo_le_probe16;

/* Individual bytes extracted from the 32-bit value */
extern uint8  demo_le_byte0;   /* byte at lowest address (0x78) */
extern uint8  demo_le_byte1;   /* 0x56                          */
extern uint8  demo_le_byte2;   /* 0x34                          */
extern uint8  demo_le_byte3;   /* byte at highest address (0x12)*/

/* ============================================================
   Section 3 — Big Endian packing (network / CAN Motorola order)
   ============================================================ */

/* Same value 0x12345678 packed manually into a byte array
   in big-endian (Motorola/network) order:
     array[0] = 0x12  (MSB first)
     array[1] = 0x34
     array[2] = 0x56
     array[3] = 0x78  (LSB last)  */
extern uint8  demo_be_packed[4];

/* Byte swap results */
extern uint16 demo_bswap16_input;
extern uint16 demo_bswap16_result;
extern uint32 demo_bswap32_input;
extern uint32 demo_bswap32_result;

/* ============================================================
   Section 4 — CAN signal: Intel vs Motorola byte order
   ============================================================ */

/* A simulated 8-byte CAN frame payload */
extern Can_PayloadType  demo_can_frame_intel;    /* Intel byte order    */
extern Can_PayloadType  demo_can_frame_motorola; /* Motorola byte order */

/* Packed signal value (engine speed RPM, 16-bit, value = 0x0BB8 = 3000) */
#define DEMO_SIGNAL_VALUE    ((uint16)0x0BB8u)   /* 3000 RPM */

/* Extracted signal values after unpacking */
extern uint16  demo_signal_extracted_intel;
extern uint16  demo_signal_extracted_motorola;
extern uint8   demo_signals_match;   /* 1 if both give same value */

/* ============================================================
   Section 5 — Struct member alignment and packing
              (how endianness interacts with struct layout)
   ============================================================ */

/* Struct laid out transparently (native little-endian) */
typedef struct {
    uint16 engineSpeed;     /* offset 0: stored little-endian  */
    uint16 coolantTemp;     /* offset 2: stored little-endian  */
    uint32 odometer;        /* offset 4: stored little-endian  */
} Ecu_DataNativeType;       /* 8 bytes total, no padding        */

/* Same data packed for network transmission (big-endian) */
typedef struct __attribute__((packed)) {
    uint8 engineSpeed_hi;   /* MSB of engineSpeed              */
    uint8 engineSpeed_lo;   /* LSB of engineSpeed              */
    uint8 coolantTemp_hi;
    uint8 coolantTemp_lo;
    uint8 odometer_b3;      /* Most significant byte           */
    uint8 odometer_b2;
    uint8 odometer_b1;
    uint8 odometer_b0;      /* Least significant byte          */
} Ecu_DataNetworkType;      /* 8 bytes, big-endian packed       */

extern Ecu_DataNativeType   demo_ecu_native;
extern Ecu_DataNetworkType  demo_ecu_network;
extern uint8                demo_ecu_pack_ok;

/* Demo runner */
extern void gpio_endian_demo_run(void);

#endif /* DEMO_TYPES_H */
