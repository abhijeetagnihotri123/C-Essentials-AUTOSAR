
#include "led.h"
#include "main.h"

TCB_t user_tasks[MAX_TASKS];


int main() {

    enable_processor_faults();

    init_scheduler_stack(&__scheduler_stack_start__);
    
    init_tasks_parameters();

    switch_sp_to_psp();
    
    init_systick_timer(TICK_HZ);

    task1_handler();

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


void init_tasks_parameters(void){

    user_tasks[0].psp_value = &__idle_stack_start__;
    user_tasks[1].psp_value = &__t1_stack_start__;
    user_tasks[2].psp_value = &__t2_stack_start__;
    user_tasks[3].psp_value = &__t3_stack_start__;
    user_tasks[4].psp_value = &__t4_stack_start__;
    
    
    user_tasks[0].task_handler = (uint32_t)idle_task;
    user_tasks[1].task_handler = (uint32_t)task1_handler;
    user_tasks[2].task_handler = (uint32_t)task2_handler;
    user_tasks[3].task_handler = (uint32_t)task3_handler;
    user_tasks[4].task_handler = (uint32_t)task4_handler;
    

    user_tasks[0].current_state = TASK_READY_STATE;
    user_tasks[1].current_state = TASK_READY_STATE;
    user_tasks[2].current_state = TASK_READY_STATE;
    user_tasks[3].current_state = TASK_READY_STATE;
    user_tasks[4].current_state = TASK_READY_STATE;


    uint32_t *pPSP;
    for(int i = 0 ; i < MAX_TASKS ; i++){

        pPSP = user_tasks[i].psp_value;

        // Initialize the stack frame for each task
        pPSP--;
        *pPSP = 0x01000000; // xPSR to indicate Thumb state
    
        pPSP--;
        *pPSP = user_tasks[i].task_handler; // PC (task entry point)
        
        pPSP--;
        *pPSP = 0xFFFFFFFD; // LR (EXC_RETURN

        for(int j = 0; j < 13; j++){
            pPSP--;
            *pPSP = 0; // R0-R12
        }

        user_tasks[i].psp_value = pPSP; // Update the PSP for the task

    }
}

void schedule(){

    uint32_t *pICSR = (uint32_t *)0xE000ED04;
    *pICSR |= (1 << 28);

}

void task_delay(uint32_t tick_count){ //can use ENABLE and DISABLE interrupts macros
    
    if(current_task > 0){
        user_tasks[current_task].block_count = g_tick_count + tick_count;
        user_tasks[current_task].current_state = TASK_BLOCKED_STATE;
        schedule();
    }
}

void idle_task(void){

    while(1);

}

void task1_handler(void) {

    while (1) {
        // Task 1 code // Example operation to prevent optimization
        led_on(LED_GREEN);
        task_delay(1000);
        led_off(LED_GREEN);
        task_delay(1000);
    }
}

void task2_handler(void) {

    while (1) {
        // Task 2 code
        led_on(LED_ORANGE);
        task_delay(500);
        led_off(LED_ORANGE);
        task_delay(500);
    }
}

void task3_handler(void) {
    
    while (1) {
        // Task 3 code
        led_on(LED_BLUE);
        task_delay(250);
        led_off(LED_BLUE);
        task_delay(250);
    }
}

void task4_handler(void) {
    
    while (1) {
        // Task 4 code
        led_on(LED_RED);
        task_delay(125);
        led_off(LED_RED);
        task_delay(125);
    }
}

void startup_handler(void) {
    // Startup code
}

void enable_processor_faults(void){

    uint32_t *pSHCSR = (uint32_t *)0xE000ED24; // System Handler Control and State Register

    *pSHCSR |= ((1 << 16) | (1 << 17) | (1 << 18));

}

uint32_t get_psp_value(void){
    return (uint32_t)user_tasks[current_task].psp_value; // Return the PSP value of the first task (task1)
}

void save_psp_value(uint32_t current_psp_value){
    user_tasks[current_task].psp_value = (uint32_t *)current_psp_value;
}

void update_next_task(void){

    uint8_t state = TASK_BLOCKED_STATE;
    
    for(int i = 0 ; i < MAX_TASKS ; i++){
        current_task = (current_task + 1) % MAX_TASKS;
        state = user_tasks[current_task].current_state;
        if((state == TASK_READY_STATE) && (current_task != 0)){
            break;
        }
    }
    
    if(state != TASK_READY_STATE){
        current_task = 0;
    }

}


__attribute__((naked)) void switch_sp_to_psp(void) {
    
    //1. Save LR to the main
    __asm volatile("PUSH {LR}"); // Preserve the caller's R4 and LR while keeping MSP 8-byte aligned
    //2. Branch to get_psp_value function to retrieve the PSP value of the current task
    // This code corrupts LR value
    __asm volatile("BL get_psp_value"); // Call the function to get the PSP value
    //3. Move the returned PSP value into the PSP register
    __asm volatile("MSR PSP , R0");
    //4. Retrieved the saved LR value
    __asm volatile("POP {LR}"); // Restore the caller's R4 and LR without changing the returned value in R0

    //5. Chage state to PSP
    __asm volatile("MOV R0, #0x02");
    //6. Store the state to PSP
    __asm volatile("MSR CONTROL , R0");
    __asm volatile("ISB"); // Synchronize execution after changing the active stack pointer
    //7. 
    __asm volatile("BX LR");

}

void update_global_tick_count(void){
    g_tick_count++;
}

void unblock_tasks(void){
    
    for(int i = 1 ; i < MAX_TASKS ; i++){

        if(user_tasks[i].current_state != TASK_READY_STATE)
            if(user_tasks[i].block_count == g_tick_count){
                user_tasks[i].current_state = TASK_READY_STATE;
            }
    }

}

__attribute__((naked))void PendSV_Handler(void){

    //1. Get the current PSP value.
    __asm volatile("MRS R0 , PSP"); // Move from special register to R0
    //If it were the other way round then it would be MSR PSP, R0

    //2. Save the SF2 using STMDA instruction.
    __asm volatile("STMDB R0!, {R4-R11}");

    //3. Save LR before branching to other functions

    __asm volatile("PUSH {LR}");

    //4. Save the current value 
    __asm volatile("BL save_psp_value");

    /*Retrieve the SF2 of other process to which you want to load the context */

    //5. Decide next task to run.
    __asm volatile("BL update_next_task");

    //6. Using the PSP value to retrive SF2(R4 to R11)
    __asm volatile("BL get_psp_value");
    
    //7. Load SF2 for other task
    __asm volatile("LDM R0!, {R4-R11}");

    //8. Update PSP and exit.
    __asm volatile("MSR PSP , R0");

    //9. Pop the LR value
    __asm volatile("POP {LR}");

    //10. Branch to the required LR value 
    __asm volatile("BX LR");

}

void SysTick_Handler(void){
    update_global_tick_count();
    unblock_tasks();

    uint32_t *pICSR = (uint32_t *)0xE000ED04;
    *pICSR |= (1 << 28);

}

#if 0 //Below is not needed now

__attribute__((naked)) void SysTick_Handler(void) { // context switching happens in systick handler
    
    //1. Get the current PSP value.

    __asm volatile("MRS R0 , PSP"); // Move from special register to R0
    //If it were the other way round then it would be MSR PSP, R0

    //2. Save the SF2 using STMDA instruction.
    __asm volatile("STMDB R0!, {R4-R11}");

    //3. Save LR before branching to other functions

    __asm volatile("PUSH {LR}");

    //4. Save the current value 
    __asm volatile("BL save_psp_value");

    /*Retrieve the SF2 of other process to which you want to load the context */

    //5. Decide next task to run.
    __asm volatile("BL update_next_task");

    //6. Using the PSP value to retrive SF2(R4 to R11)
    __asm volatile("BL get_psp_value");
    
    //7. Load SF2 for other task
    __asm volatile("LDM R0!, {R4-R11}");

    //8. Update PSP and exit.
    __asm volatile("MSR PSP , R0");

    //9. Pop the LR value
    __asm volatile("POP {LR}");

    //10. Branch to the required LR value 
    __asm volatile("BX LR");

}

#endif

