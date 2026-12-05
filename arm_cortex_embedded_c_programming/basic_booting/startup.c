#include <stdint.h>

/*

In linker script ENTRY command is used to specify the entry point of the program. The entry point is the address where the program starts executing after a reset or power-on. In this case, the entry point is set to the reset_handler function, which is defined in the startup.c file.
Mostly the entry point is set to the reset_handler function because it is responsible for initializing the system and preparing it for execution. The reset_handler function typically performs tasks such as setting up the stack pointer, initializing data sections, and calling the main function of the program.
*/

extern int main(void); // Forward declaration of main function

extern uint32_t _etext; // End of text section (in flash)
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;
extern uint32_t __stack_start__;

#define SRAM_START 0x20000000
#define SRAM_SIZE  (128 * 1024) // 128 KB
#define SRAM_END   ((SRAM_START) + (SRAM_SIZE)) 

#define STACK_START SRAM_END

void default_handler(void) __attribute__((section(".random")));

void reset_handler(void) __attribute__((section(".random")));
void NMI_Handler(void) __attribute__((weak , alias("default_handler")));
void HardFault_Handler(void) __attribute__((weak , alias("default_handler")));
void MemManage_Handler(void) __attribute__((weak , alias("default_handler")));
void BusFault_Handler(void) __attribute__((weak , alias("default_handler")));
void UsageFault_Handler(void) __attribute__((weak , alias("default_handler")));
void SVC_Handler(void) __attribute__((weak , alias("default_handler")));
void DebugMon_Handler(void) __attribute__((weak , alias("default_handler")));
void PendSV_Handler(void) __attribute__((weak , alias("default_handler")));
void SysTick_Handler(void) __attribute__((weak , alias("default_handler")));

uint32_t vector_table[] __attribute__((section(".isr_vector"))) = {
    (uint32_t)&__stack_start__, // Initial Stack Pointer
    (uint32_t)&reset_handler, // Reset Handler
    (uint32_t)&NMI_Handler, // NMI Handler
    (uint32_t)&HardFault_Handler, // Hard Fault Handler
    (uint32_t)&MemManage_Handler, // Memory Management Fault Handler
    (uint32_t)&BusFault_Handler, // Bus Fault Handler
    (uint32_t)&UsageFault_Handler, // Usage Fault Handler
    0, // Reserved
    0, // Reserved
    0, // Reserved
    0, // Reserved
    (uint32_t)&SVC_Handler, // SVCall Handler
    (uint32_t)&DebugMon_Handler, // Debug Monitor Handler
    0, // Reserved
    (uint32_t)&PendSV_Handler, // PendSV Handler
    (uint32_t)&SysTick_Handler, // SysTick Handler
};

void default_handler(void){
    //will implement the default handler code here
    while(1);
}

void reset_handler(void){

    // copy from flash to SRAM
    // Implement the code to copy data from flash to SRAM here
    // call main function and boot the application

    uint8_t *pSrc = (uint8_t *)&_etext; // Source address in flash
    uint8_t *pDest_start = (uint8_t *)&_sdata; // Destination start address in SRAM
    uint8_t *pDest_end = (uint8_t *)&_edata; // Destination end address in SRAM

    while(pDest_start < pDest_end){
        *pDest_start++ = *pSrc++;
    }

    *pDest_start = (uint8_t*)&_ebss; // Destination start address in SRAM
    *pDest_end = (uint8_t*)&_sbss; // Destination end address

    while(pDest_start < pDest_end){
        *pDest_start++ = 0;
    }

    main();

    while(1){
        __asm volatile("nop");
    }

}