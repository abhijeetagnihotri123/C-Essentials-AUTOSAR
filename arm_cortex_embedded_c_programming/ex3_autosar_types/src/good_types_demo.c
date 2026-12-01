/**
 * @file good_types_demo.c
 * @brief Demonstration of AUTOSAR type system benefits
 * 
 * This file shows the AUTOSAR approach to type safety:
 * 1. Standard types (uint8, uint16, uint32, boolean)
 * 2. Module-specific types for domain clarity
 * 3. Standard return codes (Std_ReturnType, E_OK, E_NOT_OK)
 * 4. Meaningful enumerations instead of magic numbers
 * 5. Type safety and clear intent
 */

#include <stdint.h>
#include "Std_Types.h"
#include "Platform_Types.h"

/* External UART functions */
extern void uart_puts(const char* str);
extern void uart_put_hex(uint32_t value);
extern void uart_put_decimal(int value);

/**
 * @brief CAN module type definitions
 * 
 * AUTOSAR pattern: Module-specific types provide domain clarity
 * and prevent mixing up parameters between modules.
 */
typedef uint16 CanId_Type;              /**< CAN message ID: 0..2047 for standard CAN */
typedef uint8  Can_PduLengthType;       /**< CAN data length: 0..8 bytes */
typedef uint8* Can_PduDataType;         /**< Pointer to CAN data */

typedef enum {
    CAN_UNINIT = 0,                     /**< CAN driver not initialized */
    CAN_READY  = 1,                     /**< CAN driver ready for operation */
    CAN_SLEEP  = 2                      /**< CAN driver in sleep mode */
} Can_StateType;

/* CAN-specific error codes */
#define CAN_E_PARAM_POINTER     ((Std_ReturnType)0x10u)
#define CAN_E_PARAM_ID          ((Std_ReturnType)0x11u)
#define CAN_E_PARAM_LENGTH      ((Std_ReturnType)0x12u)
#define CAN_E_PARAM_DATA        ((Std_ReturnType)0x13u)

/* CAN configuration constants */
#define CAN_MAX_STANDARD_ID     ((CanId_Type)0x7FFu)    /**< 11-bit CAN ID limit */
#define CAN_MAX_DATA_LENGTH     ((Can_PduLengthType)8u) /**< CAN data length limit */

/**
 * @brief ADC module type definitions
 * 
 * Domain-specific types make intent clear and prevent errors.
 */
typedef uint16 Adc_ValueType;           /**< ADC result: 0..4095 for 12-bit ADC */
typedef uint8  Adc_ChannelType;         /**< ADC channel number */
typedef uint8  Adc_GroupType;           /**< ADC group number */

typedef enum {
    ADC_IDLE       = 0,                 /**< ADC is idle */
    ADC_BUSY       = 1,                 /**< ADC conversion in progress */
    ADC_COMPLETED  = 2,                 /**< ADC conversion completed */
    ADC_ERROR      = 3                  /**< ADC error occurred */
} Adc_StatusType;

/* ADC-specific error codes */
#define ADC_E_PARAM_CHANNEL     ((Std_ReturnType)0x20u)
#define ADC_E_PARAM_GROUP       ((Std_ReturnType)0x21u)
#define ADC_E_BUSY              ((Std_ReturnType)0x22u)

/* ADC configuration constants */
#define ADC_MAX_CHANNELS        ((Adc_ChannelType)16u)
#define ADC_RESOLUTION_12BIT    ((Adc_ValueType)0x0FFFu)

/* Predefined ADC channels for clarity */
#define ADC_CHANNEL_TEMPERATURE ((Adc_ChannelType)0u)
#define ADC_CHANNEL_BATTERY     ((Adc_ChannelType)1u)
#define ADC_CHANNEL_SENSOR1     ((Adc_ChannelType)2u)

/**
 * @brief PWM module type definitions
 */
typedef uint16 Pwm_PeriodType;          /**< PWM period in timer ticks */
typedef uint16 Pwm_DutyCycleType;       /**< PWM duty cycle: 0x0000..0x8000 (0..100%) */
typedef uint8  Pwm_ChannelType;         /**< PWM channel number */

typedef enum {
    PWM_LOW  = 0,                       /**< PWM output low */
    PWM_HIGH = 1                        /**< PWM output high */
} Pwm_OutputStateType;

/* PWM constants */
#define PWM_100_PERCENT         ((Pwm_DutyCycleType)0x8000u)  /**< 100% duty cycle */
#define PWM_50_PERCENT          ((Pwm_DutyCycleType)0x4000u)  /**< 50% duty cycle */
#define PWM_0_PERCENT           ((Pwm_DutyCycleType)0x0000u)  /**< 0% duty cycle */

/* Function prototypes */
static Std_ReturnType Can_SendMessage(CanId_Type MessageId, Can_PduLengthType Length, Can_PduDataType DataPtr);
static Std_ReturnType Adc_ReadChannel(Adc_ChannelType Channel, Adc_ValueType* ResultPtr);
static Std_ReturnType Pwm_SetDutyCycle(Pwm_ChannelType Channel, Pwm_DutyCycleType DutyCycle);

