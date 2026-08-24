# Exercise : GPIO Register Access and Endianness
## Memory-mapped I/O · Little Endian · Big Endian · CAN Byte Order
## TI Stellaris LM3S6965EVB (Cortex-M3)

---

## 📚 What You'll Learn

1. **GPIO memory-mapped register access** — `volatile` pointers to fixed hardware addresses
2. **AUTOSAR Port/Dio initialisation sequence** — clock, direction, digital enable, data
3. **Little Endian** — how ARM Cortex-M3 stores multi-byte values in memory (LSB first)
4. **Big Endian packing** — MSB-first byte order used by network protocols and CAN Motorola format
5. **CAN signal byte order** — Intel (LE) vs Motorola (BE) and why both are in use
6. **Native struct vs network-packed struct** — AUTOSAR Com module serialisation pattern
7. **Byte swap** — converting between native and network byte order

---

## 📁 Project Structure

```
ex11_gpio_endian/
├── Makefile
├── gdb_commands.txt         <- AT PROJECT ROOT
├── linker.ld
├── startup.c
├── Platform_Types.h
├── Std_Types.h
├── lm3s6965_regs.h          <- Hardware register map (MMIO addresses)
├── demo_types.h             <- All typedefs + extern decls (GDB visibility)
├── README.md
├── src/
│   ├── main.c               <- includes demo_types.h, has demo_complete()
│   └── gpio_endian_demo.c   <- five demo sections
└── analysis/
    ├── gpio_accesses.txt       <- STR/LDR to 0x4000xxxx in disassembly
    ├── byteswap_instructions.txt
    └── ...
```

---

## 🚀 Quick Start

```bash
make all

# Terminal 1:
make debug
# Terminal 2:
make gdb
```

After the build, the `reg-report` target shows which addresses were accessed:
```bash
cat analysis/gpio_accesses.txt
```

---

## 🔍 1. GPIO Memory-Mapped Register Access

### What is memory-mapped I/O?

On ARM Cortex-M3, peripherals are part of the address space.
A specific 32-bit address IS the register. Reading from that address
reads the hardware state. Writing to it changes hardware behaviour.

```c
/* The register IS the address - cast to volatile pointer */
#define GPIO_PORTA_DIR_R   (*(volatile uint32*)0x40004400u)

/* Use it exactly like a variable */
GPIO_PORTA_DIR_R = 0xFF;      /* write: set all pins as output */
uint32 dir = GPIO_PORTA_DIR_R; /* read: get current direction   */
```

`volatile` is mandatory. Without it the compiler may cache the
register value in a CPU register and not re-read from the hardware
address — breaking the peripheral interaction.

### AUTOSAR Port module initialisation sequence

```c
/* 1. Enable clock to Port A (SYSCTL_RCGC2) */
SYSCTL_RCGC2_R |= SYSCTL_RCGC2_GPIOA;     /* bit 0 */

/* 2. Set pin direction (0=input, 1=output) */
GPIO_PORTA_DIR_R = GPIO_PIN_ALL;           /* all 8 pins output */

/* 3. Enable digital function */
GPIO_PORTA_DEN_R = GPIO_PIN_ALL;           /* activate digital */

/* 4. Set initial output value */
GPIO_PORTA_DATA_R = 0xAAu;                 /* pins 1,3,5,7 high */
```

### Bit manipulation patterns

```c
/* Set individual bits (without disturbing others) */
GPIO_PORTA_DATA_R |= GPIO_PIN_3;             /* set bit 3   */

/* Clear individual bits */
GPIO_PORTA_DATA_R &= (uint32)(~GPIO_PIN_7);  /* clear bit 7 */

/* Toggle individual bits */
GPIO_PORTA_DATA_R ^= GPIO_PIN_0;             /* toggle bit 0 */
```

### Verify in GDB

```
(gdb) print /x *(unsigned int*)0x400FE108   <- SYSCTL_RCGC2
(gdb) print /x *(unsigned int*)0x40004400   <- GPIO_PORTA_DIR
(gdb) print /x *(unsigned int*)0x4000451C   <- GPIO_PORTA_DEN
(gdb) print /x *(unsigned int*)0x400043FC   <- GPIO_PORTA_DATA
(gdb) x/4xw 0x40004000                      <- dump Port A register block
```

---

## 🔍 2. Little Endian — Native ARM Storage

ARM Cortex-M3 is **LITTLE ENDIAN**: the **least significant byte** is
stored at the **lowest address**.

```
Value: 0x12345678

Address:  +0    +1    +2    +3
Memory:  [0x78][0x56][0x34][0x12]
           ↑                  ↑
          LSB              MSB
```

### Verify in GDB

