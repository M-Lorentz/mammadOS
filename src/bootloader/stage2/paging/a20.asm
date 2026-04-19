section .text

[bits 32]
global check_A20
check_A20:
    pushad
    mov esi, 0x116969 ; odd addres
    mov edi, 0x016969 ; even address
    mov esi, [esi]
    mov edi, [edi]
    compsd
    popad
    je .not_enabled
    mov eax, 1
    ret

.not_enabled:
    mov eax, 0
    ret
