# Makefile for Exercise 6: Structs, Unions, Bitfields, Alignment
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
SRC_DIR   = src
BUILD_DIR = build
ANALYSIS_DIR = analysis

# Source files
SRCS = startup.c \
       $(SRC_DIR)/struct_demo.c \
       $(SRC_DIR)/main.c

# Object files
OBJS = $(BUILD_DIR)/startup.o \
       $(BUILD_DIR)/src/struct_demo.o \
       $(BUILD_DIR)/src/main.o

# Output
TARGET  = $(BUILD_DIR)/ex6_structs_unions.elf
GDB_CMD = gdb_commands.txt

# Colors
GREEN  = \033[0;32m
YELLOW = \033[0;33m
CYAN   = \033[0;36m
NC     = \033[0m

.PHONY: all clean analyze preprocess run debug gdb gdb-raw help directories

all: directories $(TARGET) analyze preprocess

directories:
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(BUILD_DIR)/src
	@mkdir -p $(ANALYSIS_DIR)

$(BUILD_DIR)/startup.o: startup.c | directories
	@echo "$(GREEN)Compiling startup.c...$(NC)"
	@$(CC) $(CFLAGS) -c startup.c -o $(BUILD_DIR)/startup.o

$(BUILD_DIR)/src/%.o: $(SRC_DIR)/%.c | directories
	@echo "$(GREEN)Compiling $(SRC_DIR)/$*.c...$(NC)"
	@$(CC) $(CFLAGS) -c $(SRC_DIR)/$*.c -o $(BUILD_DIR)/src/$*.o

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

# Preprocess: shows struct layouts after macro expansion
preprocess: directories
	@echo ""
	@echo "$(CYAN)============================================$(NC)"
	@echo "$(CYAN)Preprocessing struct_demo.c...$(NC)"
	@echo "$(CYAN)============================================$(NC)"
	@$(CC) -E -P $(CFLAGS) $(SRC_DIR)/struct_demo.c \
	    -o $(ANALYSIS_DIR)/struct_demo_preprocessed.c
	@echo "  -> $(ANALYSIS_DIR)/struct_demo_preprocessed.c"
	@$(CC) -E -dM $(CFLAGS) $(SRC_DIR)/struct_demo.c \
	    -o $(ANALYSIS_DIR)/macro_definitions.txt
	@echo "  -> $(ANALYSIS_DIR)/macro_definitions.txt"
	@echo ""
	@echo "$(CYAN)Useful grep commands:$(NC)"
	@echo "  grep -A5 'padded_bad'  $(ANALYSIS_DIR)/struct_demo_preprocessed.c"
	@echo "  grep -A5 'packed_good' $(ANALYSIS_DIR)/struct_demo_preprocessed.c"
	@echo ""

run: $(TARGET)
	@echo "$(GREEN)Starting QEMU...$(NC)"
	@echo "Press Ctrl+A then X to exit"
	@qemu-system-arm -machine lm3s6965evb -nographic -kernel $(TARGET)

debug: $(TARGET)
	@echo "$(GREEN)Starting QEMU (debug, gdb server on :1234)...$(NC)"
	@qemu-system-arm -machine lm3s6965evb -nographic -s -S -kernel $(TARGET)

gdb: $(TARGET)
	@echo "$(GREEN)Starting GDB with $(GDB_CMD)...$(NC)"
	@gdb-multiarch -x $(GDB_CMD) $(TARGET)

gdb-raw: $(TARGET)
	@echo "$(GREEN)Starting GDB (no script)...$(NC)"
	@gdb-multiarch -ex "target remote :1234" \
	               -ex "file $(TARGET)" \
	               $(TARGET)

# Clean: removes only named generated files. Never touches gdb_commands.txt
clean:
	@echo "$(GREEN)Cleaning build artifacts...$(NC)"
	@rm -rf $(BUILD_DIR)
	@rm -f $(ANALYSIS_DIR)/sections.txt
	@rm -f $(ANALYSIS_DIR)/symbols.txt
	@rm -f $(ANALYSIS_DIR)/disassembly.txt
	@rm -f $(ANALYSIS_DIR)/size.txt
	@rm -f $(ANALYSIS_DIR)/struct_demo_preprocessed.c
	@rm -f $(ANALYSIS_DIR)/macro_definitions.txt
	@echo "$(GREEN)Clean complete ($(GDB_CMD) preserved)$(NC)"

help:
	@echo "$(YELLOW)Exercise 6: Structs, Unions, Bitfields, Alignment$(NC)"
	@echo ""
	@echo "Targets:"
	@echo "  make all        - Build + analyze + preprocess (default)"
	@echo "  make preprocess - Show struct layout after preprocessing"
	@echo "  make analyze    - Run objdump analysis"
	@echo "  make debug      - Start QEMU debug mode (terminal 1)"
	@echo "  make gdb        - Connect GDB with analysis script (terminal 2)"
	@echo "  make gdb-raw    - Connect GDB without script"
	@echo "  make run        - Run in QEMU (no debug)"
	@echo "  make clean      - Remove build + generated files"
	@echo ""
