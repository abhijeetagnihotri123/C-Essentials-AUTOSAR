/* ================= CODE ================= */
#ifdef APPL_START_SEC_CODE
#undef APPL_START_SEC_CODE
#define APPL_CODE __attribute__((section(".appl_code")))
#endif

#ifdef APPL_STOP_SEC_CODE
#undef APPL_STOP_SEC_CODE
#undef APPL_CODE
#endif


/* ================= FAST CODE ================= */
#ifdef APPL_START_SEC_CODE_FAST
#undef APPL_START_SEC_CODE_FAST
#define APPL_CODE_FAST __attribute__((section(".appl_code_fast")))
#endif

#ifdef APPL_STOP_SEC_CODE_FAST
#undef APPL_STOP_SEC_CODE_FAST
#undef APPL_CODE_FAST
#endif


/* ================= VAR ================= */
#ifdef APPL_START_SEC_VAR_CLEARED_UNSPECIFIED
#undef APPL_START_SEC_VAR_CLEARED_UNSPECIFIED
#define APPL_VAR __attribute__((section(".appl_bss")))
#endif

#ifdef APPL_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#undef APPL_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#undef APPL_VAR
#endif


/* ================= CONST ================= */
#ifdef APPL_START_SEC_CONST_UNSPECIFIED
#undef APPL_START_SEC_CONST_UNSPECIFIED
#define APPL_CONST __attribute__((section(".appl_const")))
#endif

#ifdef APPL_STOP_SEC_CONST_UNSPECIFIED
#undef APPL_STOP_SEC_CONST_UNSPECIFIED
#undef APPL_CONST
#endif
