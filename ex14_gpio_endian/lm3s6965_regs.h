/**
 * @file lm3s6965_regs.h
 * @brief Hardware register definitions for TI Stellaris LM3S6965EVB
 *
 * This header defines the memory-mapped I/O (MMIO) register addresses
 * for the TI Stellaris LM3S6965 microcontroller as targeted by QEMU.
 *
 * AUTOSAR pattern:
 *   - Register addresses are typed as (volatile uint32*)
 *   - Bit masks use named constants, never magic numbers
 *   - Access macros isolate the hardware layer from driver logic
 *
 * Reference: TI LM3S6965 Data Sheet (SPMS08D)
 */

#ifndef LM3S6965_REGS_H
#define LM3S6965_REGS_H

#include "Platform_Types.h"

/* ============================================================
   System Control
   ============================================================ */
#define SYSCTL_BASE             0x400FE000u

/* Run Mode Clock Gating Control Register 2 */
#define SYSCTL_RCGC2_R          (*(volatile uint32*)(SYSCTL_BASE + 0x108u))

/* RCGC2 bit masks */
#define SYSCTL_RCGC2_GPIOA      0x00000001u   /* Port A clock enable */
#define SYSCTL_RCGC2_GPIOB      0x00000002u   /* Port B clock enable */
#define SYSCTL_RCGC2_GPIOC      0x00000004u   /* Port C clock enable */
#define SYSCTL_RCGC2_GPIOD      0x00000008u   /* Port D clock enable */

/* ============================================================
   GPIO Port A (0x40004000)
   ============================================================ */
#define GPIO_PORTA_BASE         0x40004000u

/* GPIO Port A Registers */
#define GPIO_PORTA_DATA_R       (*(volatile uint32*)(GPIO_PORTA_BASE + 0x3FCu))
#define GPIO_PORTA_DIR_R        (*(volatile uint32*)(GPIO_PORTA_BASE + 0x400u))
#define GPIO_PORTA_IS_R         (*(volatile uint32*)(GPIO_PORTA_BASE + 0x404u))
#define GPIO_PORTA_IBE_R        (*(volatile uint32*)(GPIO_PORTA_BASE + 0x408u))
#define GPIO_PORTA_IEV_R        (*(volatile uint32*)(GPIO_PORTA_BASE + 0x40Cu))
#define GPIO_PORTA_IM_R         (*(volatile uint32*)(GPIO_PORTA_BASE + 0x410u))
#define GPIO_PORTA_RIS_R        (*(volatile uint32*)(GPIO_PORTA_BASE + 0x414u))
#define GPIO_PORTA_MIS_R        (*(volatile uint32*)(GPIO_PORTA_BASE + 0x418u))
#define GPIO_PORTA_ICR_R        (*(volatile uint32*)(GPIO_PORTA_BASE + 0x41Cu))
#define GPIO_PORTA_AFSEL_R      (*(volatile uint32*)(GPIO_PORTA_BASE + 0x420u))
#define GPIO_PORTA_DR2R_R       (*(volatile uint32*)(GPIO_PORTA_BASE + 0x500u))
#define GPIO_PORTA_DR4R_R       (*(volatile uint32*)(GPIO_PORTA_BASE + 0x504u))
#define GPIO_PORTA_DR8R_R       (*(volatile uint32*)(GPIO_PORTA_BASE + 0x508u))
#define GPIO_PORTA_ODR_R        (*(volatile uint32*)(GPIO_PORTA_BASE + 0x50Cu))
#define GPIO_PORTA_PUR_R        (*(volatile uint32*)(GPIO_PORTA_BASE + 0x510u))
#define GPIO_PORTA_PDR_R        (*(volatile uint32*)(GPIO_PORTA_BASE + 0x514u))
#define GPIO_PORTA_SLR_R        (*(volatile uint32*)(GPIO_PORTA_BASE + 0x518u))
#define GPIO_PORTA_DEN_R        (*(volatile uint32*)(GPIO_PORTA_BASE + 0x51Cu))
#define GPIO_PORTA_LOCK_R       (*(volatile uint32*)(GPIO_PORTA_BASE + 0x520u))
#define GPIO_PORTA_CR_R         (*(volatile uint32*)(GPIO_PORTA_BASE + 0x524u))

/* ============================================================
   GPIO Port B (0x40005000)
   ============================================================ */
#define GPIO_PORTB_BASE         0x40005000u

#define GPIO_PORTB_DATA_R       (*(volatile uint32*)(GPIO_PORTB_BASE + 0x3FCu))
#define GPIO_PORTB_DIR_R        (*(volatile uint32*)(GPIO_PORTB_BASE + 0x400u))
#define GPIO_PORTB_DEN_R        (*(volatile uint32*)(GPIO_PORTB_BASE + 0x51Cu))

/* ============================================================
   GPIO pin masks (common)
   ============================================================ */
#define GPIO_PIN_0              0x01u
#define GPIO_PIN_1              0x02u
#define GPIO_PIN_2              0x04u
#define GPIO_PIN_3              0x08u
#define GPIO_PIN_4              0x10u
#define GPIO_PIN_5              0x20u
#define GPIO_PIN_6              0x40u
#define GPIO_PIN_7              0x80u
#define GPIO_PIN_ALL            0xFFu

/* GPIO direction values */
#define GPIO_DIR_INPUT          0u
#define GPIO_DIR_OUTPUT         1u

#endif /* LM3S6965_REGS_H */
