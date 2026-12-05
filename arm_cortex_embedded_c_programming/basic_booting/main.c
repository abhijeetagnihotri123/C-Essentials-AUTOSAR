#include <stdint.h>
#include <stddef.h>
int a = 32;
int b;

void uart_putchar(char c){

    volatile uint32_t *uart_data = (uint32_t *)0x4000C000; // UART data register address
    *uart_data = (uint32_t)c; // Write character to UART data register

}

void uart_puts(const char *str){

    if(str == NULL){
        return; //Defensive programming - check for null pointer
    }
    while(*str != '\0'){
        uart_putchar(*str);
        str++;
    }
}

int main() {
    // Function implementation goes here
    //uart_puts("Hello, UART!\n");
#if 0
    __asm volatile("LDR R1, =#0x20001000");
    __asm volatile("MOV R0, #4");
    __asm volatile("STR R0, [R1]");

    __asm volatile("LDR R2, =#0x20001004");
    __asm volatile("MOV R0, #8");
    __asm volatile("STR R0, [R2]");
    
    __asm volatile("LDR R0 , [R1]");
    __asm volatile("LDR R1 , [R2]");
    __asm volatile("ADD R0 , R0 , R1");
    __asm volatile("STR R0 , [R2]");


    int val = 50;

    __asm volatile("MOV R0, %0" : : "r"(val)); // Move the value of val into R0 register

    int control_reg;
    
    control_reg = 49; // Initialize control_reg to avoid using uninitialized variable
    
    // just initializing the control_reg variable so that I can check which register is being aliased to control_reg variable
    // So that after control is read I can see the value changed

    __asm volatile("MRS %0, CONTROL" : "=r"(control_reg)); // Read the CONTROL register into control_reg variable
    //Note =r means write only so that has been used accordingly to avoid any warnings



    int val1 = 100;
    int val2;

    __asm volatile("MOV %0, %1" : "=r"(val2) : "r"(val1)); // Move the value of val1 into val2 variable

#endif

    // Pointer variable example
    int num = 42;
    int *ptr = (int *)(0x20001000); // Pointer to a specific memory address

    __asm volatile(
    "LDR %0, [%1]"
    :                         // No register outputs
    : "r"(num), "r"(ptr)      // Both num and ptr are inputs
    : "memory"                // Tells compiler memory was modified
);

    int num2 = 31;
    __asm volatile("LDR %0 , [%1]" : "=r"(num2) : "r"(ptr));


    return 0;
}