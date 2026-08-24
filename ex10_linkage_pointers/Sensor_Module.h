/**
 * @file Sensor_Module.h
 * @brief Sensor module public interface
 *
 * LINKAGE RULES DEMONSTRATED:
 *   - External linkage: Sensor_RawValue, Sensor_GetValue() - declared here
 *     and visible to any file that includes this header.
 *   - Internal linkage: Sensor_FilterState, Sensor_SampleCount() -
 *     declared 'static' in Sensor_Module.c, NOT declared here.
 *     Other modules cannot access them at all.
 *
 * CIRCULAR DEP RULE:
 *   This header includes Circ_CommonTypes.h to get Sensor_ValueType.
 *   It does NOT include Actuator_Module.h.
 *   Actuator_Module.h also includes Circ_CommonTypes.h but NOT this file.
 *   Result: no cycle.
 */

#ifndef SENSOR_MODULE_H
#define SENSOR_MODULE_H

#include "Circ_CommonTypes.h"   /* gets Sensor_ValueType - no cycle */

/* ===== External-linkage variables (defined in Sensor_Module.c) =====
 * Declared here with 'extern' so any translation unit can use them.
 * The actual storage is in Sensor_Module.c (no 'extern' there).      */
extern Sensor_ValueType Sensor_RawValue;       /* latest ADC reading  */
extern Sensor_ValueType Sensor_FilteredValue;  /* after software filter*/
extern uint8            Sensor_FaultFlag;      /* 1 if out of range   */

/* ===== Public API ===== */
extern Std_ReturnType   Sensor_Init(void);
extern Sensor_ValueType Sensor_GetValue(void);
extern Std_ReturnType   Sensor_SetThreshold(Sensor_ValueType hi,
                                             Sensor_ValueType lo);
extern void             Sensor_MainFunction(void);

#endif /* SENSOR_MODULE_H */
