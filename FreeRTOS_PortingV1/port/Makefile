CC=arm-none-eabi-gcc
MACH=cortex-m4
CFLAGS=-mcpu=$(MACH) -mthumb -g -O0 -Wall
LDFLAGS=-nostdlib -T sample_linker.ld -Wl,-Map=executable.map
BOARD=netduinoplus2

# $^ represents all the dependencies of the target
# $@ represents the target name

FREERTOS_DIR = ../FreeRTOS-Kernel

INC = -I$(FREERTOS_DIR)/include/ \
      -I$(FREERTOS_DIR)/portable/GCC/ARM_CM3/ \
	  -I./

all: executable.elf

OBJ = main.o \
     startup.o \
	 portFunctions.o \
	 $(FREERTOS_DIR)/tasks.o \
	 $(FREERTOS_DIR)/portable/MemMang/heap_4.o \
	 $(FREERTOS_DIR)/portable/GCC/ARM_CM3/port.o \
 	 $(FREERTOS_DIR)/list.o \

%.o: %.c
	$(CC) $(INC) $(CFLAGS) -c $^ -o $@


display_mem.txt: main.o
	arm-none-eabi-objdump -h $^ > $@

display_mem_program.txt: main.o
	arm-none-eabi-objdump -D $^ > $@

executable.elf: $(OBJ)
	$(CC) $(LDFLAGS) $^ -o $@

dump_executable.txt: executable.elf
	arm-none-eabi-objdump -h $^ > $@

startQEMU: executable.elf
	qemu-system-arm -machine lm3s6965evb -nographic -s -S -kernel $^

connectGDB: executable.elf
	gdb-multiarch executable.elf -ex "target remote localhost:1234" -ex "break reset_handler" -ex "continue" -q

clean:
	rm -rf *.o *.elf *.txt *.map