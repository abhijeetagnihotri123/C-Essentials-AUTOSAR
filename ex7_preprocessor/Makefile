# Makefile for Exercise 5: Preprocessor directives and macros
# Target: TI Stellaris LM3S6965EVB (ARM Cortex-M3)

# Toolchain
CC = arm-none-eabi-gcc
OBJDUMP = arm-none-eabi-objdump
OBJCOPY = arm-none-eabi-objcopy
SIZE = arm-none-eabi-size

# Compiler flags
CFLAGS = -mcpu=cortex-m3 \
         -mthumb \
         -g3 \
         -O0 \
         -Wall \
         -Wextra \
         -std=c99 \
         -I.

# Linker flags
LDFLAGS = -T linker.ld \
          -nostdlib \
          -Wl,-Map=build/output.map

# Directories
SRC_DIR = src
BUILD_DIR = build
ANALYSIS_DIR = analysis

# Source files
SRCS = startup.c \
       $(SRC_DIR)/macro_demo.c \
       $(SRC_DIR)/main.c

# Object files
OBJS = $(BUILD_DIR)/startup.o \
       $(BUILD_DIR)/src/macro_demo.o \
       $(BUILD_DIR)/src/main.o

# Output
TARGET = $(BUILD_DIR)/ex5_preprocessor.elf

# GDB commands file at project root (NOT inside analysis/)
GDB_CMD = gdb_commands.txt

