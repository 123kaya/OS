#!/usr/bin/env bash
modprobe nbd
#arm-none-eabi-as -o startup.o startup.s
#arm-none-eabi-gcc -c -nostdlib -nostartfiles -o cstart.o cstart.c
#arm-none-eabi-gcc -c -nostdlib -nostartfiles -o uart_pl011.o uart_pl011.c
#arm-none-eabi-gcc -lm -lg -T linkscript.ld -o cenv.elf startup.o cstart.o uart_pl011.o
#arm-none-eabi-objcopy -O binary cenv.elf cenv.bin

make -C ./common_uboot/ vexpress_ca9x4_config ARCH=arm CROSS_COMPILE=arm-none-eabi-
make -C ./common_uboot/ all ARCH=arm CROSS_COMPILE=arm-none-eabi-

#./common_uboot/tools/mkimage -A arm -C none -T kernel -a 0x60000000 -e 0x60000000 -d cenv.elf bare-arm.uimg
#./common_uboot/tools/mkimage -A arm -C none -T kernel -a 0x60000000 -e 0x60000000 -d test.bin bare-arm.uimg
#./create-sd.sh sdcard.img bare-arm.uimg
