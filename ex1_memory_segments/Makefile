# Makefile for Exercise 1: Memory Segments Analysis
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
         -std=c99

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
       $(SRC_DIR)/port_demo.c \
       $(SRC_DIR)/main.c

# Object files (map each source to build directory)
OBJS = $(BUILD_DIR)/startup.o \
       $(BUILD_DIR)/src/port_demo.o \
       $(BUILD_DIR)/src/main.o

# Output
TARGET = $(BUILD_DIR)/ex1_memory_segments.elf

# Colors for output
GREEN = \033[0;32m
YELLOW = \033[0;33m
NC = \033[0m # No Color

.PHONY: all clean analyze run debug gdb help

# Default target
all: directories $(TARGET) analyze

# Create all necessary directories
directories:
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(BUILD_DIR)/src
	@mkdir -p $(ANALYSIS_DIR)

# Compile startup.c
$(BUILD_DIR)/startup.o: startup.c | directories
	@echo "$(GREEN)Compiling startup.c...$(NC)"
	@$(CC) $(CFLAGS) -c startup.c -o $(BUILD_DIR)/startup.o

# Compile source files in src directory  
$(BUILD_DIR)/src/%.o: $(SRC_DIR)/%.c | directories
	@echo "$(GREEN)Compiling $(SRC_DIR)/$*.c...$(NC)"
	@$(CC) $(CFLAGS) -c $(SRC_DIR)/$*.c -o $(BUILD_DIR)/src/$*.o

# Link executable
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
	@echo "$(YELLOW)Analyzing Memory Segments...$(NC)"
	@echo "$(YELLOW)============================================$(NC)"
	@echo ""
	@echo "$(GREEN)1. Generating section headers...$(NC)"
	@$(OBJDUMP) -h $(TARGET) > $(ANALYSIS_DIR)/sections.txt
	@echo "   → $(ANALYSIS_DIR)/sections.txt"
	@echo ""
	@echo "$(GREEN)2. Generating symbol table...$(NC)"
	@$(OBJDUMP) -t $(TARGET) > $(ANALYSIS_DIR)/symbols.txt
	@echo "   → $(ANALYSIS_DIR)/symbols.txt"
	@echo ""
	@echo "$(GREEN)3. Generating disassembly...$(NC)"
	@$(OBJDUMP) -d $(TARGET) > $(ANALYSIS_DIR)/disassembly.txt
	@echo "   → $(ANALYSIS_DIR)/disassembly.txt"
	@echo ""
	@echo "$(GREEN)4. Generating memory size report...$(NC)"
	@$(SIZE) $(TARGET) > $(ANALYSIS_DIR)/size.txt
	@$(SIZE) $(TARGET)
	@echo "   → $(ANALYSIS_DIR)/size.txt"
	@echo ""
	@echo "$(YELLOW)============================================$(NC)"
	@echo "$(YELLOW)Analysis Complete!$(NC)"
	@echo "$(YELLOW)============================================$(NC)"
	@echo ""
	@echo "$(GREEN)What to do next:$(NC)"
	@echo "  1. Open $(ANALYSIS_DIR)/sections.txt"
	@echo "     - Find .text, .rodata, .data, .bss sections"
	@echo "     - Note the VMA (Virtual Memory Address) for each"
	@echo ""
	@echo "  2. Open $(ANALYSIS_DIR)/symbols.txt"
	@echo "     - Find 'pin_modes' - which section?"
	@echo "     - Find 'error_count' - which section?"
	@echo "     - Find 'initialized' - which section?"
	@echo ""
	@echo "  3. Open $(ANALYSIS_DIR)/size.txt"
	@echo "     - Calculate total Flash usage"
	@echo "     - Calculate total RAM usage"
	@echo ""
	@echo "$(GREEN)Or run 'make debug' + 'make gdb' to inspect with debugger$(NC)"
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
	@echo "$(GREEN)Starting GDB...$(NC)"
	@gdb-multiarch -ex "target remote :1234" \
	               -ex "file $(TARGET)" \
	               -ex "break main" \
	               -ex "continue" \
	               $(TARGET)

# Clean build artifacts
clean:
	@echo "$(GREEN)Cleaning build artifacts...$(NC)"
	@rm -rf $(BUILD_DIR)
	@rm -f $(ANALYSIS_DIR)/*.txt
	@echo "$(GREEN)Clean complete$(NC)"

# Help
help:
	@echo "$(YELLOW)Exercise 1: Memory Segments Analysis$(NC)"
	@echo ""
	@echo "Available targets:"
	@echo "  make all     - Build and analyze (default)"
	@echo "  make analyze - Run objdump analysis"
	@echo "  make run     - Run in QEMU"
	@echo "  make debug   - Start QEMU in debug mode"
	@echo "  make gdb     - Connect GDB to QEMU"
	@echo "  make clean   - Remove build artifacts"
	@echo "  make help    - Show this help"
	@echo ""
	@echo "Typical workflow:"
	@echo "  1. make all          (build + analyze)"
	@echo "  2. Review analysis/*.txt files"
	@echo "  3. make debug        (in terminal 1)"
	@echo "  4. make gdb          (in terminal 2)"
	@echo ""
	@echo "$(GREEN)Prerequisites:$(NC)"
	@echo "  - arm-none-eabi-gcc (ARM toolchain)"
	@echo "  - qemu-system-arm (QEMU emulator)"
	@echo "  - gdb-multiarch (for debugging)"
	@echo ""
	@echo "$(GREEN)If you get 'command not found' errors:$(NC)"
	@echo "  sudo apt-get install gcc-arm-none-eabi"
	@echo "  sudo apt-get install qemu-system-arm"
	@echo "  sudo apt-get install gdb-multiarch"
	@echo ""

# Debug target to show what Make is trying to build
debug-makefile:
	@echo "Source files: $(SRCS)"
	@echo "Object files: $(OBJS)"
	@echo "Target: $(TARGET)"
	@echo "Build dir: $(BUILD_DIR)"
