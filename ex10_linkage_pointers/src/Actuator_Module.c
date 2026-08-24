/**
 * @file Actuator_Module.c
 * @brief Actuator module implementation
 *
 * LINKAGE DEMONSTRATION (cross-module):
 *
 *   This module ACCESS Sensor_Module's EXTERNAL linkage variable
 *   'Sensor_RawValue' directly (via the extern in Sensor_Module.h).
 *
 *   It CANNOT access Sensor_Module's INTERNAL linkage variables:
 *   'Sensor_HiThreshold', 'Sensor_FilterState', 'Sensor_SampleCount'
 *   These are 'static' in Sensor_Module.c and are invisible here.
 *   Attempting to declare 'extern uint32 Sensor_SampleCount;' here
 *   would LINK-fail ("undefined reference to Sensor_SampleCount")
 *   because the linker exported symbol doesn't exist for static vars.
 */

#include "../Actuator_Module.h"
#include "../Sensor_Module.h"   /* For Sensor_RawValue (external linkage) */

/* ============================================================
   EXTERNAL LINKAGE - public state
   ============================================================ */
Actuator_CmdType Actuator_CurrentCmd = 0u;
uint8            Actuator_State      = 0u;   /* 0=off 1=on 2=fault */

/* ============================================================
   INTERNAL LINKAGE - private state
   ============================================================ */
static uint32 Actuator_CmdHistory[4]  = { 0u, 0u, 0u, 0u };
static uint8  Actuator_HistoryIdx     = 0u;
static uint32 Actuator_TotalCmds      = 0u;
static boolean Actuator_Initialized   = FALSE;

/* Private helper */
static void Actuator_RecordHistory(Actuator_CmdType cmd)
{
    Actuator_CmdHistory[Actuator_HistoryIdx & 0x03u] = cmd;
    Actuator_HistoryIdx++;
    Actuator_TotalCmds++;
}

/* ============================================================
   PUBLIC API
   ============================================================ */

Std_ReturnType Actuator_Init(void)
{
    uint8 i;
    Actuator_CurrentCmd  = 0u;
    Actuator_State       = 0u;
    Actuator_HistoryIdx  = 0u;
    Actuator_TotalCmds   = 0u;
    Actuator_Initialized = TRUE;

    for (i = 0u; i < 4u; i++) {
        Actuator_CmdHistory[i] = 0u;
    }
    return E_OK;
}

Std_ReturnType Actuator_SetCommand(Actuator_CmdType cmd)
{
    if (Actuator_Initialized == FALSE) {
        return E_NOT_OK;
    }
    if (cmd > 1000u) {
        Actuator_State = 2u;  /* fault */
        return E_NOT_OK;
    }

    Actuator_CurrentCmd = cmd;
    Actuator_State      = (cmd > 0u) ? 1u : 0u;
    Actuator_RecordHistory(cmd);
    return E_OK;
}

void Actuator_MainFunction(void)
{
    /* Cross-module access: reads Sensor_RawValue (external linkage).
       This works because Sensor_RawValue has external linkage.
       Reading Sensor_SampleCount would fail - it has internal linkage. */
    if (Sensor_RawValue > 3000u) {
        /* High sensor reading -> reduce actuator output */
        (void)Actuator_SetCommand(200u);
    } else if (Sensor_RawValue > 1500u) {
        (void)Actuator_SetCommand(500u);
    } else {
        (void)Actuator_SetCommand(800u);
    }
}
