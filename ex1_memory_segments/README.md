# Exercise 1: Memory Segments Analysis with ARM objdump
## Simple C Program for TI Stellaris LM3S6965EVB (Cortex-M3)

---

## 📚 What You'll Learn

By the end of this exercise, you'll understand:
1. **The six memory segments** in embedded C programs
2. **Where variables are stored** (Flash vs RAM)
3. **How to use objdump** to analyze compiled binaries
4. **Why AUTOSAR uses const** for configuration data
5. **How to calculate memory usage** from compiler output

This is foundational knowledge for embedded programming!

---

## 🎯 Before You Start

Make sure you can answer these questions. If not, review the concepts first:

- **What's the difference between Flash and RAM?**
  <details>
  <summary>Need a hint?</summary>
  Think about what happens when you turn off power...
  </details>

- **What's a global variable vs a local variable?**
  <details>
  <summary>Need a hint?</summary>
  Think about scope and lifetime...
  </details>

- **Why do embedded systems care about memory usage?**
  <details>
  <summary>Need a hint?</summary>
  Think about resource constraints...
  </details>

---

## 🚀 Quick Start

### Step 1: Build the Project

```bash
make all
```

You should see output like:
```
Compiling startup.c...
Compiling src/port_demo.c...
Compiling src/main.c...
Linking...
Build complete: build/ex1_memory_segments.elf

   text    data     bss     dec     hex filename
   2048       4       8    2060     80c build/ex1_memory_segments.elf

Analyzing Memory Segments...
```

**Question for you:** What do those numbers mean?
- `text` = ?
- `data` = ?
- `bss` = ?

We'll find out together!

---

## 🔍 Part 1: Understanding the Code

### Open `src/port_demo.c`

This file demonstrates all five memory segments. Let's explore them:

#### CONST Segment (.rodata)

Find this code:
```c
const uint32_t pin_modes[3] = {
    0x00000001,
    0x00000001,
    0x00000002
};
```

**Think about:**
- Why is this marked `const`?
- Will this be in Flash or RAM?
- How much memory does it use?

<details>
<summary>Check your thinking</summary>

**Why const?** This configuration never changes at runtime.

**Flash or RAM?** Flash! The `const` keyword tells the compiler to put this in read-only memory.

**Size?** 3 elements × 4 bytes each = 12 bytes in Flash, 0 bytes in RAM.
</details>

---

#### DATA Segment (.data)

Find this code:
```c
uint32_t error_count = 0;
```

**Think about:**
- Does this have an initial value?
- Where will the initial value be stored?
- Where does it run from?

<details>
<summary>Check your thinking</summary>

**Initial value?** Yes! It's initialized to 0.

**Where stored?** The initial value (0) must be stored in Flash. At startup, this value is copied from Flash to RAM.

**Where it runs?** RAM! The program reads/writes error_count from RAM.

**Memory cost:** 4 bytes in Flash (initial value) + 4 bytes in RAM (runtime) = 8 bytes total
</details>

---

#### BSS Segment (.bss)

Find this code:
```c
static bool initialized;
static uint32_t access_count;
```

**Think about:**
- Do these have initial values?
- Why are they more efficient than `error_count`?

<details>
<summary>Check your thinking</summary>

**Initial values?** No! They're declared but not initialized.

**Efficiency?** 
- `error_count = 0` uses Flash + RAM (8 bytes total)
- `access_count` (no init) uses RAM only (4 bytes total)
- Saved 4 bytes of Flash!

**The trick:** Startup code zeros the BSS section, so `access_count` becomes 0 without storing that value in Flash.
</details>

---

#### CODE Segment (.text)

Find this code:
```c
void port_init(const PortConfig* config) {
    // function body
}
```

**Think about:**
- Where is this function stored?
- Does it use RAM?

<details>
<summary>Check your thinking</summary>

**Where stored?** Flash! Functions are code, they go in the CODE segment.

**RAM usage?** The function itself doesn't use RAM. However, local variables inside the function use stack (RAM).
</details>

