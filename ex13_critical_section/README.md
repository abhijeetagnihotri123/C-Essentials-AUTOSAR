# Exercise : Critical Sections in AUTOSAR
## ARM Cortex-M3 PRIMASK · SchM API · Race Conditions · Nested Sections
## TI Stellaris LM3S6965EVB (Cortex-M3)

---

## 📚 What You'll Learn

1. **ARM Cortex-M3 PRIMASK register** — the hardware mechanism behind critical sections
2. **AUTOSAR SchM API** — `SchM_Enter_<Module>_<Area>` / `SchM_Exit_<Module>_<Area>`
3. **Race condition** — read-modify-write corruption without protection
4. **Protected access** — SchM critical section eliminates the race
5. **CAN TX ring buffer** — producer/consumer protection
6. **ADC result buffer** — torn-read prevention


---

## 📁 Project Structure

```
ex10_critical_section/
├── Makefile
├── gdb_commands.txt         <- AT PROJECT ROOT
├── linker.ld
├── startup.c
├── Platform_Types.h
├── Std_Types.h
├── SchM.h                   <- AUTOSAR SchM API + ARM PRIMASK primitives
├── demo_types.h             <- All typedefs + extern decls (GDB visibility)
├── README.md
├── src/
│   ├── main.c               <- includes demo_types.h, has demo_complete()
│   └── critical_section_demo.c  <- all seven demo sections
└── analysis/
    ├── primask_instructions.txt       <- MRS/MSR/CPSID/CPSIE from disassembly
    ├── critical_section_demo_preprocessed.c  <- SchM macros expanded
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

After the build, inspect two key analysis files:

```bash
# See the actual ARM instructions the compiler generated:
cat analysis/primask_instructions.txt

# See how SchM macros expand to real assembly:
grep -A5 'can_tx_saved_primask' analysis/critical_section_demo_preprocessed.c
```

---

## 🔍 1. ARM Cortex-M3 PRIMASK Register

PRIMASK is a 1-bit register in the Cortex-M3 special register bank:

```
PRIMASK bit 0:
  0 = all maskable interrupts ENABLED  (normal operation)
  1 = all maskable interrupts DISABLED (critical section active)
```

### The three ARM instructions

| Instruction       | Effect                    | C intrinsic                             |
| ----------------- | ------------------------- | --------------------------------------- |
| `MRS Rn, PRIMASK` | Copy PRIMASK → Rn         | `__asm("mrs %0, primask" : "=r"(val))`  |
| `MSR PRIMASK, Rn` | Copy Rn → PRIMASK         | `__asm("msr primask, %0" : : "r"(val))` |
| `CPSID i`         | Set PRIMASK = 1 (disable) | `__asm("cpsid i")`                      |
| `CPSIE i`         | Set PRIMASK = 0 (enable)  | `__asm("cpsie i")`                      |

`CPSID i` and `CPSIE i` are convenient shortcuts but they **always set to 1 or 0**. For nested critical sections this is wrong — see Section 7.

### In GDB

```
(gdb) print demo_primask_before_disable   <- 0 (enabled)
(gdb) print demo_primask_after_disable    <- 1 (disabled)
(gdb) print demo_primask_after_restore    <- 0 (restored)
```

---

## 🔍 2. AUTOSAR SchM Critical Section API

AUTOSAR drivers **never** call `cpsid`/`cpsie` directly. They call the Schedule Manager API:

```c
SchM_Enter_<ModuleName>_<ExclusiveAreaName>();
/* ... protected code ... */
SchM_Exit_<ModuleName>_<ExclusiveAreaName>();
```

### Why this indirection?

1. **OS independence:** The RTE or OS implements the macros. On a full AUTOSAR OS they might use a spinlock or suspend all ISRs up to a certain level. On bare-metal they disable all interrupts via PRIMASK.
2. **Static analysis:** Tools can verify every `Enter` has a matching `Exit`.
3. **Portability:** Driver code is identical for bare-metal and OS environments.

### Implementation in `SchM.h` (this exercise)

```c
#define SchM_Enter_Can_TX_BUFFER_AREA()   \
    do {                                  \
        can_tx_saved_primask =            \
            SchM_EnterCritical();         \
    } while (0)

