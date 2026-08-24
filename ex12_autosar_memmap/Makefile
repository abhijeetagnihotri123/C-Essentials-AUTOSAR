# Makefile for Exercise 12: AUTOSAR MemMap.h Memory Section Placement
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
       $(SRC_DIR)/main.c

# Object files
OBJS = $(SRCS:%.c=$(BUILD_DIR)/%.o)

# Output
TARGET = $(BUILD_DIR)/memmap_demo.elf

# Colors
GREEN = \033[0;32m
YELLOW = \033[0;33m
CYAN = \033[0;36m
NC = \033[0m

.PHONY: all clean compile analyze run debug gdb help

# Default target
all: compile analyze

# Create build directories
#
# IMPORTANT: this target is deliberately NOT named "$(BUILD_DIR)" (i.e. not
# literally "build"). BUILD_DIR expands to the string "build", which would
# collide with a phony "build:" convenience target if one is ever added --
# Make treats identically-named targets as ONE target and merges/overrides
# their recipes, silently dropping whichever one loses. Using a stamp file
# avoids that collision entirely regardless of what targets get added later.
$(BUILD_DIR)/.dirstamp:
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(BUILD_DIR)/$(SRC_DIR)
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
	@echo "$(YELLOW)Analyzing Memory Section Placement...$(NC)"
	@echo "$(YELLOW)============================================$(NC)"
	@echo ""
	@echo "$(GREEN)1. Generating disassembly...$(NC)"
	@$(OBJDUMP) -d $(TARGET) > $(ANALYSIS_DIR)/disassembly.txt
	@echo "   -> $(ANALYSIS_DIR)/disassembly.txt"
	@echo ""
	@echo "$(GREEN)2. Generating section headers...$(NC)"
	@$(OBJDUMP) -h $(TARGET) > $(ANALYSIS_DIR)/sections.txt
	@echo "   -> $(ANALYSIS_DIR)/sections.txt"
	@echo ""
	@echo "$(GREEN)3. Generating symbol table...$(NC)"
	@$(OBJDUMP) -t $(TARGET) > $(ANALYSIS_DIR)/symbols.txt
	@echo "   -> $(ANALYSIS_DIR)/symbols.txt"
	@echo ""
	@echo "$(GREEN)4. Finding MemMap-placed symbols...$(NC)"
	@$(OBJDUMP) -t $(TARGET) | grep -E "appl_code|appl_const|appl_bss|normal_function|fast_function|counter|config_value" > $(ANALYSIS_DIR)/memmap_symbols.txt 2>/dev/null || true
	@echo "   -> $(ANALYSIS_DIR)/memmap_symbols.txt"
	@echo ""
	@echo "$(YELLOW)============================================$(NC)"
	@echo "$(YELLOW)Analysis Complete!$(NC)"
	@echo "$(YELLOW)============================================$(NC)"
	@echo ""
	@echo "$(CYAN)What to do next:$(NC)"
	@echo "  1. Check analysis/memmap_symbols.txt -- confirm normal_function"
	@echo "     is in .appl_code (Flash) and fast_function is in"
	@echo "     .appl_code_fast (RAM)"
	@echo "  2. Run 'make gdb' to debug interactively"
	@echo "  3. Compare addresses against linker.ld's MEMORY regions"
	@echo ""

# Run in QEMU
run: $(TARGET)
	@echo "$(GREEN)Starting QEMU...$(NC)"
	@echo "Press Ctrl+A then X to exit"
	@qemu-system-arm -M lm3s6965evb -kernel $(TARGET) -nographic

# Start QEMU in debug mode
debug: $(TARGET)
	@echo "$(GREEN)Starting QEMU in debug mode...$(NC)"
	@echo "Connect with GDB in another terminal: make gdb"
	@qemu-system-arm -M lm3s6965evb -kernel $(TARGET) -nographic -s -S

# Connect GDB
gdb: $(TARGET)
	@echo "$(CYAN)============================================$(NC)"
	@echo "$(CYAN)GDB MemMap Section Inspection Guide$(NC)"
	@echo "$(CYAN)============================================$(NC)"
	@echo ""
	@echo "$(YELLOW)Useful commands for section inspection:$(NC)"
	@echo ""
	@echo "  $(GREEN)print &normal_function$(NC)   - Address in Flash (.appl_code)"
	@echo "  $(GREEN)print &fast_function$(NC)     - Address in RAM (.appl_code_fast)"
	@echo "  $(GREEN)print &counter$(NC)           - Address in RAM (.appl_bss)"
	@echo "  $(GREEN)print &config_value$(NC)      - Address in Flash (.appl_const)"
	@echo "  $(GREEN)info symbol <addr>$(NC)       - Identify what's at an address"
	@echo "  $(GREEN)continue$(NC)                 - Go to next breakpoint"
	@echo ""
	@echo "$(CYAN)============================================$(NC)"
	@echo ""
	@gdb-multiarch -ex "target remote :1234" \
	               -ex "file $(TARGET)" \
	               -ex "break main" \
	               -ex "break normal_function" \
	               -ex "break fast_function" \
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
	@echo "$(CYAN)Exercise 12: AUTOSAR MemMap.h Section Placement$(NC)"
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
	@echo "  4. Compare normal_function vs fast_function addresses"
	@echo ""
	@echo "$(CYAN)Key Learning Points:$(NC)"
	@echo "  - AUTOSAR MemMap.h section-placement pattern"
	@echo "  - APPL_START_SEC_*/APPL_STOP_SEC_* bracketing macros"
	@echo "  - Code executing from Flash vs RAM"
	@echo "  - FUNC/VAR/CONST macros (Compiler.h abstraction)"
	@echo ""
