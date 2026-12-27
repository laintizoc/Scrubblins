ZIG ?= zig
PYTHON ?= python3
ROM = Zahnputzzeit.gba
export ZIG_LOCAL_CACHE_DIR = $(CURDIR)/build/cache
export ZIG_GLOBAL_CACHE_DIR = $(CURDIR)/build/global
CCGBA = $(ZIG) cc -target arm-freestanding-eabi -mcpu=arm7tdmi -marm -O2 -ffreestanding -fno-builtin -nostdlib -Wall -Wextra -Werror -Wno-unused-command-line-argument

all: $(ROM) Zahnputzzeit-Blinken.gba

Zahnputzzeit-Blinken.gba: build/blink.elf header.py
	$(ZIG) objcopy -O binary $< build/blink.bin
	$(PYTHON) header.py build/blink.bin $@

build/blink.elf: game.c startup.s gba.ld build/art.h
	$(CCGBA) -DBLINK=1 -T gba.ld startup.s game.c -o $@

$(ROM): build/game.elf header.py
	$(ZIG) objcopy -O binary $< build/game.bin
	$(PYTHON) header.py build/game.bin $@

build/game.elf: game.c startup.s gba.ld build/art.h
	$(CCGBA) -T gba.ld startup.s game.c -o $@

build/art.h: art.py
	mkdir -p build
	$(PYTHON) art.py

check: all
	$(CC) -O2 -Wall $(CPPFLAGS) tests/mgba.c $(LDFLAGS) -lmgba -o build/check
	build/check $(ROM)
	build/check Zahnputzzeit-Blinken.gba /dev/null 5 custom

clean:
	rm -rf build $(ROM) Zahnputzzeit-Blinken.gba
.PHONY: all clean check

check-motion: build/art.h
	$(CC) -O2 -Wall -Wno-pointer-to-int-cast -Wno-int-to-pointer-cast tests/motion.c -o build/motion
	build/motion
.PHONY: check-motion