# Colors
GREEN = \033[0;32m
YELLOW = \033[0;33m
CYAN  = \033[0;36m
NC    = \033[0m

.PHONY: all clean analyze preprocess run debug gdb gdb-raw help directories

all: directories $(TARGET) analyze preprocess

directories:
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(BUILD_DIR)/src
	@mkdir -p $(ANALYSIS_DIR)

# Compile startup.c
$(BUILD_DIR)/startup.o: startup.c | directories
	@echo "$(GREEN)Compiling startup.c...$(NC)"
	@$(CC) $(CFLAGS) -c startup.c -o $(BUILD_DIR)/startup.o

# Compile src/*.c
$(BUILD_DIR)/src/%.o: $(SRC_DIR)/%.c | directories
	@echo "$(GREEN)Compiling $(SRC_DIR)/$*.c...$(NC)"
	@$(CC) $(CFLAGS) -c $(SRC_DIR)/$*.c -o $(BUILD_DIR)/src/$*.o

# Link
$(TARGET): $(OBJS) | directories
	@echo "$(GREEN)Linking...$(NC)"
	@$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) -o $@
	@echo "$(GREEN)Build complete: $(TARGET)$(NC)"
	@echo ""
	@echo "$(YELLOW)============================================$(NC)"
	@echo "$(YELLOW)Build Summary$(NC)"
	@echo "$(YELLOW)============================================$(NC)"
	@$(SIZE) $(TARGET)
	@echo ""

# Analyze with objdump
analyze: $(TARGET)
	@echo ""
	@echo "$(YELLOW)============================================$(NC)"
	@echo "$(YELLOW)Generating analysis files...$(NC)"
	@echo "$(YELLOW)============================================$(NC)"
	@$(OBJDUMP) -h $(TARGET) > $(ANALYSIS_DIR)/sections.txt
	@echo "  -> $(ANALYSIS_DIR)/sections.txt"
	@$(OBJDUMP) -t $(TARGET) > $(ANALYSIS_DIR)/symbols.txt
	@echo "  -> $(ANALYSIS_DIR)/symbols.txt"
	@$(OBJDUMP) -d $(TARGET) > $(ANALYSIS_DIR)/disassembly.txt
	@echo "  -> $(ANALYSIS_DIR)/disassembly.txt"
	@$(SIZE) $(TARGET) > $(ANALYSIS_DIR)/size.txt
	@echo "  -> $(ANALYSIS_DIR)/size.txt"
	@echo ""

# ---------------------------------------------------------------
# PREPROCESS target - shows exactly what the C preprocessor sees
#
# -E  : stop after preprocessing (no compilation)
# -P  : suppress line markers so output is readable
#
# This is the RELIABLE way to inspect macro expansion.
# It does not depend on GDB or DWARF macro debug info.
# ---------------------------------------------------------------
preprocess: directories
	@echo ""
	@echo "$(CYAN)============================================$(NC)"
	@echo "$(CYAN)Running preprocessor on macro_demo.c...$(NC)"
	@echo "$(CYAN)============================================$(NC)"
	@echo ""
	@echo "$(GREEN)1. Full preprocessed output (includes expanded)...$(NC)"
	@$(CC) -E -P $(CFLAGS) $(SRC_DIR)/macro_demo.c \
	    -o $(ANALYSIS_DIR)/macro_demo_preprocessed.c
	@echo "   -> $(ANALYSIS_DIR)/macro_demo_preprocessed.c"
	@echo ""
	@echo "$(GREEN)2. Extracting macro expansion examples...$(NC)"
	@echo "---------------------------------------------"   > $(ANALYSIS_DIR)/macro_expansions.txt
	@echo "MACRO EXPANSION ANALYSIS"                        >> $(ANALYSIS_DIR)/macro_expansions.txt
	@echo "Source: src/macro_demo.c"                        >> $(ANALYSIS_DIR)/macro_expansions.txt
	@echo "---------------------------------------------"   >> $(ANALYSIS_DIR)/macro_expansions.txt
	@echo ""                                                 >> $(ANALYSIS_DIR)/macro_expansions.txt
	@echo "[SAFE MACROS]"                                    >> $(ANALYSIS_DIR)/macro_expansions.txt
	@grep -A1 "demo_good_square\|demo_min\|demo_max\|demo_square\|demo_high_byte\|demo_array_size\|demo_bit_ops" \
	    $(ANALYSIS_DIR)/macro_demo_preprocessed.c           >> $(ANALYSIS_DIR)/macro_expansions.txt 2>/dev/null || true
	@echo ""                                                 >> $(ANALYSIS_DIR)/macro_expansions.txt
	@echo "[PITFALL MACROS]"                                 >> $(ANALYSIS_DIR)/macro_expansions.txt
	@grep -A1 "demo_bad_square\|demo_bad_10x\|demo_good_10x" \
	    $(ANALYSIS_DIR)/macro_demo_preprocessed.c           >> $(ANALYSIS_DIR)/macro_expansions.txt 2>/dev/null || true
	@echo "   -> $(ANALYSIS_DIR)/macro_expansions.txt"
	@echo ""
	@echo "$(GREEN)3. Showing macro definitions in headers...$(NC)"
	@$(CC) -E -dM $(CFLAGS) $(SRC_DIR)/macro_demo.c \
	    -o $(ANALYSIS_DIR)/macro_definitions.txt
	@echo "   -> $(ANALYSIS_DIR)/macro_definitions.txt"
	@echo ""
	@echo "$(CYAN)============================================$(NC)"
	@echo "$(CYAN)KEY FILE: $(ANALYSIS_DIR)/macro_demo_preprocessed.c$(NC)"
	@echo "$(CYAN)  Open this file to see EXACTLY what the$(NC)"
	@echo "$(CYAN)  compiler sees after macro expansion!$(NC)"
	@echo "$(CYAN)============================================$(NC)"
	@echo ""
	@echo "$(GREEN)Useful grep commands:$(NC)"
	@echo "  grep 'demo_bad_square'  $(ANALYSIS_DIR)/macro_demo_preprocessed.c"
	@echo "  grep 'demo_good_square' $(ANALYSIS_DIR)/macro_demo_preprocessed.c"
	@echo "  grep 'demo_bit_ops'     $(ANALYSIS_DIR)/macro_demo_preprocessed.c"
	@echo "  grep 'DET_REPORT'       $(ANALYSIS_DIR)/macro_demo_preprocessed.c"
	@echo ""

# Run in QEMU
run: $(TARGET)
	@echo "$(GREEN)Starting QEMU...$(NC)"
	@echo "Press Ctrl+A then X to exit"
	@qemu-system-arm -machine lm3s6965evb -nographic -kernel $(TARGET)

# Start QEMU in debug mode
debug: $(TARGET)
	@echo "$(GREEN)Starting QEMU (debug, gdb server on :1234)...$(NC)"
	@qemu-system-arm -machine lm3s6965evb -nographic -s -S -kernel $(TARGET)

# GDB with analysis script
gdb: $(TARGET)
	@echo "$(GREEN)Starting GDB with $(GDB_CMD)...$(NC)"
	@gdb-multiarch -x $(GDB_CMD) $(TARGET)

# Raw GDB for free exploration
gdb-raw: $(TARGET)
	@echo "$(GREEN)Starting GDB (no script)...$(NC)"
	@gdb-multiarch -ex "target remote :1234" \
	               -ex "file $(TARGET)" \
	               $(TARGET)

# Clean - NEVER touches gdb_commands.txt at project root
clean:
	@echo "$(GREEN)Cleaning build artifacts...$(NC)"
	@rm -rf $(BUILD_DIR)
	@rm -f $(ANALYSIS_DIR)/sections.txt
	@rm -f $(ANALYSIS_DIR)/symbols.txt
	@rm -f $(ANALYSIS_DIR)/disassembly.txt
	@rm -f $(ANALYSIS_DIR)/size.txt
	@rm -f $(ANALYSIS_DIR)/macro_demo_preprocessed.c
	@rm -f $(ANALYSIS_DIR)/macro_expansions.txt
	@rm -f $(ANALYSIS_DIR)/macro_definitions.txt
	@echo "$(GREEN)Clean complete ($(GDB_CMD) preserved)$(NC)"

help:
	@echo "$(YELLOW)Exercise 5: Preprocessor and Macros$(NC)"
	@echo ""
	@echo "Targets:"
	@echo "  make all        - Build + analyze + preprocess (default)"
	@echo "  make preprocess - Run -E on macro_demo.c (see expansions!)"
	@echo "  make analyze    - Run objdump analysis"
	@echo "  make debug      - Start QEMU debug mode (terminal 1)"
	@echo "  make gdb        - Connect GDB with analysis script (terminal 2)"
	@echo "  make gdb-raw    - Connect GDB without script"
	@echo "  make run        - Run in QEMU (no debug)"
	@echo "  make clean      - Remove build + generated analysis files"
	@echo ""
	@echo "$(CYAN)KEY INSIGHT:$(NC)"
	@echo "  After 'make all', open:"
	@echo "  $(ANALYSIS_DIR)/macro_demo_preprocessed.c"
	@echo "  to see EXACTLY what the C compiler received after"
	@echo "  macro expansion — no GDB needed!"
	@echo ""
