# Makefile for Exercise 11: GPIO Register Access and Endianness
# Target: TI Stellaris LM3S6965EVB (ARM Cortex-M3)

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
       $(SRC_DIR)/gpio_endian_demo.c \
       $(SRC_DIR)/main.c

OBJS = $(BUILD_DIR)/startup.o \
       $(BUILD_DIR)/src/gpio_endian_demo.o \
       $(BUILD_DIR)/src/main.o

TARGET  = $(BUILD_DIR)/ex11_gpio_endian.elf
GDB_CMD = gdb_commands.txt

GREEN  = \033[0;32m
YELLOW = \033[0;33m
CYAN   = \033[0;36m
NC     = \033[0m

.PHONY: all clean analyze preprocess reg-report run debug gdb gdb-raw help directories

all: directories $(TARGET) analyze preprocess reg-report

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

# Shows GPIO register addresses and STR/LDR instructions in disassembly
reg-report: $(TARGET)
	@echo ""
	@echo "$(CYAN)============================================$(NC)"
	@echo "$(CYAN)GPIO Register Access in Binary$(NC)"
	@echo "$(CYAN)============================================$(NC)"
	@echo ""
	@echo "$(GREEN)Memory-mapped register addresses used:$(NC)"
	@echo "  SYSCTL_RCGC2    = 0x400FE108"
	@echo "  GPIO_PORTA_DIR  = 0x40004400"
	@echo "  GPIO_PORTA_DEN  = 0x4000451C"
	@echo "  GPIO_PORTA_DATA = 0x400043FC"
	@echo "  GPIO_PORTB_DIR  = 0x40005400"
	@echo "  GPIO_PORTB_DATA = 0x400053FC"
	@echo ""
	@echo "$(GREEN)STR/LDR instructions accessing 0x4000xxxx in disassembly:$(NC)"
	@$(OBJDUMP) -d $(TARGET) | grep -B2 "0x4000\|0x400f" | head -40 \
	    > $(ANALYSIS_DIR)/gpio_accesses.txt
	@cat $(ANALYSIS_DIR)/gpio_accesses.txt
	@echo ""
	@echo "  -> $(ANALYSIS_DIR)/gpio_accesses.txt"
	@echo ""
	@echo "$(GREEN)REV/REV16 (byte-swap) instructions:$(NC)"
	@$(OBJDUMP) -d $(TARGET) | grep -E "rev|bswap" \
	    > $(ANALYSIS_DIR)/byteswap_instructions.txt 2>/dev/null || \
	    echo "  (byte swaps inlined as shift/or operations at -O0)"
	@echo ""

preprocess: directories
	@echo ""
	@echo "$(CYAN)============================================$(NC)"
	@echo "$(CYAN)Preprocessing gpio_endian_demo.c...$(NC)"
	@echo "$(CYAN)============================================$(NC)"
	@$(CC) -E -P $(CFLAGS) $(SRC_DIR)/gpio_endian_demo.c \
	    -o $(ANALYSIS_DIR)/gpio_endian_demo_preprocessed.c
	@echo "  -> $(ANALYSIS_DIR)/gpio_endian_demo_preprocessed.c"
	@echo ""
	@echo "$(CYAN)Useful grep commands:$(NC)"
	@echo "  grep 'GPIO_PORTA_DATA_R' $(ANALYSIS_DIR)/gpio_endian_demo_preprocessed.c"
	@echo "  grep 'volatile'          $(ANALYSIS_DIR)/gpio_endian_demo_preprocessed.c"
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
	@rm -f $(ANALYSIS_DIR)/gpio_accesses.txt
	@rm -f $(ANALYSIS_DIR)/byteswap_instructions.txt
	@rm -f $(ANALYSIS_DIR)/gpio_endian_demo_preprocessed.c
	@echo "$(GREEN)Clean complete ($(GDB_CMD) preserved)$(NC)"

help:
	@echo "$(YELLOW)Exercise 11: GPIO Registers and Endianness$(NC)"
	@echo ""
	@echo "Targets:"
	@echo "  make all         - Build + analyze + register report"
	@echo "  make reg-report  - Show GPIO register addresses in disassembly"
	@echo "  make preprocess  - Show expanded register macros"
	@echo "  make debug       - Start QEMU debug mode (terminal 1)"
	@echo "  make gdb         - Connect GDB with script (terminal 2)"
	@echo "  make gdb-raw     - Connect GDB without script"
	@echo "  make run         - Run in QEMU (no debug)"
	@echo "  make clean       - Remove build + generated files"
	@echo ""
	@echo "$(CYAN)KEY GDB COMMANDS for this exercise:$(NC)"
	@echo "  x/4xb &demo_le_probe32        <- see little-endian bytes"
	@echo "  x/4xb demo_be_packed          <- see big-endian bytes"
	@echo "  x/8xb demo_can_frame_intel    <- Intel byte order in frame"
	@echo "  x/8xb demo_can_frame_motorola <- Motorola byte order in frame"
	@echo "  x/4xw 0x40004000              <- dump GPIO Port A registers"
	@echo ""
