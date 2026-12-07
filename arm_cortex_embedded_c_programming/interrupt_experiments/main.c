#include <stdint.h>
#include <stddef.h>

#define USART3_IRQN 39

#define IRQNO_TIM2 28
#define IRQNO_I2C1_EV 31

uint32_t *pNVIC_IPRBase = (uint32_t *)0xE000E400; // Base address of the Interrupt Priority Registers (IPR)
uint32_t *pNVIC_ISERBase = (uint32_t *)0xE000E100; // Base address of the Interrupt Set-Enable Registers (ISER)
uint32_t *pNVIC_ISPRBase = (uint32_t *)0xE000E200; // Base address of the Interrupt Set-Pending Registers (ISPR)

void configure_NVIC_priority(uint32_t irq_number , uint32_t priority_value) {

    // Find out IPR
    // Find out position in iprx
    uint32_t iprx = irq_number >> 2;

    uint32_t *ipr = pNVIC_IPRBase + iprx;

    uint32_t position = (irq_number & 0x3) << 3; // Each IPR register holds 4 priority fields, each 8 bits wide

    *ipr &= ~(0xFF << position); // Clear the existing priority bits for the specified IRQ
    *ipr |= (priority_value << position); // Set the new priority value (0

}

int main() {

#if 0 // Code saved for future reference

    uint32_t *pISR1 = (uint32_t *)0xE000E204; // Address of the Interrupt Set-Enable Register 1 (ISER1)
    *pISR1 |= (1 << (USART3_IRQN & (0x1F))); // Using bitwise OR for setting and bitwise AND for modulo operation to enable the USART3 interrupt in ISER1

    uint32_t *pNVIC_ISER1 = (uint32_t *)0xE000E104; // Address of the Interrupt Set-Enable Register 1 (ISER1)
    *pNVIC_ISER1 |= (1 << (USART3_IRQN & 0x1F)); // Enable USART3 interrupt in NVIC

#endif

#if 0 // Will experiment with NVIC registers for priority configuration for which irqs are already defined in the startup.c file


// Step1 configure priority for TIM2 and I2C1 interrupts
    configure_NVIC_priority(IRQNO_TIM2 , 0x80); // Configure priority for TIM2 interrupt
    configure_NVIC_priority(IRQNO_I2C1_EV , 0x80); // Configure priority for I

// Step2 Pend TIM2 and I2C1 interrupts in NVIC

    *pNVIC_ISPRBase |= (1 << IRQNO_TIM2); // Set TIM2 interrupt as pending
    //Also both TIM2 and I2C1 will fit in the base address of ISPR0 register as they are less than 32. So we can use the base address of ISPR0 register to set the pending bit for both TIM2 and I2C1 interrupts.

// Step3 Enable the IRQ's in NVIC and check by GDB
    *pNVIC_ISERBase |= (1 << IRQNO_I2C1_EV); // Enable I2C1 event interrupt in NVIC
    *pNVIC_ISERBase |= (1 << IRQNO_TIM2); // Enable TIM2 interrupt in NVIC
    
#endif

#if 0 //Fault handling code using system handler control and state register (SHCSR) to enable the usage fault, bus fault and memory management fault

    //1. Enable all configurable exceptions like usage fault, etc
    
    uint32_t *pSHCSR = (uint32_t *)0xE000ED24; // Address of the System Handler Control and State Register (SHCSR)

    *pSHCSR |= (1 << 16); // Enable Usage Fault
    *pSHCSR |= (1 << 17); // Enable Bus Fault
    *pSHCSR |= (1 << 18); // Enable Memory Management Fault

    //2. Lets force the processor to execute some undefined instruction to generate a usage fault. We can use the "udf" instruction in assembly to generate an undefined instruction exception.

    uint32_t *pSRAM = (uint32_t *)0x20000000; // Address of SRAM
    *pSRAM = 0xFFFFFFFF; // invalid opcode to generate a usage fault

    void (*some_function)(void);
    some_function = (void *)((uint32_t)pSRAM + 1); // Point to the invalid opcode in SRAM also make sure T bit is set to 1 for Thumb mode execution
    some_function(); // Call the function to execute the invalid opcode and generate a usage fault

    //3. Analyze the fault
    

#endif

#if 1 //Testing SVC handler by triggering a software interrupt using the SVC instruction

    __asm volatile("svc #8"); // Trigger SVC with immediate value 0
    register uint32_t modified_svc_number __asm("r0"); // Read the modified SVC number from r0 register after returning from SVC handler

    /*
    or the above can also be done as below
    uint32_t modified_svc_number;
    __asm volatile("mov %0, r0" : "=r" (modified_s
    */

#endif

    return 0;
}



