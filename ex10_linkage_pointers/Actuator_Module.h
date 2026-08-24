/**
 * @file Actuator_Module.h
 * @brief Actuator module public interface
 *
 * Uses Circ_CommonTypes.h instead of including Sensor_Module.h.
 * This is the fix for the circular dependency.
 */

#ifndef ACTUATOR_MODULE_H
#define ACTUATOR_MODULE_H

#include "Circ_CommonTypes.h"   /* gets Actuator_CmdType - no cycle */

/* ===== External-linkage variables (defined in Actuator_Module.c) === */
extern Actuator_CmdType Actuator_CurrentCmd;    /* last command received */
extern uint8            Actuator_State;         /* 0=off, 1=on, 2=fault  */

/* ===== Public API ===== */
extern Std_ReturnType Actuator_Init(void);
extern Std_ReturnType Actuator_SetCommand(Actuator_CmdType cmd);
extern void           Actuator_MainFunction(void);

#endif /* ACTUATOR_MODULE_H */
