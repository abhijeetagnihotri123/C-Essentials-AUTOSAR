# C Essentials for AUTOSAR

Project demos and exercise solutions for the course **"Classic AUTOSAR Part I: C Essentials for AUTOSAR."**

This repository builds up the C-language and low-level embedded foundations that Classic AUTOSAR development relies on — memory layout, linker control, AUTOSAR's platform type system, pointers, qualifiers, the preprocessor, structs/unions, function pointers, linkage, memory mapping (`MemMap.h`), critical sections, memory-mapped I/O, and defensive/MISRA-C coding — all built and run bare-metal on a **TI Stellaris LM3S6965EVB (ARM Cortex-M3)** target under **QEMU**.

## Exercises

Each `exN_*` folder is self-contained: it has its own `Makefile`, linker script, startup code, source, an `analysis/` folder with generated build artifacts (maps, disassembly, etc.), and a detailed exercise `README.md` explaining the concept, the code, and how to build/run/debug it.

| # | Folder | Topic |
|---|--------|-------|
| 1 | `ex1_memory_segments` | Memory segment analysis with `objdump` (.text/.data/.bss/.rodata) |
| 2 | `ex2_linker_control` | Linker script control & protected memory layout for safety-critical systems |
| 3 | `ex3_autosar_types` | AUTOSAR platform type system — data types, return codes, enums |
| 4 | `ex4_stack_analysis` | Stack growth direction analysis |
| 5 | `ex5_autosar_pointers` | AUTOSAR-style data types and pointer operations |
| 6 | `ex6_c_qualifiers` | `typedef`, `static`/`extern`, `const`/`volatile` |
| 7 | `ex7_preprocessor` | Preprocessor & macros — header guards, function-like macros, `#if`/`#ifndef`, macro pitfalls |
| 8 | `ex8_structs_unions` | Structs, unions, bitfields, and alignment in the AUTOSAR context |
| 9 | `ex9_function_pointers` | Function pointer patterns — callbacks, lookup tables, strategy pattern, dispatch tables |
| 10 | `ex10_linkage_pointers` | Internal/external linkage, circular dependency fixes, struct pointer arithmetic |
| 11 | `ex11_indirection_reentrant` | Multi-level indirection, observer pattern, reentrant vs. non-reentrant code |
| 12 | `ex12_autosar_memmap` | AUTOSAR `MemMap.h` pattern — placing code, variables, and constants in memory sections |
| 13 | `ex13_critical_section` | Critical sections — Cortex-M3 `PRIMASK`, `SchM` API, race conditions, nested sections |
| 14 | `ex14_gpio_endian` | Memory-mapped GPIO register access, little/big endian, CAN byte order |
| 15 | `ex15_defensive_misra` | Defensive coding & MISRA C — NULL checks, range validation, overflow prevention, DET logging |

## Prerequisites & Setup

All exercises target the TI Stellaris LM3S6965EVB (Cortex-M3) and run under QEMU. Setup commands for Ubuntu/Debian are provided in [`tools.txt`](tools.txt):

```bash
sudo apt update && sudo apt upgrade -y

# QEMU (ARM system emulation)
sudo apt install qemu-system-arm qemu-utils -y

# ARM bare-metal cross-compiler toolchain
sudo apt install gcc-arm-none-eabi -y

# Multi-arch debugger
sudo apt install gdb-multiarch -y

# Build tools
sudo apt install make build-essential -y
```

Verify the install:
```bash
qemu-system-arm --version
arm-none-eabi-gcc --version
gdb-multiarch --version
make --version
```

## Building & Running an Exercise

Each exercise builds independently with its own `Makefile`:

```bash
cd ex1_memory_segments
make
```

Refer to the exercise's own `README.md` for the exact `make` targets (build, run under QEMU, debug with GDB, generate analysis output) and any exercise-specific instructions — commands vary slightly across exercises (e.g. `gdb_commands.txt` provides ready-made GDB scripts for exercises that involve debugging).

## Repository Structure

```
C-Essentials-AUTOSAR/
├── tools.txt                    # Environment setup commands
├── ex1_memory_segments ... ex15_defensive_misra/
│   ├── README.md                # Exercise write-up & instructions
│   ├── Makefile
│   ├── linker.ld
│   ├── startup.c
│   ├── src/                     # Exercise source code
│   ├── analysis/                # Generated build/analysis artifacts
│   └── build/                   # Build output
└── LICENSE
```

## License

This project is licensed under the terms of the license in [LICENSE](LICENSE) (GNU GPLv3).
