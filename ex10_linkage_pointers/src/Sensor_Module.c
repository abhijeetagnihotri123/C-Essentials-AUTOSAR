/**
 * @file Sensor_Module.c
 * @brief Sensor module implementation
 *
 * LINKAGE DEMONSTRATION:
 *
 *   EXTERNAL LINKAGE (no 'static'):
 *     Sensor_RawValue, Sensor_FilteredValue, Sensor_FaultFlag
 *     -> declared 'extern' in Sensor_Module.h
 *     -> visible and accessible to ALL other files
 *     -> appear as 'g' (global) symbols in objdump -t
 *
 *   INTERNAL LINKAGE ('static' at file scope):
 *     Sensor_HiThreshold, Sensor_LoThreshold, Sensor_SampleCount
 *     -> NOT declared in Sensor_Module.h
 *     -> INVISIBLE to other translation units
 *     -> appear as 'l' (local) symbols in objdump -t
 *     -> other files cannot even get their address
 *
 *   STATIC LOCAL (function scope):
 *     call_count inside Sensor_MainFunction()
 *     -> survives across function calls
 *     -> visible ONLY inside that one function
 */

#include "../Sensor_Module.h"

/* ============================================================
   EXTERNAL LINKAGE - defined here, declared extern in .h
   These are the module's "public state".
   ============================================================ */
Sensor_ValueType Sensor_RawValue      = 0u;
Sensor_ValueType Sensor_FilteredValue = 0u;
uint8            Sensor_FaultFlag     = 0u;

/* ============================================================
   INTERNAL LINKAGE - 'static': invisible outside this file.
   These are the module's "private state".
   Other modules cannot access these even with 'extern'.
   ============================================================ */
static Sensor_ValueType Sensor_HiThreshold  = 3800u; /* ~93% of 4095 */
static Sensor_ValueType Sensor_LoThreshold  = 200u;  /* ~5%  of 4095 */
static uint32           Sensor_SampleCount  = 0u;
static uint32           Sensor_FilterState  = 0u;    /* IIR accumulator*/
static boolean          Sensor_Initialized  = FALSE;

/* INTERNAL LINKAGE function - private helper, not in .h */
static Sensor_ValueType Sensor_ApplyFilter(Sensor_ValueType raw)
{
    /* Simple IIR: output = (3*prev + raw) / 4 */
    Sensor_FilterState = (3u * Sensor_FilterState + (uint32)raw) >> 2u;
    return (Sensor_ValueType)Sensor_FilterState;
}

static void Sensor_CheckThresholds(void)
{
    if (Sensor_FilteredValue > Sensor_HiThreshold) {
        Sensor_FaultFlag = 1u;
    } else if (Sensor_FilteredValue < Sensor_LoThreshold) {
        Sensor_FaultFlag = 2u;
    } else {
        Sensor_FaultFlag = 0u;
    }
}

/* ============================================================
   PUBLIC API - implementations of functions declared in .h
   ============================================================ */

Std_ReturnType Sensor_Init(void)
{
    Sensor_RawValue      = 0u;
    Sensor_FilteredValue = 0u;
    Sensor_FaultFlag     = 0u;
    Sensor_SampleCount   = 0u;
    Sensor_FilterState   = 0u;
    Sensor_Initialized   = TRUE;
    return E_OK;
}

Sensor_ValueType Sensor_GetValue(void)
{
    if (Sensor_Initialized == FALSE) {
        return 0u;
    }
    return Sensor_FilteredValue;
}

Std_ReturnType Sensor_SetThreshold(Sensor_ValueType hi, Sensor_ValueType lo)
{
    if (hi <= lo) {
        return E_NOT_OK;
    }
    Sensor_HiThreshold = hi;
    Sensor_LoThreshold = lo;
    return E_OK;
}

void Sensor_MainFunction(void)
{
    /* STATIC LOCAL: persists across every periodic call */
    static uint8 call_count = 0u;
    call_count++;

    /* Simulate ADC reading (increments each call for demo) */
    Sensor_RawValue = (Sensor_ValueType)(500u + (uint16)(call_count * 300u));
    if (Sensor_RawValue > 4095u) { Sensor_RawValue = 4095u; }

    Sensor_FilteredValue = Sensor_ApplyFilter(Sensor_RawValue);
    Sensor_CheckThresholds();
    Sensor_SampleCount++;
}