#define SchM_Exit_Can_TX_BUFFER_AREA()    \
    do {                                  \
        SchM_ExitCritical(                \
            can_tx_saved_primask);        \
    } while (0)
```

Where `SchM_EnterCritical()` saves PRIMASK and sets CPSID, and `SchM_ExitCritical()` restores the saved value.

### See the expansion

```bash
grep -B1 -A6 'can_tx_saved_primask' analysis/critical_section_demo_preprocessed.c
```

---

## 🔍 3. Race Condition: Read-Modify-Write

The classic embedded race:

```
TASK:         read value (= 10)
              *** ISR fires ***
ISR:          read value (= 10)
              value = 10 + 1 = 11
              write 11
              *** ISR returns ***
TASK:         value = 10 + 1 = 11  (stale read!)
              write 11
```

One increment was lost. The counter reached 11 instead of 12.

```c
/* WRONG: unprotected read-modify-write */
temp = counter.value;    /* READ  - ISR can fire HERE */
temp = temp + 1u;        /* MODIFY */
counter.value = temp;    /* WRITE  - ISR's update overwritten */
```

### Verify in GDB

```
(gdb) print demo_race_corruption_flag          <- 1 (race occurred)
(gdb) print demo_unprotected_counter.value     <- less than expected
(gdb) print demo_unprotected_counter.expected  <- 20
```

---

## 🔍 4. Protected Access: SchM Critical Section

Wrapping the read-modify-write in a critical section prevents any ISR from interleaving:

```c
/* CORRECT: protected read-modify-write */
SchM_Enter_Demo_SHARED_RESOURCE();   /* PRIMASK = 1, ISR cannot fire */

temp = counter.value;   /* READ  - ISR blocked */
temp = temp + 1u;       /* MODIFY */
counter.value = temp;   /* WRITE  - ISR blocked */

SchM_Exit_Demo_SHARED_RESOURCE();    /* PRIMASK = 0, ISR can fire now */
/* ISR fires here safely - between complete operations */
```

### Verify in GDB

```
(gdb) print demo_protected_no_corruption       <- 1 (no race)
(gdb) print demo_protected_counter.value       <- 20 (correct)
(gdb) print demo_protected_counter.expected    <- 20
```

---

## 🔍 5 & 6. CAN TX Buffer and ADC Buffer

### CAN TX ring buffer (producer/consumer)

```
TASK (producer):  Can_TxBuf_Enqueue()  -> modifies head, count
ISR  (consumer):  Can_TxBuf_Dequeue()  -> modifies tail, count
```

`count` is modified by both sides. Without protection, the task might read `count = 3`, ISR decrements to `2`, task writes back `count = 4` (wrong!). `SchM_Enter_Can_TX_BUFFER_AREA()` guards the entire enqueue/dequeue operation.

### ADC result buffer (ISR writer, task reader)

A 16-bit result write + flag update spans two instructions on Cortex-M3. If an ISR fires between the write and the flag update, the task reads a flag that doesn't match the result. `SchM_Enter_Adc_RESULT_AREA()` keeps the write and flag update atomic.

---

## ✏️ Hands-on Exercises

### Exercise 10A: Verify PRIMASK in real time ⭐

Add a breakpoint inside `SchM_EnterCritical` (or just after `cpsid i`) and read the register directly in GDB:

```
(gdb) break SchM_EnterCritical
(gdb) continue
(gdb) info registers
```

Observe the PRIMASK field change from 0x00000000 to 0x00000001.

### Exercise 10B: Measure critical section duration ⭐⭐

Add a cycle counter around the critical section using the Cortex-M3 DWT (Data Watchpoint and Trace) unit:

```c
#define DWT_CYCCNT  (*(volatile uint32*)0xE0001004)
#define DWT_CTRL    (*(volatile uint32*)0xE0001000)

