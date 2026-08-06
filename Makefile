CFLAGS ?= \
	-Wpedantic -Wall -Wextra -Werror -Wundef -Wshadow \
	-Wdouble-promotion -Wformat-truncation -Wconversion -fno-common \
	-g3 -O0 -ffunction-sections -fdata-sections -I. \
	-std=c23 -mcpu=cortex-m3 -mthumb $(EXTRA_CFLAGS)
LDFLAGS ?= \
	-Tf103.ld -nostartfiles -nostdlib -specs=nano.specs \
	-lc -lgcc -Wl,--gc-sections,-Map=$@.map
SOURCES = main.c

all: flash

firmware.elf: $(SOURCES)
	arm-none-eabi-gcc $(SOURCES) $(CFLAGS) $(LDFLAGS) -o $@

firmware.bin: firmware.elf
	arm-none-eabi-objcopy -O binary $< $@

flash: firmware.bin
	st-flash --reset write $< 0x08000000

clean:
	del firmware.bin firmware.elf firmware.elf.map

.PHONY: all clean flash
