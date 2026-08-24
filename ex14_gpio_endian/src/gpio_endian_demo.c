/**
 * @file gpio_endian_demo.c
 * @brief GPIO register access and endianness demonstration
 *
 * Target: TI Stellaris LM3S6965EVB (ARM Cortex-M3) on QEMU
 *
 * SECTION 1: GPIO memory-mapped register access
 *   - Enable Port A/B clocks via SYSCTL_RCGC2
 *   - Configure pins as outputs (GPIO_PORTA_DIR_R)
 *   - Enable digital function (GPIO_PORTA_DEN_R)
 *   - Write and read back GPIO_PORTA_DATA_R
 *   - Bit set/clear/toggle patterns (AUTOSAR Dio style)
 *
 * SECTION 2: Little Endian - native ARM Cortex-M3 storage
 *   - 0x12345678 stored in memory: bytes = 78 56 34 12
 *   - Inspect with GDB: x/4xb &variable
 *
 * SECTION 3: Big Endian packing (network / CAN Motorola order)
 *   - Same value packed manually into byte array MSB-first
 *   - Byte swap (bswap16, bswap32) using ARM REV instruction
 *
 * SECTION 4: CAN signal Intel vs Motorola byte order
 *   - 16-bit signal packed at bit position 8 of an 8-byte frame
 *   - Intel:    LSB in the lower-numbered byte
 *   - Motorola: MSB in the lower-numbered byte
 *   - Extract and verify both give the same numeric value
 *
 * SECTION 5: Native struct vs network-packed struct
 *   - ECU data in native ARM layout vs big-endian network layout
 */

#include "../demo_types.h"

/* ============================================================
   DWARF reference variables
   ============================================================ */
uint8   ref_uint8   = 0xAAu;
uint16  ref_uint16  = 0xBBBBu;
uint32  ref_uint32  = 0xCCCCCCCCu;
sint8   ref_sint8   = -1;
sint16  ref_sint16  = -1;
sint32  ref_sint32  = -1;
boolean ref_boolean = TRUE;

/* ============================================================
   Section 1 variables
   ============================================================ */
Gpio_RegSnapshotType demo_porta_snapshot = { 0u, 0u, 0u, 0u, 0u, 0u };
Gpio_RegSnapshotType demo_portb_snapshot = { 0u, 0u, 0u, 0u, 0u, 0u };

uint32 demo_gpio_dir_before     = 0u;
uint32 demo_gpio_dir_after      = 0u;
uint32 demo_gpio_den_after      = 0u;
uint32 demo_gpio_data_0xAA      = 0u;
uint32 demo_gpio_data_0x55      = 0u;
uint32 demo_gpio_data_0xF0      = 0u;
uint8  demo_gpio_toggle_result  = 0u;

/* ============================================================
   Section 2 variables
   ============================================================ */
EndianProbeType   demo_le_probe32 = { 0u };
EndianProbe16Type demo_le_probe16 = { 0u };

uint8 demo_le_byte0 = 0u;
uint8 demo_le_byte1 = 0u;
uint8 demo_le_byte2 = 0u;
uint8 demo_le_byte3 = 0u;

/* ============================================================
   Section 3 variables
   ============================================================ */
uint8  demo_be_packed[4]   = { 0u, 0u, 0u, 0u };

uint16 demo_bswap16_input  = 0u;
uint16 demo_bswap16_result = 0u;
uint32 demo_bswap32_input  = 0u;
uint32 demo_bswap32_result = 0u;

/* ============================================================
   Section 4 variables
   ============================================================ */
Can_PayloadType demo_can_frame_intel    = { 0u };
Can_PayloadType demo_can_frame_motorola = { 0u };

uint16 demo_signal_extracted_intel    = 0u;
uint16 demo_signal_extracted_motorola = 0u;
uint8  demo_signals_match             = 0u;

/* ============================================================
   Section 5 variables
   ============================================================ */
Ecu_DataNativeType  demo_ecu_native  = { 0u, 0u, 0u };
Ecu_DataNetworkType demo_ecu_network = { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u };
uint8               demo_ecu_pack_ok = 0u;


/* ============================================================
   Helper: byte swap a 16-bit value
   On ARM Cortex-M3 the REV16 instruction does this in one cycle.
   ============================================================ */
