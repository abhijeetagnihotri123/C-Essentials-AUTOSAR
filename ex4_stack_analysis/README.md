# Exercise : Stack Growth Analysis
## Demonstrate Stack Growth Direction - TI Stellaris LM3S6965EVB (Cortex-M3)

---

## 📚 What You'll Learn

By the end of this exercise, you'll understand:
1. **Stack grows downward** from higher to lower memory addresses
2. **Function call mechanics** and stack frame allocation
3. **How recursion affects stack usage** in embedded systems
4. **Why AUTOSAR has stack monitoring requirements**
5. **Stack overflow detection** and prevention techniques

This knowledge is critical for automotive safety systems!

---

## 🎯 Before You Start

Make sure you understand these concepts:
- **What is a stack frame?**
  <details>
  <summary>Need a hint?</summary>
  Think about what happens when a function is called...
  </details>

- **What's the difference between stack and heap?**
  <details>
  <summary>Need a hint?</summary>
  Think about automatic vs manual memory management...
  </details>

- **Why do embedded systems care about stack size?**
  <details>
  <summary>Need a hint?</summary>
  Think about fixed memory resources and safety...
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
Compiling src/stack_demo.c...
Compiling src/main.c...
Linking...
Build complete: build/ex2_stack_analysis.elf

   text    data     bss     dec     hex filename
   1856       0      12    1868     74c build/ex2_stack_analysis.elf

Stack Analysis Complete!
```

**Question for you:** Why is the data segment 0 bytes?

---

## 🔍 Part 1: Understanding Stack Growth

### Open `src/stack_demo.c`

This file demonstrates stack growth through multiple techniques:

#### Function Call Chain
```c
void level1_function(void);
void level2_function(void);
void level3_function(void);
```

Each function prints its local variable addresses. You'll observe:
- Higher-level functions have **higher addresses**
- Lower-level functions have **lower addresses**
- Stack **grows downward**!

#### Recursive Function
```c
void recursive_stack_demo(uint8_t depth)
```

This shows how deep recursion consumes stack space rapidly.

**Predict:**
- If `depth = 5`, how much stack space is used?
- What happens if we exceed available stack?

---

## 🔨 Part 2: Running the Demo

### Step 1: Run in QEMU

```bash
make run
```

Expected output:
```
=== ARM Cortex-M3 Stack Growth Analysis ===

Stack Pointer at startup: 0x20002000

=== Function Call Chain Demo ===
Level 1 - Local var address: 0x20001FF4
Level 2 - Local var address: 0x20001FE4  
Level 3 - Local var address: 0x20001FD4

Stack growth: DOWNWARD (0x20001FF4 → 0x20001FD4)
Address difference: Level1 to Level3 = 32 bytes

=== Recursive Demo (depth=3) ===
Recursion depth 1, local at: 0x20001FC4
Recursion depth 2, local at: 0x20001FA4
Recursion depth 3, local at: 0x20001F84

Per-recursion stack usage: ~32 bytes
Total recursive stack used: 96 bytes

=== Stack Pointer Analysis ===
Current SP: 0x20001F80
Stack used: 128 bytes (0x80)
Stack remaining: 7936 bytes

=== AUTOSAR Stack Monitoring Demo ===
Stack high water mark: 0x20001F80
Safe threshold: 0x20001000 (4KB reserved)
Status: SAFE
```

**Key Observations:**
1. **Addresses decrease** as we go deeper
2. Each function uses **~32 bytes** of stack
3. **Recursion multiplies** stack usage quickly

---

## 🐛 Part 3: Debugging with GDB

### Start GDB Session

Terminal 1:
```bash
make debug
```

Terminal 2:
```bash
make gdb
```

### GDB Commands to Try:

```gdb
# Set breakpoints at each level
(gdb) break level1_function
(gdb) break level2_function  
(gdb) break level3_function

# Continue and examine stack
(gdb) continue
(gdb) info registers sp
(gdb) print $sp

# Continue to next level
(gdb) continue
(gdb) print $sp

# See the difference!
(gdb) continue
(gdb) print $sp
```

**Advanced GDB Analysis:**
```gdb
# Examine stack memory
(gdb) x/16wx $sp

# See function return addresses on stack
(gdb) bt

# Examine local variables
(gdb) info locals
```

---

## ✏️ Hands-On Exercises

### Exercise 2A: Modify Stack Usage ⭐

**Task:** Change the array size in `level3_function`:
```c
// Change from:
uint32_t local_data[4] = {0xDEADBEEF, 0x12345678, 0xAABBCCDD, 0x87654321};

// To:
uint32_t local_data[16] = {/* fill with values */};
```

**Before compiling:**
1. Predict: How will this affect stack addresses?
2. Predict: How much additional stack space per function?

**Verify:**
```bash
make clean
make run
```

### Exercise 2B: Increase Recursion Depth ⭐⭐

**Task:** In `main.c`, change:
```c
recursive_stack_demo(3);  // Change to 10
```

**Before running:**
1. Predict: How much total stack will be used?
2. Calculate: 10 levels × ~32 bytes = ?

**Safety Question:**
- Our stack is 8KB. At what recursion depth do we risk overflow?

### Exercise 2C: Add Stack Overflow Protection ⭐⭐⭐

**Task:** Implement stack overflow detection:

1. Add this to `stack_demo.c`:
```c
extern uint32_t __stack_start__;  // From linker script
extern uint32_t __stack_end__;

