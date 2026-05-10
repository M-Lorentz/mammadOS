section .text

global invlpg
invlpg:
    [bits 64]
    invlpg [rdi]
    ret
