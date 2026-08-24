# Makefile for Exercise 4: AUTOSAR-Style Pointers and Data Types
# Target: TI Stellaris LM3S6965EVB (ARM Cortex-M3)

# Toolchain
CC = arm-none-eabi-gcc
OBJDUMP = arm-none-eabi-objdump
SIZE = arm-none-eabi-size

# Compiler flags
CFLAGS = -mcpu=cortex-m3 \
         -mthumb \
         -g3 \
         -O0 \
         -Wall \
         -Wextra \
         -std=c99 \
         -Iinclude

# Linker flags
LDFLAGS = -T linker.ld \
          -nostdlib \
          -Wl,-Map=build/output.map

# Directories
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
ANALYSIS_DIR = analysis

# Source files
SRCS = startup.c \
       $(SRC_DIR)/pointer_demo.c \
       $(SRC_DIR)/main.c

# Object files
OBJS = $(SRCS:%.c=$(BUILD_DIR)/%.o)

# Output
TARGET = $(BUILD_DIR)/pointer_demo.elf

# Colors
GREEN = \033[0;32m
YELLOW = \033[0;33m
CYAN = \033[0;36m
NC = \033[0m

.PHONY: all clean compile analyze run debug gdb help

# Default target
all: compile analyze

# Create directories
$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(BUILD_DIR)/src
	@mkdir -p $(ANALYSIS_DIR)

# Compile source files
$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	@echo "$(GREEN)Compiling $<...$(NC)"
	@$(CC) $(CFLAGS) -c $< -o $@

# Link executable
$(TARGET): $(OBJS)
	@echo "$(GREEN)Linking...$(NC)"
	@$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) -o $@
	@echo "$(GREEN)Build complete: $(TARGET)$(NC)"

# Compile target
compile: $(TARGET)
	@echo ""
	@echo "$(YELLOW)============================================$(NC)"
	@echo "$(YELLOW)Build Summary$(NC)"
	@echo "$(YELLOW)============================================$(NC)"
	@$(SIZE) $(TARGET)
	@echo ""
	@echo "$(GREEN)Next: Run 'make analyze' or 'make gdb'$(NC)"

# Analyze with objdump
analyze: $(TARGET)
	@echo ""
	@echo "$(YELLOW)============================================$(NC)"
	@echo "$(YELLOW)Analyzing Pointer Operations...$(NC)"
	@echo "$(YELLOW)============================================$(NC)"
	@echo ""
	@echo "$(GREEN)1. Generating disassembly...$(NC)"
	@$(OBJDUMP) -d $(TARGET) > $(ANALYSIS_DIR)/disassembly.txt
	@echo "   → $(ANALYSIS_DIR)/disassembly.txt"
	@echo ""
	@echo "$(GREEN)2. Generating symbol table...$(NC)"
	@$(OBJDUMP) -t $(TARGET) > $(ANALYSIS_DIR)/symbols.txt
	@echo "   → $(ANALYSIS_DIR)/symbols.txt"
	@echo ""
	@echo "$(GREEN)3. Finding pointer-related symbols...$(NC)"
	@$(OBJDUMP) -t $(TARGET) | grep -E "ptr|demo_|channel_array|level" > $(ANALYSIS_DIR)/pointer_symbols.txt 2>/dev/null || true
	@echo "   → $(ANALYSIS_DIR)/pointer_symbols.txt"
	@echo ""
	@echo "$(YELLOW)============================================$(NC)"
	@echo "$(YELLOW)Analysis Complete!$(NC)"
	@echo "$(YELLOW)============================================$(NC)"
	@echo ""
	@echo "$(CYAN)What to do next:$(NC)"
	@echo "  1. Run 'make gdb' to debug interactively"
	@echo "  2. At each breakpoint, examine pointer operations"
	@echo "  3. Compare addresses and values"
	@echo ""

# Run in QEMU
run: $(TARGET)
	@echo "$(GREEN)Starting QEMU...$(NC)"
	@echo "Press Ctrl+A then X to exit"
	@qemu-system-arm -machine lm3s6965evb -nographic -kernel $(TARGET)

# Start QEMU in debug mode
debug: $(TARGET)
	@echo "$(GREEN)Starting QEMU in debug mode...$(NC)"
	@echo "Connect with GDB in another terminal: make gdb"
	@qemu-system-arm -machine lm3s6965evb -nographic -s -S -kernel $(TARGET)

# Connect GDB
gdb: $(TARGET)
	@echo "$(CYAN)============================================$(NC)"
	@echo "$(CYAN)GDB Pointer Inspection Guide$(NC)"
	@echo "$(CYAN)============================================$(NC)"
	@echo ""
	@echo "$(YELLOW)Useful commands for pointer inspection:$(NC)"
	@echo ""
	@echo "  $(GREEN)print &variable$(NC)         - Get address of variable"
	@echo "  $(GREEN)print *pointer$(NC)          - Get value at pointer"
	@echo "  $(GREEN)print pointer$(NC)           - Get pointer address value"
	@echo "  $(GREEN)print /x address$(NC)        - Print in hexadecimal"
	@echo "  $(GREEN)print sizeof(type)$(NC)      - Get size of type"
	@echo "  $(GREEN)x/4xw address$(NC)           - Examine memory (4 words)"
	@echo "  $(GREEN)info locals$(NC)             - Show all local variables"
	@echo "  $(GREEN)continue$(NC)                - Go to next breakpoint"
	@echo ""
	@echo "$(CYAN)============================================$(NC)"
	@echo ""
	@gdb-multiarch -ex "target remote :1234" \
	               -ex "file $(TARGET)" \
	               -ex "break main" \
	               -ex "break demonstrate_dereference_and_address" \
	               -ex "break demonstrate_null_ptr" \
	               -ex "break demonstrate_pointer_arithmetic" \
	               -ex "break demonstrate_array_base_pointer" \
	               -ex "break demonstrate_const_pointers" \
	               -ex "continue" \
	               $(TARGET)

# Clean
clean:
	@echo "$(GREEN)Cleaning build artifacts...$(NC)"
	@rm -rf $(BUILD_DIR) $(ANALYSIS_DIR)
	@echo "$(GREEN)Clean complete$(NC)"

# Help
help:
	@echo "$(CYAN)================================================$(NC)"
	@echo "$(CYAN)Exercise 4: AUTOSAR Pointers & Data Types$(NC)"
	@echo "$(CYAN)================================================$(NC)"
	@echo ""
	@echo "$(YELLOW)Available targets:$(NC)"
	@echo "  make all     - Build and analyze (default)"
	@echo "  make compile - Compile the project"
	@echo "  make analyze - Generate analysis files"
	@echo "  make run     - Run in QEMU"
	@echo "  make debug   - Start QEMU for debugging"
	@echo "  make gdb     - Connect GDB to QEMU"
	@echo "  make clean   - Remove build artifacts"
	@echo ""
	@echo "$(YELLOW)Recommended workflow:$(NC)"
	@echo "  1. make all          (build + analyze)"
	@echo "  2. make debug        (in terminal 1)"
	@echo "  3. make gdb          (in terminal 2)"
	@echo "  4. Step through breakpoints"
	@echo "  5. Examine pointers at each demo"
	@echo ""
	@echo "$(CYAN)Key Learning Points:$(NC)"
	@echo "  • AUTOSAR type definitions (uint8, uint16, etc.)"
	@echo "  • Pointer operators (* and &)"
	@echo "  • NULL_PTR handling"
	@echo "  • Pointer arithmetic"
	@echo "  • Array access via pointers"
	@echo "  • Const pointer variations"
	@echo ""
