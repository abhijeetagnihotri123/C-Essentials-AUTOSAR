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
    uart_puts("Hello, UART!\n");
    return (a + b);
}