/* Module state variables */
static Can_StateType Can_ModuleState = CAN_UNINIT;
static Adc_StatusType Adc_ModuleStatus = ADC_IDLE;
static Pwm_OutputStateType Pwm_OutputState = PWM_LOW;

/**
 * @brief Demonstrate AUTOSAR type system benefits
 */
void demonstrate_good_types(void)
{
    uart_puts("=== Part 2: AUTOSAR Standard Types ===\r\n\r\n");
    
    /* Benefit 1: Platform independence */
    uart_puts("BENEFIT 1: Platform-independent sizes\r\n");
    uart_puts("uint8:  ");
    uart_put_decimal(sizeof(uint8));
    uart_puts(" byte  (always 8-bit, 0..255)\r\n");
    
    uart_puts("uint16: ");
    uart_put_decimal(sizeof(uint16));
    uart_puts(" bytes (always 16-bit, 0..65535)\r\n");
    
    uart_puts("uint32: ");
    uart_put_decimal(sizeof(uint32));
    uart_puts(" bytes (always 32-bit, 0..4294967295)\r\n");
    
    uart_puts("boolean: ");
    uart_put_decimal(sizeof(boolean));
    uart_puts(" byte  (TRUE/FALSE only)\r\n\r\n");
    
    /* Benefit 2: Clear intent with module types */
    uart_puts("GOOD EXAMPLE: AUTOSAR types\r\n");
    uart_puts("Function: Can_SendMessage(CanId_Type id, uint8* data)\r\n");
    
    CanId_Type can_id = (CanId_Type)0x123u;
    uint8 can_data[8] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};
    
    Std_ReturnType result = Can_SendMessage(can_id, (Can_PduLengthType)8u, can_data);
    
    uart_puts("Input: id=0x");
    uart_put_hex(can_id);
    uart_puts(", length=8\r\n");
    uart_puts("Type Safety: CanId_Type ensures valid CAN ID range\r\n");
    uart_puts("Type Safety: uint8 ensures byte-sized data\r\n");
    uart_puts("Clear Return: ");
    
    if (result == E_OK) {
        uart_puts("E_OK (0x");
        uart_put_hex(E_OK);
        uart_puts(") - Standard success code\r\n\r\n");
    } else {
        uart_puts("E_NOT_OK (0x");
        uart_put_hex(result);
        uart_puts(") - Standard error code\r\n\r\n");
    }
}

/**
 * @brief Demonstrate module-specific type benefits
 */
void demonstrate_module_types(void)
{
    uart_puts("GOOD EXAMPLE: ADC with module types\r\n");
    uart_puts("Function: Adc_ReadChannel(Adc_ChannelType channel)\r\n");
    
    Adc_ValueType adc_result;
    Std_ReturnType adc_status = Adc_ReadChannel(ADC_CHANNEL_TEMPERATURE, &adc_result);
    
    uart_puts("Input: channel=ADC_CHANNEL_TEMPERATURE\r\n");
    uart_puts("Type Safety: Adc_ChannelType prevents invalid channels\r\n");
    uart_puts("Clear Return: ");
    
    if (adc_status == E_OK) {
        uart_puts("E_OK, result=0x");
        uart_put_hex(adc_result);
        uart_puts(" (12-bit ADC value)\r\n\r\n");
    } else {
        uart_puts("Error code: 0x");
        uart_put_hex(adc_status);
        uart_puts("\r\n\r\n");
    }
}

/**
 * @brief Demonstrate enumeration benefits
 */
void demonstrate_enumerations(void)
{
    uart_puts("=== Part 3: Enumeration Benefits ===\r\n\r\n");
    
    uart_puts("BAD: Magic numbers\r\n");
    uart_puts("  if (state == 2) { /* What is state 2? */ }\r\n\r\n");
    
    uart_puts("GOOD: Named enumerations\r\n");
    uart_puts("  if (state == CAN_SLEEP) { /* Clear meaning! */ }\r\n\r\n");
    
    /* Show current states with meaningful names */
    uart_puts("Current CAN state: ");
    switch(Can_ModuleState) {
        case CAN_UNINIT:
            uart_puts("CAN_UNINIT");
            break;
        case CAN_READY:
            uart_puts("CAN_READY");
            break;
        case CAN_SLEEP:
            uart_puts("CAN_SLEEP");
            break;
        default:
            uart_puts("UNKNOWN");
            break;
    }
    uart_puts("\r\n");
    
    uart_puts("Current ADC status: ");
    switch(Adc_ModuleStatus) {
        case ADC_IDLE:
            uart_puts("ADC_IDLE");
            break;
        case ADC_BUSY:
            uart_puts("ADC_BUSY");
            break;
        case ADC_COMPLETED:
            uart_puts("ADC_COMPLETED");
            break;
        case ADC_ERROR:
            uart_puts("ADC_ERROR");
            break;
        default:
            uart_puts("UNKNOWN");
            break;
    }
    uart_puts("\r\n");
    
    uart_puts("Current PWM mode: ");
    switch(Pwm_OutputState) {
        case PWM_LOW:
            uart_puts("PWM_LOW");
            break;
        case PWM_HIGH:
            uart_puts("PWM_HIGH");
            break;
        default:
            uart_puts("UNKNOWN");
            break;
    }
    uart_puts("\r\n\r\n");
}

