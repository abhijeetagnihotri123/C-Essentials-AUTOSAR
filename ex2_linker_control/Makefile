# Makefile for Exercise 2: Linker Script Control
# Target: TI Stellaris LM3S6965EVB (ARM Cortex-M3)
#
# This Makefile can build TWO versions:
# 1. make basic     - Uses linker_basic.ld (all vars in one SRAM)
# 2. make protected - Uses linker_protected.ld (separated regions)

# Toolchain
CC = arm-none-eabi-gcc
OBJDUMP = arm-none-eabi-objdump
SIZE = arm-none-eabi-size

# Compiler flags
#
# IMPORTANT: -ffunction-sections and -fdata-sections are REQUIRED here.
# Without them, GCC emits ONE flat .data section (and one .bss, one .text)
# per translation unit, regardless of variable name. The protected linker
# script's pattern-matching rules (*(.data.safety*), *(.data.calibration*),
# etc.) match on PER-SYMBOL section names like .data.safety_state — those
# per-symbol sections only exist when these two flags are enabled. Without
# them, the build still links successfully and produces no error/warning,
# but every "protected" variable silently falls through to the generic
# *(.data) catch-all and lands in NORMAL_RAM instead of PROTECTED_RAM.
CFLAGS = -mcpu=cortex-m3 \
         -mthumb \
         -g3 \
         -O0 \
         -Wall \
         -Wextra \
         -std=c99 \
         -ffunction-sections \
         -fdata-sections

# Directories
SRC_DIR = src
BUILD_DIR = build
ANALYSIS_DIR = analysis
LINKER_DIR = linker_scripts

# Source files
SRCS = startup.c \
       $(SRC_DIR)/memory_demo.c \
       $(SRC_DIR)/main.c

