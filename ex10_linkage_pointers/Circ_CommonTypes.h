/**
 * @file Circ_CommonTypes.h
 * @brief Shared types that break a circular dependency
 *
 * PROBLEM BEING SOLVED
 * ====================
 * Imagine Sensor.h and Actuator.h have this include situation:
 *
 *   Sensor.h includes Actuator.h   (needs Actuator_CmdType to report back)
 *   Actuator.h includes Sensor.h   (needs Sensor_ValueType to accept setpoints)
 *
 * The preprocessor unrolls this to:
 *
 *   Compiling sensor.c:
 *     -> open Sensor.h
 *     -> include Actuator.h
 *       -> include Sensor.h   <-- already being processed!
 *       -> Sensor_ValueType not yet defined -> COMPILE ERROR
 *
 * Even with header guards, the second inclusion is skipped, so the
 * type the second header needed is still not defined yet.
 *
 * AUTOSAR SOLUTION
 * ================
 * Extract the types BOTH modules need into a third header that
 * neither module owns. Both modules include this common header.
 * Neither module includes the other. The cycle is broken.
 *
 *   Sensor.h      -> includes Circ_CommonTypes.h  (not Actuator.h)
 *   Actuator.h    -> includes Circ_CommonTypes.h  (not Sensor.h)
 *   main.c        -> includes Sensor.h + Actuator.h (order no longer matters)
 *
 * AUTOSAR names these "*_GeneralTypes.h":
 *   Can_GeneralTypes.h, Com_GeneralTypes.h, Pdu_GeneralTypes.h etc.
 */

#ifndef CIRC_COMMON_TYPES_H
#define CIRC_COMMON_TYPES_H

#include "Platform_Types.h"
#include "Std_Types.h"

/* Shared measurement type - both Sensor and Actuator need this */
typedef uint16 Sensor_ValueType;     /* 0..4095  (12-bit ADC result)  */
typedef uint16 Actuator_CmdType;     /* 0..1000  (0.0% .. 100.0%)     */
typedef uint8  ModuleIdType;         /* Module identifier              */

/* Shared event record - passed between sensor and actuator modules */
typedef struct {
    ModuleIdType  SourceModule;
    uint8         EventCode;
    Sensor_ValueType Payload;
} SharedEventType;

/* Module IDs */
#define SENSOR_MODULE_ID    ((ModuleIdType)0x01u)
#define ACTUATOR_MODULE_ID  ((ModuleIdType)0x02u)

/* Event codes */
#define EVENT_THRESHOLD_HI  ((uint8)0x10u)
#define EVENT_THRESHOLD_LO  ((uint8)0x11u)
#define EVENT_FAULT         ((uint8)0xFFu)

#endif /* CIRC_COMMON_TYPES_H */