static uint16 bswap16(uint16 val)
{
    return (uint16)(((val & 0x00FFu) << 8u) |
                    ((val & 0xFF00u) >> 8u));
}

/* ============================================================
   Helper: byte swap a 32-bit value
   On ARM Cortex-M3 the REV instruction does this in one cycle.
   ============================================================ */
static uint32 bswap32(uint32 val)
{
    return ((val & 0x000000FFu) << 24u) |
           ((val & 0x0000FF00u) <<  8u) |
           ((val & 0x00FF0000u) >>  8u) |
           ((val & 0xFF000000u) >> 24u);
}

/* ============================================================
   Helper: pack a 32-bit value big-endian into a byte buffer
   (MSB at buffer[0] — network byte order)
   ============================================================ */
static void pack_be32(uint8* buf, uint32 val)
{
    buf[0] = (uint8)((val >> 24u) & 0xFFu);  /* MSB first */
    buf[1] = (uint8)((val >> 16u) & 0xFFu);
    buf[2] = (uint8)((val >>  8u) & 0xFFu);
    buf[3] = (uint8)((val)        & 0xFFu);  /* LSB last  */
}

/* ============================================================
   Helper: unpack a 32-bit big-endian value from a byte buffer
   ============================================================ */
static uint32 unpack_be32(const uint8* buf)
{
    return ((uint32)buf[0] << 24u) |
           ((uint32)buf[1] << 16u) |
           ((uint32)buf[2] <<  8u) |
           ((uint32)buf[3]);
}

/* ============================================================
   Helper: pack a 16-bit Intel (little-endian) signal into a
   CAN frame at a given byte offset.
   Intel: LSB stored at the lower byte address.
   ============================================================ */
static void Can_PackSignal_Intel(Can_PayloadType frame,
                                  uint8 byte_offset,
                                  uint16 value)
{
    frame[byte_offset]     = (uint8)(value & 0xFFu);         /* LSB first */
    frame[byte_offset + 1u] = (uint8)((value >> 8u) & 0xFFu); /* MSB next */
}

/* ============================================================
   Helper: pack a 16-bit Motorola (big-endian) signal into a
   CAN frame at a given byte offset.
   Motorola: MSB stored at the lower byte address.
   ============================================================ */
static void Can_PackSignal_Motorola(Can_PayloadType frame,
                                     uint8 byte_offset,
                                     uint16 value)
{
    frame[byte_offset]     = (uint8)((value >> 8u) & 0xFFu); /* MSB first */
    frame[byte_offset + 1u] = (uint8)(value & 0xFFu);         /* LSB next */
}

/* ============================================================
   Helper: extract a 16-bit Intel signal from a CAN frame
   ============================================================ */
static uint16 Can_ExtractSignal_Intel(const Can_PayloadType frame,
                                       uint8 byte_offset)
{
    return (uint16)((uint16)frame[byte_offset] |
                    ((uint16)frame[byte_offset + 1u] << 8u));
}

/* ============================================================
   Helper: extract a 16-bit Motorola signal from a CAN frame
   ============================================================ */
static uint16 Can_ExtractSignal_Motorola(const Can_PayloadType frame,
                                          uint8 byte_offset)
{
    return (uint16)(((uint16)frame[byte_offset] << 8u) |
                    (uint16)frame[byte_offset + 1u]);
}


/* ============================================================
   SECTION 1: GPIO register access
   ============================================================
   
   Memory-mapped I/O on Cortex-M3:
   A peripheral register is accessed by casting its fixed address
   to a volatile pointer, then reading or writing through it.
   
   'volatile' prevents the compiler from caching the value in
   a register — every access goes to the physical address.
   
   AUTOSAR Port module initialisation sequence:
     1. Enable clock to the GPIO port (RCGC2)
     2. Set pin direction (DIR register: 0=input, 1=output)
     3. Enable digital function (DEN register: 1=digital enable)
     4. Write initial value (DATA register)
   ============================================================ */
