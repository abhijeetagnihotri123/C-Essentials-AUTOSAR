# Makefile for Exercise 2: Stack Growth Analysis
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
         -fno-omit-frame-pointer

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
       $(SRC_DIR)/stack_demo.c \
       $(SRC_DIR)/main.c

# Object files
OBJS = $(SRCS:%.c=$(BUILD_DIR)/%.o)

# Output
TARGET = $(BUILD_DIR)/ex2_stack_analysis.elf

# Colors for output
GREEN = \033[0;32m
YELLOW = \033[0;33m
BLUE = \033[0;34m
RED = \033[0;31m
NC = \033[0m # No Color

.PHONY: all clean build analyze run debug gdb help stack-info

# Default target
all: build analyze stack-info

# Create build directory
#
# IMPORTANT: this target is deliberately NOT named "$(BUILD_DIR)" (i.e. not
# literally "build"). BUILD_DIR expands to the string "build", which is the
# exact same name as the phony "build:" convenience target below. Make
# treats identically-named targets as ONE target with the recipes merged/
# overridden -- so a rule literally named "build" here would silently
# replace (or be replaced by) the "build:" wrapper target's recipe further
# down, produce "overriding recipe" warnings, and create a circular
# dependency (build/startup.o -> build -> $(TARGET) -> build/startup.o)
# that Make breaks by DROPPING the directory-creation step entirely --
# which is exactly what caused "Fatal error: can't create build/startup.o:
# No such file or directory". Using a stamp file avoids the collision.
$(BUILD_DIR)/.dirstamp:
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(BUILD_DIR)/src
	@mkdir -p $(ANALYSIS_DIR)
	@touch $(BUILD_DIR)/.dirstamp

# Compile source files
$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)/.dirstamp
	@echo "$(GREEN)Compiling $<...$(NC)"
	@$(CC) $(CFLAGS) -c $< -o $@

# Link executable
$(TARGET): $(OBJS)
	@echo "$(GREEN)Linking...$(NC)"
	@$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) -o $@
	@echo "$(GREEN)Build complete: $(TARGET)$(NC)"

# Build the project
build: $(TARGET)
	@echo ""
	@echo "$(YELLOW)============================================$(NC)"
	@echo "$(YELLOW)Build Summary$(NC)"
	@echo "$(YELLOW)============================================$(NC)"
	@$(SIZE) $(TARGET)
	@echo ""
	@echo "$(GREEN)Next step: Run 'make run' to see stack growth!$(NC)"

# Analyze with objdump
analyze: $(TARGET)
	@echo ""
	@echo "$(YELLOW)============================================$(NC)"
	@echo "$(YELLOW)Generating Analysis Files...$(NC)"
	@echo "$(YELLOW)============================================$(NC)"
	@echo ""
	@echo "$(GREEN)1. Generating disassembly with stack info...$(NC)"
	@$(OBJDUMP) -d $(TARGET) > $(ANALYSIS_DIR)/disassembly.txt
	@echo "   → $(ANALYSIS_DIR)/disassembly.txt"
	@echo ""
	@echo "$(GREEN)2. Generating symbol table...$(NC)"
	@$(OBJDUMP) -t $(TARGET) > $(ANALYSIS_DIR)/symbols.txt
	@echo "   → $(ANALYSIS_DIR)/symbols.txt"
	@echo ""
	@echo "$(GREEN)3. Generating memory layout...$(NC)"
	@$(OBJDUMP) -h $(TARGET) > $(ANALYSIS_DIR)/sections.txt
	@echo "   → $(ANALYSIS_DIR)/sections.txt"
	@echo ""

# Stack information
stack-info: $(TARGET)
	@echo "$(BLUE)============================================$(NC)"
	@echo "$(BLUE)Stack Configuration Analysis$(NC)"
	@echo "$(BLUE)============================================$(NC)"
	@echo ""
	@echo "$(GREEN)Memory Layout:$(NC)"
	@grep -E "(stack|Stack)" $(ANALYSIS_DIR)/symbols.txt 2>/dev/null || echo "  Stack symbols in linker script"
	@echo ""
	@echo "$(GREEN)Expected Stack Layout (LM3S6965):$(NC)"
	@echo "  Stack Start: 0x20002000 (top of 8KB RAM)"
	@echo "  Stack Size:  8192 bytes (8KB)"
	@echo "  Stack End:   0x20000000 (bottom of RAM)"
	@echo "  Growth:      Downward (high → low addresses)"
	@echo ""
	@echo "$(GREEN)Function Stack Usage (estimated):$(NC)"
	@echo "  - level1_function(): ~32 bytes"
	@echo "  - level2_function(): ~32 bytes" 
	@echo "  - level3_function(): ~32 bytes"
	@echo "  - recursive_stack_demo(): ~32 bytes per level"
	@echo ""
	@echo "$(YELLOW)Run 'make run' to see actual addresses!$(NC)"
	@echo ""

# Run in QEMU
run: $(TARGET)
	@echo "$(GREEN)Starting QEMU - Stack Growth Demo...$(NC)"
	@echo "$(BLUE)Watch the addresses decrease as we go deeper!$(NC)"
	@echo "Press Ctrl+A then X to exit QEMU"
	@echo ""
	@qemu-system-arm -machine lm3s6965evb -nographic -kernel $(TARGET)

# Start QEMU in debug mode
debug: $(TARGET)
	@echo "$(GREEN)Starting QEMU in debug mode...$(NC)"
	@echo "$(BLUE)Connect with GDB: make gdb$(NC)"
	@echo ""
	@echo "$(YELLOW)Suggested GDB workflow:$(NC)"
	@echo "  1. break level1_function"
	@echo "  2. break level2_function"
	@echo "  3. break level3_function"
	@echo "  4. continue and check $$sp at each break"
	@echo ""
	@qemu-system-arm -machine lm3s6965evb -nographic -s -S -kernel $(TARGET)

# Connect GDB
gdb: $(TARGET)
	@echo "$(GREEN)Starting GDB for Stack Analysis...$(NC)"
	@gdb-multiarch -ex "target remote :1234" \
	               -ex "file $(TARGET)" \
	               -ex "break main" \
	               -ex "continue" \
	               -ex "print \$$sp" \
	               -ex "info registers sp" \
	               $(TARGET)

# Advanced GDB session with stack breakpoints
gdb-stack: $(TARGET)
	@echo "$(GREEN)Starting GDB with Stack Breakpoints...$(NC)"
	@gdb-multiarch -ex "target remote :1234" \
	               -ex "file $(TARGET)" \
	               -ex "break main" \
	               -ex "break level1_function" \
	               -ex "break level2_function" \
	               -ex "break level3_function" \
	               -ex "continue" \
	               $(TARGET)

# Clean build artifacts
clean:
	@echo "$(GREEN)Cleaning build artifacts...$(NC)"
	@rm -rf $(BUILD_DIR) $(ANALYSIS_DIR)
	@echo "$(GREEN)Clean complete$(NC)"

# Help
help:
	@echo "$(YELLOW)Exercise 2: Stack Growth Analysis$(NC)"
	@echo ""
	@echo "Available targets:"
	@echo "  make build      - Compile the project"
	@echo "  make analyze    - Generate analysis files"
	@echo "  make stack-info - Show stack configuration"
	@echo "  make run        - Run demo in QEMU (see stack addresses!)"
	@echo "  make debug      - Start QEMU in debug mode"
	@echo "  make gdb        - Connect GDB to QEMU"
	@echo "  make gdb-stack  - GDB with stack breakpoints preset"
	@echo "  make clean      - Remove build artifacts"
	@echo "  make all        - Build + analyze + stack info (default)"
	@echo ""
	@echo "$(GREEN)Quick Demo:$(NC)"
	@echo "  1. make run           (watch stack addresses!)"
	@echo "  2. make debug         (terminal 1)"
	@echo "  3. make gdb-stack     (terminal 2)"
	@echo ""
	@echo "$(BLUE)What to look for:$(NC)"
	@echo "  - Stack pointer decreases with each function call"
	@echo "  - Local variable addresses go from high → low"
	@echo "  - Recursion multiplies stack usage"
	@echo ""
