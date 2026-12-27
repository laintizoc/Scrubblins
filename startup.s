.syntax unified
.arm
.section .start, "ax"
.global _start
_start:
    b init
    .space 188
init:
    msr cpsr_c, #0xdf
    mov sp, #0x03000000
    add sp, sp, #0x7f00
    bl game
loop:
    b loop