static void Demo_GpioRegisters(void)
{
    /* ---- Step 1: Enable clocks for Port A and Port B ---- */
    SYSCTL_RCGC2_R |= (SYSCTL_RCGC2_GPIOA | SYSCTL_RCGC2_GPIOB);
    demo_porta_snapshot.rcgc2_value = SYSCTL_RCGC2_R;

    /* Small delay: allow clock to stabilise (required on real HW) */
    /* On QEMU this is not needed but good practice */
    {
        volatile uint32 delay = 3u;
        while (delay > 0u) { delay--; }
    }

    /* ---- Step 2: Read DIR before configuration ---- */
    demo_gpio_dir_before = GPIO_PORTA_DIR_R;   /* should be 0 (all inputs) */

    /* ---- Step 3: Configure Port A pins 0-7 as outputs ---- */
    GPIO_PORTA_DIR_R = GPIO_PIN_ALL;   /* all 8 pins = output */
    demo_gpio_dir_after = GPIO_PORTA_DIR_R;
    demo_porta_snapshot.dir_value = demo_gpio_dir_after;

    /* ---- Step 4: Enable digital function on all Port A pins ---- */
    GPIO_PORTA_DEN_R = GPIO_PIN_ALL;
    demo_gpio_den_after = GPIO_PORTA_DEN_R;
    demo_porta_snapshot.den_value = demo_gpio_den_after;

    /* ---- Step 5: Write patterns and read back ---- */

    /* Write 0xAA (alternating 1s: pins 1,3,5,7 high) */
    GPIO_PORTA_DATA_R = 0xAAu;
    demo_gpio_data_0xAA = GPIO_PORTA_DATA_R;
    demo_porta_snapshot.data_written  = 0xAAu;
    demo_porta_snapshot.data_readback = demo_gpio_data_0xAA;
    demo_porta_snapshot.write_read_match =
        (demo_gpio_data_0xAA == 0xAAu) ? 1u : 0u;

    /* Write 0x55 (complementary: pins 0,2,4,6 high) */
    GPIO_PORTA_DATA_R = 0x55u;
    demo_gpio_data_0x55 = GPIO_PORTA_DATA_R;

    /* Write 0xF0 (upper nibble: pins 4,5,6,7 high) */
    GPIO_PORTA_DATA_R = 0xF0u;
    demo_gpio_data_0xF0 = GPIO_PORTA_DATA_R;

    /* Bit manipulation: set pin 3, clear pin 7, toggle pin 0 */
    /* Set bit 3 */
    GPIO_PORTA_DATA_R |= GPIO_PIN_3;

    /* Clear bit 7 */
    GPIO_PORTA_DATA_R &= (uint32)(~(uint32)GPIO_PIN_7);

    /* Toggle bit 0 */
    GPIO_PORTA_DATA_R ^= GPIO_PIN_0;

    demo_gpio_toggle_result = (uint8)(GPIO_PORTA_DATA_R & 0xFFu);
    /* Expected: 0xF0 | 0x08 = 0xF8, clear bit7 -> 0x78, toggle bit0 -> 0x79 */

    /* ---- Port B: configure pins 4-7 as outputs, 0-3 as inputs ---- */
    SYSCTL_RCGC2_R |= SYSCTL_RCGC2_GPIOB;
    GPIO_PORTB_DIR_R  = (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7);
    GPIO_PORTB_DEN_R  = GPIO_PIN_ALL;

    GPIO_PORTB_DATA_R = (GPIO_PIN_4 | GPIO_PIN_6);   /* pins 4,6 high */
    demo_portb_snapshot.data_written  = (GPIO_PIN_4 | GPIO_PIN_6);
    demo_portb_snapshot.data_readback = GPIO_PORTB_DATA_R;
    demo_portb_snapshot.write_read_match =
        (demo_portb_snapshot.data_readback ==
         demo_portb_snapshot.data_written) ? 1u : 0u;
}


/* ============================================================
   SECTION 2: Little Endian - native ARM Cortex-M3 storage
   ============================================================
   
   ARM Cortex-M3 is LITTLE ENDIAN:
   The LEAST significant byte is stored at the LOWEST address.
   
   Value: 0x12345678
   Memory layout at address A:
     A+0: 0x78  <- LSB (least significant byte) at lowest address
     A+1: 0x56
     A+2: 0x34
     A+3: 0x12  <- MSB (most significant byte) at highest address
   
   Verify in GDB:
     (gdb) x/4xb &demo_le_probe32
     gives: 0x78 0x56 0x34 0x12
   ============================================================ */