---

#### STACK

Inside `port_init`, find:
```c
uint16_t i;
```

**Think about:**
- When is memory allocated for `i`?
- When is it deallocated?
- Can you see `i` in objdump output?

<details>
<summary>Check your thinking</summary>

**Allocation:** When `port_init()` is called.

**Deallocation:** When `port_init()` returns.

**In objdump?** No! Stack variables are temporary and managed at runtime. They don't appear in the symbol table.
</details>

---

## 🔨 Part 2: Analyzing with objdump

### Task 1: Examine Section Headers

```bash
cat analysis/sections.txt
```

With this project's actual linker script and this small a source file, you'll
see something closer to this (verify against your own output — it may differ
slightly by toolchain version):

```
Idx Name          Size      VMA       LMA       File off  Algn
  0 .text         00000168  00000000  00000000  00010000  2**2
  1 .bss          0000000c  20000004  20000004  00020000  2**2
```

**Notice two things that surprise most people the first time:**

1. **There is no separate `.rodata` section.** `pin_modes` and `port_config`
   are `const`, so the compiler *does* put them in a `.rodata` input section
   — but many Cortex-M linker scripts merge `.rodata` straight into the
   `.text` output section, because both live in the same physical memory
   (Flash) and there's no benefit to keeping them apart in the final image.
   The data is still 100% Flash, read-only, never copied to RAM — only the
   *section label* in the final ELF has changed, not the behavior.

2. **There is no `.data` section either.** `error_count` is declared as
   `uint32_t error_count = 0;` — but GCC recognizes that an initial value of
   **all-zero-bits** is exactly what `.bss` already gives you for free at
   startup. So instead of wasting 4 bytes of Flash storing a literal `0`,
   the compiler quietly reclassifies `error_count` into `.bss` alongside
   `initialized` and `access_count`. **`.data` only appears when a variable's
   initial value is nonzero** — see Task 1b below to see this for yourself.

**Your job:** Fill in this table using your *actual* linked output:

| Section | Purpose | Flash or RAM? | Size |
|---------|---------|---------------|------|
| .text | Functions + const data (CODE + CONST, merged) | _____ | _____ bytes |
| .bss | Uninitialized *and* zero-initialized globals | _____ | _____ bytes |

**Hint:** Look at the VMA (Virtual Memory Address):
- Addresses starting with `0x0000XXXX` are Flash
- Addresses starting with `0x2000XXXX` are RAM

<details>
<summary>Check your answers</summary>

| Section | Purpose | Flash or RAM? | Size |
|---------|---------|---------------|------|
| .text | Functions (CODE) + pin_modes/port_config (CONST, merged in by linker script) | Flash | 0x168 = 360 bytes |
| .bss | initialized + access_count + error_count (all end up here — see note above) | RAM only | 0xc = 12 bytes |

There is no `.rodata` or `.data` row because this particular build never
produces those as *output* sections — the const data folds into `.text`,
and the zero-initialized `.data` candidate folds into `.bss`.
</details>

---

### Task 1b: Prove `.rodata` really exists — inspect the object file *before* linking

The linker script hides the `.rodata`/`.text` distinction in the final ELF,
but the compiler's output for a single translation unit still keeps them
separate. Compile just the object file and look at it before the linker
gets a chance to merge anything:

```bash
arm-none-eabi-gcc -c src/port_demo.c -o build/port_demo.o \
    -mcpu=cortex-m3 -mthumb -O0 -std=c11

arm-none-eabi-objdump -h build/port_demo.o
```

Now you should see `.rodata` as its own section, distinct from `.text`:

```
Idx Name          Size      VMA       LMA       File off  Algn
  0 .text         000000a4  00000000  00000000  00000034  2**2
  1 .data         00000000  00000000  00000000  000000d8  2**2
  2 .bss          0000000c  00000000  00000000  000000d8  2**2
  3 .rodata       00000018  00000000  00000000  000000d8  2**2
```

A few things worth pointing out to students here:

