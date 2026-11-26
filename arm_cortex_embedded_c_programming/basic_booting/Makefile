CC=arm-none-eabi-gcc
MACH=cortex-m4
CFLAGS=-mcpu=$(MACH) -mthumb -g -O0 -Wall 

# $^ represents all the dependencies of the target
# $@ represents the target name

all: main.o startup.o

main.o: main.c
	$(CC) $(CFLAGS) -c $^ -o $@

display_mem.txt: main.o
	arm-none-eabi-objdump -h $^ > $@

display_mem_program.txt: main.o
	arm-none-eabi-objdump -D $^ > $@

startup.o: startup.c
	$(CC) $(CFLAGS) -c $^ -o $@

clean:
	rm -rf *.o