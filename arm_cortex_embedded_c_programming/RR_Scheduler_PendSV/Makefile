CC=arm-none-eabi-gcc
MACH=cortex-m4
CFLAGS=-mcpu=$(MACH) -mthumb -g -O0 -Wall -Iinclude
LDFLAGS=-nostdlib -T sample_linker.ld -Wl,-Map=executable.map



# $^ represents all the dependencies of the target
# $@ represents the target name

all: executable.elf

main.o: src/main.c include/main.h include/common_includes.h
	$(CC) $(CFLAGS) -c $< -o $@

display_mem.txt: main.o
	arm-none-eabi-objdump -h $^ > $@

display_mem_program.txt: main.o
	arm-none-eabi-objdump -D $^ > $@

startup.o: startup.c
	$(CC) $(CFLAGS) -c $^ -o $@

led.o: src/led.c include/led.h include/common_includes.h
	$(CC) $(CFLAGS) -c $< -o $@

executable.elf: main.o startup.o led.o 
	$(CC) $(LDFLAGS) $^ -o $@

dump_executable.txt: executable.elf
	arm-none-eabi-objdump -h $^ > $@

startQEMU: executable.elf
	qemu-system-arm -machine netduinoplus2 -nographic -s -S -kernel $^

connectGDB: executable.elf
	gdb-multiarch executable.elf -ex "target remote localhost:1234" -ex "break reset_handler" -ex "continue" -q

clean:
	rm -rf *.o *.elf *.txt *.map