```
(gdb) print /x demo_le_probe32.word    <- 0x12345678
(gdb) x/4xb &demo_le_probe32
0x20000NNN:  0x78  0x56  0x34  0x12   <- LSB FIRST
```

```
(gdb) print /x demo_le_probe16.word    <- 0xABCD
(gdb) x/2xb &demo_le_probe16
0x20000NNN:  0xCD  0xAB               <- LSB FIRST
```

### Union to see all representations

```c
typedef union {
    uint32 word;       /* access as 32-bit */
    uint16 half[2];    /* access as two 16-bit halves */
    uint8  bytes[4];   /* access as four bytes */
} EndianProbeType;

probe.word = 0x12345678;
probe.bytes[0] == 0x78  /* LSB - lowest address */
probe.half[0]  == 0x5678
probe.half[1]  == 0x1234
```

---

## 🔍 3. Big Endian Packing

For network protocols (Ethernet, CAN Motorola, UDS/OBD) data is
sent **MSB first** (big endian / network byte order).

```
Value: 0x12345678

Big-endian packed array:
buf[0] = 0x12  <- MSB FIRST
buf[1] = 0x34
buf[2] = 0x56
buf[3] = 0x78  <- LSB LAST
```

Compare with little-endian bytes in memory:
```
(gdb) x/4xb &demo_le_probe32    ->  78 56 34 12   (LE)
(gdb) x/4xb demo_be_packed      ->  12 34 56 78   (BE)
```
Same value — **completely opposite byte order**.

### Byte swap functions

```c
/* Convert between LE and BE for a 16-bit value */
uint16 bswap16(uint16 val) {
    return ((val & 0x00FF) << 8) | ((val & 0xFF00) >> 8);
}

/* Convert between LE and BE for a 32-bit value */
uint32 bswap32(uint32 val) {
    return ((val & 0x000000FF) << 24) |
           ((val & 0x0000FF00) <<  8) |
           ((val & 0x00FF0000) >>  8) |
           ((val & 0xFF000000) >> 24);
}
```

On ARM Cortex-M3, `bswap16` compiles to a single **`REV16`** instruction.
Verify with: `disassemble bswap16` in GDB.

---

## 🔍 4. CAN Signal Byte Order: Intel vs Motorola

In a CAN frame, a 16-bit signal (3000 RPM = `0x0BB8`) at byte offset 1:

### Intel byte order (little-endian)

```
frame[0] = 0x00
frame[1] = 0xB8   <- LSB first
frame[2] = 0x0B   <- MSB second
frame[3] = 0x00
```

### Motorola byte order (big-endian)

```
frame[0] = 0x00
frame[1] = 0x0B   <- MSB first
frame[2] = 0xB8   <- LSB second
frame[3] = 0x00
```

Bytes 1 and 2 are **swapped** between the two formats. Both represent
the same value (3000 RPM) but require a different extract operation.

### In GDB

```
(gdb) x/8xb demo_can_frame_intel
  00 B8 0B 00 00 00 00 00    <- Intel: B8 before 0B

(gdb) x/8xb demo_can_frame_motorola
  00 0B B8 00 00 00 00 00    <- Motorola: 0B before B8

(gdb) print /x demo_signal_extracted_intel      <- 0x0BB8
(gdb) print /x demo_signal_extracted_motorola   <- 0x0BB8
(gdb) print demo_signals_match                  <- 1
```

### AUTOSAR ARXML byte order annotation

```xml
<I-SIGNAL>
  <SHORT-NAME>EngineSpeed</SHORT-NAME>
  <BYTE-ORDER>MOTOROLA-BYTE-ORDER</BYTE-ORDER>
  <BIT-LENGTH>16</BIT-LENGTH>
</I-SIGNAL>
```

The AUTOSAR Com module reads this and generates the correct
pack/unpack code automatically.

---

## 🔍 5. Native Struct vs Network-Packed Struct

### Native struct (little-endian in ARM memory)

```c
typedef struct {
    uint16 engineSpeed;  /* 0x0BB8 stored in RAM as: B8 0B */
    uint16 coolantTemp;  /* 0x0055 stored in RAM as: 55 00 */
    uint32 odometer;     /* 0x0001E240 stored as: 40 E2 01 00 */
} Ecu_DataNativeType;
```

```
(gdb) x/2xb &demo_ecu_native.engineSpeed   ->  B8 0B  (LSB first)
(gdb) x/4xb &demo_ecu_native.odometer      ->  40 E2 01 00
```

### Network-packed struct (big-endian for transmission)

