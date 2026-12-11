
#ifndef MAIN_H
#define MAIN_H

#include "common_includes.h"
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

void enable_processor_faults(void);

void switch_sp_to_psp(void);

extern uint32_t __scheduler_stack_start__;
extern uint32_t __t1_stack_start__;
extern uint32_t __t2_stack_start__;
extern uint32_t __t3_stack_start__;
extern uint32_t __t4_stack_start__;

uint32_t *psp_tasks[MAX_TASKS] = {&__t1_stack_start__, &__t2_stack_start__, &__t3_stack_start__, &__t4_stack_start__};
uint32_t task_handlers[MAX_TASKS] = {(uint32_t)task1_handler, (uint32_t)task2_handler, (uint32_t)task3_handler, (uint32_t)task4_handler};

uint32_t current_task = 0;

#endif