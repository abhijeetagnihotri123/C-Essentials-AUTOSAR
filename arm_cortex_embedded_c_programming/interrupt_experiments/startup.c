#include <stdint.h>

/*

In linker script ENTRY command is used to specify the entry point of the program. The entry point is the address where the program starts executing after a reset or power-on. In this case, the entry point is set to the reset_handler function, which is defined in the startup.c file.
Mostly the entry point is set to the reset_handler function because it is responsible for initializing the system and preparing it for execution. The reset_handler function typically performs tasks such as setting up the stack pointer, initializing data sections, and calling the main function of the program.
*/

extern int main(void); // Forward declaration of main function

extern uint32_t _sidata;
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
void HardFault_Handler(void); 
void MemManage_Handler(void);
void BusFault_Handler(void);
void UsageFault_Handler(void);
void SVC_Handler(void);
void DebugMon_Handler(void) __attribute__((weak , alias("default_handler")));
void PendSV_Handler(void) __attribute__((weak , alias("default_handler")));
void SysTick_Handler(void) __attribute__((weak , alias("default_handler")));
void TIM2_IRQHandler(void);
void I2C_EV_IRQHandler(void);
void USART3_IRQHandler(void);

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
    0, // WWDG
    0, // PVD
    0, // TAMP_STAMP
    0, // RTC_WKUP
    0, // FLASH
    0, // RCC
    0, // EXTI0
    0, // EXTI1
    0, // EXTI2
    0, // EXTI3
    0, // EXTI4
    0, // DMA1_Stream0
    0, // DMA1_Stream1
    0, // DMA1_Stream2
    0, // DMA1_Stream3
    0, // DMA1_Stream4
    0, // DMA1_Stream5
    0, // DMA1_Stream6
    0, // ADC
    0, // CAN1_TX
    0, // CAN1_RX0
    0, // CAN1_RX1
    0, // CAN1_SCE
    0, // EXTI9_5
    0, // TIM1_BRK_TIM9
    0, // TIM1_UP_TIM10
    0, // TIM1_TRG_COM_TIM11
    0, // TIM1_CC
    (uint32_t)&TIM2_IRQHandler, // TIM2
    0, // TIM3
    0, // TIM4
    (uint32_t)&I2C_EV_IRQHandler, // I2C1 event
    0, // I2C1 error
    0, // I2C2 event
    0, // I2C2 error
    0, // SPI1
    0, // SPI2
    0, // USART1
    0, // USART2
    (uint32_t)&USART3_IRQHandler, // USART3
};



void default_handler(void){
    //will implement the default handler code here
    while(1);
}

void reset_handler(void){

    // copy from flash to SRAM
    // Implement the code to copy data from flash to SRAM here
    // call main function and boot the application

    uint8_t *pSrc = (uint8_t *)&_sidata; // Source address in flash
    uint8_t *pDest_start = (uint8_t *)&_sdata; // Destination start address in SRAM
    uint8_t *pDest_end = (uint8_t *)&_edata; // Destination end address in SRAM

    while(pDest_start < pDest_end){
        *pDest_start++ = *pSrc++;
    }

    pDest_start = (uint8_t *)&_sbss;
    pDest_end = (uint8_t *)&_ebss;

    while(pDest_start < pDest_end){
        *pDest_start++ = 0;
    }

    main();

    while(1){
        __asm volatile("nop");
    }

}

__attribute__((naked)) void SVC_Handler(void) {
    // Implement the SVC handler code here
    __asm volatile("MRS r0, MSP"); // Move Main Stack Pointer to r0
    __asm volatile("B SVC_Handler_c"); // Branch to the C handler function
}

void SVC_Handler_c(uint32_t *stack_frame) {
    // Implement the SVC handler code here
    uint8_t *pReturnAddress = (uint8_t *)stack_frame[6]; // Return address is stored in the 7th element of the stack frame
    pReturnAddress -= 2; // Adjust the return address to point to the SVC instruction

    uint8_t svc_number = *(pReturnAddress); // Read the SVC number from the instruction

    svc_number += 4;

    stack_frame[0] = svc_number; // Modify the return value in the stack frame
}

void TIM2_IRQHandler(void) {
}

void I2C_EV_IRQHandler(void) {
}

void USART3_IRQHandler(void) {
}

void HardFault_Handler(void) {
    while(1) {
        // Stay here to indicate a hard fault has occurred
    }
}

void MemManage_Handler(void) {
    while(1) {
        // Stay here to indicate a memory management fault has occurred
    }
}

void BusFault_Handler(void) {
    while(1) {
        // Stay here to indicate a bus fault has occurred
    }
}

__attribute__((naked)) void UsageFault_Handler(void) {
    __asm volatile("MRS r0, MSP"); // Move Main Stack Pointer to r0
    __asm volatile("B UsageFault_Handler_c"); // Branch to the C handler function
}

void UsageFault_Handler_c(uint32_t *stack_frame) {
    
    
    while(1) {
        // Stay here to indicate a usage fault has occurred
    }

}