static void Demo_LittleEndian(void)
{
    /* Store a known value and inspect its byte layout */
    demo_le_probe32.word = 0x12345678u;

    /* Extract individual bytes from the union */
    demo_le_byte0 = demo_le_probe32.bytes[0];  /* 0x78 - LSB at lowest addr */
    demo_le_byte1 = demo_le_probe32.bytes[1];  /* 0x56 */
    demo_le_byte2 = demo_le_probe32.bytes[2];  /* 0x34 */
    demo_le_byte3 = demo_le_probe32.bytes[3];  /* 0x12 - MSB at highest addr*/

    /* 16-bit probe */
    demo_le_probe16.word = 0xABCDu;
    /* bytes[0] = 0xCD (LSB), bytes[1] = 0xAB (MSB) */

    /* half-word access through union - both halves */
    /* demo_le_probe32.half[0] = 0x5678, half[1] = 0x1234 */
}


/* ============================================================
   SECTION 3: Big Endian packing (network / Motorola order)
   ============================================================
   
   In automotive networking and diagnostic protocols:
   - UDS (ISO 14229), OBD-II, and many CAN signals use BIG ENDIAN
   - Ethernet frames use big endian (network byte order)
   - AUTOSAR Com module must convert between native and network order
   
   Big endian: MSB at the LOWEST address.
   
   Value: 0x12345678
   Big-endian packed array:
     buf[0] = 0x12  <- MSB first
     buf[1] = 0x34
     buf[2] = 0x56
     buf[3] = 0x78  <- LSB last
   
   Contrast with little-endian stored in memory (Section 2):
     bytes[0] = 0x78  <- opposite order!
   ============================================================ */
static void Demo_BigEndianPacking(void)
{
    /* Pack 0x12345678 in big-endian order into byte array */
    pack_be32(demo_be_packed, 0x12345678u);
    /* demo_be_packed: [0x12, 0x34, 0x56, 0x78] */

    /* Verify round-trip: unpack should recover original value */
    {
        uint32 recovered = unpack_be32(demo_be_packed);
        (void)recovered;  /* check recovered == 0x12345678 in GDB */
    }

    /* Byte swap: convert between native (little-endian) and big-endian */
    demo_bswap16_input  = 0x1234u;
    demo_bswap16_result = bswap16(demo_bswap16_input);
    /* result: 0x3412 */

    demo_bswap32_input  = 0x12345678u;
    demo_bswap32_result = bswap32(demo_bswap32_input);
    /* result: 0x78563412 */
}


/* ============================================================
   SECTION 4: CAN signal Intel vs Motorola byte order
   ============================================================
   
   In a CAN frame, a 16-bit signal at byte offset 1 (value=3000=0x0BB8):
   
   Intel (little-endian) packing:
     frame[1] = 0xB8  (LSB first)
     frame[2] = 0x0B  (MSB second)
   
   Motorola (big-endian) packing:
     frame[1] = 0x0B  (MSB first)
     frame[2] = 0xB8  (LSB second)
   
   BOTH represent the value 3000 RPM, but the bytes are reversed.
   A tool that doesn't know the byte order will read the wrong value.
   AUTOSAR ARXML specifies byte order per signal using
   BYTE-ORDER = MOTOROLA-BYTE-ORDER or BYTE-ORDER = OPAQUE.
   ============================================================ */
static void Demo_CanByteOrder(void)
{
    uint8 i;

    /* Clear frames */
    for (i = 0u; i < 8u; i++) {
        demo_can_frame_intel[i]    = 0u;
        demo_can_frame_motorola[i] = 0u;
    }

    /* Pack the same signal value in both byte orders at byte offset 1 */
    Can_PackSignal_Intel(demo_can_frame_intel,
                          1u, DEMO_SIGNAL_VALUE);
    Can_PackSignal_Motorola(demo_can_frame_motorola,
                             1u, DEMO_SIGNAL_VALUE);

    /*
     * After packing 0x0BB8:
     *
     *  Intel frame:
     *    [0]=0x00 [1]=0xB8 [2]=0x0B [3]=0x00 ...  (LSB first at byte 1)
     *
     *  Motorola frame:
     *    [0]=0x00 [1]=0x0B [2]=0xB8 [3]=0x00 ...  (MSB first at byte 1)
     *
     * Note: bytes 1 and 2 are SWAPPED between the two frames!
     */

    /* Extract and verify - both should recover 0x0BB8 = 3000 RPM */
    demo_signal_extracted_intel =
        Can_ExtractSignal_Intel(demo_can_frame_intel, 1u);

    demo_signal_extracted_motorola =
        Can_ExtractSignal_Motorola(demo_can_frame_motorola, 1u);

    demo_signals_match =
        (demo_signal_extracted_intel    == DEMO_SIGNAL_VALUE &&
         demo_signal_extracted_motorola == DEMO_SIGNAL_VALUE) ? 1u : 0u;
}


