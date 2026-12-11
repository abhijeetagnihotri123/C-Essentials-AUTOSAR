
#ifndef MAIN_H
#define MAIN_H

#include "common_includes.h"
#define TICK_HZ 1000U

#define HSI_FREQ 16000000U
#define SYSTICK_TIM_CLK HSI_FREQ

#define MAX_TASKS 5

#define TASK_READY_STATE 0x00
#define TASK_BLOCKED_STATE 0xFF

#define INTERRUPT_DISABLE() do{__asm volatile("MOV, R0 , #0x1"); __asm volatile("MSR PRIMASK , R0");}while(0);

#define INTERRUPT_ENABLE() do{__asm volatile("MOV, R0 , #0x0"); __asm volatile("MSR PRIMASK , R0");}while(0);



void init_systick_timer(uint32_t);

void task1_handler(void);
void task2_handler(void);
void task3_handler(void);
void task4_handler(void);
void idle_task(void);

void task_delay(uint32_t);
void schedule(void);


__attribute__((naked)) void init_scheduler_stack(uint32_t *);


void init_tasks_parameters(void);
void enable_processor_faults(void);
void switch_sp_to_psp(void);
void update_global_tick_count(void);
void unblock_tasks(void);


extern uint32_t __scheduler_stack_start__;
extern uint32_t __t1_stack_start__;
extern uint32_t __t2_stack_start__;
extern uint32_t __t3_stack_start__;
extern uint32_t __t4_stack_start__;
extern uint32_t __idle_stack_start__;

uint32_t current_task = 1;
uint32_t g_tick_count = 0;

typedef struct{

    uint32_t *psp_value;
    uint32_t block_count;
    uint32_t task_handler;
    uint8_t current_state;

}TCB_t;

#endif