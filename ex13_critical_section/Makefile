# Makefile for Exercise 10: Critical Sections in AUTOSAR (ARM Cortex-M3)
# Target: TI Stellaris LM3S6965EVB (QEMU)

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
       $(SRC_DIR)/critical_section_demo.c \
       $(SRC_DIR)/main.c

OBJS = $(BUILD_DIR)/startup.o \
       $(BUILD_DIR)/src/critical_section_demo.o \
       $(BUILD_DIR)/src/main.o

TARGET  = $(BUILD_DIR)/ex10_critical_section.elf
GDB_CMD = gdb_commands.txt

GREEN  = \033[0;32m
YELLOW = \033[0;33m
CYAN   = \033[0;36m
NC     = \033[0m

.PHONY: all clean analyze preprocess primask-report run debug gdb gdb-raw help directories

all: directories $(TARGET) analyze preprocess primask-report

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

# Shows the PRIMASK manipulation in disassembly
primask-report: $(TARGET)
	@echo ""
	@echo "$(CYAN)============================================$(NC)"
	@echo "$(CYAN)PRIMASK Instructions in Binary$(NC)"
	@echo "$(CYAN)============================================$(NC)"
	@echo ""
	@echo "$(GREEN)MRS/MSR (PRIMASK read/write) instructions:$(NC)"
	@$(OBJDUMP) -d $(TARGET) | grep -E "mrs|msr|cpsid|cpsie" | head -30 \
	    > $(ANALYSIS_DIR)/primask_instructions.txt
	@cat $(ANALYSIS_DIR)/primask_instructions.txt
	@echo ""
	@echo "$(GREEN)SchM functions in symbol table:$(NC)"
	@$(OBJDUMP) -t $(TARGET) | grep -E "SchM|Critical|Primask" | sort
	@echo ""
	@echo "  -> $(ANALYSIS_DIR)/primask_instructions.txt"
	@echo ""

preprocess: directories
	@echo ""
	@echo "$(CYAN)============================================$(NC)"
	@echo "$(CYAN)Preprocessing critical_section_demo.c...$(NC)"
	@echo "$(CYAN)============================================$(NC)"
	@$(CC) -E -P $(CFLAGS) $(SRC_DIR)/critical_section_demo.c \
	    -o $(ANALYSIS_DIR)/critical_section_demo_preprocessed.c
	@echo "  -> $(ANALYSIS_DIR)/critical_section_demo_preprocessed.c"
	@echo ""
	@echo "$(CYAN)SchM macros expanded - grep to inspect:$(NC)"
	@echo "  grep -A3 'SchM_Enter_Can'  $(ANALYSIS_DIR)/critical_section_demo_preprocessed.c"
	@echo "  grep -A3 'SchM_Exit_Demo'  $(ANALYSIS_DIR)/critical_section_demo_preprocessed.c"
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

# Clean: only named files - never touches gdb_commands.txt
clean:
	@echo "$(GREEN)Cleaning build artifacts...$(NC)"
	@rm -rf $(BUILD_DIR)
	@rm -f $(ANALYSIS_DIR)/sections.txt
	@rm -f $(ANALYSIS_DIR)/symbols.txt
	@rm -f $(ANALYSIS_DIR)/disassembly.txt
	@rm -f $(ANALYSIS_DIR)/size.txt
	@rm -f $(ANALYSIS_DIR)/primask_instructions.txt
	@rm -f $(ANALYSIS_DIR)/critical_section_demo_preprocessed.c
	@echo "$(GREEN)Clean complete ($(GDB_CMD) preserved)$(NC)"

help:
	@echo "$(YELLOW)Exercise 10: Critical Sections in AUTOSAR$(NC)"
	@echo ""
	@echo "Targets:"
	@echo "  make all            - Build + analyze + primask-report"
	@echo "  make primask-report - Show MRS/MSR/CPSID/CPSIE in disassembly"
	@echo "  make preprocess     - Show expanded SchM macros"
	@echo "  make debug          - Start QEMU debug mode (terminal 1)"
	@echo "  make gdb            - Connect GDB with script (terminal 2)"
	@echo "  make gdb-raw        - Connect GDB without script"
	@echo "  make run            - Run in QEMU (no debug)"
	@echo "  make clean          - Remove build + generated files"
	@echo ""
	@echo "$(CYAN)KEY FILES after build:$(NC)"
	@echo "  analysis/primask_instructions.txt - ARM critical section opcodes"
	@echo "  analysis/critical_section_demo_preprocessed.c - SchM macros expanded"
	@echo ""
