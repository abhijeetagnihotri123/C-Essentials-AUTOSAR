# Makefile for Exercise 8: Linkage, Circular Dependencies, Pointer Arithmetic
# Target: TI Stellaris LM3S6965EVB (ARM Cortex-M3)

# Toolchain
CC      = arm-none-eabi-gcc
OBJDUMP = arm-none-eabi-objdump
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

CFLAGS = -mcpu=cortex-m3 \
         -mthumb \
         -g3 \
         -O0 \
         -Wall \
         -Wextra \
         -std=c99 \
         -I.

LDFLAGS = -T linker.ld \
          -nostdlib \
          -Wl,-Map=build/output.map

SRC_DIR      = src
BUILD_DIR    = build
ANALYSIS_DIR = analysis

SRCS = startup.c \
       $(SRC_DIR)/Sensor_Module.c \
       $(SRC_DIR)/Actuator_Module.c \
       $(SRC_DIR)/linkage_and_ptr_demo.c \
       $(SRC_DIR)/main.c

OBJS = $(BUILD_DIR)/startup.o \
       $(BUILD_DIR)/src/Sensor_Module.o \
       $(BUILD_DIR)/src/Actuator_Module.o \
       $(BUILD_DIR)/src/linkage_and_ptr_demo.o \
       $(BUILD_DIR)/src/main.o

TARGET  = $(BUILD_DIR)/ex8_linkage_pointers.elf
GDB_CMD = gdb_commands.txt

GREEN  = \033[0;32m
YELLOW = \033[0;33m
CYAN   = \033[0;36m
NC     = \033[0m

.PHONY: all clean analyze preprocess linkage-report run debug gdb gdb-raw help directories

all: directories $(TARGET) analyze preprocess linkage-report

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

# KEY ANALYSIS: shows 'g' (global/extern) vs 'l' (local/static) linkage
linkage-report: $(TARGET)
	@echo ""
	@echo "$(CYAN)============================================$(NC)"
	@echo "$(CYAN)Linkage Report (g=external, l=internal)$(NC)"
	@echo "$(CYAN)============================================$(NC)"
	@echo ""
	@echo "$(GREEN)External linkage symbols (visible to all modules):$(NC)"
	@$(OBJDUMP) -t $(TARGET) | grep -E "\bg\b.*O.*\.bss|g.*O.*\.data" | \
	    grep -E "Sensor_|Actuator_" | sort
	@echo ""
	@echo "$(GREEN)Internal linkage symbols (static - local to one file):$(NC)"
	@$(OBJDUMP) -t $(TARGET) | grep -E "\bl\b.*O.*\.bss|l.*O.*\.data" | \
	    grep -E "Sensor_|Actuator_" | sort
	@echo ""
	@echo "$(GREEN)Function linkage (g=public, l=static/private):$(NC)"
	@$(OBJDUMP) -t $(TARGET) | grep -E "\.text.*Sensor_|\.text.*Actuator_" | sort
	@echo ""
	@echo "$(CYAN)Full linkage report saved to:$(NC)"
	@$(OBJDUMP) -t $(TARGET) | grep -E "Sensor_|Actuator_" | sort \
	    > $(ANALYSIS_DIR)/linkage_report.txt
	@echo "  -> $(ANALYSIS_DIR)/linkage_report.txt"
	@echo ""

preprocess: directories
	@echo ""
	@echo "$(CYAN)============================================$(NC)"
	@echo "$(CYAN)Preprocessing demo source...$(NC)"
	@echo "$(CYAN)============================================$(NC)"
	@$(CC) -E -P $(CFLAGS) $(SRC_DIR)/linkage_and_ptr_demo.c \
	    -o $(ANALYSIS_DIR)/demo_preprocessed.c
	@echo "  -> $(ANALYSIS_DIR)/demo_preprocessed.c"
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

clean:
	@echo "$(GREEN)Cleaning build artifacts...$(NC)"
	@rm -rf $(BUILD_DIR)
	@rm -f $(ANALYSIS_DIR)/sections.txt
	@rm -f $(ANALYSIS_DIR)/symbols.txt
	@rm -f $(ANALYSIS_DIR)/disassembly.txt
	@rm -f $(ANALYSIS_DIR)/size.txt
	@rm -f $(ANALYSIS_DIR)/linkage_report.txt
	@rm -f $(ANALYSIS_DIR)/demo_preprocessed.c
	@echo "$(GREEN)Clean complete ($(GDB_CMD) preserved)$(NC)"

help:
	@echo "$(YELLOW)Exercise 8: Linkage, Circular Deps, Pointer Arithmetic$(NC)"
	@echo ""
	@echo "Targets:"
	@echo "  make all            - Build + analyze + linkage report"
	@echo "  make linkage-report - Show g vs l symbols from objdump"
	@echo "  make preprocess     - Show preprocessed source"
	@echo "  make debug          - Start QEMU debug mode (terminal 1)"
	@echo "  make gdb            - Connect GDB with script (terminal 2)"
	@echo "  make clean          - Remove build + generated files"
	@echo ""
	@echo "$(CYAN)KEY FILE: $(ANALYSIS_DIR)/linkage_report.txt$(NC)"
	@echo "  'g' prefix = external linkage (public, extern-accessible)"
	@echo "  'l' prefix = internal linkage (static, private to one file)"
	@echo ""
