#include <stdint.h>
#include "Compiler.h"

/* ================= UART0 REGISTERS ================= */
#define UART0_DR   (*((volatile uint32_t *)0x4000C000))
#define UART0_FR   (*((volatile uint32_t *)0x4000C018))

#define UART_FR_TXFF 0x20

void uart_send_char(char c)
{
    while (UART0_FR & UART_FR_TXFF);  // wait if TX FIFO full
    UART0_DR = c;
}

void uart_print(const char *s)
{
    while (*s)
    {
        uart_send_char(*s++);
    }
}

/* ================= CODE IN FLASH ================= */
#define APPL_START_SEC_CODE
#include "MemMap.h"


FUNC(void, APPL_CODE) normal_function(void)
{
    uart_print("Normal function in FLASH\r\n");
}

#define APPL_STOP_SEC_CODE
#include "MemMap.h"

/* ================= FAST CODE IN RAM ================= */
#define APPL_START_SEC_CODE_FAST
#include "MemMap.h"

FUNC(void, APPL_CODE_FAST) fast_function(void)
{
    uart_print("Fast function in RAM\r\n");
}

#define APPL_STOP_SEC_CODE_FAST
#include "MemMap.h"

/* ================= VAR ================= */
#define APPL_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

VAR(uint32_t, APPL_VAR) counter;

#define APPL_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

/* ================= CONST ================= */
#define APPL_START_SEC_CONST_UNSPECIFIED
#include "MemMap.h"

CONST(uint32_t, APPL_CONST) config_value = 0xDEADBEEF;

#define APPL_STOP_SEC_CONST_UNSPECIFIED
#include "MemMap.h"

/* ================= MAIN ================= */

int main(void)
{
    uart_print("\r\nAUTOSAR MemMap Demo Running\r\n");

    normal_function();
    fast_function();

    counter++;

    while (1);
}
