.NOTPARALLEL:
.PHONY: all clean check check-motion assets preview
all clean check check-motion preview:
	$(MAKE) -C gba $@
assets:
	python3 assets/pack.py --export
