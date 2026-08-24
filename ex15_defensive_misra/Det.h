/**
 * @file Det.h
 * @brief Development Error Tracer (simplified AUTOSAR DET)
 *
 * In AUTOSAR, every defensive check that fails calls Det_ReportError().
 * This provides a centralised record of all parameter violations detected
 * during development. In production builds it compiles away (STD_OFF).
 *
 * MISRA C:2012 Rule 17.2 - Functions shall not call themselves, directly
 * or indirectly. Det_ReportError must never call any module that calls Det.
 */

#ifndef DET_H
#define DET_H

#include "Platform_Types.h"
#include "Std_Types.h"

/* DET configuration */
#define DET_ENABLED   STD_ON

/* DET record - one entry per reported error */
typedef struct {
    uint16 ModuleId;
    uint8  InstanceId;
    uint8  ApiId;
    uint8  ErrorId;
} Det_ErrorRecordType;

/* Storage for last N DET errors */
#define DET_MAX_RECORDS  8u

extern Det_ErrorRecordType  g_det_records[DET_MAX_RECORDS];
extern uint8                g_det_record_count;

/*
 * NOTE: macro parameter names (mod_id, inst_id, api_id, err_id) are
 * intentionally different from the struct field names (ModuleId, ApiId ...).
 * If they shared names the preprocessor would replace '.ApiId' on the
 * left-hand side of the assignment, producing '.0x01u' - a syntax error.
 */
#if (DET_ENABLED == STD_ON)
    #define Det_ReportError(mod_id, inst_id, api_id, err_id)           \
        do {                                                             \
            if (g_det_record_count < DET_MAX_RECORDS) {                 \
                g_det_records[g_det_record_count].ModuleId   = (mod_id);   \
                g_det_records[g_det_record_count].InstanceId = (inst_id);  \
                g_det_records[g_det_record_count].ApiId      = (api_id);   \
                g_det_records[g_det_record_count].ErrorId    = (err_id);   \
                g_det_record_count++;                                    \
            }                                                            \
        } while (0)
#else
    #define Det_ReportError(mod_id, inst_id, api_id, err_id)  ((void)0)
#endif

/* Common DET error IDs */
#define DET_E_PARAM_POINTER   0x01u   /* NULL pointer passed          */
#define DET_E_PARAM_VALUE     0x02u   /* Value out of valid range      */
#define DET_E_PARAM_LENGTH    0x03u   /* Length zero or exceeds max    */
#define DET_E_UNINIT          0x04u   /* Module not initialised        */
#define DET_E_OVERFLOW        0x05u   /* Integer overflow detected     */
#define DET_E_BOUNDS          0x06u   /* Array index out of bounds     */
#define DET_E_SEQUENCE        0x07u   /* Wrong API call sequence       */

/* Module IDs used in this exercise */
#define MODULE_ID_DEFENSIVE   0x01u
#define MODULE_ID_MISRA       0x02u
#define MODULE_ID_OVERFLOW    0x03u
#define MODULE_ID_SWITCH      0x04u
#define MODULE_ID_ARRAY       0x05u

#endif /* DET_H */