# Colors
GREEN = \033[0;32m
YELLOW = \033[0;33m
CYAN = \033[0;36m
RED = \033[0;31m
NC = \033[0m

.PHONY: all clean basic protected compare help analyze_basic analyze_protected verify_protection

# Default target
all: help

# Help message
help:
	@echo "$(CYAN)================================================$(NC)"
	@echo "$(CYAN)Exercise 2: Linker Script Control$(NC)"
	@echo "$(CYAN)================================================$(NC)"
	@echo ""
	@echo "$(YELLOW)Available targets:$(NC)"
	@echo "  make basic      - Build with basic linker script"
	@echo "  make protected  - Build with protected linker script"
	@echo "  make compare    - Build both and compare (auto-verifies isolation)"
	@echo "  make verify_protection - Re-check PROTECTED_RAM isolation only"
	@echo "  make clean      - Remove all build artifacts"
	@echo ""
	@echo "$(YELLOW)Recommended workflow:$(NC)"
	@echo "  1. make basic      (build first version)"
	@echo "  2. Review analysis/basic/* files"
	@echo "  3. make protected  (build second version)"
	@echo "  4. Review analysis/protected/* files"
	@echo "  5. make compare    (see side-by-side comparison)"
	@echo ""

# Create directories
$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)/basic
	@mkdir -p $(BUILD_DIR)/protected
	@mkdir -p $(BUILD_DIR)/src
	@mkdir -p $(ANALYSIS_DIR)/basic
	@mkdir -p $(ANALYSIS_DIR)/protected

# ============================================
# BUILD WITH BASIC LINKER SCRIPT
# ============================================

basic: $(BUILD_DIR)
	@echo ""
	@echo "$(CYAN)================================================$(NC)"
	@echo "$(CYAN)Building with BASIC linker script$(NC)"
	@echo "$(CYAN)================================================$(NC)"
	@echo ""
	@echo "$(GREEN)Compiling sources...$(NC)"
	@$(CC) $(CFLAGS) -c startup.c -o $(BUILD_DIR)/basic/startup.o
	@$(CC) $(CFLAGS) -c $(SRC_DIR)/memory_demo.c -o $(BUILD_DIR)/basic/memory_demo.o
	@$(CC) $(CFLAGS) -c $(SRC_DIR)/main.c -o $(BUILD_DIR)/basic/main.o
	@echo "$(GREEN)Linking with linker_basic.ld...$(NC)"
	@$(CC) $(CFLAGS) -T $(LINKER_DIR)/linker_basic.ld -nostdlib \
		$(BUILD_DIR)/basic/*.o -o $(BUILD_DIR)/basic/memory_demo.elf \
		-Wl,-Map=$(ANALYSIS_DIR)/basic/memory_map.txt
	@echo ""
	@echo "$(YELLOW)Build Summary:$(NC)"
	@$(SIZE) $(BUILD_DIR)/basic/memory_demo.elf
	@echo ""
	@$(MAKE) --no-print-directory analyze_basic
	@echo ""
	@echo "$(GREEN)✓ Basic version built successfully!$(NC)"
	@echo "$(YELLOW)Next: Review files in analysis/basic/$(NC)"
	@echo ""

# ============================================
# BUILD WITH PROTECTED LINKER SCRIPT
# ============================================

protected: $(BUILD_DIR)
	@echo ""
	@echo "$(CYAN)================================================$(NC)"
	@echo "$(CYAN)Building with PROTECTED linker script$(NC)"
	@echo "$(CYAN)================================================$(NC)"
	@echo ""
	@echo "$(GREEN)Compiling sources...$(NC)"
	@$(CC) $(CFLAGS) -c startup.c -o $(BUILD_DIR)/protected/startup.o
	@$(CC) $(CFLAGS) -c $(SRC_DIR)/memory_demo.c -o $(BUILD_DIR)/protected/memory_demo.o
	@$(CC) $(CFLAGS) -c $(SRC_DIR)/main.c -o $(BUILD_DIR)/protected/main.o
	@echo "$(GREEN)Linking with linker_protected.ld...$(NC)"
	@$(CC) $(CFLAGS) -T $(LINKER_DIR)/linker_protected.ld -nostdlib \
		$(BUILD_DIR)/protected/*.o -o $(BUILD_DIR)/protected/memory_demo.elf \
		-Wl,-Map=$(ANALYSIS_DIR)/protected/memory_map.txt
	@echo ""
	@echo "$(YELLOW)Build Summary:$(NC)"
	@$(SIZE) $(BUILD_DIR)/protected/memory_demo.elf
	@echo ""
	@$(MAKE) --no-print-directory analyze_protected
	@echo ""
	@echo "$(GREEN)✓ Protected version built successfully!$(NC)"
	@echo "$(YELLOW)Next: Review files in analysis/protected/$(NC)"
	@echo ""

# ============================================
# ANALYZE BASIC VERSION
# ============================================

analyze_basic:
	@echo "$(YELLOW)Analyzing BASIC version...$(NC)"
	@$(OBJDUMP) -h $(BUILD_DIR)/basic/memory_demo.elf > $(ANALYSIS_DIR)/basic/sections.txt
	@$(OBJDUMP) -t $(BUILD_DIR)/basic/memory_demo.elf | grep -E "safety_|calibration_|loop_counter|temp_buffer" > $(ANALYSIS_DIR)/basic/variables.txt 2>/dev/null || true
	@$(SIZE) $(BUILD_DIR)/basic/memory_demo.elf > $(ANALYSIS_DIR)/basic/size.txt
	@echo "  ✓ Sections  → analysis/basic/sections.txt"
	@echo "  ✓ Variables → analysis/basic/variables.txt"
	@echo "  ✓ Size      → analysis/basic/size.txt"
	@echo "  ✓ Map       → analysis/basic/memory_map.txt"

# ============================================
# ANALYZE PROTECTED VERSION
# ============================================

analyze_protected:
	@echo "$(YELLOW)Analyzing PROTECTED version...$(NC)"
	@$(OBJDUMP) -h $(BUILD_DIR)/protected/memory_demo.elf > $(ANALYSIS_DIR)/protected/sections.txt
	@$(OBJDUMP) -t $(BUILD_DIR)/protected/memory_demo.elf | grep -E "safety_|calibration_|loop_counter|temp_buffer" > $(ANALYSIS_DIR)/protected/variables.txt 2>/dev/null || true
	@$(SIZE) $(BUILD_DIR)/protected/memory_demo.elf > $(ANALYSIS_DIR)/protected/size.txt
	@echo "  ✓ Sections  → analysis/protected/sections.txt"
	@echo "  ✓ Variables → analysis/protected/variables.txt"
	@echo "  ✓ Size      → analysis/protected/size.txt"
	@echo "  ✓ Map       → analysis/protected/memory_map.txt"

# ============================================
# COMPARE BOTH VERSIONS
# ============================================

compare: basic protected
	@echo ""
	@echo "$(CYAN)================================================$(NC)"
	@echo "$(CYAN)COMPARISON: Basic vs Protected$(NC)"
	@echo "$(CYAN)================================================$(NC)"
	@echo ""
	@echo "$(YELLOW)Key Variable Addresses:$(NC)"
	@echo ""
	@echo "$(CYAN)BASIC VERSION (linker_basic.ld):$(NC)"
	@grep -E "safety_state|loop_counter" $(ANALYSIS_DIR)/basic/variables.txt || echo "  (No variables found)"
	@echo ""
	@echo "$(CYAN)PROTECTED VERSION (linker_protected.ld):$(NC)"
	@grep -E "safety_state|loop_counter" $(ANALYSIS_DIR)/protected/variables.txt || echo "  (No variables found)"
	@echo ""
	@echo "$(YELLOW)Memory Layout Summary:$(NC)"
	@echo ""
	@echo "$(CYAN)BASIC:$(NC) All variables in single SRAM region"
	@echo "  └─ SRAM: 0x20000000 - 0x2000FFFF (64KB)"
	@echo ""
	@echo "$(CYAN)PROTECTED:$(NC) Variables separated by region"
	@echo "  ├─ PROTECTED_RAM: 0x20000000 - 0x20001FFF (8KB)"
	@echo "  ├─ NORMAL_RAM:    0x20002000 - 0x2000DFFF (48KB)"
	@echo "  └─ STACK_RAM:     0x2000E000 - 0x2000FFFF (8KB)"
	@echo ""
	@echo "$(GREEN)Next Steps:$(NC)"
	@echo "1. Compare analysis/basic/variables.txt with analysis/protected/variables.txt"
	@echo "2. Notice how safety_ variables move to lower addresses (PROTECTED_RAM)"
	@echo "3. Notice how normal variables stay in higher addresses (NORMAL_RAM)"
	@echo "4. Open linker_scripts/linker_protected.ld to understand WHY"
	@echo ""
	@$(MAKE) --no-print-directory verify_protection

# ============================================
# VERIFY PROTECTION (automated PASS/FAIL check)
# ============================================
# Confirms safety_/calibration_ variables actually landed inside
# PROTECTED_RAM in the protected build, rather than just trusting that
# "it linked without error" means the isolation worked.

PROTECTED_RAM_START = 0x20000000
PROTECTED_RAM_END   = 0x20001FFF

verify_protection:
	@echo "$(YELLOW)Verifying PROTECTED_RAM isolation...$(NC)"
	@echo ""
	@rm -f /tmp/.verify_fail_flag /tmp/.verify_found_flag
	@fail=0; \
	found=0; \
	grep -E "safety_|calibration_" $(ANALYSIS_DIR)/protected/variables.txt | sort -u -k6 | while read -r line; do \
		type=$$(echo "$$line" | awk '{print $$3}'); \
		if [ "$$type" = "F" ]; then \
			continue; \
		fi; \
		addr=$$(echo "$$line" | awk '{print $$1}'); \
		sect=$$(echo "$$line" | awk '{print $$4}'); \
		name=$$(echo "$$line" | awk '{print $$NF}'); \
		if [ -z "$$addr" ]; then continue; fi; \
		addr_dec=$$(printf "%d" 0x$$addr); \
		start_dec=$$(printf "%d" $(PROTECTED_RAM_START)); \
		end_dec=$$(printf "%d" $(PROTECTED_RAM_END)); \
		if [ "$$addr_dec" -ge "$$start_dec" ] && [ "$$addr_dec" -le "$$end_dec" ]; then \
			echo "$(GREEN)  ✓ $$name @ 0x$$addr [$$sect] -- inside PROTECTED_RAM$(NC)"; \
		else \
			echo "$(RED)  ✗ $$name @ 0x$$addr [$$sect] -- OUTSIDE PROTECTED_RAM$(NC)"; \
			echo "1" > /tmp/.verify_fail_flag; \
		fi; \
		echo "1" > /tmp/.verify_found_flag; \
	done; \
	if [ -f /tmp/.verify_found_flag ]; then found=1; rm -f /tmp/.verify_found_flag; fi; \
	if [ -f /tmp/.verify_fail_flag ]; then fail=1; rm -f /tmp/.verify_fail_flag; fi; \
	echo ""; \
	if [ "$$found" -eq 0 ]; then \
		echo "$(RED)  ✗ No safety_/calibration_ VARIABLES found in protected build$(NC)"; \
		echo "    (Function symbols like safety_init() are expected in .text/Flash"; \
		echo "    and are intentionally excluded from this RAM check.)"; \
		fail=1; \
	fi; \
	if [ "$$fail" -eq 1 ]; then \
		echo "$(RED)VERIFICATION FAILED$(NC) — pattern matching is not isolating variables."; \
		echo "  Likely cause: CFLAGS missing -ffunction-sections -fdata-sections,"; \
		echo "  or the linker script's *(.data.safety*)/*(.data.calibration*) rules"; \
		echo "  don't match your actual variable names."; \
		exit 1; \
	else \
		echo "$(GREEN)VERIFICATION PASSED$(NC) — all protected variables are correctly isolated."; \
		echo "  (Function symbols were skipped — code correctly stays in Flash/.text"; \
		echo "  regardless of the RAM protection region.)"; \
	fi
	@echo ""

# ============================================
# CLEAN
# ============================================

clean:
	@echo "$(GREEN)Cleaning build artifacts...$(NC)"
	@rm -rf $(BUILD_DIR) $(ANALYSIS_DIR)
	@echo "$(GREEN)Clean complete$(NC)"