- **`.rodata` is 0x18 = 24 bytes** — that's `pin_modes` (12 bytes) +
  `port_config` (12 bytes), confirming the const data really was classified
  separately by the compiler.
- **`.data` shows size `00000000`** even at the object-file stage — this
  confirms the zero-init optimization happens at *compile* time, not link
  time. `error_count = 0` never became a `.data` symbol in the first place.
- **VMAs are all `0x00000000`** here because a `.o` file isn't linked yet —
  it has no real addresses assigned. Only the final `.elf` (after `make
  all`) has real Flash/RAM addresses.

You can also confirm which section `pin_modes` lands in at this pre-link
stage:

```bash
arm-none-eabi-objdump -t build/port_demo.o | grep -E "pin_modes|port_config|error_count"
```

Expected output:
```
00000000 g     O .rodata	0000000c pin_modes
0000000c g     O .rodata	0000000c port_config
00000000 g     O .bss	00000004 error_count
```

Compare this to the *linked* symbol table (`analysis/symbols.txt`, or
`arm-none-eabi-objdump -t build/ex1_memory_segments.elf`) in Task 2 below,
where `pin_modes` and `port_config` now report `.text` instead of
`.rodata` — same data, same Flash location, different section label after
the linker script merges the two.

---

### Task 2: Find Your Variables

```bash
cat analysis/symbols.txt | grep -E "pin_modes|error_count|initialized|port_config"
```

In the *linked* ELF you'll actually see something like:
```
00000150 g     O .text	0000000c pin_modes
0000015c g     O .text	0000000c port_config
20000000 g     O .bss	00000004 error_count
20000004 l     O .bss	00000001 initialized
```

**Decode this line:** `00000150 g O .text 0000000c pin_modes`

- `00000150` = Address (where in memory)
- `g` = Global symbol
- `O` = Object (variable, not function)
- `.text` = Section — **note this says `.text`, not `.rodata`.** The
  variable is still const, read-only Flash data; the linker script just
  merged the `.rodata` input section into the `.text` output section (see
  Task 1b above, where you can see the true `.rodata` classification in the
  unlinked `.o` file).
- `0000000c` = Size (12 bytes in hex = 12 decimal)
- `pin_modes` = Symbol name

Similarly, `error_count` shows `.bss` here — not `.data` — because its
initial value of `0` was optimized away by the compiler (see the note in
Task 1). It's still a RAM-only, zero-at-startup variable; it just never
needed a `.data` entry to get there.

**Your turn — fill this in from your own `analysis/symbols.txt`:**

| Variable | Address | Section | Size | Flash or RAM? |
|----------|---------|---------|------|---------------|
| pin_modes | _____ | _____ | _____ | _____ |
| port_config | _____ | _____ | _____ | _____ |
| error_count | _____ | _____ | _____ | _____ |
| initialized | _____ | _____ | _____ | _____ |

<details>
<summary>Check your answers</summary>

| Variable | Address | Section | Size | Flash or RAM? |
|----------|---------|---------|------|---------------|
| pin_modes | 0x00000150 | .text (compiled as .rodata — see Task 1b) | 12 bytes | Flash |
| port_config | 0x0000015c | .text (compiled as .rodata — see Task 1b) | 12 bytes | Flash |
| error_count | 0x20000000 | .bss (zero-init optimization — see Task 1) | 4 bytes | RAM only |
| initialized | 0x20000004 | .bss | 1 byte | RAM only |

Exact addresses will vary slightly with your toolchain version — the
section labels and the reasoning behind them are what matter here.
</details>

---

### Task 3: Calculate Memory Usage

```bash
cat analysis/size.txt
```

Output:
```
   text    data     bss     dec     hex filename
   2048       4       8    2060     80c build/ex1_memory_segments.elf
```

> **Note:** these numbers are illustrative. In this specific project, since
> `error_count`'s zero initializer gets folded into `.bss` (see Task 1),
> your real `analysis/size.txt` will most likely show `data = 0` and a
> correspondingly larger `bss`. Use whatever your own build actually
> reports for the calculation below — the arithmetic pattern is the same
> either way.

