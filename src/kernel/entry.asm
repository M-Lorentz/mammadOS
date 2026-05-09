[bits 32]

CR0_PG_ENABLE equ (1 << 31)
CODE equ 0x08
DATA equ 0x10

default abs
section .entry
extern kmain

global k_entry
k_entry:
    mov eax, cr0
    or eax, CR0_PG_ENABLE
    mov cr0, eax

    ; bootloader pushed GDT
    mov eax, [esp + 4]
    lgdt [eax]

    jmp CODE:LM64

[bits 64]
LM64:
    ;cli
    
    ; new stack
    mov rsp, 0xFFFFFF8000008000

    mov ax, DATA
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    mov rax, strict qword kmain
    call rax
    
.halt:
    jmp .halt

