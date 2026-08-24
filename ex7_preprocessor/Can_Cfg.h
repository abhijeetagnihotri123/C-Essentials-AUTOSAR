/**
 * @file Can_Cfg.h
 * @brief Configuration constants for the CAN module
 * 
 * This is a configuration header. It defines compile-time
 * constants that the main module header (Can.h) uses.
 * 
 * AUTOSAR pattern: Configuration headers MUST be included
 * before module headers that reference their values.
 * To make this robust, module headers (Can.h) include
 * their own Cfg headers — so user code doesn't have to
 * worry about order.
 */

#ifndef CAN_CFG_H     /* Guard: 'CAN_CFG_H' not yet defined */
#define CAN_CFG_H     /* Define it now so we won't re-enter */

#include "Std_Types.h"   /* We use STD_ON / STD_OFF below */

/* ---- Feature flags ---- */
#define CAN_DEV_ERROR_DETECT    STD_ON   /* Enable DET error reports */
#define CAN_VERSION_INFO_API    STD_ON   /* Provide GetVersionInfo() */

/* ---- Size limits ---- */
#define CAN_MAX_CHANNELS        ((uint8) 8u)
#define CAN_MAX_MESSAGES        ((uint8)32u)
#define CAN_TIMEOUT_MS          ((uint16)100u)

/* ---- Module identity (used in DET error reports) ---- */
#define CAN_MODULE_ID           ((uint16)80u)  /* AUTOSAR module ID */
#define CAN_VERSION_MAJOR       1u
#define CAN_VERSION_MINOR       2u

#endif /* CAN_CFG_H */
