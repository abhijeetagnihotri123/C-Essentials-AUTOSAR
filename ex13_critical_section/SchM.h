/**
 * @file SchM.h
 * @brief AUTOSAR Schedule Manager - Critical Section API
 *
 * In AUTOSAR, the Schedule Manager (SchM) owns all critical sections.
 * Drivers and BSW modules NEVER call __asm("cpsid i") directly.
 * Instead they call:
 *
 *   SchM_Enter_<Module>_<ExclusiveArea>()
 *   SchM_Exit_<Module>_<ExclusiveArea>()
 *
 * Benefits:
 *   1. The OS (or bare-metal stub) can implement these however it likes
 *      (interrupt disable, spinlock, mutex) without touching driver code.
 *   2. Code is portable across AUTOSAR OS and bare-metal environments.
 *   3. Static analysis tools can track exclusive area entry/exit pairs.
 *   4. Nesting is handled correctly: save PRIMASK on enter, restore on exit
 *      (NOT a simple enable — restores the previous interrupt state).
 *
 * IMPLEMENTATION NOTE (bare-metal ARM Cortex-M3):
 *   We use PRIMASK register:
 *     bit 0 = 1  ->  all maskable interrupts disabled
 *     bit 0 = 0  ->  interrupts enabled (normal operation)
 *
 *   MRS  reads  PRIMASK into a general-purpose register
 *   MSR  writes a general-purpose register into PRIMASK
 *   CPSID i  sets   PRIMASK bit 0 (disable)
 *   CPSIE i  clears PRIMASK bit 0 (enable)
 *
 * NESTING RULE:
 *   WRONG:  cpsid i ... cpsie i   (always enables, even if caller had disabled)
 *   RIGHT:  save = PRIMASK; cpsid i ... PRIMASK = save
 */

#ifndef SCHM_H
#define SCHM_H

#include "Platform_Types.h"
#include "Std_Types.h"

/* ============================================================
   Core PRIMASK save/restore primitives
   (ARM Cortex-M3 specific)
   ============================================================ */

/**
 * @brief Read the current PRIMASK value
 * @return 0 if interrupts enabled, 1 if interrupts disabled
 */
static inline uint32 SchM_ReadPrimask(void)
{
    uint32 primask;
    __asm volatile("mrs %0, primask" : "=r"(primask) : : "memory");
    return primask;
}

/**
 * @brief Write a value back to PRIMASK
 * @param primask Previously saved value from SchM_ReadPrimask()
 */
static inline void SchM_WritePrimask(uint32 primask)
{
    __asm volatile("msr primask, %0" : : "r"(primask) : "memory");
}

/**
 * @brief Disable all maskable interrupts (enter critical section)
 * @return Saved PRIMASK — MUST be passed to SchM_ExitCritical()
 *
 * Always save the return value. If interrupts were already disabled
 * before this call (nested section), the save/restore pair ensures
 * they stay disabled until the outermost exit.
 */
static inline uint32 SchM_EnterCritical(void)
{
    uint32 saved = SchM_ReadPrimask();
    __asm volatile("cpsid i" : : : "memory");
    return saved;
}

/**
 * @brief Restore interrupt state (exit critical section)
 * @param saved Value returned by the matching SchM_EnterCritical()
 *
 * Restores to whatever state was active before the matching Enter.
 * If interrupts were disabled before Enter (nested), they stay disabled.
 * If they were enabled before Enter, they become enabled again.
 */
static inline void SchM_ExitCritical(uint32 saved)
{
    SchM_WritePrimask(saved);
}

/* ============================================================
   AUTOSAR-style module exclusive area macros
   Naming convention:
     SchM_Enter_<ModuleName>_<ExclusiveAreaName>()
     SchM_Exit_<ModuleName>_<ExclusiveAreaName>()
   ============================================================ */

/* CAN module exclusive areas */
#define SchM_Enter_Can_TX_BUFFER_AREA()     \
    do {                                    \
        can_tx_saved_primask =              \
            SchM_EnterCritical();           \
    } while (0)

#define SchM_Exit_Can_TX_BUFFER_AREA()      \
    do {                                    \
        SchM_ExitCritical(                  \
            can_tx_saved_primask);          \
    } while (0)

#define SchM_Enter_Can_RX_BUFFER_AREA()     \
    do {                                    \
        can_rx_saved_primask =              \
            SchM_EnterCritical();           \
    } while (0)

#define SchM_Exit_Can_RX_BUFFER_AREA()      \
    do {                                    \
        SchM_ExitCritical(                  \
            can_rx_saved_primask);          \
    } while (0)

/* ADC module exclusive area */
#define SchM_Enter_Adc_RESULT_AREA()        \
    do {                                    \
        adc_saved_primask =                 \
            SchM_EnterCritical();           \
    } while (0)

#define SchM_Exit_Adc_RESULT_AREA()         \
    do {                                    \
        SchM_ExitCritical(                  \
            adc_saved_primask);             \
    } while (0)

/* Generic exclusive area (for demo use) */
#define SchM_Enter_Demo_SHARED_RESOURCE()   \
    do {                                    \
        demo_saved_primask =                \
            SchM_EnterCritical();           \
    } while (0)

#define SchM_Exit_Demo_SHARED_RESOURCE()    \
    do {                                    \
        SchM_ExitCritical(                  \
            demo_saved_primask);            \
    } while (0)

/* ============================================================
   Saved PRIMASK storage variables
   One per exclusive area - declared here, defined in demo .c
   ============================================================ */
extern uint32 can_tx_saved_primask;
extern uint32 can_rx_saved_primask;
extern uint32 adc_saved_primask;
extern uint32 demo_saved_primask;

#endif /* SCHM_H */