**Now calculate:**

**Total Flash used** = text + data = _____ + _____ = _____ bytes

**Total RAM used** = data + bss = _____ + _____ = _____ bytes

<details>
<summary>Check your math</summary>

**Total Flash** = 2048 + 4 = **2052 bytes**
- text (2048) = CODE + CONST segments
- data (4) = Initial value for error_count

**Total RAM** = 4 + 8 = **12 bytes**
- data (4) = error_count
- bss (8) = initialized (1 byte) + access_count (4 bytes) + padding (3 bytes)
</details>

---

## 🐛 Part 3: Debugging with GDB

### Option 1: Automated Inspection

Terminal 1:
```bash
make debug
```

Terminal 2:
```bash
gdb-multiarch -x analysis/gdb_commands.txt build/ex1_memory_segments.elf
```

This runs automated checks and shows you all the addresses!

---

### Option 2: Manual Exploration

Start GDB:
```bash
make gdb
```

Try these commands:

```gdb
# See where port_config is stored
(gdb) print &port_config

# See where error_count is stored  
(gdb) print &error_count

# Show all sections
(gdb) info files

# Step into port_init
(gdb) step

# See local variables (stack)
(gdb) info locals
```

**Question:** Which addresses are in Flash? Which in RAM?

---

## ✏️ Hands-On Exercises

### Exercise 1A: Add More Configuration ⭐

**Task:** Add 2 more values to the `pin_modes` array.

**Before you compile:**
1. Predict: Will Flash usage increase? By how much?
2. Predict: Will RAM usage change?

**Then:**
```bash
# Edit src/port_demo.c
# Change pin_modes[3] to pin_modes[5]
# Add two more values

make clean
make all
```

**Verify:**
- Check `analysis/size.txt`
- Were your predictions correct?

<details>
<summary>Expected result</summary>

**Flash should increase by 8 bytes** (2 more uint32_t values)

