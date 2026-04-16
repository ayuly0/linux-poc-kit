; Linux PoC Starter - NASM Assembly Harness
; Supports x86_64 and i386

section .text
global VoidFunc

VoidFunc:
%ifidn __OUTPUT_FORMAT__, elf64
    ; x64 specific logic here if needed
    ret
%elifidn __OUTPUT_FORMAT__, elf32
    ; x86 specific logic here if needed
    ret
%else
    ret
%endif
