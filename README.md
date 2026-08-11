arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -ffreestanding -nostdlib -T linker.ld startup.c main.c -o firmware.elf
qemu-system-arm -M stm32vldiscovery -kernel firmware.elf -nographic
