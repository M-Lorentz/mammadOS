section .text

global read_msr
read_msr:
    [bits 64]
    mov rcx, rdi
    rdmsr
    ret

global write_msr
write_msr:
    [bits 64]
    mov rcx, rdi
    mov rax, rsi
    ; rdx already in rdx
    wrmsr
    ret
