/**
 * @file Std_Types.h
 * @brief AUTOSAR standard type definitions
 * 
 * This file provides the standard AUTOSAR type system that ensures:
 * 1. Platform independence
 * 2. Clear intent and range
 * 3. Type safety
 * 4. Standard return codes
 * 
 * Based on AUTOSAR Standard R4.4.0
 */

#ifndef STD_TYPES_H
#define STD_TYPES_H

/* Include platform-specific types */
#include "Platform_Types.h"

/**
 * @brief Standard AUTOSAR return type
 * 
 * All AUTOSAR API functions should return this type to indicate
 * success or failure in a standardized way.
 */
typedef uint8 Std_ReturnType;

/**
 * @brief Standard return values
 */
#define E_OK        ((Std_ReturnType)0x00u)    /**< Function succeeded */
#define E_NOT_OK    ((Std_ReturnType)0x01u)    /**< Function failed */

/**
 * @brief Standard version info type
 * 
 * Used by GetVersionInfo APIs across all AUTOSAR modules.
 */
typedef struct {
    uint16 vendorID;         /**< Vendor ID */
    uint16 moduleID;         /**< Module ID */
    uint8  sw_major_version; /**< Software major version */
    uint8  sw_minor_version; /**< Software minor version */
    uint8  sw_patch_version; /**< Software patch version */
} Std_VersionInfoType;

/**
 * @brief Standard transformation properties
 */
typedef uint8 Std_TransformerForwardCode;
typedef uint8 Std_TransformerInverseCode;
typedef uint8 Std_TransformerClass;

/* Error codes for extended error handling */
#define STD_E_PARAM_POINTER    ((Std_ReturnType)0x10u)  /**< Invalid pointer parameter */
#define STD_E_PARAM_ID         ((Std_ReturnType)0x11u)  /**< Invalid ID parameter */
#define STD_E_PARAM_VALUE      ((Std_ReturnType)0x12u)  /**< Invalid value parameter */
#define STD_E_UNINIT          ((Std_ReturnType)0x20u)  /**< Module not initialized */
#define STD_E_INIT_FAILED     ((Std_ReturnType)0x21u)  /**< Initialization failed */

/* AUTOSAR standard macros */
#ifndef TRUE
#define TRUE    ((boolean)1u)
#endif

#ifndef FALSE  
#define FALSE   ((boolean)0u)
#endif

#ifndef NULL_PTR
#define NULL_PTR ((void *)0)
#endif

/* Standard bit manipulation macros */
#define STD_HIGH    1u    /**< Physical state 5V or 3.3V */
#define STD_LOW     0u    /**< Physical state 0V */

#define STD_ACTIVE  1u    /**< Logical state active */
#define STD_IDLE    0u    /**< Logical state idle */

#define STD_ON      1u    /**< Standard ON state */
#define STD_OFF     0u    /**< Standard OFF state */

#endif /* STD_TYPES_H */
