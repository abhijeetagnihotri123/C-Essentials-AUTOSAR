#include <stdint.h>
#include <stddef.h>

#define TICK_HZ 1000U

#define HSI_FREQ 16000000U
#define SYSTICK_TIM_CLK HSI_FREQ

#define MAX_TASKS 4

void init_systick_timer(uint32_t);

void task1_handler(void);
void task2_handler(void);
void task3_handler(void);
void task4_handler(void);
void startup_handler(void);

__attribute__((naked)) void init_scheduler_stack(uint32_t *);

void init_tasks_stack(void);

extern uint32_t __scheduler_stack_start__;
extern uint32_t __t1_stack_start__;
extern uint32_t __t2_stack_start__;
extern uint32_t __t3_stack_start__;
extern uint32_t __t4_stack_start__;

uint32_t *psp_tasks[MAX_TASKS] = {&__t1_stack_start__, &__t2_stack_start__, &__t3_stack_start__, &__t4_stack_start__};


int main() {

    init_scheduler_stack(&__scheduler_stack_start__);
    
    init_systick_timer(TICK_HZ);

    return 0;
}

void init_systick_timer(uint32_t tick_hz){

    uint32_t counts_per_tick = (SYSTICK_TIM_CLK / tick_hz) - 1U;

    
    volatile uint32_t *pSCSR = (volatile uint32_t *)0xE000E010; // Control & Status
    volatile uint32_t *pSRVR = (volatile uint32_t *)0xE000E014; // Reload Value
    volatile uint32_t *pSCVR = (volatile uint32_t *)0xE000E018; // Current Value

    // 1. Disable SysTick during configuration
    *pSCSR = 0;

    // 2. Load the 24-bit reload value (no need to read-modify-write SRVR)
    *pSRVR = (counts_per_tick & 0x00FFFFFFU);

    // 3. Clear Current Value Register so SRVR is copied on the first tick
    *pSCVR = 0;

    // 4. Configure CLKSOURCE (bit 2), TICKINT (bit 1), and ENABLE (bit 0)
    *pSCSR |= (1U << 2) | (1U << 1) | (1U << 0);

    // Enable SysTick timer and its interrupt
}

__attribute__((naked)) void init_scheduler_stack(uint32_t *scheduler_stack_start) {
    // Initialize the scheduler stack pointer
    __asm volatile("MSR MSP, %0" : : "r"(scheduler_stack_start));
    __asm volatile("BX LR");
   
}


void init_tasks_stack(void){

    uint32_t *pPSP;
    for(int i = 0 ; i < MAX_TASKS ; i++){

        pPSP = psp_tasks[i];

        // Initialize the stack frame for each task
        pPSP--;
        *pPSP-- = 0x01000000; // xPSR
    }
}

void task1_handler(void) {

    volatile uint32_t counter = 0;
    
    while (1) {
        // Task 1 code
        counter = (counter + 1) & (0xFFFF); // Example operation to prevent optimization
    
    }
}

void task2_handler(void) {
    volatile uint32_t counter = 0;
    while (1) {
        // Task 2 code
        counter = (counter + 1) & (0xFFFF); // Example operation to prevent optimization
    }
}

void task3_handler(void) {
    volatile uint32_t counter = 0;
    while (1) {
        // Task 3 code
        counter = (counter + 1) & (0xFFFF); // Example operation to prevent optimization
    }
}

void task4_handler(void) {
    volatile uint32_t counter = 0;
    while (1) {
        // Task 4 code
        counter = (counter + 1) & (0xFFFF); // Example operation to prevent optimization
    }
}

void startup_handler(void) {
    // Startup code
}