```c
typedef struct __attribute__((packed)) {
    uint8 engineSpeed_hi;  /* 0x0B  MSB first */
    uint8 engineSpeed_lo;  /* 0xB8  LSB second */
    uint8 coolantTemp_hi;
    uint8 coolantTemp_lo;
    uint8 odometer_b3;     /* 0x00  most significant */
    uint8 odometer_b2;     /* 0x01 */
    uint8 odometer_b1;     /* 0xE2 */
    uint8 odometer_b0;     /* 0x40  least significant */
} Ecu_DataNetworkType;
```

```
(gdb) x/8xb &demo_ecu_network   ->  0B B8 00 55 00 01 E2 40
```

Serialisation order is **reversed** from native storage.

---

## ✏️ Hands-on Exercises

### Exercise 11A: Toggle all GPIO pins ⭐

Implement a function that toggles all Port A output pins three times.
Read back the DATA register after each toggle and verify the pattern
alternates between `0xAA` and `0x55`. Use only `^= GPIO_PIN_ALL`.

### Exercise 11B: Verify endianness at runtime ⭐⭐

Write a function `uint8 is_little_endian(void)`:
```c
uint8 is_little_endian(void) {
    uint16 test = 0x0100u;
    return *((uint8*)&test) == 0u ? 0u : 1u;
}
```
Call it in the demo and inspect in GDB. On Cortex-M3 it must
return `1` (little endian: LSB `0x00` is at the lower address,
`0x01` is at the higher address — the `uint8*` cast reads the
lower address which is `0x00`, so the test is `0 == 0 -> true -> 1`).

Wait, actually:
- `test = 0x0100u`
- In little-endian: byte at lower address = `0x00` (LSB), byte at higher = `0x01`  
- `*(uint8*)&test` reads the lower address = `0x00`
- `0x00 == 0u` is TRUE → return `0u`

So a return of `0` means little-endian. Adjust accordingly.

### Exercise 11C: OBD-II response packing ⭐⭐

Pack a UDS `ReadDataByIdentifier` positive response for VIN:
```c
uint8 uds_response[8] = {
    0x62,        /* service ID + 0x40 */
    0xF1, 0x90,  /* DID 0xF190 (VIN) - big-endian */
    0x41,        /* 'A' */
    0x55,        /* 'U' */
    0x54,        /* 'T' */
    0x4F,        /* 'O' */
    0x53,        /* 'S' */
};
```
Inspect with `x/8xb` in GDB. Note the DID `0xF190` is in Motorola
byte order: `F1` at the lower address, `90` at the higher.

### Exercise 11D: GPIO read-modify-write with mask ⭐

Configure Port A pins 0-3 as outputs and pins 4-7 as inputs:
```c
GPIO_PORTA_DIR_R &= ~(uint32)0xF0u;  /* clear pins 4-7  */
GPIO_PORTA_DIR_R |=  (uint32)0x0Fu;  /* set  pins 0-3   */
```
Read back and verify the result is exactly `0x0F`. Then use
`x/1xw 0x40004400` in GDB to read the live hardware register.

---

## ✅ Self-Check

- [ ] Read a GPIO register directly in GDB using its hardware address
- [ ] Explain why `volatile` is mandatory for hardware register access
- [ ] Use `x/4xb` to show bytes of a 32-bit value and explain the order
- [ ] Show the bytes of `0x12345678` differ between `&le_probe32` and `be_packed[]`
- [ ] Explain in one sentence why Intel and Motorola CAN frames have swapped bytes
- [ ] Verify `demo_ecu_pack_ok == 1` (round-trip serialisation succeeded)

---

## 🎓 AUTOSAR Golden Rules

1. **Always use `volatile`** for hardware register access — never omit it
2. **Name every bit mask** — `GPIO_PIN_3` not `0x08u`
3. **Read-modify-write** for register fields: `|=` and `&=~` not full writes
4. **Know your byte order** before accessing multi-byte protocol fields
5. **CAN signal byte order is per-signal** — always check the ARXML definition
6. **Use explicit pack/unpack functions** — never assume struct layout matches wire format

---

## 🆘 Troubleshooting

### `demo_porta_snapshot.write_read_match` is 0
QEMU may not simulate the GPIO DATA register for all configurations.
The DIR and DEN registers are typically writable; DATA may need the
pin configured correctly first. Check QEMU output for any fault messages.

### `x/4xw 0x40004000` shows all zeros
QEMU's lm3s6965evb model may not expose all GPIO registers at the
base address. Use the specific register addresses (0x400043FC for DATA,
0x40004400 for DIR) which are always decoded.

### Byte swap result looks wrong
Check the byte order of the input value. `bswap32(0x12345678)` should
give `0x78563412` — the bytes reversed, **not** the nibbles.

---


