# Exercise : AUTOSAR MemMap.h Memory Section Placement
## Placing Code, Variables, and Constants with AUTOSAR's Memory Mapping Pattern
### Target: TI Stellaris LM3S6965EVB (Cortex-M3)

---

## 📚 What You'll Learn

By the end of this exercise, you'll understand:
1. **Why AUTOSAR uses `MemMap.h`** instead of raw `__attribute__((section(...)))` everywhere
2. **How the `APPL_START_SEC_*` / `APPL_STOP_SEC_*` bracketing pattern works**
3. **How to place a function in RAM instead of Flash** for faster execution
4. **How `FUNC`/`VAR`/`CONST` macros abstract compiler-specific syntax** (the `Compiler.h` pattern)
5. **How to verify section placement** using `objdump` and GDB

This is one of the most recognizable AUTOSAR idioms — if you've read real AUTOSAR Base Software (BSW) module source, you've seen blocks like this surrounding every function and variable:

```c
#define <Module>_START_SEC_CODE
#include "MemMap.h"

FUNC(void, <MODULE>_CODE) SomeFunction(void)
{
    /* ... */
}

#define <Module>_STOP_SEC_CODE
#include "MemMap.h"
```

This exercise strips that pattern down to its essentials so you can see exactly what it expands to and why it exists.

---

## 🎯 Before You Start

- **What's the difference between Flash and RAM, execution-wise?** Flash is non-volatile but typically slower to read; RAM is volatile but faster. Some MCUs specifically benefit from running hot-path/ISR code from RAM.
- **What's a linker section?** A named region the linker groups matching input data into, which then gets assigned a real memory address.
- **Why would a safety-critical AUTOSAR codebase avoid raw `__attribute__((section(...)))` scattered through the code?** Because it's compiler-specific (GCC vs IAR vs ARM Compiler all spell this differently), and because a central abstraction makes memory layout auditable and portable across compilers/projects.

---

## 🚀 Quick Start

```bash
make all
```

Expected output:
```
Compiling startup.c...
Compiling src/main.c...
Linking...
Build complete: build/memmap_demo.elf

   text    data     bss     dec     hex filename
    ...     ...     ...     ...     ... build/memmap_demo.elf

Analyzing Memory Section Placement...
  1. Generating disassembly...   -> analysis/disassembly.txt
  2. Generating section headers... -> analysis/sections.txt
  3. Generating symbol table...  -> analysis/symbols.txt
  4. Finding MemMap-placed symbols... -> analysis/memmap_symbols.txt
```

Then run it:
```bash
make run
```

Expected UART output:
```
AUTOSAR MemMap Demo Running
Normal function in FLASH
Fast function in RAM
```

**Question for you before reading on:** if `normal_function()` and `fast_function()` do the same kind of work (just printing a string), what's actually different about them at the machine-code level? We'll verify this with `objdump` in Part 2.

---

## 🔍 Part 1: Understanding the Code

### The Problem `MemMap.h` Solves

Without any abstraction, placing a function in a specific section looks like this://
```c
__attribute__((section(".appl_code_fast")))
void fast_function(void) { ... }
```

That's fine for one compiler, but IAR, ARM Compiler 6, and GHS all use *different* syntax for the same idea. A large AUTOSAR codebase shared across suppliers and toolchains can't have every module hardcode GCC syntax. AUTOSAR's answer: centralize the compiler-specific part into exactly one file — `MemMap.h` — and have every module `#include` it repeatedly, bracketing each declaration with a pair of macros that say "start placing things in section X" / "stop."

### `Compiler.h` — the type/qualifier abstraction layer

```c
#define FUNC(rettype, memclass) rettype memclass
#define VAR(type, memclass) type memclass
#define CONST(type, memclass) const type memclass
```

<details>
<summary>Check your understanding</summary>