/**
 * @brief Demonstrate standard return code benefits
 */
void demonstrate_return_codes(void)
{
    uart_puts("=== Part 4: Return Type Standards ===\r\n\r\n");
    
    uart_puts("Standard AUTOSAR return codes:\r\n");
    uart_puts("✓ E_OK (0x");
    uart_put_hex(E_OK);
    uart_puts(")     - Function succeeded\r\n");
    
    uart_puts("✗ E_NOT_OK (0x");
    uart_put_hex(E_NOT_OK);
    uart_puts(") - Function failed\r\n\r\n");
    
    uart_puts("Extended return codes (module-specific):\r\n");
    uart_puts("CAN_E_PARAM_POINTER (0x");
    uart_put_hex(CAN_E_PARAM_POINTER);
    uart_puts(") - Invalid pointer\r\n");
    
    uart_puts("CAN_E_PARAM_ID (0x");
    uart_put_hex(CAN_E_PARAM_ID);
    uart_puts(")      - Invalid CAN ID\r\n");
    
    uart_puts("ADC_E_PARAM_CHANNEL (0x");
    uart_put_hex(ADC_E_PARAM_CHANNEL);
    uart_puts(")  - Invalid ADC channel\r\n\r\n");
}

/**
 * @brief CAN message transmission with AUTOSAR types
 * 
 * AUTOSAR pattern: Clear parameter types, defensive programming,
 * standard return codes.
 */
static Std_ReturnType Can_SendMessage(
    CanId_Type MessageId, 
    Can_PduLengthType Length, 
    Can_PduDataType DataPtr
)
{
    /* Input parameter validation - defensive programming */
    if (DataPtr == NULL_PTR) {
        return CAN_E_PARAM_POINTER;
    }
    
    if (MessageId > CAN_MAX_STANDARD_ID) {
        return CAN_E_PARAM_ID;
    }
    
    if (Length > CAN_MAX_DATA_LENGTH) {
        return CAN_E_PARAM_LENGTH;
    }
    
    if (Can_ModuleState != CAN_READY) {
        return E_NOT_OK;  /* Module not ready */
    }
    
    /* Simulate message transmission */
    for (Can_PduLengthType i = 0u; i < Length; i++) {
        /* Process each data byte */
        (void)DataPtr[i];  /* Prevent unused warning */
    }
    
    return E_OK;  /* Standard success code */
}

/**
 * @brief ADC channel reading with type safety
 */
static Std_ReturnType Adc_ReadChannel(
    Adc_ChannelType Channel, 
    Adc_ValueType* ResultPtr
)
{
    /* Parameter validation */
    if (ResultPtr == NULL_PTR) {
        return STD_E_PARAM_POINTER;
    }
    
    if (Channel >= ADC_MAX_CHANNELS) {
        return ADC_E_PARAM_CHANNEL;
    }
    
    if (Adc_ModuleStatus == ADC_BUSY) {
        return ADC_E_BUSY;
    }
    
    /* Simulate ADC conversion */
    *ResultPtr = (Adc_ValueType)0x0ABCu;  /* Mock 12-bit result */
    
    return E_OK;
}

/**
 * @brief PWM duty cycle setting with range safety
 */
static Std_ReturnType Pwm_SetDutyCycle(
    Pwm_ChannelType Channel, 
    Pwm_DutyCycleType DutyCycle
)
{
    /* Validate duty cycle range (0..100%) */
    if (DutyCycle > PWM_100_PERCENT) {
        return STD_E_PARAM_VALUE;
    }
    
    /* Simulate PWM configuration */
    (void)Channel;  /* Prevent unused warning */
    
    /* Update output state based on duty cycle */
    if (DutyCycle > PWM_50_PERCENT) {
        Pwm_OutputState = PWM_HIGH;
    } else {
        Pwm_OutputState = PWM_LOW;
    }
    
    return E_OK;
}

/**
 * @brief Initialize modules with proper state management
 */
void initialize_modules(void)
{
    /* Initialize CAN module */
    Can_ModuleState = CAN_READY;
    
    /* Initialize ADC module */
    Adc_ModuleStatus = ADC_IDLE;
    
    /* Initialize PWM module */
    Pwm_OutputState = PWM_LOW;
}

/**
 * @brief Type safety summary demonstration
 */
void demonstrate_type_safety_summary(void)
{
    uart_puts("=== Type Safety Summary ===\r\n");
    uart_puts("✓ Platform independence achieved\r\n");
    uart_puts("✓ Intent clarity improved\r\n"); 
    uart_puts("✓ Type safety enforced\r\n");
    uart_puts("✓ Return codes standardized\r\n");
    uart_puts("✓ Magic numbers eliminated\r\n\r\n");
    
    uart_puts("Demo complete!\r\n\r\n");
}
