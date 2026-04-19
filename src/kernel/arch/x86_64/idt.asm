[bits 64]
global x86_IDT_Load
x86_IDT_Load:
    push rbp
    mov rbp, rsp

    mov rax, [rbp + 8]
    lidt [rax]

    mov rsp, rbp
    pop rbp
    ret