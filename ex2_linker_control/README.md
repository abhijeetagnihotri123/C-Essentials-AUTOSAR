# Exercise 2: Linker Script Control & Protected Memory
## ARM Cortex-M3 Memory Layout Design for Safety-Critical Systems

---

## 📚 What You'll Learn

This exercise builds directly on Exercise 1. You'll learn to:

1. **Read and understand** linker script syntax (MEMORY and SECTIONS)
2. **Control WHERE variables go** in memory using linker scripts
3. **Design memory layouts** for safety-critical systems
4. **Separate critical from non-critical data** for memory protection
5. **Verify memory placement** using objdump
6. **Understand** why AUTOSAR requires memory protection

**Prerequisites:** Complete Exercise 1 first! You need to understand memory segments.

---

## 🎯 The Problem We're Solving

### Scenario: Safety-Critical Automotive System

Imagine you're developing an AUTOSAR-based engine control unit (ECU). You have:

**Critical Data** (must NEVER be corrupted):
- Calibration values (sensor offsets, fuel mixture ratios)
- Safety state machines (airbag deployment logic)
- Watchdog timeouts
- CRC checksums

**Normal Data** (can be temporarily corrupted):
- Loop counters
- Temporary buffers
- Non-critical statistics

**The Question:**
> "What happens if a bug causes a buffer overflow in normal data?"

<details>
<summary>Think about it before revealing...</summary>

**Without memory protection:**
- Buffer overflow in `temp_buffer` could overwrite `calibration_sensor_offset`
- Wrong calibration → wrong sensor reading → engine damage or safety hazard!
- **All variables are mixed together in RAM**

**With memory protection:**
- Protected data is in a **separate memory region**
- Buffer overflow in normal RAM **cannot reach** protected RAM
- Critical data remains safe even if normal code has bugs!
</details>

---

## 🔍 Understanding Linker Scripts

Before diving in, let's understand what a linker script does.

### What is a Linker Script?

**Question for you:** You know that the compiler converts `.c` → `.o` files. But what creates the final `.elf` executable?

<details>
<summary>Check your understanding</summary>

**The linker!**

1. **Compiler** creates object files (`.o`) with unresolved addresses
2. **Linker** combines all `.o` files and assigns real addresses
3. **Linker script** (`.ld` file) tells the linker WHERE to put things

Think of it like organizing a warehouse:
- Compiler: Packages items into boxes
- Linker: Arranges boxes on shelves
- Linker script: The warehouse floor plan!
</details>

### Linker Script Structure

Open `linker_scripts/linker_basic.ld`. You'll see two main sections:

**1. MEMORY Directive**
```ld
MEMORY
{
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 256K
    SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 64K
}
```

**What does this mean?**

Try to answer before looking:
- What does `ORIGIN` specify?
- What does `LENGTH` specify?
- What does `(rx)` mean?
- Why are there two regions?

<details>
<summary>Check your answers</summary>

**MEMORY defines available hardware memory:**

- `ORIGIN`: Starting address of the region
- `LENGTH`: Size of the region
- `(rx)`: Permissions
  - `r` = readable
  - `w` = writable
  - `x` = executable

**Why two regions?**
- `FLASH`: Non-volatile, read-only → store code and const data
- `SRAM`: Volatile, read-write → store variables
</details>

**2. SECTIONS Directive**
```ld
SECTIONS
{
    .text : { *(.text) } > FLASH
    .data : { *(.data) } > SRAM AT > FLASH
    .bss  : { *(.bss)  } > SRAM
}
```

**What does this mean?**

- `.text` section → goes to FLASH
- `.data` section → runs from SRAM, but stored in FLASH
- `.bss` section → only in SRAM

**Question:** Why does `.data` say `> SRAM AT > FLASH`?

<details>
<summary>Think about initialization...</summary>

Variables in `.data` have **initial values**:
```c
uint32_t error_count = 100;  // Initial value: 100
```

**Two addresses needed:**
1. **Runtime address**: Where it lives in SRAM (0x2000XXXX)
2. **Load address**: Where initial value (100) is stored in FLASH

The startup code copies from FLASH → SRAM before main() runs!
</details>

---

## 🚀 Part 1: Build with Basic Linker Script

