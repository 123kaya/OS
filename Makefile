OS = testos

# tools
AR = arm-none-eabi-ar
AS = arm-none-eabi-as
CC = arm-none-eabi-gcc
LD = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
OBJDUMP = arm-none-eabi-objdump

CROSS_COMPILE = arm-none-eabi-




C_FLAGS_WARNINGS = -Os -g -Wall -nostdlib -nostartfiles -DTESTOS  -DCONFIG_MMC   -DMMC_TINY -D__KERNEL__ -DCONFIG_ARM_PL180_MMCI
#C_FLAGS_WARNINGS += -DTESTDEBUG
# Turn on all warnings.
COMMON_FLAGS += $(C_FLAGS_WARNINGS)
CFLAGS += $(COMMON_FLAGS)



LDADD = -lm -lgcc -nostartfiles


INCLUDES +=  -I ./include/ 
CFLAGS += $(INCLUDES)

all: $(OS).bin
OBJS = blk_legacy.o \
	callback.o \
	charset.o \
	cli.o \
	cli_hush.o \
	cli_readline.o \
	command.o \
	common.o \
	console.o \
	crc32.o \
	cstart.o \
	ctype.o \
	display_options.o \
	div64.o \
	env.o \
	fat.o \
	flags.o \
	fs.o \
	hashtable.o \
	hexdump.o \
	nvedit.o \
	part.o \
	part_dos.o \
	qsort.o \
	serial.o \
	slre.o \
	startup.o \
	stdio.o \
	strto.o \
	time.o \
	uart_pl011.o \
	uuid.o \
	vsprintf.o \
	runtime_support.o \
	mmc_legacy.o \
	mmc.o \
	mmc_write.o \
	arm_pl180_mmci.o \
	vexpress_common.o

TEST = startup.o \
       cstart.o \
       uart_pl011.o

APP = app/hello.o \
      app/display.o

$(OS).bin: $(OBJS) linkscript.ld 
	$(LD) $(LDADD)  -T linkscript.ld  -Wl,-Map=$(OS).map -o $(OS).elf $(OBJS)
	$(OBJCOPY) -O binary $(OS).elf $(OS).bin
	$(OBJDUMP) -D $(OS).elf > $(OS).asm

test: $(TEST) linkscript.ld
	$(LD) $(LDADD)  -T linkscript.ld  -o test.elf $(TEST)
	$(OBJCOPY) -O binary test.elf test.bin
	$(OBJDUMP) -D test.elf > test.asm

asm: app/start.o
	$(AS) -o app/start.o app/start.s
	arm-none-eabi-ld -nostartfiles -o app.elf app/start.o
	$(OBJCOPY) -O binary app.elf app.bin



app: $(APP)
	$(CC) -c -nostdlib -nostartfiles  -o app/hello.o app/hello.c
	$(AS) -o app/display.o app/display.s
	arm-none-eabi-ld -nostartfiles -M=app.map -o app.elf $(APP)
	$(OBJCOPY) -O binary app.elf app.bin
	$(OBJDUMP) -D app.elf > app.asm

clean:
	rm -f $(OBJS)
	rm -f $(TEST)
	rm -f $(APP)
	rm -f test.elf test.bin test.asm
	rm -f $(OS).elf $(OS).bin $(OS).asm $(OS).map
