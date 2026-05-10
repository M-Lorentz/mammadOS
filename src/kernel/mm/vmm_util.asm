section .text

global flush_tlb
flush_tlb:
    [bits 64]
    mov rax, cr3
    mov cr3, rax
    ret
