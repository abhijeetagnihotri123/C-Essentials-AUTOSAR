/**
 * @file Dio_Types.h
 * @brief Digital I/O module type definitions (AUTOSAR style)
 * 
 * This demonstrates AUTOSAR module-specific type definitions.
 * We'll use DIO (Digital Input/Output) as an example.
 * 
 * LEARNING GOALS:
 * - See how modules define their own types
 * - Understand pointer type variations
 * - Learn const pointer patterns
 */

#ifndef DIO_TYPES_H
#define DIO_TYPES_H

#include "Platform_Types.h"

/* ============================================
   MODULE-SPECIFIC BASIC TYPES
   
   Each AUTOSAR module defines types for its domain.
   ============================================ */

/**
 * @brief Type for digital level (HIGH/LOW)
 * 
 * In AUTOSAR DIO, levels are represented as uint8:
 * - STD_LOW  = 0
 * - STD_HIGH = 1
 */
typedef uint8 Dio_LevelType;

#define STD_LOW   ((Dio_LevelType)0)
#define STD_HIGH  ((Dio_LevelType)1)

/**
 * @brief Type for DIO channel (pin) identifier
 * 
 * Each pin has a unique ID (0-255)
 */
typedef uint8 Dio_ChannelType;

/**
 * @brief Type for DIO port identifier
 * 
 * Ports group multiple channels (e.g., PORTA, PORTB)
 */
typedef uint8 Dio_PortType;

/**
 * @brief Type for port level (all pins in a port)
 * 
 * 8 bits represent 8 pins in a port
 */
typedef uint8 Dio_PortLevelType;

/* ============================================
   POINTER TYPES - BASIC
   
   Module defines pointer types for its data.
   ============================================ */

/**
 * @brief Pointer to Dio_LevelType
 * 
 * Used when we need to modify a level value via pointer
 */
typedef Dio_LevelType* Dio_LevelPtrType;

/**
 * @brief Pointer to constant Dio_LevelType
 * 
 * Used when we only READ level, not modify
 * 
 * IMPORTANT: This is "pointer to const data"
 * - Can change WHERE pointer points
 * - CANNOT change the data it points to
 */
typedef const Dio_LevelType* Dio_LevelConstPtrType;

/**
 * @brief Constant pointer to Dio_LevelType
 * 
 * Used when pointer itself is fixed but data can change
 * 
 * IMPORTANT: This is "const pointer to data"
 * - CANNOT change WHERE pointer points
 * - Can change the data it points to
 */
typedef Dio_LevelType* const Dio_LevelPtrConstType;

/**
 * @brief Constant pointer to constant Dio_LevelType
 * 
 * Maximum protection: nothing can change!
 * 
 * IMPORTANT: This is "const pointer to const data"
 * - CANNOT change WHERE pointer points
 * - CANNOT change the data it points to
 */
typedef const Dio_LevelType* const Dio_LevelConstPtrConstType;

/* ============================================
   ARRAY TYPES
   
   AUTOSAR often uses arrays for configuration
   ============================================ */

/**
 * @brief Type for channel configuration array
 * 
 * Array of channel IDs
 */
typedef Dio_ChannelType Dio_ChannelArrayType[8];

/**
 * @brief Pointer to channel array
 * 
 * Base pointer to access array elements
 */
typedef Dio_ChannelType* Dio_ChannelArrayPtrType;

/* ============================================
   STRUCTURE TYPES
   
   AUTOSAR uses structures for complex data
   ============================================ */

/**
 * @brief DIO channel configuration structure
 * 
 * Contains all information for one DIO channel
 */
typedef struct
{
    Dio_ChannelType  ChannelId;     /* Which pin (0-255) */
    Dio_PortType     PortId;        /* Which port */
    uint8            PinPosition;   /* Position in port (0-7) */
    Dio_LevelType    InitialLevel;  /* Power-on level */
} Dio_ChannelConfigType;

/**
 * @brief Pointer to channel configuration
 * 
 * Used to pass configuration to functions
 */
typedef Dio_ChannelConfigType* Dio_ChannelConfigPtrType;

/**
 * @brief Pointer to constant channel configuration
 * 
 * Used for read-only configuration (ROM data)
 */
typedef const Dio_ChannelConfigType* Dio_ChannelConfigConstPtrType;

/* ============================================
   CONST POINTER VISUALIZATION:
   
   Let's understand the four pointer variations:
   
   1. Dio_LevelPtrType ptr;
      Dio_LevelType* ptr;
      ┌─────────┐      ┌─────────┐
      │   ptr   │ ───> │  data   │
      └─────────┘      └─────────┘
       Modifiable      Modifiable
   
   2. Dio_LevelConstPtrType ptr;
      const Dio_LevelType* ptr;
      ┌─────────┐      ┌─────────┐
      │   ptr   │ ───> │  data   │
      └─────────┘      └─────────┘
       Modifiable      READ-ONLY
   
   3. Dio_LevelPtrConstType ptr;
      Dio_LevelType* const ptr;
      ┌─────────┐      ┌─────────┐
      │   ptr   │ ───> │  data   │
      └─────────┘      └─────────┘
       READ-ONLY       Modifiable
   
   4. Dio_LevelConstPtrConstType ptr;
      const Dio_LevelType* const ptr;
      ┌─────────┐      ┌─────────┐
      │   ptr   │ ───> │  data   │
      └─────────┘      └─────────┘
       READ-ONLY       READ-ONLY
   
   RULE OF THUMB:
   - "const" before * → data is const
   - "const" after * → pointer is const
   ============================================ */

/* ============================================
   LEARNING EXERCISE:
   
   Predict which lines will compile:
   
   Dio_LevelType level = STD_HIGH;
   
   Dio_LevelPtrType ptr1 = &level;
   *ptr1 = STD_LOW;     // OK? 
   ptr1 = NULL_PTR;     // OK?
   
   Dio_LevelConstPtrType ptr2 = &level;
   *ptr2 = STD_LOW;     // OK?
   ptr2 = NULL_PTR;     // OK?
   
   Dio_LevelPtrConstType ptr3 = &level;
   *ptr3 = STD_LOW;     // OK?
   ptr3 = NULL_PTR;     // OK?
   
   Dio_LevelConstPtrConstType ptr4 = &level;
   *ptr4 = STD_LOW;     // OK?
   ptr4 = NULL_PTR;     // OK?
   
   Answers in pointer_demo.c!
   ============================================ */

#endif /* DIO_TYPES_H */