bool check_stack_overflow(void) {
    uint32_t current_sp;
    __asm volatile("mov %0, sp" : "=r" (current_sp));
    
    // Check if we're too close to stack end
    return (current_sp < (uint32_t)&__stack_end__ + 512);  // 512 byte safety margin
}
```

2. Call this function in your recursive demo
3. Stop recursion if overflow detected

---

## 🤔 Discussion Questions

### Question 1: Why Does Stack Grow Downward?

**Historical reasons:**
- CPU design convention from early computers
- Heap grows upward, stack grows downward
- They meet in the middle when memory is exhausted

**Think about:**
- What would happen if both grew in the same direction?
- How does this help detect memory exhaustion?

### Question 2: AUTOSAR Stack Requirements

In automotive systems, why is stack monitoring mandatory?

<details>
<summary>Safety Critical Reasoning</summary>

**Stack overflow can:**
- Corrupt other variables (safety hazard)
- Crash the system (availability issue)
- Be exploited by attackers (security vulnerability)

**AUTOSAR requires:**
- Stack usage monitoring
- Overflow detection
- Safe degradation when limits approached
</details>

### Question 3: Embedded Stack vs Desktop Stack

**Desktop systems:**
- Virtual memory, gigabytes of RAM
- Stack can grow dynamically
- OS handles stack overflow with new pages

**Embedded systems (like our Stellaris):**
- Fixed physical memory (64KB RAM)
- No virtual memory management
- Stack overflow = system crash

**Question:** How does this change how we write functions?

---

## 🛡️ Part 4: AUTOSAR Stack Patterns

### Pattern 1: Limited Recursion
```c
// BAD for AUTOSAR
void parse_data(DataNode* node) {
    if (node->child) {
        parse_data(node->child);  // Unbounded recursion!
    }
}

// GOOD for AUTOSAR  
void parse_data(DataNode* node, uint8_t max_depth) {
    if ((max_depth == 0) || (node->child == NULL)) {
        return;  // Bounded recursion
    }
    parse_data(node->child, max_depth - 1);
}
```

### Pattern 2: Stack Usage Monitoring
```c
void critical_function(void) {
    if (check_stack_overflow()) {
        // Report error to diagnostic manager
        report_stack_error();
        return;  // Fail safely
    }
    
    // Proceed with function
    // ...
}
```

### Pattern 3: Local Array Limits
```c
// BAD - Large stack usage
void process_buffer(void) {
    uint8_t temp_buffer[4096];  // 4KB on stack!
    // ...
}

// GOOD - Static allocation
static uint8_t module_buffer[4096];  // In BSS, not stack

void process_buffer(void) {
    // Use module_buffer instead
    // ...
}
```

---

## ✅ Self-Check

You've mastered this exercise when you can:

- [ ] Compile and run the demo without errors
- [ ] Explain why stack addresses decrease in function calls
- [ ] Calculate stack usage from GDB addresses
- [ ] Predict stack usage for different recursion depths
- [ ] Use GDB to examine stack pointer changes
- [ ] Implement basic stack overflow detection
- [ ] Apply AUTOSAR stack usage patterns

---

## 🎓 Key Takeaways

### Stack Growth Facts
1. **ARM Cortex-M**: Stack grows from high to low addresses
2. **Function calls**: Push data onto stack (SP decreases)
3. **Return**: Pop data from stack (SP increases)
4. **Each call**: ~16-64 bytes depending on local variables

### AUTOSAR Stack Rules
1. **Avoid deep recursion** (or bound it strictly)
2. **Monitor stack usage** in critical functions
3. **Use static allocation** for large buffers
4. **Reserve stack margin** (never use 100%)

### Memory Layout (Stellaris LM3S6965)
```
0x20002000  ← Stack starts here (top)
     |
     ↓      ← Stack grows down
     |
0x20001F80  ← Stack pointer after our demo
     |
     ↓      ← More function calls
     |
0x20001000  ← Safe minimum (4KB reserved)
     |
     ↓      ← Danger zone!
     |
0x20000000  ← RAM starts here (bottom)
```

---

## 🚀 What's Next?

In Exercise 3, you'll learn to:
- **Measure exact stack usage** for each function
- **Implement stack canaries** for overflow detection  
- **Create stack usage profiling** tools
- **Design stack-efficient algorithms** for AUTOSAR

---

## 📚 Additional Resources

- [ARM Procedure Call Standard (AAPCS)](https://github.com/ARM-software/abi-aa)
- [AUTOSAR Stack Usage Guidelines](https://www.autosar.org/)
- [Cortex-M3 Programming Manual](https://developer.arm.com/documentation/)

---

## 🆘 Troubleshooting

### "Stack addresses look wrong"
Make sure you're running on the correct target. Stack starts at 0x20002000 for LM3S6965.

### "GDB won't connect"
Ensure terminal 1 is running `make debug` before starting GDB in terminal 2.

### "Recursion causes system crash"
This demonstrates stack overflow! Reduce recursion depth or increase stack size.

---

**Understanding stack growth is fundamental for automotive embedded programming!** 🚗
