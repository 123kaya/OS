AR = arm-none-eabi-ar
AS = arm-none-eabi-as
CC = arm-none-eabi-gcc
LD = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
OBJDUMP = arm-none-eabi-objdump

CROSS_COMPILE = arm-none-eabi-





APP = hello.o 


#asm: app/start.o
#	$(AS) -o app/start.o app/start.s
#	arm-none-eabi-ld -nostartfiles -o app.elf app/start.o
#	$(OBJCOPY) -O binary app.elf app.bin



all: $(APP)
	$(CC) -Os  -c -nostdlib -nostartfiles  -o hello.o hello.c
	$(LD) -T linkscript.ld -lgcc -nostartfiles -Wl,-Map=app1.map -o app1.elf $(APP) ../lib/test.lib
	$(OBJCOPY) -O binary app1.elf app1.bin
	$(OBJDUMP) -D app1.elf > app1.asm

clean:
	rm -f *.o
	rm -f *.elf *.bin *.asm *.map
