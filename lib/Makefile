AR = arm-none-eabi-ar
AS = arm-none-eabi-as
CC = arm-none-eabi-gcc
LD = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
OBJDUMP = arm-none-eabi-objdump

CROSS_COMPILE = arm-none-eabi-





APP = uart_pl011.o \
      lib.o \
      start.o \
      call_sys.o


#asm: app/start.o
#	$(AS) -o app/start.o app/start.s
#	arm-none-eabi-ld -nostartfiles -o app.elf app/start.o
#	$(OBJCOPY) -O binary app.elf app.bin



all: $(APP)
	$(CC) -Os  -c -nostdlib -nostartfiles  -o uart_pl011.o uart_pl011.c
	$(CC) -Os  -c -nostdlib -nostartfiles  -o lib.o lib.c
	$(AS) -o start.o start.s
	$(AS) -o call_sys.o call_sys.s
	$(AR) -cr  test.lib  $(APP)

clean:
	rm -f *.o
	rm -f *.lib