uint32 t_start, t_end;
DWT_CTRL |= 1u;           /* enable cycle counter */
t_start = DWT_CYCCNT;

SchM_Enter_Can_TX_BUFFER_AREA();
/* ... work ... */
SchM_Exit_Can_TX_BUFFER_AREA();

t_end = DWT_CYCCNT;
uint32 cycles = t_end - t_start;
```

Inspect `cycles` in GDB and read the AUTOSAR guideline: critical sections should be as short as possible (target < 1 µs on typical automotive MCUs).

### Exercise 10C: Add a new exclusive area ⭐⭐

Add `SchM_Enter_Port_PIN_AREA` and `SchM_Exit_Port_PIN_AREA` to `SchM.h`. Create a `Port_PinStateType` variable shared between a simulated ISR and a task. Demonstrate that the task's GPIO toggle is atomic when wrapped in the new exclusive area.

### Exercise 10D: Interrupt priority levels ⭐⭐⭐

Cortex-M3 has 8 priority levels. PRIMASK blocks ALL maskable interrupts (level 0–7). BASEPRI blocks only interrupts at or below a priority threshold.

Change `SchM_EnterCritical` to use BASEPRI instead of PRIMASK, so only low-priority ISRs are blocked while high-priority safety ISRs (e.g. watchdog, NMI) remain active:

```c
/* Block only priorities >= 4 (leave 0-3 active) */
static inline uint32 SchM_EnterCritical_Selective(void)
{
    uint32 saved;
    __asm volatile("mrs %0, basepri" : "=r"(saved));
    __asm volatile("msr basepri, %0" : : "r"(0x40u));  /* level 4 */
    return saved;
}
```

---

## ✅ Self-Check

- [ ] Read PRIMASK value before and after `cpsid i` in GDB and explain the change
- [ ] Identify the exact instruction in disassembly where the interrupt disable occurs
- [ ] Run `make preprocess` and find where `SchM_Enter_Can_TX_BUFFER_AREA` expands to
- [ ] Explain why `demo_race_corruption_flag == 1` but `demo_protected_no_corruption == 1`
- [ ] Trace through the nested PRIMASK log values `[0, 1, 1, 1]` step by step
- [ ] Explain why `demo_wrong_nesting_broken == 1` using PRIMASK state values

---

## 🎓 AUTOSAR Golden Rules for Critical Sections

1. **Never call `cpsid`/`cpsie` directly** — always use `SchM_Enter/Exit`
2. **Always save/restore PRIMASK** — never blindly re-enable with `cpsie`
3. **One saved-PRIMASK variable per exclusive area** — prevents slot aliasing
4. **Keep critical sections as short as possible** — disable interrupts only for the minimum needed
5. **No blocking operations inside a critical section** — no loops waiting for HW, no function calls that might block
6. **Every `Enter` must have exactly one matching `Exit`** — use do-while(0) macros to enforce this

---

## 🆘 Troubleshooting

### `demo_primask_before_disable` is not 0
QEMU may start with interrupts already disabled. Run `make run` once first to let the startup code complete, then `make debug` + `make gdb`.

### `disassemble SchM_EnterCritical` shows nothing
`SchM_EnterCritical` is declared `static inline` in `SchM.h`. The compiler inlines it — it has no standalone function body. Instead, look for the `mrs` / `cpsid i` instructions inside the calling function:
```
(gdb) disassemble Demo_PrimaskInspection
```

### `demo_race_corruption_flag` is 0 (no corruption detected)
At `-O0` (no optimization), the compiler may not reuse the stale `temp` register across the simulated ISR call. The race is still real in production code — try with `-O1` to see it more reliably.

---


