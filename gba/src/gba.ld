ENTRY(_start)
SECTIONS {
    . = 0x08000000;
    .text : { KEEP(*(.start)) *(.text*) *(.rodata*) }
    .data : { *(.data*) }
    ASSERT(SIZEOF(.data) == 0, "Initialized globals need startup code")
    .bss 0x03000000 (NOLOAD) : { *(.bss*) *(COMMON) }
    /DISCARD/ : { *(.ARM.exidx*) *(.ARM.extab*) *(.comment*) }
}
