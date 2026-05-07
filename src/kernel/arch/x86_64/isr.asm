[bits 64]

extern ISR_Handler

%macro ISR_NOERR 1

global ISR%1
ISR%1:
    push 0
    push %1
    jmp common_isr

%endmacro

%macro ISR_ERR 1

global ISR%1
ISR%1:
    push %1
    jmp common_isr

%endmacro

%include "arch/x86_64/big_isr.inc"
%include "macros/macros.inc"

common_isr:
    pushaq

    mov rax, cr2
    push rax

    mov rdi, rsp
    call ISR_Handler

    pop rax

    popaq
    add rsp, 16

    iretq
