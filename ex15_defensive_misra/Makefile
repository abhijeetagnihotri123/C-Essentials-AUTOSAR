# Makefile for Exercise 12: Defensive Coding and MISRA C in AUTOSAR
# Target: TI Stellaris LM3S6965EVB (ARM Cortex-M3)

CC      = arm-none-eabi-gcc
OBJDUMP = arm-none-eabi-objdump
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

# NOTE: We intentionally use -Wswitch so the compiler flags the
# deliberate MISRA Rule 16.4 violation in Fsm_ProcessEvent_Bad().
# In a real MISRA project a static analysis tool (LDRA, Polyspace,
# PC-lint) is used in addition to compiler warnings.
CFLAGS = -mcpu=cortex-m3 \
         -mthumb \
         -g3 \
         -O0 \
         -Wall \
         -Wextra \
         -Wswitch \
         -std=c99 \
         -I.

LDFLAGS = -T linker.ld \
          -nostdlib \
          -Wl,-Map=build/output.map

SRC_DIR      = src
BUILD_DIR    = build
ANALYSIS_DIR = analysis

SRCS = startup.c \
       $(SRC_DIR)/defensive_demo.c \
       $(SRC_DIR)/main.c

OBJS = $(BUILD_DIR)/startup.o \
       $(BUILD_DIR)/src/defensive_demo.o \
       $(BUILD_DIR)/src/main.o

TARGET  = $(BUILD_DIR)/ex12_defensive_misra.elf
GDB_CMD = gdb_commands.txt

GREEN  = \033[0;32m
YELLOW = \033[0;33m
CYAN   = \033[0;36m
RED    = \033[0;31m
NC     = \033[0m

.PHONY: all clean analyze preprocess misra-warnings run debug gdb gdb-raw help directories

all: directories $(TARGET) analyze preprocess misra-warnings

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

# Demonstrates MISRA-relevant compiler warnings
misra-warnings:
	@echo ""
	@echo "$(CYAN)============================================$(NC)"
	@echo "$(CYAN)MISRA-relevant compiler warnings$(NC)"
	@echo "$(CYAN)============================================$(NC)"
	@echo ""
	@echo "$(RED)Expected warnings (intentional MISRA violations for demo):$(NC)"
	@$(CC) $(CFLAGS) -c $(SRC_DIR)/defensive_demo.c \
	    -o /dev/null 2>&1 | grep -E "warning:|error:" || true
	@echo ""
	@echo "$(GREEN)These warnings correspond to:$(NC)"
	@echo "  -Wswitch: MISRA Rule 16.4 - switch without default clause"
	@echo "            (Fsm_ProcessEvent_Bad intentionally omits default)"
	@echo ""
	@echo "$(CYAN)Compiler warnings that map to MISRA rules:$(NC)"
	@echo "  -Wconversion  -> Rule 10.3 (narrowing conversion)"
	@echo "  -Wsign-compare -> Rule 10.4 (signed/unsigned comparison)"
	@echo "  -Wswitch       -> Rule 16.4 (missing default clause)"
	@echo "  -Wreturn-type  -> Rule 15.5 (missing return on path)"
	@echo "  -Wnull-dereference -> Rule 18.1 (NULL pointer dereference)"
	@echo ""
	@echo "$(YELLOW)In production: use LDRA, Polyspace, or PC-lint for full MISRA checking$(NC)"
	@echo ""

preprocess: directories
	@echo ""
	@echo "$(CYAN)============================================$(NC)"
	@echo "$(CYAN)Preprocessing defensive_demo.c...$(NC)"
	@echo "$(CYAN)============================================$(NC)"
	@$(CC) -E -P $(CFLAGS) $(SRC_DIR)/defensive_demo.c \
	    -o $(ANALYSIS_DIR)/defensive_demo_preprocessed.c
	@echo "  -> $(ANALYSIS_DIR)/defensive_demo_preprocessed.c"
	@echo ""
	@echo "$(CYAN)See Det_ReportError expansion:$(NC)"
	@echo "  grep -A6 'Det_ReportError' $(ANALYSIS_DIR)/defensive_demo_preprocessed.c | head -20"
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
	@rm -f $(ANALYSIS_DIR)/defensive_demo_preprocessed.c
	@echo "$(GREEN)Clean complete ($(GDB_CMD) preserved)$(NC)"

help:
	@echo "$(YELLOW)Exercise 12: Defensive Coding and MISRA C$(NC)"
	@echo ""
	@echo "Targets:"
	@echo "  make all            - Build + analyze + MISRA warnings"
	@echo "  make misra-warnings - Show compiler warnings tied to MISRA rules"
	@echo "  make preprocess     - Show expanded Det_ReportError macro"
	@echo "  make debug          - Start QEMU debug mode (terminal 1)"
	@echo "  make gdb            - Connect GDB with script (terminal 2)"
	@echo "  make gdb-raw        - Connect GDB without script"
	@echo "  make run            - Run in QEMU (no debug)"
	@echo "  make clean          - Remove build + generated files"
	@echo ""
