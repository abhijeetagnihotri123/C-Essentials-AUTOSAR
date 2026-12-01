# Makefile for Exercise 3: AUTOSAR Type System & Standards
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
         -Wpedantic \
         -Wconversion \
         -std=c99 \
         -fno-omit-frame-pointer \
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
       $(SRC_DIR)/bad_types_demo.c \
       $(SRC_DIR)/good_types_demo.c \
       $(SRC_DIR)/main.c

# Object files
OBJS = $(SRCS:%.c=$(BUILD_DIR)/%.o)

# Output
TARGET = $(BUILD_DIR)/ex3_autosar_types.elf

# Colors for output
GREEN = \033[0;32m
YELLOW = \033[0;33m
BLUE = \033[0;34m
RED = \033[0;31m
CYAN = \033[0;36m
NC = \033[0m # No Color

.PHONY: all clean build analyze run debug gdb help type-analysis

# Default target
all: build analyze type-analysis

# Create build directory
#
# IMPORTANT: this target is deliberately NOT named "$(BUILD_DIR)" (i.e. not
# literally "build"). BUILD_DIR expands to the string "build", which is the
# exact same name as the phony "build:" convenience target below. Make
# treats identically-named targets as ONE target with the recipes merged/
# overridden — so a rule literally named "build" here would silently
# replace (or be replaced by) the "build:" wrapper target's recipe further
# down, produce "overriding recipe" warnings, and create a circular
# dependency (build/startup.o -> build -> $(TARGET) -> build/startup.o)
# that Make breaks by DROPPING the directory-creation step entirely —
# which is exactly what caused "Fatal error: can't create build/startup.o:
# No such file or directory" before this fix. Using a stamp file avoids
# the name collision entirely.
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
	@echo "$(GREEN)Next step: Run 'make run' to see type safety in action!$(NC)"

# Analyze with objdump
analyze: $(TARGET)
	@echo ""
	@echo "$(YELLOW)============================================$(NC)"
	@echo "$(YELLOW)Generating Analysis Files...$(NC)"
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
	@echo "$(GREEN)3. Generating section headers...$(NC)"
	@$(OBJDUMP) -h $(TARGET) > $(ANALYSIS_DIR)/sections.txt
	@echo "   → $(ANALYSIS_DIR)/sections.txt"
	@echo ""

# Type analysis
type-analysis: $(TARGET)
	@echo "$(CYAN)============================================$(NC)"
	@echo "$(CYAN)AUTOSAR Type System Analysis$(NC)"
	@echo "$(CYAN)============================================$(NC)"
	@echo ""
	@echo "$(GREEN)Standard Type Sizes (should be consistent across platforms):$(NC)"
	@echo "  uint8:   1 byte  (0 to 255)"
	@echo "  uint16:  2 bytes (0 to 65535)"
	@echo "  uint32:  4 bytes (0 to 4294967295)"
	@echo "  sint8:   1 byte  (-128 to 127)"
	@echo "  sint16:  2 bytes (-32768 to 32767)"
	@echo "  sint32:  4 bytes (-2147483648 to 2147483647)"
	@echo "  boolean: 1 byte  (TRUE/FALSE)"
	@echo ""
	@echo "$(GREEN)Module-Specific Types Examples:$(NC)"
	@echo "  CanId_Type:        uint16 (0..2047 for standard CAN)"
	@echo "  Adc_ValueType:     uint16 (0..4095 for 12-bit ADC)"
	@echo "  Pwm_DutyCycleType: uint16 (0x0000..0x8000 = 0..100%)"
	@echo ""
	@echo "$(GREEN)Standard Return Types:$(NC)"
	@echo "  E_OK:     0x00 (Success)"
	@echo "  E_NOT_OK: 0x01 (Failure)"
	@echo ""
	@echo "$(GREEN)Benefits over Primitive Types:$(NC)"
	@echo "  ✓ Platform independence"
	@echo "  ✓ Clear intent and range"
	@echo "  ✓ Compile-time type safety"
	@echo "  ✓ No magic numbers"
	@echo "  ✓ Standard return codes"
	@echo ""
	@echo "$(YELLOW)Run 'make run' to see the comparison in action!$(NC)"
	@echo ""

# Run in QEMU
run: $(TARGET)
	@echo "$(GREEN)Starting QEMU - Type System Demo...$(NC)"
	@echo "$(BLUE)Watch the comparison between primitive and AUTOSAR types!$(NC)"
	@echo "Press Ctrl+A then X to exit QEMU"
	@echo ""
	@qemu-system-arm -machine lm3s6965evb -nographic -kernel $(TARGET)

# Start QEMU in debug mode
debug: $(TARGET)
	@echo "$(GREEN)Starting QEMU in debug mode...$(NC)"
	@echo "$(BLUE)Connect with GDB: make gdb$(NC)"
	@echo ""
	@echo "$(YELLOW)Suggested GDB workflow for type analysis:$(NC)"
	@echo "  1. print sizeof(uint8)"
	@echo "  2. print sizeof(uint16)"
	@echo "  3. print sizeof(uint32)"
	@echo "  4. print sizeof(int)      # Compare with primitives"
	@echo "  5. print sizeof(char)     # Compare with primitives"
	@echo "  6. print CAN_READY        # Check enum values"
	@echo "  7. print E_OK             # Check return codes"
	@echo ""
	@qemu-system-arm -machine lm3s6965evb -nographic -s -S -kernel $(TARGET)

# Connect GDB
gdb: $(TARGET)
	@echo "$(GREEN)Starting GDB for Type Analysis...$(NC)"
	@gdb-multiarch -ex "target remote :1234" \
	               -ex "file $(TARGET)" \
	               -ex "break Reset_Handler" \
	               -ex "continue" \
	               $(TARGET)

# Advanced GDB session with type analysis
gdb-types: $(TARGET)
	@echo "$(GREEN)Starting GDB with Type Analysis Commands...$(NC)"
	@gdb-multiarch -ex "target remote :1234" \
	               -ex "file $(TARGET)" \
	               -ex "break main" \
	               -ex "continue" \
	               -ex "print sizeof(uint8)" \
	               -ex "print sizeof(uint16)" \
	               -ex "print sizeof(uint32)" \
	               -ex "print sizeof(boolean)" \
	               $(TARGET)

# Type size verification
verify-types: $(TARGET)
	@echo "$(CYAN)============================================$(NC)"
	@echo "$(CYAN)Type Size Verification$(NC)"
	@echo "$(CYAN)============================================$(NC)"
	@echo ""
	@echo "$(GREEN)Extracting type size information from symbols...$(NC)"
	@grep -E "(uint8|uint16|uint32|boolean)" $(ANALYSIS_DIR)/symbols.txt 2>/dev/null || echo "  Type symbols embedded in code"
	@echo ""
	@echo "$(GREEN)Use 'make gdb-types' to verify sizes interactively$(NC)"
	@echo ""

# Clean build artifacts
clean:
	@echo "$(GREEN)Cleaning build artifacts...$(NC)"
	@rm -rf $(BUILD_DIR) $(ANALYSIS_DIR)
	@echo "$(GREEN)Clean complete$(NC)"

# Code style check (basic)
style-check:
	@echo "$(YELLOW)============================================$(NC)"
	@echo "$(YELLOW)AUTOSAR Style Check$(NC)"
	@echo "$(YELLOW)============================================$(NC)"
	@echo ""
	@echo "$(GREEN)Checking for AUTOSAR compliance...$(NC)"
	@echo ""
	@echo "$(BLUE)✓ Checking for magic numbers:$(NC)"
	@! grep -n "[^a-zA-Z_][0-9][0-9][0-9]*[^a-zA-Z_]" src/*.c || echo "  Found potential magic numbers!"
	@echo ""
	@echo "$(BLUE)✓ Checking for primitive type usage:$(NC)"
	@! grep -n "\<int\>\|\<char\>\|\<long\>\|\<short\>" src/*.c | grep -v "main\|include" || echo "  Found primitive types!"
	@echo ""
	@echo "$(BLUE)✓ Checking for AUTOSAR types:$(NC)"
	@grep -n "uint8\|uint16\|uint32\|boolean\|Std_ReturnType" src/*.c || echo "  No AUTOSAR types found"
	@echo ""

# Help
help:
	@echo "$(YELLOW)Exercise 3: AUTOSAR Type System & Standards$(NC)"
	@echo ""
	@echo "Available targets:"
	@echo "  make build         - Compile the project"
	@echo "  make analyze       - Generate analysis files"
	@echo "  make type-analysis - Show AUTOSAR type information"
	@echo "  make verify-types  - Verify type sizes"
	@echo "  make style-check   - Basic AUTOSAR style checking"
	@echo "  make run           - Run demo in QEMU (see type comparison!)"
	@echo "  make debug         - Start QEMU in debug mode"
	@echo "  make gdb           - Connect GDB to QEMU"
	@echo "  make gdb-types     - GDB with type analysis commands"
	@echo "  make clean         - Remove build artifacts"
	@echo "  make all           - Build + analyze + type-analysis (default)"
	@echo ""
	@echo "$(GREEN)Quick Demo:$(NC)"
	@echo "  1. make run           (see primitive vs AUTOSAR types!)"
	@echo "  2. make debug         (terminal 1)"
	@echo "  3. make gdb-types     (terminal 2 - interactive type analysis)"
	@echo ""
	@echo "$(BLUE)Learning Focus:$(NC)"
	@echo "  - Problems with int, char, long (platform dependent)"
	@echo "  - AUTOSAR types: uint8, uint16, uint32, boolean"
	@echo "  - Module-specific types: CanId_Type, Adc_ValueType"
	@echo "  - Standard returns: Std_ReturnType, E_OK, E_NOT_OK"
	@echo "  - Enums vs magic numbers for safety"
	@echo ""
