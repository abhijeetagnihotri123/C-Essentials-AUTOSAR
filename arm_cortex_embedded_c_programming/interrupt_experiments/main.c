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

#if 1 //Fault handling code using system handler control and state register (SHCSR) to enable the usage fault, bus fault and memory management fault

    uint32_t *pSHCSR = (uint32_t *)0xE000ED24; // Address of the System Handler Control and State Register (SHCSR)
    


#endif

    return 0;
}



