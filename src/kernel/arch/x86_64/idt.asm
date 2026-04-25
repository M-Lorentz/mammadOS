[bits 64]
global IDT_Load
IDT_Load:
    push rbp
    mov rbp, rsp

    mov rax, rdi
    lidt [rax]

    mov rsp, rbp
    pop rbp
    ret
