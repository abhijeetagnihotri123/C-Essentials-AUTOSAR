# Makefile for Exercise 4: typedef, static/extern, const/volatile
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
       $(SRC_DIR)/qualifier_demo.c \
       $(SRC_DIR)/module_a.c \
       $(SRC_DIR)/main.c

# Object files
OBJS = $(BUILD_DIR)/startup.o \
       $(BUILD_DIR)/src/qualifier_demo.o \
       $(BUILD_DIR)/src/module_a.o \
       $(BUILD_DIR)/src/main.o

# Output
TARGET = $(BUILD_DIR)/ex4_c_qualifiers.elf

# GDB commands file - at PROJECT ROOT so 'make clean' won't wipe it
GDB_CMD = gdb_commands.txt

# Colors for output
GREEN = \033[0;32m
YELLOW = \033[0;33m
NC = \033[0m # No Color

.PHONY: all clean analyze run debug gdb help directories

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
	@echo "$(YELLOW)Analyzing Qualifiers and Storage...$(NC)"
	@echo "$(YELLOW)============================================$(NC)"
	@echo ""
	@echo "$(GREEN)1. Generating section headers...$(NC)"
	@$(OBJDUMP) -h $(TARGET) > $(ANALYSIS_DIR)/sections.txt
	@echo "   -> $(ANALYSIS_DIR)/sections.txt"
	@echo ""
	@echo "$(GREEN)2. Generating symbol table...$(NC)"
	@$(OBJDUMP) -t $(TARGET) > $(ANALYSIS_DIR)/symbols.txt
	@echo "   -> $(ANALYSIS_DIR)/symbols.txt"
	@echo ""
	@echo "$(GREEN)3. Generating disassembly...$(NC)"
	@$(OBJDUMP) -d $(TARGET) > $(ANALYSIS_DIR)/disassembly.txt
	@echo "   -> $(ANALYSIS_DIR)/disassembly.txt"
	@echo ""
	@echo "$(GREEN)4. Generating memory size report...$(NC)"
	@$(SIZE) $(TARGET) > $(ANALYSIS_DIR)/size.txt
	@$(SIZE) $(TARGET)
	@echo "   -> $(ANALYSIS_DIR)/size.txt"
	@echo ""
	@echo "$(YELLOW)============================================$(NC)"
	@echo "$(YELLOW)Analysis Complete!$(NC)"
	@echo "$(YELLOW)============================================$(NC)"
	@echo ""
	@echo "$(GREEN)What to look for:$(NC)"
	@echo "  1. In symbols.txt:"
	@echo "     - const_* variables should be in .rodata (Flash, 0x0000xxxx)"
	@echo "     - ram_*   variables should be in .data   (RAM, 0x2000xxxx)"
	@echo "     - static variables marked with 'l' (local linkage)"
	@echo "     - extern variables marked with 'g' (global linkage)"
	@echo ""
	@echo "  2. For interactive inspection:"
	@echo "     Terminal 1: make debug"
	@echo "     Terminal 2: make gdb"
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

# Connect GDB with the analysis script loaded automatically
gdb: $(TARGET)
	@echo "$(GREEN)Starting GDB with analysis script...$(NC)"
	@gdb-multiarch -x $(GDB_CMD) $(TARGET)

# Connect GDB without script (for free exploration)
gdb-raw: $(TARGET)
	@echo "$(GREEN)Starting GDB (no script)...$(NC)"
	@gdb-multiarch -ex "target remote :1234" \
	               -ex "file $(TARGET)" \
	               $(TARGET)

# Clean build artifacts - does NOT touch gdb_commands.txt
clean:
	@echo "$(GREEN)Cleaning build artifacts...$(NC)"
	@rm -rf $(BUILD_DIR)
	@rm -f $(ANALYSIS_DIR)/sections.txt
	@rm -f $(ANALYSIS_DIR)/symbols.txt
	@rm -f $(ANALYSIS_DIR)/disassembly.txt
	@rm -f $(ANALYSIS_DIR)/size.txt
	@echo "$(GREEN)Clean complete ($(GDB_CMD) preserved at project root)$(NC)"

# Help
help:
	@echo "$(YELLOW)Exercise 4: typedef, static/extern, const/volatile$(NC)"
	@echo ""
	@echo "Available targets:"
	@echo "  make all      - Build and analyze (default)"
	@echo "  make analyze  - Run objdump analysis"
	@echo "  make run      - Run in QEMU"
	@echo "  make debug    - Start QEMU in debug mode (terminal 1)"
	@echo "  make gdb      - Connect GDB with analysis script (terminal 2)"
	@echo "  make gdb-raw  - Connect GDB without script"
	@echo "  make clean    - Remove build + generated analysis files"
	@echo "  make help     - Show this help"
	@echo ""
	@echo "$(GREEN)Typical workflow:$(NC)"
	@echo "  1. make all             (builds the project)"
	@echo "  2. Terminal 1: make debug"
	@echo "  3. Terminal 2: make gdb (runs $(GDB_CMD) automatically)"
	@echo ""