Let's start by building with the simple linker script from Exercise 1.

### Step 1: Build

```bash
make basic
```

You should see output like:
```
Building with BASIC linker script
...
text    data    bss
 XXX      YY     ZZ
```

### Step 2: Examine Variable Placement

```bash
cat analysis/basic/variables.txt
```

Look for these variables:
- `safety_state`
- `calibration_sensor_offset`
- `loop_counter`
- `temp_buffer`

**Record their addresses:**

| Variable | Address | In which region? |
|----------|---------|------------------|
| safety_state | 0x________ | ? |
| calibration_sensor_offset | 0x________ | ? |
| loop_counter | 0x________ | ? |
| temp_buffer | 0x________ | ? |

**Questions:**
1. Are all addresses in the range 0x20000000-0x2000FFFF?
2. Are protected and normal variables mixed together?
3. How far apart are safety_state and loop_counter?

---

## 🔒 Part 2: Build with Protected Linker Script

Now let's see memory protection in action!

### Step 1: Examine the Protected Linker Script

**Before building**, open `linker_scripts/linker_protected.ld` and find:

```ld
MEMORY
{
    FLASH (rx)         : ORIGIN = 0x00000000, LENGTH = 256K
    PROTECTED_RAM (rw) : ORIGIN = 0x20000000, LENGTH = 8K
    NORMAL_RAM (rwx)   : ORIGIN = 0x20002000, LENGTH = 48K
    STACK_RAM (rw)     : ORIGIN = 0x2000E000, LENGTH = 8K
}
```

**Question:** How did we divide the 64KB SRAM?

Calculate:
- PROTECTED_RAM = _____ KB
- NORMAL_RAM = _____ KB
- STACK_RAM = _____ KB
- Total = _____ KB (should be 64KB!)

<details>
<summary>Check your math</summary>

- PROTECTED_RAM = 8KB (0x2000 bytes)
- NORMAL_RAM = 48KB (0xC000 bytes)
- STACK_RAM = 8KB (0x2000 bytes)
- Total = 64KB ✓
</details>

### Step 2: Understand the Section Rules

Find this in `linker_protected.ld`:

```ld
.protected_data :
{
    *(.data.protected)
    *(.data.safety*)
    *(.data.*_protected)
    *(.data.calibration*)
} > PROTECTED_RAM AT > FLASH
```

**What does this pattern matching mean?**

The linker looks at each variable and checks if its name matches:
- `.data.safety*` → matches `safety_state`, `safety_event_count`
- `.data.calibration*` → matches `calibration_sensor_offset`
- `.data.*_protected` → matches `watchdog_timeout_protected`

**These variables go to PROTECTED_RAM!**

### Step 3: Build and Compare

```bash
make protected
```

Now examine:
```bash
cat analysis/protected/variables.txt
```

**Record the NEW addresses:**

| Variable | Basic Address | Protected Address | Change? |
|----------|--------------|-------------------|---------|
| safety_state | 0x________ | 0x________ | ? |
| calibration_sensor_offset | 0x________ | 0x________ | ? |
| loop_counter | 0x________ | 0x________ | ? |
| temp_buffer | 0x________ | 0x________ | ? |

**Analysis Questions:**

1. Did `safety_state` move to a lower address (near 0x20000000)?
2. Did `loop_counter` stay at a higher address (near 0x20002000)?
3. What's the distance between them now?

<details>
<summary>What you should observe</summary>

**With protected linker:**
- `safety_state` → 0x20000XXX (PROTECTED_RAM)
- `loop_counter` → 0x20002XXX (NORMAL_RAM)
- **Separation: ~8KB (0x2000 bytes)**

**Same C code, different memory layout!**
The linker script controlled everything.
</details>

---

## 🔬 Part 3: Side-by-Side Comparison

Run the comparison:

```bash
make compare
```

This builds **both versions** and shows you the differences!

**Study the output carefully:**

```
BASIC VERSION:
  safety_state      @ 0x20000XXX  .data
  loop_counter      @ 0x20000YYY  .data

PROTECTED VERSION:
  safety_state      @ 0x20000XXX  .protected_data
  loop_counter      @ 0x20002YYY  .data
```

