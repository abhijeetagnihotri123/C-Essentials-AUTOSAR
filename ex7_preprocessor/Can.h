/**
 * @file Can.h
 * @brief CAN module public API header
 * 
 * Demonstrates:
 *   - Header guards (#ifndef / #define / #endif)
 *   - Include ORDER: platform types -> std types -> config -> API
 *   - Self-contained: pulls in its own dependencies (Can_Cfg.h)
 *     so callers don't have to worry about order
 *   - #if based conditional API (version info only if enabled)
 */

#ifndef CAN_H
#define CAN_H

/* ===== Include order matters! =====
 *
 * 1. Platform types FIRST    - everyone needs uint8, uint16, etc.
 * 2. Standard types NEXT     - Std_ReturnType builds on platform types
 * 3. Module config THEN      - CAN_MAX_CHANNELS uses uint8 cast above
 * 4. Module-specific types LAST
 *
 * If we included Can_Cfg.h BEFORE Std_Types.h, the STD_ON reference
 * inside Can_Cfg.h would fail to compile. That's why order matters.
 */
#include "Platform_Types.h"
#include "Std_Types.h"
#include "Can_Cfg.h"        /* Brings CAN_MAX_CHANNELS, CAN_MAX_MESSAGES */

/* Module types that USE the config values */
typedef struct {
    uint16  messageIds[CAN_MAX_MESSAGES];     /* CAN_MAX_MESSAGES from Can_Cfg.h */
    uint8   dataBuffers[CAN_MAX_CHANNELS][8]; /* CAN_MAX_CHANNELS from Can_Cfg.h */
    uint8   numActiveChannels;
} Can_StateType;

/* ===== Public API ===== */
extern Std_ReturnType Can_Init(void);
extern Std_ReturnType Can_Transmit(uint8 channel, uint16 id);

/* Conditional API - only compile in this function if feature is enabled */
#if (CAN_VERSION_INFO_API == STD_ON)
extern void Can_GetVersionInfo(uint8* major, uint8* minor);
#endif

/* Extern variable - defined in macro_demo.c for inspection */
extern Can_StateType can_state;

#endif /* CAN_H */