/* ============================================================
   SECTION 5: Native struct vs network-packed struct
   ============================================================
   
   The AUTOSAR Com module converts between:
   - Application data (native struct, ARM little-endian)
   - PDU payload (byte array, big-endian for most protocols)
   
   This is called "signal serialisation / deserialisation" in AUTOSAR.
   ============================================================ */
static void Demo_StructPacking(void)
{
    /* Fill native struct with values */
    demo_ecu_native.engineSpeed = 0x0BB8u;   /* 3000 RPM  */
    demo_ecu_native.coolantTemp = 0x0055u;   /* 85 deg C  */
    demo_ecu_native.odometer    = 0x0001E240u; /* 123456 km */

    /*
     * Native (little-endian) memory layout at each field:
     *   engineSpeed: bytes in RAM = B8 0B  (0x0BB8 little-endian)
     *   coolantTemp: bytes in RAM = 55 00  (0x0055 little-endian)
     *   odometer:    bytes in RAM = 40 E2 01 00 (0x0001E240 LE)
     *
     * Network (big-endian) packing for transmission:
     *   engineSpeed: bytes sent = 0B B8  (MSB first)
     *   coolantTemp: bytes sent = 00 55  (MSB first)
     *   odometer:    bytes sent = 00 01 E2 40  (MSB first)
     */

    /* Manually serialise to big-endian network format */
    demo_ecu_network.engineSpeed_hi =
        (uint8)((demo_ecu_native.engineSpeed >> 8u) & 0xFFu);
    demo_ecu_network.engineSpeed_lo =
        (uint8)(demo_ecu_native.engineSpeed & 0xFFu);

    demo_ecu_network.coolantTemp_hi =
        (uint8)((demo_ecu_native.coolantTemp >> 8u) & 0xFFu);
    demo_ecu_network.coolantTemp_lo =
        (uint8)(demo_ecu_native.coolantTemp & 0xFFu);

    demo_ecu_network.odometer_b3 =
        (uint8)((demo_ecu_native.odometer >> 24u) & 0xFFu);
    demo_ecu_network.odometer_b2 =
        (uint8)((demo_ecu_native.odometer >> 16u) & 0xFFu);
    demo_ecu_network.odometer_b1 =
        (uint8)((demo_ecu_native.odometer >>  8u) & 0xFFu);
    demo_ecu_network.odometer_b0 =
        (uint8)(demo_ecu_native.odometer & 0xFFu);

    /* Verify: deserialise back from network format */
    {
        uint16 speed_back =
            (uint16)(((uint16)demo_ecu_network.engineSpeed_hi << 8u) |
                      (uint16)demo_ecu_network.engineSpeed_lo);

        uint32 odo_back =
            ((uint32)demo_ecu_network.odometer_b3 << 24u) |
            ((uint32)demo_ecu_network.odometer_b2 << 16u) |
            ((uint32)demo_ecu_network.odometer_b1 <<  8u) |
            ((uint32)demo_ecu_network.odometer_b0);

        demo_ecu_pack_ok =
            ((speed_back == demo_ecu_native.engineSpeed) &&
             (odo_back   == demo_ecu_native.odometer)) ? 1u : 0u;
    }
}


/* ============================================================
   Demo runner
   ============================================================ */
void gpio_endian_demo_run(void)
{
    Demo_GpioRegisters();
    Demo_LittleEndian();
    Demo_BigEndianPacking();
    Demo_CanByteOrder();
    Demo_StructPacking();
}