**What changed?**

1. **Section name**: `.data` → `.protected_data`
2. **Address**: Both in 0x2000XXXX → Now separated by region
3. **Memory region**: Both in SRAM → Now in different RAM regions

---

## 💡 Part 4: Understanding the Magic

### How Does Naming Control Placement?

Look at `src/memory_demo.c`:

```c
// This variable's NAME matters!
uint32_t safety_state = 0xCA11AB1E;  // "CALIBABLE" in hex - all valid hex digits!
```

**The linker script pattern matching:**

```ld
*(.data.safety*)  ← Matches "safety_state"
```

**Question:** What would happen if you renamed it to `my_state`?

<details>
<summary>Try to predict</summary>

**Answer:** It would go to NORMAL_RAM!

Why? Because "my_state" doesn't match any protected patterns:
- ✗ Doesn't match `.data.safety*`
- ✗ Doesn't match `.data.calibration*`
- ✗ Doesn't match `.data.*_protected`

So it falls through to the catch-all: `*(.data)` → NORMAL_RAM
</details>

### Experiment: Change a Variable Name

1. Open `src/memory_demo.c`
2. Find: `uint32_t safety_state = 0xCA11AB1E;`
3. Change to: `uint32_t my_state = 0xCA11AB1E;`
4. Rebuild: `make protected`
5. Check: `cat analysis/protected/variables.txt | grep my_state`

**What happened?** Where did `my_state` end up?

---

## ✏️ Hands-On Exercises

### Exercise 2A: Add a New Protected Variable ⭐

**Task:** Add a new variable that should be protected.

**Requirements:**
- Name it `safety_timeout`
- Initialize it to 5000
- Make sure it goes to PROTECTED_RAM

**Steps:**
1. Edit `src/memory_demo.c`
2. Add your variable in the "PROTECTED DATA" section
3. Rebuild with `make protected`
4. Verify placement: `grep safety_timeout analysis/protected/variables.txt`

**Questions:**
- What address did it get?
- Is it in PROTECTED_RAM (0x20000000-0x20001FFF)?
- What naming pattern matched it?

---

### Exercise 2B: Redesign Memory Layout ⭐⭐

**Task:** Modify the linker script to change memory region sizes.

**Scenario:** You need:
- More space for protected data (12KB instead of 8KB)
- Less space for normal data (44KB instead of 48KB)

**Steps:**
1. Open `linker_scripts/linker_protected.ld`
2. Find the MEMORY directive
3. Modify the LENGTH values
4. **Hint:** Make sure addresses don't overlap!

**Before you change anything, calculate:**
- New PROTECTED_RAM: ORIGIN = 0x20000000, LENGTH = _____ KB
- New NORMAL_RAM: ORIGIN = 0x________, LENGTH = _____ KB
- New STACK_RAM: ORIGIN = 0x________, LENGTH = 8K

**After modifying, rebuild and verify:**
```bash
make clean
make protected
cat analysis/protected/sections.txt
```

Did the sections resize correctly?

---

### Exercise 2C: Find the Vulnerability ⭐⭐⭐

**Thought Experiment:**

Look at `src/memory_demo.c`, function `demonstrate_overflow_risk()`.

**Imagine this code:**
```c
uint8_t buffer[16];           // 16-byte buffer in NORMAL_RAM
memcpy(buffer, data, 100);    // Oops! Copying 100 bytes!
```

**Questions:**

1. **With linker_basic.ld:**
   - Buffer overflows by 84 bytes (100 - 16)
   - Could it overwrite `safety_state`?
   - How would you know?

2. **With linker_protected.ld:**
   - Buffer overflows by 84 bytes
   - Can it reach `safety_state`?
   - Why or why not?

3. **Memory Protection:**
   - Draw the memory layout on paper
   - Mark where buffer is
   - Mark where safety_state is
   - How much separation is there?

<details>
<summary>Reveal the analysis</summary>

**With basic linker:**
- All variables mixed in 0x20000000-0x2000FFFF
- Buffer and safety_state might be only a few bytes apart!
- **Overflow CAN corrupt critical data**

