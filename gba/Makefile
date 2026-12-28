ZIG ?= zig
PYTHON ?= python3
ROM = Scrubblins.gba
export ZIG_LOCAL_CACHE_DIR = $(CURDIR)/build/cache
export ZIG_GLOBAL_CACHE_DIR = $(CURDIR)/build/global
CCGBA = $(ZIG) cc -target arm-freestanding-eabi -mcpu=arm7tdmi -marm -O2 -ffreestanding -fno-builtin -nostdlib -Wall -Wextra -Werror -Wno-unused-command-line-argument

all: $(ROM)

$(ROM): build/game.elf tools/header.py
	$(ZIG) objcopy -O binary $< build/game.bin
	$(PYTHON) tools/header.py build/game.bin $@

build/game.elf: src/game.c src/startup.s src/gba.ld build/art.h
	$(CCGBA) -T src/gba.ld src/startup.s src/game.c -o $@

build/art.h: ../assets/art.py ../assets/pack.py ../localization/de.json ../localization/en.json
	mkdir -p build
	$(PYTHON) ../assets/pack.py $@

build/check: tests/mgba.c build/art.h
	$(CC) -O2 -Wall $(CPPFLAGS) tests/mgba.c $(LDFLAGS) -lmgba -o build/check

check: all build/check
	build/check $(ROM) /dev/null 0 language
	build/check $(ROM) /dev/null 0 model
	build/check $(ROM) /dev/null 1 model
	build/check $(ROM) /dev/null 2 model
	build/check $(ROM)
	build/check $(ROM) /dev/null 5 custom
	build/check $(ROM) /dev/null 0 ordered
	build/check $(ROM) /dev/null 0 random

clean:
	rm -rf build $(ROM)
.PHONY: all clean check

check-motion: build/art.h
	$(CC) -O2 -Wall -Wno-pointer-to-int-cast -Wno-int-to-pointer-cast tests/motion.c -o build/motion
	build/motion
.PHONY: check-motion

preview: all build/check
	build/check $(ROM) build/de.rgba 0 preview
	build/check $(ROM) build/en.rgba 1 preview
	$(PYTHON) tools/preview.py
.PHONY: preview
