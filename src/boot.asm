; boot.asm — minimal GRUB-compatible x86-64 kernel entry
BITS 32
global _start
extern _main

section .multiboot
align 4
    dd 0x1BADB002          ; magic
    dd 0x00                ; flags
    dd -(0x1BADB002 + 0x00); checksum

section .text
_start:
    call _main
.hang:
    hlt
    jmp .hang