**With protected linker:**
- Buffer in NORMAL_RAM (0x20002000+)
- safety_state in PROTECTED_RAM (0x20000000-0x20001FFF)
- **Minimum 8KB separation**
- **Overflow CANNOT reach protected data!**

Plus, with MPU enabled, PROTECTED_RAM can be set read-only → hardware protection!
</details>

---

## 🎓 Deep Dive Questions

### Question 1: Linker vs Compiler

**What's the difference between these two approaches?**

**Approach A: Using `__attribute__((section()))`** (not used in this exercise)
```c
uint32_t critical_data __attribute__((section(".protected"))) = 100;
```

**Approach B: Using naming conventions** (this exercise)
```c
uint32_t safety_critical_data = 100;  // Linker pattern matches "safety_"
```

**Discuss:**
- Which is more explicit?
- Which is easier to maintain?
- Which is more AUTOSAR-like?
- When would you use each?

---

### Question 2: Memory Protection Unit (MPU)

The linker script **prepares** the memory layout, but doesn't **enforce** protection.

**How would you actually protect PROTECTED_RAM?**

<details>
<summary>Research hint</summary>

Look up ARM Cortex-M3 MPU (Memory Protection Unit).

**Basic idea:**
1. Linker creates separated regions (this exercise!)
2. At startup, configure MPU registers
3. Tell MPU: "PROTECTED_RAM is read-only after init"
4. Hardware enforces protection
5. Any write to PROTECTED_RAM → HardFault exception!

**Would you like to implement MPU configuration in a future exercise?**
</details>

---

### Question 3: AUTOSAR MemMap

In real AUTOSAR, you'll see:

```c
#define MEMMAP_START_SEC_VAR_INIT_SAFETY
#include "MemMap.h"

uint32_t Safety_State = 0;

#define MEMMAP_STOP_SEC_VAR_INIT_SAFETY  
#include "MemMap.h"
```

**How does this relate to what you learned?**

<details>
<summary>Think about it</summary>

**This exercise is the foundation!**

- AUTOSAR MemMap macros generate section attributes
- These sections are defined in... the linker script!
- Same concept, just more automated
- You now understand what MemMap is doing under the hood

**Preview:** Exercise 22 will cover full AUTOSAR MemMap
</details>

---

## ✅ Self-Check

You've mastered this exercise when you can:

- [ ] Explain what a linker script does
- [ ] Read MEMORY and SECTIONS directives
- [ ] Predict where a variable will be placed based on its name
- [ ] Modify linker script memory regions
- [ ] Build with different linker scripts and compare results
- [ ] Use objdump to verify memory placement
- [ ] Explain why memory protection matters for safety
- [ ] Complete all three hands-on exercises

---

## 🔗 Connection to Exercise 1

**Exercise 1** taught you:
- Memory segments exist (CODE, CONST, DATA, BSS)
- Variables go to Flash or RAM
- Const saves RAM

**Exercise 2** taught you:
- **YOU can control** where variables go
- **Linker script** is the tool
- **Multiple RAM regions** for safety
- **Pattern matching** for automatic placement

**Together:**
- Ex1: Understanding memory segments
- Ex2: Controlling memory placement
- Next: Using this for real AUTOSAR patterns!

---

## 📚 Additional Resources

- ARM Cortex-M3 Memory Map Documentation
- GNU Linker (ld) Manual - MEMORY and SECTIONS
- AUTOSAR Memory Mapping specification
- ISO 26262 Memory Protection Requirements

---

## 🆘 Troubleshooting

### "Linker error: region PROTECTED_RAM overflowed"

**Cause:** Too many variables in PROTECTED_RAM section

**Fix:** Either:
1. Increase PROTECTED_RAM size in linker script
2. Move some variables to NORMAL_RAM (rename them)
3. Review which variables truly need protection

### "Variables still in wrong section"

**Checklist:**
1. Did you rebuild? (`make clean` then `make protected`)
2. Check variable naming - does it match a pattern?
3. Look at linker script - is pattern correct?
4. Verify with objdump, not assumptions!

---

**Excellent work on completing Exercise 2!** 🎯

You now understand how to **design memory layouts** for safety-critical systems - a crucial skill for AUTOSAR development!

**Ready for Exercise 3?** (Stack growth demonstration)