**RAM should stay the same** (const data doesn't use RAM)
</details>

---

### Exercise 1B: Remove const ⭐⭐

**Task:** Change this line:
```c
const uint32_t pin_modes[3] = { ... };
```
to:
```c
uint32_t pin_modes[3] = { ... };
```

**Before compiling, predict:**
1. Which section will pin_modes move to?
2. Will this use more or less memory?
3. How much Flash? How much RAM?

**Then verify:**
```bash
make clean
make all
cat analysis/symbols.txt | grep pin_modes
```

**Reflection:**
- Why is this bad for embedded systems?
- When would you want non-const data?

---

### Exercise 1C: BSS vs DATA ⭐⭐

**Task:** Change:
```c
uint32_t error_count = 0;
```
to:
```c
uint32_t error_count;
```

**Predict:**
- Flash usage change?
- RAM usage change?
- Which section does it move to?

**Verify with objdump!**

**Advanced question:** If both end up being 0 at startup, why does the initialization matter?

<details>
<summary>Think deeper</summary>

The startup code zeros BSS, so both versions start at 0.

**However:**
- `= 0` uses `.data` (costs Flash to store the 0)
- No init uses `.bss` (startup code does the work)

For 0, use BSS! For other values (like `= 100`), you need DATA.
</details>

---

## 🤔 Discussion Questions

Work through these with a partner or instructor:

### Question 1: AUTOSAR Pattern

Look at this AUTOSAR-style code:
```c
const PortConfig port_config = { ... };  // Flash
static bool initialized;                 // RAM
```

**Why does AUTOSAR put configuration in Flash but state in RAM?**

<details>
<summary>Think about it</summary>

**Configuration:**
- Never changes (const)
- Same for all runs
- Can be large (100s of pins)
- Flash is abundant → put it there!

**State:**
- Changes at runtime (initialized flag)
- Different each run
- Must be writable
- RAM is scarce → use minimally
</details>

---

### Question 2: Memory Tradeoffs

You have:
- 256KB Flash
- 64KB RAM

A lookup table with 1000 entries (4KB total).

**Should it be const or non-const?**

<details>
<summary>Analyze the tradeoffs</summary>

**As const (Flash):**
- ✅ Uses 4KB Flash (plenty available)
- ✅ Uses 0KB RAM (saves precious RAM)
- ❌ Cannot modify at runtime
- ✅ Persists across resets

**As non-const (RAM):**
- ✅ Can modify if needed
- ❌ Uses 4KB RAM (6% of total!)
- ❌ Lost on power cycle
- ❌ Needs Flash copy anyway (for initial values)

**Verdict:** Use const unless you genuinely need to modify it!
</details>

---

### Question 3: Stack Mystery

**Why can't you see local variables in objdump?**

Hint: Think about when stack memory is allocated...

<details>
<summary>Reveal the answer</summary>

Stack variables are allocated **at runtime** when the function is called.

objdump analyzes the **static binary** - it can't know:
- How deep the call stack will be
- What parameters will be passed
- How many times functions are called

Stack allocation is dynamic (though not dynamic like malloc - it's automatic!).
</details>

---

## ✅ Self-Check

You've mastered this exercise when you can:

- [ ] Compile the code without errors
- [ ] Read objdump section headers and explain what each section contains
- [ ] Find any variable in the symbol table and identify its section
- [ ] Calculate Flash and RAM usage from the size command
- [ ] Explain why const saves RAM in embedded systems
- [ ] Use GDB to inspect variable addresses
- [ ] Complete all three modification exercises
- [ ] Answer the discussion questions

---

## 🎓 Key Takeaways

### The Six Memory Segments

| Segment | Location | Initialized? | Writable? | Use For |
|---------|----------|--------------|-----------|---------|
| CODE (.text) | Flash | N/A | No | Functions |
| CONST (.rodata) | Flash | Yes | No | Config data |
| DATA (.data) | RAM (+ Flash) | Yes | Yes | Initialized globals |
| BSS (.bss) | RAM only | Zeroed | Yes | Uninitialized globals |
| HEAP | RAM | N/A | Yes | Dynamic alloc (not used in AUTOSAR) |
| STACK | RAM | N/A | Yes | Local variables |

### Golden Rules

1. **Configuration → const → Flash** (saves RAM)
2. **Runtime state → RAM** (needs to change)
3. **Initialized to 0? → BSS** (saves Flash)
4. **Initialized to other? → DATA** (costs Flash + RAM)

### AUTOSAR Pattern

```c
// Configuration (never changes) → Flash
const PortConfig config = { ... };

// State (changes at runtime) → RAM
static bool initialized;

// Function code → Flash
void port_init(const PortConfig* cfg) {
    // Local variables → Stack (RAM)
    uint16_t i;
}
```

---

## 🚀 What's Next?

In Exercise 2, you'll learn to:
- **Control exactly where variables go** using linker scripts
- **Create custom memory sections** for different hardware regions
- **Optimize memory layout** for your application

But first, make sure you fully understand this exercise!

---

## 📚 Additional Resources

- [ARM Cortex-M3 Memory Map](https://developer.arm.com/documentation/)
- [GNU objdump Manual](https://sourceware.org/binutils/docs/binutils/objdump.html)
- [Understanding ELF Files](https://en.wikipedia.org/wiki/Executable_and_Linkable_Format)

---

## 🆘 Troubleshooting

### "Command not found: arm-none-eabi-gcc"

Install the ARM toolchain:
```bash
sudo apt-get install gcc-arm-none-eabi
```

### "QEMU not found"

Install QEMU:
```bash
sudo apt-get install qemu-system-arm
```

### "Cannot connect to GDB"

Make sure terminal 1 is running `make debug` before running `make gdb` in terminal 2.

### "Sections look different than expected"

Different compiler versions may produce slightly different output. The concepts remain the same!

---

**Happy learning! Understanding memory segments is fundamental to embedded programming.** 🎯
