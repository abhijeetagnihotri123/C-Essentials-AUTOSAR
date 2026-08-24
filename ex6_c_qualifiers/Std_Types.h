/**
 * @file Std_Types.h
 * @brief AUTOSAR Standard Types
 * 
 * This file defines the standard return type used across ALL
 * AUTOSAR modules. Having a single, consistent return type
 * makes error handling predictable and readable.
 * 
 * PROBLEM being solved:
 *   - Functions returning 'int' have unclear meaning
 *   - Some functions return 0 for success, others return 1
 *   - Error codes vary wildly between modules
 *   - Magic numbers everywhere: return -1, return 0, return 2
 * 
 * SOLUTION:
 *   - Std_ReturnType used by EVERY AUTOSAR function
 *   - E_OK = success (always 0)
 *   - E_NOT_OK = failure (always 1)
 *   - Module-specific extended error codes (0x02-0x3F)
 */

#ifndef STD_TYPES_H
#define STD_TYPES_H

#include "Platform_Types.h"

/**
 * @brief Standard return type - used by ALL AUTOSAR APIs
 * 
 * Having one standard return type means every function in the
 * entire system returns the same thing. No more guessing!
 */
typedef uint8 Std_ReturnType;

/**
 * @brief Standard return values
 * 
 * These are defined by AUTOSAR specification.
 * NEVER use magic numbers - always use these constants.
 */
#define E_OK        ((Std_ReturnType)0x00)  /* Operation succeeded */
#define E_NOT_OK    ((Std_ReturnType)0x01)  /* Operation failed */

/**
 * @brief Version info type - used by GetVersionInfo() APIs
 */
typedef struct {
    uint16 vendorID;
    uint16 moduleID;
    uint8  sw_major_version;
    uint8  sw_minor_version;
    uint8  sw_patch_version;
} Std_VersionInfoType;

/* Standard logical states */
#define STD_HIGH    0x01    /* Physical high (e.g., 5V) */
#define STD_LOW     0x00    /* Physical low (e.g., 0V) */

#define STD_ACTIVE  0x01    /* Logical active state */
#define STD_IDLE    0x00    /* Logical idle state */

#define STD_ON      0x01
#define STD_OFF     0x00

#endif /* STD_TYPES_H */