These macros don't do anything clever by themselves — `FUNC(void, APPL_CODE)` just expands to `void APPL_CODE`, where `APPL_CODE` is itself *another* macro (defined by `MemMap.h`, see below) that expands to the actual `__attribute__((section(...)))`. So the real expansion chain for:
```c
FUNC(void, APPL_CODE) normal_function(void) { ... }
```
is:
```c
void __attribute__((section(".appl_code"))) normal_function(void) { ... }
```
The indirection through `Compiler.h` is what lets AUTOSAR code look identical across GCC/IAR/ARM Compiler — only `Compiler.h` and `MemMap.h` change per-toolchain; module source code (`main.c` here, or any real BSW module) never does.
</details>

---

### `MemMap.h` — the bracketing pattern

```c
#ifdef APPL_START_SEC_CODE
#undef APPL_START_SEC_CODE
#define APPL_CODE __attribute__((section(".appl_code")))
#endif

#ifdef APPL_STOP_SEC_CODE
#undef APPL_STOP_SEC_CODE
#undef APPL_CODE
#endif
```

**Why `#include "MemMap.h"` twice around every declaration, instead of once?**

<details>
<summary>Think about it, then check</summary>

`MemMap.h` is a *stateless* header — it doesn't know what section you want until you tell it, right before including it, via a `#define`. The pattern is:

1. `#define APPL_START_SEC_CODE` — a marker with no value, just a "trigger" define
2. `#include "MemMap.h"` — this trips the `#ifdef APPL_START_SEC_CODE` branch, which `#undef`s the trigger (so it doesn't fire again next time) and *defines* `APPL_CODE` to the real attribute
3. Your function declaration, using `FUNC(void, APPL_CODE)`
4. `#define APPL_STOP_SEC_CODE` — the matching "stop" trigger
5. `#include "MemMap.h"` **again** — this trips the `#ifdef APPL_STOP_SEC_CODE` branch, `#undef`ing both the trigger *and* `APPL_CODE` itself, so it can't leak into whatever comes next in the file

This is exactly how the same header can be re-included dozens of times per file (once per section transition) and produce different behavior each time — because each inclusion first checks *which* trigger macro is currently defined, does its job, and immediately cleans up after itself.
</details>

---

### Walking through `main.c`'s four MemMap blocks

#### Block 1 — Normal code in Flash
```c
#define APPL_START_SEC_CODE
#include "MemMap.h"

FUNC(void, APPL_CODE) normal_function(void)
{
    uart_print("Normal function in FLASH\r\n");
}

#define APPL_STOP_SEC_CODE
#include "MemMap.h"
```
Expands to a function placed in section `.appl_code`, which `linker.ld` maps `> FLASH`. This is just... normal code. Nothing special happens here — it's included mainly as a baseline to contrast against Block 2.

#### Block 2 — Fast code in RAM
```c
#define APPL_START_SEC_CODE_FAST
#include "MemMap.h"

FUNC(void, APPL_CODE_FAST) fast_function(void)
{
    uart_print("Fast function in RAM\r\n");
}

#define APPL_STOP_SEC_CODE_FAST
#include "MemMap.h"
```
Same pattern, different trigger macros, placing this function in `.appl_code_fast`, which `linker.ld` maps `> RAM`. **See the "⚠️ Known Issues" section below** — this specific placement has a real gap worth understanding before you trust it blindly.

#### Block 3 — A variable
```c
#define APPL_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

VAR(uint32_t, APPL_VAR) counter;

#define APPL_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"
```
`counter` lands in `.appl_bss`, which `linker.ld` folds into `.bss` (zero-initialized RAM). The name `VAR_CLEARED` is itself an AUTOSAR convention — it specifically means "this variable must be zero-initialized at startup," as opposed to `VAR_NOINIT` (deliberately *not* zeroed — used for things like a "reset reason" flag you want to survive a soft reset).

#### Block 4 — A constant
```c
#define APPL_START_SEC_CONST_UNSPECIFIED
#include "MemMap.h"

CONST(uint32_t, APPL_CONST) config_value = 0xDEADBEEF;

#define APPL_STOP_SEC_CONST_CONST_UNSPECIFIED   /* <-- typo, see Known Issues */
#include "MemMap.h"
```
`config_value` lands in `.appl_const`, mapped `> FLASH` (read-only, matches real AUTOSAR calibration/configuration data patterns). **The stop macro here has a typo — see Known Issues.**

---

### `linker.ld` — where the sections actually go

```ld
.appl_code      : { *(.appl_code) }       > FLASH
.appl_const     : { *(.appl_const) }      > FLASH
.appl_code_fast : { *(.appl_code_fast) }  > RAM
.bss : { *(.bss*) *(.appl_bss) }          > RAM
```

**Fill in this table from your own build** (`analysis/sections.txt` after `make all`):

| Section | Contains | Flash or RAM? |
|---|---|---|
| `.appl_code` | `normal_function` | _____ |
| `.appl_code_fast` | `fast_function` | _____ |
| `.appl_const` | `config_value` | _____ |
| `.bss` (`.appl_bss` folded in) | `counter` | _____ |

<details>
<summary>Check your answers</summary>

| Section | Contains | Flash or RAM? |
|---|---|---|
| `.appl_code` | `normal_function` | Flash |
| `.appl_code_fast` | `fast_function` | RAM |
| `.appl_const` | `config_value` | Flash |
| `.bss` | `counter` | RAM |
</details>

---

## 🔨 Part 2: Analyzing with objdump

### Task 1: Confirm section placement

```bash
cat analysis/memmap_symbols.txt
```

You should see `normal_function` and `config_value` at addresses starting `0x0000....` (Flash), and `fast_function` and `counter` at addresses starting `0x2000....` (RAM) — assuming the RAM-placement issue below has been addressed (see Known Issues).

### Task 2: Compare disassembly of both functions

```bash
grep -A 5 "<normal_function>:" analysis/disassembly.txt
grep -A 5 "<fast_function>:" analysis/disassembly.txt
```

**Question:** Is the actual *machine code* any different between the two functions? (Hint: it shouldn't be — same C code, same compiler, same flags. The only thing `MemMap.h` changes is *where* the linker puts the resulting bytes, not what the compiler generates.)

---

## ⚠️ Known Issues & Extension Challenges

This exercise, as provided, has three real issues worth understanding rather than glossing over — each is a good teaching moment about how memory-section placement can silently go wrong.

### 1. `.appl_code_fast` has no Flash load address — this demo only works under QEMU, not real hardware

`linker.ld` places `.appl_code_fast` with:
```ld
.appl_code_fast : { *(.appl_code_fast) } > RAM
```
There's no `AT > FLASH` clause. On real silicon, RAM contents don't survive a power cycle — so for `fast_function`'s actual machine code to exist in RAM at runtime, *something* has to copy it there from Flash at startup (exactly like the `.data` copy loop you've seen in `Reset_Handler` in other exercises). This project's `startup.c` does no such copy:
```c
void Reset_Handler(void)
{
    main();
    while (1);
}
```
**Why does `make run` still work, then?** Because `qemu-system-arm -kernel demo.elf` loads the ELF file directly and places each section's bytes at its *physical* address as recorded in the ELF — including `.appl_code_fast`'s RAM address — as part of the emulator's boot process. QEMU is effectively doing the Flash→RAM placement for you, for free, in a way real hardware never would. **On a real Cortex-M3 board, this exact code would jump into uninitialized/garbage RAM when `fast_function()` is called, and almost certainly crash.**

**Extension challenge:** Add an `AT > FLASH` clause to `.appl_code_fast`, expose its Flash load address as a linker symbol (e.g. `_appl_code_fast_load`), and add a copy loop in `Reset_Handler` — mirroring the `.data` copy pattern from earlier exercises. Rebuild and confirm `fast_function` still works, then (conceptually) consider why this now would work on real hardware too.

### 2. Minimal 2-entry vector table

```c
__attribute__((section(".isr_vector")))
void (* const vector_table[])(void) =
{
    (void (*)(void)) (0x20010000), /* stack top (RAM end) */
    Reset_Handler
};
```
Cortex-M3 expects a full 16-entry vector table. This one only has 2 (Stack Pointer, Reset Handler) — any exception (HardFault, UsageFault, SysTick, etc.) would read past the array into whatever bytes follow it in Flash and jump there as code. For this exercise's narrow focus (memory section placement, not exception handling), that's a deliberate simplification — but worth knowing it's there before you extend this demo with anything that could actually fault (e.g. a NULL pointer dereference while experimenting with the RAM-copy fix above).

---

## 🤔 Discussion Questions

### Question 1: Why not just use `__attribute__((section(...)))` directly everywhere?

<details>
<summary>Think about it</summary>

You could — for a single-compiler, single-project codebase, it'd even be simpler. AUTOSAR's `MemMap.h` pattern earns its complexity specifically at scale: dozens of BSW modules, supplied by different vendors, built with different compilers, integrated into one ECU image. Centralizing the compiler-specific syntax into one swappable header means the *entire* codebase can be retargeted to a new compiler by editing exactly one file, rather than searching-and-replacing attribute syntax across every module.
</details>

### Question 2: What's the tradeoff of running code from RAM instead of Flash?

<details>
<summary>Analyze the tradeoffs</summary>

**RAM execution:**
- ✅ Often faster (no Flash wait-states, especially relevant on MCUs with slow Flash relative to CPU clock)
- ❌ Consumes precious RAM (both for the code itself and its Flash-resident load image)
- ❌ Requires an explicit copy step at startup (see Known Issue #1) — one more thing that can silently go wrong
- ✅ Useful for ISRs or hot-path functions where every cycle counts (e.g. some automotive control-loop code)

**Verdict:** used sparingly, and only where profiling has shown it actually matters — not a default choice.
</details>

---

## ✅ Self-Check

You've mastered this exercise when you can:

- [ ] Explain why `MemMap.h` is included multiple times per file, with different macros defined each time
- [ ] Trace the full macro expansion from `FUNC(void, APPL_CODE_FAST)` down to the actual `__attribute__`
- [ ] Find `normal_function`, `fast_function`, `counter`, and `config_value` in `analysis/symbols.txt` and correctly identify Flash vs RAM for each
- [ ] Explain why this project's `.appl_code_fast` placement only works under QEMU and would fail on real hardware
- [ ] Spot the `CONST_CONST` typo and explain what it breaks
- [ ] Describe `VAR_CLEARED` vs `VAR_NOINIT` as AUTOSAR memory-class conventions

---

## 🎓 Key Takeaways

1. **`MemMap.h` is a stateless, repeatedly-included header** — its behavior depends entirely on which trigger macro is `#define`d immediately before each inclusion.
2. **The bracketing pattern (`START_SEC`/`STOP_SEC`) exists to prevent macro leakage** — get the stop macro's name wrong (see Known Issue #2) and the cleanup silently fails.
3. **Section placement in a linker script is necessary but not sufficient for RAM-resident code** — without an explicit Flash load address and a startup copy loop, RAM-placed code only "works" by accident of how it's loaded (e.g. QEMU's direct ELF loading), not because it would work on real hardware.
4. **The compiler generates identical machine code regardless of section** — `MemMap.h` only controls *placement*, never codegen.

---

## 🚀 What's Next?

Consider extending this exercise to:
- Add the missing Flash→RAM copy step for `.appl_code_fast` (Known Issue #1)
- Add a `VAR_NOINIT` example alongside the existing `VAR_CLEARED` one, and observe the linker-script/section difference
- Expand the vector table to the full 16 entries with a safe `Default_Handler`, matching the pattern used in earlier exercises

---

## 🆘 Troubleshooting

### "Command not found: arm-none-eabi-gcc"
```bash
sudo apt-get install gcc-arm-none-eabi
```

### "QEMU not found"
```bash
sudo apt-get install qemu-system-arm
```

### "fast_function() seems to crash / hang on real hardware but works in QEMU"
This is expected — see Known Issue #1 above. QEMU loads `.appl_code_fast`'s bytes directly into RAM as part of loading the ELF; real hardware needs an explicit copy step that this demo doesn't yet have.

---


