CC=arm-none-eabi-gcc
MACH=cortex-m4
CFLAGS=-mcpu=$(MACH) -mthumb -g -O0 -Wall 
LDFLAGS=-nostdlib -T sample_linker.ld -Wl,-Map=executable.map

# $^ represents all the dependencies of the target
# $@ represents the target name

all: executable.elf

main.o: main.c
	$(CC) $(CFLAGS) -c $^ -o $@

display_mem.txt: main.o
	arm-none-eabi-objdump -h $^ > $@

display_mem_program.txt: main.o
	arm-none-eabi-objdump -D $^ > $@

startup.o: startup.c
	$(CC) $(CFLAGS) -c $^ -o $@

executable.elf: main.o startup.o
	$(CC) $(LDFLAGS) $^ -o $@

dump_executable.txt: executable.elf
	arm-none-eabi-objdump -h $^ > $@

clean:
	rm -rf *.o *.elf *.txt *.map