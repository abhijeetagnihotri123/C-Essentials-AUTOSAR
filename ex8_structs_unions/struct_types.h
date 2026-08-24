/**
 * @file struct_types.h
 * @brief All struct, union, and bitfield type definitions for Exercise 6
 *
 * AUTOSAR pattern: Type definitions belong in headers so every
 * compilation unit that needs the type can include it.
 * This also ensures GDB can resolve types and sizeof() from any
 * compilation unit (including main.c).
 */

#ifndef STRUCT_TYPES_H
#define STRUCT_TYPES_H

#include "Platform_Types.h"
#include "Std_Types.h"

/* ============================================================
   SECTION 1: Basic struct with typedef
   ============================================================ */

typedef struct {
    uint16 MessageId;
    uint8  DataLength;
    uint8  Priority;
    uint8  Data[8];
} Can_PduType;              /* 12 bytes, no padding on Cortex-M3 */


/* ============================================================
   SECTION 2: Nested struct
   ============================================================ */

typedef struct {
    uint16 BaudRateKbps;    /* e.g. 250, 500, 1000           */
    uint8  SamplePoint;     /* sample point percentage 0-100 */
    uint8  SyncJumpWidth;   /* SJW in time quanta (1-4)      */
} Can_TimingType;

typedef struct {
    uint8          ControllerId;
    Can_TimingType Timing;          /* Nested struct */
    uint8          MaxRxObjects;
    uint8          MaxTxObjects;
} Can_ControllerConfigType;

typedef struct {
    uint8                   NumControllers;
    Can_ControllerConfigType Controllers[2];
} Can_ConfigType;


/* ============================================================
   SECTION 3: Alignment and padding
   ============================================================ */

/* BAD: uint8 before uint16 before uint32 - compiler inserts padding */
typedef struct {
    uint8  flag_a;          /* offset 0  (1 byte)            */
                            /* pad       (1 byte) invisible! */
    uint16 sensor_value;    /* offset 2  (2 bytes)           */
    uint8  flag_b;          /* offset 4  (1 byte)            */
                            /* pad       (3 bytes) invisible!*/
    uint32 timestamp;       /* offset 8  (4 bytes)           */
} Padded_BadLayout;         /* sizeof = 12, 4 bytes wasted   */

/* GOOD: largest first - zero padding bytes inserted */
typedef struct {
    uint32 timestamp;       /* offset 0  (4 bytes)           */
    uint16 sensor_value;    /* offset 4  (2 bytes)           */
    uint8  flag_a;          /* offset 6  (1 byte)            */
    uint8  flag_b;          /* offset 7  (1 byte)            */
} Padded_GoodLayout;        /* sizeof = 8, 0 bytes wasted    */

/* PACKED: suppress all padding.
   Use ONLY for protocol frames or hardware register overlays. */
typedef struct __attribute__((packed)) {
    uint8  flag_a;          /* offset 0  (1 byte) */
    uint16 sensor_value;    /* offset 1  (2 bytes) - UNALIGNED! */
    uint8  flag_b;          /* offset 3  (1 byte) */
    uint32 timestamp;       /* offset 4  (4 bytes) */
} Padded_Packed;            /* sizeof = 8, compact but risky */


/* ============================================================
   SECTION 4: Bitfields
   ============================================================ */

typedef struct {
    uint32 BusOff       : 1;
    uint32 ErrorPassive : 1;
    uint32 ErrorWarning : 1;
    uint32 TxPending    : 1;
    uint32 RxReady      : 1;
    uint32 WakeupEvent  : 1;
    uint32 Reserved     : 10;
    uint32 TxErrorCount : 8;
    uint32 RxErrorCount : 8;
} Can_StatusBitsType;

typedef struct {
    uint8 Direction : 1;    /* 0=input,  1=output         */
    uint8 PullMode  : 2;    /* 0=none, 1=pull-up, 2=pull-dn*/
    uint8 DriveStr  : 2;    /* 0=2mA,  1=4mA,  2=8mA     */
    uint8 InitLevel : 1;    /* initial output level 0/1   */
    uint8 Reserved  : 2;
} Port_PinConfigBitsType;


/* ============================================================
   SECTION 5: Union with bitfield
   ============================================================ */

typedef union {
    uint32             value;   /* raw 32-bit access  */
    Can_StatusBitsType bits;    /* named field access */
} Can_StatusRegType;

typedef union {
    uint8                  value;  /* raw byte access   */
    Port_PinConfigBitsType bits;   /* named field access*/
} Port_PinConfigType;


/* ============================================================
   SECTION 6: Array of structures
   ============================================================ */

#define PORT_NUM_PINS    8u
#define CAN_NUM_RX_MSGS  4u

typedef struct {
    Port_PinConfigType Config;
    uint8              PinId;
    uint8              InitValue;
} Port_PinDescType;

typedef struct {
    uint16  MessageId;
    uint8   DlcExpected;
    uint8   MailboxNum;
    boolean IsExtended;
} Can_RxMsgDescType;

#endif /* STRUCT_TYPES_H */
